// src/f4staging/f4blk_140ec0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ec3000
namespace f4m_140ec3000 {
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
extern unsigned int DAT_145ac8338;
extern EventSource DAT_145ac82e0;
void FUN_142be1a20();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3000()
{
	if (!(DAT_145ac8338 & 1))
	{
		DAT_145ac8338 |= 1;
		DAT_145ac82e0.kLock.owningThread = 0;
		DAT_145ac82e0.kLock.lockCount = 0;
		(void)DAT_145ac82e0.kLock;
		InitArray(&DAT_145ac82e0.kSinks);
		InitArray(&DAT_145ac82e0.kPendingRegister);
		InitArray(&DAT_145ac82e0.kPendingUnregister);
		DAT_145ac82e0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1a20);
	}
	return &DAT_145ac82e0;
}
}   // namespace f4m_140ec3000

// @f4 0x140ec30a0
namespace f4m_140ec30a0 {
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
extern unsigned int DAT_145ac8398;
extern EventSource DAT_145ac8340;
void FUN_142be1b10();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec30a0()
{
	if (!(DAT_145ac8398 & 1))
	{
		DAT_145ac8398 |= 1;
		DAT_145ac8340.kLock.owningThread = 0;
		DAT_145ac8340.kLock.lockCount = 0;
		(void)DAT_145ac8340.kLock;
		InitArray(&DAT_145ac8340.kSinks);
		InitArray(&DAT_145ac8340.kPendingRegister);
		InitArray(&DAT_145ac8340.kPendingUnregister);
		DAT_145ac8340.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1b10);
	}
	return &DAT_145ac8340;
}
}   // namespace f4m_140ec30a0

// @f4 0x140ec3140
namespace f4m_140ec3140 {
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
extern unsigned int DAT_145ac83f8;
extern EventSource DAT_145ac83a0;
void FUN_142be1c00();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3140()
{
	if (!(DAT_145ac83f8 & 1))
	{
		DAT_145ac83f8 |= 1;
		DAT_145ac83a0.kLock.owningThread = 0;
		DAT_145ac83a0.kLock.lockCount = 0;
		(void)DAT_145ac83a0.kLock;
		InitArray(&DAT_145ac83a0.kSinks);
		InitArray(&DAT_145ac83a0.kPendingRegister);
		InitArray(&DAT_145ac83a0.kPendingUnregister);
		DAT_145ac83a0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1c00);
	}
	return &DAT_145ac83a0;
}
}   // namespace f4m_140ec3140

// @f4 0x140ec31e0
namespace f4m_140ec31e0 {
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
extern unsigned int DAT_145ac8458;
extern EventSource DAT_145ac8400;
void FUN_142be1cf0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec31e0()
{
	if (!(DAT_145ac8458 & 1))
	{
		DAT_145ac8458 |= 1;
		DAT_145ac8400.kLock.owningThread = 0;
		DAT_145ac8400.kLock.lockCount = 0;
		(void)DAT_145ac8400.kLock;
		InitArray(&DAT_145ac8400.kSinks);
		InitArray(&DAT_145ac8400.kPendingRegister);
		InitArray(&DAT_145ac8400.kPendingUnregister);
		DAT_145ac8400.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1cf0);
	}
	return &DAT_145ac8400;
}
}   // namespace f4m_140ec31e0

// @f4 0x140ec3280
namespace f4m_140ec3280 {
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
extern unsigned int DAT_145ac84b8;
extern EventSource DAT_145ac8460;
void FUN_142be1de0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3280()
{
	if (!(DAT_145ac84b8 & 1))
	{
		DAT_145ac84b8 |= 1;
		DAT_145ac8460.kLock.owningThread = 0;
		DAT_145ac8460.kLock.lockCount = 0;
		(void)DAT_145ac8460.kLock;
		InitArray(&DAT_145ac8460.kSinks);
		InitArray(&DAT_145ac8460.kPendingRegister);
		InitArray(&DAT_145ac8460.kPendingUnregister);
		DAT_145ac8460.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1de0);
	}
	return &DAT_145ac8460;
}
}   // namespace f4m_140ec3280

