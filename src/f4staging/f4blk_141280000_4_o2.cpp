// src/f4staging/f4blk_141280000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>

// @f4 0x141284000
namespace f4m_141284000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412833a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141284000(void* apArg1, int apArg2)
{
    FUN_1412833a0(apArg1, apArg2);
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
}   // namespace f4m_141284000

// @f4 0x141284060
namespace f4m_141284060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141283420(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141284060(void* apArg1, int apArg2)
{
    FUN_141283420(apArg1, apArg2);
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
}   // namespace f4m_141284060

// @f4 0x1412840c0
namespace f4m_1412840c0 {
extern const void* const DAT_142d87b18[];
extern unsigned char* DAT_145a66340;
void FUN_1412894c0(void* source, void* sink);
extern const void* const DAT_142d87b00[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfPipboyLightEvent(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d87b18;
    if (DAT_145a66340) {
        FUN_1412894c0(DAT_145a66340 + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 9;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = DAT_142d87b00;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412840c0

// @f4 0x141284150
namespace f4m_141284150 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145adbc50;

struct EventSource141284150 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource141284150* FUN_141284150(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_1412830a0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource141284150* EventSource141284150::FUN_141284150(uint32_t flags)
{
    FUN_1412830a0(source);
    vftable = DAT_142c4b900;
    DAT_145adbc50 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141284150

// @f4 0x1412841c0
namespace f4m_1412841c0 {
extern void* DAT_145adbc48;
extern const void* const DAT_142c4b900[];
void FUN_141283140(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfRequestHUDModesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfRequestHUDModesEvent(void* object, uint32_t flags) {
    FUN_141283140(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145adbc48 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412841c0

// @f4 0x141284230
namespace f4m_141284230 {
extern void* DAT_145adbc58;
extern const void* const DAT_142c4b900[];
void FUN_1412831e0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPipboyLightEvent(void* object, uint32_t flags) {
    FUN_1412831e0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145adbc58 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141284230

// @f4 0x1412842a0
namespace f4m_1412842a0 {
struct OwnedObject
{
    virtual ~OwnedObject();
};

struct ObjectOwner
{
    OwnedObject* object;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ObjectOwner* FUN_1412842a0(ObjectOwner* owner, uint32_t deletionFlags)
{
    delete owner->object;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_1412842a0

// @f4 0x141284310
namespace f4m_141284310 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
	Member110 k110;
};
void FUN_1412833a0(void* apThis);
void FUN_140b36550(void* apThis);
void FUN_140a04fa0(Object* apThis);

Object* FUN_141284310(Object* apThis, unsigned int auiFlags)
{
	FUN_1412833a0(&apThis->k110);
	FUN_140b36550(&apThis->kf8);
	FUN_140a04fa0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141284310

// @f4 0x141284380
namespace f4m_141284380 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

struct IndicatorList
{
	~IndicatorList() { FUN_140b365c0(); }
	void FUN_140b365c0() throw();

	uint8_t storage[0x18];
};

struct IndicatorMap
{
	~IndicatorMap() { FUN_141283420(); }
	void FUN_141283420() throw();

	uint8_t storage[0x30];
};

// The base class part (its destructor is called by address).
struct IndicatorsBase
{
	~IndicatorsBase() { FUN_140a04fa0(); }

	void FUN_140a04fa0() throw();  // base class destructor

	uint8_t storage[0xF8];
};

// src: RTTI owner (ExplosiveIndicators, virtual function slot 0) - scalar deleting destructor
struct ExplosiveIndicators : IndicatorsBase
{
	ExplosiveIndicators* FUN_141284380(uint32_t a_flags);

	IndicatorList list;        // 0F8
	IndicatorMap  map;         // 110
};

ExplosiveIndicators* ExplosiveIndicators::FUN_141284380(uint32_t a_flags)
{
	this->~ExplosiveIndicators();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_141284380

// @f4 0x1412843f0
namespace f4m_1412843f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412836a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412843f0(void* apArg1, int apArg2)
{
    FUN_1412836a0(apArg1, apArg2);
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
}   // namespace f4m_1412843f0

// @f4 0x141284450
namespace f4m_141284450 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// Pooled string handle; its destructor releases the pool entry.
struct BSFixedString
{
    const char* data;
    void FUN_141b41e60();
};

// Queue of pending location texts.
struct LocationTextQueue
{
    void* head;
    void FUN_140a4ac40();
};

// HUDLocationText  // src: RTTI
// Its own members start at +0x108, after the HUD component base (destroyed by FUN_140a04fa0).
struct HUDLocationText
{
    const void* const* vtable;

    void FUN_140a04fa0();
    HUDLocationText* FUN_141284450(uint32_t flags);
};

// Deleting destructor: destroys the two members in reverse order, runs the base destructor, then frees the block
// when asked.
HUDLocationText* HUDLocationText::FUN_141284450(uint32_t flags)
{
    reinterpret_cast<LocationTextQueue*>(reinterpret_cast<char*>(this) + 0x110)->FUN_140a4ac40();
    reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(this) + 0x108)->FUN_141b41e60();
    FUN_140a04fa0();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141284450

// @f4 0x1412844c0
namespace f4m_1412844c0 {
extern "C" void FUN_141278d00(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1412844c0(unsigned int flag);
};

void *ObjectStub::FUN_1412844c0(unsigned int flag)
{
    FUN_141278d00(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1412844c0

// @f4 0x141284500
namespace f4m_141284500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14127c540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141284500(void* apArg1, int apArg2)
{
    FUN_14127c540(apArg1, apArg2);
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
}   // namespace f4m_141284500

// @f4 0x141284560
namespace f4m_141284560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a04fa0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141284560(void* apArg1, int apArg2)
{
    FUN_140a04fa0(apArg1, apArg2);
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
}   // namespace f4m_141284560

// @f4 0x1412845c0
namespace f4m_1412845c0 {
// The sink that tracks the power-armor status shown in the HUD, registered for MainStatus stage events. // src: RTTI
namespace PowerArmorHUDUtils {
class MainStatusHandler {
public:
    void* vftable;
};
}

extern const unsigned char DAT_142d88588[];  // MainStatusHandler vtable // src: RTTI
extern const unsigned char DAT_142c4df38[];  // BSTEventSink<MainStatus::StageEvent> vtable // src: RTTI
extern unsigned char DAT_1438cc980[];        // memory manager instance buffer
extern unsigned DAT_1438cce00;               // init fence

// MainStatus::UnregisterForStageEvents // src: PDB 1.10.155
void FUN_140d3e590(PowerArmorHUDUtils::MainStatusHandler* handler);
// MemoryManager::UpdateInitState // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* initState, unsigned* initFence);
// MemoryManager::Deallocate // src: PDB 1.10.155
void* FUN_141b0f2e0(unsigned char* memory, void* memoryBlock, bool zeroFill);

// Scalar deleting destructor (virtual slot 0): restores the handler vtable, unregisters the sink from the
// main-status stage events, drops back to the base vtable, and frees the handler through the memory manager
// when the caller set the deleting flag. // src: PDB 1.10.155
PowerArmorHUDUtils::MainStatusHandler* FUN_1412845c0(PowerArmorHUDUtils::MainStatusHandler* handler, int flags)
{
    handler->vftable = (void*)DAT_142d88588;
    FUN_140d3e590(handler);
    handler->vftable = (void*)DAT_142c4df38;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, handler, false);
    }
    return handler;
}
}   // namespace f4m_1412845c0

// @f4 0x141284630
namespace f4m_141284630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14127a000(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141284630(void* apArg1, int apArg2)
{
    FUN_14127a000(apArg1, apArg2);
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
}   // namespace f4m_141284630

// @f4 0x141284690
namespace f4m_141284690 {
extern "C" void FUN_141279c60(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_141284690(unsigned int flag);
};

void *ObjectStub::FUN_141284690(unsigned int flag)
{
    FUN_141279c60(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_141284690

// @f4 0x1412846d0
namespace f4m_1412846d0 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkExitPowerArmor_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkExitPowerArmor_EventPtrArray::Add(BSTEventSinkExitPowerArmor_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkExitPowerArmor_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkExitPowerArmor_Event**>(data)[index]) BSTEventSinkExitPowerArmor_Event*(item);
    }
    return index;
}
}   // namespace f4m_1412846d0

// @f4 0x141284730
namespace f4m_141284730 {
// BSTArray<void*, BSTArrayHeapAllocator>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer and hands back its index, or -1 when the array could not grow.
uint32_t FUN_141284730(PointerArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_141284730

// @f4 0x141284790
namespace f4m_141284790 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPowerArmorLightData* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPowerArmorLightDataPtrArray::Add(BSTEventSinkPowerArmorLightData* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPowerArmorLightData*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPowerArmorLightData**>(data)[index]) BSTEventSinkPowerArmorLightData*(item);
    }
    return index;
}
}   // namespace f4m_141284790

// @f4 0x1412847f0
namespace f4m_1412847f0 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRequestHUDModesEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRequestHUDModesEventPtrArray::Add(BSTEventSinkRequestHUDModesEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRequestHUDModesEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRequestHUDModesEvent**>(data)[index]) BSTEventSinkRequestHUDModesEvent*(item);
    }
    return index;
}
}   // namespace f4m_1412847f0

// @f4 0x141284850
namespace f4m_141284850 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTValueRequestEventPipboyLightEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::Add(BSTEventSinkBSTValueRequestEventPipboyLightEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(data)[index]) BSTEventSinkBSTValueRequestEventPipboyLightEvent*(item);
    }
    return index;
}
}   // namespace f4m_141284850

// @f4 0x1412848b0
namespace f4m_1412848b0 {
// BSTSmallArrayHeapAllocator<256> storage: capacity/flag word, then either the
// inline element buffer or the heap block, then the shared array base.  // src: PDB 1.10.155
struct HudComponentArray {
    uint32_t Core;  // bit 31: using the inline buffer; bits 0..30: capacity
    uint32_t pad;
    union {
        void* pExternal;
        uint64_t Buffer[32];
    };
    BSTArrayBase base;  // offset 0x108
};

// A component reference held by the array.  // src: PDB 1.10.155
struct HudComponentBase;
struct HudComponentPtr {
    HudComponentBase* pObject;
};

extern const unsigned char DAT_142d47ad8[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct HudComponentArrayFunctor {
    const void* vftable;
    HudComponentArray* allocator;

    HudComponentArrayFunctor(HudComponentArray* a) : vftable(DAT_142d47ad8), allocator(a) {}
};

// BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256>>::Add  // src: PDB 1.10.155
uint32_t FUN_1412848b0(HudComponentArray* array, HudComponentPtr* value)
{
    uint32_t core = array->Core;
    HudComponentArrayFunctor functor(array);
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        core & 0x7FFFFFFF, sizeof(HudComponentBase*));

    HudComponentBase** data;
    if (array->Core & 0x80000000u)
        data = reinterpret_cast<HudComponentBase**>(array->Buffer);
    else
        data = static_cast<HudComponentBase**>(array->pExternal);

    HudComponentBase** slot = data + index;
    if (slot != nullptr) {
        HudComponentBase* component = value->pObject;
        value->pObject = nullptr;
        *slot = component;
    }
    return index;
}
}   // namespace f4m_1412848b0

// @f4 0x141284930
namespace f4m_141284930 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_140bd1e20 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t FUN_141284930(Cls_140bd1e20* self, void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            FUN_141b41d70(slot, item);
        }
    }
    return index;
}
}   // namespace f4m_141284930

// @f4 0x1412849b0
namespace f4m_1412849b0 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExitPowerArmor_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExitPowerArmor_Event*));
}
}   // namespace f4m_1412849b0

// @f4 0x1412849f0
namespace f4m_1412849f0 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPreloadPowerArmor_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPreloadPowerArmor_Event*));
}
}   // namespace f4m_1412849f0

// @f4 0x141284a30
namespace f4m_141284a30 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPowerArmorLightDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPowerArmorLightData*));
}
}   // namespace f4m_141284a30

