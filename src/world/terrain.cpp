#include "terrain.h"
#include "stb_image.h"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
constexpr float FOW_TERRAIN_PI = 3.14159265358979323846f;

inline float smooth01(float edge0, float edge1, float x) {
    float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline uint32_t hash2i(int x, int z, uint32_t seed) {
    uint32_t h = static_cast<uint32_t>(x) * 374761393u +
                 static_cast<uint32_t>(z) * 668265263u +
                 seed * 1442695041u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

inline float hashToUnitFloat(uint32_t h) {
    return static_cast<float>(h & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
}

float valueNoise(float x, float z, uint32_t seed) {
    int xi = static_cast<int>(std::floor(x));
    int zi = static_cast<int>(std::floor(z));
    float xf = x - static_cast<float>(xi);
    float zf = z - static_cast<float>(zi);

    float u = xf * xf * (3.0f - 2.0f * xf);
    float v = zf * zf * (3.0f - 2.0f * zf);

    float n00 = hashToUnitFloat(hash2i(xi,     zi,     seed));
    float n10 = hashToUnitFloat(hash2i(xi + 1, zi,     seed));
    float n01 = hashToUnitFloat(hash2i(xi,     zi + 1, seed));
    float n11 = hashToUnitFloat(hash2i(xi + 1, zi + 1, seed));

    float x1 = n00 + (n10 - n00) * u;
    float x2 = n01 + (n11 - n01) * u;
    return x1 + (x2 - x1) * v;
}

float fbm(float x, float z, uint32_t seed, int octaves) {
    float value = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    float norm = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        value += valueNoise(x * freq, z * freq, seed + static_cast<uint32_t>(i * 97)) * amp;
        norm += amp;
        freq *= 2.03f;
        amp *= 0.5f;
    }
    return norm > 0.0f ? value / norm : 0.0f;
}

float ridgedFbm(float x, float z, uint32_t seed, int octaves) {
    float value = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    float norm = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        float n = valueNoise(x * freq, z * freq, seed + static_cast<uint32_t>(i * 131));
        float r = 1.0f - std::abs(n * 2.0f - 1.0f);
        value += (r * r) * amp;
        norm += amp;
        freq *= 2.07f;
        amp *= 0.5f;
    }
    return norm > 0.0f ? value / norm : 0.0f;
}

glm::mat4 makeTransform(const glm::vec3& pos, const glm::vec3& scale, float rotYRad = 0.0f) {
    glm::mat4 mat = glm::translate(glm::mat4(1.0f), pos);
    if (std::abs(rotYRad) > 0.0001f) {
        mat = glm::rotate(mat, rotYRad, glm::vec3(0.0f, 1.0f, 0.0f));
    }
    return glm::scale(mat, scale);
}

inline float nextRand01(uint32_t& state) {
    state = state * 1664525u + 1013904223u;
    return static_cast<float>(state >> 8) / static_cast<float>(0x01000000u);
}

inline BiomeWeights addScaled(const BiomeWeights& a, const BiomeWeights& b, float s) {
    return {
        a.plains + b.plains * s,
        a.mountain + b.mountain * s,
        a.coast + b.coast * s,
        a.desert + b.desert * s,
        a.noMansLand + b.noMansLand * s,
        a.ocean + b.ocean * s
    };
}

inline int colorDistSq(int r0, int g0, int b0, int r1, int g1, int b1) {
    int dr = r0 - r1;
    int dg = g0 - g1;
    int db = b0 - b1;
    return dr * dr + dg * dg + db * db;
}

// Classify an RGB pixel from assets/map.png to the nearest baseline biome anchor
void classifyMapPixel(int r, int g, int b, BiomeWeights& accum) {
    // Anchors from assets/map.png:
    // Green = Plains, Yellow = Desert, Red = Coast, Grey = Mountain, Black = No Man's Land, Blue = Ocean
    int dPlains   = colorDistSq(r, g, b,  34, 177,  76);
    int dDesert   = colorDistSq(r, g, b, 255, 242,   0);
    int dCoast    = colorDistSq(r, g, b, 237,  28,  36);
    int dMountain = colorDistSq(r, g, b, 127, 127, 127);
    int dDMZ      = colorDistSq(r, g, b,   0,   0,   0);
    int dOcean    = colorDistSq(r, g, b,  63,  72, 204);

    int best = dOcean;
    int idx = 5;
    if (dPlains   < best) { best = dPlains;   idx = 0; }
    if (dMountain < best) { best = dMountain; idx = 1; }
    if (dCoast    < best) { best = dCoast;    idx = 2; }
    if (dDesert   < best) { best = dDesert;   idx = 3; }
    if (dDMZ      < best) { best = dDMZ;      idx = 4; }

    switch (idx) {
        case 0: accum.plains += 1.0f; break;
        case 1: accum.mountain += 1.0f; break;
        case 2: accum.coast += 1.0f; break;
        case 3: accum.desert += 1.0f; break;
        case 4: accum.noMansLand += 1.0f; break;
        default: accum.ocean += 1.0f; break;
    }
}

void blurWeightGrid(std::vector<BiomeWeights>& grid, int size) {
    std::vector<BiomeWeights> temp(grid.size());
    for (int z = 0; z < size; ++z) {
        for (int x = 0; x < size; ++x) {
            BiomeWeights sum;
            float count = 0.0f;
            for (int dz = -1; dz <= 1; ++dz) {
                int nz = std::clamp(z + dz, 0, size - 1);
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = std::clamp(x + dx, 0, size - 1);
                    sum = addScaled(sum, grid[static_cast<size_t>(nz * size + nx)], 1.0f);
                    count += 1.0f;
                }
            }
            float inv = 1.0f / count;
            temp[static_cast<size_t>(z * size + x)] = addScaled(BiomeWeights{}, sum, inv);
        }
    }
    grid.swap(temp);
}

