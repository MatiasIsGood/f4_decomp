// src/f4staging/f4blk_140780000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14078b7b0
namespace f4m_14078b7b0 {
// The array object: the heap block, then the live element count.
struct RecordArray
{
    BSTArrayHeapAllocator storage;
    uint32_t size;
};

void FUN_141b10f40(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t required, uint32_t itemSize);

// Grows the array when it has no room for `additional` more 24-byte elements.
void FUN_14078b7b0(RecordArray* array, uint32_t additional)
{
    const uint32_t required = array->size + additional;
    const uint32_t capacity = array->storage.capacity;
    if (required > capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
        FUN_141b10f40(&array->size, &allocator, capacity, required, 24);
    }
}
}   // namespace f4m_14078b7b0

// @f4 0x14078b7f0
namespace f4m_14078b7f0 {
extern "C" void FUN_141b11260(void* a, void* b, void* c, uint32_t size);

struct Cls_14078b7f0 {
    void* data;
};

extern "C" void FUN_14078b7f0(Cls_14078b7f0* self, uint32_t start, uint32_t end)
{
    if (start >= end) {
        return;
    }
    uint32_t i = start;
    uint32_t j = end;
    do {
        void* base = self->data;
        void* a = static_cast<uint8_t*>(base) + static_cast<uint64_t>(j) * 0x18;
        void* b = static_cast<uint8_t*>(base) + static_cast<uint64_t>(i) * 0x18;
        uint8_t tmp[0x18];
        FUN_141b11260(b, a, tmp, 0x18);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace f4m_14078b7f0

// @f4 0x14078b890
namespace f4m_14078b890 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14078b890Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown14078b890Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class BSNavmesh;

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int32_t iEdgeIndex;
};

// A node of the search.  src: PC_PDB_2019 AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>
struct Unknown14078b890Node {
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    uint64_t iKey;
    Unknown14078b890Node* pParentAStarNode;
    Unknown14078b890Node** ppPrevNode;
    Unknown14078b890Node* pNextNode;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown14078b890Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t newCapacity = size + count;
        if (newCapacity > capacity) {
            Unknown14078b890Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            FUN_141b10f40(this, functor, capacity, newCapacity, sizeof(T));
        }
    }

    void Push(const T& item)
    {
        Unknown14078b890Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

typedef Unknown14078b890Array<BSFastNavmeshTriLocation> Unknown14078b890NodeArray;
typedef Unknown14078b890Array<BSFastNavmeshEdgeHandle> Unknown14078b890LinkArray;

// The out-of-line add and the reversals of the two arrays.  src: f4decomp_symbols.json
uint32_t FUN_140787c50(Unknown14078b890NodeArray* array, const BSFastNavmeshTriLocation& item);
void FUN_140786f50(Unknown14078b890NodeArray& array);
void FUN_14078ba70(Unknown14078b890LinkArray& array);

// The A* search over parent spaces.  src: PC_PDB_2019 AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>
class Unknown14078b890Search {
public:
    void FUN_14078b890(const Unknown14078b890Node* apFinalNode, Unknown14078b890NodeArray& arReturnArray, Unknown14078b890LinkArray& arReturnLinkArray);
};

// Walks back from the final node to the start and returns the navmesh points passed through and the edges crossed, in
// order from the start.
// src: PC_PDB_2019 0x14078b890
void Unknown14078b890Search::FUN_14078b890(const Unknown14078b890Node* apFinalNode, Unknown14078b890NodeArray& arReturnArray, Unknown14078b890LinkArray& arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray.Clear();
        arReturnLinkArray.Clear();
        arReturnArray.Reserve(32);
        arReturnLinkArray.Reserve(32);
        const Unknown14078b890Node* node = apFinalNode;
        while (node->pParentAStarNode) {
            arReturnArray.Push(node->NodeData);
            arReturnLinkArray.Push(node->ParentLink);
            node = node->pParentAStarNode;
        }
        FUN_140787c50(&arReturnArray, node->NodeData);
        FUN_140786f50(arReturnArray);
        FUN_14078ba70(arReturnLinkArray);
    }
}
}   // namespace f4m_14078b890

// @f4 0x14078ba70
namespace f4m_14078ba70 {
struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t metadata;
};

void FUN_141b11260(void* left, void* right, void* scratch, size_t size);

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    void FUN_14078ba70();
};

void EntryArray::FUN_14078ba70()
{
    uint32_t right = count;
    if (right > 1)
    {
        Entry scratch;
        uint32_t left = 0;
        --right;
        while (left < right)
        {
            FUN_141b11260(entries + left, entries + right, &scratch, sizeof(Entry));
            ++left;
            --right;
        }
    }
}
}   // namespace f4m_14078ba70

// @f4 0x14078bad0
namespace f4m_14078bad0 {
bool FUN_1424a4370();
int64_t FUN_141b158f0();

struct Unk140787050_14078bad0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    void* unk110;
    int64_t unk118;
    int64_t unk120;
    int64_t unk128;
    int64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool unk160;
};

