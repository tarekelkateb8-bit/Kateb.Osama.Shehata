#ifndef ULTRASONIC_DRIVER_H
#define ULTRASONIC_DRIVER_H

void Ultrasonic_Init(void);
long Ultrasonic_GetDistanceCm(void);   // -1 لو مفيش صدى

void AutoLock_Arm(void);               // بعد فتح الباب
void AutoLock_Disarm(void);            // بعد قفل الباب
bool AutoLock_ShouldLock(void);        // true لما الباب يتقفل فعلًا

#endif
