// src/f4staging/f4blk_140ba0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140ba3300
namespace f4m_140ba3300 {
struct Object_140ba3300
{
    void FUN_140ba3300();
    void FUN_140b1d660(); // the base class step

    uint8_t unk000[0x848];
    bool    done; // 0x848
};

// Runs the base step and marks the object done.
void Object_140ba3300::FUN_140ba3300()
{
    FUN_140b1d660();
    done = true;
}
}   // namespace f4m_140ba3300

// @f4 0x140ba3330
namespace f4m_140ba3330 {
char* FUN_140b1f5b0();
extern char* DAT_143781ec8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140ba3330(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x2F0));
    if (value1 != 0) {
        char* value2 = DAT_143781ec8;
        return value2;
    }
    return FUN_140b1f5b0();
}
}   // namespace f4m_140ba3330

// @f4 0x140ba3350
namespace f4m_140ba3350 {
// PowerArmorModMenu::GetBuildConfirmQuestion (PDB 1.10.155)

class TESForm;

struct TESFullName
{
    static const char* __cdecl GetFullName(const TESForm* form);
};

int __cdecl FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct EquippedItem
{
    unsigned char unk0[0x60];
    TESForm* form;
};

struct EquipResult
{
    unsigned char unk0[8];
    EquippedItem* item;
};

struct PowerArmorModMenu
{
    virtual void Virtual00() = 0;
    virtual void Virtual01() = 0;
    virtual void Virtual02() = 0;
    virtual void Virtual03() = 0;
    virtual void Virtual04() = 0;
    virtual void Virtual05() = 0;
    virtual void Virtual06() = 0;
    virtual void Virtual07() = 0;
    virtual void Virtual08() = 0;
    virtual void Virtual09() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual void Virtual12() = 0;
    virtual void Virtual13() = 0;
    virtual void Virtual14() = 0;
    virtual void Virtual15() = 0;
    virtual void Virtual16() = 0;
    virtual void Virtual17() = 0;
    virtual void Virtual18() = 0;
    virtual void Virtual19() = 0;
    virtual void Virtual20() = 0;
    virtual void Virtual21() = 0;
    virtual void Virtual22() = 0;
    virtual void Virtual23() = 0;
    virtual void Virtual24() = 0;
    virtual EquipResult* GetEquipped() = 0;

    unsigned char unk0[0x2e8];
    bool repair;
};

void FUN_140ba3350(PowerArmorModMenu* self, char* buffer, unsigned int size)
{
    EquipResult* equipped = self->GetEquipped();
    if (equipped->item != 0)
    {
        EquippedItem* item = self->GetEquipped()->item;
        TESForm* form = item->form;
        const char* name = TESFullName::GetFullName(form);
        const char* verb = self->repair ? "$$Repair" : "$$Make";
        FormatTextBuffer(buffer, size, "%s %s?", verb, name);
    }
}
}   // namespace f4m_140ba3350

// @f4 0x140ba33e0
namespace f4m_140ba33e0 {
class BGSInventoryItem;
struct WorkbenchMenuBase { struct ModChoiceData { char data[1]; }; };
typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;

struct StackIndexArray {
    unsigned int flags;
    unsigned int pad04;
    union {
        unsigned short* pHeap;
        unsigned short local[4];
    } buffer;
    unsigned long long size;

    const unsigned short* GetData() const { return (flags & 0x80000000) ? buffer.local : buffer.pHeap; }
};

struct StackList {
    unsigned int id;
    unsigned int pad04;
    StackIndexArray stacks;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& id) const;
};

extern BGSInventoryInterface* DAT_1458d4980;
extern StackList DAT_145a66bb0;
void* GetIndexedStackNodeValue(const void* item, unsigned int index);
bool IsEntry25ValueBelowThreshold(void* value);

struct InventoryUIEntries {
    StackList* items;
    unsigned long long pad08;
    unsigned int itemCount;
    unsigned int pad14;
    bool locked;

    const StackList& GetEntry(unsigned int index) const
    {
        if (!locked && (int)index >= 0 && index < itemCount)
            return items[index];
        return DAT_145a66bb0;
    }
};

