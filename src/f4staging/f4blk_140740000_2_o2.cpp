// src/f4staging/f4blk_140740000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1407420a0
namespace f4m_1407420a0 {
// <lambda_280e6e1211cbebd7bb7587ef7f119b3d>::operator() (NavMesh.cpp)
// src: PC_PDB_2019 0x1407420a0
struct ExtraEdgeInfo_1407420a0
{
    unsigned int uiPad;      // +0x00
    unsigned int uiPortalID; // +0x04
    unsigned short usTri;    // +0x08
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID_1407420a0() const; // slot 1
    void DeleteExtraEdgeInfo(unsigned short ausIndex);
    char pad08[0x30];
    unsigned int uiTriangleCount;                  // +0x38
    char pad3c[0x04];
    ExtraEdgeInfo_1407420a0* pExtraEdgeInfo;       // +0x40
    char pad48[0x08];
    unsigned int uiExtraEdgeInfoCount;             // +0x50
};

struct NavMeshForm_1407420a0
{
    char pad00[0x28];
    BSNavmesh kNavmesh; // +0x28
};

struct SmartPtr_1407420a0 { NavMeshForm_1407420a0* pObj; NavMeshForm_1407420a0* operator->() const { return pObj; } };

struct Lambda_1407420a0
{
    bool FUN_1407420a0(const SmartPtr_1407420a0& arspNavmeshToFix, const SmartPtr_1407420a0& arspNavmeshTrianglesWereDeletedFrom, unsigned short aTriIndex) const;
};

bool Lambda_1407420a0::FUN_1407420a0(const SmartPtr_1407420a0& arspNavmeshToFix, const SmartPtr_1407420a0& arspNavmeshTrianglesWereDeletedFrom, unsigned short aTriIndex) const
{
    bool bChanged = false;
    for (unsigned short i = 0; i < arspNavmeshToFix->kNavmesh.uiExtraEdgeInfoCount; ++i)
    {
        ExtraEdgeInfo_1407420a0* pInfo = &arspNavmeshToFix->kNavmesh.pExtraEdgeInfo[i];
        if (pInfo->uiPortalID == arspNavmeshTrianglesWereDeletedFrom->kNavmesh.GetID_1407420a0())
        {
            if (pInfo->usTri != 0xffff)
            {
                if (aTriIndex == pInfo->usTri)
                {
                    arspNavmeshToFix->kNavmesh.DeleteExtraEdgeInfo(i);
                    --i;
                    bChanged = true;
                }
                else if (pInfo->usTri >= arspNavmeshTrianglesWereDeletedFrom->kNavmesh.uiTriangleCount)
                {
                    pInfo->usTri = aTriIndex;
                    bChanged = true;
                }
            }
        }
    }
    return bChanged;
}
}   // namespace f4m_1407420a0

// @f4 0x1407421b0
namespace f4m_1407421b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct IndexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the source array into the target array.
void FUN_140742bf0(IndexArray* source, IndexArray* target);

struct IndexMapInsertHint {
};

struct IndexMapEntry {
    uint32_t key;
    IndexArray* value;
    IndexMapEntry* next;
};

struct IndexMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexMapEntry* sentinel;
    void* unk18;
    IndexMapEntry* entries;

    bool FUN_140744b50(IndexMapEntry* table, uint32_t hash, const uint32_t& key, IndexArray* const& value, IndexMapInsertHint& hint);
    void FUN_140747d80();
};

class IndexMapOwner;

struct IndexMapOwnerRef {
    IndexMapOwner* owner;
};

struct IndexMapUpdater {
    IndexMapOwnerRef* target;

    int FUN_1407421b0(uint32_t key, IndexArray* source);
};

