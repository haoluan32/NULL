#include <Arduino.h>
#include "Null/interpreter.h"

extern uint8_t *StackPptr; // 指向当前栈的地址
extern uint8_t *Pptr;      // 指向指令的地址

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  Program[0] = 0x10; // PUSH command
  Program[1] = 0x10;
  Program[2] = 0x10; // PUSH command
  Program[3] = 0x32;
  Program[4] = 0x20;
  Program[5] = 0x10; // PUSH command
  Program[6] = 0x44;
  Program[7] = 0x21;
  Program[8] = 0x10; // PUSH command
  Program[9] = 0x02;
  Program[10] = 0x22;
  Program[11] = 0x10; // PUSH command
  Program[12] = 0x40;
  Program[13] = 0x23;
  Program[14] = 0xFF;
}

void loop()
{

  if (FlagReg[0] == 0x01)
  {
    Serial.print(micros());
    Serial.println(":");
    Serial.print(F("Program Address : "));
    Serial.println((uint16_t)(Pptr - (&Program[0])), HEX);
    Serial.print(F("Stack Address : "));
    Serial.println((uint16_t)(StackPptr - (&Stack[0])), HEX);
    for (int i = 0; i < 12; i++)
    {
      Serial.print("Stack[");
      Serial.print(i);
      Serial.print("]: ");
      Serial.println(Stack[i], HEX);
    }
    delay(1000);
  }
  execute();
}
