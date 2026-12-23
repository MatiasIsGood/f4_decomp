// src/f4staging/f4blk_142040000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <stdint.h>

// @f4 0x142047000
namespace f4m_142047000 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142047000 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142047000();
};

// Starts unlocked with empty lists.
LockedLists142047000::LockedLists142047000() : flag(false)
{
}
}   // namespace f4m_142047000

// @f4 0x1420470f0
namespace f4m_1420470f0 {
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_14210ebf0(void* self);

struct BSFixedString_1420470f0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" BSFixedString_1420470f0* FUN_1420470f0(BSFixedString_1420470f0* self, const void* other, BSFixedString_1420470f0* src)
{
    FUN_141b41d70(self, other);
    void* p = src->unk00;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    self->unk08 = reinterpret_cast<uint64_t>(src->unk00);
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
    return self;
}
}   // namespace f4m_1420470f0

// @f4 0x142047140
namespace f4m_142047140 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

struct RefCountedMenu;
void FUN_14210ebf0(RefCountedMenu* apObject);

struct MenuPtr
{
    MenuPtr(const MenuPtr& arRhs)
    {
        if (arRhs.pObject)
            FUN_14210ebf0(arRhs.pObject);
        pObject = arRhs.pObject;
    }
    RefCountedMenu* pObject;
};

struct UIMenuEntry
{
    MenuPtr spMenu;
    void* pCreateFunc;
    void* pData;
};

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142047140
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const UIMenuEntry&);
}   // namespace f4m_142047140

// @f4 0x142047240
namespace f4m_142047240 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* FUN_142047240(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x208);
    return self;
}
}   // namespace f4m_142047240

// @f4 0x142047270
namespace f4m_142047270 {
struct Resource;

void FUN_14210ebf0(Resource* resource);

struct ResourcePtr
{
    Resource* resource;

    ResourcePtr* FUN_142047270(const ResourcePtr& source);
};

ResourcePtr* ResourcePtr::FUN_142047270(const ResourcePtr& source)
{
    if (source.resource)
    {
        FUN_14210ebf0(source.resource);
    }
    resource = source.resource;
    return this;
}
}   // namespace f4m_142047270

// @f4 0x1420472b0
namespace f4m_1420472b0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420472b0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420472b0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420472b0

