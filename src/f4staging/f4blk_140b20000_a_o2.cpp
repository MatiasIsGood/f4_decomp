// src/f4staging/f4blk_140b20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x140b2a090
namespace f4m_140b2a090 {
class DynamicMemoryManagementPol;
template<class Char, int MaxLength, class Policy> class BSStringT {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void FUN_140044040(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(other.pString ? other.pString : "", 0);
    }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ExamineMenu {
public:
    struct PropertyModInfo {
        unsigned char properties[48];
        void FUN_140b2ef10(const PropertyModInfo&) throw();
        PropertyModInfo(const PropertyModInfo& other) { FUN_140b2ef10(other); }
    };
};

template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<String, ExamineMenu::PropertyModInfo> Item;

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b2a090
void BSTArray<Item, BSScrapArrayAllocator>::ConstructItems<const Item&>(
    unsigned aiStartIndex, unsigned aiCount, const Item& aP0)
{
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace f4m_140b2a090

// @f4 0x140b2a150
namespace f4m_140b2a150 {
class BGSConstructibleObject;
class TESBoundObject;
class TESForm;
class BGSPerk;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class A, class B> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;

        void FUN_140beb980(BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char) throw();
        ModChoiceData(BGSConstructibleObject* recipe, BGSMod::Attachment::Mod* mod, unsigned char rank) {
            FUN_140beb980(recipe, mod, rank);
        }
    };
};

template<> template<>
// src: PC_PDB_2019 0x140b2a150
void BSTArray<WorkbenchMenuBase::ModChoiceData>::ConstructItems<BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, BGSConstructibleObject* aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;
    ModChoiceData* next = static_cast<ModChoiceData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ModChoiceData(aP0, aP1, aP2);
}
}   // namespace f4m_140b2a150

// @f4 0x140b2a260
namespace f4m_140b2a260 {
// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140b2a260ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b2a260Functor {
    const void* const* vtable;
    Unknown140b2a260ScrapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140b2a260Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// One 16-byte entry of the array.
struct Unknown140b2a260Entry {
    Unknown140b2a260Entry(const Unknown140b2a260Entry& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown140b2a260Entry& operator=(const Unknown140b2a260Entry& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
};

// A position in the array.
class Unknown140b2a260Iterator {
public:
    explicit Unknown140b2a260Iterator(Unknown140b2a260Entry* item) : item(item) {}
    Unknown140b2a260Entry& operator*() const { return *item; }
    Unknown140b2a260Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b2a260Iterator& other) const { return item != other.item; }

    Unknown140b2a260Entry* item;
};

struct Unknown140b2a260Array;

void FUN_140b315b0(Unknown140b2a260Array* array, uint32_t size);

// A BSScrapArray of entries.
struct Unknown140b2a260Array {
    Unknown140b2a260Iterator begin()
    {
        Unknown140b2a260Entry* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown140b2a260Entry*>(allocator.data);
        }
        return Unknown140b2a260Iterator(first);
    }
    Unknown140b2a260Iterator end()
    {
        Unknown140b2a260Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b2a260Entry*>(allocator.data) + base.size;
        }
        return Unknown140b2a260Iterator(last);
    }

    Unknown140b2a260Entry& operator[](uint32_t index) { return static_cast<Unknown140b2a260Entry*>(allocator.data)[index]; }

    // Copies every entry of this array into other; false when other cannot grow.
    bool FUN_140b2a260(Unknown140b2a260Array& other);

    Unknown140b2a260ScrapAllocator allocator;
    BSTArrayBase base;
};

