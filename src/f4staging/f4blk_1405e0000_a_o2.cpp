// src/f4staging/f4blk_1405e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x1405ea0e0
namespace f4m_1405ea0e0 {
// addr: 0x1405ea1a0
// src: public symbol PC_PDB_2019 0x1405ea1a0

struct BGSDialogueBranch_1405ea1a0;

struct TESTopic_1405ea1a0
{
    uint8_t pad00[0x32];
    uint16_t eSubtype; // +0x32
};

enum ForEachResult_1405ea1a0
{
    kStop_1405ea1a0 = 0,
    kContinue_1405ea1a0 = 1
};

struct TopicArray_1405ea1a0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct TopicIterator_1405ea1a0
    {
        TESTopic_1405ea1a0** p;
        TESTopic_1405ea1a0*& operator*() const { return *p; }
        TopicIterator_1405ea1a0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405ea1a0** o) const { return p != o; }
    };
    TopicIterator_1405ea1a0 begin() { TopicIterator_1405ea1a0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data); return r; }
    TESTopic_1405ea1a0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data) + size; }

    template <class Functor>
    ForEachResult_1405ea1a0 ForEach(Functor& aFunctor)
    {
        ForEachResult_1405ea1a0 eResult = kContinue_1405ea1a0;
        TopicIterator_1405ea1a0 it = begin();
        TESTopic_1405ea1a0** itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != kContinue_1405ea1a0)
                break;
        }
        return eResult;
    }
};

struct HasHellosFunctor_1405ea1a0
{
    bool bHasHellos;

    ForEachResult_1405ea1a0 operator()(TESTopic_1405ea1a0* apTopic)
    {
        if (apTopic->eSubtype == 0x76)
            bHasHellos = true;
        return kContinue_1405ea1a0;
    }
};

struct ForEachTopicFunctor_1405ea1a0
{
    HasHellosFunctor_1405ea1a0& rFunctor;

    ForEachResult_1405ea1a0 operator()(BGSDialogueBranch_1405ea1a0* /*apBranch*/, TopicArray_1405ea1a0* apTopics) const
    {
        if (apTopics)
            return apTopics->ForEach(rFunctor);
        return kContinue_1405ea1a0;
    }
};

struct BranchTopicEntry_1405ea1a0
{
    static bool IsSlotUnused(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
    {
        return apEntry < apEnd && apEntry->pNext == 0;
    }

    BGSDialogueBranch_1405ea1a0* pKey;      // +0x00
    TopicArray_1405ea1a0* pValue;           // +0x08
    BranchTopicEntry_1405ea1a0* pNext;      // +0x10
};

struct BranchTopicTable_1405ea1a0
{
    uint32_t uiPad00;                       // +0x00
    uint32_t uiSize;                        // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiGood;                        // +0x0C
    void* pEOL;                             // +0x10
    void* pAllocPad;                        // +0x18
    const BranchTopicEntry_1405ea1a0* pTable; // +0x20

    struct BranchTopicIterator_1405ea1a0
    {
        const BranchTopicEntry_1405ea1a0* pEntry;
        const BranchTopicEntry_1405ea1a0* pEnd;

        BranchTopicIterator_1405ea1a0(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
            : pEntry(apEntry), pEnd(apEnd) {}

        BranchTopicIterator_1405ea1a0& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const BranchTopicEntry_1405ea1a0* apOther) const
        {
            return pEntry != apOther;
        }

        const BranchTopicEntry_1405ea1a0& operator*() const { return *pEntry; }
    };

    BranchTopicIterator_1405ea1a0 begin() const
    {
        const BranchTopicEntry_1405ea1a0* pEntry = 0;
        const BranchTopicEntry_1405ea1a0* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pEntry = pTable;
            while (BranchTopicEntry_1405ea1a0::IsSlotUnused(pEntry, pEnd))
                ++pEntry;
        }
        return BranchTopicIterator_1405ea1a0(pEntry, pEnd);
    }

    const BranchTopicEntry_1405ea1a0* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }

    void FUN_1405ea0e0(const ForEachTopicFunctor_1405ea1a0& aFunctor) const;
};

void BranchTopicTable_1405ea1a0::FUN_1405ea0e0(const ForEachTopicFunctor_1405ea1a0& aFunctor) const
{
    BranchTopicIterator_1405ea1a0 it = begin();
    const BranchTopicEntry_1405ea1a0* pLast = end();
    while (it != pLast)
    {
        aFunctor((*it).pKey, (*it).pValue);
        ++it;
    }
}
}   // namespace f4m_1405ea0e0