class ExamineMenuBase {
public:
    virtual ~ExamineMenuBase();
    char pad[0x3d0 - 8];
};

class ExamineMenu : public ExamineMenuBase {
protected:

    int GetSelectedIndex() const;
    bool CheckRequirements(const ModChoiceData& data, bool flag);

    InventoryUIEntries entries;
    char pad3f0[0x810 - 0x3f0];
};

class PowerArmorModMenu : public ExamineMenu {
public:
    virtual bool GetCanRepairSelectedItem();
    ModChoiceData RepairData;
};

// src: PC_PDB_2019 0x140ba33e0
bool PowerArmorModMenu::GetCanRepairSelectedItem()
{
    const StackList* entry = &entries.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry->id);
    if (item) {
        if (GetIndexedStackNodeValue(item, entry->stacks.GetData()[0])) {
            if (IsEntry25ValueBelowThreshold(GetIndexedStackNodeValue(item, entry->stacks.GetData()[0])) && CheckRequirements(RepairData, true))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140ba33e0

// @f4 0x140ba34c0
namespace f4m_140ba34c0 {
// FUN_140ba34c0: calls virtual function 140 of the object held at +0x2F8.
// src: reasoned (name unknown)
class Inner_140ba34c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();  // 460
};

struct Object_140ba34c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    Inner_140ba34c0* inner;  // 2F8

    void FUN_140ba34c0();
};

void Object_140ba34c0::FUN_140ba34c0()
{
    inner->Unk8C();
}
}   // namespace f4m_140ba34c0

// @f4 0x140ba34e0
namespace f4m_140ba34e0 {
// src: PC_PDB_2019 0x140ba34e0

class BGSKeyword;
class TBO_InstanceData;

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm {
public:
    char pad08[0x1A];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {};

class TESObjectARMO : public TESBoundObject {
public:
    char pad1b[0x210 - 0x1B];
    BGSKeywordForm KeywordForm;
};

enum { ARMO_ID = 0x1D };

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;
};

namespace InventoryUserUIUtils {
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackID);
}
// PowerArmor::GetFrameKeyword
extern BGSKeyword* FUN_1401e2a10();

class PowerArmorModMenu {
public:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
};

bool PowerArmorModMenu::GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    bool bValid = InventoryUserUIUtils::IsValidItem(arItem, auiStackID);
    if (bValid) {
        TESBoundObject* pObject = arItem.pObject;
        bValid = pObject && pObject->cFormType == ARMO_ID
            && static_cast<TESObjectARMO*>(pObject)->KeywordForm.HasKeyword(FUN_1401e2a10(), arItem.GetInstanceData(auiStackID));
    }
    return bValid;
}
}   // namespace f4m_140ba34e0

// @f4 0x140ba3580
namespace f4m_140ba3580 {
struct Arg;
struct Result;
Result* FUN_14204beb0(Arg* arg);
void FUN_141b41fe0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140ba3580(Arg* arg)
{
    FUN_141b41fe0(FUN_14204beb0(arg));
}
}   // namespace f4m_140ba3580

// @f4 0x140ba35a0
namespace f4m_140ba35a0 {
class PowerArmorModMenu;

bool FUN_140ba35a0(const PowerArmorModMenu*)
{
    return true;
}
}   // namespace f4m_140ba35a0

// @f4 0x140ba36c0
namespace f4m_140ba36c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
};


void FUN_140ba36c0(Object* apArg1)
{
    apArg1->vf40();
}
}   // namespace f4m_140ba36c0

// @f4 0x140ba36d0
namespace f4m_140ba36d0 {
class TESForm;
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(this->data);
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(this->data) + size;
        }
        return iterator(item);
    }
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};
// Lists of forms with a count or a value.  src: PC_PDB_2019 (namespace name)
namespace BGSTypedFormValuePair {
    // The count or value of one form.  src: PC_PDB_2019 (union name)
    union SharedVal {
        unsigned int i;
        float f;
    };
    // src: PC_PDB_2019 (bound name)
    void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& list);
}
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemList;

