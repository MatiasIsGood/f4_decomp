// src/f4staging/f4blk_140e90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140e909e0
namespace f4m_140e909e0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Clone;
struct UnknownBase_FUN_141ba68d0 {virtual void slot0();void* field8;unsigned short flags,field12;unsigned int field14;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
UnknownBase_FUN_141ba68d0();};
// src: original RTTI BSDoorHavokController.
struct BSDoorHavokController:UnknownBase_FUN_141ba68d0 {unsigned char field48;BSDoorHavokController():field48(0){}void FUN_141ba6410(BSDoorHavokController*,Clone*);BSDoorHavokController* FUN_140e909e0(Clone*);};
BSDoorHavokController* BSDoorHavokController::FUN_140e909e0(Clone* clone){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(BSDoorHavokController),0,false);BSDoorHavokController* result=storage?new(storage)BSDoorHavokController:0;FUN_141ba6410(result,clone);result->flags&=(unsigned short)~8;return result;}
}   // namespace f4m_140e909e0
