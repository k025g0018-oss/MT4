#pragma once

#include "Vector/Vector2.h"

#include <cmath>

///// ----- 2次ベジェ曲線 ----- /////

// 位置 B(t):t を入れると曲線上の点が返る (ベクトル値関数)
Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t);

// 接線ベクトル B'(t):t を入れるとその点で進む向きが返る
Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t);

///// ----- ===== ----- /////

class Bezier {
};

