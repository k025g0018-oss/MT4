#include "Car.h"
#include <Novice.h>

///// ----- 初期化 ----- /////

void Car::Initialize(const BezierRoad& road, unsigned int color) {
	color_ = color;

	// 始点 (t = 0) に置く
	t_ = 0.0f;
	position_ = road.PositionAt(t_);

	// 最初のフレームの計測用に、前の位置も始点にしておく
	prevPosition_ = position_;

	// 始点での向き
	Vector2 derivative = road.DerivativeAt(t_);
	derivativeLength_ = Vector2::Length(derivative);
	forward_ = Vector2::Normalize(derivative);
}

///// ----- ===== ----- /////

///// ----- 更新 ----- /////

void Car::UpdateByTime(const BezierRoad& road, float duration, float deltaTime) {

	// 3 秒なら 1 フレームで 1/180 ずつ増やす (場所によって速さは変わる)
	t_ += deltaTime / duration;

	UpdatePose(road, deltaTime);
}

void Car::UpdateBySpeed(const BezierRoad& road, float speed, float deltaTime) {

	// 今の場所で t を 1 増やすと何 px 進むか
	float length = Vector2::Length(road.DerivativeAt(t_));

	// 長さ 0 では割れないので、その時は進めない
	if (length > 0.0f) {
		// 進みたい距離 (speed * deltaTime) を |B'(t)| で割ると、t の増やす量 h になる
		float h = speed * deltaTime / length;
		t_ += h;
	}

	UpdatePose(road, deltaTime);
}

void Car::UpdatePose(const BezierRoad& road, float deltaTime) {

	/// --- t が 1 以上になったら 0 に戻す ---

	bool isLooped = false;
	if (t_ >= 1.0f) {
		t_ = 0.0f;
		isLooped = true;
	}

	/// --- 位置 ---

	position_ = road.PositionAt(t_);

	/// --- 速さを測る (前フレームとの差 ÷ deltaTime) ---

	// 始点に戻ったフレームはワープなので測らない (前の値を残す)
	if (!isLooped) {
		measuredSpeed_ = Vector2::Length(position_ - prevPosition_) / deltaTime;
	}

	// 次のフレーム用に覚える
	prevPosition_ = position_;

	/// --- 向き ---

	Vector2 derivative = road.DerivativeAt(t_);
	derivativeLength_ = Vector2::Length(derivative);
	forward_ = Vector2::Normalize(derivative);
}

///// ----- ===== ----- /////

///// ----- 描画 ----- /////

void Car::Draw() const {

	/// --- 三角形の 3 点 ---

	// forward に垂直な向き (画面上では進行方向の右)
	Vector2 side{-forward_.y, forward_.x};

	// 先端:前へ 20px
	Vector2 tip = position_ + forward_ * kFrontLength;

	// 後ろの中心:後ろへ 12px
	Vector2 back = position_ - forward_ * kBackLength;

	// 後ろの左右:横へ 12px ずつ
	Vector2 right = back + side * kHalfWidth;
	Vector2 left = back - side * kHalfWidth;

	/// --- 描く ---

	Novice::DrawTriangle(
		static_cast<int>(tip.x), static_cast<int>(tip.y),
		static_cast<int>(right.x), static_cast<int>(right.y),
		static_cast<int>(left.x), static_cast<int>(left.y),
		color_, kFillModeSolid
	);
}

///// ----- ===== ----- /////