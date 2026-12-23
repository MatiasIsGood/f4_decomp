// src/f4staging/f4blk_141cd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141cd10c0
namespace f4m_141cd10c0 {
// src: PC_PDB_2019 0x141cd10c0
//
// CullingJob::BatchCull::BatchProcessCuller
//
// Rebuilds the batch's camera frustum planes from the job context, copies them
// into the culler's plane array, optionally overwrites them from the batch's
// own frustum, then runs the culler over the batch.

class NiPlane {
public:
    NiPlane();
    float a, b, c, d;
};

class NiFrustum {
public:
    NiPlane planes[6];
};

class NiTransform {
public:
    uint8_t pad[0x70];
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& transform);
    NiPlane planes[6];       // 0x00
    uint32_t active;         // 0x60
    uint32_t active2;        // 0x64
};

class BSPreCulledObjects {
public:
    uint8_t pad[0xc4];
    uint32_t enabled;        // 0xc4
};

extern "C" bool FUN_142809e30();                        // BSPreCulledObjects::QEnabled
extern "C" void FUN_141ccbdd0(void* culler, bool full);  // BSCuller::ProcessVectorFrustum
extern "C" void FUN_141ccc190(void* culler, bool full);  // BSCuller::ProcessCompoundFrustum

class BSCuller {
public:
    NiPlane planes[6];                    // 0x00
    uint8_t pad60[0x3a00];
    BSPreCulledObjects* preCulledObjects; // 0x3a60
    uint32_t count;                       // 0x3a68
    uint8_t pad3a6c[3];
    uint8_t flag;                         // 0x3a6f
};

class CullingJob {
public:
    class BatchCull {
    public:
        static void BatchProcessCuller(void* apData);
    };
};

// The job context the batch reads its camera transform and frustum from.
struct CullerContext {
    uint8_t pad000[0x70];
    NiTransform transform;   // 0x70
    uint8_t pad0e0[0x160 - 0x70 - 0x70];
    NiFrustum frustum;       // 0x160
};

// The per-batch argument block handed to the job function.
struct BatchArg {
    uint8_t pad00[0x8];
    BSCuller* culler;        // 0x08
    uint8_t pad10[0x8];
    CullerContext* context;  // 0x18
    NiFrustum* frustums;     // 0x20
};

void CullingJob::BatchCull::BatchProcessCuller(void* apData)
{
    BatchArg* self = (BatchArg*)apData;
    const size_t count = 6;

    if (self->context)
    {
        NiFrustumPlanes kcamplanes;
        kcamplanes.active = 0x3f;
        kcamplanes.active2 = 0x3f;
        kcamplanes.Set(self->context->frustum, self->context->transform);

        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)kcamplanes.planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    if (self->frustums)
    {
        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)self->frustums->planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    BSCuller* culler = self->culler;
    if (culler->count > 0)
    {
        if (FUN_142809e30() && culler->flag == 0)
            return;

        if (culler->preCulledObjects && culler->preCulledObjects->enabled)
            return FUN_141ccc190(culler, false);

        FUN_141ccbdd0(culler, false);
    }
}
}   // namespace f4m_141cd10c0

