#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
namespace BSScript
{
class IVirtualMachine;
class ErrorLogger
{
public:
    enum Severity { ERR_ERROR = 2 };
};
}

class TESForm;
class TESBoundObject;
class TESObjectREFR;
class Actor;
class BGSKeyword;
class BGSComponent;
class TESContainer;
class NiPoint3;
class AIProcess;

// enumerator names not in the PDB facts used here; the values are the game's
enum ITEM_REMOVE_REASON {};

enum ENUM_FORM_ID
{
    kAnyForm = 0,
    kKeyword = 4,
    kComponent = 8,
    kMisc = 0x23,
    kLeveledItem = 0x38,
    kActorReference = 0x41,
    kFormList = 0x5e
};

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: PC_PDB_2019 BSTArrayConstIterator<T> (bscore/bstarray.h:915)
// proven body, kept copy 0x1400353f0 / 0x140035450 / 0x1400ad150
// The copy constructor is new here: the kept copies that take an iterator by value (GetIndex 0x140074b70,
// RemoveAt 0x140074e70, RemoveFast 0x1400b50f0) receive it by hidden reference, which this compiler does only for a
// class with a user copy constructor (a user destructor alone leaves it in the register).
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PC_PDB_2019 BSTArrayIterator<T> (bscore/bstarray.h:963)
// proven body, kept copy 0x1400ad540 / 0x1400ad600
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++() { BSTArrayConstIterator<T>::operator++(); return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayConstIterator<T> const_iterator;

#if defined(BSTARRAY_SPECIAL_MEMBERS)
    BSTArray() {}                                                           // 0x1400a7da0
    explicit BSTArray(uint32_t aiReserveSize) { InitialReserve(aiReserveSize); }   // 0x1400a7ca0
    ~BSTArray() { Clear(true); }                                            // 0x1400aaba0, 0x1400aaea0
#endif

    T& operator[](uint32_t aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }               // 0x1400ad280
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }   // 0x1400ad290

    bool empty() const { return size == 0; }   // unproven name; begin / end need the test
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->QBuffer())); }             // 0x14007c720
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }        // 0x14007c740
    const_iterator begin() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->QBuffer())); }
    const_iterator end() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    T& GetLast() { return (*this)[size - 1]; }                                                          // 0x14028a240

    uint32_t Add(const T& aValue)                                                                       // 0x1400b09c0
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    uint32_t Add(T&& amValue)                                                                           // 0x140126580
    {
        uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(static_cast<T&&>(amValue));   // no test of the index in this overload
        return uiIndex;
    }

    template <class A0>
    uint32_t Add(A0 aP0)                                                                                // 0x14005cea0
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aP0);
        return uiIndex;
    }

    template <class A0, class A1>
    uint32_t Add(A0 aP0, A1 aP1)                                                                        // 0x140047b10
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aP0, aP1);
        return uiIndex;
    }

    uint32_t AddN(const T& aValue, uint32_t aiHowMany)                                                  // 0x1400357e0
    {
        uint32_t uiFirst = size;
        if (!SetAllocSize(size + aiHowMany))
            return 0xFFFFFFFF;
        ConstructItems<const T&>(size, aiHowMany, aValue);
        size += aiHowMany;
        return uiFirst;
    }

    bool Insert(uint32_t aiIndex, const T& aValue)                                                      // 0x140024230
    {
        bool bResult = InsertUninitialized(aiIndex);
        if (bResult)
            new (&(*this)[aiIndex]) T(aValue);
        return bResult;
    }

    void Remove(uint32_t aiIndex, uint32_t aiHowMany)                                                   // 0x140074e10
    {
        if (aiHowMany == size) {
            Clear(false);
        } else {
            DestructItems(aiIndex, aiHowMany);
            MoveItems(aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany);
            size -= aiHowMany;
        }
    }

    iterator RemoveAt(iterator aWhere)                                                                  // 0x140074e70
    {
        uint32_t uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return iterator(empty() ? 0 : &(*this)[uiIndex]);
    }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)                                               // 0x1400b4f40
    {
        uint32_t uiAfter = size - aiIndex - aiHowMany;
        uint32_t uiMove = uiAfter < aiHowMany ? uiAfter : aiHowMany;
        DestructItems(aiIndex, aiHowMany);   // after the count is taken: 0x14003af80 (BSFixedString) needs this order
        MoveItems(aiIndex, size - uiMove, uiMove);
        size -= aiHowMany;
    }

    iterator RemoveFast(iterator aWhere)                                                                // 0x1400b50f0
    {
        uint32_t uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        return iterator(empty() ? 0 : &(*this)[uiIndex]);
    }

    // unproven: kept copies 0x14015f8e0 / 0x140845e60 not checked (their element types are not modelled)
    void RemoveLast()
    {
        DestructItems(size - 1, 1);
        --size;
    }

    void Swap(uint32_t aiIndex1, uint32_t aiIndex2)                                                     // 0x140014970
    {
        T& rItem1 = (*this)[aiIndex1];
        T& rItem2 = (*this)[aiIndex2];
        T temp(rItem1);
        rItem1 = rItem2;
        rItem2 = temp;
    }

    void Clear(bool abFreeMemory)                                                                       // 0x1400b17b0
    {
        if (this->QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    bool SetSize(uint32_t aiNewSize)                                                                    // 0x1400b6140, 0x14002aa30
    {
        bool bResult = true;
        if (aiNewSize == 0) {
            Clear(false);
        } else if (aiNewSize == size) {
            bResult = true;   // fitted: without this assignment the equal-size path is merged differently
        } else if (aiNewSize > this->QAllocSize()) {
            if (this->QAllocSize() == 0)
                bResult = this->Allocate(aiNewSize, sizeof(T));
            else
                bResult = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
        if (bResult)
            size = aiNewSize;
        return bResult;
    }

    uint32_t QAllocSize() const { return Allocator::QAllocSize(); }                                     // 0x1400b3830

    bool SetAllocSize(uint32_t aiNewSize)                                                               // 0x1400b5920
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), aiNewSize, sizeof(T));
    }


