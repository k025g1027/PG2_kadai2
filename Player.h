#pragma once
class Player
{
public:

	//コンストラクタ
	Player();

	int GetPosX() { return posX_; }
	int GetPosY() { return posY_; }
	int GetSpeedX() { return speedX_; }
	int GetSpeedY() { return speedY_; }
	int GetRadius() { return radius_; }

	int GetisAlive() { return isAlive_; }
	int GetisShot() { return isShot_; }

	void SetisAlive(int isAlive) { isAlive_ = isAlive; }
	void SetisShot(int isShot) { isShot_ = isShot; }

	void Update(char* preKeys,char* keys);
	void Draw();

private:
	int posX_;
	int posY_;
	int speedX_;
	int speedY_;
	int radius_;
	int isAlive_;
	int isShot_;
};