// @f4 0x141cd11f0
namespace f4m_141cd11f0 {
class NiPlane {
public:
  NiPlane();
  float normal[3], constant;
};
class NiFrustum {
public:
  float left, right, top, bottom, nearPlane, farPlane;
  bool ortho;
};
class __declspec(align(16)) NiTransform {
public:
  float rotate[3][4], translate[3], scale;
};
class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
  void Set(const NiFrustum &, const NiTransform &);
};
class NiCamera {
public:
  char localAndParent[0x70];
  NiTransform worldTransform;
  char cameraData[0xb0];
  NiFrustum frustum;
};
class BSCompoundFrustum {
public:
  char frustumData[0xc4];
  unsigned planeCount;
};
struct GeometryFlags {
  unsigned char flags[4], state;
  GeometryFlags() {
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    state = 0;
  }
};
struct __declspec(align(16)) PlaneVector {
  float a[4];
};
class BSCuller {
public:
  PlaneVector kPlanes[6];
  __m128 fpSphereBounds[512];
  void *pObject[512];
  GeometryFlags pFlags[512];
  BSCompoundFrustum *pCompoundFrustum;
  unsigned uiSize;
  bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas,
      bIgnorePrecull;
  BSCuller()
      : pCompoundFrustum(0), uiSize(0), bBeginGroupingAlphas(false),
        bEndGroupingAlphas(false), bNoSortGroupedAlphas(false),
        bIgnorePrecull(false) {}
  void SetPlanes(const NiPlane *planes) {
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(kPlanes[i].a, _mm_loadu_ps(planes[i].normal));
  }
  void FUN_141ccc190(bool);
  void FUN_141ccbdd0(bool);
};
namespace BSPreCulledObjects {
bool QEnabled();
}
namespace CullingJob {
class BatchCull;
struct SubGroupAlloc {};
struct SubGroup;
} // namespace CullingJob
template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  Page *head, **next, *tail, *freePages;
  T *pEnd, *pBegin;
  unsigned size;
  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else
      pBegin = n->items;
    head->next = freePages;
    freePages = head;
    head = n;
  }
  void *FUN_141cd2fd0();
};
namespace CullingJob {
struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  BSCuller *pCurrent;
};
} // namespace CullingJob
class BSCullingGroup {
public:
  PlaneVector pCullingPlanes[6];
  char cullingArenas[0xf8];
  BSCompoundFrustum *pCompoundFrustum;

protected:
  friend class CullingJob::BatchCull;
  void ProcessNodeCuller(BSCuller &, CullingJob::SubGroup *);
};
namespace CullingJob {
class BatchCull {
  struct BatchParam {
    SubGroup *pSubGroup;
    BSCuller *pCuller;
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
  };
  static void BatchProcessNodeCuller(void *);
};

// src: PC_PDB_2019 0x141cd11f0
void BatchCull::BatchProcessNodeCuller(void *apData) {
  BatchParam *batch = static_cast<BatchParam *>(apData);
  if (batch->pCamera) {
    NiFrustumPlanes kcamplanes;
    kcamplanes.Set(batch->pCamera->frustum, batch->pCamera->worldTransform);
    batch->pCuller->SetPlanes(kcamplanes.m_akCullingPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  if (batch->pPlanes) {
    batch->pCuller->SetPlanes(batch->pPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  BSCuller *c = batch->pCuller;
  if (c->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || c->bIgnorePrecull)) {
    if (c->pCompoundFrustum && c->pCompoundFrustum->planeCount)
      c->FUN_141ccc190(false);
    else
      c->FUN_141ccbdd0(false);
  }
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> &arena =
      batch->pSubGroup->kCullers;
  for (; arena.size; --arena.size) {

    if (++arena.pBegin >= arena.head->items + 1)
      arena.PopPage();
  }
  while (arena.head)
    arena.PopPage();
  arena.next = &arena.head;
  arena.tail = 0;
  arena.pEnd = 0;
  arena.pBegin = 0;

  batch->pSubGroup->pCurrent =
      new (batch->pSubGroup->kCullers.FUN_141cd2fd0()) BSCuller;
  BSCullingGroup *group = batch->pGroup;
  BSCuller *cur = batch->pSubGroup->pCurrent;
  for (int i = 0; i < 6; ++i)
    _mm_store_ps(cur->kPlanes[i].a, _mm_load_ps(group->pCullingPlanes[i].a));
  batch->pSubGroup->pCurrent->pCompoundFrustum =
      batch->pGroup->pCompoundFrustum;
  batch->pGroup->ProcessNodeCuller(*batch->pCuller, batch->pSubGroup);
}
} // namespace CullingJob
}   // namespace f4m_141cd11f0

// @f4 0x141cd14e0
namespace f4m_141cd14e0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_141cd14e0() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_141cd14e0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd14e0

// @f4 0x141cd1550
namespace f4m_141cd1550 {
// A position in a block chain: the current pointer and the block it is in.
struct ChainPosition
{
    ChainPosition(char* current, void* block) : current(current), block(block) {}

    char* current;
    void* block;
};

// Owner of the chain: link to the next chain at 0x3a70.
struct ChainOwner
{
    uint8_t unk0000[0x3a70];
    char* next;  // 0x3a70
};

// Reader over a block chain.
struct ChainReader
{
    void* block;
    void* unk08;
    ChainOwner* owner;  // 0x10
    void* unk18;
    char* start;        // 0x20
    char* end;          // 0x28

    // The start pointer, moved on to the next chain when it has run past this one.
    char* ResolvedStart() const
    {
        char* current = start;
        if (owner && current >= reinterpret_cast<char*>(&owner->next) && owner->next)
            current = owner->next;
        return current;
    }

    ChainPosition FUN_141cd1550() const;
};

// Returns the reader's current position.
ChainPosition ChainReader::FUN_141cd1550() const
{
    return end == start ? ChainPosition(ResolvedStart(), 0) : ChainPosition(block ? end : 0, block);
}
}   // namespace f4m_141cd1550

// @f4 0x141cd15c0
namespace f4m_141cd15c0 {
struct Entry;
struct EntryBlock;

struct EntryCursor
{
    Entry* entry;
    EntryBlock* block;
    EntryCursor(Entry* position, EntryBlock* owner) : entry(position), block(owner) {}
};

struct EntryRange
{
    EntryBlock* block;
    EntryBlock* lastBlock;
    const unsigned char* storage;
    const unsigned char* storageEnd;
    Entry* first;
    Entry* last;

    Entry* EmptyPosition() const
    {
        Entry* position = first;
        if (storage)
        {
            Entry* const* next = reinterpret_cast<Entry* const*>(storage + 0x3a70);
            if (reinterpret_cast<uintptr_t>(position) >= reinterpret_cast<uintptr_t>(next))
            {
                Entry* successor = *next;
                if (successor)
                    position = successor;
            }
        }
        return position;
    }

    EntryCursor FUN_141cd15c0() const;
};

EntryCursor EntryRange::FUN_141cd15c0() const
{
    return last == first
        ? EntryCursor(EmptyPosition(), 0)
        : EntryCursor(block ? last : 0, block);
}
}   // namespace f4m_141cd15c0

// @f4 0x141cd1640
namespace f4m_141cd1640 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141cd1640
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_141cd1640

// @f4 0x141cd16c0
namespace f4m_141cd16c0 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CullingJob_BatchCull_CullParamArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cd16c0

// @f4 0x141cd1710
namespace f4m_141cd1710 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class ScrapHeap
{
public:
    unsigned char state[0x90];
    void Deallocate(void* apMem);
};

struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

template <class T>
struct BSAutoLock
{
    T* pLock;
    BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    void Release()
    {
        if (pLock)
            pLock->Unlock();
    }
};

class BSCuller
{
public:
    unsigned char data[0x3a70];
};

namespace CullingJob
{
    class SubGroupScrapHeap
    {
    public:
        virtual ~SubGroupScrapHeap();

        ScrapHeap kHeap;               // 08
        BSNonReentrantSpinLock kLock;  // 98 (shared between culling threads)

        void Deallocate(void* apMem)
        {
            BSAutoLock<BSNonReentrantSpinLock> lock(kLock);
            kHeap.Deallocate(apMem);
            lock.Release();
        }
    };

    // Allocator policy of the culling arenas: pages come from the SubGroupScrapHeap singleton.
    struct SubGroupAlloc
    {
    };
}

extern CullingJob::SubGroupScrapHeap* DAT_146098e38;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T items[N];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void FreeHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(pNext);
        }
        if (abFreeMemory) {
            DAT_146098e38->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void PopFront(bool abFreeMemory)
    {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= reinterpret_cast<char*>(pHead->items + N))
            FreeHeadPage(abFreeMemory);
        --Size;
    }

    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x141cd1710
template <>
void BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Clear(bool abFreeMemory)
{
    while (Size)
        PopFront(abFreeMemory);
    while (pHead)
        FreeHeadPage(abFreeMemory);
    ppTail = &pHead;
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    if (abFreeMemory) {
        while (pAvail) {
            Page* pNext = pAvail->pNext;
            DAT_146098e38->Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace f4m_141cd1710

// @f4 0x141cd1920
namespace f4m_141cd1920 {
extern "C" void FUN_141cd2ec0(void* self);

// A 0x3a70-byte block header; the fields below are the ones this unit touches.
struct Block {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void FUN_141cd1920(Block* self) {
    uint64_t base = self->unk00;
    self->unk28 += 0x3a70;
    uint64_t limit = base + 0x3a70;
    if (self->unk28 >= limit) {
        FUN_141cd2ec0(self);
    }
    --self->unk30;
}
}   // namespace f4m_141cd1920

// @f4 0x141cd1a20
namespace f4m_141cd1a20 {
extern void* DAT_146098e28;
extern unsigned char DAT_146098e40[];
extern unsigned char DAT_146098e48[];
extern uint32_t DAT_146098ed8;

uint32_t FUN_140d0c4f0();
void FUN_141b13df0(void*, uint32_t, uint32_t);

void* FUN_141cd1a20()
{
    DAT_146098e28 = DAT_146098e40;
    FUN_141b13df0(DAT_146098e48, FUN_140d0c4f0(), 0x40000);
    DAT_146098ed8 = 0;
    return DAT_146098e40;
}
}   // namespace f4m_141cd1a20

// @f4 0x141cd1a60
namespace f4m_141cd1a60 {
extern void* DAT_146098e38;
extern unsigned char DAT_146098f30[];
extern unsigned char DAT_146098f38[];
extern uint32_t DAT_146098fc8;

uint32_t FUN_140d0c4f0();
void FUN_141b13df0(void*, uint32_t, uint32_t);

void* FUN_141cd1a60()
{
    DAT_146098e38 = DAT_146098f30;
    FUN_141b13df0(DAT_146098f38, FUN_140d0c4f0(), 0x10000);
    DAT_146098fc8 = 0;
    return DAT_146098f30;
}
}   // namespace f4m_141cd1a60

// @f4 0x141cd1aa0
namespace f4m_141cd1aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141cd1aa0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141cd1aa0

// @f4 0x141cd1ae0
namespace f4m_141cd1ae0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void FUN_141b14580(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void Execute(void* value);
};

void Processor::Execute(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_141b14580(&state, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_141cd1ae0

// @f4 0x141cd1b70
namespace f4m_141cd1b70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void FUN_141b14580(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void FUN_141cd1b70(void* value);
};

void Processor::FUN_141cd1b70(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_141b14580(&state, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_141cd1b70

// @f4 0x141cd1c10
namespace f4m_141cd1c10 {
extern "C" void FUN_141b13f30(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e28;
}

extern "C" void FUN_141cd1c10(void* self)
{
    
    
    
    
    
    FUN_141b13f30((uint8_t*)self + 8);
    DAT_146098e28 = 0;
}
}   // namespace f4m_141cd1c10

// @f4 0x141cd1c30
namespace f4m_141cd1c30 {
extern "C" void FUN_141b13f30(void* arg1);

extern "C" {
    extern uint64_t DAT_146098e38;
}

extern "C" void FUN_141cd1c30(void* self)
{
    
    
    
    
    
    FUN_141b13f30((uint8_t*)self + 8);
    DAT_146098e38 = 0;
}
}   // namespace f4m_141cd1c30

// @f4 0x141cd1c60
namespace f4m_141cd1c60 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A 104-byte element that holds one counted object.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<NiRefObject> object;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// The storage of an array of the elements.
struct ItemArray {
    void FUN_141cd1c60(uint32_t index, uint32_t count);

    Item* data;
};

// Ends count elements starting at an index, dropping the objects they hold.
void ItemArray::FUN_141cd1c60(uint32_t index, uint32_t count)
{
    Item* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~Item();
        ++item;
    }
}
}   // namespace f4m_141cd1c60
