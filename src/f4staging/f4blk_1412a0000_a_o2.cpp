// src/f4staging/f4blk_1412a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1412aa010
namespace f4m_1412aa010 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_1412aa010(unsigned int flags);
};

void* BSInputEventUser::FUN_1412aa010(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa010

// @f4 0x1412aa060
namespace f4m_1412aa060 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_1412aa060(unsigned int flags);
};

void* BSInputEventUser::FUN_1412aa060(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa060

// @f4 0x1412aa0b0
namespace f4m_1412aa0b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_1412aa0b0(unsigned int flags);
};

void* BSInputEventUser::FUN_1412aa0b0(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa0b0

// @f4 0x1412aa100
namespace f4m_1412aa100 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x1];
    unsigned char m21; // +0x21
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145a65b40;
extern int DAT_1438cce00;
extern unsigned char DAT_142c5fba8[];
extern unsigned char DAT_142d8bb28[];
extern unsigned char DAT_142d8bb40[];
extern unsigned char DAT_1438cc980[];
void* FUN_1412accd0(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1412aa100(Object* apArg1, int apArg2)
{
    apArg1->m18 = DAT_142d8bb40;
    if (DAT_145a65b40 != 0)
    {
        FUN_1412accd0(&DAT_145a65b40->m10, &apArg1->m18);
    }
    if (apArg1->m21 != 0)
    {
        apArg1->m21 = 0;
    }
    apArg1->m18 = DAT_142d8bb28;
    apArg1->m0 = DAT_142c5fba8;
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
}   // namespace f4m_1412aa100

// @f4 0x1412aa1a0
namespace f4m_1412aa1a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_1412aa1a0(unsigned int flags);
};

void* BSInputEventUser::FUN_1412aa1a0(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa1a0

// @f4 0x1412aa1f0
namespace f4m_1412aa1f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_1412aa1f0(unsigned int flags);
};

void* BSInputEventUser::FUN_1412aa1f0(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa1f0

// @f4 0x1412aa240
namespace f4m_1412aa240 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1412aa240(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_1412aa240(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_1412aa240

// @f4 0x1412aa2a0
namespace f4m_1412aa2a0 {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSInputEventUser* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSInputEventUserPtrArray::Add(BSInputEventUser* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSInputEventUser*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSInputEventUser**>(data)[index]) BSInputEventUser*(item);
    }
    return index;
}
}   // namespace f4m_1412aa2a0

// @f4 0x1412aa300
namespace f4m_1412aa300 {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSAppPausedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSAppPausedEvent*));
}
}   // namespace f4m_1412aa300

// @f4 0x1412aa340
namespace f4m_1412aa340 {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSInputEventUserPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSInputEventUser*));
}
}   // namespace f4m_1412aa340

