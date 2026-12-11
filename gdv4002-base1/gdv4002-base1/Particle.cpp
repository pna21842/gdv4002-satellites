#include "Particle.h"

// Constructor
// Note: We use an initialiser list to call the constructor of the base class (GameObject2D) to initialise the attributes we inherit from GameObject2D (position, orientation, size and textureID) before we setup our satellite specific attributes (satelliteOrbitRadius, satelliteOrbitSpeed and satelliteOrbitAngle) in the constructor body.

Particle::Particle(char* initName, glm::vec2 pos, GLuint initTextureID)

	: GameObject2D(pos, 0.0f, glm::vec2(0.05f, 0.05f), initTextureID) // this calls the constructor of the base class (GameObject2D) to initialise the attributes we inherit from GameObject2D (position, orientation, size and textureID)

{
	// Store particle specific attributes
	lifeLeft = 1.0f;
	decayRate = 0.2f; // 0.2 per second so particle lasts 5 seconds

	strcpy_s(name, 16, initName);
}

Particle::~Particle() {
}

void Particle::update(double tDelta) {

	// Update the orbit angle based on the orbit speed and time delta (tDelta) since the last update
	lifeLeft -= decayRate * (float)tDelta;

	// clamp so lifeLeft doesn't go below 0
	if (lifeLeft <= 0.0f) {
		lifeLeft = 0.0f;
	}
}


void Particle::render() {

	// Render objects here...

	glPushMatrix();

	glTranslatef(position.x, position.y, 0.0f);
	glRotatef(glm::degrees(orientation), 0.0f, 0.0f, 1.0f);

	// We want to increase the scale as the particle gets older
	float newScale = 0.05f + (1.0f - lifeLeft)*0.4f;
	glScalef(newScale, newScale, 1.0f);

	if (textureID > 0) {

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, textureID);
	}

	glBegin(GL_TRIANGLE_STRIP);

	

	// particle is white when new and fades to black as it gets older
	glColor4f(lifeLeft, lifeLeft, lifeLeft, lifeLeft);

	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.5f, -0.5f, 0.0f);

	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.5f, -0.5f, 0.0f);

	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.5f, 0.5f, 0.0f);

	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.5f, 0.5f, 0.0f);

	glEnd();

	if (textureID > 0) {

		glDisable(GL_TEXTURE_2D);
	}

	glPopMatrix();
}


float Particle::getLifeLeft() {

	return lifeLeft;
}

bool Particle::isStillAlive() {

	return lifeLeft > 0.0f;
}

char* Particle::getName() {

	return name;
}