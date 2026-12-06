#include <Arduino.h>
#include "Null/interpreter.h"

extern uint16_t *StackPptr; // 指向当前栈的地址
extern uint8_t *Pptr;       // 指向指令的地址

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  // ===== JZ / JNZ 测试程序 =====
  // 期望最终栈(底->顶): 1111 2222 3333 4444，代表 4 条分支全部正确。
  // 若串口打印的 Program Address 出现 24/25 或 53/54（操作数字节），
  // 说明 JZ/JNZ 在“不跳转”时未跳过 2B 操作数，存在缺陷。

  // 用例A：两数相等 => ZF=1 => JZ 应跳转
  Program[0] = 0x10; Program[1] = 0x00; Program[2] = 0x05; // PUSH 0x0005
  Program[3] = 0x10; Program[4] = 0x00; Program[5] = 0x05; // PUSH 0x0005
  Program[6] = 0x27;                                       // CMP -> ZF=1
  Program[7] = 0x41; Program[8] = 0x00; Program[9] = 0x0D; // JZ 0x000D (应跳)
  Program[10] = 0x40; Program[11] = 0x00; Program[12] = 0x3B; // JMP FAIL (未跳即失败)
  Program[13] = 0x10; Program[14] = 0x11; Program[15] = 0x11; // A_ok: PUSH 0x1111

  // 用例B：两数不等 => ZF=0 => JZ 不应跳转
  Program[16] = 0x10; Program[17] = 0x00; Program[18] = 0x05; // PUSH 0x0005
  Program[19] = 0x10; Program[20] = 0x00; Program[21] = 0x06; // PUSH 0x0006
  Program[22] = 0x27;                                       // CMP -> ZF=0
  Program[23] = 0x41; Program[24] = 0x00; Program[25] = 0x3B; // JZ FAIL (不应跳)
  Program[26] = 0x10; Program[27] = 0x22; Program[28] = 0x22; // B_ok: PUSH 0x2222

  // 用例C：两数不等 => ZF=0 => JNZ 应跳转
  Program[29] = 0x10; Program[30] = 0x00; Program[31] = 0x05; // PUSH 0x0005
  Program[32] = 0x10; Program[33] = 0x00; Program[34] = 0x06; // PUSH 0x0006
  Program[35] = 0x27;                                       // CMP -> ZF=0
  Program[36] = 0x42; Program[37] = 0x00; Program[38] = 0x2A; // JNZ 0x002A (应跳)
  Program[39] = 0x40; Program[40] = 0x00; Program[41] = 0x3B; // JMP FAIL (未跳即失败)
  Program[42] = 0x10; Program[43] = 0x33; Program[44] = 0x33; // C_ok: PUSH 0x3333

  // 用例D：两数相等 => ZF=1 => JNZ 不应跳转
  Program[45] = 0x10; Program[46] = 0x00; Program[47] = 0x05; // PUSH 0x0005
  Program[48] = 0x10; Program[49] = 0x00; Program[50] = 0x05; // PUSH 0x0005
  Program[51] = 0x27;                                       // CMP -> ZF=1
  Program[52] = 0x42; Program[53] = 0x00; Program[54] = 0x3B; // JNZ FAIL (不应跳)
  Program[55] = 0x10; Program[56] = 0x44; Program[57] = 0x44; // D_ok: PUSH 0x4444

  Program[58] = 0xFF;                                       // END
  // FAIL：任一分支错误时到此，压入 0x0BAD 并结束
  Program[59] = 0x10; Program[60] = 0x0B; Program[61] = 0xAD; // PUSH 0x0BAD
  Program[62] = 0xFF;                                       // END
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
