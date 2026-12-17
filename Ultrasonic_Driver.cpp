#include <Arduino.h>
#include "Ultrasonic_Driver.h"
#define US_TRIG_PIN   A0
#define US_ECHO_PIN   A1
#define US_TIMEOUT_US 25000UL

#define DOOR_CLOSED_CM   10   // أقل من كده = الباب مقفول (متر ونص... اتنين متر)
#define DOOR_OPENED_CM   15    // أكبر من كده = الباب اتفتح
#define CONFIRM_COUNT    4      // قراءات متتالية للتأكيد
#define READ_INTERVAL_MS 5

static bool armed = false;
static bool doorWasOpened = false;
static uint8_t cnt = 0;
static unsigned long lastRead = 0;

void Ultrasonic_Init(void)
{
    pinMode(US_TRIG_PIN, OUTPUT);
    pinMode(US_ECHO_PIN, INPUT);
    digitalWrite(US_TRIG_PIN, LOW);
}

long Ultrasonic_GetDistanceCm(void)
{
    digitalWrite(US_TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(US_TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(US_TRIG_PIN, LOW);

    unsigned long d = pulseIn(US_ECHO_PIN, HIGH, US_TIMEOUT_US);
    if (d == 0) return -1;
    return d / 58;
}

void AutoLock_Arm(void)
{
    armed = true;
    doorWasOpened = false;
    cnt = 0;
}

void AutoLock_Disarm(void)
{
    armed = false;
    cnt = 0;
}

bool AutoLock_ShouldLock(void)
{
    if (!armed) return false;

    if (millis() - lastRead < READ_INTERVAL_MS) return false;
    lastRead = millis();

    long d = Ultrasonic_GetDistanceCm();
    if (d < 0) d = 999;                 // مفيش صدى = بعيد = مفتوح

    if (!doorWasOpened)
    {
        if (d >= DOOR_OPENED_CM) {
            if (++cnt >= CONFIRM_COUNT) { doorWasOpened = true; cnt = 0; }
        } else cnt = 0;
    }
    else
    {
        if (d <= DOOR_CLOSED_CM) {
            if (++cnt >= CONFIRM_COUNT) {
                armed = false;
                cnt = 0;
                return true;
            }
        } else cnt = 0;
    }
    return false;
}
