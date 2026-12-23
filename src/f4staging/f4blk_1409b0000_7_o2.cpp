// src/f4staging/f4blk_1409b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1409b7020
namespace f4m_1409b7020 {
// src: PC_PDB_2019 0x1409b7020

class CombatController;

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct CombatControllerScoreFunctor {
	int operator()(const BSTTuple<float, CombatController*>& arLeft, const BSTTuple<float, CombatController*>& arRight) const
	{
		if (arLeft.first > arRight.first)
			return -1;
		return arLeft.first < arRight.first;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<float, CombatController*>, CombatControllerScoreFunctor, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator>&, const CombatControllerScoreFunctor&, unsigned int, unsigned int);
}   // namespace f4m_1409b7020

// @f4 0x1409b71d0
namespace f4m_1409b71d0 {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t FUN_1409b7020(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void FUN_1409b71d0(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = FUN_1409b7020(array, compare, low, high);
        if (pivot > 0) {
            FUN_1409b71d0(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_1409b71d0

// @f4 0x1409b7260
namespace f4m_1409b7260 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

class Actor;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTTuple<ActorHandle, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1409b7260
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1409b7260

// @f4 0x1409b7320
namespace f4m_1409b7320 {
// src: PC_PDB_2019 0x1409b7320

class Actor;

template <unsigned int T_BITS, unsigned int T_FLAGS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class T_HANDLE>
class BSPointerHandle
{
public:
    T_HANDLE kHandle;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiPad14;
};

template <class T, class T_ALLOC>
class BSTArray : public T_ALLOC, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->pData)[auiIndex];
    }
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct SecondObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& arA, const BSTTuple<T1, T2>& arB) const
        {
            int iRet = 0;
            if (arA.Second > arB.Second)
                iRet = 1;
            else if (arA.Second < arB.Second)
                iRet = -1;
            return iRet;
        }
    };

    template <class T1, class T2>
    struct SecondObjectReverseSortingFunctor : public SecondObjectSortingFunctor<T1, T2>
    {
        int operator()(const BSTTuple<T1, T2>& arA, const BSTTuple<T1, T2>& arB) const
        {
            return -SecondObjectSortingFunctor<T1, T2>::operator()(arA, arB);
        }
    };
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTTuple<ActorHandle, float> ActorFloatTuple;
typedef TupleUtils::SecondObjectReverseSortingFunctor<ActorHandle, float> ActorFloatReverseFunctor;

template <class T, class T_FUNCTOR, class T_ALLOC, class T_KEY>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, T_ALLOC>& arArray,
    const T_KEY& arValue,
    const T_FUNCTOR& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<
    ActorFloatTuple,
    ActorFloatReverseFunctor,
    BSScrapArrayAllocator,
    ActorFloatTuple>(
    const BSTArray<ActorFloatTuple, BSScrapArrayAllocator>& arArray,
    const ActorFloatTuple& arValue,
    const ActorFloatReverseFunctor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0)
    {
        uiFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp > 0)
            {
                iLow = iMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = iMid - 1;
            }
            else
            {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu)
            uiFound = static_cast<unsigned int>(iLow);
    }

    return uiFound;
}
}   // namespace f4m_1409b7320

