#include <Arduino.h>
#include "Null/interpreter.h"

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  Program[0] = 0x10; // PUSH command
  Program[1] = 0xff;
  Program[2] = 0x10; // PUSH command
  Program[3] = 0x32;

  execute();
  Serial.println(Stack[0]); // 输出栈顶的值
  execute();
  Serial.println(Stack[1]); // 输出栈顶的值
}

void loop()
{
}
