#ifndef NULL_COMMAND_H
#define NULL_COMMAND_H

// 空指令
#define Null_NULL 0x00

// 栈操作
#define Null_PUSH 0x10
#define Null_POP 0x11
#define Null_DUP 0x12
#define Null_SWAP 0x13
#define Null_APUSH 0x14
#define Null_APULL 0x15

#define Null_ADD 0x20
#define Null_SUB 0x21
#define Null_MUL 0x22
#define Null_DIV 0x23

#define Null_AND 0x24
#define Null_OR 0x25
#define Null_NOT 0x26
#define Null_CMP 0x27

#define Null_LOAD 0x30
#define Null_STORE 0x31
#define Null_FLOAD 0x32

#define Null_JMP 0x40
#define Null_JZ 0x41
#define Null_JNZ 0x42
#define Null_WHERE 0x43
#define Null_JMPS 0x44
#define Null_JZS 0x45
#define Null_JNZS 0x46

// 终止指令
#define Null_END 0xFF

#endif