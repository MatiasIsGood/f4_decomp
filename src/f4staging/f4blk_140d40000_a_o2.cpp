// src/f4staging/f4blk_140d40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140d4a010
namespace f4m_140d4a010 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d18578[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da118;
void* FUN_140d46660(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140d4a010(Object* apArg1, int apArg2)
{
    FUN_140d46660(&apArg1->m20, apArg2);
    apArg1->m10 = DAT_142d18578;
    DAT_1459da118 = 0;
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
}   // namespace f4m_140d4a010

// @f4 0x140d4a080
namespace f4m_140d4a080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f02db0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a080(void* apArg1, int apArg2)
{
    FUN_140f02db0(apArg1, apArg2);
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
}   // namespace f4m_140d4a080

// @f4 0x140d4a0e0
namespace f4m_140d4a0e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIQueryCullingCamera@BSTreeManager@@)
namespace BSTreeManager {
    class IQueryCullingCamera {
    public:
        virtual ~IQueryCullingCamera() {}
    };
}

// src: RTTI (slot 0 of BSTreeManager::IQueryCullingCamera's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTreeManager::IQueryCullingCamera* object, unsigned int flags)
{
    object->BSTreeManager::IQueryCullingCamera::~IQueryCullingCamera();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d4a0e0

// @f4 0x140d4a130
namespace f4m_140d4a130 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_140d4a130(Object* apArg1, int apArg2)
{
    CloseHandle(apArg1->m50);
    FUN_141b159c0(apArg1);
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
}   // namespace f4m_140d4a130

// @f4 0x140d4a1a0
namespace f4m_140d4a1a0 {
extern "C" void FUN_140d46cc0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_145a675a0;

extern "C" void* FUN_140d4a1a0(void* self, uint32_t flags)
{
    FUN_140d46cc0(static_cast<uint8_t*>(self) + 8);
    DAT_145a675a0 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d4a1a0

// @f4 0x140d4a210
namespace f4m_140d4a210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d35e60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a210(void* apArg1, int apArg2)
{
    FUN_140d35e60(apArg1, apArg2);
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
}   // namespace f4m_140d4a210

// @f4 0x140d4a270
namespace f4m_140d4a270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d3baf0[];
extern char* DAT_145aa4738;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d4a270(char* arg0, uint8_t arg1)
{
    DAT_145aa4738 = 0;
    *reinterpret_cast<char**>(arg0) = DAT_142d3baf0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140d4a270

// @f4 0x140d4a2d0
namespace f4m_140d4a2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d48380(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a2d0(void* apArg1, int apArg2)
{
    FUN_140d48380(apArg1, apArg2);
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
}   // namespace f4m_140d4a2d0

// @f4 0x140d4a330
namespace f4m_140d4a330 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_140d4a330 : BSTArrayHeapAllocator {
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

struct Object_140d4a330 {
    uint64_t unk00;               
    ItemArray_140d4a330 array;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a6bd90;

void FUN_141b0f450(uint64_t* manager, int* state);

Object_140d4a330* FUN_140d4a330(Object_140d4a330* object, int flags)
{
    object->array.Destroy();
    DAT_145a6bd90 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d4a330

// @f4 0x140d4a3c0
namespace f4m_140d4a3c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a6ab60;

void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);
void FUN_141b0f450(uint64_t* manager, int* state);

struct ArrayHolder_140d4a3c0 : BSTArrayHeapAllocator {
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

struct Owner_140d4a3c0 {
    void* unk00;
    ArrayHolder_140d4a3c0 array;
};

Owner_140d4a3c0* FUN_140d4a3c0(Owner_140d4a3c0* owner, int flags)
{
    owner->array.Destroy();

    DAT_145a6ab60 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(owner, false);
    }

    return owner;
}
}   // namespace f4m_140d4a3c0

// @f4 0x140d4a450
namespace f4m_140d4a450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140fc9120(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a450(void* apArg1, int apArg2)
{
    FUN_140fc9120(apArg1, apArg2);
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
}   // namespace f4m_140d4a450

// @f4 0x140d4a4b0
namespace f4m_140d4a4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412a7b90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a4b0(void* apArg1, int apArg2)
{
    FUN_1412a7b90(apArg1, apArg2);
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
}   // namespace f4m_140d4a4b0

// @f4 0x140d4a510
namespace f4m_140d4a510 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_140d4a510(unsigned int flags);
};

void* IMessageBoxCallback::FUN_140d4a510(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d4a510

// @f4 0x140d4a560
namespace f4m_140d4a560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ad0b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a560(void* apArg1, int apArg2)
{
    FUN_1412ad0b0(apArg1, apArg2);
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
}   // namespace f4m_140d4a560

// @f4 0x140d4a5c0
namespace f4m_140d4a5c0 {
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

	void* FUN_140d4a5c0(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::FUN_140d4a5c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d4a5c0

// @f4 0x140d4a610
namespace f4m_140d4a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142530a40(void*, int);

void* FUN_140d4a610(void* apArg1, int apArg2)
{
    FUN_142530a40(apArg1, apArg2);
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
}   // namespace f4m_140d4a610

// @f4 0x140d4a670
namespace f4m_140d4a670 {
extern void FUN_140d48510(void *thisPtr);                          // MovementControllerSetDescriptions::~MovementControllerSetDescriptions  // src: PDB 1.10.155
extern void FUN_141b0f450(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];   // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager initFence

// MovementControllerSetDescriptions::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_140d4a670(void *thisPtr, int shouldDeallocate)
{
    FUN_140d48510(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_140d4a670

// @f4 0x140d4a6d0
namespace f4m_140d4a6d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142531db0(void*, int);

void* FUN_140d4a6d0(void* apArg1, int apArg2)
{
    FUN_142531db0(apArg1, apArg2);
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
}   // namespace f4m_140d4a6d0

// @f4 0x140d4a730
namespace f4m_140d4a730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140756ae0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a730(void* apArg1, int apArg2)
{
    FUN_140756ae0(apArg1, apArg2);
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
}   // namespace f4m_140d4a730

// @f4 0x140d4a790
namespace f4m_140d4a790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPathManagerPositionPlayerAdapter@@ and its base classes, in vtable order)
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~PathManagerPositionPlayerAdapter() {}
};

// src: RTTI (slot 0 of PathManagerPositionPlayerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PathManagerPositionPlayerAdapter* object, unsigned int flags)
{
    object->PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d4a790

// @f4 0x140d4a810
namespace f4m_140d4a810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c06150(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a810(void* apArg1, int apArg2)
{
    FUN_140c06150(apArg1, apArg2);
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
}   // namespace f4m_140d4a810

// @f4 0x140d4a870
namespace f4m_140d4a870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPlayerSleepWaitMovementControllerAdapter@@ and its base classes, in vtable order)
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~PlayerSleepWaitMovementControllerAdapter() {}
};

// src: RTTI (slot 0 of PlayerSleepWaitMovementControllerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSleepWaitMovementControllerAdapter* object, unsigned int flags)
{
    object->PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d4a870

// @f4 0x140d4a8f0
namespace f4m_140d4a8f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1400200d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4a8f0(void* apArg1, int apArg2)
{
    FUN_1400200d0(apArg1, apArg2);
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
}   // namespace f4m_140d4a8f0

// @f4 0x140d4a950
namespace f4m_140d4a950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_140d4a950(void* apArg1, int apArg2)
{
    FUN_141b427e0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140d4a950

// @f4 0x140d4a9b0
namespace f4m_140d4a9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0ae0;
void* FUN_140d463d0(void*);
void* FUN_140d478b0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140d4a9b0(Object* apArg1, int apArg2)
{
    FUN_140d478b0(&apArg1->m28, apArg2);
    FUN_140d463d0(&apArg1->m8);
    DAT_1458d0ae0 = 0;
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
}   // namespace f4m_140d4a9b0

// @f4 0x140d4aa20
namespace f4m_140d4aa20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140f02db0(void* object);

namespace PlayerSleepWaitMovementControllerAdapter
{
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor, vtable slot 0 is its scalar deleting destructor)
	class SwitchToUnloadedSetControllerFunctor
	{
	public:
		virtual ~SwitchToUnloadedSetControllerFunctor() { FUN_140f02db0(this); }

		void* FUN_140d4aa20(unsigned int flags);
	};

	void* SwitchToUnloadedSetControllerFunctor::FUN_140d4aa20(unsigned int flags)
	{
		this->SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_140d4aa20

// @f4 0x140d4aa80
namespace f4m_140d4aa80 {
struct MemoryManager;
struct SharedResourceOwner;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);
void FUN_14012d6d0(SharedResourceOwner* function);

struct SharedResourceOwner
{
    SharedResourceOwner* FUN_140d4aa80(uint32_t deleteFlags);
};

SharedResourceOwner* SharedResourceOwner::FUN_140d4aa80(uint32_t deleteFlags)
{
    FUN_14012d6d0(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_140d4aa80

// @f4 0x140d4aae0
namespace f4m_140d4aae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412b6090(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d4aae0(void* apArg1, int apArg2)
{
    FUN_1412b6090(apArg1, apArg2);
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
}   // namespace f4m_140d4aae0

// @f4 0x140d4ab40
namespace f4m_140d4ab40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14204cb60(void*, int);

void* FUN_140d4ab40(void* apArg1, int apArg2)
{
    FUN_14204cb60(apArg1, apArg2);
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
}   // namespace f4m_140d4ab40

// @f4 0x140d4aba0
namespace f4m_140d4aba0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d3bb78[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSScaleformExternalTexture
{
public:
    ~BSScaleformExternalTexture();

private:
    uint64_t textureState[3];
};

class UISaveLoadManager;
extern UISaveLoadManager* DAT_1459da208;

class UISaveLoadManager
{
public:
    void* Destroy(unsigned int flags);

private:
    const void* const* managerVtable;
    uint64_t singletonBase;
    BSScaleformExternalTexture ScreenshotTexture;
    Scaleform::GFx::Value SaveLoadEntryList;
};

// src: PC_PDB_2019 0x140d4aba0 (UISaveLoadManager scalar deleting destructor)
void* UISaveLoadManager::Destroy(unsigned int flags)
{
    managerVtable = DAT_142d3bb78;
    SaveLoadEntryList.Reset();
    ScreenshotTexture.~BSScaleformExternalTexture();
    DAT_1459da208 = 0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140d4aba0

// @f4 0x140d4ac50
namespace f4m_140d4ac50 {
typedef void* Handle;
extern "C" __declspec(dllimport) int CloseHandle(Handle handle);

struct CriticalSection
{
    void* debugInfo;
    int32_t lockCount;
    int32_t recursionCount;
    Handle owningThread;
    Handle lockSemaphore;
    size_t spinCount;
};

struct ThreadState
{
    const void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool running;
};

struct WorkerThread : ThreadState
{
    Handle wakeEvent;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b159c0(ThreadState* thread);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

WorkerThread* FUN_140d4ac50(WorkerThread* worker, uint32_t deleteFlags)
{
    CloseHandle(worker->wakeEvent);
    FUN_141b159c0(worker);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, worker, false);
    }
    return worker;
}
}   // namespace f4m_140d4ac50

// @f4 0x140d4ace0
namespace f4m_140d4ace0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140d4ace0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d4ace0

// @f4 0x140d4ad40
namespace f4m_140d4ad40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140d4ad40(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d4ad40

// @f4 0x140d4ada0
namespace f4m_140d4ada0 {
// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::Add(const BSTPoint2IntBSTPointDefaultOpsInt& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(item);
    }
    return index;
}
}   // namespace f4m_140d4ada0

// @f4 0x140d4ae10
namespace f4m_140d4ae10 {
void* FUN_140d52f40(void*, void*);

int FUN_140d4ae10(void* apArg1, void* apArg2)
{
    void* result = FUN_140d52f40(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140d4ae10

// @f4 0x140d4ae40
namespace f4m_140d4ae40 {
void* FUN_140d52f40(void*, void*);

int FUN_140d4ae40(void* apArg1, void* apArg2)
{
    void* result = FUN_140d52f40(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140d4ae40

// @f4 0x140d4ae90
namespace f4m_140d4ae90 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSFootstepEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace f4m_140d4ae90

// @f4 0x140d4aed0
namespace f4m_140d4aed0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMainStatus_StageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace f4m_140d4aed0

// @f4 0x140d4af10
namespace f4m_140d4af10 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace f4m_140d4af10

// @f4 0x140d4af50
namespace f4m_140d4af50 {
struct BSTPoint2IntBSTPointDefaultOpsInt;  // BSTPoint2<int,BSTPointDefaultOps<int>>
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTPoint2<int,BSTPointDefaultOps<int>>) */);
}
}   // namespace f4m_140d4af50

// @f4 0x140d4af90
namespace f4m_140d4af90 {
struct Vec3_140d4af90 {
    float x, y, z;
    void Add(const float* d) {
        x += d[0];
        y += d[1];
        z += d[2];
    }
};

struct Elem_140d4af90 {
    char pad[0x70];
    Vec3_140d4af90 pos;
    char pad2[0xa0 - 0x7c];
};

struct Owner_140d4af90 {
    char pad[0x140];
    int count;
    int pad2;
    Elem_140d4af90* elems;

    void FUN_140d4af90(const float* delta);
};

void Owner_140d4af90::FUN_140d4af90(const float* delta) {
    for (int i = 0; i < count; ++i) {
        Elem_140d4af90* e = &elems[i];
        e->pos.Add(delta);
    }
}
}   // namespace f4m_140d4af90
