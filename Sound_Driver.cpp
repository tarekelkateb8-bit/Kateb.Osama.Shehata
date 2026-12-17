
//Te Elkateeeeeeeeeeeeeeeeeb 3amaaaaaaaak

#include "Sound_Driver.h"

#define SOUND_PIN A0

// =================================
//          SOUND SETTINGS
// =================================

const int SOUND_THRESHOLD = 650;

const int SOUND_RELEASE_THRESHOLD = 300;

const unsigned long SOUND_COOLDOWN = 1000;

const unsigned long SOUND_WINDOW = 4000;

// =================================
//          SOUND VARIABLES
// =================================

int clapCount = 0;

bool soundArmed = true;

unsigned long firstSoundTime = 0;

unsigned long lastSoundTime = 0;

// =================================
//          INITIALIZATION
// =================================

void Sound_Init(void)
{
  pinMode(SOUND_PIN, INPUT);

  clapCount = 0;

  soundArmed = true;

  firstSoundTime = 0;

  lastSoundTime = 0;
}

// =================================
//           SOUND DETECTION
// =================================

bool Sound_Detect(void)
{
  int soundValue = analogRead(SOUND_PIN);

  // Check sound sequence timeout
  if (clapCount > 0 &&
      millis() - firstSoundTime > SOUND_WINDOW)
  {
    clapCount = 0;

    Serial.println("SOUND SEQUENCE EXPIRED");
  }

  // Rearm after sound decreases
  if (soundValue < SOUND_RELEASE_THRESHOLD)
  {
    soundArmed = true;
  }

  // Detect new sound
  if (soundValue >= SOUND_THRESHOLD &&
      soundArmed &&
      millis() - lastSoundTime >= SOUND_COOLDOWN)
  {
    soundArmed = false;

    lastSoundTime = millis();

    if (clapCount == 0)
    {
      firstSoundTime = millis();
    }

    clapCount++;

    Serial.print("Sound Count: ");

    Serial.println(clapCount);

    // Three consecutive sounds
    if (clapCount >= 3)
    {
      Serial.println("VALID SOUND SEQUENCE");

      clapCount = 0;

      return true;
    }
  }

  return false;
}
