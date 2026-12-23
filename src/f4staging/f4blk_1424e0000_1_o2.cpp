// src/f4staging/f4blk_1424e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray_inst.h"
#include <new>

// @f4 0x1424e1230
namespace f4m_1424e1230 {
// Stand-ins for the refcounted object and its holders (Q5 flagged until include/ has them).
struct RefObj_1424e1230 {
    virtual void Slot0(int);

    void* unk08;            // +0x08
    void* unk10;            // +0x10
    void* unk18;            // +0x18
    void* unk20;            // +0x20
    void* unk28;            // +0x28
    long refc;              // +0x30
};

struct Inner_1424e1230 {
    void* f00;              // +0x00
    void* f08;              // +0x08
    void* f10;              // +0x10
    void* f18;              // +0x18
    void* f20;              // +0x20
    void* f28;              // +0x28
    void* f30;              // +0x30
    void* f38;              // +0x38
    void* f40;              // +0x40
};

struct Arg2_1424e1230 {
    Inner_1424e1230* f00;   // +0x00
    void* unk08;            // +0x08
    void* f10;              // +0x10
    void* unk18;            // +0x18
    void* unk20;            // +0x20
    uint32_t f28;           // +0x28
};

extern bool FUN_1424e01c0(RefObj_1424e1230*, void*);
extern void FUN_14074cd50(void*, void*);
extern void FUN_140154080(RefObj_1424e1230*, bool);

int FUN_1424e1230(void* p1, Arg2_1424e1230* a2, bool* out)
{
    *out = true;
    void* f = a2->f00->f40;
    if (f) {
        RefObj_1424e1230* o = (RefObj_1424e1230*)((char*)f - 0x28);
        if (o) {
            _InterlockedIncrement(&o->refc);
            if (a2->f28 == 0) {
                FUN_1424e01c0(o, a2->f10);
                FUN_14074cd50(a2->f00, a2->f10);
                FUN_140154080(o, true);
            } else {
                *out = false;
            }
            if (_InterlockedDecrement(&o->refc) == 0) {
                o->Slot0(true);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1424e1230

// @f4 0x1424e12f0
namespace f4m_1424e12f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1424e12f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1424e12f0

// @f4 0x1424e1370
namespace f4m_1424e1370 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1424e1370(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1424e1370

// @f4 0x1424e13f0
namespace f4m_1424e13f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1424e13f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1424e13f0

// @f4 0x1424e14c0
namespace f4m_1424e14c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1424e14c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1424e14c0

// @f4 0x1424e14e0
namespace f4m_1424e14e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1424e14e0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1424e14e0

// @f4 0x1424e1530
namespace f4m_1424e1530 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_1424e1530(const void* visitor, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_1424e1530

// @f4 0x1424e1580
namespace f4m_1424e1580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1424e1580(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1424e1580

// @f4 0x1424e1600
namespace f4m_1424e1600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1424e1600(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1424e1600

// @f4 0x1424e1650
namespace f4m_1424e1650 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void FUN_1400041b0(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_1400041b0(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool FUN_1424e1650(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_1424e1650

// @f4 0x1424e16d0
namespace f4m_1424e16d0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1424e16d0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1424e16d0

// @f4 0x1424e1730
namespace f4m_1424e1730 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1424e1730(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1424e1730

// @f4 0x1424e1770
namespace f4m_1424e1770 {
struct Array_1424e1770
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int FUN_1407632a0(void** item) throw();   // push back
    int FUN_1424e1770(void** item);
};

int Array_1424e1770::FUN_1424e1770(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = FUN_1407632a0(item);
    return result;
}
}   // namespace f4m_1424e1770

// @f4 0x1424e18e0
namespace f4m_1424e18e0 {
// One stored heap element.  src: reasoned name
struct HeapElement {
    void* m_pValue;
};

// A binary heap: the element storage starts at +8.  src: reasoned name
struct HeapStorage {
    uint8_t pad000[8];
    HeapElement* m_pData;       // 0x08
};

// Orders two elements; negative when the first sorts before the second.
// src: reasoned name
typedef int (*HeapCompareFn)(const void* left, const void* right);

// Moves the element at index down the heap until both children sort after it.
// src: reasoned name
void FUN_1424e18e0(HeapStorage* self, uint32_t index, uint32_t count, HeapCompareFn compare)
{
    HeapElement value = self->m_pData[index];
    uint32_t child = index * 2 + 1;

    if (child < count) {
        do {
            uint32_t right = child + 1;
            if (right < count && compare(&self->m_pData[child], &self->m_pData[right]) < 0)
                child = right;
            if (compare(&self->m_pData[child], &value) < 0)
                break;
            HeapElement* hole = self->m_pData + index;
            HeapElement* found = self->m_pData + child;
            *hole = *found;
            index = child;
            child = child * 2 + 1;
        } while (child < count);
    }

    self->m_pData[index] = value;
}
}   // namespace f4m_1424e18e0

// @f4 0x1424e19a0
namespace f4m_1424e19a0 {
// src: PC_PDB_2019 0x1424e19a0

class BSNavmesh;

struct BSFastNavmeshTriHandle {
	BSFastNavmeshTriHandle() {}
	BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
	BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
	{
		pNavMesh = other.pNavMesh;
		usTriangle = other.usTriangle;
		return *this;
	}

	BSNavmesh* pNavMesh;
	unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
	BSFastNavmeshEdgeHandle() {}
	BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
	BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
	{
		BSFastNavmeshTriHandle::operator=(other);
		iEdgeIndex = other.iEdgeIndex;
		return *this;
	}

	int iEdgeIndex;
};

// The array's element type is local to DynamicNavmesh::BuildThread::ConnectExternalPortals in the game.
struct ValidPortalLink {
	BSFastNavmeshEdgeHandle First;
	BSFastNavmeshEdgeHandle Second;
	float fScore;
};

struct ValidPortalLinkArray {
	void* allocator;
	ValidPortalLink* data;
};

void FUN_1424e19a0(ValidPortalLinkArray& array, unsigned int auiStart, unsigned int auiEnd, int (&compare)(const ValidPortalLink&, const ValidPortalLink&))
{
	ValidPortalLink value = array.data[auiStart];
	unsigned int hole = auiStart;
	unsigned int child = 2 * auiStart + 1;

	while (child < auiEnd) {
		if (child + 1 < auiEnd && compare(array.data[child], array.data[child + 1]) < 0)
			++child;
		if (compare(array.data[child], value) < 0)
			break;
		array.data[hole] = array.data[child];
		hole = child;
		child = 2 * child + 1;
	}
	array.data[hole] = value;
}
}   // namespace f4m_1424e19a0

// @f4 0x1424e1b20
namespace f4m_1424e1b20 {
struct NavmeshReplacementRecord
{
    void* owner;
    uint64_t field08;
    void* navMesh;
    uint64_t field18;
    uint64_t field20;
    uint32_t state;
    uint32_t field2c;
};

struct NavMeshRef
{
    void** vtable;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    volatile long refCount;
};

struct NavMeshPtr
{
    NavMeshRef* pPtr; // +0x0
};

void FUN_1424e01c0(NavMeshRef*, void*);
void FUN_14074cd50(void*, void*);
void FUN_140154080(NavMeshRef*, bool);
void FUN_1424e55a0(void*, uint32_t, uint32_t);
void FUN_141b10d10(void*, void*, int, int, int, int);

struct RemoveFunctor
{
    bool operator()(NavmeshReplacementRecord& rec) const
    {
        bool remove = true;
        void* raw = *(void**)((uint8_t*)rec.owner + 0x40);
        if (raw != 0)
        {
            NavMeshPtr nav = { (NavMeshRef*)((uint8_t*)raw - 0x28) };
            if (nav.pPtr != 0)
            {
                _InterlockedIncrement(&nav.pPtr->refCount);
                if (rec.state == 0)
                {
                    FUN_1424e01c0(nav.pPtr, rec.navMesh);
                    FUN_14074cd50(rec.owner, rec.navMesh);
                    FUN_140154080(nav.pPtr, true);
                }
                else
                {
                    remove = false;
                }
                if ((_InterlockedDecrement(&nav.pPtr->refCount)) == 0)
                    ((void (*)(NavMeshRef*, int))nav.pPtr->vtable[0])(nav.pPtr, 1);
            }
        }
        return remove;
    }
};

class NavmeshReplaceArray : public BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator>
{
public:
    struct It
    {
        NavmeshReplacementRecord* pCurrent; // +0x0

        It(const NavmeshReplaceArray& a, uint32_t i) { pCurrent = !a.size ? 0 : (NavmeshReplacementRecord*)a.data + i; }
        It(const It& o) : pCurrent(o.pCurrent) {}
        ~It() {}
        It& operator=(const It& r) { if (this != &r) pCurrent = r.pCurrent; return *this; }
        bool operator!=(const It& r) const { return pCurrent != r.pCurrent; }
        NavmeshReplacementRecord& operator*() const { return *pCurrent; }
    };

    void FUN_1424e1b20(const RemoveFunctor& aFunctor, bool abRemoveFast);
};

void NavmeshReplaceArray::FUN_1424e1b20(const RemoveFunctor& aFunctor, bool abRemoveFast)
{
    It curr(*this, 0);

    while (curr != It(*this, size) && true)
    {
        if (aFunctor(*curr))
        {
            if (abRemoveFast)
            {
                uint32_t moveCount = 1;
                uint32_t index = (uint32_t)(curr.pCurrent - (NavmeshReplacementRecord*)data);
                uint32_t tail = size - index - 1;
                if (tail < moveCount)
                    moveCount = tail;

                FUN_1424e55a0(this, index, 1);
                FUN_141b10d10((uint8_t*)this + 0x10, data, (int)index, (int)(size - moveCount), (int)moveCount, 0x30);
                --size;
                curr = It(*this, index);
            }
            else
            {
                uint32_t index = (uint32_t)(curr.pCurrent - (NavmeshReplacementRecord*)data);
                if (size == 1)
                {
                    if (data != 0)
                    {
                        FUN_1424e55a0(this, 0, 1);
                        size = 0;
                    }
                }
                else
                {
                    FUN_1424e55a0(this, index, 1);
                    FUN_141b10d10((uint8_t*)this + 0x10, data, (int)index, (int)(index + 1), (int)(size - index - 1), 0x30);
                    --size;
                }

                curr = It(*this, index);
            }
        }
        else
        {
            ++curr.pCurrent;
        }
    }
}
}   // namespace f4m_1424e1b20

// @f4 0x1424e1ff0
namespace f4m_1424e1ff0 {
class NavMesh {
    unsigned char formAndMeshBases[0x30];
    long refCount;
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            other.ptr->IncRefCount();
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> class BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void FUN_1424e2ec0(const BSTArray&) throw();
public:
    BSTArray(const BSTArray& other) { FUN_1424e2ec0(other); }
};

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            void* owner;
            NiPointer<NavMesh> original;
            NiPointer<NavMesh> replacement;
            BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator> related;
        };
    };
};
typedef DynamicNavmesh::BuildThread::NavmeshReplacementRecord Record;

template<> template<>
// src: PC_PDB_2019 0x1424e1ff0
void BSTArray<Record, BSTArrayHeapAllocator>::ConstructItems<const Record&>(
    unsigned aiStartIndex, unsigned aiCount, const Record& aP0)
{
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Record(aP0);
}
}   // namespace f4m_1424e1ff0
