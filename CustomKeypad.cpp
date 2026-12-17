
//Te Elkateeeeeeeeeeeeeeeeeb 3amaaaaaaaak

#include "CustomKeypad.h"

const byte rowPins[ROWS] = {7, 8, 9, 10, 11};

const byte colPins[COLS] = {3, 4, 5, 6};


const char keys[ROWS][COLS] = {
  {'L', '0', 'R', 'd'},
  {'7', '8', '9', 'C'},
  {'4', '5', '6', 'D'},
  {'1', '2', '3', 'U'},
  {'A', 'B', '#', '*'}
};

bool keyReleased = true;

unsigned long releaseStartTime = 0;

const unsigned long DEBOUNCE_TIME = 50;

// =================================
//            INITIALIZATION
// =================================

void Keypad_Init(void)
{
  for (byte r = 0; r < ROWS; r++)
  {
    pinMode(rowPins[r], OUTPUT);

    digitalWrite(rowPins[r], HIGH);
  }

  for (byte c = 0; c < COLS; c++)
  {
    pinMode(colPins[c], INPUT_PULLUP);
  }

  keyReleased = true;

  releaseStartTime = 0;
}

// =================================
//              GET KEY
// =================================

char Keypad_GetKey(void)
{
  char detectedKey = '\0';

  bool keyDetected = false;

  for (byte r = 0; r < ROWS; r++)
  {
    digitalWrite(rowPins[r], LOW);

    for (byte c = 0; c < COLS; c++)
    {
      if (digitalRead(colPins[c]) == LOW)
      {
        detectedKey = keys[r][c];

        keyDetected = true;

        break;
      }
    }

    digitalWrite(rowPins[r], HIGH);

    if (keyDetected)
    {
      break;
    }
  }

  // Key is pressed
  if (keyDetected)
  {
    releaseStartTime = 0;

    if (keyReleased)
    {
      keyReleased = false;

      return detectedKey;
    }

    return '\0';
  }

  // Key is released
  if (!keyReleased)
  {
    if (releaseStartTime == 0)
    {
      releaseStartTime = millis();
    }

    if (millis() - releaseStartTime >= DEBOUNCE_TIME)
    {
      keyReleased = true;

      releaseStartTime = 0;
    }
  }

  return '\0';
}
