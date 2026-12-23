// src/f4staging/f4blk_140e90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e971f0
namespace f4m_140e971f0 {
class TESWorldSpace:public TESForm{};TESForm* FUN_140152c90(unsigned);struct Point{float x,y,z;};struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06bc0(unsigned*);void FUN_140009f10(unsigned*);};
struct Object{TESWorldSpace* world;void* field8;void* field10;Point field18,field24;void* field30;void* field38;void* field40;unsigned field48,field4c,field50;unsigned char field54,field55,field56,field57;bool enabled;void FUN_140e971f0(Buffer*);};
void Object::FUN_140e971f0(Buffer* b){b->FUN_140d06e20(&enabled,1,1);if(enabled){unsigned id=0;b->FUN_140d06bc0(&id);world=dynamic_cast<TESWorldSpace*>(FUN_140152c90(id));b->FUN_140d06e20(&field18,12,4);b->FUN_140d06e20(&field24,12,4);b->FUN_140009f10(&field48);b->FUN_140009f10(&field4c);b->FUN_140d06e20(&field54,1,1);b->FUN_140d06e20(&field55,1,1);b->FUN_140d06e20(&field56,1,1);b->FUN_140d06e20(&field57,1,1);}}
}   // namespace f4m_140e971f0

// @f4 0x140e97310
namespace f4m_140e97310 {
struct Object;
struct Owner;
Owner* FUN_140e97370(Object* object);
void FUN_140ef08d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e97310(Object* object)
{
    FUN_140ef08d0(FUN_140e97370(object), object);
}
}   // namespace f4m_140e97310

// @f4 0x140e97340
namespace f4m_140e97340 {
struct Object;
struct Owner;
Owner* FUN_140e97370(Object* object);
void FUN_140ef8840(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e97340(Object* object)
{
    FUN_140ef8840(FUN_140e97370(object), object);
}
}   // namespace f4m_140e97340

// @f4 0x140e97370
namespace f4m_140e97370 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ac89f8;
extern EventSource DAT_145ac89a0;
void FUN_142be21a0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140e97370()
{
	if (!(DAT_145ac89f8 & 1))
	{
		DAT_145ac89f8 |= 1;
		DAT_145ac89a0.kLock.owningThread = 0;
		DAT_145ac89a0.kLock.lockCount = 0;
		(void)DAT_145ac89a0.kLock;
		InitArray(&DAT_145ac89a0.kSinks);
		InitArray(&DAT_145ac89a0.kPendingRegister);
		InitArray(&DAT_145ac89a0.kPendingUnregister);
		DAT_145ac89a0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be21a0);
	}
	return &DAT_145ac89a0;
}
}   // namespace f4m_140e97370

// @f4 0x140e97410
namespace f4m_140e97410 {
struct Values
{
    uint32_t first;
    uint64_t second;
};

void* FUN_140e97370();
void FUN_140ee9af0(void* object, Values* values);

void FUN_140e97410(uint32_t first, uint64_t second)
{
    Values values;
    values.first = first;
    values.second = second;
    void* object = FUN_140e97370();
    FUN_140ee9af0(object, &values);
}
}   // namespace f4m_140e97410
