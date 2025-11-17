#include "MeMCore.h"

#define TURNING_TIME_MS 350  // The time duration (ms) for turning

float red_lowest = 3.79;
float red_range = 0.85;
float green_lowest = 3.15;
float green_range = 1.35;
float blue_lowest = 3.33;
float blue_range = 1.14;

long last_error = 0;
long set_distance = 7;
long proportion = 16;
long derivative_constant = 4;
long count = 0;

int black_line_1 = 11;
int black_line_2 = 12;
unsigned long mytime = 0;
MeUltrasonicSensor ultraSensor(PORT_2);
MeBuzzer buzzer;

MeDCMotor leftMotor(M1);   // assigning leftMotor to port M1
MeDCMotor rightMotor(M2);  // assigning RightMotor to port M2
// decoder 2A = A0
// decoder 2B = A1
int pid_speed = 230;
int motorSpeed = 255;
float speed_of_sound = 0.0340;
float ir_scaling = 5.0 / 1023.0;
float ambient_ir = 0;

// Setting motor speed to an integer between 1 and 255
// The larger the number, the faster the speed

void celebrate() {
  // Play the "Happy Birthday" song
  buzzer.tone(8, 392, 500); // G4
  delay(50);
  buzzer.tone(8, 392, 500); // G4
  delay(50);
  buzzer.tone(8, 440, 500); // A4
  delay(50);
  buzzer.tone(8, 392, 1000); // G4
  delay(100);

  buzzer.tone(8, 523, 500); // C5
  delay(50);
  buzzer.tone(8, 493, 500); // B4
  delay(50);
  buzzer.tone(8, 392, 1000); // G4
  delay(100);

  buzzer.tone(8, 349, 500); // F4
  delay(50);
  buzzer.tone(8, 349, 500); // F4
  delay(50);
  buzzer.tone(8, 329, 500); // E4
  delay(50);
  buzzer.tone(8, 349, 1000); // F4
  delay(100);

  buzzer.tone(8, 392, 500); // G4
  delay(50);
  buzzer.tone(8, 392, 500); // G4
  delay(50);
  buzzer.tone(8, 349, 500); // F4
  delay(50);
  buzzer.tone(8, 392, 1000); // G4
  delay(100);

  buzzer.tone(8, 523, 500); // C5
  delay(50);
  buzzer.tone(8, 493, 500); // B4
  delay(50);
  buzzer.tone(8, 440, 1000); // A4
  delay(100);

  buzzer.noTone(8); // Turn off the sound
}


double ir_volt(float ambient_ir) {
  float receiver_ir = analogRead(A3) * ir_scaling;
  float difference = receiver_ir - ambient_ir;
  return difference;
}

void stopMotor() {
  leftMotor.stop();
  rightMotor.stop();
}

void moveForward() {
  leftMotor.run(-pid_speed);
  rightMotor.run(pid_speed);
}

void turnRight() {
  leftMotor.run(-pid_speed);
  rightMotor.run(-pid_speed);
  delay(TURNING_TIME_MS);
}

void turnLeft() {
  rightMotor.run(pid_speed);
  leftMotor.run(pid_speed);
  delay(TURNING_TIME_MS);
}

void uTurn() {
  //turnLeft();
  //stopMotor();
  //delay(300);
  //turnLeft();
  rightMotor.run(pid_speed);
  leftMotor.run(pid_speed);
  delay(TURNING_TIME_MS*2-51);
}

void doubleLeftTurn() {
  turnLeft();
  moveForward();
  delay(840);  // adjust based on test
  stopMotor();
  delay(100);
  turnLeft();
}

void doubleRightTurn() {
  turnRight();
  moveForward();
  delay(800);  // adjust based on test
  stopMotor();
  delay(100);
  turnRight();
}

void nudgeLeft(float ambient_ir) {
  Serial.println("IR:");
  double ir_val = ir_volt(ambient_ir);
  Serial.println(ir_val);
  if ((ultraSensor.distanceCm()>12 && ultraSensor.distanceCm() <20) || ir_val < -1.6) {
    Serial.println("NUDGE lefttttt");
    leftMotor.run(-50);  // slow down left motor so right motor can nudge it to the left
    delay(50);
    leftMotor.run(-motorSpeed);
  }
}

void nudgeRight() {
  Serial.println("ultrasensor");
  Serial.println(ultraSensor.distanceCm());
  if (ultraSensor.distanceCm() < 7) {
    Serial.println("NUDGE rightttttt");
    rightMotor.run(50);  // slow down right motor so left motor can nudge it to the right
    delay(50);
    rightMotor.run(motorSpeed);
  }
}

void onIR() {
  analogWrite(A0, 0);
  analogWrite(A1, 0);
}

void offIR() {
  analogWrite(A0, 255);
  analogWrite(A1, 255);
}

void shineRed() {
  analogWrite(A0, 255);
  analogWrite(A1, 255);
  delay(100);
}

void shineGreen() {
  analogWrite(A0, 0);
  analogWrite(A1, 255);
  delay(100);
}

void shineBlue() {
  analogWrite(A0, 255);
  analogWrite(A1, 0);
  delay(100);
}

