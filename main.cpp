#include <Novice.h>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"

enum Scene {
	TITLE,
	GAME,
};

const char kWindowTitle[] = "PG2_評価課題2";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	Player* player = new Player();

	Enemy* enemy = new Enemy();

	Bullet* bullet = new Bullet();

	int playerRespawnTimer = 0;
	int playerRespawnTimerMax = 120;

	int enemyRespawnTimer = 0;
	int enemyRespawnTimerMax = 120;

	Scene scene;
	scene = TITLE;
	

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		switch (scene) {
			case TITLE:
			if (!preKeys[DIK_SPACE] && keys[DIK_SPACE]) {
				scene = GAME;
			}
			Novice::ScreenPrintf(550, 340, "PRESS SPACE TO START");
			Novice::DrawBox(0, 0, 1280, 720, 0.0f, BLACK, kFillModeSolid);
			break;

			case GAME:
				///
				/// ↓更新処理ここから
				///

				player->Update(preKeys, keys);
				enemy->Update();
				bullet->Update();

				// プレイヤーとエネミーの当たり判定処理
				float distX = (float)enemy->GetPosX() - (float)player->GetPosX();
				float distY = (float)enemy->GetPosY() - (float)player->GetPosY();
				float dist = (distX * distX) + (distY * distY);
				int radius = enemy->GetRadius() + player->GetRadius();
				if (dist <= radius * radius) {
					player->SetisAlive(false);
				}
				// プレイヤーのリスポーン処理
				if (!player->GetisAlive()) {
					playerRespawnTimer++;
					if (playerRespawnTimer >= playerRespawnTimerMax) {
						player->SetisAlive(true);
						playerRespawnTimer = 0;
					}
				}
				// 弾とエネミーの当たり判定処理
				enemy->SetisSearch(false);
				if (bullet->GetisActive()) {

					// 弾の当たり判定処理
					float bulletDistX = (float)enemy->GetPosX() - (float)bullet->GetPosX();
					float bulletDistY = (float)enemy->GetPosY() - (float)bullet->GetPosY();
					float bulletDist = (bulletDistX * bulletDistX) + (bulletDistY * bulletDistY);
					
					int hitRadius = enemy->GetRadius() + bullet->GetRadius();
					
					if (bulletDist <= hitRadius * hitRadius) {
						enemy->SetisAlive(false);
						bullet->SetisActive(false);
					}
					// エネミーの探索処理
					int searchRadius = hitRadius + 100;
					if (bulletDist <= searchRadius * searchRadius) {
						enemy->SetisSearch(true);
					}
					else {
						enemy->SetisSearch(false);
					}
				}
				// エネミーのリスポーン処理
				if (!enemy->GetisAlive()) {
					enemyRespawnTimer++;
					if (enemyRespawnTimer >= enemyRespawnTimerMax) {
						enemy->SetisAlive(true);
						enemyRespawnTimer = 0;
					}
				}
				// 弾の発射処理
				if (player->GetisShot()) {
					bullet->SetPosX(player->GetPosX());
					bullet->SetPosY(player->GetPosY());
					bullet->SetisActive(true);
					player->SetisShot(false);
				}
				


				///
				/// ↑更新処理ここまで
				///

				///
				/// ↓描画処理ここから
				///
				bullet->Draw();

				player->Draw();

				enemy->Draw();

				///
				/// ↑描画処理ここまで
				///

				break;
		}

		
		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}