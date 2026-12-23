// src/f4staging/f4blk_140290000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x14029e070
namespace f4m_14029e070 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14029e070(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14029e070

// @f4 0x14029e0f0
namespace f4m_14029e0f0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14029e0f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14029e0f0

// @f4 0x14029e180
namespace f4m_14029e180 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14029e180(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14029e180

// @f4 0x14029e1a0
namespace f4m_14029e1a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14029e1a0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14029e1a0

// @f4 0x14029e1f0
namespace f4m_14029e1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14029e1f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14029e1f0

// @f4 0x14029e240
namespace f4m_14029e240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14029e240(ManagedObject* const& object)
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
}   // namespace f4m_14029e240

// @f4 0x14029e400
namespace f4m_14029e400 {
extern "C" void* FUN_1402a1c00(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t FUN_14029e400(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(FUN_1402a1c00(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_14029e400

// @f4 0x14029e440
namespace f4m_14029e440 {
void* FUN_1402a1c90();
void FUN_14029fa70(void*, void*);

void FUN_14029e440(void*, void* object)
{
    void* result = FUN_1402a1c90();
    if (result != 0) {
        FUN_14029fa70(result, object);
    }
}
}   // namespace f4m_14029e440

// @f4 0x14029e470
namespace f4m_14029e470 {
// src: PC_PDB_2019 0x14029e470

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSDismember {
	struct SortedBoneData {
		unsigned char ucIndex;
		float fAveragedWeight;
	};
}

struct BoneWeightFunctor {
	bool operator()(const BSDismember::SortedBoneData& arLeft, const BSDismember::SortedBoneData& arRight) const
	{
		return arLeft.fAveragedWeight < arRight.fAveragedWeight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pFirst = (unsigned __int64*)&arArray[uiLow];
			unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
			unsigned __int64 kTemp = *pFirst;
			*pFirst = *pSecond;
			*pSecond = kTemp;
		}
	}
	unsigned __int64* pFirst = (unsigned __int64*)&arArray[aiLowIndex];
	unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pSecond;
	*pSecond = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSDismember::SortedBoneData, BoneWeightFunctor, BSScrapArrayAllocator>(BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>&, const BoneWeightFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14029e470

// @f4 0x14029e590
namespace f4m_14029e590 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_14029e470(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_14029e590(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_14029e470(sorter, data, low, high);
            if (pivot != 0)
                FUN_14029e590(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14029e590

// @f4 0x14029e620
namespace f4m_14029e620 {
// addr: 0x14029e620
// src: reasoned

void __fastcall FUN_14029f6b0(void* dst, const void* src);

struct ConnectedTRI_14029e620 {
    uint64_t uiMyTriID;
    char data8[32];
    uint8_t bVisited;
};

struct ConnectedTRIArray_14029e620 {
    void* pad0;
    ConnectedTRI_14029e620* pBuffer;
};

void __fastcall FUN_14029e620(ConnectedTRIArray_14029e620* pArray, uint32_t aiStartIndex, uint32_t aiCount, const ConnectedTRI_14029e620* apItem)
{
    ConnectedTRI_14029e620* pCurrent = &pArray->pBuffer[aiStartIndex];
    if (aiCount != 0) {
        uint64_t count = aiCount;
        do {
            if (pCurrent != nullptr) {
                pCurrent->uiMyTriID = apItem->uiMyTriID;
                FUN_14029f6b0(pCurrent->data8, apItem->data8);
                pCurrent->bVisited = apItem->bVisited;
            }
            ++pCurrent;
            --count;
        } while (count != 0);
    }
}
}   // namespace f4m_14029e620

// @f4 0x14029e760
namespace f4m_14029e760 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14029df10(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14029e760(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14029df10(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14029e760

// @f4 0x14029e7d0
namespace f4m_14029e7d0 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSGeometrySegmentData
{
public:
    bool IsSubSegmentCuttable(unsigned int auiSegment, unsigned int auiSubSegment) const;
    unsigned int FindFirstEmptyCutOffsetEntry(unsigned int auiSegment, unsigned int auiSubSegment);
    void SetValidCutOffset(unsigned int auiSegment, unsigned int auiSubSegment,
                           unsigned int auiEntry, float afOffset) const;
};

namespace BSDismember
{
    struct MeatCapData
    {
        unsigned char data[0x347158];
    };

    class DismembermentData
    {
    public:
        MeatCapData kMeatCapData;
        unsigned int uiSubSegment;
    };

    bool ProcessSegmentFaceCut(DismembermentData*, bool, bool, bool, bool&);
    bool ValidateMeatCapData(MeatCapData*);
}

struct lambda_58e31d7c1dd6056d2cf2741969a949de
{
    BSDismember::DismembermentData*& rpDismembermentData;
    BSGeometrySegmentData*& rpSegmentData;
    unsigned int& ruiSegment;
    BSGeometrySegmentData*& rpValidCutData;
    float& rfCutOffset;
    bool& rbNoFreeCutOffset;

    __forceinline BSContainer::ForEachResult operator()(unsigned int auiSubSegment) const
    {
        rpDismembermentData->uiSubSegment = auiSubSegment;
        if (rpSegmentData->IsSubSegmentCuttable(ruiSegment, rpDismembermentData->uiSubSegment)) {
            bool bFaceCut;
            BSDismember::ProcessSegmentFaceCut(rpDismembermentData, false, false, false, bFaceCut);
            // Q14: Name the meat cap before validation.
            BSDismember::MeatCapData& rMeatCapData = rpDismembermentData->kMeatCapData;
            if (BSDismember::ValidateMeatCapData(&rMeatCapData)) {
                const unsigned int uiEntry =
                    rpSegmentData->FindFirstEmptyCutOffsetEntry(ruiSegment, auiSubSegment);
                if (uiEntry != static_cast<unsigned int>(-1))
                    rpValidCutData->SetValidCutOffset(
                        ruiSegment, rpDismembermentData->uiSubSegment, uiEntry, rfCutOffset);
                else
                    rbNoFreeCutOffset = true;
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

template <unsigned int Alignment>
class BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

// src: PC_PDB_2019 0x14029e7d0
template <>
template <>
BSContainer::ForEachResult BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::
    ForEach(const lambda_58e31d7c1dd6056d2cf2741969a949de& aFunctor) const
{
    const Page* pPage = pHead;
    unsigned int uiRemaining = Size;
    const unsigned int* pItem = reinterpret_cast<const unsigned int*>(pCurrHeadPos);
    const unsigned int* pEnd = pPage->aItems + 32;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (uiRemaining--) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(*pItem);
        ++pItem;
        if (pItem >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pItem = pPage->aItems;
                pEnd = pPage->aItems + 32;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_14029e7d0

// @f4 0x14029e970
namespace f4m_14029e970 {
struct ChunkPage_14029e970 {
    uint64_t items[32];
    ChunkPage_14029e970* next;
};

extern "C" void FUN_1402997c0(void* obj, uint64_t item);

struct ChunkQueue_14029e970 {
    uint64_t u00;
    ChunkPage_14029e970* headPage;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t* headPtr;
    uint32_t count;

    uint32_t FUN_14029e970(void*** visitor);
};

// Iterates over queued items across 256-byte pages and invokes FUN_1402997c0 for each.
// src: reasoned name
uint32_t ChunkQueue_14029e970::FUN_14029e970(void*** visitor) {
    ChunkPage_14029e970* page = headPage;
    uint32_t rem = count;
    uint64_t* cur = headPtr;
    uint64_t* pageEnd = page->items + 32;
    while (rem) {
        --rem;
        FUN_1402997c0(**visitor, *cur);
        ++cur;
        if (cur >= pageEnd) {
            page = page->next;
            if (page) {
                cur = page->items;
                pageEnd = page->items + 32;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14029e970

// @f4 0x14029ea10
namespace f4m_14029ea10 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14029c3d0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14029ea10(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14029c3d0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14029ea10

// @f4 0x14029ea80
namespace f4m_14029ea80 {
// addr: 0x14029ea80
// src: PC_PDB_2019 0x14029ea80
// src: public symbol name, PC_PDB_2019 0x14029ea80

struct Shared_14029ea80
{
    uint8_t pad00[0x60];
    uint8_t bFlag;
    void FUN_1402a12b0() throw();
};

struct SegData_14029ea80
{
    uint8_t pad00[0x10];
    Shared_14029ea80* pShared;
};

struct Geom_14029ea80
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual SegData_14029ea80* GetSegments();
};

struct Block_14029ea80
{
    Geom_14029ea80* items[32];
    Block_14029ea80* pNext;
};

struct Ref_14029ea80;
struct Actor_14029ea80;
void FUN_1402993d0(Ref_14029ea80* a) throw();
void FUN_1402997c0(Actor_14029ea80* a, Geom_14029ea80* g) throw();

struct Lambda_14029ea80
{
    bool* pFlag;
    Ref_14029ea80** ppActor;
};

struct Arena_14029ea80
{
    uint64_t pad00;
    Block_14029ea80* pHead;
    uint8_t pad10[0x20];
    Geom_14029ea80** pCurr;
    uint32_t uiSize;
};

int FUN_14029ea80(Arena_14029ea80* self, const Lambda_14029ea80* f) throw()
{
    Block_14029ea80* pBlock = self->pHead;
    uint32_t n = self->uiSize;
    Geom_14029ea80** p = self->pCurr;
    Geom_14029ea80** pEnd = pBlock->items + 32;
    while (n != 0)
    {
        n--;
        if (*f->pFlag)
        {
            if ((*p)->GetSegments())
            {
                SegData_14029ea80* s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->FUN_1402a12b0();
                s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->bFlag = 0;
            }
        }
        FUN_1402993d0(*f->ppActor);
        FUN_1402997c0((Actor_14029ea80*)*f->ppActor, *p);
        p++;
        if (p >= pEnd)
        {
            pBlock = pBlock->pNext;
            if (pBlock)
            {
                p = pBlock->items;
                pEnd = pBlock->items + 32;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14029ea80

// @f4 0x14029eb70
namespace f4m_14029eb70 {
struct Entry14029eb70;
struct Visitor14029eb70;

struct EntryArray14029eb70 {
    Entry14029eb70** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry14029eb70** At(uint32_t index) const
    {
        Entry14029eb70** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

int32_t FUN_14029c6b0(Visitor14029eb70* visitor, Entry14029eb70** entry);

// Visits every entry; stops and returns the result as soon as one is not 1 (continue).
int32_t FUN_14029eb70(EntryArray14029eb70* array, Visitor14029eb70* visitor)
{
    int32_t result = 1;
    Entry14029eb70** it = array->At(0);
    Entry14029eb70** end = array->At(array->size);
    for (; it != end; ++it) {
        result = FUN_14029c6b0(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14029eb70

// @f4 0x14029ec60
namespace f4m_14029ec60 {
namespace BSContainer
{
    enum ForEachResult { kAbort = 0, kContinue = 1 };
}

class BSFlattenedBoneTree
{
public:
    struct FlattenedBone
    {
        char pad00[0x82];
        uint16_t firstChild;     // 0x82
        uint16_t childCount;    // 0x84
        uint16_t nextSibling;    // 0x86
        char pad88[0xa0 - 0x88];
    };

    template <class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;

    char pad00[0x148];
    FlattenedBone* pBoneA;      // 0x148
};

// src: PC_PDB_2019 0x14029ec60
template <class F>
BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const F& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const FlattenedBone& bone = pBoneA[aBoneIndex];
    int count = bone.childCount;
    if (count)
    {
        uint16_t child = bone.firstChild;
        for (int i = 0; i < count; ++i)
        {
            const FlattenedBone& current = pBoneA[(int16_t)child];
            result = arFunctor(*this, (int16_t)child);
            if (result == BSContainer::kAbort)
                break;
            child = current.nextSibling;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild<std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)> >(int, const std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)>&) const;
}   // namespace f4m_14029ec60

// @f4 0x14029ed20
namespace f4m_14029ed20 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern const unsigned char DAT_142c6a6e8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct NiNode
{
    uint8_t reserved00[0x10];
    uint8_t kName[8];
};

struct ActorRef_14029ed20;
struct ActorVtable_14029ed20
{
    void* reservedSlots[139];
    NiNode* (*GetRootNode)(ActorRef_14029ed20* actor, int mode);
};

struct ActorRef_14029ed20
{
    ActorVtable_14029ed20* vtable;
};

struct BSGeometrySegmentData
{
    uint8_t reserved00[0x2c];
    uint32_t uiNumSegments;
    uint8_t reserved30[0xd];
    uint8_t bIgnoreSegments;
};

struct ProcessBoneCallable;
struct BGSBodyPart;

struct DismembermentFunctor
{
    ActorRef_14029ed20** apActor;
    BSGeometrySegmentData** psegdata;
    ProcessBoneCallable* processBone;
    inline void operator()(BGSBodyPart* part) const;
};

struct BGSBodyPart
{
    uint8_t reserved00[0x114];
    uint8_t cFlags;
    uint8_t cType;
    uint8_t reserved116[0xa];
    uint8_t cGeometrySegmentIndex;
};

struct DismembermentFunctor;

struct BGSBodyPartData
{
    uint8_t reserved00[0x58];
    BGSBodyPart* pPartArray[26];

    void FUN_14029ed20(DismembermentFunctor* arFunctor);
};

struct BoneTree;

struct BoneFunctionImpl;
struct BoneTreeFunction;

struct BoneFunctionVtable
{
    void* reservedSlots[4];
    void (*_Delete_this)(BoneFunctionImpl* impl, bool deallocate);
};

struct BoneFunctionBase
{
    const BoneFunctionVtable* vtable;

    BoneFunctionBase(const BoneFunctionVtable* vtable_) : vtable(vtable_) {}
    BoneFunctionBase() : vtable(nullptr) {}
};

struct BoneTreeFunction;

struct BoneCallable
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneCallable(ProcessBoneCallable* processBone_, const unsigned int* segmentIndex_, BoneTreeFunction* function_)
        : processBone(processBone_), segmentIndex(segmentIndex_), function(function_)
    {
    }
};

struct BoneFunctionImpl : BoneFunctionBase
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneFunctionImpl() {}
    BoneFunctionImpl(BoneCallable callable)
        : BoneFunctionBase((const BoneFunctionVtable*)DAT_142c6a6e8), processBone(callable.processBone), segmentIndex(callable.segmentIndex), function(callable.function)
    {
    }
};

struct BoneTreeFunction
{
    uint8_t space[0x18];
    BoneFunctionImpl* impl;
};

struct FallbackVisitor
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
};

NiNode* FUN_140d6fe20(ActorRef_14029ed20* actor, unsigned int limb) throw(); // Q14:
BoneTree* FUN_141ba1eb0(NiNode* rootNode, int mode) throw(); // Q14:
void FUN_141b0f450(void* cbuffer, unsigned int* initFence) throw(); // Q14:
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int alignment, bool aligned) throw(); // Q14:
void FUN_14029c9c0(ProcessBoneCallable* processBone, NiNode* node, unsigned int segmentIndex) throw(); // Q14:
int FUN_141ba1860(BoneTree* boneTree, const uint8_t* name) throw(); // Q14:
int FUN_14029ec60(BoneTree* boneTree, int boneIndex, BoneTreeFunction* function) throw(); // Q14:
void FUN_14029f1f0(NiNode* node, FallbackVisitor* visitor) throw(); // Q14:

inline void DismembermentFunctor::operator()(BGSBodyPart* part) const
{
    uint8_t cFlags = part->cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int cType = part->cType;
        unsigned int cGeometrySegmentIndex = part->cGeometrySegmentIndex;
        NiNode* nodeFromBodyPart = FUN_140d6fe20(*this->apActor, cType);
        if (nodeFromBodyPart != nullptr)
        {
            BSGeometrySegmentData* segmentData = *this->psegdata;
            unsigned int uiNumSegments = 1;
            if (segmentData->bIgnoreSegments == 0)
                uiNumSegments = segmentData->uiNumSegments;
            if (uiNumSegments > cGeometrySegmentIndex)
            {
                NiNode* rootNode = (*this->apActor)->vtable->GetRootNode(*this->apActor, 0);
                BoneTree* boneTree = FUN_141ba1eb0(rootNode, 1);
                if (boneTree != nullptr)
                {
                    ProcessBoneCallable* processBone = this->processBone;
                    BoneTreeFunction function;
                    BoneFunctionImpl stackImpl;
                    stackImpl.vtable = (const BoneFunctionVtable*)DAT_142c6a6e8;
                    stackImpl.processBone = processBone;
                    stackImpl.segmentIndex = &cGeometrySegmentIndex;
                    stackImpl.function = &function;
                    BoneTreeFunction* functionPtr = &function;
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    BoneFunctionImpl* impl = (BoneFunctionImpl*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
                    if (impl == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    impl = new (impl) BoneFunctionImpl(stackImpl);
                    function.impl = impl;
                    FUN_14029c9c0(this->processBone, nodeFromBodyPart, cGeometrySegmentIndex);
                    int boneIndex = FUN_141ba1860(boneTree, nodeFromBodyPart->kName);
                    FUN_14029ec60(boneTree, boneIndex, functionPtr);
                    if (function.impl != nullptr)
                        function.impl->vtable->_Delete_this(function.impl, function.impl != (BoneFunctionImpl*)function.space);
                }
                else
                {
                    FallbackVisitor visitor;
                    visitor.processBone = this->processBone;
                    visitor.segmentIndex = &cGeometrySegmentIndex;
                    FUN_14029f1f0(nodeFromBodyPart, &visitor);
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14029ed20
void BGSBodyPartData::FUN_14029ed20(DismembermentFunctor* arFunctor)
{
    for (unsigned int i = 0; i < 26; ++i)
    {
        if (pPartArray[i])
        {
            (*arFunctor)(pPartArray[i]);
        }
    }
}
}   // namespace f4m_14029ed20

// @f4 0x14029ef10
namespace f4m_14029ef10 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_14029e470(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_14029e590(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_14029ef10(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_14029e470(list, context, 0, last);
            if (pivot != 0)
                FUN_14029e590(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_14029e590(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14029ef10

// @f4 0x14029ef90
namespace f4m_14029ef90 {
class NiNode;
class BSGeometry;
class BSSubIndexTriShape;

// src: RTTI / vtable layout (slot 4 IsNode, slot 8 IsGeometry, slot 13 IsSubIndexTriShape return this in the
// matching classes)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();

    long m_uiRefCount;  // 08 (NiRefObject)
};

class BSGeometry : public NiAVObject
{
};

class BSSubIndexTriShape : public BSGeometry
{
};

class NiNode : public NiAVObject
{
public:
    char pad10[0x110];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

// src: Gamebryo NiPointer (smart pointer that holds a reference)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE>; only what this function uses)
template <class T, class Allocator, unsigned int PAGE>
class BSTObjectArena
{
public:
    template <class Arg>
    void Add(Arg arg)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arg);
    }

private:
    void* Reserve();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    typedef BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32> SubIndexArena;

    // The geometry visitor of this instantiation (BSDismemberUtils): collects every sub-index tri shape.
    struct CollectSubIndexTriShapes
    {
        BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSSubIndexTriShape* pShape = apGeometry->IsSubIndexTriShape();
            if (pShape)
                rArena.Add(pShape);
            return kContinue;
        }

        SubIndexArena& rArena;
    };

    // src: PC_PDB_2019 (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the visitor on each geometry)
    template <class Visitor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* pGeometry = apAVObject->IsGeometry();
            if (pGeometry) {
                result = visitor(pGeometry);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    uint32_t count = pNode->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* pChild = pNode->children[i];
                        result = TraverseScenegraphGeometries(pChild, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<CollectSubIndexTriShapes>(NiAVObject* apAVObject,
        const CollectSubIndexTriShapes& visitor);
}
}   // namespace f4m_14029ef90
