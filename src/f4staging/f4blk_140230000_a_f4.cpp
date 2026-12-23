// src/f4staging/f4blk_140230000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14023a900
namespace f4m_14023a900 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTScatterTableBaseStub;
void FUN_140239b10(BSTScatterTableBaseStub* apTable);
void FUN_140239990(BSTScatterTableBaseStub* apTable);

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned int uiA;
        unsigned int uiB;
    };
}

template <class Key>
class BSTSet
{
public:
    ~BSTSet() { FUN_140239b10((BSTScatterTableBaseStub*)&uiPad08); }

    void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    char pad0c[0x24];
};

template <class Entry>
class BSTScatterTableBase
{
public:
    ~BSTScatterTableBase() { FUN_140239990((BSTScatterTableBaseStub*)this); }

    __forceinline void ClearAndDelete()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        delete pEntry->value;
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiGood;      // 0c
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline void ClearAndDelete() { kTable.ClearAndDelete(); }

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;  // 08
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        char pad00[0x10];
    };

    class PowerGrid
    {
    public:
        ~PowerGrid();

        BSTHashMap<unsigned int, BSTSet<GridConnection>*> AdjacencyMap;  // 00
        BSTArray<GridSaveLoadData> LoadGameDataA;                       // 30
        unsigned int LoadElement;                                       // 48
        BSTArray<unsigned int> CurrentlyPoweredA;                       // 50
        float fCapacity;                                                // 68
        float fLoad;                                                    // 6c
    };
}

// src: PC_PDB_2019 0x14023a900
PowerUtils::PowerGrid::~PowerGrid()
{
    CurrentlyPoweredA.Free();
    AdjacencyMap.ClearAndDelete();
}
}   // namespace f4m_14023a900

// @f4 0x14023af30
namespace f4m_14023af30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// The engine's heap.  src: modding community (MemoryManager::GetSingleton)
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A shared pair of names.
struct SharedNames {
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    volatile long refCount;
    BSFixedString first;
    BSFixedString second;
};

struct NamedObject {
    uint8_t unk00[0x408];
    uint8_t members[0x28];
    SharedNames* names;
};

void FUN_140065150(void* members);
void FUN_141db48f0(NamedObject* object);

// Destroys the object: releases the shared names, the member block, then the base part.
void FUN_14023af30(NamedObject* object) {
    SharedNames* names = object->names;
    if (names && _InterlockedDecrement(&names->refCount) == 0) {
        delete names;
    }
    FUN_140065150(object->members);
    FUN_141db48f0(object);
}
}   // namespace f4m_14023af30
