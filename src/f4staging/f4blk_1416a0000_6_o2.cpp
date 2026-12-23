// src/f4staging/f4blk_1416a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"

// @f4 0x1416a6060
namespace f4m_1416a6060 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hknpCharacterStateManager : public hkReferencedObject
{
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    ~hknpCharacterContext() throw();

    int m_characterType;
    hknpCharacterStateManager* m_stateManager;
};

// src: RTTI (hknpCharacterContext vtable); releases the state manager reference, as in the Havok character context
hknpCharacterContext::~hknpCharacterContext() throw()
{
    m_stateManager->removeReference();
}
}   // namespace f4m_1416a6060

// @f4 0x1416a60d0
namespace f4m_1416a60d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int FUN_1416a60d0(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_1416a60d0

// @f4 0x1416a60e0
namespace f4m_1416a60e0 {
extern "C" void* FUN_141721160(void* self, uint32_t index);

struct Cls_1416a60e0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[0x2c];
    uint32_t unk50;
};

extern "C" void FUN_1416a60e0(Cls_1416a60e0* self, uint32_t a, void* b, void* c)
{
    uint32_t edi = self->unk20;
    void* rax = FUN_141721160(self->unk18, edi);
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Cls_1416a60e0*, uint32_t, void*, void*)>(vtbl[8])(rax, self, a, b, c);
    self->unk20 = a;
    self->unk50 = 0;
    void* rax2 = FUN_141721160(self->unk18, a);
    void** vtbl2 = *reinterpret_cast<void***>(rax2);
    reinterpret_cast<void(*)(void*, Cls_1416a60e0*, uint32_t, void*, void*)>(vtbl2[7])(rax2, self, edi, b, c);
}
}   // namespace f4m_1416a60e0

// @f4 0x1416a6440
namespace f4m_1416a6440 {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long index);

struct Object
{
    uint64_t field00;
    uint16_t field08;
    uint16_t index;
};

class Handler
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void *Process(Object *object, uint32_t index);
};

extern uint32_t DAT_145b02960;

void *FUN_1416a6440(Object *object, uint64_t fallback)
{
    uint64_t index = object->index == 0xffff ? fallback : object->index;
    void *context = TlsGetValue(DAT_145b02960);
    Handler *handler = *reinterpret_cast<Handler **>(static_cast<char *>(context) + 0x58);
    return handler->Process(object, static_cast<uint32_t>(index));
}
}   // namespace f4m_1416a6440

