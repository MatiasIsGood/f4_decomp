// src/f4staging/f4blk_1403e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <memory>
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <stdint.h>

// @f4 0x1403e4140
namespace f4m_1403e4140 {
struct State_1403e4140 {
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
    long lock;                      
};

void FUN_1403e4940(State_1403e4140* object, void* arg2, void* arg3);

void FUN_1403e4140(State_1403e4140* object, void* arg2, void* arg3)
{
    long* lock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    FUN_1403e4940(object, arg2, arg3);

    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_1403e4140

// @f4 0x1403e4660
namespace f4m_1403e4660 {
struct ClearEntry_1403e4660 {
    uint32_t key;    
    uint32_t unk04;  
    void* value;     
};

struct ClearableTable_1403e4660 {
    uint8_t unk00[0x08];
    uint8_t unk08[0x24];
    uint32_t count;          
    uint32_t unk30;          
    uint32_t unk34;          
    uint8_t unk38[0x10];     
    ClearEntry_1403e4660* buckets; 
};

void FUN_1403e8550(void* obj, bool flag);
void FUN_14038a6e0(uint32_t* key, uint32_t* value);

void FUN_1403e4660(ClearableTable_1403e4660* table)
{
    FUN_1403e8550(&table->unk08, true);

    ClearEntry_1403e4660* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->value != 0) {
                    uint32_t key = entry->key;
                    FUN_14038a6e0(&key, &entry->unk04);
                    entry->value = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk30 = table->count;
    table->unk34 = table->count;
}
}   // namespace f4m_1403e4660

// @f4 0x1403e46f0
namespace f4m_1403e46f0 {
class NiNode : public NiRefObject {
public:
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    T *object = other.ptr;
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern RefHandle *FUN_140411410(TESObjectREFR *, RefHandle *) throw();
extern void FUN_141b107a0(unsigned &, unsigned, unsigned) throw();
extern void FUN_1403e7410(void *) throw();
extern void FUN_1403e3c90(NiNode &) throw();

namespace {
class QueuedAttachData;
struct AttachArena {
  struct Page;
  Page *firstPage;
  Page **nextPage;
  Page *currentPage;
  QueuedAttachData *nextItem;
  QueuedAttachData *end;
  QueuedAttachData *freeList;
  unsigned count;
  AttachArena()
      : firstPage(0), nextPage(&firstPage), currentPage(0), nextItem(0), end(0),
        freeList(0), count(0) {}
  ~AttachArena() { FUN_1403e7410(this); }
};
class QueuedNodeAttaches {
  NiPointer<NiNode> parent;
  QueuedAttachData *firstAttach;
  AttachArena attaches;

public:
  explicit QueuedNodeAttaches(const NiPointer<NiNode> &node)
      : parent(node), firstAttach(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
  void QueueAttach(TESObjectREFR &, bool) throw();
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
struct AttachArray : BSTArrayHeapAllocator, BSTArrayBase {
  Attachment &operator[](unsigned i) const {
    return static_cast<Attachment *>(data)[i];
  }
  const Attachment *items() const {
    return static_cast<const Attachment *>(data);
  }
  template <class Predicate>
  unsigned find(const NiPointer<NiNode> &node, Predicate &predicate) const {
    unsigned uilistIndex = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && uilistIndex == ~0u; ++i) {
      if (predicate(items()[i], node))
        uilistIndex = i;
    }
    return uilistIndex;
  }
  void append(Attachment &&value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned index = AddUninitialized(allocator, capacity, sizeof(Attachment));
    new (static_cast<Attachment *>(data) + index) Attachment(std::move(value));
  }
};
class CellIndex {
  unsigned allocatorState[8];
  void *entries;
  struct NoOpPreviousValueFunctor {};
  bool FUN_140386ba0(void *, unsigned, const RefHandle &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void FUN_14038b660() throw();

public:
  static unsigned Hash(const RefHandle &key) {
    unsigned hash;
    FUN_141b107a0(hash, key.iBits, 0);
    return hash;
  }
  void set(const RefHandle &key, const unsigned &value) {
    unsigned crc = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!FUN_140386ba0(entries, crc, key, value, previous))
      FUN_14038b660();
  }
};
class QueuedCellAttachManager {
  void *queueState;
  AttachArray lists;
  void *pendingState;
  CellIndex byChild;
  static bool FindAttachList(const Attachment &,
                             const NiPointer<NiNode> &) throw();
  void QueueAttachImpl(const NiPointer<NiNode> &apParentNode,
                       TESObjectREFR &aChildRef,
                       bool aRunMultiboundTest) throw();
};
// src: PC_PDB_2019 0x1403e46f0
void QueuedCellAttachManager::QueueAttachImpl(
    const NiPointer<NiNode> &apParentNode, TESObjectREFR &aChildRef,
    bool aRunMultiboundTest) throw() {
  unsigned uilistIndex = lists.find(apParentNode, FindAttachList);
  if (uilistIndex == ~0u) {
    Attachment list(new QueuedNodeAttaches(apParentNode));
    uilistIndex = lists.size;
    lists.append(std::move(list));
    if (apParentNode.ptr)
      FUN_1403e3c90(*apParentNode.ptr);
  }
  lists[uilistIndex]->QueueAttach(aChildRef, aRunMultiboundTest);
  RefHandle handle;
  byChild.set(*FUN_140411410(&aChildRef, &handle), uilistIndex);
}
} // namespace
}   // namespace f4m_1403e46f0

// @f4 0x1403e4940
namespace f4m_1403e4940 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return *this = arPointer.m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class NiNode)
class NiNode : public NiRefObject
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class TESObjectREFR)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, unsigned int>: the capacity at 0x0c, the free count at 0x10,
// the end-of-chain entry at 0x18, the entries at 0x28)
class RefIndexMap
{
public:
    struct Entry
    {
        ObjectRefHandle kKey;
        unsigned int uiValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const ObjectRefHandle& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey.iBits == arKey.iBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to aruiValue; whether the key is in the map.
    __forceinline bool GetAt(const ObjectRefHandle& arKey, unsigned int& aruiValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aruiValue = pEntry->uiValue;
        return bFound;
    }

    // Removes the key's entry; the next entry of its chain moves into its place.
    __forceinline void Remove(const ObjectRefHandle& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->kKey.iBits == arKey.iBits)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

namespace
{
    // src: PC_PDB_2019 (class QueuedNodeAttaches: the node the queued references attach to)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& arRef);

        NiPointer<NiNode> spNode;   // 0x00
    };

    // src: PC_PDB_2019 (class QueuedCellAttachManager)
    class QueuedCellAttachManager
    {
    private:
        void UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent);

        void* pUnknown00;
        std::unique_ptr<QueuedNodeAttaches>* pAttachLists;  // 0x08: BSTArray<std::unique_ptr<QueuedNodeAttaches>>
        unsigned int uiAttachCapacity;       // 0x10
        char cData14[0x04];
        unsigned int uiAttachCount;          // 0x18
        char cData1C[0x04];
        RefIndexMap kRefIndexMap;            // 0x20: each reference's index in the attach lists
    };
}

// Takes a reference out of its queued attach list and hands back the node it was to attach to.
// src: PC_PDB_2019 0x1403e4940
void QueuedCellAttachManager::UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent)
{
    arspTargetParent = 0;
    const ObjectRefHandle refHandle = aChildRef.GetHandle();
    unsigned int uiIndex;
    if (kRefIndexMap.GetAt(refHandle, uiIndex) && uiIndex <= uiAttachCount)
    {
        const std::unique_ptr<QueuedNodeAttaches>& rpAttaches = pAttachLists[uiIndex];
        arspTargetParent = rpAttaches->spNode;
        rpAttaches->UnqueueAttach(aChildRef);
        kRefIndexMap.Remove(refHandle);
    }
}
}   // namespace f4m_1403e4940

