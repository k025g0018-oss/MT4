#pragma once

#include "Vector/Vector2.h"
#include "ScreenTransform2D/ScreenTransform2D.h"
#include "JumpRamp/JumpRamp.h"

class Bike {
public:

	/// --- 基本処理 ---

	/// <summary>
	/// 更新処理
	/// A/D で移動し、台の上の位置と向きを計算する
	/// </summary>
	void Update(const char* keys, const JumpRamp& ramp, float deltaTime);

	/// <summary>
	/// 描画処理
	/// 車体 (向きの線) と車輪を描く
	/// </summary>
	/// <param name="screen"></param>
	void Draw(const ScreenTransform2D& screen) const;

	/// --- ImGui ---

	/// <summary>
	/// x・f'(x)・向き を ImGui に表示する
	/// </summary>
	void DrawImGui()const;

private:
	/// --- 状態 ---

	float x_ = 0.0f;               // 横位置 (m)
	float slope_ = 0.0f;           // 今いる位置の傾き f'(x) (微分係数)
	Vector2 position_{0.0f, 0.0f}; // 車体の中心 (x, f(x))
	Vector2 forward_{1.0f, 0.0f};  // 車体の向き (正規化済み)

	/// --- 設定 ---

	static constexpr float kMoveSpeed = 1.0f;          // A/D で動く速さ (m/s)
	static constexpr float kBodyHalfLength = 0.15f;    // 車体の長さの半分 (m)
	static constexpr float kWheelRadius = 10.0f;       // 車輪の半径 (px)
	static constexpr unsigned int kColor = 0xFFAA44FF; // オレンジ

};