// @f4 0x1416a64a0
namespace f4m_1416a64a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416a6060(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1416a64a0(hkObj* self, uint32_t flags) {
    FUN_1416a6060(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416a64a0

// @f4 0x1416a65b0
namespace f4m_1416a65b0 {
// src: RTTI / symbols in the executable
extern "C" bool FUN_141b10f40(void* self, const void* functor, uint32_t a, uint32_t b, uint32_t c);
extern uint8_t DAT_142dc0840[];
extern uint8_t DAT_142dc0870[];
extern uint8_t DAT_142c4a948[];
extern void*   DAT_1459db6a8;
extern uint8_t DAT_145b02f80[];
extern uint8_t DAT_145b02f70[];
extern uint32_t DAT_14382be34;
extern uint32_t DAT_145b02f78;

struct Functor
{
    void* vptr;
    void* data;
};
struct Mgr
{
    void* vptr;
    char  pad[0x40];
};

Mgr* FUN_1416a65b0(Mgr* self)
{
    self->vptr = (void*)DAT_142dc0840;
    char* p = (char*)self + 8;
    if (p)
        DAT_1459db6a8 = p - 8;
    else
        DAT_1459db6a8 = 0;
    self->vptr = (void*)DAT_142dc0870;
    Functor f;
    f.vptr = (void*)DAT_142c4a948;
    f.data = (void*)DAT_145b02f70;
    FUN_141b10f40((void*)DAT_145b02f80, &f, DAT_145b02f78, DAT_14382be34, 0x28);
    return self;
}
}   // namespace f4m_1416a65b0

// @f4 0x1416a6660
namespace f4m_1416a6660 {
// The global array block and its element count.  src: reasoned names
extern "C" uint8_t DAT_145b02f70[];
extern "C" uint32_t DAT_145b02f80;

// The other singletons cleared by the teardown.  src: reasoned names
extern "C" void* DAT_1459db6a8;
extern "C" uint64_t DAT_145b06900;

// Destroys one array element.  src: traced callee
extern "C" void FUN_1416aa1b0(void* element);

// Tears down the second singleton.  src: traced callee
extern "C" void FUN_1416a8190();

// One array element.  src: reasoned name
struct Element {
    uint8_t data[0x28];
};

// Destroys the element array, frees its block and clears the global singletons.
// src: reasoned name
void FUN_1416a6660()
{
    void* data = *(void**)DAT_145b02f70;
    if (data != NULL) {
        uint32_t count = DAT_145b02f80;
        if (count != 0) {
            Element* element = (Element*)data;
            uint64_t remaining = count;
            do {
                FUN_1416aa1b0(element);
                element = (Element*)((char*)element + sizeof(Element));
            } while (--remaining != 0);
        }
        ((BSTArrayHeapAllocator*)DAT_145b02f70)->Deallocate();
        DAT_145b02f80 = 0;
    }

    FUN_1416a8190();

    DAT_145b06900 = 0;
    if (DAT_1459db6a8 != NULL) {
        ((void (*)(void*, int32_t))(*(void***)DAT_1459db6a8)[0])(
            DAT_1459db6a8, 0);
        DAT_1459db6a8 = NULL;
    }
}
}   // namespace f4m_1416a6660

// @f4 0x1416a66f0
namespace f4m_1416a66f0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &aRhs) throw();
};
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
}
struct IdleEntryQueue {
  char pad[0x18];
};
extern void FUN_140005280(IdleEntryQueue *self, BSResource::EntryBase *apEntry) throw();
struct IdleEntryDB {
  char pad[0x22700];
  struct {
    IdleEntryQueue Buckets[32];
    volatile unsigned int uiStep;
    void Push(BSResource::EntryBase *apEntry, unsigned int auiStepDelay) throw() {
      auiStepDelay += uiStep;
      auiStepDelay &= 31;
      FUN_140005280(&Buckets[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
};
extern IdleEntryDB *DAT_1438ccfd0;
struct IdleHandle {
  BSResource::EntryBase *pEntry;
  IdleHandle() throw() : pEntry(0) {}
  IdleHandle(IdleHandle &arRhs) throw() : pEntry(arRhs.Release()) {}
  BSResource::EntryBase *Release() throw() {
    BSResource::EntryBase *entry = pEntry;
    pEntry = 0;
    return entry;
  }
  ~IdleHandle() throw() {
    if (pEntry) {
      BSResource::EntryBase *entry = pEntry;
      IdleEntryDB *db = DAT_1438ccfd0;
      if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->ReleaseQueueData.Push(entry, 31);
    }
  }
};
extern bool FUN_1416a8310(const BSFixedString &arAnimationFilename,
                          IdleHandle &arHandle) throw();
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
};
class BShkbAnimationGraph {
public:
  void *vtbl;
  volatile long refCount;
};
class BSAnimationGraphManager {
public:
  void *vtbl;
  volatile long refCount;
};
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  IdleHandle Handle;
  BSTSmartPointer<BShkbAnimationGraph> spAnimGraph;
  BSTSmartPointer<BSAnimationGraphManager> spManager;
  LoadingIdleAnimData(const BSFixedString &arEventName,
                      const BSFixedString &arAnimationFilename,
                      IdleHandle &arHandle,
                      const BSTSmartPointer<BShkbAnimationGraph> &aspGraph,
                      const BSTSmartPointer<BSAnimationGraphManager> &aspManager) throw()
      : EventName(arEventName), AnimationFilename(arAnimationFilename),
        Handle(arHandle), spAnimGraph(aspGraph), spManager(aspManager) {}
};
struct LoadingIdleArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};
struct IdleArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
extern unsigned int FUN_141b10d80(BSTArrayBase *self, IdleArrayFunctor *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize) throw();
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern BSReadWriteLock DAT_145b02f50;
extern LoadingIdleArray DAT_145b02f58;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
class AnimationFileManagerSingleton {
public:
  bool RequestIdles(const BSFixedString &arEventName,
                    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
                    const BSFixedString &arAnimationFilename,
                    const BSTSmartPointer<BSAnimationGraphManager> &aspManager);
};
// src: PC_PDB_2019 0x1416a66f0
bool AnimationFileManagerSingleton::RequestIdles(
    const BSFixedString &arEventName,
    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
    const BSFixedString &arAnimationFilename,
    const BSTSmartPointer<BSAnimationGraphManager> &aspManager) {
  bool result = false;
  IdleHandle tempHandle;
  if (FUN_1416a8310(arAnimationFilename, tempHandle)) {
    {
    MemoryContext context(0x73);
    DAT_145b02f50.LockForWrite();
    IdleArrayFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_145b02f58.allocator;
    unsigned int index = FUN_141b10d80(&DAT_145b02f58.base, &functor,
        DAT_145b02f58.allocator.capacity, sizeof(LoadingIdleAnimData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (static_cast<LoadingIdleAnimData *>(DAT_145b02f58.allocator.data) +
           index) LoadingIdleAnimData(arEventName, arAnimationFilename,
                                      tempHandle, aspAnimationGraph, aspManager);
    DAT_145b02f50.UnlockWrite();
    }
    result = true;
  }
  return result;
}
}   // namespace f4m_1416a66f0

// @f4 0x1416a6890
namespace f4m_1416a6890 {
struct SmartPointer {
    void* p;
};

struct LoadingIdleAnimData {
    uint8_t pad0[0x20];
    void* pManager;
};

extern unsigned char DAT_145b02f50[];
extern unsigned char DAT_145b02f58[];
extern LoadingIdleAnimData* DAT_145b02f70;
extern uint32_t DAT_145b02f80;

void FUN_1416a9990(void*, void**);
void FUN_1416aacd0(void*, const SmartPointer*);
void FUN_1416aa1b0(void*);
void FUN_141b109b0(void*);
void FUN_141b10d10(void*, void*, int, int, int, int);
void FUN_141b10c00(void*);

struct AnimationFileManagerSingleton {
    uint8_t pad0[0x10];
    void CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC);
};

void AnimationFileManagerSingleton::CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC)
{
    if (aspManagerC.p != 0)
    {
        void* pData;
        FUN_1416a9990(aspManagerC.p, &pData);
    }

    FUN_141b109b0(DAT_145b02f50);
    FUN_1416aacd0(DAT_145b02f58, &aspManagerC);

    uint32_t count = DAT_145b02f80;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0)
    {
        void** field = (void**)((uint8_t*)DAT_145b02f70 + 0x20);
        do
        {
            if (found != 0xFFFFFFFF)
                break;
            if (*field == aspManagerC.p)
                found = i;
            ++i;
            field = (void**)((uint8_t*)field + 0x28);
        } while (i < count);
    }

