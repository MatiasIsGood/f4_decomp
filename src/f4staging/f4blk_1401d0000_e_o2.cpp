// src/f4staging/f4blk_1401d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1401de6c0
namespace f4m_1401de6c0 {
extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// LocalMapCamera's default local-map view state.  src: RTTI (virtual function slot 9)
class LocalMapCamera {
public:
    void DefaultState();

private:
    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint64_t unk28; // 0x28
    uint32_t unk30; // 0x30
    float zoom;     // 0x34
    float yaw;      // 0x38
    float pitch;    // 0x3c
    float blend;    // 0x40
};

void LocalMapCamera::DefaultState() {
    zoom = DAT_145c08da0;
    yaw = DAT_145c08da4;
    pitch = DAT_145c08da8;
    float& blendRef = blend;
    blendRef = 0.5f;
}
}   // namespace f4m_1401de6c0

// @f4 0x1401de700
namespace f4m_1401de700 {
// src: PC_PDB_2019 0x1401de700
class NiCamera;

namespace BSGraphics
{
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_RESTORE = 5
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abReadOnly);
        void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };

    class Renderer
    {
    public:
        void Flush();
        void SetClearColor(float afRed, float afGreen, float afBlue, float afAlpha);
        void ClearColor();
        void DoZPrePass(NiCamera* apFirstPersonCamera, NiCamera* apWorldCamera, float afFPNear, float afFPFar,
                        float afNear, float afFar);
    };

    class State
    {
    public:
        void SetCameraData(const NiCamera* apCamera, bool abUseJitter, float afNear, float afFar);
    };

    // Per-context render state shadow; a dirty bit is raised when a mode changes.
    struct RendererShadowState
    {
        uint32_t uiStateUpdateFlags; // 0x00
        char pad04[0xbc];
        uint32_t uiDepthStencilStencilMode; // 0xc0
        char padc4[0xc];
        uint32_t uiDepthStencilDepthMode; // 0xd0
    };

    struct Context
    {
        char pad0000[0x1b70];
        RendererShadowState kShadowState; // 0x1b70
    };
}

extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::Context* DAT_1461ddc68;
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::State DAT_146541ef0;
extern bool DAT_146721bc6;
extern float DAT_146722010;
extern float DAT_146722014;
extern float DAT_146722018;
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;

namespace BSGraphics
{
    inline RendererShadowState* GetRendererShadowState()
    {
        Context* pContext = DAT_146a8cb20;
        return pContext ? &pContext->kShadowState : &DAT_1461ddc68->kShadowState;
    }

    inline void SetDepthStencilDepthMode(uint32_t aMode)
    {
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->uiDepthStencilDepthMode != aMode)
        {
            pState->uiStateUpdateFlags |= 0x10;
            pState->uiDepthStencilDepthMode = aMode;
        }
    }

    inline void SetDepthStencilStencilMode(uint32_t aMode)
    {
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->uiDepthStencilStencilMode != aMode)
        {
            pState->uiStateUpdateFlags |= 8;
            pState->uiDepthStencilStencilMode = aMode;
        }
    }
}

class BSShaderAccumulator
{
public:
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    void ClearEffectPasses();
    void RenderBatches(int aGroup, bool abAlpha, int aSubGroup);
    void ClearActivePasses(bool abDrawDecals);
};

void RenderLocalMapScene(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, int aAlbedoSpecRenderTarget,
                         int aNormalRenderTarget, int aDepthStencil)
{
    DAT_14384fd30.SetCurrentDepthStencilTarget(aDepthStencil, BSGraphics::SRTM_RESTORE, 0, false);
    DAT_14384fd30.SetCurrentRenderTarget(0, aAlbedoSpecRenderTarget, BSGraphics::SRTM_CLEAR);
    DAT_14384fd30.SetCurrentRenderTarget(1, aNormalRenderTarget, BSGraphics::SRTM_CLEAR);
    DAT_14384fd30.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_CLEAR);
    DAT_14384fd30.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_CLEAR);
    if (DAT_146721bc6)
    {
        DAT_14384fd30.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_CLEAR);
    }
    DAT_14384fd30.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_CLEAR);
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    DAT_1461e0900.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    DAT_1461e0900.ClearColor();
    DAT_1461e0900.Flush();
    BSGraphics::SetDepthStencilDepthMode(0);
    DAT_146541ef0.SetCameraData(apCamera, false, 0.0f, 1.0f);
    DAT_1461e0900.DoZPrePass(0, 0, 0.0f, 1.0f, 0.0f, 1.0f);
    apAccumulator->RenderOpaqueDecals();
    apAccumulator->RenderBatches(4, false, -1);
    apAccumulator->RenderBlendedDecals();
    BSGraphics::SetDepthStencilDepthMode(1);
    BSGraphics::SetDepthStencilStencilMode(0);
    DAT_1461e0900.Flush();
    DAT_1461e0900.SetClearColor(DAT_146722010, DAT_146722014, DAT_146722018, 1.0f);
    BSGraphics::SetDepthStencilDepthMode(1);
    apAccumulator->ClearEffectPasses();
    apAccumulator->ClearActivePasses(false);
}
}   // namespace f4m_1401de700