// @f4 0x1405ea1a0
namespace f4m_1405ea1a0 {
// addr: 0x1405ea1a0
// src: public symbol PC_PDB_2019 0x1405ea1a0

struct BGSDialogueBranch_1405ea1a0;

struct TESTopic_1405ea1a0
{
    uint8_t pad00[0x32];
    uint16_t eSubtype; // +0x32
};

enum ForEachResult_1405ea1a0
{
    kStop_1405ea1a0 = 0,
    kContinue_1405ea1a0 = 1
};

struct TopicArray_1405ea1a0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct TopicIterator_1405ea1a0
    {
        TESTopic_1405ea1a0** p;
        TESTopic_1405ea1a0*& operator*() const { return *p; }
        TopicIterator_1405ea1a0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405ea1a0** o) const { return p != o; }
    };
    TopicIterator_1405ea1a0 begin() { TopicIterator_1405ea1a0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data); return r; }
    TESTopic_1405ea1a0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405ea1a0**>(data) + size; }

    template <class Functor>
    ForEachResult_1405ea1a0 ForEach(Functor& aFunctor)
    {
        ForEachResult_1405ea1a0 eResult = kContinue_1405ea1a0;
        TopicIterator_1405ea1a0 it = begin();
        TESTopic_1405ea1a0** itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != kContinue_1405ea1a0)
                break;
        }
        return eResult;
    }
};

struct HasHellosFunctor_1405ea1a0
{
    bool bHasHellos;

    ForEachResult_1405ea1a0 operator()(TESTopic_1405ea1a0* apTopic)
    {
        if (apTopic->eSubtype == 0x58)
            bHasHellos = true;
        return kContinue_1405ea1a0;
    }
};

struct ForEachTopicFunctor_1405ea1a0
{
    HasHellosFunctor_1405ea1a0& rFunctor;

    ForEachResult_1405ea1a0 operator()(BGSDialogueBranch_1405ea1a0* /*apBranch*/, TopicArray_1405ea1a0* apTopics) const
    {
        if (apTopics)
            return apTopics->ForEach(rFunctor);
        return kContinue_1405ea1a0;
    }
};

struct BranchTopicEntry_1405ea1a0
{
    static bool IsSlotUnused(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
    {
        return apEntry < apEnd && apEntry->pNext == 0;
    }

    BGSDialogueBranch_1405ea1a0* pKey;      // +0x00
    TopicArray_1405ea1a0* pValue;           // +0x08
    BranchTopicEntry_1405ea1a0* pNext;      // +0x10
};

struct BranchTopicTable_1405ea1a0
{
    uint32_t uiPad00;                       // +0x00
    uint32_t uiSize;                        // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiGood;                        // +0x0C
    void* pEOL;                             // +0x10
    void* pAllocPad;                        // +0x18
    const BranchTopicEntry_1405ea1a0* pTable; // +0x20

    struct BranchTopicIterator_1405ea1a0
    {
        const BranchTopicEntry_1405ea1a0* pEntry;
        const BranchTopicEntry_1405ea1a0* pEnd;

        BranchTopicIterator_1405ea1a0(const BranchTopicEntry_1405ea1a0* apEntry, const BranchTopicEntry_1405ea1a0* apEnd)
            : pEntry(apEntry), pEnd(apEnd) {}

        BranchTopicIterator_1405ea1a0& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const BranchTopicEntry_1405ea1a0* apOther) const
        {
            return pEntry != apOther;
        }

        const BranchTopicEntry_1405ea1a0& operator*() const { return *pEntry; }
    };

    BranchTopicIterator_1405ea1a0 begin() const
    {
        const BranchTopicEntry_1405ea1a0* pEntry = 0;
        const BranchTopicEntry_1405ea1a0* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pEntry = pTable;
            while (BranchTopicEntry_1405ea1a0::IsSlotUnused(pEntry, pEnd))
                ++pEntry;
        }
        return BranchTopicIterator_1405ea1a0(pEntry, pEnd);
    }

    const BranchTopicEntry_1405ea1a0* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }

    void FUN_1405ea1a0(const ForEachTopicFunctor_1405ea1a0& aFunctor) const;
};

