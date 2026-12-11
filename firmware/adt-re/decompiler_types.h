#ifndef ADT_DECOMPILER_TYPES_H
#define ADT_DECOMPILER_TYPES_H
/* Scalar aliases used by Ghidra C-like output. Register globals, compiler
 * intrinsics and inferred call signatures still require interpretation. */
#include <stdint.h>
#include <stdbool.h>
typedef uint8_t byte;
typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined3;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef void code;
#endif