// @f4 0x141284a70
namespace f4m_141284a70 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRequestHUDModesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRequestHUDModesEvent*));
}
}   // namespace f4m_141284a70

// @f4 0x141284ab0
namespace f4m_141284ab0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
}
}   // namespace f4m_141284ab0

// @f4 0x141284af0
namespace f4m_141284af0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t FUN_141284af0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141284af0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141284af0

// @f4 0x141284b30
namespace f4m_141284b30 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExitPowerArmor_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284b30

// @f4 0x141284b60
namespace f4m_141284b60 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284b60

// @f4 0x141284b90
namespace f4m_141284b90 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPowerArmorLightDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284b90

// @f4 0x141284bc0
namespace f4m_141284bc0 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRequestHUDModesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284bc0

// @f4 0x141284bf0
namespace f4m_141284bf0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141284bf0

// @f4 0x141284c20
namespace f4m_141284c20 {
// src: PC_PDB_2019 0x141284c20
// void BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> >::Clear(bool abFreeMemory)
// (Game/Interface/Menus/HUDMenu.cpp): deletes the owned components and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (HUDComponentBase, reduced)
class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
};

template void BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> >::Clear(bool abFreeMemory);
}   // namespace f4m_141284c20

// @f4 0x141284cb0
namespace f4m_141284cb0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct CurrentRadiationSourceCount : public BSTValueEvent<uint32_t> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<uint32_t> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x141284cb0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData
BSTValueEventSink<CurrentRadiationSourceCount>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_141284cb0

// @f4 0x141284f10
namespace f4m_141284f10 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_141284f10<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_141284f10 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_141284f10::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    FUN_1400244d0(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_141284f10
