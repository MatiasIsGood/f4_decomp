// src/f4staging/f4blk_140be0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140beb170
namespace f4m_140beb170 {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10fc0(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return static_cast<T*>(data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};


class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSSoundDescriptorForm;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class TESContainer;
class ExtraDataList;

// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RecipeComponentArray;

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stacks;
};

// The items of a reference.  src: PC_PDB_2019 (class name and layout)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound names)
    BGSInventoryList(const TESContainer* container, BSPointerHandle<TESObjectREFR> owner);
    ~BGSInventoryList();
    void AddItem(TESBoundObject* object, unsigned int count, ExtraDataList* extra, unsigned short stack);

    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // +58
    uint8_t pad70[0x10];
};

// Recipes.  src: PC_PDB_2019 (class name)
class BGSConstructibleObject {
public:
    // src: PC_PDB_2019 (bound name)
    static bool ListHasRequiredItems(RecipeComponentArray* requiredItems, const BGSInventoryList& inventory,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >* usedItems, bool ignoreZeroCount);
};

// The lambda that orders the items of the inventory list, written as a class named after its type (lambda types
// cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_1285365fa7318c83fd116141101a06a3_ {
};
// The ordering lambda.  src: PC_PDB_2019 (`anonymous-namespace'::ItemPriorityFunc)
extern _lambda_1285365fa7318c83fd116141101a06a3_ DAT_145a690d2;
// Whether the ordering is reversed.  src: PC_PDB_2019 (bool bReverseSort)
extern bool DAT_145a690d0;

// ArrayPartitionRecursive<BGSInventoryItem,_lambda_1285365fa7318c83fd116141101a06a3_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140bece00
unsigned int FUN_140bece00(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& array,
    _lambda_1285365fa7318c83fd116141101a06a3_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BGSInventoryItem,_lambda_1285365fa7318c83fd116141101a06a3_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140bed340
void FUN_140bed340(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& array,
    _lambda_1285365fa7318c83fd116141101a06a3_& compare, unsigned int low, unsigned int high);

// Sorts an array with a comparison.  src: reasoned (the game inlines the first level of the quick sort)
template <class F>
inline void ArrayQuickSort(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& array, F& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = FUN_140bece00(array, compare, 0, high);
            if (pivot > 0) {
                FUN_140bed340(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                FUN_140bed340(array, compare, pivot + 1, high);
            }
        }
    }
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and layout)
class WorkbenchMenuBase : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    bool GenerateBestRecipe(RecipeComponentArray* apRequiredItemA, const BGSInventoryList& arList,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arOutItemA);

    uint8_t pad08[0x2f8];
    ExtraDataList* spRecipeExtraDataList;   // +300  (a BSTSmartPointer<ExtraDataList>)
};

// Picks the items a recipe uses: if the inventory has everything, rebuilds the chosen items as their own list,
// orders it and picks again from that list, so the best items are used first.
// src: PC_PDB_2019 0x140beb170
bool WorkbenchMenuBase::GenerateBestRecipe(RecipeComponentArray* apRequiredItemA, const BGSInventoryList& arList,
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arOutItemA)
{
    bool result = BGSConstructibleObject::ListHasRequiredItems(apRequiredItemA, arList, &arOutItemA, false);
    if (result) {
        BGSInventoryList temp(0, DAT_1438cce04);
        BSTTuple<TESBoundObject*, unsigned int>* it = arOutItemA.begin();
        BSTTuple<TESBoundObject*, unsigned int>* last = arOutItemA.end();
        for (; it != last; ++it) {
            temp.AddItem(it->first, static_cast<unsigned short>(it->second), spRecipeExtraDataList, 0);
        }
        DAT_145a690d0 = true;
        ArrayQuickSort(temp.DataA, DAT_145a690d2);
        if (arOutItemA.data) {
            arOutItemA.Deallocate();
            arOutItemA.size = 0;
        }
        result = BGSConstructibleObject::ListHasRequiredItems(apRequiredItemA, temp, &arOutItemA, false);
    }
    return result;
}
}   // namespace f4m_140beb170

// @f4 0x140beb310
namespace f4m_140beb310 {
// src: PC_PDB_2019 0x140beb310

class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;  // src: PC_PDB_2019 0x14008a430
};

class WorkbenchCondition {
public:
    virtual void UnusedVirtual();
    virtual bool Matches(TESForm* apForm, TBO_InstanceData* apInstanceData);
};

