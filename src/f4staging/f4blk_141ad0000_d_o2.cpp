// src/f4staging/f4blk_141ad0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>

// @f4 0x141add1d0
namespace f4m_141add1d0 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* FUN_141b0efd0(void* apState, unsigned int auiSize, unsigned int auiAlignment, bool abAligned);
void FUN_141b0f450(void* apState, unsigned int* apuiInitFence);

// One entry of the free sound info stack.  // src: PDB 1.10.155
struct BSSoundInfo
{
    BSSoundInfo* pNext;
    uint64_t uiDuration;
    float fFrequency;
    float fVolume;
    unsigned int iID;
    unsigned int uiSoundType;
    unsigned int uiPlaybackPositionMS;
    bool bIsPlaying;
    bool bIsPaused;
};

// FreeSoundInfoStack constructor: pushes auiInitialSize zeroed entries.  // src: PDB 1.10.155
struct FreeSoundInfoStack
{
    BSSoundInfo* pTop;
};

FreeSoundInfoStack* FUN_141add1d0(FreeSoundInfoStack* apThis, unsigned int auiInitialSize)
{
    apThis->pTop = nullptr;
    if (auiInitialSize != 0)
    {
        uint64_t remaining = auiInitialSize;
        do
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            BSSoundInfo* pAllocated =
                (BSSoundInfo*)FUN_141b0efd0(DAT_1438cc980, sizeof(BSSoundInfo), 0, false);
            BSSoundInfo* pInfo;
            if (pAllocated != nullptr)
            {
                pAllocated->pNext = nullptr;
                pAllocated->uiDuration = 0;
                pAllocated->fFrequency = 0.0f;
                pAllocated->fVolume = 0.0f;
                pAllocated->iID = 0;
                pAllocated->uiSoundType = 0;
                pAllocated->uiPlaybackPositionMS = 0;
                pAllocated->bIsPlaying = false;
                pAllocated->bIsPaused = false;
                pInfo = pAllocated;
            }
            else
            {
                pInfo = nullptr;
            }

            pInfo->iID = 0;
            pInfo->pNext = apThis->pTop;
            apThis->pTop = pInfo;
        } while (--remaining != 0);
    }
    return apThis;
}
}   // namespace f4m_141add1d0

// @f4 0x141add320
namespace f4m_141add320 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

void FUN_141adb6f0(void*, void*);

Object* FUN_141add320(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	FUN_141adb6f0(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_141add320

// @f4 0x141add350
namespace f4m_141add350 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c62ea8;

struct Cls_141add350 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x28];
    uint8_t unk38[0x28];
};

struct Functor_141add350 {
    void* vtable;
    void* allocator;
};

extern "C" Cls_141add350* FUN_141add350(Cls_141add350* self, void* allocator, uint32_t count)
{
    uint8_t* rbx = self->unk10;
    self->unk00 = allocator;
    self->unk08 = count;
    *reinterpret_cast<uint32_t*>(rbx) = 0x80000000U;
    FUN_141b10d00(rbx + 0x28);
    Functor_141add350 functor;
    functor.vtable = &DAT_142c62ea8;
    functor.allocator = rbx;
    FUN_141b10d50(rbx + 0x28, &functor, 4, 8);
    return self;
}
}   // namespace f4m_141add350

