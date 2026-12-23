// src/f4staging/f4blk_141320000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x141329d60
namespace f4m_141329d60 {
// Private stand-in types (no shared BSScript header).
struct ScriptVariable;
struct TypeInfo {
  union {
    unsigned __int64 bits;
    unsigned raw;
  };
  explicit TypeInfo(unsigned aType) {
    bits = 0;
    raw = aType;
  }
};
extern void FUN_1426f0960(ScriptVariable *self);  // BSScript::Variable::Cleanup
// BSScript::TypeInfo::GetRawType: declared over the address of the variable (its TypeInfo sits at offset 0, the
// listing passes rcx = the variable) because no shared BSScript header exists.
extern int FUN_1404de1a0(const void *self);
struct ScriptVariable {
  TypeInfo type;
  unsigned __int64 value;
  explicit ScriptVariable(const TypeInfo &aType) : type(aType), value(0) {}
  ~ScriptVariable() { FUN_1426f0960(this); }
};
struct ScriptVM;
struct Arguments {
  void *heap;
  ScriptVariable *entries;
  unsigned capacity;
  unsigned size;
};
// BSTArray<Variable, BSScrapArrayAllocator>::SetSize, on the private Arguments stand-in (no template in the kit):
// heap, data pointer, capacity, size.
extern bool FUN_140551440(Arguments *self, unsigned aiNewSize);
// Not in the PDB mapping: script-object binders, declared from the call sites (rcx = hidden 16-byte Variable result,
// rdx = object, r8 = VM).
extern ScriptVariable FUN_14132a950(void *aObject, ScriptVM *aVM);
extern ScriptVariable FUN_14132a720(void *aObject, ScriptVM *aVM);

extern __declspec(thread) unsigned DAT_146a8c9c0;  // thread memory context
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
  ~ScriptContext() { DAT_146a8c9c0 = previous; }
};

struct EventOwner {
  char pad[0x38];
  ScriptVM *vm;
};
struct EventData {
  char pad[0xc];
  unsigned count;
};
// Captures of the lambda, in capture order.
struct Closure {
  EventOwner *owner;
  void **first;
  EventData *data;
  void **second;
};

// Variable move assignment: swap both words, the old value is cleaned up by the temporary's destructor.
// __forceinline: the listing has the swap inline at every site.
static __forceinline void takeValue(ScriptVariable *output, ScriptVariable &bound) {
  TypeInfo newType = bound.type;
  bound.type = output->type;
  output->type = newType;
  unsigned __int64 newValue = bound.value;
  bound.value = output->value;
  output->value = newValue;
}

// src: PC_PDB_2019 0x141329d60 (<lambda_ffd3f5230f1f91b6b2078decebfc8bd4>::operator())
// The lambda body is the target itself, written as a plain function over its closure (the kit's lambda route):
// rcx = closure, rdx = arArgs, r8 = apTargetContainerForEvent.
bool FUN_141329d60(Closure *self, Arguments &arArgs, void *apTargetContainerForEvent) {
  ScriptContext context;
  FUN_140551440(&arArgs, 4);
  ScriptVM *vm = self->owner->vm;
  {
    ScriptVariable bound = FUN_14132a950(*self->first, vm);
    takeValue(&arArgs.entries[0], bound);
  }
  {
    unsigned count = self->data->count;
    ScriptVariable bound((TypeInfo(3)));
    if (FUN_1404de1a0(&bound) == 3)
      bound.value = count;
    takeValue(&arArgs.entries[1], bound);
  }
  {
    ScriptVariable bound = FUN_14132a720(*self->second, vm);
    takeValue(&arArgs.entries[2], bound);
  }
  {
    ScriptVariable bound = FUN_14132a720(apTargetContainerForEvent, vm);
    takeValue(&arArgs.entries[3], bound);
  }
  return true;
}
}   // namespace f4m_141329d60

// @f4 0x141329f30
namespace f4m_141329f30 {
class TESForm;
class TESObjectREFR;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiVal, unsigned int auiStart = 0);
}

