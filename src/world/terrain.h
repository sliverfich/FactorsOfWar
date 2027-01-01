#pragma once

#ifndef FOW_TERRAIN_H
#define FOW_TERRAIN_H

#include <cstdint>
#include <unordered_map>
#include <vector>
#include "../engine/util.h"
#include "../graphics/mesh.h"
#include "../graphics/model.h"
#include "../graphics/shader.h"

enum class Biome {
    Plains,
    Mountain,
    Coast,
    Desert,
    NoMansLand
};

inline const char* biomeName(Biome biome) {
    switch (biome) {
        case Biome::Plains:     return "Plains";
        case Biome::Mountain:   return "Mountain";
        case Biome::Coast:      return "Coast";
        case Biome::Desert:     return "Desert";
        case Biome::NoMansLand: return "No Man's Land";
    }
    return "Unknown";
}

enum class ResourceType {
    Wood,
    Stone,
    Iron,
    Coal,
    Food,
    Gold
};

struct BiomeWeights {
    float plains = 0.0f;
    float mountain = 0.0f;
    float coast = 0.0f;
    float desert = 0.0f;
    float noMansLand = 0.0f;
    float ocean = 0.0f;
};

struct ResourceNode {
    ResourceType type = ResourceType::Wood;
    Biome biome = Biome::Plains;
    glm::vec3 position = glm::vec3(0.0f);
    float scale = 1.0f;
    float rotationY = 0.0f;
    int amount = 100;
};

struct ChunkCoord {
    int x = 0;
    int z = 0;

    bool operator==(const ChunkCoord& other) const {
        return x == other.x && z == other.z;
    }
};

struct ChunkCoordHash {
    size_t operator()(const ChunkCoord& c) const {
        uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(c.x)) << 32) ^
                       static_cast<uint64_t>(static_cast<uint32_t>(c.z));
        key = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL;
        key = (key ^ (key >> 27)) * 0x94d049bb133111ebULL;
        return static_cast<size_t>(key ^ (key >> 31));
    }
};

struct TerrainChunk {
    ChunkCoord coord;
    Mesh mesh;
    std::vector<ResourceNode> nodes;
};

struct Terrain {
    // Skyrim-scale world: 6144 m x 6144 m (~37.75 km^2), 48 x 48 chunks of 128 m
    static constexpr float WORLD_HALF_SIZE = 3072.0f;
    static constexpr float WORLD_SIZE = WORLD_HALF_SIZE * 2.0f;
    static constexpr float CHUNK_SIZE = 128.0f;
    static constexpr int CHUNKS_PER_SIDE = 48;
    static constexpr int CHUNK_QUADS = 16;
    static constexpr int MIN_CHUNK = -24;
    static constexpr int MAX_CHUNK = 23;
    static constexpr int LOAD_RADIUS = 5;
    static constexpr int UNLOAD_RADIUS = 6;
    static constexpr int OVERVIEW_QUADS_PER_CHUNK = 4;
    static constexpr int OVERVIEW_QUADS = CHUNKS_PER_SIDE * OVERVIEW_QUADS_PER_CHUNK; // 192 (32 m step)
    static constexpr float SKIRT_DEPTH = 6.0f;
    static constexpr float WATER_HALF_SIZE = 1408.0f;
    static constexpr int WATER_QUADS = 48;
    static constexpr float SEA_LEVEL = 0.0f;
    static constexpr float NODE_RENDER_RADIUS = 540.0f;
    static constexpr float SPAWN_CLEAR_RADIUS = 18.0f;
    static constexpr int MAP_GRID = 256;

    uint32_t seed = 1453u;
    std::vector<BiomeWeights> mapGrid; // MAP_GRID * MAP_GRID blurred weights from assets/map.png
    bool mapLoaded = false;

    std::unordered_map<ChunkCoord, TerrainChunk, ChunkCoordHash> chunks;
    Mesh overviewMesh;
    std::vector<uint32_t> overviewIndices;
    Mesh waterMesh;

    // Shared unit models for lightweight resource node rendering
    Model trunkModel;
    Model canopyModel;
    Model pineCanopyModel;
    Model stoneModel;
    Model ironModel;
    Model coalModel;
    Model goldModel;
    Model foodModel;
    Model desertPlantModel;

    bool graphicsInitialized = false;

    explicit Terrain(uint32_t worldSeed = 1453u);

    // Load baseline biome/coastline layout from an RGB map image (defaults to assets/map.png)
    bool loadBaselineMap(const char* filepath = "assets/map.png");

    // Pure procedural sampling (usable headless without an OpenGL context)
    static float cellSize();
    static ChunkCoord worldToChunk(float x, float z);
    static bool isValidChunk(int cx, int cz);

    BiomeWeights getBiomeWeights(float x, float z) const;
    Biome getBiome(float x, float z) const;
    float sampleHeight(float x, float z) const;
    glm::vec3 sampleNormal(float x, float z) const;
    glm::vec4 sampleColor(float x, float z, float height, const glm::vec3& normal, const BiomeWeights& weights) const;
    float getMeshHeight(float x, float z) const;

    void buildChunkGeometry(int cx, int cz, std::vector<Vertex>& outVerts, std::vector<uint32_t>& outInds) const;
    void buildOverviewGeometry(std::vector<Vertex>& outVerts, std::vector<uint32_t>& outInds) const;
    void buildOverviewIndices(std::vector<uint32_t>& outInds) const;
    void buildWaterGeometry(std::vector<Vertex>& outVerts, std::vector<uint32_t>& outInds) const;
    std::vector<ResourceNode> generateChunkNodes(int cx, int cz) const;

    // GPU lifecycle and streaming
    void init(const glm::vec3& startPos, const char* mapPath = "assets/map.png");
    void update(const glm::vec3& focusPos, int maxNewChunksPerUpdate = 6);
    void renderOpaque(GLint modelUniformLoc, const glm::vec3& focusPos) const;
    void renderWater(
        Shader& waterShader,
        const glm::mat4& view,
        const glm::mat4& projection,
        const glm::vec3& cameraPos,
        const glm::vec3& lightPos,
        const glm::vec3& lightColor,
        const glm::vec3& fogColor,
        float fogStart,
        float fogEnd,
        float timeSeconds) const;
    void destroy();

private:
    void initSharedModels();
    void loadChunk(const ChunkCoord& coord);
    void uploadOverviewIndices();
    void drawNode(const ResourceNode& node, GLint modelUniformLoc) const;
};

#endif