bool Unknown140b2a260Array::FUN_140b2a260(Unknown140b2a260Array& other)
{
    if (other.base.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        FUN_140b315b0(&other, base.size);
        return true;
    } else {
        if (other.allocator.capacity < base.size) {
            Unknown140b2a260Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &other.allocator;
            if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, sizeof(Unknown140b2a260Entry))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.base.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown140b2a260Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &other.allocator;
                uint32_t added = other.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), other.allocator.capacity, sizeof(Unknown140b2a260Entry));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown140b2a260Entry(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140b2a260

// @f4 0x140b2a490
namespace f4m_140b2a490 {
class TESForm;

// src: PC_PDB_2019 0x140b2a490 (BSTTuple<TESForm*, unsigned int>, the element type)
struct FormCountTuple
{
    TESForm* first;
    uint32_t second;
};

// src: PC_PDB_2019 0x140b2a490 (BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>)
struct FormCountArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 0x140b2a490
// Find<BSTTuple<TESForm*, unsigned int>, lambda, BSTArrayHeapAllocator, TESForm*>: the index of the first
// element at or after aiStartIndex whose form is *apValue, or -1.
uint32_t FUN_140b2a490(const FormCountArray& arArray, TESForm* const* __restrict apValue, uint32_t aiStartIndex)
{
    TESForm* form;
    TESForm** formSlot = &form;
    uint32_t index = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == UINT32_MAX; ++i) {
        form = static_cast<FormCountTuple*>(arArray.data)[i].first;
        if (form == *apValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b2a490

// @f4 0x140b2a4e0
namespace f4m_140b2a4e0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

void FUN_140b2a4e0(uint64_t * argument1,uint64_t * __restrict argument2,unsigned int argument3)
{
  int64_t value2;
  uint64_t entry;
  uint64_t *entry64 = (uint64_t *)&entry;
  uint32_t value1;

  value2 = (uint64_t)argument3;
  value1 = 4294967295;
  if ((uint32_t)value2 < *(uint32_t *)(argument1 + 0x2)) {
    value2 = (int64_t)value2 << 4u;
    do {
      if (value1 != 0xffffffffull) {
        break;
      }
      entry = *(uint64_t *)(argument1[0] + value2);
      if (entry == *argument2) {
        value1 = argument3;
      }
      value2 = 0x10 + value2;
      argument3 = 1 + argument3;
    } while (argument3 < *(unsigned int *)(0x2 + argument1));
  }
  return;
}
}   // namespace f4m_140b2a4e0

// @f4 0x140b2a530
namespace f4m_140b2a530 {
// The modifications of objects.  src: PC_PDB_2019 (namespace name)
namespace BGSMod {
namespace Attachment {
    // A modification.  src: PC_PDB_2019 (class name)
    class Mod;
}
}

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kMISC = 0x23,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[8];
    uint32_t formFlags;       // +10
    uint32_t formID;          // +14
    uint8_t pad18[2];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};
// A miscellaneous item.  src: PC_PDB_2019 (class name)
class TESObjectMISC : public TESBoundObject {
public:
    // The flag of the items that are loose mods.  src: reasoned
    enum {
        kLooseMod = 1 << 7,
    };
    // src: PC_PDB_2019 (bound name)
    BGSMod::Attachment::Mod* GetDefaultMod() const;
    // Whether the item is a loose mod.  src: reasoned
    bool IsLooseMod() const { return (formFlags >> 7) & 1; }
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetModRank() const;
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x10];
        Stack* nextStack;             // +10
        ExtraDataList* extra;         // +18
    };
    // Visits each stack while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachStack(F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (Stack* stack = stackData; result == BSContainer::kContinue && stack; stack = stack->nextStack) {
            result = functor(*stack);
        }
        return result;
    }

    TESBoundObject* object;           // +00
    Stack* stackData;                 // +08
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};
// The base of the crafting menus.  src: PC_PDB_2019 (class name)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the mod +0, the rank +30)
    struct ModChoiceData {
        const BGSMod::Attachment::Mod* mod;      // +00
        uint8_t pad08[0x28];
        unsigned char rank;                      // +30
        uint8_t pad31[7];
    };
};
// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual bool VirtualSlot65();
};

// The lambda that reads the mod rank of the first stack that has one (inlined; its type name is not in the
// symbols).  src: reasoned
struct GetRankFunctor {
    unsigned int& rank;
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        rank = stack.extra->GetModRank();
        return rank ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// The lambda that tells whether a mod choice is the loose mod an item stands for, at the item's rank, written as a
// class named after its type (lambda types cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_18a51ba4d60e1b4678f8a22f326531a1_ {
    ExamineMenu*& menu;
    __forceinline bool operator()(const WorkbenchMenuBase::ModChoiceData& choice, const BGSInventoryItem& item) const
    {
        unsigned int rank = 0;
        GetRankFunctor getRank = { rank };
        item.ForEachStack(getRank);
        return item.object->formType == kMISC && static_cast<TESObjectMISC*>(item.object)->IsLooseMod() &&
               choice.mod == static_cast<TESObjectMISC*>(item.object)->GetDefaultMod() &&
               (menu->VirtualSlot65() || choice.rank == rank);
    }
};