// @f4 0x140ec3320
namespace f4m_140ec3320 {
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
extern unsigned int DAT_145ac8518;
extern EventSource DAT_145ac84c0;
void FUN_142be1ed0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3320()
{
	if (!(DAT_145ac8518 & 1))
	{
		DAT_145ac8518 |= 1;
		DAT_145ac84c0.kLock.owningThread = 0;
		DAT_145ac84c0.kLock.lockCount = 0;
		(void)DAT_145ac84c0.kLock;
		InitArray(&DAT_145ac84c0.kSinks);
		InitArray(&DAT_145ac84c0.kPendingRegister);
		InitArray(&DAT_145ac84c0.kPendingUnregister);
		DAT_145ac84c0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1ed0);
	}
	return &DAT_145ac84c0;
}
}   // namespace f4m_140ec3320

// @f4 0x140ec33c0
namespace f4m_140ec33c0 {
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
extern unsigned int DAT_145ac8578;
extern EventSource DAT_145ac8520;
void FUN_142be20b0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec33c0()
{
	if (!(DAT_145ac8578 & 1))
	{
		DAT_145ac8578 |= 1;
		DAT_145ac8520.kLock.owningThread = 0;
		DAT_145ac8520.kLock.lockCount = 0;
		(void)DAT_145ac8520.kLock;
		InitArray(&DAT_145ac8520.kSinks);
		InitArray(&DAT_145ac8520.kPendingRegister);
		InitArray(&DAT_145ac8520.kPendingUnregister);
		DAT_145ac8520.ucNotifying = 0;
		FUN_142936bcc(FUN_142be20b0);
	}
	return &DAT_145ac8520;
}
}   // namespace f4m_140ec33c0

// @f4 0x140ec3460
namespace f4m_140ec3460 {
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
extern unsigned int DAT_145ac85d8;
extern EventSource DAT_145ac8580;
void FUN_142be2290();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3460()
{
	if (!(DAT_145ac85d8 & 1))
	{
		DAT_145ac85d8 |= 1;
		DAT_145ac8580.kLock.owningThread = 0;
		DAT_145ac8580.kLock.lockCount = 0;
		(void)DAT_145ac8580.kLock;
		InitArray(&DAT_145ac8580.kSinks);
		InitArray(&DAT_145ac8580.kPendingRegister);
		InitArray(&DAT_145ac8580.kPendingUnregister);
		DAT_145ac8580.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2290);
	}
	return &DAT_145ac8580;
}
}   // namespace f4m_140ec3460

// @f4 0x140ec3500
namespace f4m_140ec3500 {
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
extern unsigned int DAT_145ac8638;
extern EventSource DAT_145ac85e0;
void FUN_142be2380();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3500()
{
	if (!(DAT_145ac8638 & 1))
	{
		DAT_145ac8638 |= 1;
		DAT_145ac85e0.kLock.owningThread = 0;
		DAT_145ac85e0.kLock.lockCount = 0;
		(void)DAT_145ac85e0.kLock;
		InitArray(&DAT_145ac85e0.kSinks);
		InitArray(&DAT_145ac85e0.kPendingRegister);
		InitArray(&DAT_145ac85e0.kPendingUnregister);
		DAT_145ac85e0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2380);
	}
	return &DAT_145ac85e0;
}
}   // namespace f4m_140ec3500

// @f4 0x140ec35a0
namespace f4m_140ec35a0 {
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
extern unsigned int DAT_145ac8698;
extern EventSource DAT_145ac8640;
void FUN_142be2470();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec35a0()
{
	if (!(DAT_145ac8698 & 1))
	{
		DAT_145ac8698 |= 1;
		DAT_145ac8640.kLock.owningThread = 0;
		DAT_145ac8640.kLock.lockCount = 0;
		(void)DAT_145ac8640.kLock;
		InitArray(&DAT_145ac8640.kSinks);
		InitArray(&DAT_145ac8640.kPendingRegister);
		InitArray(&DAT_145ac8640.kPendingUnregister);
		DAT_145ac8640.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2470);
	}
	return &DAT_145ac8640;
}
}   // namespace f4m_140ec35a0

