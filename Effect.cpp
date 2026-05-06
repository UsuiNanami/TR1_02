#include "Effect.h"
#include "Easing.h"
#include <stdint.h>

using namespace KamataEngine;

//====================================
// デストラクタ
//====================================
Effect::~Effect() {}

//====================================
// 初期化処理
//====================================
void Effect::Initialize() {

	// --- テクスチャの読み込み ---
	textureHandles_[0] = TextureManager::Load("TR_Resources/TR1_1.png");
	textureHandles_[1] = TextureManager::Load("TR_Resources/TR1_2.png");
	textureHandles_[2] = TextureManager::Load("TR_Resources/TR1_3.png");
	textureHandles_[3] = TextureManager::Load("TR_Resources/TR1_4.png");
	textureHandles_[4] = TextureManager::Load("TR_Resources/TR1_5.png");
	textureHandles_[5] = TextureManager::Load("TR_Resources/TR1_6.png");
	textureHandles_[6] = TextureManager::Load("TR_Resources/TR1_7.png");

	// --- スプライトの生成と初期位置の設定 ---
	for (int i = 0; i < 7; i++) {
		sprites_[i] = KamataEngine::Sprite::Create(textureHandles_[i], {0, 0});

		// 画面中央初期位置
		sprites_[i]->SetAnchorPoint({0.5f, 0.5f});
		posX_[i] = 640.0f;
		posY_[i] = 360.0f;

		// 開始座標と目標座標も同じ
		startX_[i] = posX_[i];
		startY_[i] = posY_[i];
		targetX_[i] = posX_[i];
		targetY_[i] = posY_[i];

		// 進行度タイマーは最初は1
		timer_[i] = 1.0f;

		// 最初は表示
		isActive_[i] = true;
		isShake_[i] = true;

		// スケールの初期化
		scale_[0].Start(1.0f, 1.03f, 15, 2);

		scale_[6].Start(1.0f, 1.09f, 15, 0);
	}

	for (int i = 0; i < 7; i++) {
		// 同じテクスチャで3つの実体を作る
		sprites_[i] = Sprite::Create(textureHandles_[i], {0, 0});     // 白用
		spritesRed_[i] = Sprite::Create(textureHandles_[i], {0, 0});  // 赤用
		spritesCyan_[i] = Sprite::Create(textureHandles_[i], {0, 0}); // シアン用

		sprites_[i]->SetAnchorPoint({0.5f, 0.5f});
		spritesRed_[i]->SetAnchorPoint({0.5f, 0.5f});
		spritesCyan_[i]->SetAnchorPoint({0.5f, 0.5f});
	}
}

//====================================
// 更新処理
//====================================
void Effect::Update() {
	for (int i = 0; i < 7; i++) {
		scale_[i].Update();
		shake_[i].Update();
	}

	float currentS0 = scale_[0].GetScale();

	if (currentS0 <= 1.001f) {
		for (int i = 2; i <= 5; i++) {

			shake_[i].Start(5, 30, 0, SHAKE_FULL);
		}
	}
}
//====================================
// 描画処理
//====================================
void Effect::Draw() {

	// スプライト描画前処理
	Sprite::PreDraw();

	// --- スプライトの描画 ---
	for (int i = 0; i < 7; i++) {
		if (isActive_[i] && sprites_[i]) {

			// 現在のスケール値を反映
			float s = scale_[i].GetScale();
			sprites_[i]->SetSize({1280.0f * s, 720.0f * s});

			// 座標
			float drawX = posX_[i] + (float)shake_[i].GetShakeX();
			float drawY = posY_[i] + (float)shake_[i].GetShakeY();

			if (i == 1) { // ちょっとだけ透過
				sprites_[i]->SetPosition({drawX, drawY});
				sprites_[i]->SetColor(Vector4(1.0f, 1.0f, 1.0f, 0.993f));
				sprites_[i]->Draw();

			} else if (i == 2 || i == 3 || i == 4 || i == 5) {
				// 現在のシェイク量
				float sx = (float)shake_[i].GetShakeX();
				float sy = (float)shake_[i].GetShakeY();

				//  赤
				spritesRed_[i]->SetSize({1280.0f * s, 720.0f * s});
				spritesRed_[i]->SetPosition({posX_[i] + sx, posY_[i] + sy}); // 揺らす
				spritesRed_[i]->SetColor(Vector4(1.0f, 0.0f, 0.0f, 1.0f));
				spritesRed_[i]->Draw();

				//  シアン
				spritesCyan_[i]->SetSize({1280.0f * s, 720.0f * s});
				spritesCyan_[i]->SetPosition({posX_[i] - sx, posY_[i] - sy}); // 逆に揺らす
				spritesCyan_[i]->SetColor(Vector4(0.0f, 1.0f, 1.0f, 1.0f));
				spritesCyan_[i]->Draw();

				//  白
				sprites_[i]->SetSize({1280.0f * s, 720.0f * s});
				sprites_[i]->SetPosition({posX_[i], posY_[i]}); // 固定
				sprites_[i]->SetColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
				sprites_[i]->Draw();
			} else {
				// 元の色で描画
				sprites_[i]->SetPosition({drawX, drawY});
				sprites_[i]->SetColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
				sprites_[i]->Draw();
			}
		}
	}

	// スプライト描画後処理
	Sprite::PostDraw();
}