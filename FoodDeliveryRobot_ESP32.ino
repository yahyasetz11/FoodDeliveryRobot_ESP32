#include <SPI.h>
#include <MFRC522.h>

// ==== RFID ====
#define SS_PIN 5
#define RST_PIN 4
MFRC522 mfrc522(SS_PIN, RST_PIN);

// ==== PIR ====
#define PIR_PIN 34

// The port numbers of ESP32, Definedvariable name is Motor driver DRV8835's port numbers
#define LeftMotor_AIN1 32  // Motor driver DRV8835 AIN1 to ESP32 GPIO32
#define LeftMotor_AIN2 33  // Motor driver DRV8835 AIN2 to ESP32 GPIO33
#define RightMotor_BIN1 25 // Motor driver DRV8835 BIN1 to ESP32 GPIO25
#define RightMotor_BIN2 26 // Motor driver DRV8835 BIN2 to ESP32 GPIO26

void Motor_stop(int speedValue, int motorStopTime);         // Stop function
void White_turnLeft(int speedValue, int motorRunningTime);  // Turn left function
void White_turnRight(int speedValue, int motorRunningTime); // Turn right function
void White_straight(int speedValue, int motorRunningTime);  // Go straight function

int speedValue = 70;
int motorStopTime = 350;
int motorRunningTime = 0;

bool rfidDetected = false;
bool pirDetected = false;
bool turnUDone = false;

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("RFID ready");

  pinMode(PIR_PIN, INPUT);

  // Sets the pin modes of Motor driver's ports
  pinMode(LeftMotor_AIN1, OUTPUT);
  pinMode(LeftMotor_AIN2, OUTPUT);
  pinMode(RightMotor_BIN1, OUTPUT);
  pinMode(RightMotor_BIN2, OUTPUT);

  Motor_stop(0, motorRunningTime);
}

void loop() {
  checkRFID();
  checkPIR();
  if(!pirDetected) {
    straight(speedValue, motorRunningTime);
    Serial.println("PIR Low");
    turnUDone = false;
  }
  else {
    if(rfidDetected) {
      Serial.println("RFID Detected");
      turnU();
    }
    else {
      Motor_stop(0, motorRunningTime);
    }
  }

  delay(100);
}

void checkPIR() {
  if(digitalRead(PIR_PIN) == HIGH){
    pirDetected = true;
    Serial.println("PIR High");
  }
  else if(turnUDone){
    pirDetected = false;
  }
}

// ==== RFIDチェック ====
void checkRFID() {
  if(!mfrc522.PICC_IsNewCardPresent()) return;
  if(!mfrc522.PICC_ReadCardSerial()) return;

  // カードをかざした瞬間だけ rfidDetected = true
  rfidDetected = true;  
  Serial.println("RFID detected: rfidDetected = true");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}


void turnU() {
  delay(100);
  turnRight(speedValue, motorRunningTime);
  delay(1750); 
  Motor_stop(0, motorRunningTime);
  delay(100);
  turnUDone = true;
  rfidDetected = false;
}

void Motor_stop(int speedValue, int motorStopTime)
{
  analogWrite(LeftMotor_AIN1, 0);  // Forward rotation
  analogWrite(LeftMotor_AIN2, 0);  // Backward rotation
  analogWrite(RightMotor_BIN1, 0); // Forward rotation
  analogWrite(RightMotor_BIN2, 0); // Backward rotation
  delay(motorStopTime);
}
// Turn left function
void turnLeft(int speedValue, int motorRunningTime)
{
  analogWrite(LeftMotor_AIN1, 0);           // Forward rotation
  analogWrite(LeftMotor_AIN2, 0);           // Backward rotation
  analogWrite(RightMotor_BIN1, 0);          // Forward rotation
  analogWrite(RightMotor_BIN2, speedValue); // Backward rotation
  delay(motorRunningTime);
}
// Turn right function
void turnRight(int speedValue, int motorRunningTime)
{
  analogWrite(LeftMotor_AIN1, 0);          // Forward rotation
  analogWrite(LeftMotor_AIN2, speedValue); // Backward rotation
  analogWrite(RightMotor_BIN1, 0);         // Forward rotation
  analogWrite(RightMotor_BIN2, 0);         // Backward rotation
  delay(motorRunningTime);
}
// Go straight function
void straight(int speedValue, int motorRunningTime)
{
  analogWrite(LeftMotor_AIN1, 0);           // Forward rotation
  analogWrite(LeftMotor_AIN2, speedValue);  // Backward rotation
  analogWrite(RightMotor_BIN1, 0);          // Forward rotation
  analogWrite(RightMotor_BIN2, speedValue); // Backward rotation
  delay(motorRunningTime);
}
