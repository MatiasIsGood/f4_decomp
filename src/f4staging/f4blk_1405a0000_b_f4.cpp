// src/f4staging/f4blk_1405a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405ab380
namespace f4m_1405ab380 {
class ScrapHeap;      // src: PDB 1.10.155
class TESForm;        // src: PDB 1.10.155
class TESObjectREFR;  // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSScrapArrayAllocator: the heap block of an array taken from the thread's scrap heap.  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;  // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;   // +0x10
};

// NiFormArray: a growing array of form pointers.  // src: PDB 1.10.155
class NiFormArray
{
public:
    void* __vftable;     // +0x00
    TESForm** pBase;     // +0x08
    uint32_t uiMaxSize;  // +0x10
    uint32_t uiSize;     // +0x14
    uint32_t uiElemSize; // +0x18
    uint32_t uiGrowBy;   // +0x1c
};

// IDLE_ANIM_ROOT: the animation roots that belong to one idle.  // src: PDB 1.10.155
struct IDLE_ANIM_ROOT
{
    NiFormArray ActionAnimA; // +0x00
    NiFormArray LooseAnimA;  // +0x20
    void* BehaviorGraphName; // +0x40
};

// BGSKeyword: the form half of an action.  // src: PDB 1.10.155
struct BGSKeyword
{
    char form[0x28]; // TESForm base, not modelled here
};

// BGSAction: an actor action; uiIndex selects its entry in the animation tables.  // src: PDB 1.10.155
struct BGSAction : BGSKeyword
{
    uint32_t uiIndex; // +0x28
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;               // +0x00
    BSScrapArrayAllocator* pAllocator; // +0x08

    explicit ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator)
        : vftable(DAT_142c49db8), pAllocator(apAllocator)
    {
    }
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool FUN_141b10d50(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* apBase);
// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void FUN_141b114b0(BSScrapArrayAllocator* apAllocator);
// NiFormArray::GetFormAt  // src: PDB 1.10.155
TESForm* FUN_1401e21e0(NiFormArray* apForms, uint32_t auiIndex);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct IdleAnimRootArray : BSScrapArrayAllocator, BSTArrayBase
{
    explicit IdleAnimRootArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(static_cast<BSTArrayBase*>(this));

        ScrapAllocatorFunctor functor(this);
        FUN_141b10d50(static_cast<BSTArrayBase*>(this), &functor, auiReserve, sizeof(IDLE_ANIM_ROOT*));
    }

    ~IdleAnimRootArray()
    {
        if (pBuffer != nullptr)
        {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }

    IDLE_ANIM_ROOT*& operator[](uint32_t auiIndex)
    {
        return static_cast<IDLE_ANIM_ROOT**>(pBuffer)[auiIndex];
    }
};

class TESIdleManager;

// TESIdleManager::GetIdleAnimRoot  // src: PDB 1.10.155
IDLE_ANIM_ROOT* FUN_1405aabb0(TESIdleManager* apManager, const TESObjectREFR* apActionRef);
// TESIdleManager::GetIdleAnimRootOverrides  // src: PDB 1.10.155
void FUN_1405aad20(TESIdleManager* apManager, const TESObjectREFR* apActionRef, IdleAnimRootArray* apRoots);

class TESIdleManager
{
public:
    bool HasAction(const TESObjectREFR* apActionRef, const BGSAction* apAction); // src: PC_PDB_2019 0x1405ab380

private:
    char idleArrayMap[0x40];   // IdleArrayMap
    char loadedIdleArray[0x18]; // LoadedIdleArray
};

// Whether the action has an animation root on the reference or on one of its override roots.
bool TESIdleManager::HasAction(const TESObjectREFR* apActionRef, const BGSAction* apAction)
{
    if (apActionRef == nullptr || apAction == nullptr)
        return false;

    IDLE_ANIM_ROOT* pIdleAnimRoot = FUN_1405aabb0(this, apActionRef);
    if (pIdleAnimRoot != nullptr && FUN_1401e21e0(&pIdleAnimRoot->ActionAnimA, apAction->uiIndex) != nullptr)
        return true;

    bool hasAction = false;
    IdleAnimRootArray overrideA(0x10);
    FUN_1405aad20(this, apActionRef, &overrideA);
    for (uint32_t i = 0; i < overrideA.size; ++i)
    {
        if (hasAction)
            break;

        IDLE_ANIM_ROOT* pRoot = overrideA[i];
        hasAction = pRoot != nullptr && FUN_1401e21e0(&pRoot->ActionAnimA, apAction->uiIndex) != nullptr;
    }
    return hasAction;
}
}   // namespace f4m_1405ab380

// @f4 0x1405abdd0
namespace f4m_1405abdd0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESFile;
class NiFormArray;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405abdd0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown1405abdd0Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A list of conditions.  src: PC_PDB_2019 TESIdleForm (field type)
class TESCondition {
public:
    void* pHead;
};

// src: PC_PDB_2019 IDLE_DATA
struct IDLE_DATA {
    uint8_t cLoopMin;
    uint8_t cLoopMax;
    uint8_t cFlags;
    uint16_t sReplayDelay;
};

// An idle animation form.  src: PC_PDB_2019 TESIdleForm
class TESIdleForm : public TESForm {
public:
    TESCondition Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

// A BSScrapArray<TESIdleForm*>.  src: PC_PDB_2019 0x1405abdd0 (parameter type)
class Unknown1405abdd0IdleArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    TESIdleForm* const& operator[](uint32_t index) const { return static_cast<TESIdleForm* const*>(pBuffer)[index]; }
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 0x1405abdd0 (parameter type)
class Unknown1405abdd0EventArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t count)
    {
        uint32_t newSize = size + count;
        if (newSize > uiAllocSize) {
            Unknown1405abdd0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = this;
            FUN_141b10f40(this, functor, uiAllocSize, newSize, sizeof(BSFixedString));
        }
    }

    void Add(const BSFixedString& item)
    {
        Unknown1405abdd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFixedString*>(pBuffer) + index) BSFixedString(item);
        }
    }
};

// Adds the animation event of each idle to arOutEvents.  src: PC_PDB_2019 0x1405abdd0 (GetEventsFromIdles, in an anonymous namespace)
void FUN_1405abdd0(const Unknown1405abdd0IdleArray& arIdles, Unknown1405abdd0EventArray& arOutEvents)
{
    arOutEvents.Reserve(arIdles.size);
    for (uint32_t i = 0; i < arIdles.size; ++i) {
        if (arIdles[i]) {
            arOutEvents.Add(arIdles[i]->AnimEventName);
        }
    }
}
}   // namespace f4m_1405abdd0