    if (found != 0xFFFFFFFF)
    {
        uint32_t remaining = count - found;
        uint32_t removeCount = 1;
        LoadingIdleAnimData* item = (LoadingIdleAnimData*)DAT_145b02f70 + found;
        --remaining;
        if (remaining < removeCount)
            removeCount = remaining;
        else
            removeCount = removeCount;
        FUN_1416aa1b0(item);
        FUN_141b10d10(&DAT_145b02f80, DAT_145b02f70, (int)found,
                      (int)(DAT_145b02f80 - removeCount), (int)removeCount, 0x28);
        --DAT_145b02f80;
    }

    FUN_141b10c00(DAT_145b02f50);
}
}   // namespace f4m_1416a6890

// @f4 0x1416a6980
namespace f4m_1416a6980 {
uint64_t FUN_1416a96d0(uint64_t, uint64_t);

uint32_t FUN_1416a6980(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    uint64_t outputValue2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    outputValue1 = 0;
    FUN_1416a96d0(arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value4 = outputValue1;
    return static_cast<uint32_t>(value4);
}
}   // namespace f4m_1416a6980

// @f4 0x1416a69c0
namespace f4m_1416a69c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The scoped memory context: allocations made in its scope are counted under this id.
struct AutoMemContext
{
    explicit AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
};
class BSAnimationGraphManager;
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> BSAnimationGraphManagerPtr;

// An idle animation that was loaded for one graph.
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    const char* name;
    void* animationEntry;
    void* animationBinding;
    uint64_t idleId;   // 0xffffffff: none
    const BSAnimationGraphManager* graph;
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38;   // the loaded idles
extern BSReadWriteLock DAT_145b02f50;                                       // guards them

// Removes the loaded idles of the given graph that have no id.
struct lambda_577a9ac94a1d5a35b485a81cc94a044f
{
    void operator()(const BSAnimationGraphManagerPtr& graph) const
    {
        DAT_145b02f50.LockForWrite();
        uint32_t index = 0;
        while (index < DAT_145b02f38.size)
        {
            LoadedIdleAnimData* items = static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data);
            if (items[index].graph == graph.pPtr && items[index].idleId == 0xffffffffu)
            {
                items[index].~LoadedIdleAnimData();
                DAT_145b02f38.MoveItems(items, index, index + 1, DAT_145b02f38.size - index - 1, sizeof(LoadedIdleAnimData));
                --DAT_145b02f38.size;
            }
            else
            {
                ++index;
            }
        }
        DAT_145b02f50.UnlockWrite();
    }
};