// The members below are private in the game (their decorated names say so): callers use Add / Insert / SetSize /
// Clear / Remove..., never these.  A probe that has to reach one defines BSTARRAY_PROVEN_ACCESS as public.
#if !defined(BSTARRAY_PROVEN_ACCESS)
#define BSTARRAY_PROVEN_ACCESS private
#endif
BSTARRAY_PROVEN_ACCESS:
    uint32_t AddUninitialized()                                                                         // 0x1400b1470
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    }

    bool InsertUninitialized(uint32_t aiIndex)                                                          // 0x1400242e0
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QBuffer(), this->QAllocSize(), aiIndex, sizeof(T));
    }

    bool InitialReserve(uint32_t aiReserveSize)                                                         // 0x1400b3270
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)                                  // 0x140014770
    {
        size = 0;
        bool bResult = InitialReserve(aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize);
        if (bResult && aiInitialSize != 0) {
            ConstructDefaultItems(0, aiInitialSize);
            size = aiInitialSize;
        }
        return bResult;
    }

    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)                         // 0x140024550
    {
        BSTArrayBase::MoveItems(this->QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

    uint32_t GetIndex(iterator aWhere) { return static_cast<uint32_t>(&*aWhere - static_cast<T*>(this->QBuffer())); }   // 0x140074b70

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)                                         // 0x1400b2c20
    {
        T* pItem = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItem->~T();
            ++pItem;
        }
    }

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)                                 // 0x1400b24f0
    {
        T* pItem = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (pItem) T;
            ++pItem;
        }
    }

    template <class A0>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, A0 aP0)                                // 0x1400a4820 (A0 = const float&)
    {
        T* pItem = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (pItem) T(aP0);
            ++pItem;
        }
    }
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator() : uiAllocSize(0), bLocal(1) {}
    ~BSTSmallArrayHeapAllocator() {}

    void* QBuffer() { return bLocal ? static_cast<void*>(cLocalBuffer) : pBuffer; }
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocalBuffer) : pBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize; }

    bool Allocate(uint32_t count, uint32_t itemSize);
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;
    BSTSmallArray() {}
    // body as the kept copies 0x140515730 / 0x140516970 (Clear(true): buffer test, Deallocate, size = 0)
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            this->size = 0;
        }
    }

    T* data_ptr() { return static_cast<T*>(this->QBuffer()); }

    uint32_t AddInline(const T& arItem)
    {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            idx = this->AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
        }
        if (idx != 0xFFFFFFFFu)
        {
            T* pSlot = data_ptr() + idx;
            if (pSlot)
                *pSlot = arItem;
        }
        return idx;
    }
};

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual bool IsBoundObject() const; // slot 46 (+0x170)

    char pad08[0x0c];
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char pad1B[5];
};

