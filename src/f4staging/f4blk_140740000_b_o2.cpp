// src/f4staging/f4blk_140740000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14074b050
namespace f4m_14074b050 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void FUN_14074b050();
};

uint32_t FUN_14074ac10(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_14074ace0(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_14074ac10(array, compare, 0, high);
            if (0 < pivot)
                FUN_14074ace0(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_14074ace0(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_14074b050()
{
    SortAll(this, &Less());
}
}   // namespace f4m_14074b050

// @f4 0x14074b0d0
namespace f4m_14074b0d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14074b0d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14074b0d0* FUN_14074b0d0();
};

extern void FUN_141b10d00(void*);

Cls14074b0d0* Cls14074b0d0::FUN_14074b0d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14074b0d0

// @f4 0x14074b100
namespace f4m_14074b100 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14074b100 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14074b100* FUN_14074b100();
};

extern void FUN_141b10d00(void*);

Cls14074b100* Cls14074b100::FUN_14074b100()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14074b100

// @f4 0x14074b130
namespace f4m_14074b130 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14074b130(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14074b130

// @f4 0x14074b150
namespace f4m_14074b150 {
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

    void FUN_14074b150();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14074b150()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14074b150

// @f4 0x14074b180
namespace f4m_14074b180 {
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

    void FUN_14074b180();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14074b180()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14074b180

// @f4 0x14074b1b0
namespace f4m_14074b1b0 {
struct NavMeshWarningData;  // NavMeshWarningData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14074b1b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NavMeshWarningDataArray::FUN_14074b1b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14074b1b0

// @f4 0x14074b250
namespace f4m_14074b250 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14074b250(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14074b250

// @f4 0x14074b2d0
namespace f4m_14074b2d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_14074b2d0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14074b2d0

// @f4 0x14074b320
namespace f4m_14074b320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14074b320(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14074b320

// @f4 0x14074b370
namespace f4m_14074b370 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14074b370(bool enable);
};

void NiCamera::FUN_14074b370(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14074b370

// @f4 0x14074b3a0
namespace f4m_14074b3a0 {
struct NavMeshWarningData;  // NavMeshWarningData

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NavMeshWarningDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14074b3a0

// @f4 0x14074b430
namespace f4m_14074b430 {
// Does nothing (an empty override or callback).
void FUN_14074b430()
{
}
}   // namespace f4m_14074b430

// @f4 0x14074b440
namespace f4m_14074b440 {
extern unsigned char DAT_1438a55d8[];

uint32_t FUN_14074b440(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(DAT_1438a55d8) + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + static_cast<uint64_t>(static_cast<uint32_t>(arg2))) * 8));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (value1 & value2);
}
}   // namespace f4m_14074b440

// @f4 0x14074b460
namespace f4m_14074b460 {
struct Self14074b460 {
    int f00;
    unsigned int value;
};

// src: reasoned — field ANDed with the value behind the second pointer
unsigned int FUN_14074b460(Self14074b460* self, const unsigned int* other)
{
    return self->value & *other;
}
}   // namespace f4m_14074b460

// @f4 0x14074b470
namespace f4m_14074b470 {
struct FUN_14074b470_Field
{
    uint32_t mask;
    uint32_t unk04[3];
};

extern FUN_14074b470_Field DAT_1438a55d8[];

// Reasoned: the 16-bit value of a field, 0xffff when its flag (bits at 0x04) is set.
struct FUN_14074b470_Values
{
    uint16_t FUN_14074b470(uint32_t field) const;

    union
    {
        uint16_t values[2]; // 0x00
        struct
        {
            uint32_t unk00;
            uint32_t flags; // 0x04
        };
    };
};

uint16_t FUN_14074b470_Values::FUN_14074b470(uint32_t field) const
{
    if (flags & DAT_1438a55d8[field].mask)
        return 0xffff;
    return values[field];
}
}   // namespace f4m_14074b470

// @f4 0x14074b4a0
namespace f4m_14074b4a0 {
// An object holding a block of 16-bit indices at +0x08.  src: reasoned name
struct IndexList {
    void* owner;
    uint16_t* indices;

    void FUN_14074b4a0(uint32_t first, uint32_t second);
};

// Swaps two entries of the index block.
void IndexList::FUN_14074b4a0(uint32_t first, uint32_t second)
{
    uint16_t& a = indices[first];
    uint16_t& b = indices[second];
    uint16_t saved = a;
    a = b;
    b = saved;
}
}   // namespace f4m_14074b4a0

// @f4 0x14074b4d0
namespace f4m_14074b4d0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
};

struct Object
{
	unsigned short u0;
};



void FUN_14074b4d0(Object* apThis, Arg1* apArg1)
{
	unsigned short v0 = apThis->u0;
	unsigned short v1 = apArg1->u0;
	apThis->u0 = (unsigned short)v1;
	apArg1->u0 = (unsigned short)v0;
}
}   // namespace f4m_14074b4d0

// @f4 0x14074b4e0
namespace f4m_14074b4e0 {
struct BSReadWriteLock
{
    uint32_t owningThread;
    uint32_t lockCount;

    void FUN_141b10930();
    void FUN_141b10bf0();
};

extern BSReadWriteLock DAT_145a05fd0;

struct TrackedEntry
{
    void* vtable;
    void* unk08;
    uint32_t flags;

    bool IsInactive() const { return (flags >> 5) & 1; }
};

struct TrackedEntryList : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedEntry* GetAt(uint32_t i) const { return static_cast<TrackedEntry**>(data)[i]; }
    int FUN_14074b4e0();
};

int TrackedEntryList::FUN_14074b4e0()
{
    DAT_145a05fd0.FUN_141b10930();
    int count = 0;
    for (uint32_t i = 0; i < size; ++i)
        if (!GetAt(i)->IsInactive())
            ++count;
    DAT_145a05fd0.FUN_141b10bf0();
    return count;
}
}   // namespace f4m_14074b4e0

// @f4 0x14074b570
namespace f4m_14074b570 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_145a05fd0[];
void FUN_14074bcd0(void*, int);
int FUN_14074bf80(void*, void*);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

void FUN_14074b570(void* apArg1, Object* apArg2, void* unusedArg3)
{
    void* tmp;
    tmp = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m30);
    }
    int result = FUN_14074bf80(apArg1, &tmp);
    if (result != -1)
    {
        FUN_141b109b0(DAT_145a05fd0);
        FUN_14074bcd0(apArg1, result);
        FUN_141b10c00(DAT_145a05fd0);
    }
    if (apArg2->m0 != 0)
    {
        Object2* value6 = apArg2->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m30) == 0)
        {
            value6->vf0(1);
        }
    }
}
}   // namespace f4m_14074b570

