// src/f4staging/f4blk_140ec0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ec2130
namespace f4m_140ec2130 {
extern __declspec(thread) uint32_t DAT_146a8c8d0;
extern __declspec(thread) uint32_t DAT_146a8c8d4;

uint64_t FUN_140ec2130(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(arg2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1) = static_cast<uint8_t>(arg3);
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        DAT_146a8c8d4 = (DAT_146a8c8d4 + 1);
    }
    const uint8_t value421 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value421 == 0)) {
        DAT_146a8c8d0 = (DAT_146a8c8d0 + 1);
    }
    return arg1;
}
}   // namespace f4m_140ec2130

// @f4 0x140ec2180
namespace f4m_140ec2180 {
extern __declspec(thread) uint32_t DAT_146a8c8d4;
extern __declspec(thread) uint32_t DAT_146a8c8d0;

void FUN_140ec2180(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value1 == 0)) {
        DAT_146a8c8d0 = (DAT_146a8c8d0 - 1);
    }
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(arg1);
    if (!(value361 == 0)) {
        DAT_146a8c8d4 = (DAT_146a8c8d4 - 1);
    }
}
}   // namespace f4m_140ec2180

// @f4 0x140ec21d0
namespace f4m_140ec21d0 {
extern __declspec(thread) uint32_t DAT_146a8c8d4;

bool FUN_140ec21d0()
{
    const uint32_t value261 = DAT_146a8c8d4;
    return value261 != 0;
}
}   // namespace f4m_140ec21d0

// @f4 0x140ec2200
namespace f4m_140ec2200 {
extern __declspec(thread) uint32_t DAT_146a8c8d0;

bool FUN_140ec2200()
{
    const uint32_t value261 = DAT_146a8c8d0;
    return value261 != 0;
}
}   // namespace f4m_140ec2200

// @f4 0x140ec2430
namespace f4m_140ec2430 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140ec2430: notify the optional object, then report success.
int FUN_140ec2430(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ec2430

// @f4 0x140ec2460
namespace f4m_140ec2460 {
// FUN_140ec2460: calls slot 6 of the object when there is one; always reports success.

class SlotSixObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Update();
};

unsigned int FUN_140ec2460(SlotSixObject* a_object)
{
    if (a_object) {
        a_object->Update();
    }
    return 1;
}
}   // namespace f4m_140ec2460

// @f4 0x140ec24a0
namespace f4m_140ec24a0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ec24a0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140ec24a0

// @f4 0x140ec24d0
namespace f4m_140ec24d0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ec24d0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140ec24d0

// @f4 0x140ec2520
namespace f4m_140ec2520 {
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
extern unsigned int DAT_145ac7cd8;
extern EventSource DAT_145ac7c80;
void FUN_142be0d00();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2520()
{
	if (!(DAT_145ac7cd8 & 1))
	{
		DAT_145ac7cd8 |= 1;
		DAT_145ac7c80.kLock.owningThread = 0;
		DAT_145ac7c80.kLock.lockCount = 0;
		(void)DAT_145ac7c80.kLock;
		InitArray(&DAT_145ac7c80.kSinks);
		InitArray(&DAT_145ac7c80.kPendingRegister);
		InitArray(&DAT_145ac7c80.kPendingUnregister);
		DAT_145ac7c80.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0d00);
	}
	return &DAT_145ac7c80;
}
}   // namespace f4m_140ec2520