class TESBoundObject : public TESForm {};
class BGSKeyword : public TESForm {};
class BGSComponent : public TESForm {};

class BGSListForm : public TESForm
{
public:
    // proven body, kept copy 0x140225750
    template <class Func>
    void ForEachInList(const Func& arFunc)
    {
        for (BSTArray<TESForm*, BSTArrayHeapAllocator>::iterator it = arrayOfForms.begin(), itEnd = arrayOfForms.end(); it != itEnd; ++it)
        {
            if (arFunc(*it) == BSContainer::kStop)
                break;
        }
    }

    BSTArray<TESForm*, BSTArrayHeapAllocator> arrayOfForms; // +0x20: data(+0x20), cap(+0x28), size(+0x30)
};

namespace BGSTypedFormValuePair
{
union SharedVal
{
    unsigned int i;
    float f;
};
typedef BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator> FormValues;
unsigned int GetFormValue(FormValues*, const TESForm*);
}

class TESObjectMISC : public TESBoundObject
{
public:
    char pad20[0x138];
    BGSTypedFormValuePair::FormValues* components;
};

// src: PC_PDB_2019 BSAutoLockReadLockPolicy<BSReadWriteLock> (used by BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>,
// constructor kept at 0x14001e990, destructor at 0x14001fb40)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};
class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
    TESBoundObject* object;
    void* stacks;
};

class BGSInventoryList
{
public:
    char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data; // +0x58: items(+0x58), cap(+0x60), size(+0x68)
    char pad70[0x08];
    BSReadWriteLock lock;
};

class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData
    {
        // proven body, kept copy 0x140236510 (destructor 0x14023aac0)
        RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                       TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
            : pObject(apObject)
            , iCount(aiNumber)
            , eReason(aeReason)
            , pMoveToRef(apOtherCont)
            , pDropLoc(apDropLoc)
            , pRotate(apRotate)
        {
            if (auiStackID != 0xFFFFFFFFu)
            {
                StackDataA.AddInline(auiStackID);
            }
        }

        BSTSmallArray<unsigned int, 4> StackDataA; // +0x00 (size 0x20)
        TESBoundObject* pObject;                   // +0x20
        int iCount;                                // +0x28
        ITEM_REMOVE_REASON eReason;                // +0x2c
        TESObjectREFR* pMoveToRef;                 // +0x30
        const NiPoint3* pDropLoc;                  // +0x38
        const NiPoint3* pRotate;                   // +0x40
    };

    struct FindLeveledItemObjectFunctor
    {

        BSContainer::ForEachResult operator()(const BGSInventoryItem&);

        unsigned int iLevItemFormID;
        TESBoundObject* pFoundObj;
        const BGSInventoryItem* pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };

    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData); // slot 109 (+0x368)
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void RemoveEquipmentEffects(TESBoundObject* apObj, bool abFlag); // slot 114 (+0x390)
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* Get3D(); // slot 140 (+0x460)

    void GetComponentItems(BGSComponent*, BSScrapArray<TESForm*>&) const;
    unsigned int GetKeywordItemCount(const BGSKeyword*, ENUM_FORM_ID, bool, BSScrapArray<TESForm*>*) const;
    bool WearingObject(TESBoundObject*, unsigned int*) const;

    char pad20[0xd8];
    BGSInventoryList* pInventoryList; // +0xf8
    char pad100[0x10];
};

class MagicTarget
{
public:
    void Dispel(TESBoundObject*, bool);
    char pad00[0x18];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    void ReDressIfNeeded(bool abForce);
    char pad128[0x1d8];
    AIProcess* pCurrentProcess; // +0x300
};

