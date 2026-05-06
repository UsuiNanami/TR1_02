#pragma once
#include "KamataEngine.h"
#include "Scale.h" // スケールクラス
#include "Shake.h" // シェイククラス

class Effect {
public:
	Effect() = default;
	~Effect();

	void Initialize();
	void Update();
	void Draw();

	bool isActive_[6]; // 画像の表示・非表示
	float glitchStrength_ = 10.0f; // グリッチの強さ

private:
	// テクスチャハンドル
	uint32_t textureHandles_[7];

	KamataEngine::Sprite* sprites_[7] = {nullptr};     // 白用
	KamataEngine::Sprite* spritesRed_[7] = {nullptr};  // 赤用
	KamataEngine::Sprite* spritesCyan_[7] = {nullptr}; // シアン用


	float posX_[7]; // 画像の中心座標
	float posY_[7];
	float startX_[7]; // 画像の開始座標
	float startY_[7];
	float targetX_[7]; // 画像の目標座標
	float targetY_[7];
	float timer_[7]; // 進行度タイマー
	bool isShake_[7]; // シェイクさせるかどうか



	Shake noiseShake_[7]; // ノイズシェイク
	// エフェクトの種類ごとにシェイクとスケールを用意
	Shake shake_[7];
	Scale scale_[7];

};
