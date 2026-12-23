// src/f4staging/f4blk_141600000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141609160
namespace f4m_141609160 {
template <class T>
class BSScrapArray {
public:
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t size;
};

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

struct Obj_141609160;
bool __fastcall TargetFunc(Obj_141609160* self);

class BShkbAnimationGraph {
    friend bool __fastcall TargetFunc(Obj_141609160* self);
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* out);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph);
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        T* ptr;
        uint64_t inlineBuf[N];
    };                         // 0x08
    uint32_t size;             // 0x10
    uint32_t pad14;

    T& operator[](uint32_t i) {
        T* p = local ? (T*)inlineBuf : ptr;
        return p[i];
    }
};

struct Obj_141609160 {
    uint64_t unk00[8];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> arr_40; // 0x40
    uint64_t unk58[6];
    BSAnimationGraphVariableCache cache_88; // 0x88
    uint64_t unk90[7];
    BSSpinLock lock_c8; // 0xc8
    uint64_t unkD0;
    uint32_t idx_d8;    // 0xd8
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

bool __fastcall TargetFunc(Obj_141609160* self) {
    bool ok = true;
    LockGuard guard(&self->lock_c8);
    for (uint32_t i = 0; i < self->arr_40.size; ++i) {
        ok = self->arr_40[i].ptr && self->arr_40[i].ptr->DeactivateImpl(0) && ok;
    }
    if (self->idx_d8 < self->arr_40.size) {
        self->cache_88.SetAnimationGraph(self->arr_40[self->idx_d8]);
    }
    return ok;
}
}   // namespace f4m_141609160

// @f4 0x1416099f0
namespace f4m_1416099f0 {
class BSAnimationGraphChannel;
class BSScrapArrayAllocator;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer();

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class First, class Second>
    uint32_t Add(First first, Second second);
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;

    template <class Allocator>
    bool AddDependentManagerHelper(const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
                                   const BSTArray<ChannelPtr, Allocator>& arChannelsToLink);

    template <class Allocator>
    bool RegisterChannelsHelper(const BSTArray<ChannelPtr, Allocator>& arChannelsToLink,
                                BSTArray<ChannelPtr>* bumpedChannels);

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    friend class BSTSmartPointer<BSAnimationGraphManager>;

    void* eventSinkVtable;
    volatile long refCount;
    BSTArray<ChannelPtr> spBoundChannelA;
    BSTArray<ChannelPtr> spBumpedChannelA;
    unsigned char spGraphA[24];
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    unsigned char eventQueueAndVariableCache[88];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
};

// src: PC_PDB_2019 0x1416099f0
template <>
bool BSAnimationGraphManager::AddDependentManagerHelper<BSScrapArrayAllocator>(
    const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
    const BSTArray<ChannelPtr, BSScrapArrayAllocator>& arChannelsToLink) {
    BSAutoLock<BSSpinLock> dependentLock(slDependentManagerLock);
    BSTArray<DependentManagerSmartPtr>& subManagers = spSubManagersA;
    const uint32_t count = subManagers.size;
    const uint32_t notFound = uint32_t(-1);
    uint32_t foundIndex = notFound;
    for (uint32_t index = 0; index < count && foundIndex == notFound; ++index) {
        if (aspGraphManager.pPtr == subManagers[index].GetManager())
            foundIndex = index;
    }

    bool found = foundIndex != notFound;
    if (aspGraphManager.pPtr && !found) {
        subManagers.Add(aspGraphManager, abLinkChannelsC);
        if (abLinkChannelsC) {
            BSAutoLock<BSSpinLock> updateLock(aspGraphManager.pPtr->slUpdateLock);
            aspGraphManager.pPtr->RegisterChannelsHelper(arChannelsToLink, &aspGraphManager.pPtr->spBumpedChannelA);
        }
        found = true;
    }
    return found;
}
}   // namespace f4m_1416099f0
