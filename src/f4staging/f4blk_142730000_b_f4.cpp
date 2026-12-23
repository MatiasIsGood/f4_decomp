// src/f4staging/f4blk_142730000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14273b2d0
namespace f4m_14273b2d0 {
extern __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    int saved;
    MemoryContextScope(int aContext) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
};

namespace BSScript
{
class Object;

class Struct
{
public:
    ~Struct();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    volatile long iRefCount;
};

class Array
{
public:
    ~Array();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }

    T* pObject;
};

namespace Internal
{
class ReadableStringTable
{
public:
    void Clear();
    void* pData[3];
};

class ReadableTypeTable
{
public:
    void Clear();
    void* pData[2];
};

struct LoadedArrayEntry
{
    BSTSmartPointer<Array> spArray;
    uint64_t uiData;
};
}
}

void FUN_142767c60(const uint64_t& akKey, const uint64_t& akValue);
void FUN_142767c50(const uint64_t& akKey, const BSScript::BSTSmartPointer<BSScript::Struct>& akValue);
void FUN_142767c10(const uint64_t& akKey, const BSScript::Internal::LoadedArrayEntry& akValue);
void FUN_142767c40(const uint64_t& akKey, const BSScript::BSTSmartPointer<BSScript::Object>& akValue);

template <class V>
struct ScatterEntry
{
    uint64_t key;
    V value;
    ScatterEntry* pNext;
    ~ScatterEntry() { pNext = 0; }
};

template <class V, void (*Functor)(const uint64_t&, const V&)>
class LoadScatterTable
{
public:
    typedef ScatterEntry<V> Entry;
    __forceinline void Clear()
    {
        Entry* pEntry = pTable;
        if (pEntry)
        {
            uint32_t count = uiSize;
            while (count)
            {
                --count;
                if (pEntry->pNext)
                {
                    Functor(pEntry->key, pEntry->value);
                    pEntry->~Entry();

                }
                ++pEntry;
            }
        }
        else
        {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pTable;
};

class ObjectLoadTableBase
{
public:
    void FUN_142753a90(void (*apFunctor)(const uint64_t&, const BSScript::BSTSmartPointer<BSScript::Object>&), bool abRelease);
    uint8_t pData[0x28];
};

class ObjectLoadTable
{
public:
    uint64_t uiPad00;
    ObjectLoadTableBase kBase;
};

namespace BSScript
{
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    uint32_t uiRefCount;
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void CleanupLoad() = 0;
};

class IVMDebugInterface
{
public:
    virtual ~IVMDebugInterface();
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface
{
public:
    virtual void CleanupLoad();

private:
    void ForceFullGarbageCollection();

    uint8_t pad28[0xbec8 - 0x28];
    BSSpinLock LoadTableLock;
    ObjectLoadTable LoadTable;
    LoadScatterTable<uint64_t, FUN_142767c60> LoadHandlesTable;
    LoadScatterTable<BSTSmartPointer<Struct>, FUN_142767c50> StructLoadTable;
    LoadScatterTable<LoadedArrayEntry, FUN_142767c10> ArrayLoadTable;
    uint8_t padbf90[0xc010 - 0xbf90];
    ReadableStringTable kReadableStringTable;
    void* kWritableTypeTable[2];
    ReadableTypeTable kReadableTypeTable;
};
}
}

// src: PC_PDB_2019 0x14273b2d0
void BSScript::Internal::VirtualMachine::CleanupLoad()
{
    MemoryContextScope scope(0x12);
    kReadableStringTable.Clear();
    kReadableTypeTable.Clear();
    {
        BSAutoLock<BSSpinLock> lock(LoadTableLock);
        LoadTable.kBase.FUN_142753a90(FUN_142767c40, false);
        LoadHandlesTable.Clear();
        StructLoadTable.Clear();
        ArrayLoadTable.Clear();
    }
    ForceFullGarbageCollection();
}
}   // namespace f4m_14273b2d0