// @f4 0x1409b73b0
namespace f4m_1409b73b0 {
class Actor;
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};
template <class T, class H>
class BSPointerHandle : public H {
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

namespace TupleUtils
{
    template <class A, class B>
    struct SecondObjectReverseSortingFunctor
    {
        int operator()(const BSTTuple<A, B>& a, const BSTTuple<A, B>& b) const
        {
            int r = 0;
            if (a.Second > b.Second)
                r = 1;
            else if (b.Second > a.Second)
                r = -1;
            return -r;
        }
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
            { found = mid; foundExact = true; }
    }
    return low;
}

// src: PC_PDB_2019 0x1409b73b0
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, BSScrapArrayAllocator, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>>(const BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, BSScrapArrayAllocator>& arArray, const BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>& arKey, const TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_1409b73b0

// @f4 0x1409b7460
namespace f4m_1409b7460 {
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

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409b7460Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A handle to an actor.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
class Unknown1409b7460Handle {
public:
    uint32_t uiHandle;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.
class Unknown1409b7460HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409b7460Handle& item)
    {
        Unknown1409b7460Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409b7460Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1409b7460Handle* slot = static_cast<Unknown1409b7460Handle*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// An actor and a value.  src: PC_PDB_2019 (BSTTuple<BSPointerHandle<Actor>,float>)
struct Unknown1409b7460Tuple {
    Unknown1409b7460Handle first;
    float second;
};

// The lambda visited on every pair: copies its actor handle into an array.
struct Unknown1409b7460Lambda {
    Unknown1409b7460HandleArray* pArray;

    BSContainer::ForEachResult operator()(const Unknown1409b7460Tuple& item) const
    {
        pArray->Add(item.first);
        return BSContainer::kContinue;
    }
};

// A position in the array.
class Unknown1409b7460Iterator {
public:
    explicit Unknown1409b7460Iterator(Unknown1409b7460Tuple* item) : item(item) {}
    Unknown1409b7460Tuple*& Get() { return item; }
    Unknown1409b7460Tuple& operator*() const { return *item; }
    Unknown1409b7460Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1409b7460Iterator& other) const { return item != other.item; }

    Unknown1409b7460Tuple* item;
};

// A BSScrapArray<BSTTuple<BSPointerHandle<Actor>, float> >.
class Unknown1409b7460Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown1409b7460Iterator begin()
    {
        Unknown1409b7460Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1409b7460Tuple*>(data);
        }
        return Unknown1409b7460Iterator(first);
    }
    Unknown1409b7460Iterator end()
    {
        Unknown1409b7460Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1409b7460Tuple*>(data) + size;
        }
        return Unknown1409b7460Iterator(last);
    }

    // Visits every pair with the lambda.  src: PC_PDB_2019 0x1409b7460
    BSContainer::ForEachResult FUN_1409b7460(const Unknown1409b7460Lambda& functor);
};