void nudge() { 
    Serial.println(ultraSensor.distanceCm());
    long error = set_distance - ultraSensor.distanceCm();
    long derivative = error - last_error;

    int left = pid_speed;
    int right = pid_speed;

  if(ultraSensor.distanceCm() < 20){
    left += proportion * error  + derivative_constant * derivative;
    right -= proportion * error + derivative_constant * derivative;
    last_error = error;
  }
    
    leftMotor.run(-left);
    rightMotor.run(right);
}

int check_colour_delete() {
  // 1 is red, 2 is green, 3 is blue, 4 is orange, 5 is green
  shineRed();
  float red_reading = analogRead(A2);
  shineBlue();
  float blue_reading = analogRead(A2);
  shineGreen();
  float green_reading = analogRead(A2);
}

unsigned long count_distance(float red_reading, float green_reading, float blue_reading, float red_check, float green_check, float blue_check) {
  return sqrt(sq(red_reading - red_check) + sq(blue_reading - blue_check) + sq(green_reading - green_check));
}
/**
void check_direction_1(int red_reading, int green_reading, int blue_reading) {
  // readings comparison in order of red, orange, green, blue, purple, white
  unsigned long reading[6] = { 0 };
  reading[0] = count_distance(red_reading, green_reading, blue_reading, red_array[0], red_array[1], red_array[2]);
  reading[1] = count_distance(red_reading, green_reading, blue_reading, orange_array[0], orange_array[1], orange_array[2]);
  reading[2] = count_distance(red_reading, green_reading, blue_reading, green_array[0], green_array[1], green_array[2]);
  reading[3] = count_distance(red_reading, green_reading, blue_reading, blue_array[0], blue_array[1], blue_array[2]);
  reading[4] = count_distance(red_reading, green_reading, blue_reading, purple_array[0], purple_array[1], purple_array[2]);
  reading[5] = count_distance(red_reading, green_reading, blue_reading, white_array[0], white_array[1], white_array[2]);

  // check readings is nearer to which paper colour
  long nearest_index = 0;
  for (long i = 0; i < 6; i++) {
    if (reading[i] < reading[nearest_index]) {
      nearest_index = i;
    }
  }

  // red
  if (nearest_index == 0) {
    Serial.println("red");
    turnLeft();
  }  // orange
  else if (nearest_index == 1) {
    Serial.println("orange");
    uTurn();
  }  // green
  else if (nearest_index == 2) {
    Serial.println("green");
    turnRight();
  }  // purple
  else if (nearest_index == 3) {
    Serial.println("purple");
    doubleLeftTurn();
  }  // blue
  else if (nearest_index == 4) {
    Serial.println("blue");
    doubleRightTurn();
  }  // white
  else {
    Serial.println("white");
    stopMotor();
  }
}
*/ 

void check_direction(double r, double g, double b) {
  double sum = r + g + b;
  double rRatio = r / sum;
  double gRatio = g / sum;
  double bRatio = b / sum;
  //Serial.println(rRatio);
  //Serial.println(r);
  //Serial.println(gRatio);
  //Serial.println(g);
  //Serial.println(bRatio);
  //Serial.println(b);
  
  if (rRatio > 0.28 && gRatio > 0.28 && bRatio > 0.28) {
    // white
    //Serial.println("white");
    stopMotor();

    if (count==0) {
      celebrate();
      count += 1;
    }
    while (true) {
      stopMotor();
    }
  }
  else if (rRatio > 0.55 && gRatio < 0.18) {
    // red
    //Serial.println("red");
    turnLeft();
  }
  else if (rRatio > 0.45 && gRatio < 0.3) {
    // orange
    //Serial.println("orange");
    uTurn();
  } 
  else if (rRatio < 0.8 && gRatio > 0.3 && bRatio < 0.35) {
    // green
    //Serial.println("green");
    turnRight();
  }
  else if ((rRatio >= 0.2 && gRatio > 0.20 && bRatio > 0.35) || (gRatio < 0.3 && bRatio > 0.35)) {
    // purple
    //Serial.println("purple");
    doubleLeftTurn();
  }
  else if (rRatio < 0.2 && bRatio > 0.4) {
    // blue
    //Serial.println("blue");
    doubleRightTurn();
  }
}

void convert_rgb() {
  double red_reading = 0;
  double green_reading = 0;
  double blue_reading = 0;
  shineRed();
  //Serial.println(5-analogRead(A2)*ir_scaling);
  red_reading = 255 - (((5 - analogRead(A2) * ir_scaling) - red_lowest) / red_range * 255);
  shineGreen();
  //Serial.println(5-analogRead(A2)*ir_scaling);
  green_reading = 255 - (((5 - analogRead(A2) * ir_scaling) - green_lowest) / green_range * 255);
  shineBlue();
  //Serial.println(5-analogRead(A2)*ir_scaling);
  blue_reading = 255 - (((5 - analogRead(A2) * ir_scaling) - blue_lowest) / blue_range * 255);
  check_direction(fabs(red_reading), fabs(green_reading), fabs(blue_reading));
}




// check direction
/*
void loop() {
  check_colour();
  Serial.println("next");
}
*/

//test

// test ir
/**
void loop()
{
  offIR();
  ambient_ir = analogRead(A3)*ir_scaling;
  onIR();
  float receiver_ir = analogRead(A3)*ir_scaling;
  float difference = receiver_ir-ambient_ir;
  Serial.println(ambient_ir);
  Serial.println(receiver_ir);
  Serial.println(difference);
  delay(1000);
}*/