// @f4 0x14074b600
namespace f4m_14074b600 {
extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10bf0(void* lock);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_14074bcd0(void* self, int32_t index);
extern "C" uint8_t DAT_145a05fd0[];

// One registered object.  src: reasoned name
struct Object
{
    uint8_t m_auGap00[0x14];
    int32_t m_iId;  // 0x14
};

// The object holding the registration array.  src: reasoned name
struct Owner
{
    Object** m_pData;      // 0x00
    uint8_t m_auGap08[8];  // 0x08
    uint32_t m_uCount;     // 0x10
};

// Finds the index of the object with the given id under the read lock.
// src: reasoned name
static __forceinline int32_t FindIndex(Owner* self, int32_t id)
{
    FUN_141b10930(DAT_145a05fd0);

    for (uint32_t i = 0; i < self->m_uCount; ++i)
    {
        if (self->m_pData[i]->m_iId == id)
        {
            FUN_141b10bf0(DAT_145a05fd0);
            return (int32_t)i;
        }
    }

    FUN_141b10bf0(DAT_145a05fd0);
    return -1;
}

// src: reasoned name — rebinds the object with the given id under the write lock.
void FUN_14074b600(Owner* self, int32_t id)
{
    int32_t index = FindIndex(self, id);
    if (index != -1)
    {
        FUN_141b109b0(DAT_145a05fd0);
        FUN_14074bcd0(self, index);
        FUN_141b10c00(DAT_145a05fd0);
    }
}
}   // namespace f4m_14074b600

// @f4 0x14074b6b0
namespace f4m_14074b6b0 {
extern unsigned char DAT_145a05fd0[];
void FUN_14074bcd0(void*, int);
void FUN_141b109b0(void*, int);
void FUN_141b10c00(void*);

void FUN_14074b6b0(void* apArg1, int apArg2)
{
    FUN_141b109b0(DAT_145a05fd0, apArg2);
    FUN_14074bcd0(apArg1, apArg2);
    FUN_141b10c00(DAT_145a05fd0);
}
}   // namespace f4m_14074b6b0

