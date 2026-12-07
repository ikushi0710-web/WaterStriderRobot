#include <Servo.h>

Servo servo1,servo2;

int angle1,angle2;

void setup(){
  servo1.attach(8);
  servo2.attach(9);
  Serial.begin(115200);
  angle1 = 0;
  angle2 = 0;
  servo1.write(angle1);
  servo2.write(angle2);
}

void loop(){
  if(Serial.available() > 0){
    String angle = Serial.readStringUntil('\n');
    angle1 = angle.substring(0,3).toInt();
    angle2 = angle.substring(3,6).toInt();
    servo1.write(angle1);
    servo2.write(angle2);
  }
  delay(1);
}
