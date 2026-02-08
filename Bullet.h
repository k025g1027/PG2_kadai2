#pragma once
class Bullet
{
public:

	//コンストラクタ
	Bullet();

	int GetPosX() { return posX_; }
	int GetPosY() { return posY_; }
	int GetSpeedX() { return speedX_; }
	int GetSpeedY() { return speedY_; }
	int GetRadius() { return radius_; }

	int GetisActive() { return isActive_; }

	void SetPosX(int PosX) { posX_ = PosX; }
	void SetPosY(int PosY) { posY_ = PosY; }

	void SetisActive(int isActive) { isActive_ = isActive; }

	void Update();
	void Draw();

private:
	int posX_;
	int posY_;
	int speedX_;
	int speedY_;
	int radius_;
	int isActive_;
};