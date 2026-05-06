#include "Scale.h"
#include "Easing.h"

// 最初は等倍で初期化
Scale::Scale() : startScale_(1.0f), targetScale_(1.0f), currentScale_(1.0f), timer_(0), counter_(0), selectEasing_(0) {}

void Scale::Start(float start, float target, int32_t timer, int32_t selectEasing) {
	startScale_ = start;          // 開始時の大きさ
	targetScale_ = target;        // 最終的な大きさ
	timer_ = timer;               // アニメーションにかける時間
	counter_ = timer;             // カウントダウン開始
	selectEasing_ = selectEasing; // イージングの種類

	// 開始直後の値をセット
	currentScale_ = start;
}

void Scale::Update() {
	// カウンターが残っている間はアニメーションを続ける
	if (counter_ > 0) {
		           //0.0 → 1.0 増えていく          (1.0 → 0.0 に減っていく)
		float rate = 1.0f - (static_cast<float>(counter_) / static_cast<float>(timer_)); 
		float easedRate = Easing::GetValue(selectEasing_, rate); // イージングを適用

		// 開始値と目標値の間をイージングに従って補間
		currentScale_ = startScale_ + (targetScale_ - startScale_) * easedRate;

		counter_--;
	} else {
		// 終わったら往復させる
		float oldStart = startScale_;
		startScale_ = targetScale_;
		targetScale_ = oldStart;

		counter_ = timer_; // 再スタート
	}
}