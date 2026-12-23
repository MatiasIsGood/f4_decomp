// src/f4staging/f4blk_140a00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x140a08030
namespace f4m_140a08030 {
void FUN_140a08eb0(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_140a08030(ObjectData* object)
{
    FUN_140a08eb0(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_140a08030

// @f4 0x140a08070
namespace f4m_140a08070 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void FUN_140a08eb0(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void FUN_140a08070(ScaleformArrayData* array)
{
    FUN_140a08eb0(array->data, array->size);
    if (array->data) {
        DAT_146577eb0->Free(array->data);
    }
}
}   // namespace f4m_140a08070

// @f4 0x140a080b0
namespace f4m_140a080b0 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void FUN_140a08eb0(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void FUN_140a080b0(ScaleformArrayData* array)
{
    FUN_140a08eb0(array->data, array->size);
    if (array->data) {
        DAT_146577eb0->Free(array->data);
    }
}
}   // namespace f4m_140a080b0

// @f4 0x140a080f0
namespace f4m_140a080f0 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void FUN_140a08eb0(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void FUN_140a080f0(ScaleformArrayData* array)
{
    FUN_140a08eb0(array->data, array->size);
    if (array->data) {
        DAT_146577eb0->Free(array->data);
    }
}
}   // namespace f4m_140a080f0

// @f4 0x140a08130
namespace f4m_140a08130 {
struct ActiveEffectIcon;  // ActiveEffectIcon
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>
struct ActiveEffectIconArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a08130();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActiveEffectIconArrayScrap::FUN_140a08130()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140a08130

// @f4 0x140a08160
namespace f4m_140a08160 {
struct BSTEventSinkPlayerActiveEffectIconsEvent;  // BSTEventSink<PlayerActiveEffectIconsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a08160();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerActiveEffectIconsEventPtrArray::FUN_140a08160()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a08160

// @f4 0x140a081a0
namespace f4m_140a081a0 {
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a081a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray::FUN_140a081a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a081a0

// @f4 0x140a081e0
namespace f4m_140a081e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140a081e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140a081e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140a081e0

// @f4 0x140a08210
namespace f4m_140a08210 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10fc0(BSTArrayBase* base);                  // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void FUN_140a08210(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(array);
    FUN_141b11250(array);
}
}   // namespace f4m_140a08210

// @f4 0x140a082b0
namespace f4m_140a082b0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a082b0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a082b0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a082b0

// @f4 0x140a08350
namespace f4m_140a08350 {
struct ArrayStorage {
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern "C" {
    void FUN_141b111f0(ArrayStorage*);
    void FUN_141b10fc0(uint32_t*);
    void FUN_141b11250(ArrayStorage*);
}

struct ArrayGroup {
    void* dispatch;
    ArrayStorage primary;
    ArrayStorage secondary;
    ArrayStorage pending;
};

inline void DestroyArray(ArrayStorage& storage)
{
    if (storage.entries) {
        FUN_141b111f0(&storage);
        storage.count = 0;
    }
    FUN_141b10fc0(&storage.count);
    FUN_141b11250(&storage);
}

void FUN_140a08350(ArrayGroup* group)
{
    DestroyArray(group->pending);
    DestroyArray(group->secondary);
    DestroyArray(group->primary);
}
}   // namespace f4m_140a08350

// @f4 0x140a084b0
namespace f4m_140a084b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60368;

struct EventSource140a084b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a084b0();
};
// BSTEventSource destructor.
void FUN_140a082b0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a084b0::FUN_140a084b0()
{
    FUN_140a082b0(source);
    vftable = DAT_142c4b900;
    DAT_145a60368 = NULL;
}
}   // namespace f4m_140a084b0

// @f4 0x140a084e0
namespace f4m_140a084e0 {
struct RegisteredObject140a084e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a08350(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60360;

void FUN_140a084e0(RegisteredObject140a084e0* self)
{
    FUN_140a08350(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60360 = nullptr;
}
}   // namespace f4m_140a084e0

// @f4 0x140a08520
namespace f4m_140a08520 {
struct Node_140a08520;

void FUN_140a08eb0(void* owner, void* pending);
void FUN_141b427e0(void* object);

struct Manager_140a08520
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

extern Manager_140a08520* DAT_146577eb0;

struct Node_140a08520
{
    uint8_t unk00[0xe0];
    uint8_t unkE0[0x08];
    uint8_t unkE8[0x10];
    void* unkF8;
    void* unk100;
};

void FUN_140a08520(Node_140a08520* node)
{
    FUN_140a08eb0(node->unkF8, node->unk100);

    if (node->unkF8)
        DAT_146577eb0->unk60(node->unkF8);

    FUN_141b427e0(node->unkE8);
    FUN_141b427e0(node->unkE0);
}
}   // namespace f4m_140a08520

// @f4 0x140a08610
namespace f4m_140a08610 {
class SysAllocator
{
public:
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
    virtual void Free(void* apMemory);
};
extern SysAllocator* DAT_146577eb0;

namespace Scaleform
{

struct StringNode
{
    void* pData;
    volatile long RefCount;
};

// src: Scaleform GFx 4 SDK (layout)
class String
{
public:
    ~String() throw()
    {
        StringNode* node = (StringNode*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            DAT_146577eb0->Free(node);
    }

    uintptr_t pData;
};

namespace GFx
{

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void FUN_1420b9c80(Value* value, void* data) throw();   // ObjectRelease
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
        {
            pObjectInterface->FUN_1420b9c80(this, mValue);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    void* mValue;                       // 0x10
};

struct MemberValue
{
    String Key;
    Value mValue;

    ~MemberValue() throw();
};

}
}

// src: PC_PDB_2019 0x140a08610
Scaleform::GFx::MemberValue::~MemberValue() throw()
{
}
}   // namespace f4m_140a08610

// @f4 0x140a08670
namespace f4m_140a08670 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void FUN_140a08eb0(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void FUN_140a08670(ScaleformArrayData* array)
{
    FUN_140a08eb0(array->data, array->size);
    if (array->data) {
        DAT_146577eb0->Free(array->data);
    }
}
}   // namespace f4m_140a08670

// @f4 0x140a087d0
namespace f4m_140a087d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct PlayerActiveEffectIconsEvent;

// src: RTTI (BSTEventSink<PlayerActiveEffectIconsEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a087d0(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerActiveEffectIconsEvent>::FUN_140a087d0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a087d0

// @f4 0x140a08820
namespace f4m_140a08820 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerActiveEffectIconsEvent): the event, seen only as its 0x20 bytes.
struct PlayerActiveEffectIconsEvent {
public:
    char unk[0x20];
};

struct LazyResult;
extern LazyResult* DAT_145a60368;  // the event's value source (declared as elsewhere in this unit)

void FUN_140a09a10(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (DAT_145a60368) {
        FUN_140a09a10(reinterpret_cast<BSTValueEventSourceSingleton<PlayerActiveEffectIconsEvent>*>(DAT_145a60368)->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerActiveEffectIconsEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerActiveEffectIconsEvent>* FUN_140a08820(BSTValueEventSink<PlayerActiveEffectIconsEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a08820

// @f4 0x140a088b0
namespace f4m_140a088b0 {
extern void* DAT_145a60368;
extern const void* const DAT_142c4b900[];
void FUN_140a082b0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerActiveEffectIconsEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerActiveEffectIconsEvent(void* object, uint32_t flags) {
    FUN_140a082b0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60368 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a088b0

// @f4 0x140a08920
namespace f4m_140a08920 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60360;

struct EventSource140a08920 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a08920* FUN_140a08920(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a08350(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a08920* EventSource140a08920::FUN_140a08920(uint32_t flags)
{
    FUN_140a08350(source);
    vftable = DAT_142c4b900;
    DAT_145a60360 = NULL;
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
}   // namespace f4m_140a08920

// @f4 0x140a08990
namespace f4m_140a08990 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* FUN_140a08990(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a08990

// @f4 0x140a08a00
namespace f4m_140a08a00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a08580(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a08a00(void* apArg1, int apArg2)
{
    FUN_140a08580(apArg1, apArg2);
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
}   // namespace f4m_140a08a00

// @f4 0x140a08a60
namespace f4m_140a08a60 {
// src: PC_PDB_2019 0x140a08a60
// Scaleform::GFx::MemberValue::`scalar deleting destructor'

namespace Scaleform {

class String;

namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObj;    // +0x00
    unsigned int     flags;   // +0x08
    unsigned int     pad0;    // +0x0c
    void*            handle;  // +0x10
};

// The string node whose low pointer bits tag the value.
struct StringNode
{
    unsigned __int64 pad00;    // +0x00
    long             RefCount; // +0x08
};

class MemberValue
{
public:
    Scaleform::String* Key;       // +0x00
    Scaleform::GFx::Value mValue; // +0x08
};

} // namespace GFx
} // namespace Scaleform

extern "C" void* DAT_146577eb0;
extern "C" void FUN_141b0f2e0(char* mgr, void* p, bool aligned);
extern "C" void FUN_141b0f450(char* mgr, unsigned int* state);
extern unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// src: PC_PDB_2019 0x140a08a60
void* FUN_140a08a60(void* pthis, unsigned int flags)
{
    char* self = (char*)pthis;
    Scaleform::GFx::Value* val = (Scaleform::GFx::Value*)(self + 8);

    unsigned int tf = val->flags;
    if (((tf >> 6) & 1) ? true : false)
    {
        val->pObj->ObjectRelease(val, val->handle);
        val->pObj = 0;
    }
    val->flags = 0;

    Scaleform::GFx::StringNode* node =
        (Scaleform::GFx::StringNode*)(*(unsigned __int64*)self & ~3ULL);
    if (!_InterlockedDecrement(&node->RefCount))
    {
        // The global allocator's release sits at vtable slot 0x60.
        void** vt = *(void***)DAT_146577eb0;
        ((void (*)(void*, void*))vt[12])(DAT_146577eb0, node);
    }

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pthis, false);
    }
    return pthis;
}
}   // namespace f4m_140a08a60

// @f4 0x140a08b00
namespace f4m_140a08b00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a08b00(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a08b00

// @f4 0x140a08b60
namespace f4m_140a08b60 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a08b60(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a08b60

// @f4 0x140a08bc0
namespace f4m_140a08bc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a08bc0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a08bc0

// @f4 0x140a08c00
namespace f4m_140a08c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a08c00(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a08c00

// @f4 0x140a08c40
namespace f4m_140a08c40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a08c40(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a08c40

// @f4 0x140a08c80
namespace f4m_140a08c80 {
struct BSTEventSinkPlayerActiveEffectIconsEvent;  // BSTEventSink<PlayerActiveEffectIconsEvent>

// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerActiveEffectIconsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a08c80

// @f4 0x140a08cb0
namespace f4m_140a08cb0 {
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a08cb0

// @f4 0x140a08ce0
namespace f4m_140a08ce0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140a08ce0(bool enable);
};

void NiCamera::FUN_140a08ce0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140a08ce0

// @f4 0x140a08d10
namespace f4m_140a08d10 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void FUN_140a08d10(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a08d10

// @f4 0x140a08e60
namespace f4m_140a08e60 {
// An object that carries its prepared state in a flag at 0x20.
struct PreparedObject
{
    char unk00[0x20];
    bool prepared;
};

// Fills in the object's tracked state.
void FUN_140a09f60(PreparedObject* object);

// Prepares the object when it is there and marks it prepared.
void FUN_140a08e60(PreparedObject* object)
{
    if (object != NULL)
        FUN_140a09f60(object);
    object->prepared = true;
}
}   // namespace f4m_140a08e60

// @f4 0x140a08eb0
namespace f4m_140a08eb0 {
// addr: 0x140a08eb0
// src: reasoned; PC_PDB_2019 0x140a08eb0 (Scaleform::ConstructorCPP<Scaleform::GFx::MemberValue>::DestructArray, params p, count)
class MemoryHeap_140a08eb0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* p) throw();
};
class Value_140a08eb0;
struct ObjectInterface_140a08eb0;
void FUN_1420b9c80(ObjectInterface_140a08eb0* self, Value_140a08eb0* val, void* pobj) throw();
class Value_140a08eb0 {
public:
    ObjectInterface_140a08eb0* pObjectInterface;
    unsigned int Type;
    void* pData;
    void* DataAux;
    ~Value_140a08eb0() {
        bool managed = (Type & 0x40) != 0;
        if (managed) {
            FUN_1420b9c80(pObjectInterface, this, pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }
};
extern MemoryHeap_140a08eb0* DAT_146577eb0;
struct StringData_140a08eb0 {
    unsigned long long Size;
    long RefCount;
};
struct String_140a08eb0 {
    unsigned long long HeapTypeBits;
    ~String_140a08eb0() {
        StringData_140a08eb0* d = (StringData_140a08eb0*)(HeapTypeBits & ~(unsigned long long)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) DAT_146577eb0->Free(d);
    }
};
struct MemberValue_140a08eb0 {
    String_140a08eb0 Key;
    Value_140a08eb0 Val;
};
void FUN_140a08eb0(MemberValue_140a08eb0* p, unsigned long long count) {
    p += count - 1;
    for (unsigned long long i = 0; i < count; ++i, --p) p->~MemberValue_140a08eb0();
}
}   // namespace f4m_140a08eb0

// @f4 0x140a08f70
namespace f4m_140a08f70 {
struct VirtualObject
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    VirtualObject** elements;
};

void FUN_140a08f70(PointerArray* array, uint32_t index, uint32_t count)
{
    VirtualObject** current = array->elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        VirtualObject* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140a08f70