// Stores a heap copy of the source array in the owner's map under the key.
int IndexMapUpdater::FUN_1407421b0(uint32_t key, IndexArray* source)
{
    if (source && source->base.size > 0) {
        uint32_t id = key;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        IndexArray* copy = static_cast<IndexArray*>(DAT_1438cc980.Allocate(sizeof(IndexArray), 0, false));
        if (copy) {
            FUN_141b10fd0(&copy->allocator);
            FUN_141b10d00(&copy->base);
        } else {
            copy = 0;
        }
        IndexArray* value = copy;
        FUN_140742bf0(source, copy);
        IndexMap& map = *reinterpret_cast<IndexMap*>(reinterpret_cast<uint8_t*>(target->owner) + 0x168);
        uint32_t crc;
        FUN_141b107a0(crc, id, 0);
        uint32_t hash = crc;
        IndexMapInsertHint hint;
        while (!map.FUN_140744b50(map.entries, hash, key, value, hint))
            map.FUN_140747d80();
    }
    return 1;
}
}   // namespace f4m_1407421b0

// @f4 0x140742300
namespace f4m_140742300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x140];
    Object4* m140; // +0x140
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char FUN_140744980(void*, void*, int, void*, void*, void*);
void FUN_140747c70(void*);
void FUN_141b107a0(void*, int, int);

int FUN_140742300(Object* apArg1, unsigned short apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    Object5* value = (Object5*)&apArg1->m0->m0->m140->m8;
    FUN_141b107a0(&tmp, apArg2, 0);
    int value2 = tmp;
    if ((FUN_140744980(value, value->m20, tmp, &apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            FUN_140747c70(value);
        } while ((FUN_140744980(value, value->m20, value2, &apArg2, apArg3, &tmp2)) == 0);
    }
    return 1;
}
}   // namespace f4m_140742300

// @f4 0x1407423c0
namespace f4m_1407423c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407423c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407423c0

// @f4 0x140742440
namespace f4m_140742440 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140742440(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140742440

// @f4 0x140742510
namespace f4m_140742510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140742510(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140742510

// @f4 0x140742560
namespace f4m_140742560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140742560(ManagedObject* const& object)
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
}   // namespace f4m_140742560

// @f4 0x1407425e0
namespace f4m_1407425e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407425e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407425e0

// @f4 0x140742600
namespace f4m_140742600 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140742600(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140742600

// @f4 0x140742660
namespace f4m_140742660 {
struct ScatterEntry_140742660 {
    uint16_t key;
    uint16_t val;
    uint8_t padVal[4];
    ScatterEntry_140742660* next;
};

struct OutFunctor_140742660 {
    uint16_t* outVal;
};

struct ScatterTable_140742660 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140742660* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140742660* entries, uint32_t hash, const uint16_t& key, OutFunctor_140742660& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140742660
bool ScatterTable_140742660::ConditionalRemoveAt(ScatterEntry_140742660* entries, uint32_t hash, const uint16_t& key, OutFunctor_140742660& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140742660* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint16_t k = key;
            ScatterEntry_140742660* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140742660* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140742660), next, sizeof(ScatterEntry_140742660));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140742660

// @f4 0x1407428d0
namespace f4m_1407428d0 {
// A point in 3D space: three floats, copied member by member (members and the copy
// constructor inferred).
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

	float x;
	float y;
	float z;
};

// One navmesh vertex: its location, 12 bytes.  src: PC_PDB_2019 0x1407428d0
struct BSNavmeshVertex {
	NiPoint3 Location;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1407428d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x1407428d0
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::
	ConstructItems<const BSNavmeshVertex&>(uint32_t, uint32_t, const BSNavmeshVertex&);
}   // namespace f4m_1407428d0

// @f4 0x1407429c0
namespace f4m_1407429c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1407429c0
void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::ConstructItems<const BSNavmeshWaypoint&>(
    unsigned aiStartIndex, unsigned aiCount, const BSNavmeshWaypoint& aP0)
{
    BSNavmeshWaypoint* next = static_cast<BSNavmeshWaypoint*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSNavmeshWaypoint(aP0);
}
}   // namespace f4m_1407429c0

// @f4 0x140742bf0
namespace f4m_140742bf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140742bf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140742bf0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown140742bf0Iterator {
public:
    explicit Unknown140742bf0Iterator(uint16_t* item) : item(item) {}
    uint16_t& operator*() const { return *item; }
    Unknown140742bf0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140742bf0Iterator& other) const { return item != other.item; }

    uint16_t* item;
};

class Unknown140742bf0Array;

