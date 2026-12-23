// src/f4staging/f4blk_141cb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141cb8040
namespace f4m_141cb8040 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_141cb8040(void* dest, uint32_t destIndex, const void* src, uint32_t srcIndex, uint32_t count)
{
    if (count != 0) {
        memcpy_s(static_cast<uint8_t*>(dest) + (static_cast<uint64_t>(destIndex) << 7),
                 count << 7,
                 static_cast<const uint8_t*>(src) + (static_cast<uint64_t>(srcIndex) << 7),
                 count << 7);
    }
}
}   // namespace f4m_141cb8040

// @f4 0x141cb8090
namespace f4m_141cb8090 {
uint64_t FUN_141b59dd0(uint64_t, uint64_t);

uint64_t FUN_141cb8090(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b59dd0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141cb8090

// @f4 0x141cb80c0
namespace f4m_141cb80c0 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x984];
	unsigned __int64 u990;
	unsigned __int64 u998;
	char pad9a0[0x65c];
	unsigned int uffc;
};

unsigned char FUN_141b59dd0(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141cb80c0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = FUN_141b59dd0(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->p8, 0x1000);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	unsigned int v3 = apArg1->u8;
	v1->u8 = v3;
	}
	v1->u990 = v2;
	v1->u998 = auiArg2;
	v1->uffc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_141cb80c0

// @f4 0x141cb8160
namespace f4m_141cb8160 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_141cb8160 {
    void* slots[64];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_141cb8160(RingQueue_141cb8160* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_141cb8160

// @f4 0x141cb8210
namespace f4m_141cb8210 {
struct LockFreeQueue_141cb8210 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_141cb8210();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_141cb8210::FUN_141cb8210() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141cb8210

// @f4 0x141cb82d0
namespace f4m_141cb82d0 {
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  unsigned uiWriterThread;
  volatile unsigned uiLockCount;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream() throw();
  unsigned uiTotalSize;
  long uiFlags;
  void DecRef() throw() {
    long current = uiFlags;
    long expected, updated;
    do {
      expected = current;
      updated = current - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, updated, expected);
    } while (current != expected);
    if ((updated & 0xfffff000) == 0)
      delete this;
  }
};
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
}

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  ~BSTSmartPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
};

template <class T> struct BSTArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  static __forceinline void DestructItems(T *apItems, unsigned auiCount) throw() {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  __forceinline void clear() throw() {
    if (data) {
      DestructItems(data, size);
      size = 0;
    }
  }
};

extern unsigned int DAT_143845978[];
class BSTSmallIndexScatterTableUtil {
public:
  static void InitializeToUnoccupied(unsigned int *apTableA, unsigned int auiSize) throw();
};
struct BSTSmallIndexScatterTable {
  void *pAccess;
  unsigned int *pTableA;
  unsigned int uiSize;
  unsigned int uiMask;
  unsigned int uiAvail;
  unsigned int uiLastFree;
  void Clear() throw() {
    if (pTableA != DAT_143845978) {
      BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTableA, uiSize);
      uiAvail = uiSize;
      uiLastFree = uiSize - 1;
    }
  }
};

struct PageRef {
  void *pPage;
  void *pID;
  PageRef() : pPage(0), pID(0) {}
  void Release() { pID = 0; }
};
struct Cursor {
  PageRef LevelA[16];
  unsigned PosA[16];
  unsigned uiDepth;
  ~Cursor() {
    if (uiDepth) {
      unsigned i = uiDepth - 1;
      do {
        LevelA[i].Release();
        PosA[i] = 0;
      } while (i-- != 0);
    }
  }
};
struct NOOPFunctor {};
struct BPTree {
  void *pPager;
  PageRef Root;
  unsigned uiCount, uiHeight;
};
extern void FUN_141cb0790(BPTree *self, Cursor &arCursor, NOOPFunctor &arFunctor) throw();

namespace BSTextureStreamer {
class Pager;
}
namespace BSGraphics {
struct TextureHeader;
}
namespace BSTextureIndex {
template <class P, class H> class Index {
public:
  BSTSmallIndexScatterTable NameTable;
  BSTArray<BSTSmartPointer<BSResource::Stream> > DataFileA;
  BSResource::ID DataFileNameIDA[256];
  BPTree Tr;
  BSReadWriteLock RWLock;
  void OnClearRegistry();
};
}

