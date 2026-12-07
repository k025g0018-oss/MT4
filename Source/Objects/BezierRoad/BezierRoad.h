#pragma once

#include "Vector/Vector2.h"

/// <summary>
/// 2次ベジェ曲線の道と、その上の点・進む向き
/// </summary>
class BezierRoad {
public:
	/// --- 更新 ---

	// ImGui で t と p1 を動かし、B(t) と B'(t) を計算・表示する
	void Update();

	/// --- 描画 ---

	// 道・向きの線・点を描く
	void Draw() const;

	/// <summary>
	/// 道だけを描く
	/// </summary>
	void DrawRoad() const;

	/// --- 曲線の計算 ---

	/// <summary>
	/// t を渡すと、道の上の位置 B(t) を返す
	/// </summary>
	/// <param name="t"></param>
	/// <returns></returns>
	Vector2 PositionAt(float t)const;

	/// <summary>
	/// t を渡すと、その位置の接線ベクトル B'(t) を返す
	/// </summary>
	/// <param name="t"></param>
	/// <returns></returns>
	Vector2 DerivativeAt(float t)const;

private:
	/// --- 制御点 (画面座標、y は下向き) ---

	Vector2 p0_{200.0f, 570.0f};  // 始点
	Vector2 p1_{800.0f, 70.0f};   // 制御点 (ImGui で動かす)
	Vector2 p2_{1080.0f, 570.0f}; // 終点

	/// --- 状態 ---

	float t_ = 0.0f;                   // 曲線上の位置 (0 ~ 1)
	Vector2 position_{0.0f, 0.0f};     // B(t)
	Vector2 derivative_{0.0f, 0.0f};   // B'(t)

	/// --- 設定 ---

	// 道を何本の線で描くか
	static constexpr int kRoadSegments = 100;

	// 向きの線の長さ (px)
	static constexpr float kTangentLength = 120.0f;

	// 点の半径 (px)
	static constexpr float kPointRadius = 8.0f;

	// p1 を動かせる範囲
	static constexpr float kP1MinX = 400.0f;
	static constexpr float kP1MaxX = 880.0f;
	static constexpr float kP1MinY = 20.0f;
	static constexpr float kP1MaxY = 570.0f;

	// 色
	static constexpr unsigned int kColorRoad = 0xFFFFFFFF;
	static constexpr unsigned int kColorTangent = 0xFF4444FF;
	static constexpr unsigned int kColorPoint = 0xFFAA44FF;
};