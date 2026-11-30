#include "Bezier.h"

///// ----- 2次ベジェ曲線 ----- /////

// B(t) = (1 - t)^2 p0 + 2t(1 - t) p1 + t^2 p2
Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {

	// 1 - t を何度も使うのでまとめておく
	float u = 1.0f - t;

	// 3つの制御点を、t で決まる割合で混ぜる
	return u * u * p0 + 2.0f * t * u * p1 + t * t * p2;
}

// B'(t) = 2(1 - t)(p1 - p0) + 2t(p2 - p1)
Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {

	float u = 1.0f - t;

	// t = 0 で p0→p1 の向き、t = 1 で p1→p2 の向き、途中はその Lerp
	return 2.0f * u * (p1 - p0) + 2.0f * t * (p2 - p1);
}

///// ----- ===== ----- /////