// A recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (the created object at +60)
class BGSConstructibleObject {
public:
    // src: PC_PDB_2019 (bound name)
    void CalcRequiredItemListForTier(RequiredItemList*& list, unsigned int tier) const;

    uint8_t pad00[0x60];
    TESForm* createdObject;   // +60
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> recipes;   // +DD0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    TESForm* object;
    void* stackData;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : DAT_145a66bb0;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x368];
};

// The base of the workbench menus.  src: PC_PDB_2019 (class name)
class WorkbenchMenuBase : public IMenu {
public:
    // One modification the menu offers.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ModChoiceData {
        const void* mod;                         // +00
        BGSConstructibleObject* recipe;          // +08
        RequiredItemList* requiredItems;         // +10
        uint8_t pad18[0x20];
    };
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    int GetSelectedIndex() const;

public:
    InventoryUserUIInterface InvInterface;   // +370  src: PC_PDB_2019 (field names)
    uint8_t pad3F0[0x420];
};

// The menu that modifies a suit of power armor.  src: PC_PDB_2019 (class name)
class PowerArmorModMenu : public ExamineMenu {
    friend struct FindRepairRecipe;

protected:
    // src: PC_PDB_2019 (bound name)
    virtual void OnSwitchBaseItem();

    ModChoiceData RepairData;               // +810  src: PC_PDB_2019 (field names)
    bool bQueuedPreviewedPieceAttach;       // +848
};

// Finds the recipe that makes the selected item.  src: reasoned (an inlined functor)
struct FindRepairRecipe {
    __forceinline bool operator()(BGSConstructibleObject* recipe) const
    {
        if (recipe->createdObject == item->object) {
            menu->RepairData.recipe = recipe;
            recipe->CalcRequiredItemListForTier(menu->RepairData.requiredItems, 0);
            return false;
        }
        return true;
    }
    PowerArmorModMenu* menu;
    const BGSInventoryItem* item;
};

// A new item is selected: finds the recipe that makes it, and the items its repair needs.
// src: PC_PDB_2019 0x140ba36d0
void PowerArmorModMenu::OnSwitchBaseItem()
{
    BGSTypedFormValuePair::Clear(RepairData.requiredItems);
    RepairData.recipe = 0;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).handle);
    if (item) {
        FindRepairRecipe find = { this, item };
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& recipes = DAT_1458cf080->recipes;
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>::iterator it = recipes.begin();
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>::iterator end = recipes.end();
        for (; it != end; ++it) {
            if (*it && !find(*it)) {
                break;
            }
        }
    }
}
}   // namespace f4m_140ba36d0

// @f4 0x140ba37c0
namespace f4m_140ba37c0 {
namespace Scaleform {
namespace GFx {

// src: Scaleform GFx SDK, value layout and type constants
class Value {
public:
    enum {
        UIntType = 4,
        DisplayObjectType = 10,
        ManagedBitShift = 6,
        TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        bool FUN_1420d05e0(void* object, const char* name, const Value* value, bool displayObject) throw();
        void FUN_1420b9c80(Value* value, void* object) throw();
    };

    explicit Value(unsigned int number) throw() : interface(0), type(UIntType) {
        data.integer = number;
    }

    ~Value() throw() {
        if (IsManagedValue()) {
            interface->FUN_1420b9c80(this, data.object);
        }
    }

    bool IsManagedValue() const throw() {
        return (type >> ManagedBitShift) & 1;
    }

    bool IsDisplayObject() const throw() {
        return (type & TypeMask) == DisplayObjectType;
    }

    bool SetMember(const char* name, const Value& value) throw() {
        return interface->FUN_1420d05e0(data.object, name, &value, IsDisplayObject());
    }

