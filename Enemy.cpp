#include "Enemy.h"
#include "Novice.h"

Enemy::Enemy()
{
	posX_ = 100;
	posY_ = 160;
	speedX_ = 5;
	speedY_ = 5;
	dir_ = 1;
	radius_ = 20;
	isAlive_ = true;
	isSearch_ = false;
}

void Enemy::Update() {

	if (isAlive_) {
		posX_ += dir_ * speedX_;

		if (posX_ - radius_ <= 0) {
			posX_ = 1 + radius_;
			dir_ *= -1;
		}

		if (posX_ + radius_ >= 1280) {
			posX_ = 1280 - radius_;
			dir_ *= -1;
		}

		if (isSearch_) {
			speedX_ = 20;
		}
		else {
			speedX_ = 5;
		}

	}


}

void Enemy::Draw() {

	if (isAlive_) {
		Novice::DrawEllipse(posX_, posY_, radius_, radius_, 0.0f, RED, kFillModeSolid);
	}
}
