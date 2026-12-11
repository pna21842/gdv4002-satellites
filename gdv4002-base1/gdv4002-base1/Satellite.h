#pragma once

#include "GameObject2D.h"

class Satellite : public GameObject2D {

private:

	// Note: Since we inherit from GameObject2D we already have the position, orientation, size and textureID attributes we inherit from GameObject2D (checkout GameObject2D.h to see these).
	
	// Additional attributes specific to the satellite to model its orbit around the Earth
	
	// Distance from the Earth
	float satelliteOrbitRadius;

	// How fast the satellite orbits the Earth (radians per second)
	float satelliteOrbitSpeed;	

	// Current angle of the satellite in its orbit (radians)
	float satelliteOrbitAngle;

	// per-satellite spawn time and counter - used to generate particles from each satellite
	float particleSpawnTime;
	float particleSpawnCounter;

	// class attribute for counter ID number (shared by ALL satellite instances so we don't end up creating particles with overlapping names)
	static int particleCounter;

public:

	// Constructor
	Satellite(
		float initOrbitRadius,
		float initOrbitSpeed,
		float initOrbitAngle,
		float initOrientation,
		glm::vec2 initSize,
		GLuint initTextureID);

	// Override the update function we inherited from GameObject2D to update the satellite's position based on its orbit around the Earth
	virtual void update(double tDelta) override;
};