// Find<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator, BGSInventoryItem>: the index of the first
// element from a start index that the lambda accepts for the value, or -1.  src: PC_PDB_2019 0x140b2a530
unsigned int FUN_140b2a530(const BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& arArray,
    const BGSInventoryItem& arValue, unsigned int aiStartIndex, const _lambda_18a51ba4d60e1b4678f8a22f326531a1_& arFunctor)
{
    unsigned int index = unsigned int(-1);
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && index == unsigned int(-1); ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b2a530

// @f4 0x140b2a620
namespace f4m_140b2a620 {
void FUN_140b2a640(void* apA, void* apB, void* apC, void* apOut);

void FUN_140b2a620(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_140b2a640(apA, apB, apC, acBuffer);
}
}   // namespace f4m_140b2a620

// @f4 0x140b2a640
namespace f4m_140b2a640 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over an allocator and the shared base)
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

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class BGSKeyword : public TESForm
{
};

// The keyword as a form of that type, or null.  src: reasoned
inline const BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->cFormType == 4 ? static_cast<const BGSKeyword*>(apForm) : 0;
}

// The list of keywords that gives the display order (its forms at 0x20).  src: offsets this function reads
struct KeywordOrderList
{
    char cData[0x20];
    BSTArray<TESForm*> kForms;
};

extern KeywordOrderList* DAT_1459dde80;

class NiAVObject;

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> SortEntry;
typedef BSTArray<SortEntry, BSTArrayHeapAllocator> SortArray;

// src: reasoned
struct FindKeywordIndicesFunctor
{
    FindKeywordIndicesFunctor(const SortEntry& arEntryA, const SortEntry& arEntryB, unsigned int& aruiIndexA, unsigned int& aruiIndexB, unsigned int& aruiIndex)
        : rEntryA(arEntryA), rEntryB(arEntryB), ruiIndexA(aruiIndexA), ruiIndexB(aruiIndexB), ruiIndex(aruiIndex)
    {
    }

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        const BGSKeyword* pKeyword = AsKeyword(apForm);
        if (pKeyword == rEntryA.second)
            ruiIndexA = ruiIndex;
        if (pKeyword == rEntryB.second)
            ruiIndexB = ruiIndex;
        ++ruiIndex;
        return ruiIndexA == 0xFFFFFFFFu || ruiIndexB == 0xFFFFFFFFu ? BSContainer::Continue : BSContainer::Stop;
    }

    const SortEntry& rEntryA;
    const SortEntry& rEntryB;
    unsigned int& ruiIndexA;
    unsigned int& ruiIndexB;
    unsigned int& ruiIndex;
};

// src: reasoned
struct KeywordCompareFunctor
{
    explicit KeywordCompareFunctor(KeywordOrderList*& arpOrderList) : rpOrderList(arpOrderList) {}

    int operator()(const SortEntry& arEntryA, const SortEntry& arEntryB) const
    {
        unsigned int uiIndexA = 0xFFFFFFFFu;
        unsigned int uiIndexB = 0xFFFFFFFFu;
        unsigned int uiIndex = 0;
        if (rpOrderList)
            rpOrderList->kForms.ForEach(FindKeywordIndicesFunctor(arEntryA, arEntryB, uiIndexA, uiIndexB, uiIndex));
        if (uiIndexB > uiIndexA)
            return 1;
        if (uiIndexB < uiIndexA)
            return -1;
        return 0;
    }

    KeywordOrderList*& rpOrderList;
};

unsigned int FUN_140b2a640(const SortArray& arArray, const SortEntry& arValue, const KeywordCompareFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = arArray.size;
    unsigned int uiExactIndex = 0xFFFFFFFFu;
    if (uiResult == 0)
        return uiResult;
    int aiBegin = 0;
    int aiEnd = static_cast<int>(uiResult) - 1;
    KeywordCompareFunctor kFunctor(DAT_1459dde80);
    while (aiBegin <= aiEnd)
    {
        if (uiExactIndex != 0xFFFFFFFFu)
            return uiExactIndex;
        unsigned int uiMid = aiBegin + ((aiEnd - aiBegin) >> 1);
        int aiCompare = kFunctor(arValue, arArray[uiMid]);
        if (aiCompare > 0)
        {
            aiEnd = static_cast<int>(uiMid) - 1;
        }
        else if (aiCompare == 0)
        {
            arbFoundExact = true;
            uiExactIndex = uiMid;
        }
        else
        {
            aiBegin = static_cast<int>(uiMid) + 1;
        }
    }
    if (uiExactIndex == 0xFFFFFFFFu)
        return static_cast<unsigned int>(aiBegin);
    return uiExactIndex;
}
}   // namespace f4m_140b2a640

