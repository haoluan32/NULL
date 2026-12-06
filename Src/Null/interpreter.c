#include <Arduino.h>
#include <stdint.h>
#include <stdbool.h>

#include "Null/interpreter.h"
#include "Null/Null_Command.h"

uint8_t Program[256]; // 存放程序的内存空间(只读)
uint16_t Heap[64];    // 堆内存内存空间
uint16_t Stack[64];   // 栈内存内存空间
uint16_t ArgReg[16];   // 参数寄存器内存空间(操作模式与栈内存一致,仅指令名称不同)
uint8_t FlagReg[8];   // 标志位寄存器内存空间(操作模式与堆内存一致,仅指令名称不同,只读)

const uint8_t *Eptr = &Program[0]; // 入口点程序地址
uint8_t *Pptr = &Program[0];       // 指向指令的地址

const uint16_t *StackEptr = &Stack[0]; // 栈入口点地址
uint16_t *StackPptr = &Stack[0];       // 指向当前栈的地址

const uint16_t *ArgEptr = &ArgReg[0]; // 参数寄存器入口点地址
uint16_t *ArgPptr = &ArgReg[0];       // 指向当前参数寄存器的地址

void PUSH()
{
    uint8_t hi = *(++Pptr);
    uint8_t lo = *(++Pptr);
    *StackPptr = ((uint16_t)hi << 8) | lo;
    StackPptr++;
}

void POP()
{
    StackPptr--; // 将栈指针向前移动一个位置
}

void DUP()
{
    uint16_t value = *(StackPptr - 1); // 获取栈顶的值
    *StackPptr = value;                // 将栈顶的值复制到栈中
    StackPptr++;                       // 将栈指针向后移动一个位置
}

void SWAP()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    *(StackPptr - 1) = value2;          // 将栈顶的下一个值赋值给栈顶
    *(StackPptr - 2) = value1;          // 将栈顶的值赋值给栈顶的下一个位置
}

void APUSH()
{
    uint16_t value = *(StackPptr - 1); // 获取栈顶的值
    *ArgPptr = value;                  // 将栈顶的值复制到参数寄存器中
    ArgPptr++;                         // 将参数寄存器指针向后移动一个位置
}

void APULL()
{
    ArgPptr--;             // 将参数寄存器指针向前移动一个位置
    *StackPptr = *ArgPptr; // 将参数寄存器中的值复制到栈中
    StackPptr++;           // 将栈指针向后移动一个位置
}

void ADD()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    uint16_t result = value1 + value2;  // 将两个值相加
    StackPptr -= 2;                     // 将栈指针向前移动两个位置
    *StackPptr = result;                // 将结果压入栈中
    StackPptr++;                        // 将栈指针向后移动一个位置
}

void SUB()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    uint16_t result = value1 - value2;  // 将两个值相减
    StackPptr -= 2;                     // 将栈指针向前移动两个位置
    *StackPptr = result;                // 将结果压入栈中
    StackPptr++;                        // 将栈指针向后移动一个位置
}

void MUL()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    uint16_t result = value1 * value2;  // 将两个值相乘
    StackPptr -= 2;                     // 将栈指针向前移动两个位置
    *StackPptr = result;                // 将结果压入栈中
    StackPptr++;                        // 将栈指针向后移动一个位置
}

void DIV()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    uint16_t result = 0;
    if (value2 != 0)
    {
        result = (uint16_t)(value1 / value2); // 将两个值相除
    }
    StackPptr -= 2;      // 将栈指针向前移动两个位置
    *StackPptr = result; // 将结果压入栈中
    StackPptr++;         // 将栈指针向后移动一个位置
}

void AND()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    uint16_t result = value1 & value2;  // 将两个值进行按位与操作
    StackPptr -= 2;                     // 将栈指针向前移动两个位置
    *StackPptr = result;                // 将结果压入栈中
    StackPptr++;                        // 将栈指针向后移动一个位置
}

void OR()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    uint16_t result = value1 | value2;  // 将两个值进行按位或操作
    StackPptr -= 2;                     // 将栈指针向前移动两个位置
    *StackPptr = result;                // 将结果压入栈中
    StackPptr++;                        // 将栈指针向后移动一个位置
}

void NOT()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t result = ~value1;          // 对值进行按位取反操作
    StackPptr -= 1;                     // 将栈指针向前移动一个位置
    *StackPptr = result;                // 将结果压入栈中
    StackPptr++;                        // 将栈指针向后移动一个位置
}