// src: PC_PDB_2019 0x141cb82d0
template <>
void BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::OnClearRegistry() {
  BSAutoWriteLock lock(&RWLock);
  {
    Cursor cursor = { {}, {}, 0 };
    NOOPFunctor functor;
    FUN_141cb0790(&Tr, cursor, functor);
  }
  DataFileA.clear();
  NameTable.Clear();
}
}   // namespace f4m_141cb82d0

// @f4 0x141cb8480
namespace f4m_141cb8480 {
extern "C" void* DAT_1458d0800;
extern "C" void FUN_141cb0aa0(void* a, void* b, void* c, uint32_t d);
extern "C" void FUN_141cb4a90(void* a, void* b, void* c, uint32_t d);

extern "C" void FUN_141cb8480(void* rcx, void* rdx, void* r8, uint32_t r9)
{
    void* p = DAT_1458d0800;
    if (r9 == 0) {
        void* local_r8 = r8;
        FUN_141cb0aa0(p, rdx, &local_r8, r9);
        return;
    }
    FUN_141cb4a90(p, rdx, r8, r9);
}
}   // namespace f4m_141cb8480

// @f4 0x141cb84d0
namespace f4m_141cb84d0 {
struct ResourceRepository;
struct CriticalSection;
struct PendingResources;

void FUN_141b109b0(CriticalSection* lock);
void FUN_141b10c00(CriticalSection* lock);
void FUN_141cb82d0(PendingResources* resources);

struct ResourceLockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
        {
            FUN_141b10c00(lock);
        }
    }
};

int FUN_141cb84d0(ResourceRepository* repository)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(repository);
    const size_t lockOffset = 0x98d50;
    const size_t pendingResourcesOffset = 0x98d60;
    ResourceLockScope scope;
    scope.Enter(reinterpret_cast<CriticalSection*>(base + lockOffset));
    FUN_141cb82d0(reinterpret_cast<PendingResources*>(base + pendingResourcesOffset));
    scope.Leave();
    return 0;
}
}   // namespace f4m_141cb84d0

// @f4 0x141cb8520
namespace f4m_141cb8520 {
struct ResourceKey
{
    uint32_t directory;
    uint32_t type;
    uint32_t name;
};

struct ResourceEvent
{
    void* source;
    const ResourceKey* key;
};

struct ResourceLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

struct ResourceTable
{
    uint8_t tableState[0x20];
    void* entries;
};

extern uint32_t DAT_145fff12c;
extern uint32_t DAT_145fff13c;
extern uint32_t DAT_145fff14c;

void FUN_141b109b0(ResourceLock* lock);
void FUN_141b10c00(ResourceLock* lock);
void FUN_141cba020(ResourceTable* table, const ResourceKey* key, const ResourceKey* value);

struct LockScope
{
    ResourceLock* lock;

    void Enter(ResourceLock* target)
    {
        lock = target;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
};

struct ResourceEventSink
{
    uint8_t cacheStorage[0x98d60];
    ResourceLock resourceLock;
    uint8_t synchronizedState[0xc70];
    ResourceTable resourceTable;

    uint32_t FUN_141cb8520(const ResourceEvent& event);
};

uint32_t ResourceEventSink::FUN_141cb8520(const ResourceEvent& event)
{
    uint32_t type = event.key->type;
    if (type == DAT_145fff12c || type == DAT_145fff13c || type == DAT_145fff14c)
    {
        LockScope scope;
        scope.Enter(&resourceLock);
        const ResourceKey* key = event.key;
        FUN_141cba020(&resourceTable, key, key);
        scope.Leave();
    }
    return 0;
}
}   // namespace f4m_141cb8520

// @f4 0x141cb8ff0
namespace f4m_141cb8ff0 {
struct Flags
{
    uint8_t pad[0x18];
    uint32_t flags;             // 0x18
};

struct Node
{
    uint8_t pad0[0xb0];
    Node* next;                 // 0xb0
    uint8_t pad1[0xc8 - 0xb8];
    Flags* data;                // 0xc8
};

struct List
{
    virtual void v0();
    virtual void v1();
    virtual void Finish();      // 0x10
    Node* head;                 // 0x8
    Node** tail;                // 0x10
};

struct Processor;

void FUN_141cb9070(Processor* self, Node** node);

static void ProcessAll(Processor* self, List* list)
{
    Node* node = list->head;
    list->tail = &list->head;
    list->head = 0;
    while (node)
    {
        Node* next = node->next;
        node->data->flags &= ~0x10u;
        FUN_141cb9070(self, &node);
        node = next;
    }
}

void FUN_141cb8ff0(Processor* self, List* list)
{
    ProcessAll(self, list);
    list->Finish();
}
}   // namespace f4m_141cb8ff0
