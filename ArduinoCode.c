#include <ESP32Servo.h>
#define SAMPLE_RATE 500
#define BAUD_RATE 115200
#define INPUT_PIN 34
#define SERVO_PIN 4
Servo myservo;
bool state = false; // false = 0°, true = 180°
bool alreadyTriggered = false; // prevents double toggle during same contraction
unsigned long lockoutUntil = 0; // time until next toggle allowed
void setup() {
Serial.begin(BAUD_RATE);
myservo.attach(SERVO_PIN, 500, 2400);
myservo.write(0);
}
void loop() {
static unsigned long past = 0;
unsigned long present = micros();
unsigned long interval = present - past;
35
past = present;
static long timer = 0;
timer
-= interval;
if (timer < 0) {
timer += 1000000 / SAMPLE_RATE;
float raw = analogRead(INPUT_PIN);
float signal = EMGFilter(raw);
float mag = fabs(signal);
Serial.print("signal:");
Serial.print(signal);
Serial.print(", mag:");
Serial.println(mag);
if (millis() < lockoutUntil) {
return; }
if (mag > 400 && !alreadyTriggered) {
state = !state;
alreadyTriggered = true;
if (state) myservo.write(180);
else myservo.write(0);
lockoutUntil = millis() + 3000; }
if (mag < 250) {
alreadyTriggered = false; }}}
float EMGFilter(float input)
36
{
float output = input;
{
static float z1, z2;
float x = output - 0.05159732*z1 - 0.36347401*z2;
output = 0.01856301*x + 0.03712602*z1 + 0.01856301*z2;
z2 = z1; z1 = x;
}
{
static float z1, z2;
float x = output - -0.53945795*z1 - 0.39764934*z2;
output = 1.0*x + -2.0*z1 + 1.0*z2;
z2 = z1; z1 = x;
}
{
static float z1, z2;
float x = output - 0.47319594*z1 - 0.70744137*z2;
output = 1.0*x + 2.0*z1 + 1.0*z2;
z2 = z1; z1 = x;
}
{
static float z1, z2;
float x = output - -1.00211112*z1 - 0.74520226*z2;
output = 1.0*x + -2.0*z1 + 1.0*z2;
z2 = z1; z1 = x;
}
return output;
}