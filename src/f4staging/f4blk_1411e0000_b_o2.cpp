// src/f4staging/f4blk_1411e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x1411eb030
namespace f4m_1411eb030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (.?AUCheckNavmeshPathFilter@?A0xdc4416ee@@; in an anonymous namespace in the original)
struct CheckNavmeshPathFilter : public BSPathing::CheckLineOfSightFilter {
public:
    virtual ~CheckNavmeshPathFilter() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CheckNavmeshPathFilter's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CheckNavmeshPathFilter::ScalarDeletingDestructor(unsigned int flags)
{
    this->CheckNavmeshPathFilter::~CheckNavmeshPathFilter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1411eb030

// @f4 0x1411eb080
namespace f4m_1411eb080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411eb080(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1411eb080

// @f4 0x1411eb0e0
namespace f4m_1411eb0e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411e36f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411eb0e0(void* apArg1, int apArg2)
{
    FUN_1411e36f0(apArg1, apArg2);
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
}   // namespace f4m_1411eb0e0

// @f4 0x1411eb140
namespace f4m_1411eb140 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void FUN_140863bd0(void* apThis);
void FUN_1411e36f0(Object* apThis);

Object* FUN_1411eb140(Object* apThis, unsigned int auiFlags)
{
	FUN_140863bd0(&apThis->k80);
	FUN_1411e36f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411eb140

// @f4 0x1411eb1b0
namespace f4m_1411eb1b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct PathSearch
{
    uint8_t searchState[0x70];
    void* nodes;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct PathContext
{
    uint8_t contextState[0x20];
    void* reference;
    uint8_t pathState[0x18];
};

struct CombatPathBuilder
{
    uint8_t builderState[0x80];
};

struct CombatPathBuilderWithSearch : CombatPathBuilder
{
    PathContext context;
    PathSearch searches[2];

    CombatPathBuilderWithSearch* FUN_1411eb1b0(uint32_t flags);
};

void FUN_140863bd0(PathSearch* search);
void FUN_1424891c0(PathContext* context);
void FUN_1411e36f0(CombatPathBuilder* builder);

CombatPathBuilderWithSearch* CombatPathBuilderWithSearch::FUN_1411eb1b0(uint32_t flags)
{
    PathSearch* search = searches + 2;
    for (int remaining = 1; remaining >= 0; --remaining)
        FUN_140863bd0(--search);

    FUN_1424891c0(&context);
    FUN_1411e36f0(this);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411eb1b0

// @f4 0x1411eb260
namespace f4m_1411eb260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425540c0(void*, int);

void* FUN_1411eb260(void* apArg1, int apArg2)
{
    FUN_1425540c0(apArg1, apArg2);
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
}   // namespace f4m_1411eb260

// @f4 0x1411eb2c0
namespace f4m_1411eb2c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142520440(void*, int);

void* FUN_1411eb2c0(void* apArg1, int apArg2)
{
    FUN_142520440(apArg1, apArg2);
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
}   // namespace f4m_1411eb2c0

// @f4 0x1411eb340
namespace f4m_1411eb340 {
struct BSNavmeshInfo;
struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
    BSNavmeshTriHandle(const BSNavmeshTriHandle& other) : pNavMeshInfo(other.pNavMeshInfo), usTriangle(other.usTriangle) {}
};
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle& other) : BSNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    NiPoint3 Location;
    BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation& other) : BSNavmeshEdgeHandle(other), Location(other.Location) {}
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};
// src: PC_PDB_2019 0x1411eb340
template <>
unsigned int BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::Add(const BSNavmeshEdgeLocation& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSNavmeshEdgeLocation));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const BSNavmeshEdgeLocation&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace f4m_1411eb340

// @f4 0x1411eb3d0
namespace f4m_1411eb3d0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace f4m_1411eb3d0

// @f4 0x1411eb420
namespace f4m_1411eb420 {
class BSNavmeshInfo;

// A pathing door, reference counted at +8.  src: reasoned name
class BSPathingDoor {
public:
    virtual void v0();
    volatile long m_uRefCount;
};

// The intrusive smart pointer the engine passes by value.  src: reasoned name
template <class T>
class BSTSmartPointer {
public:
    T* m_pObject;

    BSTSmartPointer(const BSTSmartPointer& aRhs)
    {
        m_pObject = aRhs.m_pObject;
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uRefCount);
    }
};

// A point; the by-value copy is a float-wise member copy.  src: reasoned name
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& aRhs) : x(aRhs.x), y(aRhs.y), z(aRhs.z) {}
};

