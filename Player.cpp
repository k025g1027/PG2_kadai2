#include "Player.h"
#include "Novice.h"

Player::Player()
{
	posX_ = 600;
	posY_ = 560;
	speedX_ = 7;
	speedY_ = 7;
	radius_ = 30;
	isAlive_ = true;
	isShot_ = false;
}

void Player::Update(char* preKeys, char* keys) {

	if (isAlive_) {
		if (keys[DIK_W]) {
			posY_ -= speedY_;
		}

		if (keys[DIK_S]) {
			posY_ += speedY_;
		}

		if (keys[DIK_A]) {
			posX_ -= speedX_;
		}

		if (keys[DIK_D]) {
			posX_ += speedX_;
		}

		if (!preKeys[DIK_SPACE] && keys[DIK_SPACE]) {
			isShot_ = true;
		}
	}
	else {
		posX_ = 600;
		posY_ = 560;
	}
	
}

void Player::Draw() {

	if (isAlive_) {
		Novice::DrawEllipse(posX_, posY_, radius_, radius_, 0.0f, WHITE, kFillModeSolid);
	}
}