void addChunkSkirt(
    std::vector<Vertex>& verts,
    std::vector<uint32_t>& inds,
    int stride,
    int quads,
    float drop)
{
    auto pushEdge = [&](int startIdx, int stepIdx, bool flipWinding) {
        uint32_t skirtBase = static_cast<uint32_t>(verts.size());
        for (int i = 0; i <= quads; ++i) {
            Vertex v = verts[static_cast<size_t>(startIdx + i * stepIdx)];
            v.position.y -= drop;
            verts.push_back(v);
        }
        for (int i = 0; i < quads; ++i) {
            uint32_t v0 = static_cast<uint32_t>(startIdx + i * stepIdx);
            uint32_t v1 = static_cast<uint32_t>(startIdx + (i + 1) * stepIdx);
            uint32_t s0 = skirtBase + static_cast<uint32_t>(i);
            uint32_t s1 = skirtBase + static_cast<uint32_t>(i + 1);
            if (flipWinding) {
                inds.push_back(v0); inds.push_back(s0); inds.push_back(s1);
                inds.push_back(v0); inds.push_back(s1); inds.push_back(v1);
            }
            else {
                inds.push_back(v0); inds.push_back(v1); inds.push_back(s1);
                inds.push_back(v0); inds.push_back(s1); inds.push_back(s0);
            }
        }
    };

    // North (iz = 0, -Z), South (iz = quads, +Z), West (ix = 0, -X), East (ix = quads, +X)
    pushEdge(0, 1, true);
    pushEdge(quads * stride, 1, false);
    pushEdge(0, stride, true);
    pushEdge(quads, stride, false);
}
}

Terrain::Terrain(uint32_t worldSeed) : seed(worldSeed) {
}

bool Terrain::loadBaselineMap(const char* filepath) {
    int width = 0, height = 0, channels = 0;
    unsigned char* pixels = stbi_load(filepath, &width, &height, &channels, 3);
    if (!pixels || width <= 0 || height <= 0) {
        std::cerr << "[Terrain] Failed to load baseline map: " << filepath << " (using procedural fallback)\n";
        mapLoaded = false;
        return false;
    }

    mapGrid.assign(static_cast<size_t>(MAP_GRID * MAP_GRID), BiomeWeights{});

    // Sub-sample each mapped cell block for fast loading and anti-aliased biome edges
    constexpr int SUB_SAMPLES = 4;
    for (int gz = 0; gz < MAP_GRID; ++gz) {
        for (int gx = 0; gx < MAP_GRID; ++gx) {
            BiomeWeights accum;
            int total = 0;
            for (int sz = 0; sz < SUB_SAMPLES; ++sz) {
                float v = (static_cast<float>(gz) + (static_cast<float>(sz) + 0.5f) / SUB_SAMPLES) / static_cast<float>(MAP_GRID);
                int py = std::clamp(static_cast<int>(v * static_cast<float>(height)), 0, height - 1);
                for (int sx = 0; sx < SUB_SAMPLES; ++sx) {
                    float u = (static_cast<float>(gx) + (static_cast<float>(sx) + 0.5f) / SUB_SAMPLES) / static_cast<float>(MAP_GRID);
                    int px = std::clamp(static_cast<int>(u * static_cast<float>(width)), 0, width - 1);
                    size_t offset = static_cast<size_t>((py * width + px) * 3);
                    classifyMapPixel(pixels[offset], pixels[offset + 1], pixels[offset + 2], accum);
                    ++total;
                }
            }
            float inv = total > 0 ? 1.0f / static_cast<float>(total) : 1.0f;
            mapGrid[static_cast<size_t>(gz * MAP_GRID + gx)] = addScaled(BiomeWeights{}, accum, inv);
        }
    }

    stbi_image_free(pixels);

    // Smooth transitions across biome borders and coastlines (~50-90 m soft blend)
    blurWeightGrid(mapGrid, MAP_GRID);
    blurWeightGrid(mapGrid, MAP_GRID);

    mapLoaded = true;
    std::cout << "[Terrain] Loaded baseline map: " << filepath << " (" << width << "x" << height
              << " -> " << MAP_GRID << "x" << MAP_GRID << " grid)\n";
    return true;
}

float Terrain::cellSize() {
    return CHUNK_SIZE / static_cast<float>(CHUNK_QUADS);
}

ChunkCoord Terrain::worldToChunk(float x, float z) {
    return {
        static_cast<int>(std::floor(x / CHUNK_SIZE)),
        static_cast<int>(std::floor(z / CHUNK_SIZE))
    };
}

bool Terrain::isValidChunk(int cx, int cz) {
    return cx >= MIN_CHUNK && cx <= MAX_CHUNK && cz >= MIN_CHUNK && cz <= MAX_CHUNK;
}