// @f4 0x14074b700
namespace f4m_14074b700 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

class BSNavmesh;

class BSPathing {
public:
    void UnlockExpiredNavMeshesForWrite();
    void AddExpiredNavmesh(BSNavmesh* navmesh);
};

class NavMesh {
public:
    virtual void Destroy(uint32_t flags);
    char pad[0x28];
    long refCount;
};

bool FUN_1424941b0(BSPathing* pathing);
extern BSReadWriteLock DAT_145a05fd0;
extern BSPathing* DAT_1458cd038;

struct NavMeshIterator {
    NavMesh** ptr;
    NavMesh*& operator*() const { return *ptr; }
    NavMeshIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const NavMeshIterator& other) const { return ptr != other.ptr; }
};

class NavMeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void ClearAllMeshes();
    __forceinline NavMeshIterator begin() { NavMesh** first; if (!size) first = 0; else first = (NavMesh**)data; NavMeshIterator it; (&it.ptr)[0] = first; return it; }
    __forceinline NavMeshIterator end() { NavMesh** last; if (!size) last = 0; else last = (NavMesh**)data + size; NavMeshIterator it = { last }; return it; }
    void Clear();
};

__forceinline void NavMeshArray::Clear()
{
    NavMesh** items = (NavMesh**)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            NavMesh* mesh = items[i];
            if (mesh && _InterlockedDecrement(&mesh->refCount) == 0)
                mesh->Destroy(1);
        }
        Deallocate();
        size = 0;
    }
}

// src: PC_PDB_2019 0x14074b700
void NavMeshArray::ClearAllMeshes()
{
    DAT_145a05fd0.LockForWrite();
    if (FUN_1424941b0(DAT_1458cd038)) {
        Clear();
        DAT_1458cd038->UnlockExpiredNavMeshesForWrite();
    } else {
        NavMeshIterator it = begin();
        NavMeshIterator last = end();
        for (; it != last; ++it) {
            NavMesh* mesh = *it;
            DAT_1458cd038->AddExpiredNavmesh(mesh ? (BSNavmesh*)((char*)mesh + 0x28) : 0);
        }
        Clear();
    }
    DAT_145a05fd0.UnlockWrite();
}
}   // namespace f4m_14074b700

// @f4 0x14074b850
#pragma push_macro("BSReadWriteLock_14074b850")
#pragma push_macro("BSTArray_NavMesh_14074b850")
#pragma push_macro("BSTSmartPointer_NavMesh_14074b850")
#pragma push_macro("NavMeshArray_14074b850")
#pragma push_macro("NavMesh_14074b850")
namespace f4m_14074b850 {
// addr: 0x14074b850
// src: Fallout NavMeshArray::RemoveMeshPointer (PC_PDB_2019 0x14074b850)

#define BSTSmartPointer_NavMesh_14074b850 BSTSmartPointer_NavMesh
#define BSTArray_NavMesh_14074b850 BSTArray_NavMesh
#define BSReadWriteLock_14074b850 BSReadWriteLock
#define NavMeshArray_14074b850 NavMeshArray
#define NavMesh_14074b850 NavMesh

class BSReadWriteLock_14074b850
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

extern BSReadWriteLock_14074b850 DAT_145a05fd0;

struct NavMesh_14074b850
{
    virtual ~NavMesh_14074b850();
    uint8_t pad[0x28];
    long uiRefCount;
};

struct BSTSmartPointer_NavMesh_14074b850
{
    NavMesh_14074b850* pPtr;
    BSTSmartPointer_NavMesh_14074b850(const BSTSmartPointer_NavMesh_14074b850& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    bool operator==(const BSTSmartPointer_NavMesh_14074b850& arRHS) const { return pPtr == arRHS.pPtr; }
    ~BSTSmartPointer_NavMesh_14074b850()
    {
        NavMesh_14074b850* p = pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }
    }
};

struct BSTArray_NavMesh_14074b850
{
    BSTSmartPointer_NavMesh_14074b850* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;

