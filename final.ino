//Te Elkateeeeeeeeeeeeeeeeeb 3amaaaaaaaak

#include <string.h>

#include "CustomKeypad.h"
#include "IR_Driver.h"
#include "Servo_Driver.h"
#include "LCD_Driver.h"
#include "Sound_Driver.h"
#include "Ultrasonic_Driver.h"
#include "Buzzer.h"

// =================================
//          PASSWORD SYSTEM
// =================================

const char password[] = "2006";

char enteredPassword[5] = "";

byte passwordIndex = 0;

// =================================
//          BUZZER / ALARM
// =================================

Buzzer buzzer(13);

byte wrongAttempts = 0;
const byte MAX_WRONG_ATTEMPTS = 3;

// "teet  teeet  teeeet" -> short, medium, long
void wrongPasswordAlarm()
{
  const unsigned int freq = 1000;

  buzzer.start(freq);
  delay(1000);          // teet
  buzzer.stop();
  delay(300);

  buzzer.start(freq);
  delay(1000);          // teeet
  buzzer.stop();
  delay(300);

  buzzer.start(freq);
  delay(1000);          // teeeet
  buzzer.stop();
}

// =================================
//             DOOR SYSTEM
// =================================

bool doorOpen = false;

// Ultrasonic ignored for this long after the door opens
const unsigned long ULTRASONIC_DELAY = 1000;   // x seconds

unsigned long doorOpenedTime = 0;

byte hashCount = 0;

// =================================
//          LCD AUTO SLEEP
// =================================

const unsigned long LCD_TIMEOUT = 10000;

unsigned long lcdLastActivity = 0;

bool lcdBacklightOn = true;

// =================================
//             LCD DISPLAY
// =================================

void LCD_WakeUp()
{
  if (!lcdBacklightOn)
  {
    LCD_BacklightOn();

    lcdBacklightOn = true;
  }

  lcdLastActivity = millis();
}

// =================================
//          LCD AUTO SLEEP
// =================================

void LCD_CheckTimeout()
{
  if (lcdBacklightOn &&
      millis() - lcdLastActivity >= LCD_TIMEOUT)
  {
    LCD_BacklightOff();

    lcdBacklightOn = false;
  }
}

// =================================
//          LCD SHOW MESSAGE
// =================================

void LCD_ShowMessage(const char* line1, const char* line2)
{
  LCD_WakeUp();

  LCD_Clear();

  LCD_SetCursor(0, 0);
  LCD_Print(line1);

  LCD_SetCursor(0, 1);
  LCD_Print(line2);
}

// =================================
//             OPEN DOOR
// =================================

void openDoor()
{
  if (doorOpen)
  {
    Serial.println("DOOR ALREADY OPEN");

    LCD_ShowMessage("ALREADY OPEN", "DOOR UNLOCKED");

    return;
  }

  LCD_ShowMessage("WELCOME!", "ACCESS GRANTED");

  Servo_Open();

  AutoLock_Arm();

  doorOpen = true;

  doorOpenedTime = millis();   // start the 5s ultrasonic delay

  Serial.println("ACCESS GRANTED");
  Serial.println("DOOR UNLOCKED!");
}

// =================================
//             CLOSE DOOR
// =================================

void closeDoor()
{
  if (!doorOpen)
  {
    Serial.println("DOOR ALREADY LOCKED");

    LCD_ShowMessage("DOOR ALREADY", "LOCKED");

    return;
  }

  Servo_Close();

  AutoLock_Disarm();

  doorOpen = false;

  LCD_ShowMessage("DOOR LOCKED", "SYSTEM SECURE");

  Serial.println("DOOR LOCKED!");
}

// =================================
//          ADD PASSWORD DIGIT
// =================================

void addDigit(char digit)
{
  if (passwordIndex < 4)
  {
    enteredPassword[passwordIndex] = digit;

    passwordIndex++;

    enteredPassword[passwordIndex] = '\0';

    Serial.print("Password: ");

    char maskedPassword[5] = "";

    for (byte i = 0; i < passwordIndex; i++)
    {
      maskedPassword[i] = '*';

      Serial.print('*');
    }

    maskedPassword[passwordIndex] = '\0';

    Serial.println();

    LCD_ShowMessage("PASSWORD:", maskedPassword);
  }
}

// =================================
//          CHECK PASSWORD
// =================================

