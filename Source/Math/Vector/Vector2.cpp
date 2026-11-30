#include "Vector2.h"

#include <cmath>

///// ----- 静的関数 ----- /////

/// <summary>
/// 長さ = √(x^2 + y^2)
/// </summary>
/// <param name="v"></param>
/// <returns></returns>
float Vector2::Length(const Vector2& v) {

	return std::sqrt(v.x * v.x + v.y * v.y);
}

/// <summary>
/// 長さを1にする
/// </summary>
/// <param name="v"></param>
/// <returns></returns>
Vector2 Vector2::Normalize(const Vector2& v) {

	float length = Length(v);

	// 長さ 0 の時は割り算できないので 0 ベクトルを返す
	if (length == 0.0f) {
		return {0.0f, 0.0f};
	}

	return {v.x / length, v.y / length};
}

///// ----- ===== ----- /////

///// ----- 演算子オーバーロード ----- /////

/// <summary>
/// 加算
/// </summary>
/// <param name="v1"></param>
/// <param name="v2"></param>
/// <returns></returns>
Vector2 operator+(const Vector2& v1, const Vector2& v2) {
	return {v1.x + v2.x, v1.y + v2.y};
}

/// <summary>
/// 減算
/// </summary>
/// <param name="v1"></param>
/// <param name="v2"></param>
/// <returns></returns>
Vector2 operator-(const Vector2& v1, const Vector2& v2) {
	return {v1.x - v2.x, v1.y - v2.y};
}

/// <summary>
/// スカラー倍
/// </summary>
/// <param name="v"></param>
/// <param name="scalar"></param>
/// <returns></returns>
Vector2 operator*(const Vector2& v, float scalar) {
	return {v.x * scalar, v.y * scalar};
}

/// <summary>
/// 「スカラー * ベクトル」の順番にも対応させる
/// </summary>
/// <param name="scalar"></param>
/// <param name="v"></param>
/// <returns></returns>
Vector2 operator*(float scalar, const Vector2& v) {
	return v * scalar;
}

/// <summary>
/// ベクトルをスカラーで割る (x と y をそれぞれ割る)
/// </summary>
/// <param name="v"></param>
/// <param name="scalar"></param>
/// <returns></returns>
Vector2 operator/(const Vector2& v, float scalar) {
	return {v.x / scalar, v.y / scalar};
}

///// ----- ===== ----- /////