BiomeWeights Terrain::getBiomeWeights(float x, float z) const {
    if (mapLoaded && mapGrid.size() == static_cast<size_t>(MAP_GRID * MAP_GRID)) {
        float u = std::clamp((x + WORLD_HALF_SIZE) / WORLD_SIZE, 0.0f, 1.0f);
        float v = std::clamp((z + WORLD_HALF_SIZE) / WORLD_SIZE, 0.0f, 1.0f);
        float fx = u * static_cast<float>(MAP_GRID - 1);
        float fz = v * static_cast<float>(MAP_GRID - 1);

        int x0 = static_cast<int>(std::floor(fx));
        int z0 = static_cast<int>(std::floor(fz));
        int x1 = std::min(x0 + 1, MAP_GRID - 1);
        int z1 = std::min(z0 + 1, MAP_GRID - 1);
        float tx = fx - static_cast<float>(x0);
        float tz = fz - static_cast<float>(z0);

        const BiomeWeights& w00 = mapGrid[static_cast<size_t>(z0 * MAP_GRID + x0)];
        const BiomeWeights& w10 = mapGrid[static_cast<size_t>(z0 * MAP_GRID + x1)];
        const BiomeWeights& w01 = mapGrid[static_cast<size_t>(z1 * MAP_GRID + x0)];
        const BiomeWeights& w11 = mapGrid[static_cast<size_t>(z1 * MAP_GRID + x1)];

        BiomeWeights top = addScaled(addScaled(BiomeWeights{}, w00, 1.0f - tx), w10, tx);
        BiomeWeights bot = addScaled(addScaled(BiomeWeights{}, w01, 1.0f - tx), w11, tx);
        BiomeWeights out = addScaled(addScaled(BiomeWeights{}, top, 1.0f - tz), bot, tz);

        float sum = out.plains + out.mountain + out.coast + out.desert + out.noMansLand + out.ocean;
        if (sum > 0.0001f) {
            out = addScaled(BiomeWeights{}, out, 1.0f / sum);
        }
        return out;
    }

    // Fallback when map.png is unavailable
    float nx = x / WORLD_HALF_SIZE;
    float nz = z / WORLD_HALF_SIZE;
    float rad = glm::length(glm::vec2(nx, nz));
    float ocean = smooth01(0.75f, 0.95f, rad);
    float land = 1.0f - ocean;
    return { land, 0.0f, 0.0f, 0.0f, 0.0f, ocean };
}

Biome Terrain::getBiome(float x, float z) const {
    BiomeWeights w = getBiomeWeights(x, z);
    Biome best = Biome::Plains;
    float bestWeight = w.plains;

    if (w.mountain > bestWeight) {
        best = Biome::Mountain;
        bestWeight = w.mountain;
    }
    if (w.coast > bestWeight) {
        best = Biome::Coast;
        bestWeight = w.coast;
    }
    if (w.desert > bestWeight) {
        best = Biome::Desert;
        bestWeight = w.desert;
    }
    if (w.noMansLand > bestWeight) {
        best = Biome::NoMansLand;
    }
    return best;
}

float Terrain::sampleHeight(float x, float z) const {
    BiomeWeights w = getBiomeWeights(x, z);

    // Keep height frequencies smooth enough that 32 m overview and 8 m loaded chunks match cleanly
    float plainsH = 6.0f +
                    fbm(x * 0.0018f, z * 0.0018f, seed + 101u, 3) * 16.0f +
                    (fbm(x * 0.0045f, z * 0.0045f, seed + 211u, 2) - 0.5f) * 2.5f;

    float ridge = ridgedFbm(x * 0.0016f, z * 0.0016f, seed + 307u, 4);
    float mountainH = 22.0f + ridge * 145.0f;

    float dune = fbm(x * 0.0026f, z * 0.0026f, seed + 503u, 3);
    float plateau = smooth01(0.55f, 0.68f, fbm(x * 0.0016f + 7.2f, z * 0.0016f - 2.1f, seed + 601u, 3));
    float desertH = 6.0f + dune * 15.0f + plateau * 26.0f;

    // Red Coast region on map.png is dry coastal land bordered by blue ocean
    float coastH = 2.5f + fbm(x * 0.0022f, z * 0.0022f, seed + 709u, 3) * 12.0f;

    // Black No Man's Land / DMZ: mostly flat grey gravel plain
    float dmzH = 7.5f + (fbm(x * 0.0030f, z * 0.0030f, seed + 1201u, 2) - 0.5f) * 2.8f;

    // Blue ocean pixels in map.png form submerged seabed below SEA_LEVEL
    float oceanH = -13.0f;

    return plainsH * w.plains +
           mountainH * w.mountain +
           desertH * w.desert +
           coastH * w.coast +
           dmzH * w.noMansLand +
           oceanH * w.ocean;
}

glm::vec3 Terrain::sampleNormal(float x, float z) const {
    constexpr float eps = 4.0f;
    float hL = sampleHeight(x - eps, z);
    float hR = sampleHeight(x + eps, z);
    float hD = sampleHeight(x, z - eps);
    float hU = sampleHeight(x, z + eps);
    return glm::normalize(glm::vec3(hL - hR, 2.0f * eps, hD - hU));
}

