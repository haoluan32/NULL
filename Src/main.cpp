#include <Arduino.h>
#include "Null/interpreter.h"

extern uint16_t *StackPptr; // 指向当前栈的地址
extern uint8_t *Pptr;       // 指向指令的地址

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  // ===== APUSH / APULL / FLOAD 测试程序 =====
  // 正确实现预期最终栈 Stack[0..4] (十六进制, SP=5):
  //   2222 1111 AAAA 1 0
  //   2222/1111 : APUSH/APULL 后进先出，且 16 位不被截断
  //   AAAA       : FLOAD 应“压栈”而非覆盖已有栈顶
  //   1 / 0      : FLOAD 1 读到 ZF=1；FLOAD 2 读到 SF=0
  // 当前实现的预测结果(有缺陷): 22 11 1 0 0（见说明）。

  // 用例A：APUSH 复制栈顶到 ArgReg，APULL 取回；验证 16 位与 LIFO 顺序
  Program[0] = 0x10; Program[1] = 0x11; Program[2] = 0x11; // PUSH 0x1111
  Program[3] = 0x14;                                       // APUSH -> ArgReg[0]
  Program[4] = 0x11;                                       // POP
  Program[5] = 0x10; Program[6] = 0x22; Program[7] = 0x22; // PUSH 0x2222
  Program[8] = 0x14;                                       // APUSH -> ArgReg[1]
  Program[9] = 0x11;                                       // POP
  Program[10] = 0x15;                                      // APULL -> 应压入 0x2222
  Program[11] = 0x15;                                      // APULL -> 应压入 0x1111

  // 用例B：先造 ZF=1、SF=0，再用 FLOAD 读取标志（并检查不覆盖栈顶哨兵）
  Program[12] = 0x10; Program[13] = 0xAA; Program[14] = 0xAA; // PUSH 0xAAAA (哨兵)
  Program[15] = 0x10; Program[16] = 0x00; Program[17] = 0x05; // PUSH 0x0005
  Program[18] = 0x10; Program[19] = 0x00; Program[20] = 0x05; // PUSH 0x0005
  Program[21] = 0x27;                                       // CMP -> ZF=1, SF=0
  Program[22] = 0x11; Program[23] = 0x11;                   // POP POP (保留哨兵)
  Program[24] = 0x32; Program[25] = 0x01;                   // FLOAD 1 -> 应压入 0x0001
  Program[26] = 0x32; Program[27] = 0x02;                   // FLOAD 2 -> 应压入 0x0000
  Program[28] = 0xFF;                                       // END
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
    delay(1000);
  }
  execute();
}