// @f4 0x140b2a7a0
namespace f4m_140b2a7a0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b29160(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b2a7a0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b29160(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2a7a0

// @f4 0x140b2a810
namespace f4m_140b2a810 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2a810 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2a810* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2a810* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2a810 {
    explicit ReadLockGuard140b2a810(ReadWriteLock140b2a810* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2a810() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2a810* lock;
};

struct Collection140b2a810 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2a810 lock;  // 78

    void FUN_140b2a810(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2a7a0(void* items, void* argument) throw();

// Run FUN_140b2a7a0 on the items under the read lock.
void Collection140b2a810::FUN_140b2a810(void* argument)
{
    ReadLockGuard140b2a810 guard(&lock);
    FUN_140b2a7a0(items, argument);
}
}   // namespace f4m_140b2a810

// @f4 0x140b2a860
namespace f4m_140b2a860 {
struct Entry
{
    uint64_t first;
    uint32_t second;
};

struct EntryArray
{
    uint8_t unknown000[0x8];
    Entry* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_140bec360(uint64_t owner, uint64_t value, uint32_t code);

uint32_t FUN_140b2a860(const EntryArray* array, const uint64_t* owner)
{
    uint32_t count = array->count;
    Entry* last = 0;
    Entry* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
        FUN_140bec360(*owner, entry->first, entry->second);
    return 1;
}
}   // namespace f4m_140b2a860

// @f4 0x140b2a8c0
namespace f4m_140b2a8c0 {
struct Item {
    uint64_t a;
    uint32_t b;
};

struct ItemArray {
    uint64_t pad0;
    Item* items;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t count;
};

extern "C" int FUN_140b26160(void* self, Item* item);

int FUN_140b2a8c0(ItemArray* arr, void* self)
{
    Item* end = nullptr;
    Item* it = nullptr;
    if (arr->count != 0) {
        it = arr->items;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        Item tmp;
        tmp.a = it->a;
        tmp.b = it->b;
        result = FUN_140b26160(self, &tmp);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140b2a8c0

// @f4 0x140b2a940
namespace f4m_140b2a940 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESBoundObject;

class TESForm
{
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x98 - 0x1b];
    TESBoundObject* base;

    TESBoundObject* GetBase() const { return formType == 8 ? base : 0; }
};

class TESBoundObject;
class ExtraDataList;
struct INSTANCE_FILTER;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : _ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer();
    T* _ptr;
};

class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra,
        uint32_t count, TESObjectREFR* oldContainer, const INSTANCE_FILTER* filter,
        const TESObjectREFR* newContainer);
};

struct FormCount
{
    TESForm* first;
    uint32_t second;
};

struct FormCountArray
{
    FormCount* data;
    uint64_t capacity;
    uint32_t size;

    FormCount* begin() const { return !size ? 0 : data; }
    FormCount* end() const { return !size ? 0 : data + size; }
};

struct ExamineLambda
{
    TESObjectREFR* ref;

    BSContainer::ForEachResult operator()(const FormCount& e) const
    {
        TESForm* form = e.first;
        TESBoundObject* obj = form ? form->GetBase() : 0;
        TESBoundObject* item = obj;
        if (!item && form) item = reinterpret_cast<TESBoundObject*>(form);
        if (item)
            ref->AddInventoryItem(item, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(), e.second, 0, 0, 0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b2a940
BSContainer::ForEachResult FUN_140b2a940(FormCountArray* arr, const ExamineLambda& functor)
{
    for (FormCount* it = arr->begin(), *e = arr->end(); it != e; ++it) {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b2a940

// @f4 0x140b2a9f0
namespace f4m_140b2a9f0 {
struct Count_140b2a9f0
{
    char pad00[0x10];
    Count_140b2a9f0* next;      // 0x10
    char pad18[8];
    int32_t count;              // 0x20
};

struct Form_140b2a9f0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x158 - 0x1b];
    void* data;                 // 0x158
};

struct Entry_140b2a9f0
{
    Form_140b2a9f0* form;       // 0x00
    Count_140b2a9f0* counts;    // 0x08
};

struct Query_140b2a9f0
{
    Form_140b2a9f0** target;    // 0x00
    int32_t* total;             // 0x08
};

int FUN_140154f60(void* data, Form_140b2a9f0* target);

template <class F>
inline int VisitCounts_140b2a9f0(Count_140b2a9f0* node, F& visitor)
{
    int result = 1;
    do {
        if (!node)
            break;
        result = visitor(node);
        node = node->next;
    } while (result == 1);
    return result;
}

struct SumCounts_140b2a9f0
{
    int32_t* total;
    int operator()(Count_140b2a9f0* node) { *total += node->count; return 1; }
};

struct EntryList_140b2a9f0
{
    Entry_140b2a9f0* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140b2a9f0* begin() { return size == 0 ? 0 : data; }
    Entry_140b2a9f0* end() { return size == 0 ? 0 : data + size; }

    uint32_t FUN_140b2a9f0(Query_140b2a9f0* query);
};

uint32_t EntryList_140b2a9f0::FUN_140b2a9f0(Query_140b2a9f0* query)
{
    Entry_140b2a9f0* it = begin();
    Entry_140b2a9f0* last = end();
    for (; it != last; ++it)
    {
        Form_140b2a9f0* form = it->form;
        if (!form)
            continue;
        if (form->type == 0x23 && (*query->target)->type == 8)
        {
            int multiplier = FUN_140154f60(form->data, *query->target);
            if (multiplier)
            {
                int sum = 0;
                SumCounts_140b2a9f0 f = { &sum };
                VisitCounts_140b2a9f0(it->counts, f);
                *query->total += sum * multiplier;
            }
        }
        else if (form == *query->target)
        {
            SumCounts_140b2a9f0 f = { query->total };
            VisitCounts_140b2a9f0(it->counts, f);
        }
    }
    return 1;
}
}   // namespace f4m_140b2a9f0

// @f4 0x140b2aac0
namespace f4m_140b2aac0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2aac0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2aac0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2aac0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2aac0 {
    explicit ReadLockGuard140b2aac0(ReadWriteLock140b2aac0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2aac0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2aac0* lock;
};

struct Collection140b2aac0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2aac0 lock;  // 78

    void FUN_140b2aac0(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2a9f0(void* items, void* argument) throw();

// Run FUN_140b2a9f0 on the items under the read lock.
void Collection140b2aac0::FUN_140b2aac0(void* argument)
{
    ReadLockGuard140b2aac0 guard(&lock);
    FUN_140b2a9f0(items, argument);
}
}   // namespace f4m_140b2aac0

// @f4 0x140b2ab10
namespace f4m_140b2ab10 {
struct Entry_140b2ab10
{
	void* object;       // 0x00
	uint8_t flag;       // 0x08
};


int FUN_140b22b50(void* visitor, Entry_140b2ab10* entry);

struct EntryList_140b2ab10
{
	Entry_140b2ab10* data;   // 0x00
	uint32_t capacity;              // 0x08
	uint32_t pad0c;
	uint32_t size;                  // 0x10

	Entry_140b2ab10* begin() { return size == 0 ? 0 : data; }
	Entry_140b2ab10* end() { return size == 0 ? 0 : data + size; }
};

int FUN_140b2ab10(EntryList_140b2ab10* list, void* visitor)
{
	Entry_140b2ab10* it = list->begin();
	Entry_140b2ab10* last = list->end();
	int result = 1;
	for (; it != last; ++it) {
		Entry_140b2ab10 copy;
		copy.object = it->object;
		copy.flag = it->flag;
		result = FUN_140b22b50(visitor, &copy);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140b2ab10

// @f4 0x140b2aba0
namespace f4m_140b2aba0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b24e70(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b2aba0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b24e70(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2aba0

// @f4 0x140b2ac10
namespace f4m_140b2ac10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2ac10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2ac10* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2ac10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2ac10 {
    explicit ReadLockGuard140b2ac10(ReadWriteLock140b2ac10* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2ac10() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2ac10* lock;
};

struct Collection140b2ac10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2ac10 lock;  // 78

    void FUN_140b2ac10(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2aba0(void* items, void* argument) throw();

// Run FUN_140b2aba0 on the items under the read lock.
void Collection140b2ac10::FUN_140b2ac10(void* argument)
{
    ReadLockGuard140b2ac10 guard(&lock);
    FUN_140b2aba0(items, argument);
}
}   // namespace f4m_140b2ac10

// @f4 0x140b2ac60
namespace f4m_140b2ac60 {
struct Entry_140b2ac60
{
    Entry_140b2ac60() {}
    Entry_140b2ac60(const Entry_140b2ac60& o) : first(o.first), second(o.second) {}
    void* first;
    void* second;
};

struct Array_140b2ac60
{
    Entry_140b2ac60* data;      // 0x00
    uint32_t capacity;          // 0x08
    char pad0c[4];
    uint32_t size;              // 0x10

    Entry_140b2ac60* begin() { return size == 0 ? 0 : data; }
    Entry_140b2ac60* end() { return size == 0 ? 0 : data + size; }

    int FUN_140b2ac60(void* visitor);
};

int FUN_140b23180(void* visitor, Entry_140b2ac60 entry);

int Array_140b2ac60::FUN_140b2ac60(void* visitor)
{
    int result = 1;
    Entry_140b2ac60* it = begin();
    Entry_140b2ac60* last = end();
    for (; it != last; ++it)
    {
        result = FUN_140b23180(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2ac60

// @f4 0x140b2ad50
namespace f4m_140b2ad50 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// BSTTuple<TESBoundObject*, unsigned int>: an object pointer and a count, padded to 16 bytes.
struct SpareChangeEntry
{
    void* object;     // +0x00
    uint32_t count;   // +0x08
};

struct SpareChangeFunctor;

// BSScrapArrayAllocator.  src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    void* scrapHeap;      // +0x00
    void* data;           // +0x08
    uint32_t allocSize;   // +0x10
};

// BSTArray<T, Allocator>: allocator first, then BSTArrayBase.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
            p = static_cast<T*>(data);
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
            p = static_cast<T*>(data) + size;
        return p;
    }

    BSContainer::ForEachResult ForEach(const SpareChangeFunctor& functor);
};

BSContainer::ForEachResult FUN_140b26300(const SpareChangeFunctor* functor, const SpareChangeEntry& entry);

// BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach<spare-change visitor>  // src: PC_PDB_2019 0x140b2ad50
BSContainer::ForEachResult BSTArray<SpareChangeEntry, BSScrapArrayAllocator>::ForEach(const SpareChangeFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SpareChangeEntry* current = begin(), *last = end(); current != last; ++current)
    {
        SpareChangeEntry entry;
        entry.object = current->object;
        entry.count = current->count;
        result = FUN_140b26300(&functor, entry);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140b2ad50

// @f4 0x140b2add0
namespace f4m_140b2add0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b24630(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b2add0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b24630(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2add0

// @f4 0x140b2ae40
namespace f4m_140b2ae40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2ae40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2ae40* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2ae40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2ae40 {
    explicit ReadLockGuard140b2ae40(ReadWriteLock140b2ae40* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2ae40() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2ae40* lock;
};

struct Collection140b2ae40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2ae40 lock;  // 78

    void FUN_140b2ae40(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2add0(void* items, void* argument) throw();

// Run FUN_140b2add0 on the items under the read lock.
void Collection140b2ae40::FUN_140b2ae40(void* argument)
{
    ReadLockGuard140b2ae40 guard(&lock);
    FUN_140b2add0(items, argument);
}
}   // namespace f4m_140b2ae40

// @f4 0x140b2ae90
namespace f4m_140b2ae90 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b258a0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b2ae90(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b258a0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2ae90

// @f4 0x140b2af00
namespace f4m_140b2af00 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2af00 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2af00* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2af00* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2af00 {
    explicit ReadLockGuard140b2af00(ReadWriteLock140b2af00* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2af00() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2af00* lock;
};

struct Collection140b2af00 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2af00 lock;  // 78

    void FUN_140b2af00(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2ae90(void* items, void* argument) throw();

// Run FUN_140b2ae90 on the items under the read lock.
void Collection140b2af00::FUN_140b2af00(void* argument)
{
    ReadLockGuard140b2af00 guard(&lock);
    FUN_140b2ae90(items, argument);
}
}   // namespace f4m_140b2af00

// @f4 0x140b2af50
namespace f4m_140b2af50 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t FUN_140b24d80(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140b2af50(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140b2af50(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140b24d80(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2af50

// @f4 0x140b2afc0
namespace f4m_140b2afc0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b23b60(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b2afc0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b23b60(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2afc0