    uint32_t GetItemIndex(const BSTSmartPointer_NavMesh_14074b850& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if (pData[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class NavMeshArray_14074b850
{
public:
    BSTArray_NavMesh_14074b850 kArray;

    void RemoveMeshPointer(BSTSmartPointer_NavMesh_14074b850 apNavMesh);
private:
    void RemoveNavMeshByIndexInternal(uint32_t auiIndex) throw();
};

void NavMeshArray_14074b850::RemoveMeshPointer(BSTSmartPointer_NavMesh_14074b850 apNavMesh)
{
    DAT_145a05fd0.LockForWrite();
    uint32_t uiIndex = kArray.GetItemIndex(apNavMesh);
    if (uiIndex != (uint32_t)-1)
        RemoveNavMeshByIndexInternal(uiIndex);
    DAT_145a05fd0.UnlockWrite();
}
}   // namespace f4m_14074b850
#pragma pop_macro("BSReadWriteLock_14074b850")
#pragma pop_macro("BSTArray_NavMesh_14074b850")
#pragma pop_macro("BSTSmartPointer_NavMesh_14074b850")
#pragma pop_macro("NavMeshArray_14074b850")
#pragma pop_macro("NavMesh_14074b850")

// @f4 0x14074b8f0
namespace f4m_14074b8f0 {
struct SpinLock;

class IndexedEntry
{
public:
    virtual ~IndexedEntry();
    unsigned char entryState[0x20];
    const char* key;
    volatile long references;
};

struct EntryPointer
{
    IndexedEntry* entry;

    void Set(IndexedEntry* incoming)
    {
        IndexedEntry* previous = entry;
        if (incoming != previous)
        {
            if (incoming)
                _InterlockedIncrement(&incoming->references);
            entry = incoming;
            if (previous && !_InterlockedDecrement(&previous->references))
                delete previous;
        }
    }
};

struct EntryArray
{
    IndexedEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern SpinLock DAT_145a05fd0;
void FUN_141b10930(SpinLock* lock);
void FUN_141b10bf0(SpinLock* lock);
bool FUN_1424b3120(const char* const* key, const char* query);

bool FUN_14074b8f0(EntryArray* array, const char* query, EntryPointer* output)
{
    FUN_141b10930(&DAT_145a05fd0);
    bool found;
    for (uint32_t index = 0; index < array->count; ++index)
    {
        if (FUN_1424b3120(&array->entries[index]->key, query))
        {
            output->Set(array->entries[index]);
            found = true;
            goto unlock;
        }
    }
    found = false;

unlock:
    FUN_141b10bf0(&DAT_145a05fd0);
    return found;
}
}   // namespace f4m_14074b8f0

// @f4 0x14074b9a0
namespace f4m_14074b9a0 {
struct BSReadWriteLock_14074b9a0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};
extern BSReadWriteLock_14074b9a0 DAT_145a05fd0;

struct BSAutoWriteLock_14074b9a0
{
    explicit BSAutoWriteLock_14074b9a0(BSReadWriteLock_14074b9a0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_14074b9a0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_14074b9a0* lock;
};

struct Sub_14074b9a0 { char pad[8]; };

class Entry_14074b9a0
{
public:
    virtual void* Delete(uint32_t flags);
    char pad[0x28 - 8];
    Sub_14074b9a0 sub;          // 0x28
    long refCount;              // 0x30
};

struct EntryArray_14074b9a0
{
    void* data;                 // 0x00
    Entry_14074b9a0* At(uint32_t i) const { return ((Entry_14074b9a0**)data)[i]; }
    uint32_t pad08[2];
    uint32_t size;              // 0x10
};

uint16_t FUN_1424b26b0(Sub_14074b9a0* sub, void* key);

bool FUN_14074b9a0(EntryArray_14074b9a0* list, void* key, Entry_14074b9a0** out, uint16_t* index)
{
    DAT_145a05fd0.FUN_141b10930();
    bool found = false;
    for (uint32_t i = 0; i < list->size && !found; ++i)
    {
        uint16_t idx = FUN_1424b26b0(&list->At(i)->sub, key);
        *index = idx;
        if (idx != 0xffff)
        {
            Entry_14074b9a0* e = list->At(i);
            Entry_14074b9a0* old = *out;
            if (e != old)
            {
                if (e)
                    _InterlockedIncrement(&e->refCount);
                *out = e;
                if (old && _InterlockedDecrement(&old->refCount) == 0)
                    old->Delete(1);
            }
            found = true;
        }
    }
    DAT_145a05fd0.FUN_141b10bf0();
    return found;
}
}   // namespace f4m_14074b9a0

// @f4 0x14074ba80
namespace f4m_14074ba80 {
void FUN_14074baa0(void* apA, void* apB, void* apC, void* apOut);

void FUN_14074ba80(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_14074baa0(apA, apB, apC, acBuffer);
}
}   // namespace f4m_14074ba80

// @f4 0x14074bcd0
namespace f4m_14074bcd0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 a0[1];
};

extern unsigned __int64 DAT_1458cd038;
unsigned char FUN_1424941b0(unsigned __int64);
void FUN_14074c060(Object*, unsigned int, unsigned int);
void FUN_1424941c0(unsigned __int64);
void FUN_142494290(unsigned __int64, unsigned __int64);

void FUN_14074bcd0(Object* apThis, unsigned int auiArg1)
{
	unsigned char r0 = FUN_1424941b0(DAT_1458cd038);
	if ((unsigned char)r0)
	{
	FUN_14074c060(apThis, (unsigned int)auiArg1, 1);
	FUN_1424941c0(DAT_1458cd038);
	return;
	}
	unsigned __int64 v0 = apThis->p0->a0[(unsigned __int64)((unsigned int)auiArg1)];
	unsigned __int64 v1;
	v1 = v0;
	if (v0)
	{
	v1 = v0 + 0x28;
	}
	FUN_142494290(DAT_1458cd038, v1);
	FUN_14074c060(apThis, (unsigned int)auiArg1, 1);
}
}   // namespace f4m_14074bcd0

// @f4 0x14074bd60
namespace f4m_14074bd60 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458cd038;
void FUN_142494290(unsigned __int64, unsigned __int64);

unsigned int FUN_14074bd60(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	unsigned __int64 v1;
	v1 = v0;
	if (v0)
	{
	v1 = v0 + 0x28;
	}
	FUN_142494290(DAT_1458cd038, v1);
	return 1;
}
}   // namespace f4m_14074bd60

// @f4 0x14074bd90
namespace f4m_14074bd90 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458cd038;
void FUN_142494290(unsigned __int64, unsigned __int64);

unsigned int FUN_14074bd90(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	unsigned __int64 v1;
	v1 = v0;
	if (v0)
	{
	v1 = v0 + 0x28;
	}
	FUN_142494290(DAT_1458cd038, v1);
	return 1;
}
}   // namespace f4m_14074bd90

// @f4 0x14074bde0
namespace f4m_14074bde0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14074bde0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14074bde0

// @f4 0x14074be30
namespace f4m_14074be30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14074be30(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14074be30

// @f4 0x14074be80
namespace f4m_14074be80 {
struct Item
{
    uint8_t unknown000[0x28];
    uint8_t unknown028;
};

extern "C" void FUN_142494290(void* heap, void* object);

extern void* DAT_1458cd038;

struct ItemArray
{
    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;

    uint32_t FUN_14074be80();
};

uint32_t ItemArray::FUN_14074be80()
{
    Item** current = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
    {
        Item* item = *current;
        void* object = item ? &item->unknown028 : 0;
        FUN_142494290(DAT_1458cd038, object);
    }
    return 1;
}
}   // namespace f4m_14074be80

// @f4 0x14074bf10
namespace f4m_14074bf10 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock_14074bf10
{
    explicit BSAutoReadLock_14074bf10(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_14074bf10() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x14];
    uint32_t formID;        // 0x14
};

extern BSReadWriteLock DAT_145a05fd0;

class NavMeshArray
{
public:
    NavMesh** data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    // src: PC_PDB_2019 0x14074bf10
    uint32_t GetNavMeshIndex(uint32_t apNavMeshID);
};

uint32_t NavMeshArray::GetNavMeshIndex(uint32_t apNavMeshID)
{
    BSAutoReadLock_14074bf10 guard(&DAT_145a05fd0);
    for (uint32_t i = 0; i < size; ++i)
    {
        if (data[i]->formID == apNavMeshID)
            return i;
    }
    return 0xffffffff;
}
}   // namespace f4m_14074bf10