    ObjectInterface* interface;
    unsigned int type;
    union {
        unsigned int integer;
        void* object;
    } data;
};

}
}

struct SelectionKey {
    unsigned int id;
};

struct SelectionContext;

class PowerArmorModMenu {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual unsigned int GetSelectionValue(SelectionContext* context);
};

void FUN_140b1f9b0(PowerArmorModMenu* menu, const SelectionKey* key) throw();
extern const char DAT_142d1a3b0[];

void FUN_140ba37c0(PowerArmorModMenu* menu, const SelectionKey* key, SelectionContext* context,
    Scaleform::GFx::Value* display) {
    const SelectionKey selected = *key;
    FUN_140b1f9b0(menu, &selected);
    Scaleform::GFx::Value value(menu->GetSelectionValue(context));
    display->SetMember(DAT_142d1a3b0, value);
}
}   // namespace f4m_140ba37c0

// @f4 0x140ba3870
namespace f4m_140ba3870 {
class ProcessLists;

// src: RTTI (.?AVPowerArmorModMenu@@, a workbench menu); fields from this function; slot 40 is called with +0x548 set
class PowerArmorModMenuUpdateView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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

    uint8_t unk008[0x2f0];
    void* furniture;       // 2F8 (the power armor reference)
    uint8_t unk300[0x248];
    void* pending;         // 548 (the pending change)
    uint8_t unk550[0x2f8];
    bool dirty;            // 848
};

extern ProcessLists* DAT_145ac64f0;   // the process lists (modding-community name)
void FUN_1401e8650();                 // ends the current inventory batch
void FUN_1401e82a0(bool flag);        // refreshes the inventory
void FUN_1403fc730(void* reference);  // updates the reference's 3D
void FUN_140d5e930(ProcessLists* lists, void* reference, bool flag, void* change, bool a, bool b);  // queues the update

// src: RTTI (slot 5 of PowerArmorModMenu's vtable); the function's name is not known. When the menu is dirty,
// refreshes the inventory and the power armor's 3D, applies a pending change through slot 40, queues the update
// and clears the flag.
void FUN_140ba3870(PowerArmorModMenuUpdateView* menu)
{
    if (menu->dirty) {
        FUN_1401e8650();
        FUN_1401e82a0(true);
        FUN_1403fc730(menu->furniture);
        if (menu->pending) {
            menu->v40();
        }
        FUN_140d5e930(DAT_145ac64f0, menu->furniture, true, &menu->pending, false, false);
        menu->dirty = false;
    }
}
}   // namespace f4m_140ba3870

// @f4 0x140ba3900
namespace f4m_140ba3900 {
char* FUN_140bec310();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140ba3900(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x2F0));
    if (value1 != 0) {
        return (arg0 + 0x810);
    }
    return FUN_140bec310();
}
}   // namespace f4m_140ba3900

// @f4 0x140ba3a80
namespace f4m_140ba3a80 {
// Placeholders stand for addresses the shared symbol map does not name.
extern "C" {
void* FUN_1401a3650(void* table, const void* entry);
void* FUN_1401a6e50(void* strings, uint16_t code);
bool FUN_14008b270(void* entry);
void FUN_140ae1e90(void* messageBox, int kind, bool confirm, bool enabled);
}

extern void* DAT_1458d4980;
extern void* DAT_143732368;

// One 32-byte entry of the menu's option list.
struct ModEntry
{
    uint64_t ident;
    uint32_t flags;          // bit 31: the name code lives in this entry
    uint32_t reserved;
    union {
        const uint16_t* externalCode;
        uint64_t inlineCode;
    } name;
};

extern ModEntry DAT_145a66bb0;

struct PowerArmorModMenu
{
    void (**vtable)(PowerArmorModMenu* self);   // entry 27 is the selection handler
    char padding[0x2f0 - sizeof(void*)];
    uint8_t selectionApplied;
    char gap[0x3d0 - 0x2f1];
    ModEntry* entries;
    char gap2[8];
    uint32_t entryCount;
    char tail[4];
    uint8_t useDefaultEntry;