// @f4 0x1403e4af0
namespace f4m_1403e4af0 {
struct RefCounted_1403e4af0 {
    void* vtable;
    long refCount;
};

extern "C" bool FUN_1403e4af0(void** self, void** other)
{
    RefCounted_1403e4af0* obj = *reinterpret_cast<RefCounted_1403e4af0**>(*self);
    RefCounted_1403e4af0* acquired = nullptr;
    if (obj != nullptr) {
        acquired = obj;
        _InterlockedIncrement(&acquired->refCount);
    }
    bool equal = (*other == acquired);
    if (acquired != nullptr) {
        if (_InterlockedDecrement(&acquired->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(acquired);
            reinterpret_cast<void(*)(RefCounted_1403e4af0*)>(vtbl[1])(acquired);
        }
    }
    return equal;
}
}   // namespace f4m_1403e4af0

// @f4 0x1403e4b40
namespace f4m_1403e4b40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class RefCounted_1403e4b40
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Member_FUN_1403e7410
{
    char pad[0x10];
    ~Member_FUN_1403e7410() throw();
};

struct Ptr_1403e4b40
{
    RefCounted_1403e4b40* object;

    ~Ptr_1403e4b40() throw()
    {
        RefCounted_1403e4b40* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
};

struct Node_1403e4b40
{
    Ptr_1403e4b40 object;           // 0x00
    char pad08[8];
    Member_FUN_1403e7410 member;    // 0x10

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};

void FUN_1403e92b0(Node_1403e4b40* node) throw();

void FUN_1403e4b40(Node_1403e4b40* node)
{
    FUN_1403e92b0(node);
    delete node;
}
}   // namespace f4m_1403e4b40

// @f4 0x1403e4bb0
namespace f4m_1403e4bb0 {
struct RefCounted_1403e4bb0 {
    void** vtable;
    long refCount;
};

struct Target_1403e4bb0 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_1403e4bb0 ref;
};

struct Secondary_1403e4bb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t kind;
};