// @f4 0x1412aa380
namespace f4m_1412aa380 {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSAppPausedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412aa380

// @f4 0x1412aa3b0
namespace f4m_1412aa3b0 {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEventUserPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412aa3b0

// @f4 0x1412aa3e0
namespace f4m_1412aa3e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* FUN_1412aa3e0(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace f4m_1412aa3e0

// @f4 0x1412aa9b0
namespace f4m_1412aa9b0 {
extern "C" void FUN_142043f00(void* self);
extern "C" void FUN_1412c05b0(uint8_t value);
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1459da210;

extern "C" void FUN_1412aa9b0(void* unused, uint8_t* obj)
{
    FUN_142043f00(DAT_1458d0898);
    uint8_t value = obj[0x28];
    FUN_1412c05b0(value);
    uint8_t* target = reinterpret_cast<uint8_t*>(DAT_1459da210);
    target[0x141] = value;
    *reinterpret_cast<uint32_t*>(obj + 0x24) = 1;
}
}   // namespace f4m_1412aa9b0

// @f4 0x1412aaf50
namespace f4m_1412aaf50 {
class BSFixedString;

namespace Scaleform {
namespace GFx {
class Event {};
class CharEvent : public Event {};
}
}

namespace InterfaceStrings {
const BSFixedString& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& menuName, Scaleform::GFx::Event* event);
};

class BSGFxEventBuffer {
public:
    Scaleform::GFx::CharEvent* GetCharEvent(unsigned long charCode, unsigned char flags);
};

class InputEvent {
public:
    void* vtable;
    uint32_t deviceType;
    uint32_t eventType;
    InputEvent* next;
    uint64_t reserved18;
    uint32_t reserved20;
    mutable uint32_t handled;
};

class CharacterEvent : public InputEvent {
public:
    unsigned int uiChar;
};

struct GFxConvertHandler {
    virtual void HandleEvent(const CharacterEvent* apEvent);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern BSGFxEventBuffer* DAT_145aa46f8;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

// src: PC_PDB_2019 0x1412aaf50
void GFxConvertHandler::HandleEvent(const CharacterEvent* apEvent) {
    AllocationContextScope scope;
    scope.Enter(0x42);
    Scaleform::GFx::CharEvent* charEvent = DAT_145aa46f8->GetCharEvent(apEvent->uiChar, 0);
    if (charEvent) {
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), charEvent);
    }
    apEvent->handled = 1;
    scope.Leave();
}
}   // namespace f4m_1412aaf50

// @f4 0x1412aafe0
namespace f4m_1412aafe0 {
// src: PC_PDB_2019 0x1412aafe0

class BSFixedString {
public:
    BSFixedString(char const* apText) throw();
    void* data;
};

namespace Scaleform {
    enum PadKeyCode { kPadKeyCode_LeftStick = 0xff1a };
    namespace GFx {
        class Event {};
        class GamePadAnalogEvent : public Event {};
    }
}

class BSGFxEventBuffer {
public:
    Scaleform::GFx::GamePadAnalogEvent* GetGamePadAnalogEvent(Scaleform::PadKeyCode aKey, float aX, float aY);
};

namespace InterfaceStrings {
    BSFixedString const& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(BSFixedString const& aName, Scaleform::GFx::Event* apEvent);
};

enum DIRECTION_VAL {
    kDirection_None = 0,
    kDirection_Left = 1,
    kDirection_Right = 2
};

class ThumbstickEvent {
public:
    virtual ~ThumbstickEvent();
    virtual void unk08() = 0;
    virtual BSFixedString* GetName() const = 0;
    unsigned char pad08[0x1c];
    mutable unsigned int handled;
    unsigned char pad28[8];
    unsigned int key;
    unsigned int pad34;
    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    unsigned char pad08[8];
};

class GFxConvertHandler : public BSInputEventUser {
public:
    virtual void HandleEvent(ThumbstickEvent const* apEvent);
    void HandleDirectionalEvent(DIRECTION_VAL aDir, bool abFlag);
};

extern "C" {
    extern __declspec(thread) unsigned int DAT_146a8c9c0;
    extern BSGFxEventBuffer* DAT_145aa46f8;
    extern BSFixedString DAT_145a671a8;
    extern unsigned int DAT_145a671b0;
    extern void DAT_142bcbfa0();
    extern int atexit(void (*apFn)());
}

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

void GFxConvertHandler::HandleEvent(ThumbstickEvent const* apEvent)
{
    struct Saved { unsigned int v; } saved;
    saved.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x42;

    float fx = apEvent->fXValue;
    float fy = apEvent->fYValue;
    unsigned int code = (apEvent->key == 0xb);
    Scaleform::GFx::GamePadAnalogEvent* analog =
        DAT_145aa46f8->GetGamePadAnalogEvent(Scaleform::PadKeyCode(code + 0xff1a),
                                             fx, fy);
    if (analog)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), analog);

    if ((DAT_145a671b0 & 1) == 0)
    {
        DAT_145a671b0 |= 1;
        new (&DAT_145a671a8) BSFixedString("LeftStick");
        atexit(&DAT_142bcbfa0);
    }

    if (apEvent->GetName()->data == DAT_145a671a8.data)
    {
        HandleDirectionalEvent((apEvent->ePrevDir == 0 || apEvent->eCurrDir != 0) ? kDirection_None : apEvent->ePrevDir, false);
        HandleDirectionalEvent((apEvent->ePrevDir != 0 || apEvent->eCurrDir == 0) ? kDirection_None : apEvent->eCurrDir, true);
    }

    apEvent->handled = 1;
    DAT_146a8c9c0 = saved.v;
}
}   // namespace f4m_1412aafe0