BSContainer::ForEachResult Unknown1409b7460Array::FUN_1409b7460(const Unknown1409b7460Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown1409b7460Tuple& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409b7460

// @f4 0x1409b7520
namespace f4m_1409b7520 {
struct Entry_1409b7520
{
    void* key;                  // 0x00
    void* object;               // 0x08
};

struct ItemArray_1409b7520
{
    Entry_1409b7520* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_1409b7520* begin() { return size == 0 ? 0 : data; }
    Entry_1409b7520* end() { return size == 0 ? 0 : data + size; }
};

struct Context_1409b7520
{
    char pad00[0x40];
    void* pending;              // 0x40
};

void FUN_1409b7e30(void* object, Context_1409b7520* context);

// Visits each entry's object until the context has no pending item; returns 1 when all were visited.
int FUN_1409b7520(ItemArray_1409b7520* list, Context_1409b7520** context)
{
    Entry_1409b7520* it = list->begin();
    Entry_1409b7520* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        FUN_1409b7e30(it->object, *context);
        result = (*context)->pending == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409b7520

// @f4 0x1409b75d0
namespace f4m_1409b75d0 {
// addr: 0x1409b75d0
// src: RTTI, PC_PDB_2019 0x1409b75d0

class TESForm_1409b75d0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool checkEssential) const throw();
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class BSHandleRefObject_1409b75d0 {
public:
    virtual void Method0();
    virtual void DeleteThis() throw();
    long refCount;
};
class Actor : public TESForm_1409b75d0, public BSHandleRefObject_1409b75d0 {
public:
    bool IsInActiveCombat() const throw();
};
bool FUN_140023740(uint32_t& handle, Actor*& actor) throw();
struct MemberLookup_1409b75d0 { Actor* raw; Actor* member; };
struct ActorHandle_1409b75d0 {
    uint32_t handle;
    Actor* get() const throw()
    {
        MemberLookup_1409b75d0 lookup;
        lookup.raw = 0;
        uint32_t copy = handle;
        FUN_140023740(copy, lookup.raw);
        lookup.member = lookup.raw;
        return lookup.member;
    }
};
struct CombatMember_1409b75d0 {
    ActorHandle_1409b75d0 hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    void* spCluster;
};
struct MemberArray_1409b75d0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatGroup_1409b75d0 {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    MemberArray_1409b75d0 TargetArray;
    MemberArray_1409b75d0 MemberArrayData;
    int FUN_1409b75d0(const void* functor, Actor* ignore) const;
};
int FUN_1409b6a50(const void* functor, Actor* actor) throw();

int CombatGroup_1409b75d0::FUN_1409b75d0(const void* functor, Actor* ignore) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArrayData.base.size && result == 1; ++i) {
        Actor* spmember = ((CombatMember_1409b75d0*)MemberArrayData.allocator.data)[i].hActor.get();
        if (spmember) {
            if (spmember->IsInActiveCombat() && !spmember->IsDead(false) && spmember != ignore)
                result = FUN_1409b6a50(functor, spmember);
            BSHandleRefObject_1409b75d0* ref = spmember;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return result;
}
}   // namespace f4m_1409b75d0

// @f4 0x1409b77e0
namespace f4m_1409b77e0 {
class LockedKeyCollection;
class KeyTable1409b77e0;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_1409b76d0(KeyTable1409b77e0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_1409b77e0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable1409b77e0* table = reinterpret_cast<KeyTable1409b77e0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_1409b76d0(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_1409b77e0

// @f4 0x1409b7820
namespace f4m_1409b7820 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arData) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b7820
template <>
bool CombatBlackboard::Get<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey,
                                                          CombatSuppressiveFireBehavior*& arData) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0xffffffff;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        arData = *(CombatSuppressiveFireBehavior**)Stack.GetData(uiOffset);
    const bool bresult = !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace f4m_1409b7820

// @f4 0x1409b7970
namespace f4m_1409b7970 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

extern uint32_t DAT_145a5c970;
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed) throw();

struct HandlerEntry1409b7970 {
    uint32_t key;
    void* handler;
    HandlerEntry1409b7970* next;
};

struct HandlerTable1409b7970 {
    char pad00[0xc];
    uint32_t capacity;
    char pad10[8];
    HandlerEntry1409b7970* sentinel;
    char pad20[8];
    HandlerEntry1409b7970* entries;
    BSSpinLock lock;

    bool Get(const uint32_t& key, void*& handler)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        HandlerEntry1409b7970* result = 0;
        if (entries) {
            HandlerEntry1409b7970* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool found = result != 0;
        if (found) {
            handler = result->handler;
        }
        return found;
    }
};

bool FUN_1408a5250(void* handler, void* arg) throw();

// Looks up the handler registered for the current key under the table's lock and passes it the argument.
bool FUN_1409b7970(HandlerTable1409b7970* table, void* arg)
{
    BSAutoLock guard(&table->lock);
    bool handled = false;
    uint32_t key = DAT_145a5c970;
    void* handler;
    if (table->Get(key, handler)) {
        handled = FUN_1408a5250(handler, arg);
    }
    return handled;
}
}   // namespace f4m_1409b7970

// @f4 0x1409b7b50
namespace f4m_1409b7b50 {
class ResultSource;
class ResultValue;

ResultValue* FUN_14108b310(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void FUN_1409b7b50(ResultSource* source, ResultValue** out)
{
    *out = FUN_14108b310(source);
}
}   // namespace f4m_1409b7b50

// @f4 0x1409b7b70
namespace f4m_1409b7b70 {
class ResultSource;
class ResultValue;

ResultValue* FUN_14108b310(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void FUN_1409b7b70(ResultSource* source, ResultValue** out)
{
    *out = FUN_14108b310(source);
}
}   // namespace f4m_1409b7b70

// @f4 0x1409b7bb0
namespace f4m_1409b7bb0 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct UnlockGuard {
    explicit UnlockGuard(BSSpinLock* l)
        : target(l->owningThread == GetCurrentThreadId() ? l : 0) {
        if (target) {
            target->Unlock();
        }
    }
    ~UnlockGuard() {
        if (target) {
            target->Lock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1409b7bb0 {
    uint8_t unk00[0x30];
    BSSpinLock lock;
    uint8_t unk38[8];
    void* ptr40;
};

extern "C" void FUN_1409b8020(void* p, void* a, void* b);

void FUN_1409b7bb0(Obj_1409b7bb0* self, void* a, void* b) {
    UnlockGuard guard(&self->lock);
    FUN_1409b8020(self->ptr40, a, b);
}
}   // namespace f4m_1409b7bb0