void BranchTopicTable_1405ea1a0::FUN_1405ea1a0(const ForEachTopicFunctor_1405ea1a0& aFunctor) const
{
    BranchTopicIterator_1405ea1a0 it = begin();
    const BranchTopicEntry_1405ea1a0* pLast = end();
    while (it != pLast)
    {
        aFunctor((*it).pKey, (*it).pValue);
        ++it;
    }
}
}   // namespace f4m_1405ea1a0

// @f4 0x1405ea260
namespace f4m_1405ea260 {
extern "C" uint32_t FUN_1405e2d30(void* visitor, uint64_t key, uint64_t val);

struct _1405ea260_Entry {
    uint64_t key;
    uint64_t val;
    _1405ea260_Entry* next;
};

struct _1405ea260_Iter {
    _1405ea260_Entry* cur;
    _1405ea260_Entry* end;

    _1405ea260_Iter(_1405ea260_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1405ea260_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1405ea260_Entry* entries;

    _1405ea260_Iter Begin() const {
        return _1405ea260_Iter(entries, cap);
    }

    _1405ea260_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _1405ea260_TraverseEntries(_1405ea260_Table* table, void* visitor) {
    _1405ea260_Iter it = table->Begin();
    _1405ea260_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1405e2d30(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1405ea260

// @f4 0x1405ea310
namespace f4m_1405ea310 {
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >
// src: PC_PDB_2019 0x1405ea310
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace { struct CheckRefAgainstConditionsFunc { void* p; }; }

class TESObjectCELL;
BSContainer::ForEachResult FUN_1405ea7c0(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc); // TESObjectCELL::ForEachReference<...>

template <class F> struct ForEachReferenceFunc
{
    F& rFunc;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return FUN_1405ea7c0(apCell, rFunc); }
};

template <class T> struct NiTPrimitiveArray_1405ea310
{
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class TESDataHandler
{
public:
    char pad[0xf60];
    NiTPrimitiveArray_1405ea310<TESObjectCELL*> interiorCells; // +0xf60
    template <class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

template <class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    unsigned int uiCount = interiorCells.m_usSize;
    unsigned int i = 0;
    if (apStartInt)
    {
        for (; i < uiCount; i++)
        {
            if (apStartInt == interiorCells.m_pBase[i])
                break;
        }
    }
    for (; i < uiCount && result == BSContainer::kContinue; i++)
    {
        TESObjectCELL* pCell = interiorCells.m_pBase[i];
        if (pCell)
            result = arFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc> >(const ForEachReferenceFunc<CheckRefAgainstConditionsFunc>&, TESObjectCELL*);
}   // namespace f4m_1405ea310

// @f4 0x1405ea3c0
namespace f4m_1405ea3c0 {
struct Pool_FUN_1405ea3c0 { void* a; void* b; void* c; };
struct Lock_FUN_1405ea3c0 { void* a; };
struct Inner_FUN_1405ea3c0 { void* a; };
struct Node_FUN_1405ea3c0 { void* f00; void* f08; void* f10; Inner_FUN_1405ea3c0 inner; };
struct Args_FUN_1405ea3c0 { void* value; Node_FUN_1405ea3c0* node; uint8_t* flag; };

void FUN_141b10930(Lock_FUN_1405ea3c0* lock) throw();
void FUN_141b10bf0(Lock_FUN_1405ea3c0* lock) throw();
Node_FUN_1405ea3c0* FUN_140080680(Pool_FUN_1405ea3c0* pool, uint8_t size) throw();
void FUN_1405e7d90(Inner_FUN_1405ea3c0* inner, Args_FUN_1405ea3c0* args) throw();

struct Guard_FUN_1405ea3c0 {
    explicit Guard_FUN_1405ea3c0(Lock_FUN_1405ea3c0* l) throw() : lock(l) { FUN_141b10930(l); }
    void Release() throw() { if (lock) FUN_141b10bf0(lock); }
    Lock_FUN_1405ea3c0* lock;
};

class Owner_FUN_1405ea3c0 {
public:
    void FUN_1405ea3c0(void* value) throw();

    void* f00;
    Pool_FUN_1405ea3c0 pool;
    Lock_FUN_1405ea3c0 lock;
};

void Owner_FUN_1405ea3c0::FUN_1405ea3c0(void* value) throw()
{
    Guard_FUN_1405ea3c0 guard(&lock);
    Node_FUN_1405ea3c0* node = FUN_140080680(&pool, 0x50);
    guard.Release();
    if (node) {
        uint8_t flag = 1;
        Args_FUN_1405ea3c0 args = { value, node, &flag };
        FUN_1405e7d90(&node->inner, &args);
    }
}
}   // namespace f4m_1405ea3c0

// @f4 0x1405ea440
namespace f4m_1405ea440 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_1405e9070(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_1405ea7c0(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_1405ea440(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_1405ea7c0(pInterior, arFunc);
    } else {
        iResult = FUN_1405e9070(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_1405ea7c0(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_1405ea440

// @f4 0x1405ea4d0
namespace f4m_1405ea4d0 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class CheckRefAgainstConditionsFunc;
typedef CheckRefAgainstConditionsFunc LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_1405e9070(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_1405ea7c0(const CheckRefAgainstConditionsFunc& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x1405ea4d0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_1405e9070(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_1405ea7c0(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_1405ea7c0(arFunc);
done:
    return result;
}
}   // namespace f4m_1405ea4d0

// @f4 0x1405ea560
namespace f4m_1405ea560 {
extern BSSpinLock DAT_1459d97e0;
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);

struct Part_1405ea560 {};
uint32_t FUN_1405e8670(Part_1405ea560* part, void* argument);

struct Owner_1405ea560
{
    char pad000[0xc8];
    Part_1405ea560 part;    // 0xc8
};

// Calls the part at +0xc8 while holding the global lock, and returns its result.
uint32_t FUN_1405ea560(Owner_1405ea560* owner, void* argument)
{
    FUN_1400244d0(&DAT_1459d97e0, 0);
    uint32_t result = FUN_1405e8670(&owner->part, argument);
    uint32_t lockCount = DAT_1459d97e0.lockCount;
    if (lockCount - 1 == 0)
    {
        DAT_1459d97e0.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_1459d97e0.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_1459d97e0.lockCount);
    }
    return result;
}
}   // namespace f4m_1405ea560

// @f4 0x1405ea5f0
namespace f4m_1405ea5f0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void FUN_1405e7d90(void* object, CallArgs* args);

void FUN_1405ea5f0(Object* object, void* source, uint8_t flag)
{
    CallArgs args;
    args.unknown000 = source;
    args.unknown008 = object;
    args.flagPtr = &flag;
    FUN_1405e7d90(&object->unknown018, &args);
}
}   // namespace f4m_1405ea5f0

// @f4 0x1405ea620
namespace f4m_1405ea620 {
// src: PC_PDB_2019 0x1405ea620
struct TESObjectCELL;
struct TESForm;
struct TESWorldSpace;
struct TESObjectList;
struct TESRegionList;
struct CheckRefAgainstConditionsFunc;

struct ForEachWorldSpaceFunctor {
    unsigned int uiStartKey;
    unsigned int uiCursor;
    int eResult;
    CheckRefAgainstConditionsFunc* pFunc;
    TESWorldSpace* pStartWorld;
    bool bStarted;
};

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HotloadEventSource {
    BSSpinLock mLock;
    PointerArray pSinksA;
    PointerArray pPendingRegistersA;
    PointerArray pPendingUnregistersA;
    unsigned char cNotifying;
};

struct CellPointerArray {
    void* pVTable;
    TESObjectCELL** pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

struct TESDataHandler : HotloadEventSource {
    char singletonBase;
    TESObjectList* pObjectList;
    PointerArray pFormArrayA[159];
    TESRegionList* pRegionList;
    CellPointerArray arrayInteriorCells;
    int FUN_1405e9440(unsigned int, ForEachWorldSpaceFunctor&);
};

extern TESDataHandler* DAT_1458cf080;

int FUN_1405ea7c0(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc);

int FUN_1405ea620(CheckRefAgainstConditionsFunc& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld, unsigned int auiStartKey)
{
    TESDataHandler* dh = DAT_1458cf080;
    int result;
    if (!apStartWorld) {
        result = 1;
        unsigned int i = 0;
        unsigned int n = dh->arrayInteriorCells.usSize;
        if (apStartCell) {
            for (; i < n; ++i) {
                if (apStartCell == dh->arrayInteriorCells.pBase[i])
                    break;
            }
        }
        for (; i < n; ++i) {
            if (result != 1)
                break;
            TESObjectCELL* c = dh->arrayInteriorCells.pBase[i];
            if (c)
                result = FUN_1405ea7c0(c, arFunc);
        }
        dh = DAT_1458cf080;
    } else {
        result = 1;
    }
    if (result == 1) {
        ForEachWorldSpaceFunctor f;
        f.uiStartKey = auiStartKey;
        f.uiCursor = 0x7fff7fff;
        f.eResult = 1;
        f.pFunc = &arFunc;
        f.pStartWorld = apStartWorld;
        f.bStarted = false;
        dh->FUN_1405e9440(0x4a, f);
        result = f.eResult;
    }
    return result;
}
}   // namespace f4m_1405ea620

// @f4 0x1405ea740
namespace f4m_1405ea740 {
bool FUN_1407ecb70(void* object, int index, int unused);
int FUN_1405e3930(void* target, int* value);

struct SlotHolder_1405ea740
{
    uint64_t unk00;
    void* slots[6];
};

void FUN_1405ea740(SlotHolder_1405ea740* holder, void* target)
{
    int result = 1;
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (result != 1)
            break;

        if (holder->slots[i] != 0 && FUN_1407ecb70(holder, i, 0))
        {
            int value = (int)(uintptr_t)holder->slots[i];
            result = FUN_1405e3930(target, &value);
        }
    }
}
}   // namespace f4m_1405ea740

// @f4 0x1405ea8d0
namespace f4m_1405ea8d0 {
extern "C" void FUN_140cdc9d0(void* manager, void* item, uint8_t flags);

extern void* DAT_145a73360;

class ObjectList
{
public:
    uint8_t unknown000[0x290];
    void** items;
    uint8_t unknown298[0x8];
    uint32_t count;
};

void FUN_1405ea8d0(ObjectList* object)
{
    void** begin = object->count == 0 ? 0 : object->items;
    void** end = object->count == 0 ? 0 : object->items + object->count;
    for (void** item = begin; item != end; ++item)
        FUN_140cdc9d0(DAT_145a73360, *item, 0);
}
}   // namespace f4m_1405ea8d0

// @f4 0x1405ea9a0
namespace f4m_1405ea9a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSLocationRefType;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Where an unloaded reference is.  src: PC_PDB_2019 (UnloadedRefData, 12 bytes; layout from its use)
struct UnloadedRefData
{
    UnloadedRefData(unsigned int auiRefID) : uiRefID(auiRefID), uiParentSpaceID(0), iCellKey(0x7fff7fff) {}
    // Q14: member-wise copies, as the kept BSTArray<UnloadedRefData>::Add 0x14018e690 copies the element dword by dword
    UnloadedRefData(const UnloadedRefData& arRhs) : uiRefID(arRhs.uiRefID), uiParentSpaceID(arRhs.uiParentSpaceID), iCellKey(arRhs.iCellKey) {}
    UnloadedRefData& operator=(const UnloadedRefData& arRhs) { uiRefID = arRhs.uiRefID; uiParentSpaceID = arRhs.uiParentSpaceID; iCellKey = arRhs.iCellKey; return *this; }

    unsigned int uiRefID;
    unsigned int uiParentSpaceID;
    int iCellKey;
};

// src: PC_PDB_2019 (SpecialRefData, 24 bytes)
struct SpecialRefData
{
    BGSLocationRefType* pType;
    UnloadedRefData Data;
};

// Finds the unloaded data of a special reference.  src: PC_PDB_2019 (FindUnloadedDataForSpecialRefVisitor, 16 bytes)
class FindUnloadedDataForSpecialRefVisitor
{
public:
    BSContainer::ForEachResult operator()(const UnloadedRefData& arData)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        // Q14: the element ID is the left operand (the game loads it and compares it with the search ID in memory)
        if (arData.uiRefID == uiSearchID)
        {
            *pFoundData = arData;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    UnloadedRefData* pFoundData;
    unsigned int uiSearchID;
};

// src: PC_PDB_2019 (BGSLocation, 320 bytes: SpecialRefsA at 0x80, NewSpecialRefsA at 0xd0)
class BGSLocation
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachSpecialRef(F& aVisitor) const;

    char cData[0x80];
    BSTArray<SpecialRefData> SpecialRefsA;
    char cData2[0xd0 - 0x98];
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned int> > NewSpecialRefsA;
};

// src: PC_PDB_2019 0x1405ea9a0
template <>
BSContainer::ForEachResult BGSLocation::ForEachSpecialRef<FindUnloadedDataForSpecialRefVisitor>(FindUnloadedDataForSpecialRefVisitor& aVisitor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const unsigned int uiCount = SpecialRefsA.size;
    for (unsigned int i = 0; i < uiCount && eResult == BSContainer::Continue; ++i)
        eResult = aVisitor(SpecialRefsA[i].Data);
    if (eResult == BSContainer::Continue)
    {
        for (BSTArray<BSTTuple<BGSLocationRefType*, unsigned int> >::const_iterator it = NewSpecialRefsA.begin(), itEnd = NewSpecialRefsA.end(); it != itEnd; ++it)
        {
            eResult = aVisitor(UnloadedRefData((*it).second));
            if (eResult != BSContainer::Continue)
                break;
        }
    }
    return eResult;
}
}   // namespace f4m_1405ea9a0

// @f4 0x1405eaaa0
namespace f4m_1405eaaa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    uint8_t pad88[0x8];
    int32_t m90; // +0x90
    uint8_t pad94[0x3c];
    unsigned char md0; // +0xd0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
    unsigned char m1b; // +0x1b
};

struct Object3
{
    void* __restrict m0; // +0x0
};

struct StackObj48
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void FUN_140389230(void*, Object3*);
unsigned char FUN_1405dbcf0(Object3*, int, int, int32_t, unsigned char);
void FUN_1405e7fa0(void*, void*);

int FUN_1405eaaa0(Object* aVisitor, Object2* apArg1)
{
    int tmp;
    StackObj30 tmp2;
    StackObj48 tmp3;
    tmp = 1;
    int value;
    value = aVisitor->m90;
    if (value != 0)
    {
        unsigned __int64 cur = (unsigned int)value;
        __int64 cur2 = 0;
        Object3* sub;
        do
        {
            auto t2 = (uint8_t*)aVisitor->m80;
            sub = (Object3*)(t2 + cur2);
            if ((void*)sub->m0 == (void*)apArg1->m8)
            {
                if ((FUN_1405dbcf0(sub, apArg1->m18, apArg1->m19, apArg1->m1a, apArg1->m1b)) != 0)
                {
                    auto t1 = apArg1->m0;
                    FUN_140389230(t1, sub);
                }
            }
            tmp = 1;
            cur2 = 0x18 + cur2;
            cur = cur - 1;
        } while ((cur) != 0);
    }
    tmp2.m0 = 0;
    tmp3.m0 = &tmp2;
    tmp2.m8 = 0;
    tmp2.m10 = 0x7fff7fff;
    tmp3.m10 = apArg1;
    tmp3.m8 = &tmp;
    FUN_1405e7fa0(&aVisitor->md0, &tmp3);
    return tmp;
}
}   // namespace f4m_1405eaaa0

// @f4 0x1405eac00
namespace f4m_1405eac00 {
struct Item_1405eac00 { char pad[0x30]; };
struct Target_1405eac00;

void FUN_1405e9d10(Item_1405eac00* item, void* arg);
void FUN_1406197a0(void* p);

struct PtrArray_1405eac00
{
    void** data;
    uint32_t pad08[2];
    uint32_t size;
    uint32_t pad14;

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Owner_1405eac00
{
    char pad00[0x1a8];
    union
    {
        Item_1405eac00 items[2];
        struct
        {
            char pad[0x58];
            PtrArray_1405eac00 arrays[6];
        } tail;
    };
};

void FUN_1405eac00(Owner_1405eac00* self, void* arg)
{
    for (int i = 0; i < 2; ++i)
        FUN_1405e9d10(&self->items[i], arg);
    for (int i = 0; i < 6; ++i)
    {
        PtrArray_1405eac00* a = &self->tail.arrays[i];
        if (a)
        {
            void** it = a->begin();
            void** last = a->end();
            for (; it != last; ++it)
                FUN_1406197a0(*it);
        }
    }
}
}   // namespace f4m_1405eac00

// @f4 0x1405eacb0
namespace f4m_1405eacb0 {
class BGSDialogueBranch;
class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSLocation;
class BGSQuestObjective;
class TESFile;
class TESGlobal;
class TESQuestStage;
struct TESConditionItem;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // src: PC_PDB_2019 0x1405e87b0 (the game's own out-of-line copy for this functor)
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class KVStorage> struct BSTScatterTableEntry {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Functor>
    void ForEach(const Functor& arFunctor) const { ForEachImpl(arFunctor); }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& arFunctor) const;

public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

template <class Key, class Value> struct BSTDefaultScatterTable;

// Only the part this function uses: an 8-byte header, then the scatter table at +0x08 (layout inferred).
template <class Key, class Value, template <class, class> class TableType>
class BSTHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        Table;

    uint64_t uiUnknown00;   // meaning unknown
    Table kTable;
};

template <class Container, class Access> struct BSTSmallIndexScatterTableTraits;

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class BSReadWriteLock
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
};

class TESCondition
{
public:
    TESConditionItem* pHead;   // meaning inferred
};

struct QUEST_DATA
{
    uint64_t uiUnknown00;   // meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESFullName
{
public:
    virtual ~TESFullName();

    BSFixedString cFullName;   // meaning inferred
};

class BGSStoryManagerTreeForm : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
};

class TESTopic : public TESForm, public TESFullName
{
public:
    unsigned char ucUnknown30;   // meaning unknown
    unsigned char ucUnknown31;   // meaning unknown
    unsigned short usSubtype;    // dialogue subtype (name inferred)
    uint32_t uiUnknown34;        // meaning unknown
    BGSDialogueBranch* pOwnerBranch;   // name inferred
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    class ContainsDialogueOfSubtypeFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if ((!pBranch || apTopic->pOwnerBranch == pBranch) && apTopic->usSubtype == uiSubtype)
                pFound = apTopic;
            return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
        }

        TESTopic* pFound;            // name inferred
        BGSDialogueBranch* pBranch;  // name inferred
        unsigned int uiSubtype;      // name inferred
    };

    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        void operator()(TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }

        Functor& rFunctor;
    };

    template <class Functor>
    void ForEachTopicArray(const Functor& functor);

    struct ListStagesAccess;
    struct ListObjectivesAccess;
    struct AliasesAccess;

    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTArray<void*, BSTArrayHeapAllocator> hAliasedHandlesA;   // element type not modelled
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>,
        ListStagesAccess> > StageTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>,
        ListObjectivesAccess> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>,
        AliasesAccess> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, TopicArray*, BSTDefaultScatterTable> BranchedDialogueA[2];
    TopicArray TopicsA[6];
};

// src: PC_PDB_2019 0x1405eacb0
template <>
void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> >(
    const TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>& functor)
{
    for (int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEach(functor);

    for (int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}
}   // namespace f4m_1405eacb0

// @f4 0x1405ead80
namespace f4m_1405ead80 {
struct TESTopic {
    uint8_t pad00[0x32];
    uint16_t subtype;
    uint8_t pad34[4];
    void* ownerBranch;
    uint8_t pad40[8];
    void* subtypeKeyword;
};

namespace {
struct ContainsKeywordDialogueFunctor {
    TESTopic* result;
    void* keyword;
    void* branch;

    bool operator()(TESTopic* topic) const {
        if (!branch || topic->ownerBranch == branch) {
            switch (topic->subtype) {
            case 0:
                if (keyword == topic->subtypeKeyword) {
                    const_cast<ContainsKeywordDialogueFunctor*>(this)->result = topic;
                }
                break;
            case 2:
                if (keyword == 0) {
                    const_cast<ContainsKeywordDialogueFunctor*>(this)->result = topic;
                }
                break;
            }
        }
        return result == 0;
    }
};
}

struct ScatterTableView {
    uint8_t data[0x28];
};

struct BranchedDialogueSlot {
    uint8_t pad00[8];
    ScatterTableView table;
};

template <typename T>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct iterator {
        T* ptr;
        explicit iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() const {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }
    iterator end() const {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size_t(size));
    }
};

class TESQuest {
public:
    template <typename T>
    struct ForEachTopicFunctor {
        T& rFunctor;

        void operator()(BSTArray<TESTopic*>* pTopics) const {
            if (!pTopics) return;
            T& func = rFunctor;
            BSTArray<TESTopic*>::iterator first = pTopics->begin();
            BSTArray<TESTopic*>::iterator last = pTopics->end();
            for (; first != last; ++first) {
                if (!func(*first)) {
                    break;
                }
            }
        }
    };

    uint8_t pad00[0x1a0];
    BranchedDialogueSlot BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <typename T>
    void ForEachTopicArray(const T& functor);
};

void FUN_1405e9ee0(ScatterTableView* table, const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>* functor);

// src: PC_PDB_2019 0x1405ead80
template <>
void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> >(
    const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>& functor)
{
    for (int i = 0; i < 2; ++i) {
        FUN_1405e9ee0(&BranchedDialogueA[i].table, &functor);
    }
    for (int i = 0; i < 6; ++i) {
        functor(&TopicsA[i]);
    }
}
}   // namespace f4m_1405ead80

// @f4 0x1405eae60
namespace f4m_1405eae60 {
// src: PC_PDB_2019 0x1405eae60

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
};

class BGSDialogueBranch;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
            eResult = arFunctor(*kIter);
        return eResult;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    char pad00[0x28];
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> >, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class HasGreetingsFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (apTopic->usSubtype == 0x76)
                bHasGreetings = true;
            return BSContainer::kContinue;
        }
        bool bHasGreetings;
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(const TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    template <class F>
    void ForEachTopicArray(const F& functor);

    char pad000[0x1a0];
    BranchTopicMap BranchedDialogueA[2];   // +0x1a0
    TopicArray TopicsA[6];                 // +0x200
};

template <class F>
void TESQuest::ForEachTopicArray(const F& functor)
{
    for (unsigned int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEachImpl(functor);
    for (unsigned int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}

template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor> >(const TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor>&);
}   // namespace f4m_1405eae60

// @f4 0x1405eaf20
namespace f4m_1405eaf20 {
// src: PC_PDB_2019 0x1405eaf20

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
};

class BGSDialogueBranch;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
            eResult = arFunctor(*kIter);
        return eResult;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    char pad00[0x28];
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> >, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class HasHellosFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (apTopic->usSubtype == 0x58)
                bHasHellos = true;
            return BSContainer::kContinue;
        }
        bool bHasHellos;
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(const TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    template <class F>
    void ForEachTopicArray(const F& functor);

    char pad000[0x1a0];
    BranchTopicMap BranchedDialogueA[2];   // +0x1a0
    TopicArray TopicsA[6];                 // +0x200
};

template <class F>
void TESQuest::ForEachTopicArray(const F& functor)
{
    for (unsigned int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEachImpl(functor);
    for (unsigned int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}

template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor> >(const TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor>&);
}   // namespace f4m_1405eaf20

// @f4 0x1405eafe0
namespace f4m_1405eafe0 {
struct _1405ea260_Table;
void _1405ea260_TraverseEntries(_1405ea260_Table* table, void* context);

struct Tab_1405eafe0
{
    char bytes[0x30];
};

class Object_1405eafe0
{
public:
    virtual ~Object_1405eafe0();
    char pad[0x38];
    void* field40;
};

extern void* DAT_1458cf080;
void FUN_14010ec30(void* manager, Object_1405eafe0* object);

struct Array_1405eafe0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    Object_1405eafe0** begin() { return size == 0 ? 0 : (Object_1405eafe0**)data; }
    Object_1405eafe0** end() { return size == 0 ? 0 : (Object_1405eafe0**)data + size; }
};

class Owner_1405eafe0
{
public:
    void FUN_1405eafe0(void* context);

    char pad[0x1a8];
    union
    {
        Tab_1405eafe0 tabs[2];      // 0x1a8
        struct
        {
            char pad1a8[0x58];
            Array_1405eafe0 arrays[6];  // 0x200
        };
    };
};

void Owner_1405eafe0::FUN_1405eafe0(void* context)
{
    for (int i = 0; i < 2; ++i)
        _1405ea260_TraverseEntries((_1405ea260_Table*)&tabs[i], context);
    Array_1405eafe0* array = arrays;
    for (int64_t n = 6; n != 0; --n, ++array)
    {
        if (array)
        {
            Object_1405eafe0** it = array->begin();
            Object_1405eafe0** last = array->end();
            for (; it != last; ++it)
            {
                Object_1405eafe0* object = *it;
                if (object)
                {
                    FUN_14010ec30(DAT_1458cf080, object);
                    object->field40 = 0;
                    delete object;
                }
            }
            if (array->data)
            {
                array->Deallocate();
                array->size = 0;
            }
        }
    }
}
}   // namespace f4m_1405eafe0