// @f4 0x140ec25c0
namespace f4m_140ec25c0 {
uint64_t FUN_140ec2520();
uint64_t FUN_140ee58f0(uint64_t, uint64_t);

void FUN_140ec25c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    if (arg1 == 0) {
        return;
    }
    localState1.value1 = arg1;
    localState1.value2 = arg2;
    localState1.value3 = static_cast<uint8_t>(arg3);
    const uint64_t callResult1 = FUN_140ec2520();
    FUN_140ee58f0(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_140ec25c0

// @f4 0x140ec2600
namespace f4m_140ec2600 {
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
extern unsigned int DAT_145ac7d38;
extern EventSource DAT_145ac7ce0;
void FUN_142be0940();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2600()
{
	if (!(DAT_145ac7d38 & 1))
	{
		DAT_145ac7d38 |= 1;
		DAT_145ac7ce0.kLock.owningThread = 0;
		DAT_145ac7ce0.kLock.lockCount = 0;
		(void)DAT_145ac7ce0.kLock;
		InitArray(&DAT_145ac7ce0.kSinks);
		InitArray(&DAT_145ac7ce0.kPendingRegister);
		InitArray(&DAT_145ac7ce0.kPendingUnregister);
		DAT_145ac7ce0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0940);
	}
	return &DAT_145ac7ce0;
}
}   // namespace f4m_140ec2600

// @f4 0x140ec26a0
namespace f4m_140ec26a0 {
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
extern unsigned int DAT_145ac7d98;
extern EventSource DAT_145ac7d40;
void FUN_142be0a30();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec26a0()
{
	if (!(DAT_145ac7d98 & 1))
	{
		DAT_145ac7d98 |= 1;
		DAT_145ac7d40.kLock.owningThread = 0;
		DAT_145ac7d40.kLock.lockCount = 0;
		(void)DAT_145ac7d40.kLock;
		InitArray(&DAT_145ac7d40.kSinks);
		InitArray(&DAT_145ac7d40.kPendingRegister);
		InitArray(&DAT_145ac7d40.kPendingUnregister);
		DAT_145ac7d40.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0a30);
	}
	return &DAT_145ac7d40;
}
}   // namespace f4m_140ec26a0

// @f4 0x140ec2740
namespace f4m_140ec2740 {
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
extern unsigned int DAT_145ac7df8;
extern EventSource DAT_145ac7da0;
void FUN_142be0b20();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2740()
{
	if (!(DAT_145ac7df8 & 1))
	{
		DAT_145ac7df8 |= 1;
		DAT_145ac7da0.kLock.owningThread = 0;
		DAT_145ac7da0.kLock.lockCount = 0;
		(void)DAT_145ac7da0.kLock;
		InitArray(&DAT_145ac7da0.kSinks);
		InitArray(&DAT_145ac7da0.kPendingRegister);
		InitArray(&DAT_145ac7da0.kPendingUnregister);
		DAT_145ac7da0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0b20);
	}
	return &DAT_145ac7da0;
}
}   // namespace f4m_140ec2740

// @f4 0x140ec27e0
namespace f4m_140ec27e0 {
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
extern unsigned int DAT_145ac7e58;
extern EventSource DAT_145ac7e00;
void FUN_142be0c10();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec27e0()
{
	if (!(DAT_145ac7e58 & 1))
	{
		DAT_145ac7e58 |= 1;
		DAT_145ac7e00.kLock.owningThread = 0;
		DAT_145ac7e00.kLock.lockCount = 0;
		(void)DAT_145ac7e00.kLock;
		InitArray(&DAT_145ac7e00.kSinks);
		InitArray(&DAT_145ac7e00.kPendingRegister);
		InitArray(&DAT_145ac7e00.kPendingUnregister);
		DAT_145ac7e00.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0c10);
	}
	return &DAT_145ac7e00;
}
}   // namespace f4m_140ec27e0

// @f4 0x140ec2880
namespace f4m_140ec2880 {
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
extern unsigned int DAT_145ac7eb8;
extern EventSource DAT_145ac7e60;
void FUN_142be0df0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2880()
{
	if (!(DAT_145ac7eb8 & 1))
	{
		DAT_145ac7eb8 |= 1;
		DAT_145ac7e60.kLock.owningThread = 0;
		DAT_145ac7e60.kLock.lockCount = 0;
		(void)DAT_145ac7e60.kLock;
		InitArray(&DAT_145ac7e60.kSinks);
		InitArray(&DAT_145ac7e60.kPendingRegister);
		InitArray(&DAT_145ac7e60.kPendingUnregister);
		DAT_145ac7e60.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0df0);
	}
	return &DAT_145ac7e60;
}
}   // namespace f4m_140ec2880

// @f4 0x140ec2920
namespace f4m_140ec2920 {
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
extern unsigned int DAT_145ac7f18;
extern EventSource DAT_145ac7ec0;
void FUN_142be0ee0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2920()
{
	if (!(DAT_145ac7f18 & 1))
	{
		DAT_145ac7f18 |= 1;
		DAT_145ac7ec0.kLock.owningThread = 0;
		DAT_145ac7ec0.kLock.lockCount = 0;
		(void)DAT_145ac7ec0.kLock;
		InitArray(&DAT_145ac7ec0.kSinks);
		InitArray(&DAT_145ac7ec0.kPendingRegister);
		InitArray(&DAT_145ac7ec0.kPendingUnregister);
		DAT_145ac7ec0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0ee0);
	}
	return &DAT_145ac7ec0;
}
}   // namespace f4m_140ec2920