class TESObjectREFR {
public:
    char padding0[0x50];
    WorkbenchCondition condition;
    char padding1[0xa8];
    ExtraDataList* extraDataList;
};

class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    void* data;
};

class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& arName, void* apData) : name(arName), data(apData) {}

    BSFixedString name;
    void* data;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);  // src: PC_PDB_2019 0x140b14510
};

class UI {
public:
    char padding[0x120];
    BSTEventSource<TutorialEvent> tutorialEvents;
};

extern TESForm* DAT_1458e3448;
extern TESForm* DAT_1458e3480;
extern UI* DAT_1458d0898;

class GameMenuBase {
public:
    char padding[0x2f8];
};

class WorkbenchMenuBase : public GameMenuBase {
public:
    TESObjectREFR* spWorkbenchRef;
protected:
    void SendAlchemyTutorialEvent(bool abEntering);
};


static void SendTutorialEvent(const BSFixedString& arName)
{
    TutorialEvent event(arName, nullptr);
    DAT_1458d0898->tutorialEvents.Notify(event);
}

static bool HasWorkbenchKeyword(WorkbenchMenuBase* apMenu, TESForm* apForm)
{
    TESObjectREFR* ref = apMenu->spWorkbenchRef;
    WorkbenchCondition* cond = &ref->condition;
    TBO_InstanceData* data = ref->extraDataList->GetInstanceData();
    return cond->Matches(apForm, data);
}

void WorkbenchMenuBase::SendAlchemyTutorialEvent(bool abEntering)
{
    TESForm* form = DAT_1458e3448;
    const char* chosen = nullptr;
    if (form && HasWorkbenchKeyword(this, form)) {
        chosen = abEntering ? "OnEnterCookingWorkbench" : "OnExitCookingWorkbench";
    } else if ((form = DAT_1458e3480) && HasWorkbenchKeyword(this, form)) {
        chosen = abEntering ? "OnEnterChemWorkbench" : "OnExitChemWorkbench";
    }
    if (chosen) {
        SendTutorialEvent(BSFixedString(chosen));
    }
}
}   // namespace f4m_140beb310

// @f4 0x140bebaa0
namespace f4m_140bebaa0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_1402e80e0(void*, void*, uint32_t) throw();
void FUN_140bebd00(void*);

struct RequiredPerksArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RequiredPerksArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00((uint8_t*)this + 0x10);
    }
    ~RequiredPerksArray();
};

struct ModChoiceData
{
    ModChoiceData(void* recipe, void* mod, uint8_t rank, uint8_t index);

    void* pMod; // +0x0
    void* pRecipe; // +0x8
    void* pRequiredItems; // +0x10
    RequiredPerksArray requiredPerksA; // +0x18
    uint8_t cRank; // +0x30
    uint8_t index; // +0x31
};

ModChoiceData::ModChoiceData(void* recipe, void* mod, uint8_t rank, uint8_t aIndex)
    : pMod(mod), pRecipe(recipe), pRequiredItems(nullptr)
{
    cRank = rank;
    index = aIndex;
    if (pRecipe != nullptr)
    {
        FUN_1402e80e0(pRecipe, &pRequiredItems, cRank);
    }
    FUN_140bebd00(this);
}
}   // namespace f4m_140bebaa0

// @f4 0x140bebc50
namespace f4m_140bebc50 {
// src: PC_PDB_2019 0x140bebc50
// WorkbenchMenuBase::ModChoiceData::~ModChoiceData() (Game/Interface/Menus/WorkbenchMenuBase.cpp): releases the
// required item list, then the required perks array.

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

class TESForm;
class BGSPerk;
class TESBoundObject;
class BGSConstructibleObject;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair {

// src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal)
union SharedVal
{
    unsigned int i;
    float f;
};

void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& arpList);

}   // namespace BGSTypedFormValuePair

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

// src: PC_PDB_2019 (WorkbenchMenuBase)
class WorkbenchMenuBase
{
public:
    // src: PC_PDB_2019 (WorkbenchMenuBase::ModChoiceData)
    struct ModChoiceData
    {
        ~ModChoiceData();

        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };                                                                                                    // 00
        const BGSConstructibleObject* pRecipe;                                                                // 08
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems; // 10
        BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;                      // 18
        unsigned char cRank;                                                                                  // 30
        unsigned char Index;                                                                                  // 31
    };
};

WorkbenchMenuBase::ModChoiceData::~ModChoiceData()
{
    BGSTypedFormValuePair::Clear(pRequiredItems);
}
}   // namespace f4m_140bebc50
