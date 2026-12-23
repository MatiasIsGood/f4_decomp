#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// Event and graph types used by the manager.  src: PC_PDB_2019
class BSAnimationGraphEvent;
class BShkbAnimationGraph;
struct BSTSmartPointerIntrusiveRefCount {};

// Intrusive reference-counted base: vtable at +0, reference count at +8.  src: PC_PDB_2019
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted() {}
    volatile long refCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {};

// One pointer to an intrusive object.  src: PC_PDB_2019
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;

    void Release() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

// State of the process-wide scrap allocator.  src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : owningThread(0), lockCount(0), data(0), capacity(0) {}

    uint32_t owningThread;
    uint32_t lockCount;
    void* data;
    uint32_t capacity;
};

// Dynamic array: allocator at +0, element count at the end.  src: PC_PDB_2019
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(static_cast<BSTArrayBase*>(this)); }

    ~BSTArray() {
        if (data) {
            uint32_t remaining = this->size;
            if (remaining) {
                size_t count = remaining;
                T* item = static_cast<T*>(data);
                do {
                    item->Release();
                    ++item;
                } while (--count);
            }
            FUN_141b114b0(static_cast<Alloc*>(this));
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }
};

extern "C" {
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor const* functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b114b0(BSScrapArrayAllocator* alloc);
}

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> ChannelArray;
typedef BSTArray<ChannelPtr, BSScrapArrayAllocator> ScrapChannelArray;

extern "C" bool FUN_141609cd0(ChannelArray const* source, ScrapChannelArray* dest);
extern "C" bool FUN_14160b0a0(void* self, BSTSmartPointer<class BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const* manager, ScrapChannelArray* channels);

// src: PC_PDB_2019 0x141608cf0
class BSAnimationGraphManager {
    char reserved[16];
public:
    ChannelArray spBoundChannelA;

    bool RemoveDependentManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const& aspGraphManager,
        ChannelArray const& arAdditionalChannelsToUnlink);
};

bool BSAnimationGraphManager::RemoveDependentManager(
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const& aspGraphManager,
    ChannelArray const& arAdditionalChannelsToUnlink)
{
    uint32_t extraCount = arAdditionalChannelsToUnlink.size;
    uint32_t boundCount = spBoundChannelA.size;
    ScrapChannelArray channelsToBind;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&channelsToBind);
    FUN_141b10d50(static_cast<BSTArrayBase*>(&channelsToBind), &functor,
                  boundCount + extraCount, sizeof(ChannelPtr));
    FUN_141609cd0(&spBoundChannelA, &channelsToBind);
    FUN_141609cd0(&arAdditionalChannelsToUnlink, &channelsToBind);
    bool result = FUN_14160b0a0(this, &aspGraphManager, &channelsToBind);
    return result;
}