// @f4 0x140ec3640
namespace f4m_140ec3640 {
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
extern unsigned int DAT_145ac86f8;
extern EventSource DAT_145ac86a0;
void FUN_142be2560();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3640()
{
	if (!(DAT_145ac86f8 & 1))
	{
		DAT_145ac86f8 |= 1;
		DAT_145ac86a0.kLock.owningThread = 0;
		DAT_145ac86a0.kLock.lockCount = 0;
		(void)DAT_145ac86a0.kLock;
		InitArray(&DAT_145ac86a0.kSinks);
		InitArray(&DAT_145ac86a0.kPendingRegister);
		InitArray(&DAT_145ac86a0.kPendingUnregister);
		DAT_145ac86a0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2560);
	}
	return &DAT_145ac86a0;
}
}   // namespace f4m_140ec3640

// @f4 0x140ec36e0
namespace f4m_140ec36e0 {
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
extern unsigned int DAT_145ac8758;
extern EventSource DAT_145ac8700;
void FUN_142be2650();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec36e0()
{
	if (!(DAT_145ac8758 & 1))
	{
		DAT_145ac8758 |= 1;
		DAT_145ac8700.kLock.owningThread = 0;
		DAT_145ac8700.kLock.lockCount = 0;
		(void)DAT_145ac8700.kLock;
		InitArray(&DAT_145ac8700.kSinks);
		InitArray(&DAT_145ac8700.kPendingRegister);
		InitArray(&DAT_145ac8700.kPendingUnregister);
		DAT_145ac8700.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2650);
	}
	return &DAT_145ac8700;
}
}   // namespace f4m_140ec36e0

// @f4 0x140ec3780
namespace f4m_140ec3780 {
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
extern unsigned int DAT_145ac87b8;
extern EventSource DAT_145ac8760;
void FUN_142be2740();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3780()
{
	if (!(DAT_145ac87b8 & 1))
	{
		DAT_145ac87b8 |= 1;
		DAT_145ac8760.kLock.owningThread = 0;
		DAT_145ac8760.kLock.lockCount = 0;
		(void)DAT_145ac8760.kLock;
		InitArray(&DAT_145ac8760.kSinks);
		InitArray(&DAT_145ac8760.kPendingRegister);
		InitArray(&DAT_145ac8760.kPendingUnregister);
		DAT_145ac8760.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2740);
	}
	return &DAT_145ac8760;
}
}   // namespace f4m_140ec3780

// @f4 0x140ec3820
namespace f4m_140ec3820 {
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
extern unsigned int DAT_145ac8818;
extern EventSource DAT_145ac87c0;
void FUN_142be2830();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3820()
{
	if (!(DAT_145ac8818 & 1))
	{
		DAT_145ac8818 |= 1;
		DAT_145ac87c0.kLock.owningThread = 0;
		DAT_145ac87c0.kLock.lockCount = 0;
		(void)DAT_145ac87c0.kLock;
		InitArray(&DAT_145ac87c0.kSinks);
		InitArray(&DAT_145ac87c0.kPendingRegister);
		InitArray(&DAT_145ac87c0.kPendingUnregister);
		DAT_145ac87c0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2830);
	}
	return &DAT_145ac87c0;
}
}   // namespace f4m_140ec3820

// @f4 0x140ec38c0
namespace f4m_140ec38c0 {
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
extern unsigned int DAT_145ac8878;
extern EventSource DAT_145ac8820;
void FUN_142be2920();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec38c0()
{
	if (!(DAT_145ac8878 & 1))
	{
		DAT_145ac8878 |= 1;
		DAT_145ac8820.kLock.owningThread = 0;
		DAT_145ac8820.kLock.lockCount = 0;
		(void)DAT_145ac8820.kLock;
		InitArray(&DAT_145ac8820.kSinks);
		InitArray(&DAT_145ac8820.kPendingRegister);
		InitArray(&DAT_145ac8820.kPendingUnregister);
		DAT_145ac8820.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2920);
	}
	return &DAT_145ac8820;
}
}   // namespace f4m_140ec38c0

