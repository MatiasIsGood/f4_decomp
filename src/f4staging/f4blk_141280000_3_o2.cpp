// src/f4staging/f4blk_141280000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141283000
namespace f4m_141283000 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141283000(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141283000

// @f4 0x1412830a0
namespace f4m_1412830a0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_1412830a0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_1412830a0

// @f4 0x141283140
namespace f4m_141283140 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141283140(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141283140

// @f4 0x1412831e0
namespace f4m_1412831e0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct ArrayTriple
{
    void* unk00;
    HeapArray first;   // 0x08
    HeapArray second;  // 0x20
    HeapArray third;   // 0x38

    void FUN_1412831e0();
};

// Destroys the three arrays, last one first.
void ArrayTriple::FUN_1412831e0()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace f4m_1412831e0

// @f4 0x141283350
namespace f4m_141283350 {
// BSTValueEventSink<CurrentRadiationSourceCount>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CurrentRadiationSourceCount {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CurrentRadiationSourceCount> and of its base BSTEventSink<CurrentRadiationSourceCount> (src: RTTI)
extern const void* const DAT_142d87b48[];
extern const void* const DAT_142d87b30[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66008;
// BSTEventSource<CurrentRadiationSourceCount>::UnregisterSink
void FUN_141288960(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CurrentRadiationSourceCount> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CurrentRadiationSourceCount(BSTValueEventSink_CurrentRadiationSourceCount* sink)
{
    sink->vtable = DAT_142d87b48;
    if (DAT_145a66008) {
        FUN_141288960(DAT_145a66008 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d87b30;
}
}   // namespace f4m_141283350

// @f4 0x1412834a0
namespace f4m_1412834a0 {
// BSTValueEventSink<PipboyLightEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PipboyLightEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PipboyLightEvent> and of its base BSTEventSink<PipboyLightEvent> (src: RTTI)
extern const void* const DAT_142d87b18[];
extern const void* const DAT_142d87b00[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66340;
// BSTEventSource<PipboyLightEvent>::UnregisterSink
void FUN_1412894c0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PipboyLightEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PipboyLightEvent(BSTValueEventSink_PipboyLightEvent* sink)
{
    sink->vtable = DAT_142d87b18;
    if (DAT_145a66340) {
        FUN_1412894c0(DAT_145a66340 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d87b00;
}
}   // namespace f4m_1412834a0

// @f4 0x1412834f0
namespace f4m_1412834f0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145adbc50;

struct EventSource1412834f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_1412834f0();
};
// BSTEventSource destructor.
void FUN_1412830a0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1412834f0::FUN_1412834f0()
{
    FUN_1412830a0(source);
    vftable = DAT_142c4b900;
    DAT_145adbc50 = NULL;
}
}   // namespace f4m_1412834f0

// @f4 0x141283520
namespace f4m_141283520 {
// A listener singleton that sinks BSTGlobalEvent::KillSDMEvent notifications.
// src: RTTI (the BSTEventSink<KillSDMEvent> vftable) and the matching destroy
// routine at 0x140a8cdc0 in the executable.
struct KillSDMEventListener {
    void* vfptr;            // +0x00
    uint64_t unk08;         // +0x08
    uint64_t unk10;         // +0x10
};

// The vftable installed into the listener when it is reset.  src: RTTI symbol.
extern "C" char DAT_142c4b900[];

// Releases the listener's arrays, restores its base vftable and clears the
// singleton pointer.  src: reasoned name from the sibling destroy routine.
extern "C" void FUN_141283140(void* arrays);

// The singleton instance pointer maintained by this listener.
extern "C" void* DAT_145adbc48;

void KillSDMEventListener_DestroyInstance(KillSDMEventListener* listener)
{
    FUN_141283140(&listener->unk10);
    listener->vfptr = DAT_142c4b900;
    DAT_145adbc48 = nullptr;
}
}   // namespace f4m_141283520

// @f4 0x141283550
namespace f4m_141283550 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145adbc58;

struct EventSource141283550 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_141283550();
};
// BSTEventSource destructor.
void FUN_1412831e0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource141283550::FUN_141283550()
{
    FUN_1412831e0(source);
    vftable = DAT_142c4b900;
    DAT_145adbc58 = NULL;
}
}   // namespace f4m_141283550

// @f4 0x1412835b0
namespace f4m_1412835b0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

// An array that may be absent: destroys the array if present and marks it empty.
struct OptionalArray
{
    HeapArray value;
    bool hasValue;

    void FUN_1412835b0();
};

void OptionalArray::FUN_1412835b0()
{
    if (hasValue) {
        value.Destroy();
        hasValue = false;
    }
}
}   // namespace f4m_1412835b0

// @f4 0x1412835f0
namespace f4m_1412835f0 {
void FUN_141b111f0();
void FUN_141b10fc0(char*);
void FUN_141b11250(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412835f0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        if (value2 != 0) {
            FUN_141b111f0();
            *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
        }
        FUN_141b10fc0((arg0 + 0x10));
        FUN_141b11250(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0;
    }
}
}   // namespace f4m_1412835f0

// @f4 0x141283640
namespace f4m_141283640 {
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

void FUN_141283640(Object* apThis)
{
	FUN_1412833a0(&apThis->k110);
	FUN_140b36550(&apThis->kf8);
	FUN_140a04fa0(apThis);
}
}   // namespace f4m_141283640

// @f4 0x141283670
namespace f4m_141283670 {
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
void FUN_141283420(void* apThis);
void FUN_140b365c0(void* apThis);
void FUN_140a04fa0(Object* apThis);

void FUN_141283670(Object* apThis)
{
	FUN_141283420(&apThis->k110);
	FUN_140b365c0(&apThis->kf8);
	FUN_140a04fa0(apThis);
}
}   // namespace f4m_141283670

// @f4 0x1412836a0
namespace f4m_1412836a0 {
// Destructor of a record holding a value event sink for PipboyLightEvent (+0xf8) after another part (+0, destroyed by
// FUN_140a04fa0). The sink unregisters from the global PipboyLightEvent source (DAT_145a66340, sink list at +0x10,
// FUN_1412894c0) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<PipboyLightEvent>, BSTValueEventSink<PipboyLightEvent>)

// src: RTTI (PipboyLightEvent)
class PipboyLightEvent
{
public:
    bool lightOn;
};

struct EventSource1412836a0
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource1412836a0* DAT_145a66340;   // the PipboyLightEvent source
void FUN_1412894c0(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue)
            hasValue = false;
    }

    T value;
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource1412836a0* source = DAT_145a66340;
        if (source)
            FUN_1412894c0(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart1412836a0
{
    ~FirstPart1412836a0() throw() { FUN_140a04fa0(); }
    void FUN_140a04fa0() throw();

    char unk00[0xf8];
};

struct Record1412836a0
{
    ~Record1412836a0();

    FirstPart1412836a0 first;                        // 00
    BSTValueEventSink<PipboyLightEvent> lightSink;   // f8
};

Record1412836a0::~Record1412836a0()
{
}
}   // namespace f4m_1412836a0

// @f4 0x141283710
namespace f4m_141283710 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct OwnedMember
{
    uint8_t data[8];
};

// Object with a string name at 0x108 and a member object at 0x110, built on a base at 0x00.
struct NamedObject
{
    uint8_t base[0x108];
    FixedString name;     // 0x108
    OwnedMember member;   // 0x110

    void FUN_141283710();
};

void FUN_140a4ac40(OwnedMember* member);
void FUN_141b41e60(FixedString* string);
void FUN_140a04fa0(NamedObject* object);

// Destructor body: destroys the members in reverse order, then the base.
void NamedObject::FUN_141283710()
{
    FUN_140a4ac40(&member);
    FUN_141b41e60(&name);
    FUN_140a04fa0(this);
}
}   // namespace f4m_141283710

// @f4 0x141283760
namespace f4m_141283760 {
extern void* DAT_142d88588[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_141283760(void** apThis)
{
	*apThis = DAT_142d88588;
	FUN_140d3e590(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_141283760

// @f4 0x1412837d0
namespace f4m_1412837d0 {
extern "C" void FUN_140a27fa0(void* self, void* other);
extern "C" void FUN_140a28840(void* self, void* other);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);

struct FUN_1412837d0_Struct {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_1412837d0_Struct* FUN_1412837d0(FUN_1412837d0_Struct* self, FUN_1412837d0_Struct* other)
{
    if (other == self) {
        return self;
    }
    if (other->unk18 != 0) {
        if (self->unk18 != 0) {
            FUN_140a27fa0(other, self);
            return self;
        }
        FUN_140a28840(self, other);
        self->unk18 = 1;
        return self;
    }
    if (self->unk18 != 0) {
        if (self->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(self));
            self->unk10 = 0;
        }
        FUN_141b10fc0(&self->unk10);
        FUN_141b11250(self);
        self->unk18 = 0;
    }
    return self;
}
}   // namespace f4m_1412837d0

// @f4 0x141283850
namespace f4m_141283850 {
extern "C" void FUN_140a31b70(void* self, void* other);
extern "C" void FUN_140a32570(void* self, void* other);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);

struct FUN_1412837d0_Struct {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_1412837d0_Struct* FUN_141283850(FUN_1412837d0_Struct* self, FUN_1412837d0_Struct* other)
{
    if (other == self) {
        return self;
    }
    if (other->unk18 != 0) {
        if (self->unk18 != 0) {
            FUN_140a31b70(other, self);
            return self;
        }
        FUN_140a32570(self, other);
        self->unk18 = 1;
        return self;
    }
    if (self->unk18 != 0) {
        if (self->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(self));
            self->unk10 = 0;
        }
        FUN_141b10fc0(&self->unk10);
        FUN_141b11250(self);
        self->unk18 = 0;
    }
    return self;
}
}   // namespace f4m_141283850

// @f4 0x1412838d0
namespace f4m_1412838d0 {
struct _1412838d0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _1412838d0_Ptr {
    _1412838d0_Base* p;

    // src: reasoned name
    _1412838d0_Ptr* __fastcall MoveAssign(_1412838d0_Ptr* rhs);
};

_1412838d0_Ptr* __fastcall _1412838d0_Ptr::MoveAssign(_1412838d0_Ptr* rhs) {
    if (this != rhs) {
        _1412838d0_Base* np = rhs->p;
        rhs->p = 0;
        _1412838d0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_1412838d0

// @f4 0x141283cf0
namespace f4m_141283cf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadiationSourceCount;

// src: RTTI (BSTEventSink<CurrentRadiationSourceCount>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141283cf0(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadiationSourceCount>::FUN_141283cf0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283cf0

// @f4 0x141283d40
namespace f4m_141283d40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ExitPowerArmor {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ExitPowerArmor@@@@)
template <>
class BSTEventSink<ExitPowerArmor::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ExitPowerArmor::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ExitPowerArmor::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ExitPowerArmor::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141283d40

// @f4 0x141283d90
namespace f4m_141283d90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PreloadPowerArmor {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PreloadPowerArmor@@@@)
template <>
class BSTEventSink<PreloadPowerArmor::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PreloadPowerArmor::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PreloadPowerArmor::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PreloadPowerArmor::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141283d90

// @f4 0x141283de0
namespace f4m_141283de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct PowerArmorLightData;

// src: RTTI (BSTEventSink<PowerArmorLightData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141283de0(unsigned int flags);
};

template <>
void* BSTEventSink<PowerArmorLightData>::FUN_141283de0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283de0

// @f4 0x141283e30
namespace f4m_141283e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct RequestHUDModesEvent;

// src: RTTI (BSTEventSink<RequestHUDModesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141283e30(unsigned int flags);
};

template <>
void* BSTEventSink<RequestHUDModesEvent>::FUN_141283e30(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283e30

// @f4 0x141283e80
namespace f4m_141283e80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class DirectionalHitIndicatorResultEvent;

// src: RTTI (BSTEventSink<DirectionalHitIndicatorResultEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141283e80(unsigned int flags);
};

template <>
void* BSTEventSink<DirectionalHitIndicatorResultEvent>::FUN_141283e80(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283e80

// @f4 0x141283ed0
namespace f4m_141283ed0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ExplosiveIndicatorResultEvent;

// src: RTTI (BSTEventSink<ExplosiveIndicatorResultEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141283ed0(unsigned int flags);
};

template <>
void* BSTEventSink<ExplosiveIndicatorResultEvent>::FUN_141283ed0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283ed0

// @f4 0x141283f20
namespace f4m_141283f20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class PipboyLightEvent;

// src: RTTI (BSTEventSink<PipboyLightEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141283f20(unsigned int flags);
};

template <>
void* BSTEventSink<PipboyLightEvent>::FUN_141283f20(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141283f20

// @f4 0x141283f70
namespace f4m_141283f70 {
extern const void* const DAT_142d87b48[];
extern unsigned char* DAT_145a66008;
void FUN_141288960(void* source, void* sink);
extern const void* const DAT_142d87b30[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfCurrentRadiationSourceCount; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfCurrentRadiationSourceCount(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d87b48;
    if (DAT_145a66008) {
        FUN_141288960(DAT_145a66008 + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 12;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = DAT_142d87b30;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141283f70