void CMP()
{
    uint16_t value1 = *(StackPptr - 1); // 获取栈顶的值
    uint16_t value2 = *(StackPptr - 2); // 获取栈顶的下一个值
    FlagReg[1] = value1 == value2;      // 将两个值进行相等比较
    FlagReg[2] = value1 > value2;       // 将两个值进行大于比较
}

void LOAD()
{
    uint8_t address = *(++Pptr);
    *StackPptr= Heap[address];
    StackPptr++;
}

void FLOAD()
{
    uint8_t address = *(++Pptr);
    *StackPptr= FlagReg[address];
    StackPptr++;
}

void STORE()
{
    uint8_t address = *(++Pptr);
    Heap[address] = *(StackPptr - 1);
    StackPptr--;
}

void JMP()
{
    uint8_t hi = *(++Pptr);
    uint8_t lo = *(++Pptr);
    Pptr = &Program[(((uint16_t)hi << 8) | lo) - 1]; // -1 是因为在 execute() 中会对 Pptr 进行自增操作
}

void JZ()
{
    uint8_t hi = *(++Pptr);
    uint8_t lo = *(++Pptr);
    if (FlagReg[1] == 1)
    {
        Pptr = &Program[(((uint16_t)hi << 8) | lo) - 1]; // -1 是因为在 execute() 中会对 Pptr 进行自增操作
    }
}

void JNZ()
{
    uint8_t hi = *(++Pptr);
    uint8_t lo = *(++Pptr);
    if (FlagReg[1] != 1)
    {
        Pptr = &Program[(((uint16_t)hi << 8) | lo) - 1]; // -1 是因为在 execute() 中会对 Pptr 进行自增操作
    }
}

void WHERE()
{
    *StackPptr = (uint16_t)(Pptr - Eptr); // 将当前指令地址压入栈中
    StackPptr++;                          // 将栈指针向后移动一个位置
}

void JMPS()
{
    Pptr = &Program[(*(StackPptr - 1)) - 1]; // -1 是因为在 execute() 中会对 Pptr 进行自增操作
}

void JZS()
{
    if (FlagReg[1] == 1)
    {
        Pptr = &Program[(*(StackPptr - 1)) - 1]; // -1 是因为在 execute() 中会对 Pptr 进行自增操作
    }
}

void JNZS()
{
    if (FlagReg[1] != 1)
    {
        Pptr = &Program[(*(StackPptr - 1)) - 1]; // -1 是因为在 execute() 中会对 Pptr 进行自增操作
    }
}

void END()
{
    FlagReg[0] = 0x00; // 设置标志位寄存器的第一个标志位为0，表示程序结束
}

void Nullvm_Init()
{
    for (int i = 0; i < 256; i++)
    {
        Program[i] = 0x00; // 初始化程序内存空间为0
    }

    for (int i = 0; i < 8; i++)
    {
        FlagReg[i] = 0x00; // 初始化标志位寄存器内存空间为0
    }
}

void execute()
{
    if (FlagReg[0] == 0x00)
    {
        // 如果标志位寄存器的第一个标志位为0，表示程序已经结束，直接返回
        return;
    }

    switch (*Pptr)
    {

    case Null_NULL:
        // This is a null command, do nothing
        break;

    case Null_PUSH:
        PUSH();
        break;

    case Null_END:
        END();
        break;

    case Null_POP:
        POP();
        break;

    case Null_DUP:
        DUP();
        break;

    case Null_SWAP:
        SWAP();
        break;

    case Null_ADD:
        ADD();
        break;

    case Null_SUB:
        SUB();
        break;

    case Null_MUL:
        MUL();
        break;

    case Null_DIV:
        DIV();
        break;

    case Null_AND:
        AND();
        break;

    case Null_OR:
        OR();
        break;

    case Null_NOT:
        NOT();
        break;

    case Null_CMP:
        CMP();
        break;

    case Null_STORE:
        STORE();
        break;

    case Null_LOAD:
        LOAD();
        break;

    case Null_JMP:
        JMP();
        break;

    case Null_JZ:
        JZ();
        break;

    case Null_JNZ:
        JNZ();
        break;

    case Null_JMPS:
        JMPS();
        break;

    case Null_JZS:
        JZS();
        break;

    case Null_JNZS:
        JNZS();
        break;

    case Null_WHERE:
        WHERE();
        break;

    case Null_FLOAD:
        FLOAD();
        break;

    case Null_APUSH:
        APUSH();
        break;

    case Null_APULL:
        APULL();
        break;
    }
    Pptr++;
}
