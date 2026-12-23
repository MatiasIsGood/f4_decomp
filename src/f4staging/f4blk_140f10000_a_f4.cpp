// src/f4staging/f4blk_140f10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f1aa10
namespace f4m_140f1aa10 {
class MemoryManager { public: static MemoryManager* GetSingleton(); };
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired);
inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}
extern void FUN_141b10fc0(BSTArrayBase* self);
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[24];
    };
};
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore* self);
extern void FUN_14000df10(void* self, unsigned int aiStartIndex, unsigned int aiCount);

struct MessageArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~MessageArray() {
        if ((capacity & 0x80000000U) ? local : heap) {
            FUN_14000df10(this, 0, size);
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};
struct PathMessages {
    long refCount;
    MessageArray messages;
    static void operator delete(void* ptr) {
        FUN_141b0f2e0(MemoryManager::GetSingleton(), ptr, false);
    }
};

struct PackageLocation {
    virtual ~PackageLocation();
    long refCount;
};

template<class T>
class BSTSmartPointer {
    T* ptr;
public:
    static void Release(T* old) {
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    ~BSTSmartPointer() { Release(ptr); }
};

namespace {
struct PackageLocationsAwaitingPaths {
    unsigned int actorHandle;
    BSTSmartPointer<PackageLocation> location;
    BSTSmartPointer<PathMessages> messages;
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template<>
// src: PC_PDB_2019 0x140f1aa10
void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount) {
    PackageLocationsAwaitingPaths* item = static_cast<PackageLocationsAwaitingPaths*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i) {
        item->~PackageLocationsAwaitingPaths();
        ++item;
    }
}
}   // namespace f4m_140f1aa10
