#pragma once
#include "Vector/Vector2.h"
#include "BezierRoad/BezierRoad.h"

/// <summary>
/// ベジェ曲線の道を走る車 (三角形)
/// </summary>
class Car {
public:
	/// --- 初期化 ---

	// 色を決めて、道の始点に置く
	void Initialize(const BezierRoad& road, unsigned int color);

	/// --- 更新 ---

	// 車A:duration 秒で走り切るように、t を deltaTime / duration ずつ増やす
	void UpdateByTime(const BezierRoad& road, float duration, float deltaTime);

	// 車B:速さ speed (px/s) で走るように、t の増やす量を逆算する
	void UpdateBySpeed(const BezierRoad& road, float speed, float deltaTime);

	/// --- 描画 ---

	// forward に先端を向けた三角形を描く
	void Draw() const;


	/// --- getter / setter ---

	float GetT() const { return t_; }
	float GetMeasuredSpeed() const { return measuredSpeed_; }
	float GetDerivativeLength() const { return derivativeLength_; }

private:
	// t を進めた後の共通処理 (0 に戻す・位置・速さの計測・向き)
	void UpdatePose(const BezierRoad& road, float deltaTime);

	/// --- 状態 ---

	float t_ = 0.0f;                   // 道の上の位置 (0 ~ 1)
	Vector2 position_{0.0f, 0.0f};     // 今の位置 B(t)
	Vector2 prevPosition_{0.0f, 0.0f}; // 前のフレームの位置 (速さの計測用)
	Vector2 forward_{1.0f, 0.0f};      // 進む向き (正規化済み)
	float measuredSpeed_ = 0.0f;       // 測った速さ (px/s)
	float derivativeLength_ = 0.0f;    // |B'(t)|
	unsigned int color_ = 0xFFFFFFFF;  // 色

	/// --- 三角形の大きさ (px) ---

	static constexpr float kFrontLength = 20.0f; // 中心から先端まで
	static constexpr float kBackLength = 12.0f;  // 中心から後ろまで
	static constexpr float kHalfWidth = 12.0f;   // 後ろの半幅
};