#include "Engine.h"
#include "Satellite.h"
#include "Particle.h"
#include "Player.h"
#include "Keys.h"


// Function prototypes
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);
void postUpdate(GLFWwindow* window, double tDelta);
void deleteParticles();

// Global Variables
std::bitset<5> keys{ 0x0 };


int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//
	
	// 1. Add Earth object
	addObject("Earth",
		glm::vec2(0.0f, 0.0f),
		0.0f,
		glm::vec2(2.0f, 2.0f),
		"Resources\\Textures\\earth.png");
	

	// 2. Setup satellite objects that orbit the Earth

	// First load the satellite texture from file
	GLuint satelliteTexture = loadTexture("Resources\\Textures\\satellite.png");
	
	// Setup two satellite objects with different orbit radius and speed.
	Satellite* satellite = new Satellite(
		1.5f,	// orbit radius
		0.5f,	// orbit speed
		0.0f,	// orbit angle
		0.0f,	// orientation
		glm::vec2(0.2f, 0.2f), // size
		satelliteTexture); // texture
	
	Satellite* satellite2 = new Satellite(
		1.0f,	// orbit radius
		0.25f,	// orbit speed
		1.0f,	// orbit angle
		0.0f,	// orientation
		glm::vec2(0.3f, 0.3f), // size
		satelliteTexture); // texture

	// Add the satellite objects to the engine so they will be updated and rendered
	addObject("Satellite", satellite);
	addObject("Satellite", satellite2);


	// 3. Setup player
	GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");
	Player* mainPlayer = new Player(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.3f, 0.3f), playerTexture, 0.5f, 45.0f);
	addObject("player", mainPlayer);

	

	//
	// Set callback functions
	//
	setUpdateFunction(postUpdate, false);
	setKeyboardHandler(myKeyboardHandler);


	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}


// Handle update after each object's update has been processed
void postUpdate(GLFWwindow* window, double tDelta) {

	// Get player to track mouse
	
	// Get mouse coords in screen coordinate space
	double xpos, ypos;
	glfwGetCursorPos(window, &xpos, &ypos);
	
	// get window size in screen coordinates (excludes title bar and borders)
	int winWidth = 0, winHeight = 0;
	glfwGetWindowSize(window, &winWidth, &winHeight);

	// normalise (invert y as viewplane y axis direction opposite that of window y axis)
	glm::vec2 normalisedPos = glm::vec2(xpos / (double)winWidth, 1.0f - ypos / (double)winHeight);

	// map to world coords within the viewplane
	glm::vec2 mouseViewplaneCoord = glm::vec2(
		(normalisedPos.x - 0.5f) * getViewplaneWidth(),
		(normalisedPos.y - 0.5f) * getViewplaneHeight()
	);

	if (GameObject2D* player = getObject("player")) {

		// get vector from player's position to mouse cursor in viewplane coords
		glm::vec2 directionToMouse = mouseViewplaneCoord - player->position;

		// set player's orientation to angle of direction vector, so player turns to location of mouse cursor
		player->orientation = std::atan2(directionToMouse.y, directionToMouse.x);
	}
	

	// delete particles that have reached end of life in current frame
	deleteParticles();
}

// Particle deletion
void deleteParticles() {

	GameObjectCollection particles = getObjectCollection("particle");

	for (int i = 0; i < particles.objectCount; i++) {

		Particle* p = (Particle*)particles.objectArray[i];
	
		if (p->isStillAlive() == false) {

			deleteObject(particles.objectArray[i]);
		}
	}
}


// Keyboard handling

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	// Check if the key was just pressed
	if (action == GLFW_PRESS) {

		// now check which key was pressed...
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape is pressed tell GLFW we want to close the window(and quit)
			glfwSetWindowShouldClose(window, true);
			break;

		case GLFW_KEY_W:
			keys[Key::W] = true;
			break;
		case GLFW_KEY_S:
			keys[Key::S] = true;
			break;
		case GLFW_KEY_A:
			keys[Key::A] = true;
			break;
		case GLFW_KEY_D:
			keys[Key::D] = true;
			break;
		}
	}

	// If not pressed, check the key has just been released
	else if (action == GLFW_RELEASE) {

		// handle key release events
		switch (key)
		{

		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;
		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;
		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;
		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;
		}
	}
}
