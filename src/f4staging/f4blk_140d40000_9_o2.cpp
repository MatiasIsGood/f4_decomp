// src/f4staging/f4blk_140d40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d49050
namespace f4m_140d49050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BGSCollisionSoundEvent;

// src: RTTI (BSTEventSink<BGSCollisionSoundEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d49050(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCollisionSoundEvent>::FUN_140d49050(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49050

// @f4 0x140d490a0
namespace f4m_140d490a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BGSCombatImpactEvent;

// src: RTTI (BSTEventSink<BGSCombatImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d490a0(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCombatImpactEvent>::FUN_140d490a0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490a0

// @f4 0x140d490f0
namespace f4m_140d490f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BGSFootstepEvent;

// src: RTTI (BSTEventSink<BGSFootstepEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d490f0(unsigned int flags);
};

template <>
void* BSTEventSink<BGSFootstepEvent>::FUN_140d490f0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490f0

// @f4 0x140d49140
namespace f4m_140d49140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStartEvent;

// src: RTTI (BSTEventSink<TESSleepStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d49140(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStartEvent>::FUN_140d49140(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49140

// @f4 0x140d49190
namespace f4m_140d49190 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStopEvent;

// src: RTTI (BSTEventSink<TESSleepStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d49190(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStopEvent>::FUN_140d49190(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49190

// @f4 0x140d491e0
namespace f4m_140d491e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStartEvent;

// src: RTTI (BSTEventSink<TESWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d491e0(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStartEvent>::FUN_140d491e0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d491e0

// @f4 0x140d49230
namespace f4m_140d49230 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStopEvent;

// src: RTTI (BSTEventSink<TESWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d49230(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStopEvent>::FUN_140d49230(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49230

// @f4 0x140d49280
namespace f4m_140d49280 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class HUDSubtitleDisplayEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VHUDSubtitleDisplayEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d49280

