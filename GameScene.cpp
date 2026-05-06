#include "GameScene.h"

using namespace KamataEngine;

//====================================
// デストラクタ
//====================================
GameScene::~GameScene() { delete effect_; }

//====================================
// 初期化処理
//====================================
void GameScene::Initialize() {
	effect_ = new Effect();
	effect_->Initialize();
}

//====================================
// 更新処理
//====================================
void GameScene::Update() {

	// --- デバックウィンドウ ---
	ImGui::Begin("Effect Debugger");

	ImGui::Text("--- Layer1 ---");
	ImGui::Checkbox("Show Layer 1", &effect_->isActive_[0]);
	ImGui::Separator();

	ImGui::Text("--- Layer2 ---");
	ImGui::Checkbox("Show Layer 2", &effect_->isActive_[1]);
	ImGui::Separator();

	ImGui::Text("--- Layer3 ---");
	ImGui::Checkbox("Show Layer 3", &effect_->isActive_[2]);
	ImGui::Separator();

	ImGui::Text("--- Layer4 ---");
	ImGui::Checkbox("Show Layer 4", &effect_->isActive_[3]);
	ImGui::Separator();

	ImGui::Text("--- Layer5 ---");
	ImGui::Checkbox("Show Layer 5", &effect_->isActive_[4]);
	ImGui::Separator();

	ImGui::Text("--- Layer6 ---");
	ImGui::Checkbox("Show Layer 6", &effect_->isActive_[5]);
	ImGui::Separator();

	ImGui::Text("--- Layer7 ---");
	ImGui::Checkbox("Show Layer 7", &effect_->isActive_[6]);
	ImGui::Separator();

	// --- 全体ウィンドウ ---
	// 時間的に出来なかったので、全体のウィンドウは作れませんでした。

	ImGui::End();

	effect_->Update();
}

//====================================
// 描画処理
//====================================
void GameScene::Draw() {
	// スプライト描画前処理
	Sprite::PreDraw();

	effect_->Draw();

	// モデル描画後処理
	Model::PostDraw();
}