// The array's Add<...> instantiation.  src: traced callee
extern "C" unsigned int FUN_1411e82f0(void* nodes, const BSNavmeshInfo* apNavMeshInfo,
                                      NiPoint3 arLocation, BSTSmartPointer<BSPathingDoor> aspDoor);

// A computed path.  src: PC_PDB_2019 0x1411eb420
class BSPathingSolution {
public:
    // Appends one virtual node.  src: PC_PDB_2019 0x1411eb420
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo* apNavMeshInfo,
                                       const NiPoint3& arLocation,
                                       const BSTSmartPointer<BSPathingDoor>& aspDoor);

    uint8_t m_pad000[8];
    uint8_t m_nodes[0x80];   // VirtualPathingNodes at +0x08
};

unsigned int BSPathingSolution::AddVirtualPathingNode(const BSNavmeshInfo* apNavMeshInfo,
                                                     const NiPoint3& arLocation,
                                                     const BSTSmartPointer<BSPathingDoor>& aspDoor)
{
    return FUN_1411e82f0(&m_nodes, apNavMeshInfo, arLocation, aspDoor);
}
}   // namespace f4m_1411eb420

// @f4 0x1411eb470
namespace f4m_1411eb470 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1411ec800(void*);

void FUN_1411eb470(Object* apArg1)
{
    FUN_1411ec800(&apArg1->m8);
}
}   // namespace f4m_1411eb470

// @f4 0x1411eb480
namespace f4m_1411eb480 {
// src: reasoned layout from this function: the object (0xA0 bytes cleared from +8)
struct ClearedBlockOwner {
    void* unk00;            // 00
    uint8_t block[0xa0];    // 08
};

// src: the function's name is not known. Clears the 0xA0 bytes at +8.
void FUN_1411eb480(ClearedBlockOwner* owner)
{
    memset(owner->block, 0, 0xa0);
}
}   // namespace f4m_1411eb480

// @f4 0x1411eb4a0
namespace f4m_1411eb4a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1411eb4a0(bool enable);
};

void NiCamera::FUN_1411eb4a0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1411eb4a0

// @f4 0x1411eb4d0
namespace f4m_1411eb4d0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411eb4d0

// @f4 0x1411eb500
namespace f4m_1411eb500 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public: // members
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A reference-counted object deleted through its virtual destructor.
class ScrapArrayRefObject {
public: // members
    virtual ~ScrapArrayRefObject();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void FUN_1411eb500(RefObjectScrapArray* array, bool freeMemory)
{
    ScrapArrayRefObject** entry = static_cast<ScrapArrayRefObject**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                ScrapArrayRefObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            FUN_141b114b0(array);
        array->base.size = 0;
    }
}
}   // namespace f4m_1411eb500