bool FUN_140748b20(Unknown140742bf0Array* array, uint32_t size);

// A BSTArray of 16-bit values on the heap allocator.  src: PC_PDB_2019 0x140742bf0
class Unknown140742bf0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140742bf0Iterator begin()
    {
        uint16_t* first = nullptr;
        if (size) {
            first = static_cast<uint16_t*>(data);
        }
        return Unknown140742bf0Iterator(first);
    }
    Unknown140742bf0Iterator end()
    {
        uint16_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<uint16_t*>(data) + size;
        }
        return Unknown140742bf0Iterator(last);
    }

    uint16_t& operator[](uint32_t index) { return static_cast<uint16_t*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_140742bf0(Unknown140742bf0Array& arDestArray);
};

// src: PC_PDB_2019 0x140742bf0
bool Unknown140742bf0Array::FUN_140742bf0(Unknown140742bf0Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_140748b20(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown140742bf0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(uint16_t))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown140742bf0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(uint16_t));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) uint16_t(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140742bf0

// @f4 0x140742d80
namespace f4m_140742d80 {
struct Entry_140742d80
{
    uint16_t key;           // 0x00
    uint16_t value;         // 0x02
    uint32_t pad04;
    void* next;             // 0x08
};

struct HashMap_140742d80;

struct CopyKV_140742d80
{
    HashMap_140742d80* dst;
};

struct HashMap_140742d80
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;                  // 0x0c
    uint32_t freeList;                  // 0x10
    uint32_t freeCount;                 // 0x14
    uint64_t pad18;
    uint64_t pad20;
    Entry_140742d80* entries;           // 0x28

    void CopyTo(HashMap_140742d80& arRhs) const;
};

void FUN_140744200(const void* table, const CopyKV_140742d80* fn);
void FUN_140747940(const uint16_t& key, const uint16_t& value);

// src: PC_PDB_2019 0x140742d80
void HashMap_140742d80::CopyTo(HashMap_140742d80& arRhs) const
{
    if (this == &arRhs)
        return;
    if (arRhs.entries)
    {
        uint32_t n = arRhs.capacity;
        if (n)
        {
            Entry_140742d80* e = arRhs.entries;
            while (n--)
            {
                if (e->next)
                {
                    FUN_140747940(e->key, e->value);
                    e->next = 0;
                }
                ++e;
            }
        }
    }
    else
    {
        arRhs.capacity = 0;
    }
    arRhs.freeList = arRhs.capacity;
    arRhs.freeCount = arRhs.capacity;
    CopyKV_140742d80 fn = { &arRhs };
    FUN_140744200((const char*)this + 8, &fn);
}
}   // namespace f4m_140742d80

// @f4 0x140742e20
namespace f4m_140742e20 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void FUN_1400362b0(void* object, void* field);
extern void FUN_140744320(Inner* inner, Container** source);

void FUN_140742e20(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                FUN_1400362b0(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    FUN_140744320(&self->inner, &temp);
}
}   // namespace f4m_140742e20

// @f4 0x140742ec0
namespace f4m_140742ec0 {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void FUN_1400b3790(void* left, void* right);
void FUN_140744620(void* target, void* context);

void FUN_140742ec0(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                FUN_1400b3790(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    FUN_140744620(&holder->field08, &slot);
}
}   // namespace f4m_140742ec0

// @f4 0x140742f60
namespace f4m_140742f60 {
class NavmeshDoorRef
{
public:
    virtual ~NavmeshDoorRef();

    uint32_t uiRefCount;
};

struct NavmeshDoorRefPtr
{
    NavmeshDoorRefPtr& operator=(const NavmeshDoorRefPtr& arOther)
    {
        NavmeshDoorRef* pNew = arOther.pObject;
        NavmeshDoorRef* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pObject = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    NavmeshDoorRef* pObject;
};

struct BSNavmeshClosedDoorInfo
{
    NavmeshDoorRefPtr spDoor;
    uint16_t usTriangle;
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

// src: PC_PDB_2019 0x140742f60
template <>
template <>
bool BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshClosedDoorInfo)))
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
}   // namespace f4m_140742f60
