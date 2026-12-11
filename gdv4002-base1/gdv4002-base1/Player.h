#pragma once

#include "GameObject2D.h"

class Player : public GameObject2D {

private:
	
	float moveRate; // distance to move per-second
	float turnRate; // angle change per-second

public:

	// Constructor
	Player(
		glm::vec2 postion,
		float orientation,
		glm::vec2 initSize,
		GLuint initTextureID,
		float moveRate,
		float turnRate); // specify turn rate in degrees - we turn this into radians internally in the class.

	// Override the update function we inherited from GameObject2D to update the player's position and orientation based on the keys that were pressed
	virtual void update(double tDelta) override;
};