    int FUN_140b1b280();
    void onModSelected();
};

// src: RTTI (PowerArmorModMenu, virtual slot 58)
void PowerArmorModMenu::onModSelected()
{
    const ModEntry* entry;
    int index = FUN_140b1b280();
    if (!useDefaultEntry && index >= 0 && static_cast<uint32_t>(index) < entryCount)
        entry = reinterpret_cast<const ModEntry*>(
            reinterpret_cast<uintptr_t>(entries) + (static_cast<uint64_t>(static_cast<uint32_t>(index)) << 5));
    else
        entry = &DAT_145a66bb0;

    void* strings = FUN_1401a3650(DAT_1458d4980, entry);
    if (strings)
    {
        const uint16_t* code;
        if (entry->flags & 0x80000000u)
            code = reinterpret_cast<const uint16_t*>(&entry->name.inlineCode);
        else
            code = entry->name.externalCode;
        void* found = FUN_1401a6e50(strings, *code);
        if (FUN_14008b270(found))
        {
            selectionApplied = 1;
            vtable[27](this);
            return;
        }
        FUN_140ae1e90(DAT_143732368, 0, true, true);
    }
}
}   // namespace f4m_140ba3a80

// @f4 0x140ba3c30
namespace f4m_140ba3c30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

__forceinline void* HeapAllocate(unsigned __int64 aSize) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
}

class TESForm;
class ExamineMenu;
class BGSInventoryItem;
class BGSInventoryInterface;
class ExtraDataList;

template<class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

class BGSTypedFormValuePair {
public:
    union SharedVal {
        unsigned int i;
        float f;
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const throw() { return !size ? 0 : static_cast<const T*>(data); }
    const T* end() const throw() { return !size ? 0 : static_cast<const T*>(data) + size; }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class ExamineConfirmMenu {
public:
    struct InitData {
        char pad[0x58];
        static void* operator new(size_t aSize) throw() { return HeapAllocate(aSize); }
    };
    struct InitDataRepairFailure : InitData {
        InitDataRepairFailure(const RequiredItemArray& arRequiredItems) throw();
    };
    class ICallback {
    public:
        const void* vtable;
    };
};

extern const void* DAT_142d24488[];

struct InventoryUserUIInterfaceEntry {
    unsigned int invHandle;
    unsigned int pad04;
    unsigned int stackCapacityAndLocal;
    unsigned int pad0c;
    union {
        unsigned short* heapStackIndex;
        unsigned short localStackIndex[4];
    };
    unsigned int stackCount;
    const unsigned short* QStackIndex() const throw() {
        return (stackCapacityAndLocal & 0x80000000) ? localStackIndex : heapStackIndex;
    }
};

extern InventoryUserUIInterfaceEntry DAT_145a66bb0;
extern BGSInventoryInterface* DAT_1458d4980;
extern const char* DAT_143732368;

extern int FUN_140b1b280(const ExamineMenu* self) throw();
extern const BGSInventoryItem* FUN_1401a3650(const BGSInventoryInterface* self, const unsigned int& arHandleID) throw();
extern const ExtraDataList* FUN_1401a6e50(const BGSInventoryItem* self, unsigned int auiIndex) throw();
extern bool FUN_14008b270(const ExtraDataList* self) throw();
extern void FUN_140ae1e90(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning) throw();
extern void FUN_140b215a0(ExamineMenu* self, ExamineConfirmMenu::InitData* apData, ExamineConfirmMenu::ICallback* apCallback) throw();

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        char pad0[0x10];
        const RequiredItemArray* pRequiredItems;
        char pad18[0x20];
    };
    virtual ~WorkbenchMenuBase();
protected:
    virtual void ShowBuildFailureMessage();
};

class ExamineMenu : public WorkbenchMenuBase {
public:
    char pad008[0x2e8];
    bool bShowingBuildFailure;
    char pad2f1[0xdf];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> invInterfaceEntries;
    bool bInvalidSelection;
    char pad3e9[0x427];
};

class PowerArmorModMenu;

struct RepairFailureCallback : ExamineConfirmMenu::ICallback {
    PowerArmorModMenu* pMenu;
    __forceinline RepairFailureCallback(PowerArmorModMenu* apMenu) throw() : pMenu(apMenu) { vtable = DAT_142d24488; }
    static void* operator new(size_t aSize) throw() { return HeapAllocate(aSize); }
};