// @f4 0x140ec3960
namespace f4m_140ec3960 {
union QueueLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } fields;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    void Initialize()
    {
        fields.owner = 0;
        fields.depth = 0;
        (void)Read();
    }
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

struct QueueArray
{
    ArrayStorage storage;
    uint32_t count;
};

struct GuardedQueues
{
    QueueLock lock;
    QueueArray pending;
    QueueArray active;
    QueueArray completed;
    bool updating;
};

extern GuardedQueues DAT_145ac8880;
extern uint32_t DAT_145ac88d8;
void FUN_141b10fd0(ArrayStorage* storage);
void FUN_141b10d00(uint32_t* count);
void FUN_142be2a10();
int FUN_142936bcc(void (*cleanup)());

inline void InitializeArray(QueueArray& array)
{
    FUN_141b10fd0(&array.storage);
    FUN_141b10d00(&array.count);
}

GuardedQueues* FUN_140ec3960()
{
    uint32_t flags = DAT_145ac88d8;
    if (!(static_cast<uint8_t>(flags) & 1)) {
        DAT_145ac88d8 = flags | 1;
        DAT_145ac8880.lock.Initialize();
        InitializeArray(DAT_145ac8880.pending);
        InitializeArray(DAT_145ac8880.active);
        InitializeArray(DAT_145ac8880.completed);
        DAT_145ac8880.updating = false;
        FUN_142936bcc(FUN_142be2a10);
    }
    return &DAT_145ac8880;
}
}   // namespace f4m_140ec3960

// @f4 0x140ec3a00
namespace f4m_140ec3a00 {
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
extern unsigned int DAT_145ac8938;
extern EventSource DAT_145ac88e0;
void FUN_142be2bf0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3a00()
{
	if (!(DAT_145ac8938 & 1))
	{
		DAT_145ac8938 |= 1;
		DAT_145ac88e0.kLock.owningThread = 0;
		DAT_145ac88e0.kLock.lockCount = 0;
		(void)DAT_145ac88e0.kLock;
		InitArray(&DAT_145ac88e0.kSinks);
		InitArray(&DAT_145ac88e0.kPendingRegister);
		InitArray(&DAT_145ac88e0.kPendingUnregister);
		DAT_145ac88e0.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2bf0);
	}
	return &DAT_145ac88e0;
}
}   // namespace f4m_140ec3a00

// @f4 0x140ec3aa0
namespace f4m_140ec3aa0 {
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
extern unsigned int DAT_145ac8998;
extern EventSource DAT_145ac8940;
void FUN_142be2b00();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3aa0()
{
	if (!(DAT_145ac8998 & 1))
	{
		DAT_145ac8998 |= 1;
		DAT_145ac8940.kLock.owningThread = 0;
		DAT_145ac8940.kLock.lockCount = 0;
		(void)DAT_145ac8940.kLock;
		InitArray(&DAT_145ac8940.kSinks);
		InitArray(&DAT_145ac8940.kPendingRegister);
		InitArray(&DAT_145ac8940.kPendingUnregister);
		DAT_145ac8940.ucNotifying = 0;
		FUN_142936bcc(FUN_142be2b00);
	}
	return &DAT_145ac8940;
}
}   // namespace f4m_140ec3aa0

