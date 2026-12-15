#include <Servo.h>

#define X_range 130
#define Y_range 45
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// アームの長さ
#define arm1_size 100.0
#define arm2_size 95.0

float data1,data2;

Servo arm1, arm2;

void setup() {
  arm1.attach(8);
  arm2.attach(9);
  Serial.begin(9600);
}

// ==========================================
// 💡 ここを書き換えるだけで、好きな軌道を作れます！
// ==========================================
void loop(){
    data1 = map(analogRead(A0),0,1023,-1 * X_range, X_range);
    data2 = map(analogRead(A1),0,1023,-1 * Y_range, Y_range);
    Serial.print(analogRead(A0));
    Serial.print(",");
    Serial.println(analogRead(A1));
    moveArmTo(data1, data2);
}

// ==========================================
// 🤖 以下の計算部分は今後いじらなくてOKです！
// ==========================================

// 指定した(X, Y)座標へアームを動かす関数
void moveArmTo(float X, float Y) {
  float raw_ang1 = calculateIK(1, X, Y);
  float raw_ang2 = calculateIK(2, X, Y);

  int ANGLE1 = (int)raw_ang1;
  int ANGLE2 = (int)raw_ang2; // 55度オフセットをここで自動合成

  // サーボへ命令
  arm1.write(ANGLE1);
  arm2.write(ANGLE2);
  delay(40);
}

// 逆運動学（IK）の純粋な幾何学計算
float calculateIK(int s, float X, float Y){
  float sq_LP = X * X + pow(Y_range-Y,2);
  float LP = sqrt(sq_LP);
  if(s == 1){
    float ang3=acos((sq_LP+pow(arm1_size,2)-pow(arm2_size,2))/(2*LP*arm1_size))*180.0/M_PI;
    float ang1=90-ang3-atan2(X,97.5-Y)*180.0/M_PI;
    return ang1;
  } 
  else if (s == 2){
    float ang2=180-acos((pow(arm2_size,2)+pow(arm1_size,2)-sq_LP)/(2*arm1_size*arm2_size))*180.0/M_PI;
    return ang2;
  }
}