namespace ActorUtils
{
bool ShouldRedressForObject(const Actor&, const TESBoundObject&);
}

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool, bool);
        ~ScopedInventoryChangeMessageContext();
    private:
        bool previousContext[2];
    };
};

// Closure layout of the same-unit lambda passed to TESContainer::ForEachContainerObject (PC_PDB_2019 0x14141d440,
// parameter type is a lambda): the scratch item and the functor, both captured by reference.
struct LeveledItemVisitor
{
    BGSInventoryItem* scratchItem;
    TESObjectREFR::FindLeveledItemObjectFunctor* visitor;
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

// TESObjectREFR::HasContainer (PC_PDB_2019 0x1404011f0); the shared map does not bind the member name
TESContainer* FUN_1404011f0(TESObjectREFR*);
void FUN_14141d440(TESContainer*, const LeveledItemVisitor&);
bool FUN_1403f4d40(TESObjectREFR*);
extern Actor* DAT_1459d6fd0;
extern const char DAT_142da7000[];

namespace GameScript
{
void LogFormError(const TESForm*, const char*, BSScript::IVirtualMachine*,
                  unsigned int, BSScript::ErrorLogger::Severity);

namespace
{
unsigned int GetItemCount(TESObjectREFR*, TESForm*, bool,
                          BSScript::IVirtualMachine*, unsigned int);

// src: PC_PDB_2019 0x1413fcb30
void RemoveNonRefItem(TESObjectREFR* apContainer, TESForm* apItem,
                      unsigned int auiCount, bool abSilent,
                      TESObjectREFR* apDestContainer, bool abRemoveByComponent,
                      unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
    BSScrapArray<TESForm*> scrapRemoveA;
    BSScrapArray<const BGSComponent*> scrapComponents;

    TESBoundObject* pBoundObj = 0;
    if (apItem->IsBoundObject())
    {
        pBoundObj = static_cast<TESBoundObject*>(apItem);
    }
    else if (apItem->cFormType == kLeveledItem && apContainer)
    {
        TESObjectREFR::FindLeveledItemObjectFunctor findIt;
        findIt.pFoundObj = 0;
        findIt.pCurrentItem = 0;
        findIt.uiStackID = 0xFFFFFFFFu;
        findIt.uiCount = 0;
        findIt.iLevItemFormID = apItem->iFormID;

        BGSInventoryList* pInv = apContainer->pInventoryList;
        if (pInv)
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pInv->lock);
            for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator pCur = pInv->data.begin(), pEnd = pInv->data.end(); pCur != pEnd; ++pCur)
            {
                if (findIt(*pCur) != static_cast<BSContainer::ForEachResult>(1))
                    break;
            }
        }
        else
        {
            TESContainer* pCont = FUN_1404011f0(apContainer);
            if (pCont)
            {
                LeveledItemVisitor kVisitor = { &BGSInventoryItem::GetScratchItem(), &findIt };
                FUN_14141d440(pCont, kVisitor);
            }
        }
        pBoundObj = findIt.pFoundObj;
    }