// @f4 0x140ec3b40
namespace f4m_140ec3b40 {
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
extern unsigned int DAT_145ac8a58;
extern EventSource DAT_145ac8a00;
void FUN_142be11b0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3b40()
{
	if (!(DAT_145ac8a58 & 1))
	{
		DAT_145ac8a58 |= 1;
		DAT_145ac8a00.kLock.owningThread = 0;
		DAT_145ac8a00.kLock.lockCount = 0;
		(void)DAT_145ac8a00.kLock;
		InitArray(&DAT_145ac8a00.kSinks);
		InitArray(&DAT_145ac8a00.kPendingRegister);
		InitArray(&DAT_145ac8a00.kPendingUnregister);
		DAT_145ac8a00.ucNotifying = 0;
		FUN_142936bcc(FUN_142be11b0);
	}
	return &DAT_145ac8a00;
}
}   // namespace f4m_140ec3b40

// @f4 0x140ec3be0
namespace f4m_140ec3be0 {
struct Local18;

struct Local18
{
	unsigned int u0;
	unsigned int u4;
};

unsigned __int64 FUN_140ec3b40();
void FUN_140ee67f0(unsigned __int64, void*);

void FUN_140ec3be0(unsigned int auiArg0, unsigned int auiArg1)
{
	Local18 kLocal18;
	if ((unsigned int)auiArg0 != (unsigned int)auiArg1)
	{
	kLocal18.u0 = (unsigned int)auiArg0;
	kLocal18.u4 = (unsigned int)auiArg1;
	unsigned __int64 r0 = FUN_140ec3b40();
	FUN_140ee67f0(r0, &kLocal18);
	}
}
}   // namespace f4m_140ec3be0

// @f4 0x140ec3c10
namespace f4m_140ec3c10 {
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
extern unsigned int DAT_145ac8ab8;
extern EventSource DAT_145ac8a60;
void FUN_142be1fc0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140ec3c10()
{
	if (!(DAT_145ac8ab8 & 1))
	{
		DAT_145ac8ab8 |= 1;
		DAT_145ac8a60.kLock.owningThread = 0;
		DAT_145ac8a60.kLock.lockCount = 0;
		(void)DAT_145ac8a60.kLock;
		InitArray(&DAT_145ac8a60.kSinks);
		InitArray(&DAT_145ac8a60.kPendingRegister);
		InitArray(&DAT_145ac8a60.kPendingUnregister);
		DAT_145ac8a60.ucNotifying = 0;
		FUN_142936bcc(FUN_142be1fc0);
	}
	return &DAT_145ac8a60;
}
}   // namespace f4m_140ec3c10

// @f4 0x140ec3cb0
namespace f4m_140ec3cb0 {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator140ec3cb0 {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray140ec3cb0 {
    SmallArrayAllocator140ec3cb0 allocator;
    BSTArrayBase count;
};

void FUN_141b11be0(SmallArrayAllocator140ec3cb0* allocator);

extern SmallArray140ec3cb0 DAT_143796298;

// src: reasoned name (frees the global small array's storage and empties it)
void FUN_140ec3cb0()
{
    if (DAT_143796298.allocator.GetData()) {
        FUN_141b11be0(&DAT_143796298.allocator);
        DAT_143796298.count.size = 0;
    }
}
}   // namespace f4m_140ec3cb0

// @f4 0x140ec3cf0
namespace f4m_140ec3cf0 {
// addr: 0x140ec3cf0
// src: public symbols, PC_PDB_2019 0x140ec3cf0
extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;
struct UpdateData_140ec3cf0
{
    float fTime;
    void* pCamera;
    unsigned int uiFlags;
    unsigned int pad14;
    unsigned int pad18;
};
void ProcessForwardableRequest(void* a, void* b);
void FUN_140ec3cf0(float afTime, void* ar3dRoot, void* apCamera, bool abWarpCollision)
{
    UpdateData_140ec3cf0 updateData;
    updateData.fTime = afTime;
    int old = DAT_146a8c9c0;
    unsigned int v = 1;
    if (!abWarpCollision) v = 0x101;
    updateData.uiFlags = v;
    DAT_146a8c9c0 = 0x66;
    updateData.pad14 = 0;
    updateData.pad18 = 0;
    updateData.pCamera = apCamera;
    ProcessForwardableRequest(ar3dRoot, &updateData);
    DAT_146a8c9c0 = old;
}
}   // namespace f4m_140ec3cf0
