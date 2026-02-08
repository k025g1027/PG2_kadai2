#include "Bullet.h"
#include "Novice.h"

Bullet::Bullet()
{
	posX_ = 0;
	posY_ = 0;
	speedX_ = 15;
	speedY_ = 15;
	radius_ = 10;
	isActive_ = false;
}

void Bullet::Update() {

	if (isActive_) {
		posY_ -= speedY_;

		if (posY_ - radius_ <= 0 || posY_ + radius_ >= 720) {
			isActive_ = false;
		}
	}




}

void Bullet::Draw() {

	if (isActive_) {
		Novice::DrawEllipse(posX_, posY_, radius_, radius_, 0.0f, BLUE, kFillModeSolid);
	}
}
