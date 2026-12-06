#include <Arduino.h>
#include "Null/interpreter.h"

extern uint8_t *StackPptr; // 指向当前栈的地址

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  Program[0] = 0x10; // PUSH command
  Program[1] = 0xff;
  Program[2] = 0x10; // PUSH command
  Program[3] = 0x32;
  Program[4] = 0x12;
  Program[5] = 0x11;
  Program[6] = 0x13;
  Program[7] = 0xFF;
}

void loop()
{
  execute();
  if (FlagReg[0] == 0x01)
  {
    Serial.print(micros());
    Serial.println(":");
    Serial.print(F("Stack Address : "));
    Serial.println((uint16_t)StackPptr, HEX);
    for (int i = 0; i < 12; i++)
    {
      Serial.print("Stack[");
      Serial.print(i);
      Serial.print("]: ");
      Serial.println(Stack[i], HEX);
    }
    delay(1000);
  }
}