void FUN_140784390(Unk140787050_14078bad0* self);
bool FUN_140784410(Unk140787050_14078bad0* self);
void FUN_14078b890(Unk140787050_14078bad0* self, void* item, void* arg1, void* arg2);

bool FUN_14078bad0(Unk140787050_14078bad0* self, void* arg1, void* arg2, bool force)
{
    self->unk160 = FUN_1424a4370();
    FUN_140784390(self);
    bool result;
    void* item;
    do {
        if (!self->unk118 || (self->unk130 && FUN_141b158f0() - self->unk128 > self->unk130))
            goto timeout;
    } while (!FUN_140784410(self));
    item = self->unk110;
    if (item) {
        result = true;
        goto process;
    }
timeout:
    if (force) {
        item = self->unk110;
        result = false;
    } else {
        return false;
    }
process:
    if (item && !self->unk118)
        FUN_14078b890(self, item, arg1, arg2);
    return result;
}
}   // namespace f4m_14078bad0

// @f4 0x14078bbc0
namespace f4m_14078bbc0 {
extern "C" void FUN_14251f7e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14078bbc0 {
    void* ptr;
};

struct RefObj_14078bbc0 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" void FUN_14078bbc0(Cls_14078bbc0* self)
{
    RefObj_14078bbc0* obj = static_cast<RefObj_14078bbc0*>(self->ptr);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_14251f7e0(obj);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14078bbc0

// @f4 0x14078bc40
namespace f4m_14078bc40 {
extern "C" void FUN_14251f7e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14078bc40 {
    void* ptr;
};

struct RefCounted_14078bc40 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" Cls_14078bc40* FUN_14078bc40(Cls_14078bc40* self, void* value)
{
    void* old = self->ptr;
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14078bc40*>(value)->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14078bc40*>(old)->refCount) == 0) {
                FUN_14251f7e0(old);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14078bc40

// @f4 0x14078bcb0
namespace f4m_14078bcb0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14078bcb0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14078bcb0 {
    RefCounted14078bcb0* object;

    SmartPointer14078bcb0* FUN_14078bcb0(const SmartPointer14078bcb0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14078bcb0* SmartPointer14078bcb0::FUN_14078bcb0(const SmartPointer14078bcb0& other)
{
    RefCounted14078bcb0* newObject = other.object;
    RefCounted14078bcb0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14078bcb0

// @f4 0x14078bd40
namespace f4m_14078bd40 {
// BSPathingLOSMap::`scalar deleting destructor' // src: PDB 1.10.155

struct BSPathingLOSMap; // src: PDB 1.10.155

void __fastcall FUN_14251f7e0(BSPathingLOSMap* thisptr);
void __fastcall FUN_141b0f450(unsigned char* cbuffer, unsigned* uiInitFence);
void __fastcall FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, int a3);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

BSPathingLOSMap* __fastcall FUN_14078bd40(BSPathingLOSMap* thisptr, int deallocate) {
  FUN_14251f7e0(thisptr);
  if (deallocate & 1) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, thisptr, 0);
  }
  return thisptr;
}
}   // namespace f4m_14078bd40

// @f4 0x14078bda0
namespace f4m_14078bda0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14078a940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14078bda0(void* apArg1, int apArg2)
{
    FUN_14078a940(apArg1, apArg2);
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
}   // namespace f4m_14078bda0

// @f4 0x14078be20
namespace f4m_14078be20 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
};

struct Elem2_0
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};



unsigned int FUN_14078be20(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->u10 = apArg1->u10;
	}
	}
	return v1;
}
}   // namespace f4m_14078be20

// @f4 0x14078bea0
namespace f4m_14078bea0 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeHandleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
}
}   // namespace f4m_14078bea0

// @f4 0x14078bee0
namespace f4m_14078bee0 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFastNavmeshEdgeHandleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14078bee0

// @f4 0x14078bf30
namespace f4m_14078bf30 {
// src: PC_PDB_2019 0x14078bf30
// Shared/Pathfinding/Searches/NavMeshSearchLOS.cpp
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;
class BSNavmesh;

class BSPathingLOSMap
{
public:
    char GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const;

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> NavMeshToOffsetMap;
    char* pTriangleScores;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;
    unsigned int iTotalTriangleCount;
    unsigned int iTotalTrianglesSeen;
    unsigned int iTotalTrianglesUnseen;
    char iMaxScore;
    char iMinScore;
    NiPoint3 Center;
    float fRadius;
    unsigned int iRefCount;
};

char BSPathingLOSMap::GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const
{
    unsigned int uiOffset;
    if (NavMeshToOffsetMap.GetValue(aNavMeshID, uiOffset) && uiOffset + ausTriangle < iTotalTriangleCount)
        return pTriangleScores[uiOffset + ausTriangle];
    return 0x7F;
}
}   // namespace f4m_14078bf30