glm::vec4 Terrain::sampleColor(float x, float z, float height, const glm::vec3& normal, const BiomeWeights& weights) const {
    // Low-frequency tint matches identically between overview (32 m) and loaded chunks (8 m)
    float detail = (valueNoise(x * 0.008f, z * 0.008f, seed + 997u) - 0.5f) * 0.05f;
    float slope = 1.0f - std::clamp(normal.y, 0.0f, 1.0f);

    float landSum = weights.plains + weights.mountain + weights.coast + weights.desert + weights.noMansLand;
    float invLand = landSum > 0.0001f ? 1.0f / landSum : 0.0f;

    glm::vec3 plainsCol = glm::mix(glm::vec3(0.24f, 0.56f, 0.19f), glm::vec3(0.35f, 0.63f, 0.23f),
                                   smooth01(6.0f, 22.0f, height));
    glm::vec3 desertCol = glm::mix(glm::vec3(0.86f, 0.70f, 0.36f), glm::vec3(0.78f, 0.42f, 0.22f),
                                   std::clamp(smooth01(16.0f, 32.0f, height) + slope * 1.4f, 0.0f, 1.0f));
    glm::vec3 coastCol = glm::mix(glm::vec3(0.82f, 0.74f, 0.50f), glm::vec3(0.34f, 0.58f, 0.34f),
                                  smooth01(2.5f, 9.0f, height));
    glm::vec3 rockCol(0.42f, 0.43f, 0.46f);
    glm::vec3 snowCol(0.92f, 0.94f, 0.97f);
    glm::vec3 mountainCol = glm::mix(glm::vec3(0.36f, 0.42f, 0.30f), rockCol, smooth01(24.0f, 52.0f, height));
    float snowMask = smooth01(72.0f, 102.0f, height) * (1.0f - smooth01(0.35f, 0.65f, slope));
    mountainCol = glm::mix(mountainCol, snowCol, snowMask);

    // No Man's Land / DMZ: dusty flat grey gravel
    float gravelVar = (valueNoise(x * 0.012f, z * 0.012f, seed + 1301u) - 0.5f) * 0.09f;
    glm::vec3 dmzCol = glm::vec3(0.41f, 0.41f, 0.42f) + glm::vec3(gravelVar);

    glm::vec3 color = (plainsCol * weights.plains +
                       mountainCol * weights.mountain +
                       coastCol * weights.coast +
                       desertCol * weights.desert +
                       dmzCol * weights.noMansLand) * invLand;

    if (landSum < 0.0001f) {
        color = glm::vec3(0.16f, 0.32f, 0.44f);
    }

    // Exposed rock on steep cliffs across all biomes
    float cliffRock = smooth01(0.28f, 0.55f, slope);
    color = glm::mix(color, rockCol, cliffRock * 0.72f);

    // Shoreline sand and submerged seabed coloring near/below sea level
    if (height < SEA_LEVEL + 2.4f) {
        float beachMix = 1.0f - smooth01(SEA_LEVEL - 0.5f, SEA_LEVEL + 2.4f, height);
        glm::vec3 sandCol(0.80f, 0.74f, 0.52f);
        color = glm::mix(color, sandCol, beachMix * 0.85f);
    }
    if (height < SEA_LEVEL - 0.3f) {
        float deepMix = smooth01(SEA_LEVEL - 0.3f, SEA_LEVEL - 9.0f, height);
        glm::vec3 seabedCol(0.16f, 0.32f, 0.44f);
        color = glm::mix(color, seabedCol, deepMix);
    }

    color = glm::clamp(color + glm::vec3(detail), 0.0f, 1.0f);
    return glm::vec4(color, 1.0f);
}

float Terrain::getMeshHeight(float x, float z) const {
    float cx = std::clamp(x, -WORLD_HALF_SIZE, WORLD_HALF_SIZE);
    float cz = std::clamp(z, -WORLD_HALF_SIZE, WORLD_HALF_SIZE);
    float step = cellSize();

    int gx = static_cast<int>(std::floor(cx / step));
    int gz = static_cast<int>(std::floor(cz / step));
    float x0 = static_cast<float>(gx) * step;
    float z0 = static_cast<float>(gz) * step;

    float fx = (cx - x0) / step;
    float fz = (cz - z0) / step;

    float h00 = sampleHeight(x0, z0);
    float h01 = sampleHeight(x0, z0 + step);
    float h10 = sampleHeight(x0 + step, z0);
    float h11 = sampleHeight(x0 + step, z0 + step);

    // Exact match to quad split (v00, v01, v11) and (v00, v11, v10)
    if (fx <= fz) {
        return h00 + (h01 - h00) * fz + (h11 - h01) * fx;
    }
    return h00 + (h10 - h00) * fx + (h11 - h10) * fz;
}

void Terrain::buildChunkGeometry(int cx, int cz, std::vector<Vertex>& outVerts, std::vector<uint32_t>& outInds) const {
    const int stride = CHUNK_QUADS + 1;
    const float step = cellSize();
    const float originX = static_cast<float>(cx) * CHUNK_SIZE;
    const float originZ = static_cast<float>(cz) * CHUNK_SIZE;

    outVerts.clear();
    outInds.clear();
    outVerts.reserve(static_cast<size_t>(stride * stride + stride * 4));
    outInds.reserve(static_cast<size_t>(CHUNK_QUADS * CHUNK_QUADS * 6 + CHUNK_QUADS * 4 * 6));

    for (int iz = 0; iz <= CHUNK_QUADS; ++iz) {
        for (int ix = 0; ix <= CHUNK_QUADS; ++ix) {
            float wx = originX + static_cast<float>(ix) * step;
            float wz = originZ + static_cast<float>(iz) * step;
            float h = sampleHeight(wx, wz);
            glm::vec3 normal = sampleNormal(wx, wz);
            BiomeWeights weights = getBiomeWeights(wx, wz);
            glm::vec4 color = sampleColor(wx, wz, h, normal, weights);

            Vertex v(glm::vec3(wx, h, wz), color, normal);
            v.uv = glm::vec2(wx / CHUNK_SIZE, wz / CHUNK_SIZE);
            outVerts.push_back(v);
        }
    }

    for (int iz = 0; iz < CHUNK_QUADS; ++iz) {
        for (int ix = 0; ix < CHUNK_QUADS; ++ix) {
            uint32_t v00 = static_cast<uint32_t>(iz * stride + ix);
            uint32_t v01 = static_cast<uint32_t>((iz + 1) * stride + ix);
            uint32_t v10 = v00 + 1;
            uint32_t v11 = v01 + 1;

            // Outward CCW winding facing +Y
            outInds.push_back(v00);
            outInds.push_back(v01);
            outInds.push_back(v11);

            outInds.push_back(v00);
            outInds.push_back(v11);
            outInds.push_back(v10);
        }
    }

    // Vertical downward skirts seal any T-junction gap against the 32 m overview mesh
    addChunkSkirt(outVerts, outInds, stride, CHUNK_QUADS, SKIRT_DEPTH);
}

