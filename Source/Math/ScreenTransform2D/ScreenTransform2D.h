#pragma once

#include <Novice.h>

#include "Vector/Vector2.h"

/// <summary>
/// ワールド座標(m, y上向き) と スクリーン座標(px, y下向き) の変換
/// </summary>
struct ScreenTransform2D {
	Vector2 origin;       // ワールド原点 (0, 0) を置く画面位置 (px)
	float pixelsPerMeter; // 1m を何 px で描くか

	/// --- 座標変換 ---

	// ワールド → スクリーン
	Vector2 ToScreen(const Vector2& world) const {

		return {
			// 横:origin.x + 240x
			origin.x + world.x * pixelsPerMeter,
			// 縦:origin.y - 240y (画面の y は下向きなので引き算)
			origin.y - world.y * pixelsPerMeter
		};
	}

	/// --- 描画 ---

	// ワールド座標の 2 点を結ぶ線を描く
	void DrawLine(const Vector2& start, const Vector2& end, unsigned int color) const {

		Vector2 s = ToScreen(start);
		Vector2 e = ToScreen(end);

		Novice::DrawLine(
			static_cast<int>(s.x), static_cast<int>(s.y),
			static_cast<int>(e.x), static_cast<int>(e.y),
			color
		);
	}

	// ワールド座標に円を描く (半径は px で指定)
	void DrawCircle(const Vector2& center, float radiusPx, unsigned int color) const {

		Vector2 s = ToScreen(center);

		Novice::DrawEllipse(
			static_cast<int>(s.x), static_cast<int>(s.y),
			static_cast<int>(radiusPx), static_cast<int>(radiusPx),
			0.0f, color, kFillModeSolid
		);
	}
};