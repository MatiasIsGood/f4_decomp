// src/f4staging/f4blk_140b10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140b11000
namespace f4m_140b11000 {
class CookingMenu;

// src: RTTI (slot 32 of CookingMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b11000(CookingMenu* object)
{
}
}   // namespace f4m_140b11000

// @f4 0x140b11010
namespace f4m_140b11010 {
struct CraftingEntry {
    void* item;
};

struct CraftingSelection {
    char base[0x18];
    void* context;
    unsigned int status;
};

class CookingMenuView {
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
    virtual CraftingEntry* CurrentEntry();

    char viewData[0x450];
    void* inventory;
    char reserved[0xe8];
    void* selectedItem;
    CraftingSelection* selection;
    char extra[0x2d1];
    bool showSelectedItem;
};

extern void FUN_1401251b0(void**, void* inventory);

void FUN_140b11010(CookingMenuView* menu)
{
    CraftingEntry* entry = 0;
    if (menu->showSelectedItem)
        entry = menu->CurrentEntry();
    void* item = entry ? entry->item : 0;
    void* inventory = menu->inventory;
    menu->selectedItem = item;
    CraftingSelection* selection = menu->selection;
    if (selection)
        selection->status = 1;
    if (menu->selection)
        FUN_1401251b0(&menu->selection->context, inventory);
}
}   // namespace f4m_140b11010

// @f4 0x140b11080
namespace f4m_140b11080 {
class CookingMenu;

bool FUN_140b11080(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b11080

// @f4 0x140b11090
namespace f4m_140b11090 {
struct Arg;
struct Result;
Result* FUN_14204abf0(Arg* arg);
void FUN_141b41fe0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140b11090(Arg* arg)
{
    FUN_141b41fe0(FUN_14204abf0(arg));
}
}   // namespace f4m_140b11090

// @f4 0x140b11290
namespace f4m_140b11290 {
// src: reasoned layout from this function: the menu's recipe list (a counter at +0x20, a selection at +0x18)
struct CookingRecipeList {
    uint8_t unk00[0x18];
    uint8_t selection[8];  // 18
    uint32_t count;        // 20
};

void FUN_1401251b0(void* selection, void* entry);  // selects the entry
void FUN_14128af80(void* list);                    // clears the menu's item list

// src: RTTI (.?AVCookingMenu@@, a GameMenuBase); fields from this function, slot 46 used here
class CookingMenuView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot46(int unk);  // slot 46

    uint8_t unk008[0x110 - 0x8];
    uint8_t itemList[0x348];       // 110
    void* unk458;                  // 458
    uint8_t unk460[0x548 - 0x460];
    void* unk548;                  // 548
    CookingRecipeList* recipes;    // 550
    uint8_t unk558[0x829 - 0x558];
    bool unk829;                   // 829
};

void FUN_140b195d0(CookingMenuView* menu);  // rebuilds the menu's display

// src: RTTI (slot 43 of CookingMenu's vtable); the function's name is not known. Resets the menu's selection state,
// re-selects the remembered entry, clears and rebuilds the lists, then runs slot 46.
void FUN_140b11290(CookingMenuView* menu)
{
    void* entry = menu->unk458;
    menu->unk548 = 0;
    if (menu->recipes) {
        menu->recipes->count = 0;
    }
    if (menu->recipes) {
        FUN_1401251b0(menu->recipes->selection, entry);
    }
    menu->unk829 = false;
    FUN_14128af80(menu->itemList);
    FUN_140b195d0(menu);
    menu->Slot46(0);
}
}   // namespace f4m_140b11290

// @f4 0x140b11310
namespace f4m_140b11310 {
void FUN_140b1c060(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b11310(char* p0)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x829)) = 0x1;
    FUN_140b1c060(p0);
}
}   // namespace f4m_140b11310