// @f4 0x140ec29c0
namespace f4m_140ec29c0 {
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
extern unsigned int DAT_145ac7f78;
extern EventSource DAT_145ac7f20;
void FUN_142be0fd0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec29c0()
{
	if (!(DAT_145ac7f78 & 1))
	{
		DAT_145ac7f78 |= 1;
		DAT_145ac7f20.kLock.owningThread = 0;
		DAT_145ac7f20.kLock.lockCount = 0;
		(void)DAT_145ac7f20.kLock;
		InitArray(&DAT_145ac7f20.kSinks);
		InitArray(&DAT_145ac7f20.kPendingRegister);
		InitArray(&DAT_145ac7f20.kPendingUnregister);
		DAT_145ac7f20.ucNotifying = 0;
		FUN_142936bcc(FUN_142be0fd0);
	}
	return &DAT_145ac7f20;
}
}   // namespace f4m_140ec29c0

// @f4 0x140ec2a60
namespace f4m_140ec2a60 {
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
extern unsigned int DAT_145ac7fd8;
extern EventSource DAT_145ac7f80;
void FUN_142be10c0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2a60()
{
	if (!(DAT_145ac7fd8 & 1))
	{
		DAT_145ac7fd8 |= 1;
		DAT_145ac7f80.kLock.owningThread = 0;
		DAT_145ac7f80.kLock.lockCount = 0;
		(void)DAT_145ac7f80.kLock;
		InitArray(&DAT_145ac7f80.kSinks);
		InitArray(&DAT_145ac7f80.kPendingRegister);
		InitArray(&DAT_145ac7f80.kPendingUnregister);
		DAT_145ac7f80.ucNotifying = 0;
		FUN_142936bcc(FUN_142be10c0);
	}
	return &DAT_145ac7f80;
}
}   // namespace f4m_140ec2a60

// @f4 0x140ec2b00
namespace f4m_140ec2b00 {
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
extern unsigned int DAT_145ac8038;
extern EventSource DAT_145ac7fe0;
void FUN_142be12a0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2b00()
{
	if (!(DAT_145ac8038 & 1))
	{
		DAT_145ac8038 |= 1;
		DAT_145ac7fe0.kLock.owningThread = 0;
		DAT_145ac7fe0.kLock.lockCount = 0;
		(void)DAT_145ac7fe0.kLock;
		InitArray(&DAT_145ac7fe0.kSinks);
		InitArray(&DAT_145ac7fe0.kPendingRegister);
		InitArray(&DAT_145ac7fe0.kPendingUnregister);
		DAT_145ac7fe0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be12a0);
	}
	return &DAT_145ac7fe0;
}
}   // namespace f4m_140ec2b00

// @f4 0x140ec2ba0
namespace f4m_140ec2ba0 {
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
extern unsigned int DAT_145ac8098;
extern EventSource DAT_145ac8040;
void FUN_142be1390();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2ba0()
{
	if (!(DAT_145ac8098 & 1))
	{
		DAT_145ac8098 |= 1;
		DAT_145ac8040.kLock.owningThread = 0;
		DAT_145ac8040.kLock.lockCount = 0;
		(void)DAT_145ac8040.kLock;
		InitArray(&DAT_145ac8040.kSinks);
		InitArray(&DAT_145ac8040.kPendingRegister);
		InitArray(&DAT_145ac8040.kPendingUnregister);
		DAT_145ac8040.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1390);
	}
	return &DAT_145ac8040;
}
}   // namespace f4m_140ec2ba0

// @f4 0x140ec2c40
namespace f4m_140ec2c40 {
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
extern unsigned int DAT_145ac80f8;
extern EventSource DAT_145ac80a0;
void FUN_142be1480();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2c40()
{
	if (!(DAT_145ac80f8 & 1))
	{
		DAT_145ac80f8 |= 1;
		DAT_145ac80a0.kLock.owningThread = 0;
		DAT_145ac80a0.kLock.lockCount = 0;
		(void)DAT_145ac80a0.kLock;
		InitArray(&DAT_145ac80a0.kSinks);
		InitArray(&DAT_145ac80a0.kPendingRegister);
		InitArray(&DAT_145ac80a0.kPendingUnregister);
		DAT_145ac80a0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1480);
	}
	return &DAT_145ac80a0;
}
}   // namespace f4m_140ec2c40