struct RepairFailureLambda {
    ExamineConfirmMenu::InitData** ppinitData;
    PowerArmorModMenu* pMenu;
};
extern int FUN_140ba4cf0(const RepairFailureLambda* self, TESForm* apForm, BGSTypedFormValuePair::SharedVal aValue) throw();

class PowerArmorModMenu : public ExamineMenu {
public:
    WorkbenchMenuBase::ModChoiceData RepairData;
    bool bQueuedPreviewedPieceAttach;
protected:
    virtual void ShowBuildFailureMessage();
};

// src: PC_PDB_2019 0x140ba3c30
void PowerArmorModMenu::ShowBuildFailureMessage()
{
    if (bShowingBuildFailure) {
        int index = FUN_140b1b280(this);
        const InventoryUserUIInterfaceEntry& entry =
            (!bInvalidSelection && index >= 0 && (unsigned)index < invInterfaceEntries.size)
                ? static_cast<InventoryUserUIInterfaceEntry*>(invInterfaceEntries.data)[(unsigned)index]
                : DAT_145a66bb0;
        const BGSInventoryItem* item = FUN_1401a3650(DAT_1458d4980, entry.invHandle);
        if (item) {
            if (!FUN_14008b270(FUN_1401a6e50(item, entry.QStackIndex()[0]))) {
                FUN_140ae1e90(DAT_143732368, 0, true, true);
            } else {
                ExamineConfirmMenu::InitData* pinitData = new ExamineConfirmMenu::InitDataRepairFailure(*RepairData.pRequiredItems);
                RepairFailureLambda lambda = { &pinitData, this };
                if (const RequiredItemArray* pItems = RepairData.pRequiredItems) {
                    for (const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = pItems->begin(), *last = pItems->end(); it != last; ++it) {
                        if (!FUN_140ba4cf0(&lambda, it->first, it->second))
                            break;
                    }
                }
                FUN_140b215a0(this, pinitData, new RepairFailureCallback(this));
            }
            bShowingBuildFailure = false;
        }
    } else {
        WorkbenchMenuBase::ShowBuildFailureMessage();
    }
}
}   // namespace f4m_140ba3c30

// @f4 0x140ba3e20
namespace f4m_140ba3e20 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
public:
    void Deallocate(void* apMem, bool abAligned) throw();

    static MemoryManager& GetSingleton() throw() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
};

class DynamicMemoryManagementPol {};

template <class CharT, int Size, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pString(0), usSize(0), usMaxSize(0) {}
    ~BSStringT() throw() {
        CharT* str = pString;
        if (str) {
            MemoryManager::GetSingleton().Deallocate(str, false);
        }
    }
    CharT* pString;
    uint16_t usSize;
    uint16_t usMaxSize;
};

class TESForm;

class TESDescription {
public:
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>& arOut, const TESForm* apForm) const throw();
};

namespace BGSMod {
    namespace Attachment {
        class Mod {
        public:
            uint8_t pad[0x30];
            TESDescription kDescription;
        };
    }
}

class ExtraDataList {
public:
    BGSMod::Attachment::Mod* GetLegendaryMod() const throw();
};

class BGSInventoryItem {
public:
    const char* GetDisplayFullName(unsigned int auiStackID) const throw();
    const ExtraDataList* GetExtraDataAt(unsigned int auiStackID) const throw();
};

namespace Scaleform {
    namespace GFx {
        class Value {
        public:
            enum ValueType {
                VT_Undefined = 0,
                VT_String = 6,
                VT_DisplayObject = 10,
                VT_ManagedBit = 0x40,
                VT_TypeMask = 0x8F
            };

            class ObjectInterface {
            public:
                void ObjectRelease(Value* pval, void* pdata) throw();
                bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj) throw();
            };

            Value(const char* pstr) throw() : pObjectInterface(0), Type(VT_String) {
                mValue.pString = pstr;
            }

            ~Value() throw() {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                }
            }

            bool IsManagedValue() const throw() {
                return managed != 0;
            }

            bool SetMember(const char* name, const Value& val) throw() {
                return pObjectInterface->SetMember(
                    mValue.pData,
                    name,
                    val,
                    (Type & VT_TypeMask) == VT_DisplayObject);
            }

