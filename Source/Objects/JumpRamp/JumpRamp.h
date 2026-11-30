#pragma once

#include "Vector/Vector2.h"
#include "ScreenTransform2D/ScreenTransform2D.h"

/// <summary>
/// ジャンプ台 f(x) = x^3/8 + x^2/4 (0 <= x <= 2)
/// </summary>
class JumpRamp {
public:
	/// --- 形 ---

	// 台の形 f(x) (位置を渡すと高さを返す)
	float f(float x) const;

	// 導関数 f'(x) (位置を渡すと傾きを返す)
	float fPrime(float x) const;

	// x を台の範囲 (0 ~ 2) に収める
	float ClampX(float x) const;

	/// --- 描画 ---

	// 地面・台の曲線・台の端を描く
	void Draw(const ScreenTransform2D& screen, int screenWidth) const;

private:
	// 台の範囲 (m)
	static constexpr float kMinX = 0.0f;
	static constexpr float kMaxX = 2.0f;

	// 台の折れ線の分割数
	static constexpr int kDivision = 200;

	// 線の色
	static constexpr unsigned int kColor = 0xFFFFFFFF;
};

