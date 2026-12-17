
#include <Arduino.h>
#include <Servo.h>
#include "Servo_Driver.h"

#define SERVO_PIN 12

#define SERVO_STOP  90
#define SERVO_OPEN  155
#define SERVO_CLOSE 30

#define SERVO_TIME 370

Servo doorServo;

void Servo_Init(void)
{
    doorServo.attach(SERVO_PIN);
    doorServo.write(SERVO_STOP);
}

void Servo_Open(void)
{
    doorServo.write(SERVO_OPEN);
    delay(SERVO_TIME);

    doorServo.write(SERVO_STOP);
}

void Servo_Close(void)
{
    doorServo.write(SERVO_CLOSE);
    delay(SERVO_TIME);

    doorServo.write(SERVO_STOP);
}