void Terrain::buildOverviewGeometry(std::vector<Vertex>& outVerts, std::vector<uint32_t>& outInds) const {
    const int stride = OVERVIEW_QUADS + 1;
    const float step = WORLD_SIZE / static_cast<float>(OVERVIEW_QUADS);

    outVerts.clear();
    outVerts.reserve(static_cast<size_t>(stride * stride));

    for (int iz = 0; iz <= OVERVIEW_QUADS; ++iz) {
        for (int ix = 0; ix <= OVERVIEW_QUADS; ++ix) {
            float wx = -WORLD_HALF_SIZE + static_cast<float>(ix) * step;
            float wz = -WORLD_HALF_SIZE + static_cast<float>(iz) * step;
            float h = sampleHeight(wx, wz);
            glm::vec3 normal = sampleNormal(wx, wz);
            BiomeWeights weights = getBiomeWeights(wx, wz);
            glm::vec4 color = sampleColor(wx, wz, h, normal, weights);

            // Zero vertical drop: exact same elevation, normal, and color as loaded chunks
            Vertex v(glm::vec3(wx, h, wz), color, normal);
            v.uv = glm::vec2(static_cast<float>(ix) / static_cast<float>(OVERVIEW_QUADS),
                             static_cast<float>(iz) / static_cast<float>(OVERVIEW_QUADS));
            outVerts.push_back(v);
        }
    }

    buildOverviewIndices(outInds);
}

void Terrain::buildOverviewIndices(std::vector<uint32_t>& outInds) const {
    const int stride = OVERVIEW_QUADS + 1;
    outInds.clear();
    outInds.reserve(static_cast<size_t>(OVERVIEW_QUADS * OVERVIEW_QUADS * 6));

    // Skip overview quads covered by currently loaded LOD-0 chunks so zero overlap/z-fighting occurs
    for (int cz = MIN_CHUNK; cz <= MAX_CHUNK; ++cz) {
        for (int cx = MIN_CHUNK; cx <= MAX_CHUNK; ++cx) {
            if (chunks.find({ cx, cz }) != chunks.end()) continue;

            int baseX = (cx - MIN_CHUNK) * OVERVIEW_QUADS_PER_CHUNK;
            int baseZ = (cz - MIN_CHUNK) * OVERVIEW_QUADS_PER_CHUNK;
            for (int lz = 0; lz < OVERVIEW_QUADS_PER_CHUNK; ++lz) {
                int iz = baseZ + lz;
                for (int lx = 0; lx < OVERVIEW_QUADS_PER_CHUNK; ++lx) {
                    int ix = baseX + lx;
                    uint32_t v00 = static_cast<uint32_t>(iz * stride + ix);
                    uint32_t v01 = static_cast<uint32_t>((iz + 1) * stride + ix);
                    uint32_t v10 = v00 + 1;
                    uint32_t v11 = v01 + 1;

                    outInds.push_back(v00);
                    outInds.push_back(v01);
                    outInds.push_back(v11);

                    outInds.push_back(v00);
                    outInds.push_back(v11);
                    outInds.push_back(v10);
                }
            }
        }
    }
}

void Terrain::buildWaterGeometry(std::vector<Vertex>& outVerts, std::vector<uint32_t>& outInds) const {
    const int stride = WATER_QUADS + 1;
    const float waterSize = WATER_HALF_SIZE * 2.0f;
    const float step = waterSize / static_cast<float>(WATER_QUADS);
    const glm::vec4 waterColor(0.14f, 0.56f, 0.78f, 0.78f);

    outVerts.clear();
    outInds.clear();
    outVerts.reserve(static_cast<size_t>(stride * stride));
    outInds.reserve(static_cast<size_t>(WATER_QUADS * WATER_QUADS * 6));

    for (int iz = 0; iz <= WATER_QUADS; ++iz) {
        for (int ix = 0; ix <= WATER_QUADS; ++ix) {
            float lx = -WATER_HALF_SIZE + static_cast<float>(ix) * step;
            float lz = -WATER_HALF_SIZE + static_cast<float>(iz) * step;
            Vertex v(glm::vec3(lx, 0.0f, lz), waterColor, glm::vec3(0.0f, 1.0f, 0.0f));
            v.uv = glm::vec2(static_cast<float>(ix) / static_cast<float>(WATER_QUADS),
                             static_cast<float>(iz) / static_cast<float>(WATER_QUADS));
            outVerts.push_back(v);
        }
    }

    for (int iz = 0; iz < WATER_QUADS; ++iz) {
        for (int ix = 0; ix < WATER_QUADS; ++ix) {
            uint32_t v00 = static_cast<uint32_t>(iz * stride + ix);
            uint32_t v01 = static_cast<uint32_t>((iz + 1) * stride + ix);
            uint32_t v10 = v00 + 1;
            uint32_t v11 = v01 + 1;

            outInds.push_back(v00);
            outInds.push_back(v01);
            outInds.push_back(v11);

            outInds.push_back(v00);
            outInds.push_back(v11);
            outInds.push_back(v10);
        }
    }
}