struct Block_1403e4bb0 {
    uint32_t value;
    uint32_t code;
};
struct RefrRef { Target_1403e4bb0* p0; };

extern "C" void* DAT_145aa4288;

extern "C" bool FUN_14000ab60(Block_1403e4bb0* block, RefrRef* result);
extern "C" Secondary_1403e4bb0* FUN_140152c90(uint32_t code);
extern "C" bool FUN_1400f73a0(void* global, Secondary_1403e4bb0* cell, int zero);
extern "C" void FUN_1403e16c0(Secondary_1403e4bb0* cell, Target_1403e4bb0* refr);
extern "C" void FUN_1403e1790(Secondary_1403e4bb0* cell, uint32_t* value, Target_1403e4bb0* refr, int zero);
extern "C" void FUN_1403e3a70(Secondary_1403e4bb0* cell, uint32_t* value);
extern "C" void FUN_1403e3ad0(Secondary_1403e4bb0* cell, uint32_t* value);

int FUN_1403e4bb0(void* unused, Block_1403e4bb0* block, uint32_t flags)
{
    RefrRef targetSlot;
    targetSlot.p0 = 0;
    FUN_14000ab60(block, &targetSlot);
    Secondary_1403e4bb0* cell = FUN_140152c90(block->code);
        Secondary_1403e4bb0* valid = cell;
    if (cell == 0 || cell->kind != 0x3f)
        valid = 0;

    RefrRef target = targetSlot;
    if (target.p0 != 0)
    {
        if (FUN_1400f73a0(DAT_145aa4288, valid, 0))
        {
            if (((void* (*)(Target_1403e4bb0*))target.p0->vtable[140])(target.p0) != 0)
            {
                if (flags & 1)
                    FUN_1403e16c0(valid, target.p0);
                if (flags & 2)
                {
                    uint32_t value = block->value;
                    FUN_1403e1790(valid, &value, target.p0, 0);
                }
                if (flags & 4)
                {
                    uint32_t value = block->value;
                    FUN_1403e3a70(valid, &value);
                }
                if (flags & 8)
                {
                    uint32_t value = block->value;
                    FUN_1403e3ad0(valid, &value);
                }
            }
        }

        RefCounted_1403e4bb0* ref = &target.p0->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted_1403e4bb0*))ref->vtable[1])(ref);
    }

    return 1;
}
}   // namespace f4m_1403e4bb0

// @f4 0x1403e4cc0
namespace f4m_1403e4cc0 {
uint64_t FUN_1403e4bb0(uint32_t, uint64_t, uint32_t);

uint64_t FUN_1403e4cc0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value1 = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    localState1.value2 = value3;
    const uint64_t callResult1 = FUN_1403e4bb0(0, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2));
    return callResult1;
}
}   // namespace f4m_1403e4cc0

// @f4 0x1403e4d00
namespace f4m_1403e4d00 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};



unsigned char FUN_1403e4d00(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V140();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403e4d00

// @f4 0x1403e4e90
namespace f4m_1403e4e90 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403e4e90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403e4e90

// @f4 0x1403e4f10
namespace f4m_1403e4f10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403e4f10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403e4f10

// @f4 0x1403e4f90
namespace f4m_1403e4f90 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403e4f90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403e4f90
