#include "JumpRamp.h"

#include <algorithm>

///// ----- 形 ----- /////

// f(x) = x^3/8 + x^2/4
float JumpRamp::f(float x) const {
	return 0.125f * x * x * x + 0.25f * x * x;
}

// 手で微分した f'(x) = 3x^2/8 + x/2
// x^3/8 → (1/8) * 3x^2 = 0.375x^2
// x^2/4 → (1/4) * 2x   = 0.5x
float JumpRamp::fPrime(float x) const {
	return 0.375f * x * x + 0.5f * x;
}

// 範囲外に出ないように 0 ~ 2 に収める
float JumpRamp::ClampX(float x) const {
	return (std::clamp)(x, kMinX, kMaxX);
}

///// ----- ===== ----- /////

///// ----- 描画 ----- /////

void JumpRamp::Draw(const ScreenTransform2D& screen, int screenWidth) const {

	/// --- 地面 (y = 0 の横線、画面の端から端まで) ---

	Novice::DrawLine(
		0, static_cast<int>(screen.origin.y),
		screenWidth, static_cast<int>(screen.origin.y),
		kColor
	);

	/// --- 台の曲線 ---

	for (int i = 0; i < kDivision; ++i) {
		// i 番目と i+1 番目の x を 0 ~ 2 で等間隔に作る
		float x0 = kMinX + (kMaxX - kMinX) * (static_cast<float>(i) / kDivision);
		float x1 = kMinX + (kMaxX - kMinX) * (static_cast<float>(i + 1) / kDivision);

		// 2点 (x0, f(x0)) と (x1, f(x1)) を線でつなぐ
		screen.DrawLine({x0, f(x0)}, {x1, f(x1)}, kColor);
	}

	/// --- 台の端 (x = 2 の縦線) ---

	screen.DrawLine({kMaxX, f(kMaxX)}, {kMaxX, 0.0f}, kColor);
}

///// ----- ===== ----- /////