std::vector<ResourceNode> Terrain::generateChunkNodes(int cx, int cz) const {
    std::vector<ResourceNode> nodes;
    if (!isValidChunk(cx, cz)) return nodes;

    uint32_t rng = hash2i(cx, cz, seed + 4099u);
    float originX = static_cast<float>(cx) * CHUNK_SIZE;
    float originZ = static_cast<float>(cz) * CHUNK_SIZE;

    int attempts = 16;
    nodes.reserve(static_cast<size_t>(attempts));

    for (int i = 0; i < attempts; ++i) {
        float wx = originX + nextRand01(rng) * CHUNK_SIZE;
        float wz = originZ + nextRand01(rng) * CHUNK_SIZE;
        float roll = nextRand01(rng);
        float scaleRand = nextRand01(rng);
        float rotRand = nextRand01(rng);

        // Keep spawn clearing open around (0, 0)
        if (glm::length(glm::vec2(wx, wz)) < SPAWN_CLEAR_RADIUS) continue;

        BiomeWeights weights = getBiomeWeights(wx, wz);
        // No Man's Land / DMZ and ocean border carry zero resources
        if (weights.noMansLand > 0.20f || weights.ocean > 0.35f) continue;

        float y = getMeshHeight(wx, wz);
        if (y <= SEA_LEVEL + 0.9f) continue;

        glm::vec3 normal = sampleNormal(wx, wz);
        if (normal.y < 0.58f) continue;

        Biome biome = getBiome(wx, wz);
        ResourceType type = ResourceType::Wood;
        bool place = false;
        float scale = 1.0f + scaleRand * 0.7f;
        int amount = 100;

        switch (biome) {
            case Biome::NoMansLand:
                place = false;
                break;

            case Biome::Plains:
                if (normal.y >= 0.72f && roll < 0.62f) {
                    type = ResourceType::Wood;
                    scale = 0.9f + scaleRand * 0.8f;
                    amount = 120;
                    place = true;
                }
                else if (roll < 0.78f) {
                    type = ResourceType::Stone;
                    scale = 0.85f + scaleRand * 0.95f;
                    amount = 150;
                    place = true;
                }
                else if (normal.y >= 0.78f && roll < 0.90f) {
                    type = ResourceType::Food;
                    scale = 0.6f + scaleRand * 0.45f;
                    amount = 60;
                    place = true;
                }
                break;

            case Biome::Mountain:
                if (y > 95.0f && roll > 0.45f) {
                    place = false;
                }
                else if (roll < 0.30f) {
                    type = ResourceType::Iron;
                    scale = 0.9f + scaleRand * 0.85f;
                    amount = 140;
                    place = true;
                }
                else if (roll < 0.50f) {
                    type = ResourceType::Coal;
                    scale = 0.75f + scaleRand * 0.65f;
                    amount = 110;
                    place = true;
                }
                else if (roll < 0.76f) {
                    type = ResourceType::Stone;
                    scale = 1.0f + scaleRand * 1.1f;
                    amount = 180;
                    place = true;
                }
                else if (roll < 0.82f) {
                    type = ResourceType::Gold;
                    scale = 0.7f + scaleRand * 0.55f;
                    amount = 80;
                    place = true;
                }
                else if (y < 68.0f && normal.y >= 0.72f) {
                    type = ResourceType::Wood;
                    scale = 0.85f + scaleRand * 0.7f;
                    amount = 100;
                    place = true;
                }
                break;

            case Biome::Coast:
                if (normal.y >= 0.78f && roll < 0.45f) {
                    type = ResourceType::Food;
                    scale = 0.6f + scaleRand * 0.45f;
                    amount = 90;
                    place = true;
                }
                else if (normal.y >= 0.74f && roll < 0.72f) {
                    type = ResourceType::Wood;
                    scale = 0.8f + scaleRand * 0.7f;
                    amount = 90;
                    place = true;
                }
                else if (roll < 0.88f) {
                    type = ResourceType::Stone;
                    scale = 0.7f + scaleRand * 0.8f;
                    amount = 120;
                    place = true;
                }
                break;

            case Biome::Desert:
                if (roll < 0.28f) {
                    type = ResourceType::Stone;
                    scale = 0.9f + scaleRand * 1.0f;
                    amount = 140;
                    place = true;
                }
                else if (roll < 0.44f) {
                    type = ResourceType::Coal;
                    scale = 0.7f + scaleRand * 0.55f;
                    amount = 90;
                    place = true;
                }
                else if (roll < 0.54f) {
                    type = ResourceType::Gold;
                    scale = 0.7f + scaleRand * 0.6f;
                    amount = 90;
                    place = true;
                }
                else if (normal.y >= 0.78f && roll < 0.72f) {
                    type = ResourceType::Food;
                    scale = 0.6f + scaleRand * 0.45f;
                    amount = 50;
                    place = true;
                }
                break;
        }

        if (!place) continue;
        nodes.push_back({ type, biome, glm::vec3(wx, y, wz), scale, rotRand * 2.0f * FOW_TERRAIN_PI, amount });
    }

    return nodes;
}

void Terrain::initSharedModels() {
    trunkModel = Model::createCylinder(glm::vec4(0.42f, 0.27f, 0.14f, 1.0f));
    canopyModel = Model::createCone(glm::vec4(0.16f, 0.48f, 0.16f, 1.0f));
    pineCanopyModel = Model::createCone(glm::vec4(0.12f, 0.34f, 0.20f, 1.0f));
    stoneModel = Model::createPyramid(glm::vec4(0.55f, 0.56f, 0.58f, 1.0f));
    ironModel = Model::createPyramid(glm::vec4(0.36f, 0.39f, 0.44f, 1.0f));
    coalModel = Model::createCube(glm::vec4(0.14f, 0.14f, 0.16f, 1.0f));
    goldModel = Model::createPyramid(glm::vec4(0.95f, 0.76f, 0.18f, 1.0f));
    foodModel = Model::createSphere(glm::vec4(0.82f, 0.22f, 0.20f, 1.0f));
    desertPlantModel = Model::createCone(glm::vec4(0.32f, 0.52f, 0.26f, 1.0f));
}