// @f4 0x140b11a30
namespace f4m_140b11a30 {
// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class NiAVObject;
class BGSKeyword;
class BGSConstructibleObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BGSConstructibleObject** recipes;   // +DD0
    uint32_t recipeCapacity;
    uint32_t padDDC;
    uint32_t recipeCount;               // +DE0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The lambdas of the cooking menu, written as classes named after their types (lambda types cannot be named).
// src: PC_PDB_2019 (class names)
struct _lambda_49c371bf69c77c63fe419ae457fd7ee7_ {
};
struct _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_ {
};

// ArrayPartitionRecursive<BSTTuple<NiAVObject*,const BGSKeyword*>,_lambda_49c371bf69c77c63fe419ae457fd7ee7_,
// BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x140b12eb0
unsigned int FUN_140b12eb0(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BSTTuple<NiAVObject*,const BGSKeyword*>,_lambda_49c371bf69c77c63fe419ae457fd7ee7_,
// BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x140b13150
void FUN_140b13150(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare, unsigned int low, unsigned int high);
// ArrayPartitionRecursive<BGSConstructibleObject*,_lambda_67c4a64c0d05ee3ddd027b2d81386c2d_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140b12d60
unsigned int FUN_140b12d60(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BGSConstructibleObject*,_lambda_67c4a64c0d05ee3ddd027b2d81386c2d_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140b130c0
void FUN_140b130c0(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare, unsigned int low, unsigned int high);

// The first level of a quick sort (the game inlines it).  src: reasoned
inline void ArrayQuickSort(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = FUN_140b12eb0(array, compare, 0, high);
            if (pivot > 0) {
                FUN_140b13150(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                FUN_140b13150(array, compare, pivot + 1, high);
            }
        }
    }
}
inline void ArrayQuickSort(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = FUN_140b12d60(array, compare, 0, high);
            if (pivot > 0) {
                FUN_140b130c0(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                FUN_140b130c0(array, compare, pivot + 1, high);
            }
        }
    }
}

class CookingMenu;

// The lambda that adds one recipe of the cooking station, written as a class named after its type; its body is out
// of line.  src: PC_PDB_2019 (class name)
struct _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_ {
    CookingMenu* menu;
    BSContainer::ForEachResult operator()(BGSConstructibleObject* recipe) { return FUN_140b11c90(recipe); }
    // _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_::operator()  // src: PC_PDB_2019 0x140b11c90
    BSContainer::ForEachResult FUN_140b11c90(BGSConstructibleObject* recipe);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
public:
    uint8_t pad08[0x438];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator> SlotObjects;   // +440
    uint8_t pad458[0x3b8];
};

// The cooking menu.  src: PC_PDB_2019 (class name and layout)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void FindValidRecipesAndCategories();

public:
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;   // +810
};

// Collects the recipes this cooking station can make and their categories, then sorts both lists.
// src: PC_PDB_2019 0x140b11a30
void CookingMenu::FindValidRecipesAndCategories()
{
    AvailableRecipes.clear();
    SlotObjects.clear();
    {
        _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_ collect = { this };
        BGSConstructibleObject** it = DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes;
        BGSConstructibleObject** end =
            DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes + DAT_1458cf080->recipeCount;
        for (; it != end; ++it) {
            if (*it && collect(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
    ArrayQuickSort(SlotObjects, _lambda_49c371bf69c77c63fe419ae457fd7ee7_());
    ArrayQuickSort(AvailableRecipes, _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_());
}
}   // namespace f4m_140b11a30

// @f4 0x140b11ba0
namespace f4m_140b11ba0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 FUN_1401e7d70(__int64, __int64);
void FUN_1401e7e60(__int64);
void FUN_1401e8220(int, int);
void FUN_1401e83e0(__int64);
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

int FUN_140b11ba0(__int64 unused, __int64 value)
{
    if (*(int*)DAT_1438cce00 != 2) {
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 ptr = FUN_141b0efd0((__int64)DAT_1438cc980, 168, 0, 0);
    if (ptr != 0) {
        ptr = FUN_1401e7d70(ptr, value);
    }
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)ptr);
    }
    FUN_1401e83e0((__int64)&ptr2);
    FUN_1401e8220(0, 0);
    __int64 ptr3 = ptr2;
    if (ptr3 != 0) {
        if (_InterlockedDecrement((long*)ptr3) == 0) {
            FUN_1401e7e60(ptr3);
            if (*(int*)DAT_1438cce00 != 2) {
                FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            FUN_141b0f2e0((__int64)DAT_1438cc980, ptr3, 0);
        }
    }
    return 0;
}
}   // namespace f4m_140b11ba0

// @f4 0x140b11c90
namespace f4m_140b11c90 {
// src: PC_PDB_2019 0x140b11c90
// CookingMenu.cpp: the predicate that collects a recipe form and its keywords.

class TESObjectREFR;
class TESForm;

extern "C" {
extern void* DAT_145aa4388;
}

// The form context a condition is evaluated in.
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);

    char pad_0000[0x68];
};

class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& arParams, unsigned int auiFunction) const;
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* apForm);
};

typedef struct {
    void* pUnk00;
} lambda_c5bc5cb9f6b409596c335538c40e21a3;

class BGSTypedKeywordValueArray9 {
public:
    void ForEachKeyword(const lambda_c5bc5cb9f6b409596c335538c40e21a3& arFunctor) const;
};

class TESForm {
public:
    char pad_0000[0x58];
    TESCondition condition;
    char pad_0059[0x07];
    TESForm* pUnk060;
    void* pUnk068;
    char pad_0070[0x08];
    BGSTypedKeywordValueArray9 keywords;
    char pad_0079[0x07];
    int iUnk080;
};

// The interface the menu asks whether a form may be offered.
class IFormFilter {
public:
    virtual bool Unk00();
    virtual bool Accepts(void* apData, unsigned int auiFlags);
};

typedef struct {
    char pad_0000[0x50];
    IFormFilter filter;
} FilterHolder;

// A BSTArray<T>: the heap block and its count, then the element count.
typedef struct {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
} RecipesArray;

class CookingMenu {
public:
    char pad_0000[0x2f8];
    void* pUnk2F8;
    char pad_0300[0x510];
    RecipesArray recipes;
};