// @f4 0x142047340
namespace f4m_142047340 {
extern "C" {
    void FUN_141b41d70(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* FUN_142047340(BSFixedString* self, void* arg_rdx, uint8_t arg_r8b) {
    FUN_141b41d70(self);
    self->unk_field_8 = arg_r8b;
    return self;
}
}   // namespace f4m_142047340

// @f4 0x142047370
namespace f4m_142047370 {
extern "C" {
    void FUN_141b41d70(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* FUN_142047370(BSFixedString* self, void* arg_rdx, uint8_t arg_r8b) {
    FUN_141b41d70(self);
    self->unk_field_8 = arg_r8b;
    return self;
}
}   // namespace f4m_142047370

// @f4 0x1420473a0
namespace f4m_1420473a0 {
struct Counted_1420473a0;
void FUN_14210ebf0(Counted_1420473a0* object);

struct Handle_1420473a0
{
    Counted_1420473a0* object;  // 0x00
    uint64_t second;            // 0x08
    uint64_t third;             // 0x10
};

Handle_1420473a0* FUN_1420473a0(Handle_1420473a0* self, Handle_1420473a0* other)
{
    if (other->object)
        FUN_14210ebf0(other->object);
    self->object = other->object;
    self->second = other->second;
    self->third = other->third;
    return self;
}
}   // namespace f4m_1420473a0

// @f4 0x142047410
namespace f4m_142047410 {
struct Entry
{
    void* pointer;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_14210ec90(void* value);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_142047410(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* value = entry->pointer;
                if (value != NULL)
                {
                    FUN_14210ec90(value);
                }
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_142047410

// @f4 0x142047480
namespace f4m_142047480 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142047480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMenuModeChangeEventPtrArray::FUN_142047480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142047480

// @f4 0x1420474c0
namespace f4m_1420474c0 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1420474c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::FUN_1420474c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1420474c0

// @f4 0x142047500
namespace f4m_142047500 {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142047500();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMenuOpenCloseEventPtrArray::FUN_142047500()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142047500

// @f4 0x142047540
namespace f4m_142047540 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142047540();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTutorialEventPtrArray::FUN_142047540()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142047540

// @f4 0x142047580
namespace f4m_142047580 {
struct Entry
{
    void* pointer;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_14210ec90(void* value);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_142047580(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* value = entry->pointer;
                if (value != NULL)
                {
                    FUN_14210ec90(value);
                }
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_142047580

// @f4 0x1420475f0
namespace f4m_1420475f0 {
void FUN_14210ec90(void* object) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Elem_1420475f0
{
    void* object;
    ~Elem_1420475f0() throw()
    {
        if (object)
            FUN_14210ec90(object);
    }
};

class BSTArray_1420475f0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void FUN_1420475f0();
};

void BSTArray_1420475f0::FUN_1420475f0()
{
    if (data)
    {
        if (size)
        {
            Elem_1420475f0* e = (Elem_1420475f0*)data;
            for (uint64_t i = size; i != 0; --i, ++e)
                e->~Elem_1420475f0();
        }
        Deallocate();
        size = 0;
    }
    this->BSTArrayBase_FUN_141b10fc0::~BSTArrayBase_FUN_141b10fc0();
    this->BSTArrayHeapAllocator_FUN_141b11250::~BSTArrayHeapAllocator_FUN_141b11250();
}
}   // namespace f4m_1420475f0

// @f4 0x142047660
namespace f4m_142047660 {
// src: PC_PDB_2019 0x142047660
// BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512> >::~BSTArray() (BSMenu/UI.cpp): deletes the
// queued messages, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (UIMessage, reduced)
class UIMessage
{
public:
    virtual ~UIMessage();
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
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
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512> >;
}   // namespace f4m_142047660

// @f4 0x1420477e0
namespace f4m_1420477e0 {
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
void FUN_1420477e0(Object* object) {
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
}   // namespace f4m_1420477e0

// @f4 0x142047880
namespace f4m_142047880 {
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
void FUN_142047880(Object* object) {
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
}   // namespace f4m_142047880

// @f4 0x142047920
namespace f4m_142047920 {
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
void FUN_142047920(Object* object) {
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
}   // namespace f4m_142047920

// @f4 0x1420479c0
namespace f4m_1420479c0 {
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
void FUN_1420479c0(Object* object) {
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
}   // namespace f4m_1420479c0

// @f4 0x142047ac0
namespace f4m_142047ac0 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_142047ac0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return FUN_141b41e60(arg1);
    }
    FUN_14210ec90(value1);
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_142047ac0

// @f4 0x142047af0
namespace f4m_142047af0 {
void FUN_14210ec90(void* object);
void FUN_141b41e60(void* object);

struct Object
{
    uint8_t unknown000[0x08];
    void* unknown008;
    uint8_t unknown010[0x10];
    void* unknown020;
};

void FUN_142047af0(Object* object)
{
    object->unknown020 = 0;
    void* value = object->unknown008;
    if (value)
        FUN_14210ec90(value);
    FUN_141b41e60(object);
}
}   // namespace f4m_142047af0

// @f4 0x142047bf0
namespace f4m_142047bf0 {
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142047bf0(ObjectSlot* slot, void* replacement)
{
    void* previous = slot->object;
    if (previous)
        FUN_14210ec90(previous);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142047bf0

// @f4 0x142047c30
namespace f4m_142047c30 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142047c30(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142047c30

// @f4 0x142047c70
namespace f4m_142047c70 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142047c70(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142047c70(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142047c70

// @f4 0x142047cc0
namespace f4m_142047cc0 {
extern "C" void FUN_14210ebf0(void* ptr);
extern "C" void FUN_14210ec90(void* ptr);

struct Cls_142047cc0 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" Cls_142047cc0* FUN_142047cc0(Cls_142047cc0* self, Cls_142047cc0* other)
{
    if (other->ptr00 != nullptr) {
        FUN_14210ebf0(other->ptr00);
    }
    if (self->ptr00 != nullptr) {
        FUN_14210ec90(self->ptr00);
    }
    self->ptr00 = other->ptr00;
    self->ptr08 = other->ptr08;
    self->ptr10 = other->ptr10;
    return self;
}
}   // namespace f4m_142047cc0

// @f4 0x142047f80
namespace f4m_142047f80 {
extern uint64_t DAT_1458d0ac8;
extern uint64_t FUN_142046890(uint64_t, uint64_t);
extern uint64_t FUN_14204a950(void);
extern uint64_t FUN_14204aa70(void);
extern uint64_t FUN_14204ad70(void);
extern uint64_t FUN_14204add0(void);
extern uint64_t FUN_14204b4f0(void);
extern uint64_t FUN_14204be50(void);
extern uint64_t FUN_14204cc90(uint64_t, uint64_t, uint64_t);
extern void FUN_14204f6a0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142047f80(uint64_t *argument1,int64_t *argument2,uint64_t argument3)
{
  char value1;
  int64_t *value2;
  uint64_t value3;

  value2 = (int64_t *)FUN_14204b4f0();
  if ((((*argument2 != *value2) && (value2 = (int64_t *)FUN_14204be50(), *argument2 != *value2)) &&
      (value2 = (int64_t *)FUN_14204add0(), *argument2 != *value2)) &&
     ((value2 = (int64_t *)FUN_14204ad70(), *argument2 != *value2 &&
      (value2 = (int64_t *)FUN_14204a950(), *argument2 != *value2)))) {
    value1 = (char)(FUN_142046890((uint64_t)(*argument1), (uint64_t)(argument3)));
    if ((value1 == '\0') && (value1 = (char)(FUN_14204cc90((uint64_t)(DAT_1458d0ac8), (uint64_t)(argument2), (uint64_t)(1))), value1 == '\0')) {
      return 1;
    }
    value3 = FUN_14204aa70();
    FUN_14204f6a0((uint64_t)(argument2), (uint64_t)(3), (uint64_t)(value3));
  }
  return 1;
}
}   // namespace f4m_142047f80
