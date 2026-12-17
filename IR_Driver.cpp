
//Te Elkateeeeeeeeeeeeeeeeeb 3amaaaaaaaak

#include "IR_Driver.h"

#include <IRremote.hpp>

#define IR_PIN 2

// =================================
//             IR MAPPING
// =================================

char IR_MapCommand(uint8_t command)
{
  switch (command)
  {
    case 0x45: return '1';
    case 0x46: return '2';
    case 0x47: return '3';

    case 0x44: return '4';
    case 0x40: return '5';
    case 0x43: return '6';

    case 0x07: return '7';
    case 0x15: return '8';
    case 0x09: return '9';

    case 0x19: return '0';

    case 0x0D: return '#';
    case 0x16: return '*';

    case 0x1C: return 'd';
  }

  return '\0';
}

// =================================
//          INITIALIZATION
// =================================

void IR_Init(void)
{
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
}

// =================================
//             GET KEY
// =================================

bool IR_GetKey(char &key)
{
  if (IrReceiver.decode())
  {
    bool received = false;

    if (!(IrReceiver.decodedIRData.flags &
          IRDATA_FLAGS_IS_REPEAT))
    {
      uint8_t command =
        IrReceiver.decodedIRData.command;

      key = IR_MapCommand(command);

      if (key != '\0')
      {
        received = true;
      }
    }

    IrReceiver.resume();

    return received;
  }

  return false;
}
