// src/f4staging/f4blk_141220000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x1412206d0
namespace f4m_1412206d0 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Allocated{static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}};
struct Inner_FUN_140794f40:Allocated{char fields[0x180];Inner_FUN_140794f40();};
struct Outer_FUN_14120e210:Allocated{virtual void Destroy(unsigned);long count;char fields[0x164];Outer_FUN_14120e210(Inner_FUN_140794f40*);};
struct Owner{Outer_FUN_14120e210* value;Outer_FUN_14120e210* FUN_1412206d0();};
Outer_FUN_14120e210* Owner::FUN_1412206d0(){Outer_FUN_14120e210* created=new Outer_FUN_14120e210(new Inner_FUN_140794f40);Outer_FUN_14120e210* old=value;if(created!=old){if(created)_InterlockedIncrement(&created->count);value=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}return value;}
}   // namespace f4m_1412206d0