// The predicate itself; it is handed each candidate recipe form.
class RecipeFormPredicate {
public:
    int operator()(TESForm* apForm) const;

    CookingMenu* pMenu;
};

int RecipeFormPredicate::operator()(TESForm* apForm) const
{
    if (apForm->iUnk080 == 0)
        return true;

    if (this->pMenu->pUnk2F8) {
        FilterHolder* pHolder = (FilterHolder*)this->pMenu->pUnk2F8;
        if (!pHolder->filter.Accepts(apForm->pUnk068, 0))
            return true;
    }

    TESObjectREFR* pPlayer = (TESObjectREFR*)DAT_145aa4388;
    ConditionCheckParams params(pPlayer, pPlayer, 0);
    if (!apForm->condition.IsTrueForAllButFunction(params, 0x11c0))
        return true;

    TESForm* pNameForm = apForm->pUnk060;
    if (!pNameForm)
        return true;
    const char* pName = TESFullName::GetFullName(pNameForm);
    if (!pName || !pName[0])
        return true;

    RecipesArray* pRecipes = &this->pMenu->recipes;
    unsigned int capacity = pRecipes->alloc.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pRecipes->alloc);
    unsigned int idx = pRecipes->base.AddUninitialized(functor, capacity, sizeof(TESForm*));
    if (idx != 0xffffffff) {
        TESForm** ppSlot = (TESForm**)pRecipes->alloc.data + idx;
        if (ppSlot)
            *ppSlot = apForm;
    }

    TESForm* pTarget = apForm;
    lambda_c5bc5cb9f6b409596c335538c40e21a3 keywordFunctor;
    keywordFunctor.pUnk00 = (void*)this;
    pTarget->keywords.ForEachKeyword(keywordFunctor);
    return true;
}
}   // namespace f4m_140b11c90

// @f4 0x140b11dc0
namespace f4m_140b11dc0 {
char* FUN_140568f60(char*);
extern void* DAT_142c18038;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b11dc0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x8));
    char* result2 = FUN_140568f60(value1);
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
    char* result4 = FUN_140568f60(value3);
    reinterpret_cast<void (*)(char*, char*)>(DAT_142c18038)(result4, result2);
}
}   // namespace f4m_140b11dc0

// @f4 0x140b11e00
namespace f4m_140b11e00 {
char* FUN_140568f60(char*);
extern void* DAT_142c18038;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b11e00(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
    char* result2 = FUN_140568f60(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* result4 = FUN_140568f60(value3);
    reinterpret_cast<void (*)(char*, char*)>(DAT_142c18038)(result4, result2);
}
}   // namespace f4m_140b11e00

// @f4 0x140b11e50
namespace f4m_140b11e50 {
struct NameSource_140b11e50;
const char* FUN_1401599b0(NameSource_140b11e50* source);

struct Named_140b11e50 {
    uint8_t pad00[0x60];
    NameSource_140b11e50* source;   // 0x60
};

inline const char* NameOf_140b11e50(const Named_140b11e50* item)
{
    return item ? FUN_1401599b0(item->source) : 0;
}

struct NameCompare_140b11e50 {
    int FUN_140b11e50(const Named_140b11e50* a, const Named_140b11e50* b) const;
};

int NameCompare_140b11e50::FUN_140b11e50(const Named_140b11e50* a, const Named_140b11e50* b) const
{
    const char* nameA = NameOf_140b11e50(a);
    const char* nameB = NameOf_140b11e50(b);
    int result = 0;
    if (nameA && nameB)
        result = _stricmp(nameA, nameB);
    return result;
}
}   // namespace f4m_140b11e50

// @f4 0x140b11ec0
namespace f4m_140b11ec0 {
class TESForm;

class TESFullName
{
public:
	static const char* GetFullName(const TESForm* apForm);
};

struct CookingMenuEntry
{
	char pad00[0x60];
	TESForm* pForm;
};

// src: PC_PDB_2019 0x140b11ec0 (Game/Interface/Menus/CookingMenu.cpp); sorts recipes by display name
int FUN_140b11ec0(const CookingMenuEntry* apObj1, const CookingMenuEntry* apObj2)
{
	const char* pName1 = apObj1 ? TESFullName::GetFullName(apObj1->pForm) : 0;
	const char* pName2 = apObj2 ? TESFullName::GetFullName(apObj2->pForm) : 0;
	return (pName1 && pName2) ? _stricmp(pName1, pName2) : 0;
}
}   // namespace f4m_140b11ec0

// @f4 0x140b11f50
namespace f4m_140b11f50 {
void FUN_140b12ca0(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b11f50(char* arg0, char* arg1)
{
    struct Local20 {
        uint64_t f0;
        char* f8;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1.f8 = arg1;
    char* value2 = *reinterpret_cast<char**>(value1);
    out1.f0 = 0x0;
    FUN_140b12ca0((value2 + 0x440), &out1);
    return 1;
}
}   // namespace f4m_140b11f50
