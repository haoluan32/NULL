#include <Arduino.h>
#include "Null/interpreter.h"

extern uint16_t *StackPptr; // 指向当前栈的地址
extern uint8_t *Pptr;       // 指向指令的地址

void setup()
{
  Serial.begin(9600);
  Nullvm_Init();

  FlagReg[0] = 0x01; // 设置标志位寄存器的第一个标志位为1，表示程序开始

  // ===== JMPS / JZS / JNZS / WHERE 测试程序 =====
  // 期望最终栈(Stack[0..10], 十六进制):
  //   7 AAAA 1A BBBB 52 CCCC 3D DDDD 52 EEEE 50
  // 其中 AAAA/BBBB/CCCC/DDDD/EEEE 为各用例通过标记，
  // 7/1A/52/3D/52 是被读取却未弹出的跳转目标(验证“无栈效果”)，
  // 50 为 WHERE 压入的自身地址(80)。若某分支错误会走到 FAIL 并压入 0BAD。

  // 用例A：JMPS 无条件跳转（目标来自栈顶）
  Program[0] = 0x10; Program[1] = 0x00; Program[2] = 0x07; // PUSH 0x0007 (目标A=7)
  Program[3] = 0x44;                                       // JMPS
  Program[4] = 0x40; Program[5] = 0x00; Program[6] = 0x52; // JMP FAIL (未跳即失败)
  Program[7] = 0x10; Program[8] = 0xAA; Program[9] = 0xAA; // A_ok: PUSH 0xAAAA

  // 用例B：两数相等 => ZF=1 => JZS 应跳转
  Program[10] = 0x10; Program[11] = 0x00; Program[12] = 0x05; // PUSH 0x0005
  Program[13] = 0x10; Program[14] = 0x00; Program[15] = 0x05; // PUSH 0x0005
  Program[16] = 0x27;                                       // CMP -> ZF=1
  Program[17] = 0x11; Program[18] = 0x11;                   // POP POP (清掉 CMP 操作数)
  Program[19] = 0x10; Program[20] = 0x00; Program[21] = 0x1A; // PUSH 0x001A (目标B=26)
  Program[22] = 0x45;                                       // JZS
  Program[23] = 0x40; Program[24] = 0x00; Program[25] = 0x52; // JMP FAIL (未跳即失败)
  Program[26] = 0x10; Program[27] = 0xBB; Program[28] = 0xBB; // B_ok: PUSH 0xBBBB

  // 用例C：两数不等 => ZF=0 => JZS 不应跳转
  Program[29] = 0x10; Program[30] = 0x00; Program[31] = 0x05; // PUSH 0x0005
  Program[32] = 0x10; Program[33] = 0x00; Program[34] = 0x06; // PUSH 0x0006
  Program[35] = 0x27;                                       // CMP -> ZF=0
  Program[36] = 0x11; Program[37] = 0x11;                   // POP POP
  Program[38] = 0x10; Program[39] = 0x00; Program[40] = 0x52; // PUSH FAIL (不应跳)
  Program[41] = 0x45;                                       // JZS
  Program[42] = 0x10; Program[43] = 0xCC; Program[44] = 0xCC; // C_ok: PUSH 0xCCCC

  // 用例D：两数不等 => ZF=0 => JNZS 应跳转
  Program[45] = 0x10; Program[46] = 0x00; Program[47] = 0x05; // PUSH 0x0005
  Program[48] = 0x10; Program[49] = 0x00; Program[50] = 0x06; // PUSH 0x0006
  Program[51] = 0x27;                                       // CMP -> ZF=0
  Program[52] = 0x11; Program[53] = 0x11;                   // POP POP
  Program[54] = 0x10; Program[55] = 0x00; Program[56] = 0x3D; // PUSH 0x003D (目标D=61)
  Program[57] = 0x46;                                       // JNZS
  Program[58] = 0x40; Program[59] = 0x00; Program[60] = 0x52; // JMP FAIL (未跳即失败)
  Program[61] = 0x10; Program[62] = 0xDD; Program[63] = 0xDD; // D_ok: PUSH 0xDDDD

  // 用例E：两数相等 => ZF=1 => JNZS 不应跳转
  Program[64] = 0x10; Program[65] = 0x00; Program[66] = 0x05; // PUSH 0x0005
  Program[67] = 0x10; Program[68] = 0x00; Program[69] = 0x05; // PUSH 0x0005
  Program[70] = 0x27;                                       // CMP -> ZF=1
  Program[71] = 0x11; Program[72] = 0x11;                   // POP POP
  Program[73] = 0x10; Program[74] = 0x00; Program[75] = 0x52; // PUSH FAIL (不应跳)
  Program[76] = 0x46;                                       // JNZS
  Program[77] = 0x10; Program[78] = 0xEE; Program[79] = 0xEE; // E_ok: PUSH 0xEEEE
  Program[80] = 0x43;                                       // WHERE -> 压入 0x0050(80)
  Program[81] = 0xFF;                                       // END

  // FAIL：任一分支错误时到此，压入 0x0BAD 并结束
  Program[82] = 0x10; Program[83] = 0x0B; Program[84] = 0xAD; // PUSH 0x0BAD
  Program[85] = 0xFF;                                       // END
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