            ObjectInterface* pObjectInterface;
            union {
                uint32_t Type;
                struct {
                    uint32_t typeLow : 6;
                    uint32_t managed : 1;
                };
            };
            union {
                void* pData;
                const char* pString;
            } mValue;
        };
    }
}

namespace UIUtils {
    void SetText(Scaleform::GFx::Value& arValue, const char* apText, bool abHTML, bool abSetFromCode) throw();
}

class ExamineMenu {
protected:
    BGSInventoryItem* GetModdedInventoryItem() throw();

public:
    virtual ~ExamineMenu();
    uint8_t pad0[0x18];
    Scaleform::GFx::Value MenuObj;
    uint8_t pad1[0x470];
    Scaleform::GFx::Value ItemName_tf;
};

class PowerArmorModMenu : public ExamineMenu {
protected:
    virtual void ShowCurrent3D();
};

// src: PC_PDB_2019 0x140ba3e20
void PowerArmorModMenu::ShowCurrent3D() {
    const char* itemName = GetModdedInventoryItem() ? GetModdedInventoryItem()->GetDisplayFullName(0) : "";
    UIUtils::SetText(ItemName_tf, itemName, true, true);

    BSStringT<char, -1, DynamicMemoryManagementPol> description;
    BGSInventoryItem* item = GetModdedInventoryItem();
    if (item) {
        const ExtraDataList* extra = item->GetExtraDataAt(0);
        BGSMod::Attachment::Mod* legendaryMod = extra->GetLegendaryMod();
        if (legendaryMod) {
            legendaryMod->kDescription.GetDescription(description, 0);
        }
        MenuObj.SetMember("legendaryItemDescription", Scaleform::GFx::Value(description.pString ? description.pString : ""));
    }
}
}   // namespace f4m_140ba3e20

// @f4 0x140ba3f70
namespace f4m_140ba3f70 {
struct PowerArmorModEntry_140ba3f70 {
    char unknown[0x20];
};

struct PowerArmorModEntries_140ba3f70 {
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;
};

extern const PowerArmorModEntry_140ba3f70 DAT_145a66bb0;

struct PowerArmorModMenu {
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
    virtual int SelectMod(const PowerArmorModEntry_140ba3f70& entry);

    char unknown[0x3c8];
    PowerArmorModEntries_140ba3f70 mods;
    bool useDefault;

    void FUN_140ba3f70();
};

int FUN_140b1b280(PowerArmorModMenu* menu);
void FUN_140ba4650(PowerArmorModMenu* menu);
void FUN_140ba4160(PowerArmorModMenu* menu);

void PowerArmorModMenu::FUN_140ba3f70()
{
    const int selectedIndex = FUN_140b1b280(this);
    const PowerArmorModEntry_140ba3f70* entry;
    if (!useDefault && selectedIndex >= 0 && static_cast<unsigned>(selectedIndex) < mods.elements.size) {
        entry = static_cast<const PowerArmorModEntry_140ba3f70*>(mods.storage.data) + static_cast<unsigned>(selectedIndex);
    } else {
        entry = &DAT_145a66bb0;
    }
    if (SelectMod(*entry) == 1) {
        FUN_140ba4650(this);
    } else {
        FUN_140ba4160(this);
    }
}
}   // namespace f4m_140ba3f70

// @f4 0x140ba3fe0
namespace f4m_140ba3fe0 {
class Menu_140ba3fe0
{
public:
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
    virtual void* Get();
    virtual void Apply(void* a, void* b);

    void FUN_140ba3fe0();
    void FUN_140b203e0();

    char pad08[0x440 - 0x8];
    void* field440;         // 0x440
    char pad448[0x450 - 0x448];
    uint32_t field450;      // 0x450
    char pad454[0x508 - 0x454];
    char sub508[8];         // 0x508
};

void Menu_140ba3fe0::FUN_140ba3fe0()
{
    if (field440)
        field450 = 0;
    Apply(Get(), sub508);
    FUN_140b203e0();
}
}   // namespace f4m_140ba3fe0
