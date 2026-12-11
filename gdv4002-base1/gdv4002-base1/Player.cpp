#include "Player.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(
	glm::vec2 pos,
	float orientation,
	glm::vec2 initSize,
	GLuint initTextureID,
	float moveRate,
	float turnRate)
	: GameObject2D(pos, orientation, initSize, initTextureID)
{
	this->moveRate = moveRate;
	this->turnRate = glm::radians(turnRate);
}

// Override the update function we inherited from GameObject2D to update the satellite's position based on its orbit around the Earth
void Player::update(double tDelta)
{
	if (keys[Key::W]==true) {

		float xDirection = cosf(orientation);
		float yDirection = sinf(orientation);
		
		// This updates the position of the player based on the direction they're facing.
		// The direction vector moveVector has unit length (1.0) but we scale this to get the correct speed
		glm::vec2 moveVector = glm::vec2(xDirection, yDirection);
		position += moveVector * (moveRate * (float)tDelta);

		// Note: These lines do the same job but show each component (x, y) updated separately
		//position.x += xDirection * (moveRate * (float)tDelta);
		//position.y += yDirection * (moveRate * (float)tDelta);
	}

	if (keys[Key::S] == true) {

		// Similar to the w key press handler above, but moveVector incorporates cos and sin functions directly rather than storing the results in separate xDirection and yDirection variables
		glm::vec2 moveVector = glm::vec2(cosf(orientation), sinf(orientation));
		position += moveVector * (moveRate * (float)tDelta);
	}

	if (keys[Key::A] == true) {

		// Change the player orientation by 'turnRate' radians per second
		orientation += turnRate * tDelta;
	}

	if (keys[Key::D] == true) {

		orientation -= turnRate * tDelta;
	}

	

	


}

