#include <Servo.h>
#define Y_range 45
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// アームの長さ
#define arm1_size 100.0
#define arm2_size 96.0

Servo arm1, arm2;
int ang1,ang2;
float d, KBP, BKP, QBP;

void setup() {
  arm1.attach(8);
  arm2.attach(9);
  Serial.begin(9600);
}

// ==========================================
// ここを書き換える
// ==========================================
void loop() {
  float user_x = map(analogRead(A0), 0, 1023, -130, 130);
  float user_y = map(analogRead(A1), 0, 1023, -1*Y_range, Y_range);
  // 自動でアームを動かすメイン処理へ送る
  moveArmTo(user_x, user_y);
  delay(40);
}

// 指定した(X, Y)座標へアームを動かす関数
void moveArmTo(float X, float Y) {
  float ANGLE1 = calculateIK(1, X, Y);
  float ANGLE2 = calculateIK(2, X, Y);

  // シリアルモニターへ出力
  Serial.print("X: ");
  Serial.print(X);
  Serial.print(" Y: ");
  Serial.print(Y);
  Serial.print(" -> ARM1: ");
  Serial.print(ANGLE1);
  Serial.print(" ARM2: ");
  Serial.println(ANGLE2);

  // サーボへ命令
  arm1.write(ANGLE1);
  arm2.write(ANGLE2);
  delay(10);
}

// 逆運動学計算
float calculateIK(int s, float X, float Y) {
  d = sqrt(X * X + pow(Y_range - Y, 2));
  BKP = acos((d*d+pow(arm1_size,2)-pow(arm2_size,2))/(2*arm1_size*arm2_size));
  if (s == 1) {
    KBP = acos((d * d + pow(arm1_size, 2) - pow(arm2_size, 2)) / (2 * d * arm1_size));
    QBP = acos((Y_range - Y) / d);
    if (X >= 0) {
      ang1 = 90 - KBP - QBP;
    } else if (X < 0) {
      ang1 = 90 - KBP + QBP;
    }
    return ang1;
  } else if (s == 2) {
    ang2 = 180 - BKP;
    return ang2;
  }
}
