#include "Buzzer.h"

#define BUZZER_PIN 13

Buzzer::Buzzer(uint8_t buzzerPin) {
    pin = BUZZER_PIN;   // always use pin 13
}

void Buzzer::begin() {
    pinMode(pin, OUTPUT);
}

void Buzzer::start(unsigned int frequency) {
    tone(pin, frequency);
}

void Buzzer::stop() {
    noTone(pin);
}