// @f4 0x140d492d0
namespace f4m_140d492d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* FUN_140d492d0(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::FUN_140d492d0(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d492d0

// @f4 0x140d49320
namespace f4m_140d49320 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
int FUN_141b22460(void*, int);

Object* FUN_140d49320(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (FUN_141b22460(apArg1->m0, apArg2)) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49320

// @f4 0x140d493c0
namespace f4m_140d493c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d478b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d493c0(void* apArg1, int apArg2)
{
    FUN_140d478b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d493c0

// @f4 0x140d49420
namespace f4m_140d49420 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

extern Object2* DAT_14609bdc0;
extern int DAT_1438cce00;
extern unsigned char DAT_142d3d260[];
extern unsigned char DAT_1438cc980[];
void* FUN_140d4d290(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141c91ef0(void*);

void* FUN_140d49420(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3d260;
    FUN_140d4d290(apArg1, apArg2);
    DAT_14609bdc0->vf2(apArg1);
    FUN_141c91ef0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49420

// @f4 0x140d494a0
namespace f4m_140d494a0 {
extern "C" void FUN_140d469a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_1459d75c8;

extern "C" void* FUN_140d494a0(void* self, uint32_t flags)
{
    FUN_140d469a0(static_cast<uint8_t*>(self) + 8);
    DAT_1459d75c8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d494a0

// @f4 0x140d49510
namespace f4m_140d49510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f8cc60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49510(void* apArg1, int apArg2)
{
    FUN_140f8cc60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49510

// @f4 0x140d49570
namespace f4m_140d49570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140834f30(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49570(void* apArg1, int apArg2)
{
    FUN_140834f30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49570

// @f4 0x140d495d0
namespace f4m_140d495d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a01710;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d495d0(void* apArg1, unsigned char apArg2)
{
    DAT_145a01710 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d495d0

// @f4 0x140d49620
namespace f4m_140d49620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1401807a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49620(void* apArg1, int apArg2)
{
    FUN_1401807a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49620

// @f4 0x140d49680
namespace f4m_140d49680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1402adad0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49680(void* apArg1, int apArg2)
{
    FUN_1402adad0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49680

// @f4 0x140d496e0
namespace f4m_140d496e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14018fe50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d496e0(void* apArg1, int apArg2)
{
    FUN_14018fe50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d496e0

// @f4 0x140d49740
namespace f4m_140d49740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d47d80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49740(void* apArg1, int apArg2)
{
    FUN_140d47d80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49740

// @f4 0x140d497a0
namespace f4m_140d497a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d47e40(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d497a0(void* apArg1, int apArg2)
{
    FUN_140d47e40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d497a0

// @f4 0x140d49800
namespace f4m_140d49800 {
extern "C" void FUN_140d47280(void* self);
extern "C" void FUN_140d471b0(void* self);
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458ceb20;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* FUN_140d49800(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140d47280(p + 0x48);
    FUN_140d471b0(p + 0x18);
    DAT_1458ceb20 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d49800

// @f4 0x140d49870
namespace f4m_140d49870 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_140d49870 : BSTArrayHeapAllocator {
    BSTArrayBase items;               

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct TargetObject_140d49870 {
    void* unk00;                      
    ItemArray_140d49870 items;        
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a057e0;

void FUN_141b0f450(uint64_t* manager, int* state);

TargetObject_140d49870* FUN_140d49870(TargetObject_140d49870* object, int flags)
{
    object->items.Destroy();
    DAT_145a057e0 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d49870

// @f4 0x140d49900
namespace f4m_140d49900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140678780(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49900(void* apArg1, int apArg2)
{
    FUN_140678780(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49900

// @f4 0x140d49960
namespace f4m_140d49960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145aa46f8;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49960(void* apArg1, unsigned char apArg2)
{
    DAT_145aa46f8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49960

// @f4 0x140d499b0
namespace f4m_140d499b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b2bdb0(void*, int);

void* FUN_140d499b0(void* apArg1, int apArg2)
{
    FUN_141b2bdb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d499b0

// @f4 0x140d49a10
namespace f4m_140d49a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d47f60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49a10(void* apArg1, int apArg2)
{
    FUN_140d47f60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49a10

// @f4 0x140d49a70
namespace f4m_140d49a70 {
struct MemoryManager;
struct PhysicsObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14285fae0(PhysicsObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct PhysicsObject
{
    PhysicsObject* FUN_140d49a70(uint32_t flags);
};

PhysicsObject* PhysicsObject::FUN_140d49a70(uint32_t flags)
{
    FUN_14285fae0(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d49a70

// @f4 0x140d49ad0
namespace f4m_140d49ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14289a8b0(void*, int);

void* FUN_140d49ad0(void* apArg1, int apArg2)
{
    FUN_14289a8b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49ad0

// @f4 0x140d49b30
namespace f4m_140d49b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b62ec0(void*, int);

void* FUN_140d49b30(void* apArg1, int apArg2)
{
    FUN_141b62ec0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49b30

// @f4 0x140d49b90
namespace f4m_140d49b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140694f80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49b90(void* apArg1, int apArg2)
{
    FUN_140694f80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49b90

// @f4 0x140d49bf0
namespace f4m_140d49bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409e5a10(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49bf0(void* apArg1, int apArg2)
{
    FUN_1409e5a10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49bf0

// @f4 0x140d49c50
namespace f4m_140d49c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d1d820(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49c50(void* apArg1, int apArg2)
{
    FUN_140d1d820(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49c50

// @f4 0x140d49cb0
namespace f4m_140d49cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d49cb0(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::FUN_140d49cb0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49cb0

// @f4 0x140d49d00
namespace f4m_140d49d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141084190(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49d00(void* apArg1, int apArg2)
{
    FUN_141084190(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49d00

// @f4 0x140d49d60
namespace f4m_140d49d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d480d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d49d60(void* apArg1, int apArg2)
{
    FUN_140d480d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49d60

// @f4 0x140d49dc0
namespace f4m_140d49dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b27960(void*, int);

void* FUN_140d49dc0(void* apArg1, int apArg2)
{
    FUN_141b27960(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49dc0

// @f4 0x140d49e20
namespace f4m_140d49e20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_140d49e20(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m18);
    FUN_141b41e60(&apArg1->m10);
    FUN_141b41e60(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49e20

// @f4 0x140d49e90
namespace f4m_140d49e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140d49e90(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d49e90

// @f4 0x140d49f00
namespace f4m_140d49f00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESOpenCloseEvent;

// src: RTTI (BSTEventSink<TESOpenCloseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d49f00(unsigned int flags);
};

template <>
void* BSTEventSink<TESOpenCloseEvent>::FUN_140d49f00(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49f00

// @f4 0x140d49f50
namespace f4m_140d49f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424d6ab0(void*, int);

void* FUN_140d49f50(void* apArg1, int apArg2)
{
    FUN_1424d6ab0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49f50

// @f4 0x140d49fb0
namespace f4m_140d49fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b4ed30(void*, int);

void* FUN_140d49fb0(void* apArg1, int apArg2)
{
    FUN_141b4ed30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49fb0