// @f4 0x1411eb580
namespace f4m_1411eb580 {
void FUN_1424cae30(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_1411eb580(int64_t argument1,char argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        FUN_1424cae30((uint64_t)(value1));

        value1 = value1 + 0x48;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      FUN_141b114b0((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_1411eb580

// @f4 0x1411eb5f0
namespace f4m_1411eb5f0 {
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void FUN_1411e8a90(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void FUN_141b137e0(BlockPool* pool, PoolBlock* block);

void FUN_1411eb5f0(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    FUN_1411e8a90(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                FUN_141b137e0(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_1411eb5f0

// @f4 0x1411eb670
namespace f4m_1411eb670 {
// FUN_1411eb670: empties a block pool: FUN_1411e8a90 clears what hangs from its root; when asked to release, every block
// of its chain (linked at +0x540) is given back (FUN_141b137e0); the count goes to 0. The pool and its blocks are
// private stand-ins in own words.

struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    void FUN_1411eb670(bool release);
    void FUN_1411e8a90(PoolRoot* root, uint32_t* scratch, bool release);
    void FUN_141b137e0(PoolBlock* block);   // gives a block back

    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

void BlockPool::FUN_1411eb670(bool release)
{
    uint32_t scratch;
    FUN_1411e8a90(&root, &scratch, release);
    if (release)
    {
        PoolBlock* block = blocks;
        while (block)
        {
            PoolBlock* freed = block;
            block = block->next;
            FUN_141b137e0(freed);
        }
    }
    count = 0;
}
}   // namespace f4m_1411eb670

// @f4 0x1411eb700
namespace f4m_1411eb700 {
// src: PC_PDB_2019 0x1411eb700
// void CombatRayCastPath::ClearPath() (Game/AI/Combat/CombatPathBuilder.cpp): destroys the path nodes and frees the
// node list.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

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

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSPathingNode, 0x48 bytes; its destructor is out of line)
class BSPathingNode
{
public:
    ~BSPathingNode();

    char data[0x48];
};

// src: PC_PDB_2019 (CombatRayCastPath, reduced)
class CombatRayCastPath
{
public:
    void ClearPath();

    void* spRequest;                                           // 00
    char StartLocation[0x30];                                  // 08
    char EndLocation[0x30];                                    // 38
    uint32_t eResult;                                          // 68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;   // 70
};

void CombatRayCastPath::ClearPath()
{
    PathNodeArray.Clear(true);
}
}   // namespace f4m_1411eb700

// @f4 0x1411eb770
namespace f4m_1411eb770 {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;

template <class L, class E>
class AStarNode;

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMem) const;
};

template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x1411e8a90; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x1411eb770
template <>
void AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 22>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
}   // namespace f4m_1411eb770

// @f4 0x1411eb840
namespace f4m_1411eb840 {
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;

template <class L, class E>
class AStarNode;

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMem) const;
};

template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x140856210; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x1411eb840
template <>
void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
}   // namespace f4m_1411eb840

// @f4 0x1411eb920
namespace f4m_1411eb920 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::BSPathingNode  // src: modding community (Buffout 4 PDB)
    void FUN_1424cac60();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingNodeArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_1424cac60();
        }
        ++item;
    }
}
}   // namespace f4m_1411eb920

// @f4 0x1411eb970
namespace f4m_1411eb970 {
void FUN_141b137e0(void);

void FUN_1411eb970(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b137e0();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_1411eb970

// @f4 0x1411eb9d0
namespace f4m_1411eb9d0 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8); a local stand-in name, because this
// unit already declares NiRefObject without the count
class RefCountedObjectView {
public:
    virtual ~RefCountedObjectView();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        RefCountedObjectView* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    RefCountedObjectView* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void FUN_1411eb9d0(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::FUN_1411eb9d0(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_1411eb9d0

// @f4 0x1411eba20
namespace f4m_1411eba20 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void FUN_1424cae30();

    uint8_t bytes[72];
};
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424cae30();
        ++item;
    }
}
}   // namespace f4m_1411eba20

// @f4 0x1411eba60
namespace f4m_1411eba60 {
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;

template <class TNode, class TEdge>
class AStarNode;

class AStarSearchBase {
public:
    virtual ~AStarSearchBase();
};

template <class TNode, class TEdge, int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 key;
        AStarNode<TNode, TEdge>* value;
    };

    struct Node {
        MapEntry entries[84];
        Node* children[85];
        unsigned int count;
    };

    struct NodeMap {
        char pad[16];
        Node* root;
    };

    char pad_08[64];
    NodeMap AStarNodeMap;

protected:
    // src: PC_PDB_2019 0x1411eba60
    AStarNode<TNode, TEdge>* GetAStarNode(unsigned __int64 aiKey);
};

template <class TNode, class TEdge, int N>
AStarNode<TNode, TEdge>* AStarSearch<TNode, TEdge, N>::GetAStarNode(unsigned __int64 aiKey)
{
    Node* node = this->AStarNodeMap.root;
    if (!node) return nullptr;
    do {
        unsigned int count = node->count;
        unsigned int low = 0;
        unsigned int high = count;
        while (low < high) {
            unsigned int mid = (high + low) >> 1;
            if (aiKey <= node->entries[mid].key)
                high = mid;
            else
                low = mid + 1;
        }
        if (high < count && node->entries[high].key == aiKey)
            return node->entries[high].value;
        node = node->children[high];
    } while (node);
    return nullptr;
}

template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::GetAStarNode(unsigned __int64);
}   // namespace f4m_1411eba60

// @f4 0x1411ebad0
namespace f4m_1411ebad0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1411ebad0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1411ebad0

