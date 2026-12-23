// src/f4staging/f4blk_1401c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1401cd540
namespace f4m_1401cd540 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* FUN_141cade40(void* memory);

struct Map_1401cd540
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* FUN_1401cd540(const void* key);
};

int FUN_141b969f0(Map_1401cd540* map, const void* key);
void FUN_1401cd450(Map_1401cd540* map, Entry_1401cd540* entry);
void FUN_141b96e80(Map_1401cd540* map);

Entry_1401cd540* Map_1401cd540::FUN_1401cd540(const void* key)
{
    BSAutoWriteLock locker(&lock);
    Entry_1401cd540* result;
    int index = FUN_141b969f0(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)FUN_141cade40(memory) : 0;
        if (result) {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_1401cd540

// @f4 0x1401cdd00
namespace f4m_1401cdd00 {
class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void Deallocate(void* ptr, bool aligned);
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

class MemoryManagerHelper : public MemoryManager {
public:
    static __forceinline MemoryManager* Get() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lk;
    BSAutoWriteLock(BSReadWriteLock* l) : lk(l) { lk->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lk) lk->UnlockWrite();
    }
};

class NiExtraData;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray();
};

struct ExtraDataHolder {
    BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> items;
    BSReadWriteLock lock;

    ~ExtraDataHolder() {
        BSAutoWriteLock guard(&lock);
    }
};

ExtraDataHolder* FUN_1401cdd00(ExtraDataHolder* self, uint32_t flags) {
    self->~ExtraDataHolder();
    if (flags & 1) {
        MemoryManagerHelper::Get()->Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1401cdd00