// @f4 0x141add420
namespace f4m_141add420 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141add420: construct the array allocator and base, then return it.
void* FUN_141add420(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141add420

// @f4 0x141add4c0
namespace f4m_141add4c0 {
namespace {

// src: PC_PDB_2019 0x141add4c0
struct VolumeFadeDesc
{
    uint32_t uiRefCount;      // 0x00
    uint32_t uiFlags;         // 0x04
    uint64_t uiElapsedMS;     // 0x08
    float fStartVolume;       // 0x10
    float fTargetVolume;      // 0x14
    float fEndVolume;         // 0x18
    uint32_t uiFadeEndMS;     // 0x1c
    uint32_t uiDuckEndMS;     // 0x20
    uint32_t uiReturnEndMS;   // 0x24

    VolumeFadeDesc(
        float afStartVolume,
        float afTargetVolume,
        unsigned short ausFadeDurMS,
        unsigned short ausDuckDurMS,
        unsigned short ausReturnDurMS,
        float afEndVolume);
};

VolumeFadeDesc::VolumeFadeDesc(
    float afStartVolume,
    float afTargetVolume,
    unsigned short ausFadeDurMS,
    unsigned short ausDuckDurMS,
    unsigned short ausReturnDurMS,
    float afEndVolume)
{
    fStartVolume = afStartVolume;
    uiRefCount = 0;
    uiElapsedMS = 0;
    uiDuckEndMS = 0;
    uiReturnEndMS = 0;
    fTargetVolume = afTargetVolume;
    fEndVolume = afStartVolume;
    uiFadeEndMS = ausFadeDurMS;

    if (ausDuckDurMS != 0)
    {
        unsigned int uiDuckEnd = ausFadeDurMS + ausDuckDurMS;
        unsigned int uiReturnEnd;
        if (ausReturnDurMS != 0)
            uiReturnEnd = uiDuckEnd + ausReturnDurMS;
        else
            uiReturnEnd = uiDuckEnd + ausFadeDurMS;
        uiDuckEndMS = uiDuckEnd;
        uiReturnEndMS = uiReturnEnd;
        if (afEndVolume >= 0.0f)
            fEndVolume = afEndVolume;
    }
}

} // namespace
}   // namespace f4m_141add4c0

// @f4 0x141add530
namespace f4m_141add530 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141add530();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141add530()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141add530

// @f4 0x141add570
namespace f4m_141add570 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141add570();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::FUN_141add570()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141add570

// @f4 0x141add5b0
namespace f4m_141add5b0 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141add5b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTSmallArrayUint2PtrArray::FUN_141add5b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141add5b0

// @f4 0x141add5f0
namespace f4m_141add5f0 {
// FUN_141add5f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141add5f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141add5f0 {
    void FUN_141add5f0();

    SmallArrayAllocator_141add5f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141add5f0::FUN_141add5f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141add5f0

// @f4 0x141add630
namespace f4m_141add630 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141add630();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141add630()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141add630

// @f4 0x141add660
namespace f4m_141add660 {
// src: PC_PDB_2019 0x141add660
// BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys the
// components (each frees its small array), frees the heap block, then the BSTArrayBase and BSTArrayHeapAllocator
// parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSMultisoundComponent, reduced)
struct BSMultisoundComponent
{
    char unk00[0x30];
    BSTSmallArray<void*, 3> SoundsA;   // 30
    char unk58[0x68 - 0x58];
};

template class BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>;
}   // namespace f4m_141add660

// @f4 0x141add700
namespace f4m_141add700 {
// src: PC_PDB_2019 0x141add700
// BSTArray<(anonymous)::PendingAudioIO, BSTArrayHeapAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys
// the pending requests (each frees its small array), frees the heap block, then the BSTArrayBase and
// BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// A pending audio load (anonymous namespace in the original; reduced).
struct PendingAudioIO141add700
{
    char unk00[0x10];
    BSTSmallArray<void*, 4> CallbacksA;   // 10
};

template class BSTArray<PendingAudioIO141add700, BSTArrayHeapAllocator>;
}   // namespace f4m_141add700

// @f4 0x141add7a0
namespace f4m_141add7a0 {
// src: PC_PDB_2019 0x141add7a0
// BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys
// the resolutions (each frees its small array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSISoundDescriptor
{
public:
    // src: PC_PDB_2019 (BSISoundDescriptor::Resolution, reduced)
    struct Resolution
    {
        char unk00[0x30];
        BSTSmallArray<void*, 3> OutputsA;   // 30
    };
};

template class BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>;
}   // namespace f4m_141add7a0

// @f4 0x141add8c0
namespace f4m_141add8c0 {
struct Node_141add8c0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_141add8c0* next;
    };
    uint32_t count;
};

struct Tree_141add8c0;
extern "C" void FUN_141ad5830(Tree_141add8c0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_141add8c0* self, void* node);
extern "C" void FUN_141b13890(Tree_141add8c0* self);

struct Tree_141add8c0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_141add8c0* root;
    Node_141add8c0* freeList;

    void FUN_141add8c0();
};

void Tree_141add8c0::FUN_141add8c0() {
    Node_141add8c0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_141ad5830(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_141ad5830(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_141add8c0* cur = freeList; cur != nullptr; ) {
        Node_141add8c0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_141add8c0

// @f4 0x141adda50
namespace f4m_141adda50 {
extern void FUN_141b10fc0(BSTArrayBase* base) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

struct HeapArray141adda50 {
    ~HeapArray141adda50()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ArrayOwner141adda50 {
public:
    ~ArrayOwner141adda50() throw();

    void* unk00;
    HeapArray141adda50 first;
    HeapArray141adda50 second;
    HeapArray141adda50 third;
};

// src: reasoned name (destroys the three member arrays)
ArrayOwner141adda50::~ArrayOwner141adda50() throw()
{
}
}   // namespace f4m_141adda50

// @f4 0x141addd70
namespace f4m_141addd70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141ae2260(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141addd70(void* apArg1)
{
    FUN_141ae2260(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141addd70

// @f4 0x141adddf0
namespace f4m_141adddf0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141adddf0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141adddf0

// @f4 0x141addff0
namespace f4m_141addff0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141ae5780(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141addff0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141ae5780(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141addff0