class BSAnimationGraphManager
{
public:
    const BSAnimationGraphManagerPtr* Graphs() const
    {
        return (graphCapacity & 0x80000000) ? reinterpret_cast<const BSAnimationGraphManagerPtr*>(&graphs) : graphs;
    }

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t graphCapacity;   // the top bit: the only graph is stored in place of the pointer
    uint32_t pad44;
    BSAnimationGraphManagerPtr* graphs;
    uint32_t graphCount;
    uint32_t pad54;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    BSSpinLock updateLock;
    void* unkD0;
    uint32_t activeGraph;
};

// BSAnimationGraphManager::VisitActiveGraph for the visitor above, a template instance the game keeps as its own function.
void FUN_1416a9990(const BSAnimationGraphManager* manager, const lambda_577a9ac94a1d5a35b485a81cc94a044f& visitor)
{
    AutoMemContext context(0x73);
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(manager->updateLock));
    if (manager->activeGraph < manager->graphCount)
        visitor(manager->Graphs()[manager->activeGraph]);
}

// src: reasoned name (it removes the loaded idles without an id from the active graph)
void RemoveLoadedIdlesWithoutId(void*, const BSAnimationGraphManager* manager)
{
    FUN_1416a9990(manager, lambda_577a9ac94a1d5a35b485a81cc94a044f());
}
}   // namespace f4m_1416a69c0

// @f4 0x1416a69e0
namespace f4m_1416a69e0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct Entry_1416a69e0 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x10];
    uint64_t unk20;
};

extern "C" BSReadWriteLock DAT_145b02f50;
extern "C" Entry_1416a69e0* DAT_145b02f58;
extern "C" uint32_t DAT_145b02f68;
extern "C" void FUN_1416aaeb0(Entry_1416a69e0** arr, uint32_t idx, uint32_t count);

struct Target_1416a69e0 {
    bool Fn(const uint64_t* a, const uint64_t* b);
};

bool Target_1416a69e0::Fn(const uint64_t* a, const uint64_t* b) {
    FUN_141b109b0(&DAT_145b02f50);
    bool found = false;
    uint32_t i = 0;
    do {
        if (i >= DAT_145b02f68) {
            break;
        }
        Entry_1416a69e0* e = &DAT_145b02f58[i];
        if (e->unk20 == *b && e->unk08 == *a) {
            FUN_1416aaeb0(&DAT_145b02f58, i, 1);
            found = true;
        }
        ++i;
    } while (!found);
    DAT_145b02f50.UnlockWrite();
    return found;
}
}   // namespace f4m_1416a69e0

// @f4 0x1416a6f90
namespace f4m_1416a6f90 {
struct Arg1;
struct Arg2;
struct Type2_10;

struct Arg1
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Arg2
{
	char pad00[0x90];
	unsigned __int64 u90;
};

struct Type2_10
{
	char pad00[0x30];
	unsigned __int64 u30;
};

extern unsigned __int64 DAT_145a58600;
unsigned __int64 FUN_141627da0(Arg1*);
unsigned int FUN_1416f3ed0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_1416a6f90(void*, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 r0 = FUN_141627da0(apArg1);
	unsigned __int64 v0 = r0;
	if (v0)
	{
	Type2_10* v1 = apArg1->p10;
	if (v1)
	{
	return FUN_1416f3ed0(DAT_145a58600, v0, apArg1->p10->u30, apArg2->u90 & 0xfffffffffffffffe);

	}
	}
	return 0;
}
}   // namespace f4m_1416a6f90
