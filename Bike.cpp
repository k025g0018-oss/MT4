#include "Bike.h"
#include <Novice.h>
#include <imgui.h>

///// ----- 更新 ----- /////

void Bike::Update(const char* keys, const JumpRamp& ramp, float deltaTime) {

	/// --- A / D で左右に動かす ---

	// D:右へ (登る)
	if (keys[DIK_D]) {
		x_ += kMoveSpeed * deltaTime;
	}

	// A:左へ (下る)
	if (keys[DIK_A]) {
		x_ -= kMoveSpeed * deltaTime;
	}

	// 0 <= x <= 2 の外に出ないようにする
	x_ = ramp.ClampX(x_);

	/// --- 台の上の位置と向き (毎フレーム作り直す) ---

	// 位置は (x, f(x))
	position_ = {x_, ramp.f(x_)};

	// 導関数に今の位置を入れる → 微分係数 (この位置の傾き)
	slope_ = ramp.fPrime(x_);

	// (1, f'(x)) を正規化して車体の向きにする
	forward_ = Vector2::Normalize({1.0f, slope_});
}

///// ----- ===== ----- /////

///// ----- 描画 ----- /////

void Bike::Draw(const ScreenTransform2D& screen) const {

	/// --- 車輪の位置 ---

	// 後輪:位置から後ろへ
	Vector2 back = position_ - forward_ * kBodyHalfLength;

	// 前輪:位置から前へ
	Vector2 front = position_ + forward_ * kBodyHalfLength;

	/// --- 描画 ---

	// 車体 (2つの車輪をつなぐ向きの線)
	screen.DrawLine(back, front, kColor);

	// 車輪
	screen.DrawCircle(back, kWheelRadius, kColor);
	screen.DrawCircle(front, kWheelRadius, kColor);
}

void Bike::DrawImGui() const {
	ImGui::Begin("Jump Ramp");

	ImGui::Text("A / D : move");
	ImGui::Separator();

	ImGui::Text("x: %.3f", x_);
	ImGui::Text("f'(x): %.3f", slope_);
	ImGui::Text("Forward: (%.3f, %.3f)", forward_.x, forward_.y);

	ImGui::End();
}

///// ----- ===== ----- /////