    if (apItem->cFormType == kComponent)
    {
        if (apContainer)
        {
            BGSComponent* pComp = static_cast<BGSComponent*>(apItem);
            apContainer->GetComponentItems(pComp, scrapRemoveA);
            scrapComponents.Add(pComp);
        }
    }
    else if (pBoundObj)
    {
        scrapRemoveA.Add(pBoundObj);
    }
    else if (apItem->cFormType == kKeyword)
    {
        if (apContainer)
            apContainer->GetKeywordItemCount(static_cast<const BGSKeyword*>(apItem), kAnyForm, false, &scrapRemoveA);
    }
    else if (apItem->cFormType == kFormList)
    {
        BGSListForm* pList = static_cast<BGSListForm*>(apItem);
        bool bFound = false;
        pList->ForEachInList([&](TESForm* apForm) -> BSContainer::ForEachResult
        {
            if (apForm)
            {
                if (apForm->cFormType == kKeyword)
                {
                    if (apContainer)
                        apContainer->GetKeywordItemCount(static_cast<const BGSKeyword*>(apForm), kAnyForm, false, &scrapRemoveA);
                    bFound = true;
                }
                else if (apForm->cFormType == kComponent)
                {
                    if (apContainer)
                    {
                        BGSComponent* pComp = static_cast<BGSComponent*>(apForm);
                        apContainer->GetComponentItems(pComp, scrapRemoveA);
                        scrapComponents.Add(pComp);
                    }
                    bFound = true;
                }
                else if (apForm->IsBoundObject())
                {
                    AddUnique<TESForm*, BSScrapArrayAllocator>(scrapRemoveA, apForm);
                    bFound = true;
                }
            }
            return BSContainer::kContinue;
        });
        if (!bFound)
            LogFormError(apItem, DAT_142da7000, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    else
    {
        LogFormError(apItem, "is not a valid inventory item", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }

    unsigned int uiRemaining = auiCount;
    BSScrapArray<TESForm*>::iterator it = scrapRemoveA.begin();
    Actor* pActor = apContainer ? ((apContainer->cFormType == kActorReference) ? static_cast<Actor*>(apContainer) : 0) : 0;

    while (it != scrapRemoveA.end() && uiRemaining)
    {
        TESBoundObject* pItem = static_cast<TESBoundObject*>(*it);
        it = scrapRemoveA.RemoveAt(it);
        if (!pItem)
            continue;

        unsigned int uiToRemove = auiCount;
        if (apContainer)
        {
            if (abRemoveByComponent)
            {
                TESObjectMISC* pMisc = (pItem->cFormType == kMisc) ? static_cast<TESObjectMISC*>(pItem) : 0;
                if (pMisc)
                {
                    int iYield = 0;
                    BGSTypedFormValuePair::FormValues* pVals = pMisc->components;
                    for (const BGSComponent* pComp : scrapComponents)
                    {
                        iYield += static_cast<int>(BGSTypedFormValuePair::GetFormValue(pVals, pComp));
                    }
                    unsigned int uiAvail = GetItemCount(apContainer, pItem, false, apVM, auiStackID) * static_cast<unsigned int>(iYield);
                    unsigned int uiConsume = uiRemaining < uiAvail ? uiRemaining : uiAvail;
                    uiRemaining -= uiConsume;
                    uiToRemove = static_cast<unsigned int>(ceilf(static_cast<float>(uiConsume) / static_cast<float>(iYield)));
                }
                else
                {
                    unsigned int uiAvail = GetItemCount(apContainer, pItem, false, apVM, auiStackID);
                    uiToRemove = uiRemaining < uiAvail ? uiRemaining : uiAvail;
                    uiRemaining -= uiToRemove;
                }
            }
            else
            {
                unsigned int uiAvail = GetItemCount(apContainer, pItem, false, apVM, auiStackID);
                uiToRemove = uiRemaining < uiAvail ? uiRemaining : uiAvail;
                uiRemaining -= uiToRemove;
            }
        }

        if (pActor)
        {
            unsigned int uiequippedStackIdx = 0xFFFFFFFFu;
            bool bWearing = pActor->WearingObject(pItem, &uiequippedStackIdx);
            if (bWearing)
            {
                if (apContainer)
                    apContainer->RemoveEquipmentEffects(pItem, false);
                pActor->Dispel(pItem, true);
            }
            if (uiToRemove)
            {
                TESObjectREFR::RemoveItemData data(pItem, uiToRemove, static_cast<ITEM_REMOVE_REASON>(apDestContainer ? 4 : 0), uiequippedStackIdx, apDestContainer, 0, 0);
                pActor->RemoveItem(data);
                if (pActor != DAT_1459d6fd0 && bWearing && pActor->Get3D() && FUN_1403f4d40(pActor) && pActor->pCurrentProcess && ActorUtils::ShouldRedressForObject(*pActor, *pItem))
                {
                    pActor->ReDressIfNeeded(false);
                }
            }
        }
        else if (uiToRemove && apContainer)
        {
            TESObjectREFR::RemoveItemData data(pItem, uiToRemove, static_cast<ITEM_REMOVE_REASON>(apDestContainer ? 4 : 0), 0xFFFFFFFFu, apDestContainer, 0, 0);
            apContainer->RemoveItem(data);
        }
    }
}
}
}
