#define _USE_MATH_DEFINES
#include <Novice.h>
#include <assert.h>
#include <cmath>
#include <imgui.h>
#include <algorithm>
#include <cfloat>
#include <numbers>

// インクルードするファイル
#include "Vector/Vector2.h"
#include "Vector/Vector3.h"
#include "Vector/Vector4.h"
#include "Matrix4x4/Matrix4x4.h"
#include "Collision/Collision3D.h"
#include "Geometry3D/Geometry3D.h"
#include "Draw3D/Draw3D.h"
#include "Spring/Spring.h"
#include "Easing/Easing.h"
#include "Quaternion/Quaternion.h"
#include "ScreenTransform2D/ScreenTransform2D.h"
#include "JumpRamp/JumpRamp.h"
#include "Bike/Bike.h"
#include "BezierRoad/BezierRoad.h"
#include "Car/Car.h"

const char kWindowTitle[] = "LE2B_13_タヤ_ナオユキ_MT4";

///// ----- 関数定義エリア ----- /////

// 4x4行列の数値表示
static const int kRowHeight = 30;
static const int kColumnWidth = 60;

// 行列をImGuiに表示する関数
void DisplayMatrix(
	const char* label,
	const Matrix4x4& matrix
) {
	// ラベルと4行4列の要素をまとめて表示する
	ImGui::Text(
		"%s:\n"
		"%f, %f, %f, %f\n"
		"%f, %f, %f, %f\n"
		"%f, %f, %f, %f\n"
		"%f, %f, %f, %f",
		label,

		// 1行目
		matrix.m[0][0],
		matrix.m[0][1],
		matrix.m[0][2],
		matrix.m[0][3],

		// 2行目
		matrix.m[1][0],
		matrix.m[1][1],
		matrix.m[1][2],
		matrix.m[1][3],

		// 3行目
		matrix.m[2][0],
		matrix.m[2][1],
		matrix.m[2][2],
		matrix.m[2][3],

		// 4行目
		matrix.m[3][0],
		matrix.m[3][1],
		matrix.m[3][2],
		matrix.m[3][3]
	);
}

/// --- 円の構造体 ---

struct Circle {
	Vector2 pos; // 中心座標
	float radius; // 半径
	unsigned int color; // 色
};

/// --- 追従補間 ---

// 2点間の距離
float Distance(const Vector2& a, const Vector2& b) {
	float dx = b.x - a.x;
	float dy = b.y - a.y;
	return std::sqrt(dx * dx + dy * dy);
}

// 残り距離が閾値未満なら目標位置にそろえ、追従完了とする
bool SnapIfArrived(Vector2& pos, const Vector2& target, float threshold = 0.01f) {
	if (Distance(pos, target) < threshold) {
		pos = target;
		return true;
	}
	return false;
}

// 線形補間による追従 pos += (speed * deltaTime) * (target - pos)
bool FollowLinear(Vector2& pos, const Vector2& target, float speed, float deltaTime) {
	// 割合 t は speed * deltaTime
	float t = speed * deltaTime;
	pos = Easing::Lerp(pos, target, t);

	return SnapIfArrived(pos, target);
}

// 指数補間による追従
bool FollowExponential(Vector2& pos, const Vector2& target, float speed, float deltaTime) {
	// 割合 t の求め方が違うだけで、あとは同じ
	float t = 1.0f - std::exp(-speed * deltaTime);
	pos = Easing::Lerp(pos, target, t);

	return SnapIfArrived(pos, target);
}

// 円を描画
void DrawCircle(const Circle& circle, FillMode fillMode = kFillModeSolid) {
	Novice::DrawEllipse(
		static_cast<int>(circle.pos.x), static_cast<int>(circle.pos.y),
		static_cast<int>(circle.radius), static_cast<int>(circle.radius),
		0.0f, circle.color, fillMode
	);
}

/// --- Quaternion ---

// Quaternion を表示する
void QuaternionScreenPrintf(int x, int y, const Quaternion& q, const char* label) {

	Novice::ScreenPrintf(x, y, "%.02f", q.x);
	Novice::ScreenPrintf(x + kColumnWidth, y, "%.02f", q.y);
	Novice::ScreenPrintf(x + kColumnWidth * 2, y, "%.02f", q.z);
	Novice::ScreenPrintf(x + kColumnWidth * 3, y, "%.02f", q.w);
	Novice::ScreenPrintf(x + kColumnWidth * 4, y, "%s", label);
}

// Vector3 を1行で表示する
void VectorScreenPrintf(int x, int y, const Vector3& v, const char* label) {
	Novice::ScreenPrintf(x, y, "%.02f", v.x);
	Novice::ScreenPrintf(x + kColumnWidth, y, "%.02f", v.y);
	Novice::ScreenPrintf(x + kColumnWidth * 2, y, "%.02f", v.z);
	Novice::ScreenPrintf(x + kColumnWidth * 3, y, "%s", label);
}

///// ----- ===== ----- /////

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	//////////
	/// 変数の宣言
	//////////

	// 画面
	Vector2 screenSize;
	screenSize.x = 1280.0f;
	screenSize.y = 720.0f;

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, static_cast<int>(screenSize.x), static_cast<int>(screenSize.y));

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	///// ----- 定義エリア ----- /////

	// デルタタイム 1/60 秒
	const float kDeltaTime = 1.0f / 60.0f;

	// ベジェ曲線の道
	BezierRoad road;

	/// --- 車 ---

	// 車A:3 秒で走り切る (赤)
	const float kCarADuration = 3.0f;
	Car carA;
	carA.Initialize(road, 0xFF3333FF);

	// 車B:速さ speed で走る (青)
	float speedB = 350.0f;
	Car carB;
	carB.Initialize(road, 0x1A3CFFFF);

	///// ----- ===== ----- /////

	///// ----- while (ループ処理) ----- /////

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {

		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		// 車A:t を deltaTime / 3 ずつ進める
		carA.UpdateByTime(road, kCarADuration, kDeltaTime);

		// 車B:速さ speed から t の増やし方を逆算して進める
		carB.UpdateBySpeed(road, speedB, kDeltaTime);

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 道
		road.DrawRoad();

		///// ----- ImGui ----- /////

		ImGui::Begin("Speed");

		/// --- 車Bの速さを変える ---

		ImGui::SliderFloat("speed (B)", &speedB, 100.0f, 800.0f, "%.0f px/s");

		// Ctrl + クリックの直接入力で範囲外にならないように収める
		speedB = (std::clamp)(speedB, 100.0f, 800.0f);

		ImGui::Separator();

		/// --- 車A ---

		ImGui::Text("Car A  t: %.3f", carA.GetT());
		ImGui::Text("  measured speed: %.1f px/s", carA.GetMeasuredSpeed());

		/// --- 車B ---

		ImGui::Text("Car B  t: %.3f", carB.GetT());
		ImGui::Text("  |B'(t)|: %.1f", carB.GetDerivativeLength());
		ImGui::Text("  measured speed: %.1f px/s", carB.GetMeasuredSpeed());

		ImGui::End();

		///// ----- ===== ----- /////

		// 車
		carA.Draw();
		carB.Draw();

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	///// ----- ===== ----- /////

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
