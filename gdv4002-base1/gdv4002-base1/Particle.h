#pragma once

#include "GameObject2D.h"

class Particle : public GameObject2D {

private:

	float		lifeLeft;
	float		decayRate;
	char		name[16]; // Note: We don't need the name, but it's here to debug particle deletion order

public:

	// Constructor
	Particle(char* initName, glm::vec2 pos, GLuint initTextureID = 0);
	~Particle();

	// Override the update function we inherited from GameObject2D to update the satellite's position based on its orbit around the Earth
	virtual void update(double tDelta) override;

	virtual void render() override;

	float getLifeLeft();
	bool isStillAlive();
	char* getName();
};
