#pragma once

/// <summary>
/// Vector2
/// </summary>
struct Vector2 {
	float x, y;

	///// ----- 静的関数 ----- /////

	// 長さ(ノルム)
	static float Length(const Vector2& v);
	// 正規化
	static Vector2 Normalize(const Vector2& v);

	///// ----- ===== ----- /////
};

///// ----- Vector2 の演算子オーバーロード ----- /////

/// <summary>
/// 2つのベクトルを加算する
/// </summary>
/// <param name="v1"></param>
/// <param name="v2"></param>
/// <returns></returns>
Vector2 operator+(const Vector2& v1, const Vector2& v2);

/// <summary>
/// 左のベクトルから右のベクトルを減算する
/// </summary>
/// <param name="v1"></param>
/// <param name="v2"></param>
/// <returns></returns>
Vector2 operator-(const Vector2& v1, const Vector2& v2);

/// <summary>
/// ベクトルをスカラー倍する
/// </summary>
/// <param name="v"></param>
/// <param name="scalar"></param>
/// <returns></returns>
Vector2 operator*(const Vector2& v, float scalar);

/// <summary>
/// 「スカラー * ベクトル」の順番にも対応させる
/// </summary>
/// <param name="scalar"></param>
/// <param name="v"></param>
/// <returns></returns>
Vector2 operator*(float scalar, const Vector2& v);

/// <summary>
/// ベクトルをスカラーで割る (x と y をそれぞれ割る)
/// </summary>
/// <param name="v"></param>
/// <param name="scalar"></param>
/// <returns></returns>
Vector2 operator/(const Vector2& v, float scalar);

///// ----- ===== ----- /////