// @f4 0x140ec2ce0
namespace f4m_140ec2ce0 {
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
extern unsigned int DAT_145ac8158;
extern EventSource DAT_145ac8100;
void FUN_142be1570();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2ce0()
{
	if (!(DAT_145ac8158 & 1))
	{
		DAT_145ac8158 |= 1;
		DAT_145ac8100.kLock.owningThread = 0;
		DAT_145ac8100.kLock.lockCount = 0;
		(void)DAT_145ac8100.kLock;
		InitArray(&DAT_145ac8100.kSinks);
		InitArray(&DAT_145ac8100.kPendingRegister);
		InitArray(&DAT_145ac8100.kPendingUnregister);
		DAT_145ac8100.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1570);
	}
	return &DAT_145ac8100;
}
}   // namespace f4m_140ec2ce0

// @f4 0x140ec2d80
namespace f4m_140ec2d80 {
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
extern unsigned int DAT_145ac81b8;
extern EventSource DAT_145ac8160;
void FUN_142be1660();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2d80()
{
	if (!(DAT_145ac81b8 & 1))
	{
		DAT_145ac81b8 |= 1;
		DAT_145ac8160.kLock.owningThread = 0;
		DAT_145ac8160.kLock.lockCount = 0;
		(void)DAT_145ac8160.kLock;
		InitArray(&DAT_145ac8160.kSinks);
		InitArray(&DAT_145ac8160.kPendingRegister);
		InitArray(&DAT_145ac8160.kPendingUnregister);
		DAT_145ac8160.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1660);
	}
	return &DAT_145ac8160;
}
}   // namespace f4m_140ec2d80

// @f4 0x140ec2e20
namespace f4m_140ec2e20 {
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
extern unsigned int DAT_145ac8218;
extern EventSource DAT_145ac81c0;
void FUN_142be1750();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2e20()
{
	if (!(DAT_145ac8218 & 1))
	{
		DAT_145ac8218 |= 1;
		DAT_145ac81c0.kLock.owningThread = 0;
		DAT_145ac81c0.kLock.lockCount = 0;
		(void)DAT_145ac81c0.kLock;
		InitArray(&DAT_145ac81c0.kSinks);
		InitArray(&DAT_145ac81c0.kPendingRegister);
		InitArray(&DAT_145ac81c0.kPendingUnregister);
		DAT_145ac81c0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1750);
	}
	return &DAT_145ac81c0;
}
}   // namespace f4m_140ec2e20

// @f4 0x140ec2ec0
namespace f4m_140ec2ec0 {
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
extern unsigned int DAT_145ac8278;
extern EventSource DAT_145ac8220;
void FUN_142be1840();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2ec0()
{
	if (!(DAT_145ac8278 & 1))
	{
		DAT_145ac8278 |= 1;
		DAT_145ac8220.kLock.owningThread = 0;
		DAT_145ac8220.kLock.lockCount = 0;
		(void)DAT_145ac8220.kLock;
		InitArray(&DAT_145ac8220.kSinks);
		InitArray(&DAT_145ac8220.kPendingRegister);
		InitArray(&DAT_145ac8220.kPendingUnregister);
		DAT_145ac8220.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1840);
	}
	return &DAT_145ac8220;
}
}   // namespace f4m_140ec2ec0

// @f4 0x140ec2f60
namespace f4m_140ec2f60 {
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
extern unsigned int DAT_145ac82d8;
extern EventSource DAT_145ac8280;
void FUN_142be1930();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec2f60()
{
	if (!(DAT_145ac82d8 & 1))
	{
		DAT_145ac82d8 |= 1;
		DAT_145ac8280.kLock.owningThread = 0;
		DAT_145ac8280.kLock.lockCount = 0;
		(void)DAT_145ac8280.kLock;
		InitArray(&DAT_145ac8280.kSinks);
		InitArray(&DAT_145ac8280.kPendingRegister);
		InitArray(&DAT_145ac8280.kPendingUnregister);
		DAT_145ac8280.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1930);
	}
	return &DAT_145ac8280;
}
}   // namespace f4m_140ec2f60
