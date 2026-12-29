#pragma once

#ifndef FOW_ENGINE_CPP
#define FOW_ENGINE_CPP
#include "engine.h"

static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // Resize viewport to actual framebuffer size (handles HiDPI)
    glViewport(0, 0, width, height);

    // Update stored aspect ratio if Engine is the window user pointer
    Engine* e = static_cast<Engine*>(glfwGetWindowUserPointer(window));
    if (e && height != 0) {
        e->settings.aspect = static_cast<float>(width) / static_cast<float>(height);
    }
}

Engine::Engine() : input(Input{}), settings(Settings{}), clock(Clock{}) {

}

int Engine::init() {
	if (!glfwInit()) return -1;
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	monitor = glfwGetPrimaryMonitor();

	window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "FOW", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		return -1;
	}

	
	if (monitor)
	{
		const GLFWvidmode* mode = glfwGetVideoMode(monitor);
		if (mode)
		{
			// Calculate top-left coordinates for centering
			int xpos = (mode->width - WINDOW_WIDTH) / 2;
			int ypos = (mode->height - WINDOW_HEIGHT) / 2;
			glfwSetWindowPos(window, xpos, ypos);
		}
	}

	glfwMakeContextCurrent(window);

	// Ensure callbacks and user pointer are set so framebuffer callback can update aspect
	glfwSetWindowUserPointer(window, this);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// Set viewport to actual framebuffer size (important on HiDPI displays)
	int fbw = 0, fbh = 0;
	
	glfwGetFramebufferSize(window, &fbw, &fbh);
	if (fbw == 0 || fbh == 0) {
	    // fall back to window size if framebuffer query fails
	    glfwGetWindowSize(window, &fbw, &fbh);
	}
	glViewport(0, 0, fbw, fbh);
	// Update aspect to match framebuffer
	if (fbh != 0) settings.aspect = static_cast<float>(fbw) / static_cast<float>(fbh);

	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK)
	{
		std::cout << "GLEW init failed\n";
		return -1;
	}

	glEnable(GL_DEPTH_TEST);
	glfwSwapInterval(1);
	//stbi_set_flip_vertically_on_load(true);

	// Create shader and get sources
	Shader basicDarkShader;
	basicDarkShader.addSource(loadShaderSource("assets/basicDark.vert"), GL_VERTEX_SHADER);
	basicDarkShader.addSource(loadShaderSource("assets/basicDark.frag"), GL_FRAGMENT_SHADER);
	basicDarkShader.link();
	shaders["basicDark"] = std::move(basicDarkShader);

	Shader basicLightShader;
	basicLightShader.addSource(loadShaderSource("assets/basicLight.vert"), GL_VERTEX_SHADER);
	basicLightShader.addSource(loadShaderSource("assets/basicLight.frag"), GL_FRAGMENT_SHADER);
	basicLightShader.link();
	shaders["basicLight"] = std::move(basicLightShader);

	Shader skyboxShader;
	skyboxShader.addSource(loadShaderSource("assets/skybox.vert"), GL_VERTEX_SHADER);
	skyboxShader.addSource(loadShaderSource("assets/skybox.frag"), GL_FRAGMENT_SHADER);
	skyboxShader.link();
	shaders["skybox"] = std::move(skyboxShader);

	Shader transparentShader;
	transparentShader.addSource(loadShaderSource("assets/transparent.vert"), GL_VERTEX_SHADER);
	transparentShader.addSource(loadShaderSource("assets/transparent.frag"), GL_FRAGMENT_SHADER);
	transparentShader.link();
	shaders["transparent"] = std::move(transparentShader);

	Shader waterShader;
	waterShader.addSource(loadShaderSource("assets/water.vert"), GL_VERTEX_SHADER);
	waterShader.addSource(loadShaderSource("assets/water.frag"), GL_FRAGMENT_SHADER);
	waterShader.link();
	shaders["water"] = std::move(waterShader);

	clock.reset();
	
	input.init(window);
	world = World();
	std::cout << "Controls: Mouse look | WASD move | Space up/jump | Left Shift down | F toggle Fly/Walk | ESC release cursor | Click capture cursor\n";
	return 1;
}
// TASK Add GameMode, GameInstance, Pawn and Actor Class, PlayerState
int Engine::run() {
	Player player1;
	player1.camera.setAspect(settings.aspect);
	player1.init();

	Controller playerController;
	playerController.possess(&player1);
	
	input.setGameplayMode(player1.isFlying ? InputContext::Flying : InputContext::Walking);

	input.bindCallback(ActionID::Walk, [&player1, this](float x, float y) {
		player1.walk(glm::vec3(x, 0.0f, y), this->clock.tickDeltaTime);
	});
	input.bindCallback(ActionID::Jump, [&player1, this](float val) {
		player1.moveVertical(val, this->clock.tickDeltaTime);
	});
	input.bindCallback(ActionID::Prone, [&player1, this](float val) {
		player1.moveVertical(val, this->clock.tickDeltaTime);
	});
	input.bindCallback(ActionID::Fly, [&player1, this](float x, float y) {
		player1.walk(glm::vec3(x, 0.0f, y), this->clock.tickDeltaTime);
	});
	input.bindCallback(ActionID::FlyVertical, [&player1, this](float val) {
		player1.moveVertical(val, this->clock.tickDeltaTime);
	});
	input.bindBoolCallback(ActionID::ToggleFly, [&player1, this](bool pressed) {
		if (!pressed) return;
		player1.toggleFlyMode();
		this->input.setGameplayMode(player1.isFlying ? InputContext::Flying : InputContext::Walking);
	});

	// Reusable skybox: bright sky blue RGB(145, 237, 255)
	Sky sky;
	sky.initFromRGB(145, 237, 255);

	// Reusable scene objects: red cube resting on a flat green ground plane
	world.addEntity(Entity::createCube("RedCube", glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), Color::Red));
	world.addEntity(Entity::createPlane("GroundPlane", glm::vec3(0.0f, -1.0f, 0.0f), glm::vec2(50.0f, 50.0f), Color::Green));

	glm::vec3 sceneLightPos(6.0f, 12.0f, 8.0f);

	// Gets the location of a variable within the currently bound OpenGL shader program
	GLint lightPosition = glGetUniformLocation(shaders["basicLight"].program, "lightPos");
	GLint lightColor = glGetUniformLocation(shaders["basicLight"].program, "lightColor");

	GLint basicLightModel = glGetUniformLocation(shaders["basicLight"].program, "model");
	GLint basicLightView = glGetUniformLocation(shaders["basicLight"].program, "view");
	GLint basicLightProjection = glGetUniformLocation(shaders["basicLight"].program, "projection");

	while (!glfwWindowShouldClose(window)) {
		// INPUT & FIXED-TICK UPDATE
		clock.update();
		int ticksProcessed = 0;
		while (clock.isNewTick(settings.TPS) && ticksProcessed < 5) {
			input.process(window, &settings, clock.tickDeltaTime);

			// Update camera look from accumulated mouse delta
			player1.look(input.mouse.xOffset, input.mouse.yOffset);

			// Update world physics/collisions and player state
			world.update(clock.tickDeltaTime);
			player1.update(clock.tickDeltaTime, world);

			++ticksProcessed;
		}

		// RENDER
		if (clock.isNewFrame(settings.FPS)) {
			if (player1.camera.aspect != settings.aspect) {
				player1.camera.setAspect(settings.aspect);
			}

			world.render();

			shaders["basicLight"].use();

			// Upload shared camera & lighting uniforms BEFORE drawing objects
			glUniformMatrix4fv(basicLightView, 1, GL_FALSE, glm::value_ptr(player1.camera.view));
			glUniformMatrix4fv(basicLightProjection, 1, GL_FALSE, glm::value_ptr(player1.camera.projection));
			glUniform3fv(lightPosition, 1, glm::value_ptr(sceneLightPos));
			glUniform3f(lightColor, 1.0f, 1.0f, 1.0f);

			// Render reusable Entities
			for (Entity& entity : world.entities) {
				glm::mat4 modelMat = entity.getModelMatrix();
				glUniformMatrix4fv(basicLightModel, 1, GL_FALSE, glm::value_ptr(modelMat));
				entity.render();
			}

			// Render standalone Models (if any were added directly)
			for (Model& model : world.models) {
				glm::mat4 modelMat = model.getModelMatrix();
				glUniformMatrix4fv(basicLightModel, 1, GL_FALSE, glm::value_ptr(modelMat));
				model.render();
			}

			// Render skybox last with GL_LEQUAL so occluded pixels skip fragment shading
			sky.render(shaders["skybox"], player1.camera.view, player1.camera.projection);

			glfwSwapBuffers(window);
			clock.save();
		}
		glfwPollEvents();
	}

	sky.destroy();
	return 1;
}

void Engine::end() {
	glfwTerminate();
}
#endif