void Terrain::init(const glm::vec3& startPos, const char* mapPath) {
    destroy();
    loadBaselineMap(mapPath);
    initSharedModels();

    std::vector<Vertex> verts;
    buildOverviewGeometry(verts, overviewIndices);
    overviewMesh.upload(std::move(verts), overviewIndices);

    std::vector<uint32_t> waterInds;
    buildWaterGeometry(verts, waterInds);
    waterMesh.upload(std::move(verts), std::move(waterInds));

    graphicsInitialized = true;

    // Build full initial ring immediately so frame 1 has complete surrounding terrain
    int fullInitialBudget = (LOAD_RADIUS * 2 + 1) * (LOAD_RADIUS * 2 + 1);
    update(startPos, fullInitialBudget);
}

void Terrain::loadChunk(const ChunkCoord& coord) {
    if (!isValidChunk(coord.x, coord.z)) return;
    if (chunks.find(coord) != chunks.end()) return;

    std::vector<Vertex> verts;
    std::vector<uint32_t> inds;
    buildChunkGeometry(coord.x, coord.z, verts, inds);

    TerrainChunk chunk;
    chunk.coord = coord;
    chunk.mesh.upload(std::move(verts), std::move(inds));
    chunk.nodes = generateChunkNodes(coord.x, coord.z);
    chunks.emplace(coord, std::move(chunk));
}

void Terrain::uploadOverviewIndices() {
    buildOverviewIndices(overviewIndices);
    overviewMesh.indices = overviewIndices;
    overviewMesh.vao.bind();
    overviewMesh.ebo.bind(GL_ELEMENT_ARRAY_BUFFER);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        overviewIndices.size() * sizeof(uint32_t),
        overviewIndices.data(),
        GL_DYNAMIC_DRAW);
}

void Terrain::update(const glm::vec3& focusPos, int maxNewChunksPerUpdate) {
    if (!graphicsInitialized) return;

    ChunkCoord center = worldToChunk(focusPos.x, focusPos.z);
    bool changed = false;

    // Unload distant chunks with hysteresis
    for (auto it = chunks.begin(); it != chunks.end(); ) {
        int dx = std::abs(it->first.x - center.x);
        int dz = std::abs(it->first.z - center.z);
        if (std::max(dx, dz) > UNLOAD_RADIUS) {
            it->second.mesh.destroy();
            it = chunks.erase(it);
            changed = true;
        }
        else {
            ++it;
        }
    }

    // Load closest missing chunks first so nearby terrain fills in immediately
    std::vector<ChunkCoord> toLoad;
    for (int dz = -LOAD_RADIUS; dz <= LOAD_RADIUS; ++dz) {
        for (int dx = -LOAD_RADIUS; dx <= LOAD_RADIUS; ++dx) {
            ChunkCoord coord{ center.x + dx, center.z + dz };
            if (!isValidChunk(coord.x, coord.z)) continue;
            if (chunks.find(coord) == chunks.end()) {
                toLoad.push_back(coord);
            }
        }
    }

    std::sort(toLoad.begin(), toLoad.end(), [&center](const ChunkCoord& a, const ChunkCoord& b) {
        int da = (a.x - center.x) * (a.x - center.x) + (a.z - center.z) * (a.z - center.z);
        int db = (b.x - center.x) * (b.x - center.x) + (b.z - center.z) * (b.z - center.z);
        return da < db;
    });

    int budget = std::min(static_cast<int>(toLoad.size()), maxNewChunksPerUpdate);
    for (int i = 0; i < budget; ++i) {
        loadChunk(toLoad[i]);
        changed = true;
    }

    if (changed) {
        uploadOverviewIndices();
    }
}

void Terrain::drawNode(const ResourceNode& node, GLint modelUniformLoc) const {
    glm::mat4 mat(1.0f);
    switch (node.type) {
        case ResourceType::Wood: {
            float trunkH = 2.0f * node.scale;
            float trunkR = 0.28f * node.scale;
            mat = makeTransform(node.position + glm::vec3(0.0f, trunkH * 0.9f, 0.0f),
                                glm::vec3(trunkR, trunkH, trunkR), node.rotationY);
            glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
            const_cast<Model&>(trunkModel).render();

            float canopyH = 2.8f * node.scale;
            float canopyR = 1.65f * node.scale;
            mat = makeTransform(node.position + glm::vec3(0.0f, trunkH * 1.65f + canopyH * 0.45f, 0.0f),
                                glm::vec3(canopyR, canopyH, canopyR), node.rotationY);
            glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
            if (node.biome == Biome::Mountain) {
                const_cast<Model&>(pineCanopyModel).render();
            }
            else {
                const_cast<Model&>(canopyModel).render();
            }
            break;
        }
        case ResourceType::Stone: {
            float r = 1.15f * node.scale;
            mat = makeTransform(node.position + glm::vec3(0.0f, r * 0.6f, 0.0f),
                                glm::vec3(r * 1.2f, r * 0.95f, r), node.rotationY);
            glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
            const_cast<Model&>(stoneModel).render();
            break;
        }
        case ResourceType::Iron: {
            float r = 1.0f * node.scale;
            mat = makeTransform(node.position + glm::vec3(0.0f, r * 0.65f, 0.0f),
                                glm::vec3(r, r * 1.05f, r * 0.9f), node.rotationY);
            glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
            const_cast<Model&>(ironModel).render();
            break;
        }
        case ResourceType::Coal: {
            float r = 0.7f * node.scale;
            mat = makeTransform(node.position + glm::vec3(0.0f, r * 0.7f, 0.0f),
                                glm::vec3(r * 1.15f, r * 0.85f, r), node.rotationY);
            glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
            const_cast<Model&>(coalModel).render();
            break;
        }
        case ResourceType::Gold: {
            float r = 0.85f * node.scale;
            mat = makeTransform(node.position + glm::vec3(0.0f, r * 0.7f, 0.0f),
                                glm::vec3(r * 0.85f, r * 1.1f, r * 0.85f), node.rotationY);
            glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
            const_cast<Model&>(goldModel).render();
            break;
        }
        case ResourceType::Food: {
            if (node.biome == Biome::Desert) {
                float r = 0.8f * node.scale;
                mat = makeTransform(node.position + glm::vec3(0.0f, r * 0.9f, 0.0f),
                                    glm::vec3(r * 0.5f, r * 1.35f, r * 0.5f), node.rotationY);
                glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
                const_cast<Model&>(desertPlantModel).render();
            }
            else {
                float r = 0.75f * node.scale;
                mat = makeTransform(node.position + glm::vec3(0.0f, r * 0.65f, 0.0f),
                                    glm::vec3(r, r * 0.8f, r), node.rotationY);
                glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(mat));
                const_cast<Model&>(foodModel).render();
            }
            break;
        }
    }
}

