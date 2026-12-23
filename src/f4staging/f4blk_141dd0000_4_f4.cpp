// src/f4staging/f4blk_141dd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141dd40c0
namespace f4m_141dd40c0 {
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

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    unsigned int capacity;
};

void FUN_141b11790(BSTAlignedHeapArrayAllocatorBase* allocator);

// The aligned allocator and BSTArrayBase with their out-of-line destructors.
struct BSTAlignedHeapArrayAllocatorOwner : BSTAlignedHeapArrayAllocatorBase
{
    ~BSTAlignedHeapArrayAllocatorOwner() { FUN_141b11790(this); }
};

struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { FUN_141b10fc0(this); }
};

template <class T>
class BSTAlignedArray
{
public:
    ~BSTAlignedArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTAlignedHeapArrayAllocatorOwner allocator;
    BSTArrayBaseOwner base;
};

class bhkCharRigidBodyController;
class bhkCharRigidBodyControllerIndexTable;
void FUN_141d780a0(bhkCharRigidBodyControllerIndexTable* table);

// The scatter table behind BSTHashMap<bhkCharRigidBodyController*, unsigned int>; destructor out of line.
class bhkCharRigidBodyControllerIndexTable
{
public:
    ~bhkCharRigidBodyControllerIndexTable() { FUN_141d780a0(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class bhkCharRigidBodyControllerIndexMap
{
public:
    unsigned __int64 uiPolicy;
    bhkCharRigidBodyControllerIndexTable table;
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener() {}

    void* pWorld;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        char deferredState[0x48];
    };

    virtual ~bhkCharRigidBodyManager();

    BSTArray<bhkCharRigidBodyController*> RigidBodyControllersA;
    bhkCharRigidBodyControllerIndexMap mRigidBodyControllerIndex;
    BSTAlignedArray<ThreadLocalCharRBDeferredCmds> DeferredCommandsA;
};

// src: PC_PDB_2019 0x141dd40c0
bhkCharRigidBodyManager::~bhkCharRigidBodyManager()
{
}
}   // namespace f4m_141dd40c0

// @f4 0x141dd4ce0
namespace f4m_141dd4ce0 {
struct ScatterEntry_141dd4ce0 {
    uint64_t key;
    uint32_t value;
    ScatterEntry_141dd4ce0* next;
    ScatterEntry_141dd4ce0(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry_141dd4ce0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141dd4ce0;
extern ScatterEntry_141dd4ce0* FUN_141dd5380(ScatterTable_141dd4ce0* table, ScatterEntry_141dd4ce0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141dd4ce0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141dd4ce0* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141dd4ce0* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141dd4ce0
int ScatterTable_141dd4ce0::SetAtIfNotPresent(ScatterEntry_141dd4ce0* entries, uint32_t hash, const uint64_t* key, const uint32_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_141dd4ce0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141dd4ce0(*key, *value, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141dd4ce0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141dd4ce0* freeEntry = FUN_141dd5380(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141dd4ce0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141dd4ce0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141dd4ce0), entry, sizeof(ScatterEntry_141dd4ce0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141dd4ce0(*key, *value, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141dd4ce0