// @f4 0x1401de9e0
namespace f4m_1401de9e0 {
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

uint32_t FUN_141b10d80(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155

// BSTArray<unsigned __int64, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LocalMapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// A local-map cell holds a pointer to its data-component array.  // src: PDB 1.10.155
struct LocalMapCell {
    LocalMapArray* mapArray;  // +0x00
};

// The allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;
    void* allocator;
};

// <lambda_74ce9d00abd68d954279d61887a28760>::operator()  // src: PDB 1.10.155
uint32_t FUN_1401de9e0(LocalMapCell* apCell, uint64_t a2)
{
    LocalMapArray* array = apCell->mapArray;
    uint64_t value = a2;
    const void* vtable = DAT_142c4a948;
    uint32_t capacity = array->allocator.capacity;
    AllocatorFunctor functorStorage;
    BSTArrayBase::IAllocatorFunctor* functor = reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functorStorage);
    BSTArrayBase* arrayBase = &array->base;
    uint32_t itemSize = 8;
    functorStorage.vftable = vtable;
    functorStorage.allocator = array;
    uint32_t index = FUN_141b10d80(arrayBase, *functor, capacity, itemSize);
    if (index != 0xFFFFFFFFu) {
        uint64_t* slot = reinterpret_cast<uint64_t*>(array->allocator.data) + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
    return 1;
}
}   // namespace f4m_1401de9e0

// @f4 0x1401deac0
namespace f4m_1401deac0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401deac0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401deac0

// @f4 0x1401deb40
namespace f4m_1401deb40 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401deb40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401deb40

// @f4 0x1401debd0
namespace f4m_1401debd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401debd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401debd0

// @f4 0x1401debf0
namespace f4m_1401debf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401debf0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401debf0

// @f4 0x1401dec40
namespace f4m_1401dec40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401dec40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401dec40

// @f4 0x1401dec90
namespace f4m_1401dec90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401dec90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401dec90

// @f4 0x1401ded50
namespace f4m_1401ded50 {
class TESObjectCELL;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESObjectCELL* ItemPtr;
typedef int (*ItemOrder)(TESObjectCELL*, TESObjectCELL*);

// src: PC_PDB_2019 0x1401ded50
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1401ded50

// @f4 0x1401dee40
namespace f4m_1401dee40 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1401ded50(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1401dee40(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1401ded50(range, items, low, high);
        if (split != 0) {
            FUN_1401dee40(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1401dee40

// @f4 0x1401def00
namespace f4m_1401def00 {
// BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::ForEach
// src: PDB 1.10.155

struct TESObjectCELL;

struct SceneBlock {
    TESObjectCELL* cells[32];
    SceneBlock* next;
};

struct SceneArena {
    void* owner;
    SceneBlock* currentBlock;
    void* heap;
    void* scrap;
    void* ring;
    void* freeList;
    TESObjectCELL** cursor;
    unsigned int remaining;
};

struct AccumulateSceneFunctor {
    int operator()(TESObjectCELL* cell);
};

int FUN_1401df940(AccumulateSceneFunctor* self, TESObjectCELL* cell);

inline int AccumulateSceneFunctor::operator()(TESObjectCELL* cell)
{
    return FUN_1401df940(this, cell);
}

int FUN_1401def00(SceneArena* arena, AccumulateSceneFunctor* functor)
{
    SceneBlock* block = arena->currentBlock;
    unsigned int remaining = arena->remaining;
    TESObjectCELL** cursor = arena->cursor;
    TESObjectCELL** end = block->cells + 32;
    int keepGoing = 1;

    while (remaining != 0) {
        --remaining;
        if (keepGoing != 1)
            break;
        keepGoing = functor->operator()(*cursor);
        ++cursor;
        if (cursor >= end) {
            block = block->next;
            if (block) {
                cursor = block->cells;
                end = block->cells + 32;
            }
        }
    }
    return keepGoing;
}
}   // namespace f4m_1401def00

// @f4 0x1401def90
namespace f4m_1401def90 {
class ScrapHeap;
class TESObjectCELL;

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401def90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<TESObjectCELL*> on the heap allocator.
class Unknown1401def90Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESObjectCELL* const& item)
    {
        Unknown1401def90Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESObjectCELL*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESObjectCELL**>(data) + index) TESObjectCELL*(item);
        }
    }
};

// The lambda visited on every cell: collects the cells into an array.
struct Unknown1401def90Lambda {
    BSContainer::ForEachResult operator()(TESObjectCELL* const& apCell) const
    {
        TESObjectCELL* pCell = apCell;
        cells->Add(pCell);
        return BSContainer::kContinue;
    }

    Unknown1401def90Array* cells;
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1401def90
class Unknown1401def90Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        TESObjectCELL* cBuffer[32];
        Page* pNext;
    };

    // A position in the pages.
    struct Iterator {
        Iterator(Page* apPage, TESObjectCELL** apPos) : pPage(apPage), pPos(apPos), pEnd(apPage->cBuffer + 32) {}
        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                    pEnd = pPage->cBuffer + 32;
                }
            }
            return *this;
        }

        Page* pPage;
        TESObjectCELL** pPos;
        TESObjectCELL** pEnd;
    };

    // Visits every cell from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult FUN_1401def90(const Unknown1401def90Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    TESObjectCELL** pCurrAddPos;
    TESObjectCELL** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown1401def90Arena::FUN_1401def90(const Unknown1401def90Lambda& aFunctor) const
{
    Iterator iter(pHead, pCurrHeadPos);
    uint32_t count = Size;
    while (count) {
        --count;
        aFunctor(*iter.pPos);
        ++iter;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401def90