// @f4 0x1411ebae0
namespace f4m_1411ebae0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_1411ebae0(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace f4m_1411ebae0

// @f4 0x1411ebaf0
namespace f4m_1411ebaf0 {
// src: reasoned layout from this function: a 36-byte array element
struct IndexedEntry36 {
    uint8_t unk00[0x24];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntry36Array {
    IndexedEntry36* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry36* FUN_1411ebaf0(IndexedEntry36Array* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_1411ebaf0

// @f4 0x1411ebb00
namespace f4m_1411ebb00 {
// src: reasoned layout from this function: a 72-byte array element
struct IndexedEntry72 {
    uint8_t unk00[0x48];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntry72Array {
    IndexedEntry72* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry72* FUN_1411ebb00(IndexedEntry72Array* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_1411ebb00

// @f4 0x1411ebb10
namespace f4m_1411ebb10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1411ebb10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1411ebb10

// @f4 0x1411ebb20
namespace f4m_1411ebb20 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};



unsigned __int64 FUN_1411ebb20(Object* apThis, Arg1* apArg1)
{

	return (__int64)(apArg1->u0 - apThis->u8) >> 3;
}
}   // namespace f4m_1411ebb20

// @f4 0x1411ebb30
namespace f4m_1411ebb30 {
// src: reasoned layout from this function: a 24-byte array element
struct LastEntry24 {
    uint8_t unk00[0x18];
};

// src: reasoned layout from this function: an array (data at +8, count at +0x18)
struct LastEntry24Array {
    void* unk00;          // 00
    LastEntry24* data;    // 08
    uint64_t unk10;       // 10
    uint32_t count;       // 18
};

// src: the function's name is not known. Returns the address of the array's last element.
LastEntry24* FUN_1411ebb30(LastEntry24Array* array)
{
    return &array->data[array->count - 1];
}
}   // namespace f4m_1411ebb30

// @f4 0x1411ebb50
namespace f4m_1411ebb50 {
// src: reasoned layout from this function: a 32-byte array element
struct LastEntry32 {
    uint8_t unk00[0x20];
};

// src: reasoned layout from this function: an array (data at +8, count at +0x18)
struct LastEntry32Array {
    void* unk00;          // 00
    LastEntry32* data;    // 08
    uint64_t unk10;       // 10
    uint32_t count;       // 18
};

// src: the function's name is not known. Returns the address of the array's last element.
LastEntry32* FUN_1411ebb50(LastEntry32Array* array)
{
    return &array->data[array->count - 1];
}
}   // namespace f4m_1411ebb50

// @f4 0x1411ebb60
namespace f4m_1411ebb60 {
// A 72-byte element.
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct ElementArray {
    Element* elements;
    uint64_t unk08;
    uint32_t count;
};

// FUN_1411ebb60: returns the address of the last element.  src: reasoned name (placeholder kept)
Element* FUN_1411ebb60(ElementArray* array)
{
    return &array->elements[array->count - 1];
}
}   // namespace f4m_1411ebb60

// @f4 0x1411ebb80
namespace f4m_1411ebb80 {
void* FUN_1411ebb80(void* value)
{
    return value;
}
}   // namespace f4m_1411ebb80

// @f4 0x1411ebb90
namespace f4m_1411ebb90 {
void* FUN_1411ebb90(void* value)
{
    return value;
}
}   // namespace f4m_1411ebb90

// @f4 0x1411ebba0
namespace f4m_1411ebba0 {
__int64 FUN_1411ebba0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411ebba0

// @f4 0x1411ebbb0
namespace f4m_1411ebbb0 {
struct Self1411ebbb0 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - float accessor at offset 0x18
float FUN_1411ebbb0(Self1411ebbb0* self)
{
    return self->value;
}
}   // namespace f4m_1411ebbb0

// @f4 0x1411ebbc0
namespace f4m_1411ebbc0 {
// FUN_1411ebbc0: returns the 16-bit value at +0xB8.
// src: reasoned (name unknown)
struct Object_1411ebbc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint16_t value;  // B8

    uint16_t FUN_1411ebbc0();
};

uint16_t Object_1411ebbc0::FUN_1411ebbc0()
{
    return value;
}
}   // namespace f4m_1411ebbc0

// @f4 0x1411ebbd0
namespace f4m_1411ebbd0 {
void FUN_1409bba50();

void FUN_1411ebbd0(void)
{
    FUN_1409bba50();
    return;
}
}   // namespace f4m_1411ebbd0

// @f4 0x1411ebbe0
namespace f4m_1411ebbe0 {
// FUN_1411ebbe0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 40-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1411ebbe0 {
    void FUN_1411ebbe0(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1411ebbe0::FUN_1411ebbe0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 40);
}
}   // namespace f4m_1411ebbe0

// @f4 0x1411ebc20
namespace f4m_1411ebc20 {
// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name (BSTArray<T>::MoveItems for 8-byte items, one instance of the template). Moves count items
// within the array's block.
void FUN_1411ebc20(ScrapArrayParts* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->base.MoveItems(array->allocator.data, destIndex, srcIndex, count, 8);
}
}   // namespace f4m_1411ebc20

// @f4 0x1411ebc50
namespace f4m_1411ebc50 {
uint64_t FUN_1411e9e30(uint64_t, uint64_t);

void FUN_1411ebc50(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x328);
    if (value1 == 0) {
        return;
    }
    outputValue1 = arg2;
    FUN_1411e9e30(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_1411ebc50

// @f4 0x1411ebd10
namespace f4m_1411ebd10 {
extern "C" int64_t FUN_141b158f0();

struct BSPrecisionTimer
{
    int64_t accumulatedTicks;
    int64_t startTick;
    int64_t Remaining() const { return (startTick - FUN_141b158f0()) + accumulatedTicks; }
    int64_t Remaining2() const { return accumulatedTicks + (startTick - FUN_141b158f0()); }
};

class BSPathManager
{
public:
    float QUpdateTimeRemaining() const;

private:
    void* pImpl;
    BSPrecisionTimer UpdateTimer;
    uint8_t PerformanceTimer;
    bool bForceImmediate;
};


extern float DAT_143845854;
extern float DAT_142c48d68;

// src: PC_PDB_2019 0x1411ebd10
float BSPathManager::QUpdateTimeRemaining() const
{
    if (UpdateTimer.startTick)
    {
        const int64_t remaining = UpdateTimer.Remaining();
        return static_cast<float>(remaining) * DAT_143845854;
    }
    return DAT_142c48d68;
}
}   // namespace f4m_1411ebd10

// @f4 0x1411ebdb0
namespace f4m_1411ebdb0 {
extern "C" long long FUN_141b158f0();
extern "C" float DAT_143845854;

struct Self
{
    long long m_u0;
    long long m_u8;
};

float FUN_1411ebdb0(Self* self)
{
    return (float)(self->m_u8 + self->m_u0 - FUN_141b158f0()) * DAT_143845854;
}
}   // namespace f4m_1411ebdb0

// @f4 0x1411ebde0
namespace f4m_1411ebde0 {
class NiRefObject_1411ebde0
{
public:
    virtual void Destroy(uint32_t flags);   // 0x00 scalar deleting dtor

    volatile long refCount;      // 0x08
};

class PointerArray_1411ebde0
{
public:
    uint64_t pad00;
    NiRefObject_1411ebde0** data;   // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase base;              // 0x18

    void FUN_1411ebde0(uint32_t index, uint32_t n);
};

void PointerArray_1411ebde0::FUN_1411ebde0(uint32_t index, uint32_t n)
{
    if (n == base.size)
    {
        NiRefObject_1411ebde0** it = data;
        if (it)
        {
            if (base.size != 0)
            {
                uint64_t cnt = base.size;
                do
                {
                    NiRefObject_1411ebde0* object = *it;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        object->Destroy(1);
                    ++it;
                    --cnt;
                } while (cnt != 0);
            }
            base.size = 0;
        }
    }
    else
    {
        NiRefObject_1411ebde0** it = data + index;
        if (n != 0)
        {
            uint64_t cnt = n;
            do
            {
                NiRefObject_1411ebde0* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    object->Destroy(1);
                ++it;
                --cnt;
            } while (cnt != 0);
        }
        base.MoveItems(data, index, index + n, base.size - index - n, sizeof(NiRefObject_1411ebde0*));
        base.size -= n;
    }
}
}   // namespace f4m_1411ebde0

// @f4 0x1411ebed0
namespace f4m_1411ebed0 {
class BSNavmesh;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1411ebed0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_1411ebed0

// @f4 0x1411ebf40
namespace f4m_1411ebf40 {
void FUN_1411ebfb0(uint8_t *, uint32_t, uint32_t);

uint8_t * FUN_1411ebf40(uint8_t *self,uint8_t *a1,int64_t *a3)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*a3 - *(int64_t *)(self + 8)) >> 3;
    FUN_1411ebfb0(self,(uint32_t)w_v1.v,1);
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
        return a1;
    }
    *(uint64_t *)a1 = *(int64_t *)(self + 8) + (w_v1.v & 0xffffffff) * 8;
    return a1;
}
}   // namespace f4m_1411ebf40

// @f4 0x1411ebfb0
namespace f4m_1411ebfb0 {
struct BSIntrusiveRefCounted {
    long refCount;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;

};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> NavmeshPtr;

template<>
// src: PC_PDB_2019 0x1411ebfb0
void BSTArray<NavmeshPtr, BSScrapArrayAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    NavmeshPtr* item = static_cast<NavmeshPtr*>(pBuffer) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i) {
        BSNavmesh* object = item[i].ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    MoveItems(pBuffer, aiIndex, size - moved, moved, sizeof(NavmeshPtr));
    size -= aiHowMany;
}
}   // namespace f4m_1411ebfb0
