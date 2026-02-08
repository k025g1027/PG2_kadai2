#pragma once
class Enemy
{
public:

	//コンストラクタ
	Enemy();

	int GetPosX() { return posX_; }
	int GetPosY() { return posY_; }
	int GetSpeedX() { return speedX_; }
	int GetSpeedY() { return speedY_; }
	int GetRadius() { return radius_; }

	int GetisAlive() { return isAlive_; }
	int GetisSearch() { return isSearch_; }

	void SetisAlive(int isAlive) { isAlive_ = isAlive; }
	void SetisSearch(int isSearch) { isSearch_ = isSearch; }

	void Update();
	void Draw();

private:
	int posX_;
	int posY_;
	int speedX_;
	int speedY_;
	int dir_;
	int radius_;
	int isAlive_;
	int isSearch_;
};