extern "C"
{
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class MemoryManager
{
protected:
    static void UpdateInitState(char* apInstance, unsigned int* apInitState);

public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct BSTSetKeyValuePolicy
{
};

template <typename T>
struct BSTScatterTableDefaultHashPolicy
{
};

template <typename K, typename V, typename P>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <typename Entry>
struct BSTScatterTableHeapAllocator
{
};

template <typename K, typename V, typename P, typename H, typename A, unsigned int N>
struct BSTScatterTableTraits
{
};

template <typename Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template <typename T>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        T,
        T,
        BSTSetKeyValuePolicy,
        BSTScatterTableDefaultHashPolicy<T>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >,
        8> >
{
public:
    ~BSTSet() {}
};

namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter
        {
        public:
            volatile long m_refCount;
            uint32_t pad04;
            uint64_t unk08;
            BSTSet<unsigned int> m_filterSet;

            ~InventoryFilter() {}

            void IncRef()
            {
                _InterlockedIncrement(&m_refCount);
            }

            void DecRef()
            {
                if (_InterlockedDecrement(&m_refCount) == 0)
                {
                    this->~InventoryFilter();
                    MemoryManager::GetSingleton()->Deallocate(this, false);
                }
            }

            bool PassesFilter(const TESForm* apBaseObj, const TESObjectREFR* apRef) const;
        };
    }
}

template <typename T>
class BSTSmartPointer
{
public:
    T* m_ptr;

    BSTSmartPointer() : m_ptr(0) {}
    BSTSmartPointer(T* apPtr) : m_ptr(apPtr)
    {
        if (m_ptr)
        {
            m_ptr->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_ptr(arOther.m_ptr)
    {
        if (m_ptr)
        {
            m_ptr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (m_ptr)
        {
            m_ptr->DecRef();
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (m_ptr != arOther.m_ptr)
        {
            T* pOld = m_ptr;
            m_ptr = arOther.m_ptr;
            if (m_ptr)
            {
                m_ptr->IncRef();
            }
            if (pOld)
            {
                pOld->DecRef();
            }
        }
        return *this;
    }

    T* operator->() const { return m_ptr; }
    operator bool() const { return m_ptr != 0; }
};

struct InventoryFilterEntry
{
    unsigned __int64 key;
    BSTSmartPointer<GameScript::Internal::InventoryFilter> value;
    InventoryFilterEntry* pNext;
};

struct InventoryFilterMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t m_uiSize;
    uint32_t m_uiFreeCount;
    uint32_t m_uiLastFree;
    const InventoryFilterEntry* m_pSentinel;
    uint64_t unk20;
    InventoryFilterEntry* m_pEntries;
};

struct BGSGameScriptInventoryEventHandler
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSSpinLock m_lock;
    InventoryFilterMap m_filterMap;
};

struct InventoryEventFilterFunctor
{
    BGSGameScriptInventoryEventHandler* m_pHandler;
    const TESForm* const* m_ppBaseObj;
    const TESObjectREFR* const* m_ppRef;

    bool operator()(const unsigned __int64* apObject) const;
};

// src: PC_PDB_2019 0x141329f30
bool InventoryEventFilterFunctor::operator()(const unsigned __int64* apObject) const
{
    bool bResult = false;
    BSAutoLock<BSSpinLock> lock(m_pHandler->m_lock);

    BSTSmartPointer<GameScript::Internal::InventoryFilter> spFilter;
    const InventoryFilterMap& map = m_pHandler->m_filterMap;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, *apObject, 0);

    InventoryFilterEntry* pFound = 0;
    if (map.m_pEntries)
    {
        InventoryFilterEntry* pEntry = &map.m_pEntries[uiHash & (map.m_uiSize - 1)];
        if (pEntry && pEntry->pNext != 0)
        {
            do
            {
                if (pEntry->key == *apObject)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != map.m_pSentinel);
        }
    }

    bool bFound = (pFound != 0);
    if (bFound)
    {
        spFilter = pFound->value;
    }

    if (bFound && spFilter)
    {
        bResult = spFilter->PassesFilter(*m_ppBaseObj, *m_ppRef);
    }

    return bResult;
}
}   // namespace f4m_141329f30
