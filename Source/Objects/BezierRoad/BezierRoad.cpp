#include "BezierRoad.h"

#include <Novice.h>
#include <imgui.h>
#include <algorithm>

#include "Bezier/Bezier.h"

///// ----- 更新 ----- /////

void BezierRoad::Update() {

	ImGui::Begin("Bezier");

	/// --- 入力 (スライダー) ---

	// t:0 ~ 1
	ImGui::SliderFloat("t", &t_, 0.0f, 1.0f, "%.3f");

	// p1:x は 400 ~ 880、y は 20 ~ 570
	ImGui::SliderFloat("p1 x", &p1_.x, kP1MinX, kP1MaxX, "%.0f");
	ImGui::SliderFloat("p1 y", &p1_.y, kP1MinY, kP1MaxY, "%.0f");

	// Ctrl + クリックで直接入力すると範囲外になれるので、念のため収める
	t_ = (std::clamp)(t_, 0.0f, 1.0f);
	p1_.x = (std::clamp)(p1_.x, kP1MinX, kP1MaxX);
	p1_.y = (std::clamp)(p1_.y, kP1MinY, kP1MaxY);

	/// --- 計算 ---

	// 位置 B(t)
	position_ = Bezier(p0_, p1_, p2_, t_);

	// 進む向き B'(t)
	derivative_ = BezierDerivative(p0_, p1_, p2_, t_);

	/// --- 表示 ---

	ImGui::Separator();
	ImGui::Text("B(t) : (%.1f, %.1f)", position_.x, position_.y);
	ImGui::Text("B'(t): (%.1f, %.1f)", derivative_.x, derivative_.y);

	ImGui::End();
}

///// ----- ===== ----- /////

///// ----- 描画 ----- /////

void BezierRoad::Draw() const {

	/// --- 道 ---

	DrawRoad();

	/// --- 向きの線 (正規化して 120 倍) ---

	// 向きだけ取り出して、長さを 120px にそろえる
	Vector2 tangentEnd = position_ + Vector2::Normalize(derivative_) * kTangentLength;

	Novice::DrawLine(
		static_cast<int>(position_.x), static_cast<int>(position_.y),
		static_cast<int>(tangentEnd.x), static_cast<int>(tangentEnd.y),
		kColorTangent
	);

	/// --- 点 (線の上に重ねるため最後に描く) ---

	Novice::DrawEllipse(
		static_cast<int>(position_.x), static_cast<int>(position_.y),
		static_cast<int>(kPointRadius), static_cast<int>(kPointRadius),
		0.0f, kColorPoint, kFillModeSolid
	);
}

/// <summary>
/// 道
/// </summary>
void BezierRoad::DrawRoad() const {

	// t を細かく区切って、隣同士の点を線でつなぐ
	for (int i = 0; i < kRoadSegments; ++i) {
		// 隣り合う 2 つの t
		float t0 = static_cast<float>(i) / static_cast<float>(kRoadSegments);
		float t1 = static_cast<float>(i + 1) / static_cast<float>(kRoadSegments);

		// それぞれの t での曲線上の点
		Vector2 c0 = PositionAt(t0);
		Vector2 c1 = PositionAt(t1);

		Novice::DrawLine(
			static_cast<int>(c0.x), static_cast<int>(c0.y),
			static_cast<int>(c1.x), static_cast<int>(c1.y),
			kColorRoad
		);
	}
}

///// ----- ===== ----- /////

///// ----- 曲線の計算 ----- /////

// 制御点は道が持っているので、t だけ渡せば位置がわかる
Vector2 BezierRoad::PositionAt(float t) const {
	return Bezier(p0_, p1_, p2_, t);
}

// 同じく、t だけ渡せば向きがわかる
Vector2 BezierRoad::DerivativeAt(float t) const {
	return BezierDerivative(p0_, p1_, p2_, t);
}

///// ----- ===== ----- /////