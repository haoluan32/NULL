#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

    extern uint8_t Program[256];
    extern uint16_t Heap[64];
    extern uint16_t Stack[64];
    extern uint16_t ArgReg[16];
    extern uint8_t FlagReg[8];

    void Nullvm_Init();
    void execute();

#ifdef __cplusplus
}
#endif

#endif