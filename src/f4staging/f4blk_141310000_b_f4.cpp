// src/f4staging/f4blk_141310000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14131bd70
namespace f4m_14131bd70 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        FUN_1400244d0(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct EventRegistry {
    bool FUN_141cf4320(uint32_t id, bool enable);
    bool FUN_14131bd70(uint32_t id, bool enable);

    uint8_t unk00[0x18];
    BSSpinLock lock;
};

// Locked wrapper around the registration update.
bool EventRegistry::FUN_14131bd70(uint32_t id, bool enable) {
    LockGuard guard(&lock);
    return FUN_141cf4320(id, enable);
}
}   // namespace f4m_14131bd70

// @f4 0x14131bee0
namespace f4m_14131bee0 {
// A 16-byte item that needs destruction.
struct Entry_14131bee0 {
    void* unk00;
    void* unk08;
};

void FUN_140cf8360(Entry_14131bee0* entry);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// Files the thread's allocations under another memory context while it lives.
struct ContextScope_14131bee0 {
    ContextScope_14131bee0(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_14131bee0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A BSTArray of entries on the scrap heap.
struct EntryArray_14131bee0 {
    EntryArray_14131bee0()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }

    ~EntryArray_14131bee0()
    {
        if (allocator.data) {
            Entry_14131bee0* items = static_cast<Entry_14131bee0*>(allocator.data);
            const uint32_t size = base.size;
            for (uint32_t i = 0; i < size; ++i) {
                FUN_140cf8360(items);
                ++items;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct Owner_14131bee0;

void FUN_1426e4f60(Owner_14131bee0* owner, void* key, void* filter, EntryArray_14131bee0* entries);
void FUN_14131daf0(Owner_14131bee0* owner, void* key, EntryArray_14131bee0* entries, bool flag);

void FUN_14131bee0(Owner_14131bee0* owner, void* key)
{
    ContextScope_14131bee0 context(22);
    EntryArray_14131bee0 entries;
    FUN_1426e4f60(owner, key, 0, &entries);
    FUN_14131daf0(owner, key, &entries, true);
}
}   // namespace f4m_14131bee0

// @f4 0x14131bfd0
namespace f4m_14131bfd0 {
void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

namespace BSScript
{
    class MergedBoundScript
    {
    public:
        ~MergedBoundScript() throw();
        char pad[0x10];
    };
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() throw()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                size_t i = count;
                do
                {
                    items->~T();
                    items++;
                    i--;
                } while (i != 0);
            }
            Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSTArrayBase base;          // 0x18
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript { class ObjectBindPolicy; }

namespace BSScript
{
    class ObjectBindPolicy
    {
    private:
        friend class GameScript::ObjectBindPolicy;
        void GetBoundInfoImpl(unsigned __int64 auiObj, bool abFlag, BSScrapArray<MergedBoundScript>& akInfo) const;
    };
}

namespace GameScript
{
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj);
    private:
        void InitScriptsImpl(unsigned __int64 auiObj, const BSScrapArray<BSScript::MergedBoundScript>& akInfo, bool abFlag);
    };

    // src: PC_PDB_2019 0x14131bfd0
    void ObjectBindPolicy::InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj)
    {
        ScopedMemoryContext memoryContext(0x16);
        BSScrapArray<BSScript::MergedBoundScript> kboundInfo;
        GetBoundInfoImpl(auiBaseObj, false, kboundInfo);
        InitScriptsImpl(auiInventoryObj, kboundInfo, true);
    }
}
}   // namespace f4m_14131bfd0
