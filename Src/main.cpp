#include <Arduino.h>
#include "Null/interpreter.h"

extern uint16_t *StackPptr; // 指向当前栈的地址
extern uint8_t *Pptr;       // 指向指令的地址

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  Program[0] = 0x10;  // PUSH 0x0010
  Program[1] = 0x00;  // 高字节
  Program[2] = 0x10;  // 低字节
  Program[3] = 0x10;  // PUSH 0x0032
  Program[4] = 0x00;  // 高字节
  Program[5] = 0x32;  // 低字节
  Program[6] = 0x31;  // STORE
  Program[7] = 0x01;  // Address 0x01
  Program[8] = 0x11;  // POP
  Program[9] = 0x10;  // PUSH 0x0032
  Program[10] = 0x00; // hi
  Program[11] = 0x80; // lo
  Program[12] = 0x30; // LOAD
  Program[13] = 0x01; // address
  Program[14] = 0xFF; // END
  Program[15] = 0x10; // PUSH 0x0040
  Program[16] = 0x00; // 高字节
  Program[17] = 0x40; // 低字节
  Program[18] = 0x23; // DIV
  Program[19] = 0xFF; // END
}

void loop()
{

  if (FlagReg[0] == 0x01)
  {
    Serial.print(micros());
    Serial.println(":");
    Serial.print(F("Program Address : "));
    Serial.println((uint16_t)(Pptr - (&Program[0])));
    Serial.print(F("Stack Address : "));
    Serial.println((uint16_t)(StackPptr - (&Stack[0])));
    for (int i = 0; i < 12; i++)
    {
      Serial.print("Stack[");
      Serial.print(i);
      Serial.print("]: ");
      Serial.println(Stack[i], HEX);
    }
    for (int i = 0; i < 8; i++)
    {
      Serial.print("HEAP[");
      Serial.print(i);
      Serial.print("]: ");
      Serial.println(Heap[i], HEX);
    }
    delay(1000);
  }
  execute();
}