void Terrain::renderOpaque(GLint modelUniformLoc, const glm::vec3& focusPos) const {
    if (!graphicsInitialized) return;

    glm::mat4 identity(1.0f);
    glUniformMatrix4fv(modelUniformLoc, 1, GL_FALSE, glm::value_ptr(identity));

    // Distant overview mesh fills only the chunks not loaded at full detail
    if (!overviewMesh.indices.empty()) {
        const_cast<Mesh&>(overviewMesh).draw();
    }

    // Detailed chunks near the player
    for (const auto& [coord, chunk] : chunks) {
        (void)coord;
        const_cast<Mesh&>(chunk.mesh).draw();
    }

    // Streamed resource deposit nodes within cull radius
    float nodeRadiusSq = NODE_RENDER_RADIUS * NODE_RENDER_RADIUS;
    for (const auto& [coord, chunk] : chunks) {
        float cx = (static_cast<float>(coord.x) + 0.5f) * CHUNK_SIZE;
        float cz = (static_cast<float>(coord.z) + 0.5f) * CHUNK_SIZE;
        float chunkDx = cx - focusPos.x;
        float chunkDz = cz - focusPos.z;
        float maxChunkCull = NODE_RENDER_RADIUS + CHUNK_SIZE;
        if (chunkDx * chunkDx + chunkDz * chunkDz > maxChunkCull * maxChunkCull) continue;

        for (const ResourceNode& node : chunk.nodes) {
            float dx = node.position.x - focusPos.x;
            float dz = node.position.z - focusPos.z;
            if (dx * dx + dz * dz > nodeRadiusSq) continue;
            drawNode(node, modelUniformLoc);
        }
    }
}

void Terrain::renderWater(
    Shader& waterShader,
    const glm::mat4& view,
    const glm::mat4& projection,
    const glm::vec3& cameraPos,
    const glm::vec3& lightPos,
    const glm::vec3& lightColor,
    const glm::vec3& fogColor,
    float fogStart,
    float fogEnd,
    float timeSeconds) const
{
    if (!graphicsInitialized) return;

    float waterCell = (WATER_HALF_SIZE * 2.0f) / static_cast<float>(WATER_QUADS);
    float snapX = std::floor(cameraPos.x / waterCell) * waterCell;
    float snapZ = std::floor(cameraPos.z / waterCell) * waterCell;
    glm::mat4 waterModel = glm::translate(glm::mat4(1.0f), glm::vec3(snapX, SEA_LEVEL, snapZ));

    waterShader.use();
    glUniformMatrix4fv(glGetUniformLocation(waterShader.program, "model"), 1, GL_FALSE, glm::value_ptr(waterModel));
    glUniformMatrix4fv(glGetUniformLocation(waterShader.program, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(waterShader.program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniform1f(glGetUniformLocation(waterShader.program, "time"), timeSeconds);
    glUniform1f(glGetUniformLocation(waterShader.program, "waveAmplitude"), 0.25f);
    glUniform1f(glGetUniformLocation(waterShader.program, "waveFrequency"), 0.14f);
    glUniform1f(glGetUniformLocation(waterShader.program, "waveSpeed"), 1.15f);
    glUniform3fv(glGetUniformLocation(waterShader.program, "lightPos"), 1, glm::value_ptr(lightPos));
    glUniform3fv(glGetUniformLocation(waterShader.program, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(waterShader.program, "viewPos"), 1, glm::value_ptr(cameraPos));
    glUniform3f(glGetUniformLocation(waterShader.program, "shallowColor"), 0.16f, 0.62f, 0.84f);
    glUniform3f(glGetUniformLocation(waterShader.program, "deepColor"), 0.04f, 0.20f, 0.44f);
    glUniform1f(glGetUniformLocation(waterShader.program, "alpha"), 0.78f);
    glUniform3fv(glGetUniformLocation(waterShader.program, "fogColor"), 1, glm::value_ptr(fogColor));
    glUniform1f(glGetUniformLocation(waterShader.program, "fogStart"), fogStart);
    glUniform1f(glGetUniformLocation(waterShader.program, "fogEnd"), fogEnd);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    const_cast<Mesh&>(waterMesh).draw();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Terrain::destroy() {
    for (auto& [coord, chunk] : chunks) {
        (void)coord;
        chunk.mesh.destroy();
    }
    chunks.clear();
    overviewIndices.clear();
    overviewMesh.destroy();
    waterMesh.destroy();

    auto destroyModel = [](Model& m) {
        for (Mesh& mesh : m.meshes) {
            mesh.destroy();
        }
        m.meshes.clear();
        m.nodes.clear();
    };
    destroyModel(trunkModel);
    destroyModel(canopyModel);
    destroyModel(pineCanopyModel);
    destroyModel(stoneModel);
    destroyModel(ironModel);
    destroyModel(coalModel);
    destroyModel(goldModel);
    destroyModel(foodModel);
    destroyModel(desertPlantModel);

    graphicsInitialized = false;
}