void checkPassword()
{
  if (doorOpen)
  {
    Serial.println("DOOR ALREADY OPEN");

    LCD_ShowMessage("ALREADY OPEN", "DOOR UNLOCKED");

    passwordIndex = 0;
    enteredPassword[0] = '\0';

    return;
  }

  enteredPassword[passwordIndex] = '\0';

  if (strcmp(enteredPassword, password) == 0)
  {
    Serial.println("CORRECT PASSWORD");

    wrongAttempts = 0;      // reset counter on success

    openDoor();
  }
  else
  {
    wrongAttempts++;

    Serial.println("WRONG PASSWORD");
    Serial.println("ACCESS DENIED");
    Serial.print("Wrong attempts: ");
    Serial.println(wrongAttempts);

    LCD_ShowMessage("WRONG PASSWORD", "ACCESS DENIED");

    if (wrongAttempts >= MAX_WRONG_ATTEMPTS)
    {
      Serial.println("ALARM! 3 WRONG ATTEMPTS");

      LCD_ShowMessage("TOO MANY TRIES", "ALARM!");

      wrongPasswordAlarm();

      wrongAttempts = 0;    // start counting again
    }
  }

  passwordIndex = 0;
  enteredPassword[0] = '\0';
}

// =================================
//        PASSWORD INPUT
// =================================

void passwordInput(char key)
{
  LCD_WakeUp();

  Serial.print("Key Pressed: ");
  Serial.println(key);

  if (key == 'C' || key == '*')
  {
    passwordIndex = 0;

    enteredPassword[0] = '\0';

    hashCount = 0;

    Serial.println("PASSWORD CLEARED");

    LCD_ShowMessage("ENTER PASSWORD", "CLEARED");

    return;
  }

  if (key == '#')
  {
    hashCount++;

    Serial.print("Hash Count: ");
    Serial.println(hashCount);

    if (hashCount == 3)
    {
      closeDoor();

      hashCount = 0;
    }

    return;
  }

  hashCount = 0;

  if (key == 'd')
  {
    checkPassword();

    return;
  }

  if (key >= '0' && key <= '9')
  {
    addDigit(key);
  }
}

// =================================
//           KEYPAD SYSTEM
// =================================

void keypadDetection()
{
  char key = Keypad_GetKey();

  if (key != '\0')
  {
    passwordInput(key);
  }
}

// =================================
//              IR SYSTEM
// =================================

void irDetection()
{
  char key;

  if (IR_GetKey(key))
  {
    Serial.print("IR Key: ");
    Serial.println(key);

    passwordInput(key);
  }
}

// =================================
//            SOUND SYSTEM
// =================================

void soundDetection()
{
  if (Sound_Detect())
  {
    Serial.println("VALID SOUND ACCESS");

    openDoor();
  }
}

// =================================
//          AUTO LOCK SYSTEM
// =================================

void autoLockDetection()
{
  // Ignore the ultrasonic for 5 seconds after the door opens
  if (doorOpen && millis() - doorOpenedTime < ULTRASONIC_DELAY)
  {
    return;
  }

  if (AutoLock_ShouldLock())
  {
    Serial.println("DOOR CLOSED DETECTED - AUTO LOCK");

    closeDoor();
  }
}

// =================================
//               SETUP
// =================================

void setup()
{
  Serial.begin(9600);

  Keypad_Init();

  IR_Init();

  Servo_Init();

  LCD_Init();

  Sound_Init();

  Ultrasonic_Init();

  buzzer.begin();

  LCD_WakeUp();

  LCD_ShowMessage("SMART DOOR LOCK", "SYSTEM READY");

  Serial.println("======================");
  Serial.println("SMART DOOR LOCK");
  Serial.println("SYSTEM READY");
  Serial.println("======================");

  Serial.println("Password: ****");
  Serial.println("Lock: Press # three times");
  Serial.println("Sound: 3 Claps to OPEN");
  Serial.println("Servo: LOCK / OPEN");
  Serial.println("Ultrasonic: AUTO LOCK when door closes");
  Serial.println("Alarm: 3 wrong passwords");

  delay(2000);

  LCD_ShowMessage("ENTER PASSWORD", "READY...");
}

// =================================
//                LOOP
// =================================

void loop()
{
  keypadDetection();

  irDetection();

  soundDetection();

  autoLockDetection();

  LCD_CheckTimeout();
}