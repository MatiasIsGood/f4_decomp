// src/f4staging/f4blk_140090000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140092010
namespace f4m_140092010 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_CollisionData = 0x6E
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

void FreeDefaultAlignedAllocation(void* apMemory);

class CollisionData;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraCollisionData : public BSExtraData {
public:
    explicit ExtraCollisionData(CollisionData* apData) : BSExtraData(kExtraData_CollisionData), pCollisionData(apData) {}
    virtual ~ExtraCollisionData();

    CollisionData* pCollisionData;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetCollisionData(CollisionData* apData);
};

// src: PC_PDB_2019 0x140092010
void ExtraDataList::SetCollisionData(CollisionData* apData)
{
    ScopedMemoryContext context(94);
    if (apData) {
        ExtraCollisionData* pExtra = static_cast<ExtraCollisionData*>(FUN_1400436a0(this, kExtraData_CollisionData));
        if (pExtra) {
            CollisionData* pOld = pExtra->pCollisionData;
            if (pOld != apData) {
                pExtra->pCollisionData = apData;
                FreeDefaultAlignedAllocation(pOld);
            }
        } else {
            AddExtra(new ExtraCollisionData(apData));
        }
    } else {
        RemoveExtra(kExtraData_CollisionData);
    }
}
}   // namespace f4m_140092010

// @f4 0x140092fb0
namespace f4m_140092fb0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};
enum EXTRA_DATA_TYPE {
    kExtraData_ReflectorRefs = 0x62
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t Add(const T& arItem);
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

// src: PC_PDB_2019 (class name)
class ExtraReflectorRefs : public BSExtraData {
public:
    ExtraReflectorRefs();
    virtual ~ExtraReflectorRefs();

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> kRefs;  // 18
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetReflectedByRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue);
};

// src: PC_PDB_2019 0x140092fb0
void ExtraDataList::SetReflectedByRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue)
{
    ScopedMemoryContext context(94);
    ExtraReflectorRefs* pExtra = static_cast<ExtraReflectorRefs*>(FUN_1400436a0(this, kExtraData_ReflectorRefs));
    if (!pExtra && !abValue)
        return;
    uint32_t uiIndex = pExtra ? pExtra->kRefs.Find(ahRef) : (uint32_t)-1;
    if (abValue) {
        if (!pExtra) {
            pExtra = new ExtraReflectorRefs();
            AddExtra(pExtra);
        }
        if (uiIndex == (uint32_t)-1)
            pExtra->kRefs.Add(ahRef);
    } else if (uiIndex != (uint32_t)-1) {
        pExtra->kRefs.Remove(uiIndex, 1);
    }
}
}   // namespace f4m_140092fb0
