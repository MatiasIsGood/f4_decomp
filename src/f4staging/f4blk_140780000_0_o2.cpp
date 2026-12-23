// src/f4staging/f4blk_140780000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140780030
namespace f4m_140780030 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct FUN_140780030_Array_140125010_140780030 {
    ~FUN_140780030_Array_140125010_140780030()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct FUN_140780030_ArrayPair_140125010_140780030 {
    FUN_140780030_Array_140125010_140780030 first;
    FUN_140780030_Array_140125010_140780030 second;
};

void FUN_140780030(FUN_140780030_ArrayPair_140125010_140780030* pair)
{
    pair->second.~FUN_140780030_Array_140125010_140780030();
    pair->first.~FUN_140780030_Array_140125010_140780030();
}
}   // namespace f4m_140780030

// @f4 0x1407800a0
namespace f4m_1407800a0 {
struct Part_1407800a0
{
    void FUN_140780690(Part_1407800a0* target) const; // copies into the target

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Record_1407800a0
{
    void              FUN_140780530(Record_1407800a0* target) const; // copies the first part into the target
    Record_1407800a0* FUN_1407800a0(const Record_1407800a0* source);

    uint64_t       unk00;
    uint64_t       unk08;
    uint64_t       unk10;
    Part_1407800a0 part;      // 0x18
    uint32_t       values[6]; // 0x30
    uint8_t        flag;      // 0x48
};

// Copies the source record into this one.
Record_1407800a0* Record_1407800a0::FUN_1407800a0(const Record_1407800a0* source)
{
    source->FUN_140780530(this);
    source->part.FUN_140780690(&part);
    values[0] = source->values[0];
    values[1] = source->values[1];
    values[2] = source->values[2];
    values[3] = source->values[3];
    values[4] = source->values[4];
    values[5] = source->values[5];
    flag = source->flag;
    return this;
}
}   // namespace f4m_1407800a0

// @f4 0x140780110
namespace f4m_140780110 {
// A BSTArray: allocator then base.
struct Array_140780110
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object_140780110
{
    void FUN_140780110(); // clear

    Array_140780110 first;  // 0x00
    Array_140780110 second; // 0x18
    uint8_t         unk30[0x18];
    bool            unk48;  // 0x48
};

void Object_140780110::FUN_140780110()
{
    first.Free();
    second.Free();
    unk48 = false;
}
}   // namespace f4m_140780110

// @f4 0x140780300
namespace f4m_140780300 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140780300(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140780300

// @f4 0x140780380
namespace f4m_140780380 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140780380(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140780380

// @f4 0x140780410
namespace f4m_140780410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140780410(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140780410

// @f4 0x140780460
namespace f4m_140780460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140780460(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140780460

// @f4 0x1407804e0
namespace f4m_1407804e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407804e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407804e0

// @f4 0x140780500
namespace f4m_140780500 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140780500(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140780500

// @f4 0x140780530
namespace f4m_140780530 {
struct ParentSpaceNode
{
    void* pNode;
    void* pParent;
    void* pSpace;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ParentSpaceNodeArray
{
public:
    uint32_t Add(const ParentSpaceNode& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Add(const ParentSpaceNode& arItem)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->Add(arItem);
}

template <>
inline bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x140780530
template <>
template <>
bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ParentSpaceNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140780530

// @f4 0x140780690
namespace f4m_140780690 {
class TESObjectREFR;

// The game's NiPoint3 has its own copy assignment; the shared header leaves it out, so it is written here.
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

struct TeleportLink
{
    TeleportLink& operator=(const TeleportLink& arRhs)
    {
        pDoor = arRhs.pDoor;
        AssignPoint(DoorTeleportLocation, arRhs.DoorTeleportLocation);
        return *this;
    }

    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140780690
template <>
template <>
bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::CopyTo<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const TeleportLink& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(TeleportLink)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const TeleportLink& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140780690

// @f4 0x140780800
namespace f4m_140780800 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140780800(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140780800

// @f4 0x140780820
namespace f4m_140780820 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140780820(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140780820

// @f4 0x140780860
namespace f4m_140780860 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

struct HeapArray
{
    ArrayStorage storage;
    ArrayCount elements;
};

void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(ArrayCount* elements);
void FUN_141b11250(ArrayStorage* storage);

void FUN_140780860(HeapArray* array)
{
    if (array->storage.entries)
    {
        FUN_141b111f0(&array->storage);
        array->elements.count = 0;
    }
    FUN_141b10fc0(&array->elements);
    return FUN_141b11250(&array->storage);
}
}   // namespace f4m_140780860

// @f4 0x1407808a0
namespace f4m_1407808a0 {
struct TeleportLink;  // TeleportLink
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407808a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TeleportLinkArray::FUN_1407808a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407808a0

// @f4 0x1407809c0
namespace f4m_1407809c0 {
struct ParentSpaceNode;  // ParentSpaceNode
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool ParentSpaceNodeArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(ParentSpaceNode) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(ParentSpaceNode) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1407809c0

// @f4 0x140780a50
namespace f4m_140780a50 {
struct TeleportLink;  // TeleportLink
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TeleportLinkArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(TeleportLink) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(TeleportLink) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140780a50

// @f4 0x140780b80
namespace f4m_140780b80 {
extern const void* const DAT_142d00178[];
extern uint8_t* FUN_140782b70(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeNavMeshSearchClosePoint(uint8_t* fields) {
    FUN_140782b70(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142d00178;
    *reinterpret_cast<uint64_t*>(fields + 0x168) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x1c0) = 0;
    return fields;
}
}   // namespace f4m_140780b80

// @f4 0x140780bc0
namespace f4m_140780bc0 {
uint64_t FUN_140783260(uint64_t);
class DispatchInterface140780bc0_2d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d00178[];

uint64_t FUN_140780bc0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d00178);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x168);
    if (value2 == 0) {
        return FUN_140783260(arg1);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return FUN_140783260(arg1);
    }
    reinterpret_cast<DispatchInterface140780bc0_2d*>(value2)->Invoke(1);
    return FUN_140783260(arg1);
}
}   // namespace f4m_140780bc0
