// src/f4staging/f4blk_140c00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c0b610
namespace f4m_140c0b610 {
enum ENUM_FORM_ID : uint8_t {
    kArmorForm = 0x1d,
    kBookForm = 0x1e,
    kIngredientForm = 0x21,
    kMiscForm = 0x23,
    kWeaponForm = 0x2b,
    kAmmoForm = 0x2c,
    kAlchemyForm = 0x30,
    kNoteForm = 0x32,
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESObjectMISC;

class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return formType; }
    const TESObjectMISC* AsMisc() const;
    bool IsLooseMod() const {
        return formType == kMiscForm && (static_cast<uint8_t>(formFlags >> kLooseModBit) & 1) != 0;
    }

private:
    enum { kLooseModBit = 7 };
    TESFileContainer sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};

namespace BGSTypedFormValuePair { union SharedVal { uint32_t count; float value; }; }
template <class First, class Second> struct BSTTuple { First first; Second second; };
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESObjectMISC : public TESBoundObject {
public:
    bool HasComponents() const { return components && components->size != 0; }

private:
    unsigned char itemData[0x138];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* components;
};

inline const TESObjectMISC* TESForm::AsMisc() const {
    return GetFormType() == kMiscForm ? static_cast<const TESObjectMISC*>(this) : nullptr;
}

class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    char GetQuickkeyIndex() const;
    enum { kNoQuickkey = -2 };
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        BSTSmartPointer<Stack> nextStack;
        BSTSmartPointer<ExtraDataList> extra;
    };

    TESBoundObject* object;
    BSTSmartPointer<Stack> stackData;
};

namespace PipboyInventoryUtils {
enum InventoryFilter {
    kFavorite = 1 << 0,
    kWeapon = 1 << 1,
    kArmor = 1 << 2,
    kAid = 1 << 3,
    kBook = 1 << 7,
    kMisc = 1 << 9,
    kJunk = 1 << 10,
    kMod = 1 << 11,
    kAmmo = 1 << 12,
    kNote = 1 << 13,
};

// src: PC_PDB_2019 0x140c0b610
int GetFilterFlag(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack) {
    int filter;
    const TESBoundObject* object = item->object;
    switch (object->GetFormType()) {
    case kWeaponForm:
        filter = kWeapon;
        break;
    case kAmmoForm:
        filter = kAmmo;
        break;
    case kArmorForm:
        filter = kArmor;
        break;
    case kIngredientForm:
    case kAlchemyForm:
        filter = kAid;
        break;
    case kNoteForm:
        filter = kMisc | kNote;
        break;
    case kMiscForm: {
        const TESObjectMISC* misc = object->AsMisc();
        if (misc->IsLooseMod())
            filter = kMod;
        else if ((!stack || !stack->extra->HasQuestObjectAlias()) && misc->HasComponents())
            filter = kJunk;
        else
            filter = kMisc;
        break;
    }
    case kBookForm:
        filter = kMisc | kBook;
        break;
    default:
        filter = kMisc;
        break;
    }

    if (stack && stack->extra->GetQuickkeyIndex() != ExtraDataList::kNoQuickkey)
        filter |= kFavorite;
    return filter;
}
}
}   // namespace f4m_140c0b610

// @f4 0x140c0b7d0
namespace f4m_140c0b7d0 {
extern const unsigned char DAT_142d2a6f8[];
extern const unsigned char DAT_142d2a720[];
extern const unsigned char DAT_142d2a738[];
extern const unsigned char DAT_142d2a750[];
extern const unsigned char DAT_142d2a768[];
extern const unsigned char DAT_142d2a780[];
extern const unsigned char DAT_142d2a798[];
extern const unsigned char DAT_142d2a7b0[];
extern const unsigned char DAT_142d2a7c8[];
extern const unsigned char DAT_142d2a7e0[];
extern const unsigned char DAT_142d2a7f8[];
extern unsigned char DAT_1437845f8[];
extern unsigned char DAT_143784600[];
extern unsigned char DAT_143784604[];

void FUN_140c05010(void* self, void* throttleManager, void* inventoryObject);
void FUN_141b10d00(void* self);
void FUN_141b10fd0(void* self);

namespace {
struct PipboyThrottleManager; // src: PDB 1.10.155
struct PipboyObject;          // src: PDB 1.10.155

#pragma pack(push, 1)
struct C0B7D0_Base
{
    C0B7D0_Base(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject)
    {
        FUN_140c05010(this, &arThrottleManager, &arInventoryObject);
        *(void**)((char*)this + 0xe8) = &arInventoryObject;
    }
};

struct C0B7D0_Scatter
{
    unsigned char head[0x0c];
    __int64 sizeAndFree;
    int lastFree;
    const void* terminator;
    unsigned char gap[8];
    void* table;

    C0B7D0_Scatter(const void* term)
        : sizeAndFree(0), lastFree(0), terminator(term), table(nullptr)
    {
    }
};

struct C0B7D0_Sorted
{
    unsigned char allocator[0x10];
    unsigned char base[8];
    C0B7D0_Sorted()
    {
        FUN_141b10fd0(allocator);
        FUN_141b10d00(base);
    }
};

struct C0B7D0_Data : C0B7D0_Base // src: PDB 1.10.155
{
    const void* dataGroupVftable;             // 0x000
    unsigned char dataGroupFields[0x90];      // 0x008
    const void* inventoryListSinkVftable;     // 0x098
    const void* equipManagerSinkVftable;      // 0x0a0
    const void* actorValueSinkVftable;        // 0x0a8
    const void* perkEntrySinkVftable;         // 0x0b0
    const void* perkValueSinkVftable;         // 0x0b8
    const void* favoriteSinkVftable;          // 0x0c0
    const void* holotapeSinkVftable;          // 0x0c8
    const void* inventoryItemSinkVftable;     // 0x0d0
    const void* componentFavoriteSinkVftable; // 0x0d8
    const void* difficultySinkVftable;        // 0x0e0
    unsigned char inventoryObjectSlot[8];     // 0x0e8
    C0B7D0_Scatter itemEntries;        // 0x0f0
    C0B7D0_Scatter invComponents;      // 0x120
    C0B7D0_Sorted sortedItems;         // 0x150
    C0B7D0_Scatter queuedCategories;   // 0x168

    C0B7D0_Data(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject);
};
#pragma pack(pop)

C0B7D0_Data::C0B7D0_Data(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject) // src: PC_PDB_2019 0x140c0b7d0
    : C0B7D0_Base(arThrottleManager, arInventoryObject)
    , dataGroupVftable(DAT_142d2a6f8)
    , inventoryListSinkVftable(DAT_142d2a720)
    , equipManagerSinkVftable(DAT_142d2a738)
    , actorValueSinkVftable(DAT_142d2a750)
    , perkEntrySinkVftable(DAT_142d2a768)
    , perkValueSinkVftable(DAT_142d2a780)
    , favoriteSinkVftable(DAT_142d2a798)
    , holotapeSinkVftable(DAT_142d2a7b0)
    , inventoryItemSinkVftable(DAT_142d2a7c8)
    , componentFavoriteSinkVftable(DAT_142d2a7e0)
    , difficultySinkVftable(DAT_142d2a7f8)
    , itemEntries(DAT_143784600)
    , invComponents(DAT_143784604)
    , sortedItems()
    , queuedCategories(DAT_1437845f8)
{
}

} // namespace
}   // namespace f4m_140c0b7d0

// @f4 0x140c0bf80
namespace f4m_140c0bf80 {
void FUN_140c11880(char*);
void FUN_140c31460(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c0bf80(char* arg0)
{
    FUN_140c11880(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0xE8));
    FUN_140c31460(value2);
}
}   // namespace f4m_140c0bf80

// @f4 0x140c0bfb0
namespace f4m_140c0bfb0 {
// src: RTTI (PipboyInventoryData, slot 3). Removes the inventory data from the
// event sources it was registered with.

struct EventSink
{
    void* vtbl;
};

struct PipboyInventoryData
{
    void*         vtbl;
    uint64_t      unk08[18];
    EventSink     sink98;        // +0x98
    EventSink     sinkA0;        // +0xA0
    EventSink     sinkA8;        // +0xA8
    EventSink     sinkB0;        // +0xB0
    EventSink     sinkB8;        // +0xB8
    EventSink     sinkC0;        // +0xC0
    EventSink     sinkC8;        // +0xC8
    EventSink     sinkD0;        // +0xD0
    EventSink     sinkD8;        // +0xD8
    EventSink     sinkE0;        // +0xE0
    void*         object;        // +0xE8
};

struct InventorySources
{
    uint8_t pad00[0x60];
    uint8_t source60[0x168];     // +0x60
    uint8_t source1C8[0x58];     // +0x1C8
    uint8_t source220[8];        // +0x220
};

extern InventorySources* DAT_145aa4388;
extern uint8_t* DAT_1459d75c8;
extern uint8_t* DAT_1458d4980;
extern uint8_t* DAT_145a5fc90;

void FUN_140c1d400(void* source, EventSink* sink);
void FUN_140c1d5a0(void* source, EventSink* sink);
void FUN_140c1cd80(void* source, EventSink* sink);
void FUN_1403fb3f0(InventorySources* source, EventSink* sink);
void FUN_140c1d0c0(void* source, EventSink* sink);
void FUN_140c1d260(void* source, EventSink* sink);
void FUN_140e96100(EventSink* sink);
void FUN_1401a8a30(EventSink* sink);
void FUN_140e96850(EventSink* sink);
void FUN_140c1cf20(void* source, EventSink* sink);

void FUN_140c0bfb0(PipboyInventoryData* data)
{
    if (DAT_145aa4388)
    {
        FUN_140c1d400(DAT_145aa4388->source220, data ? &data->sinkB0 : 0);
        FUN_140c1d5a0(DAT_145aa4388->source1C8, data ? &data->sinkB8 : 0);
        FUN_140c1cd80(DAT_145aa4388->source60, data ? &data->sinkA8 : 0);
        FUN_1403fb3f0(DAT_145aa4388, data ? &data->sink98 : 0);
    }
    FUN_140c1d0c0(DAT_1459d75c8 + 8, data ? &data->sinkA0 : 0);
    FUN_140c1d260(DAT_1458d4980 + 0x60, data ? &data->sinkC0 : 0);
    FUN_140e96100(data ? &data->sinkC8 : 0);
    FUN_1401a8a30(data ? &data->sinkD0 : 0);
    FUN_140e96850(data ? &data->sinkE0 : 0);
    if (DAT_145a5fc90)
        FUN_140c1cf20(DAT_145a5fc90 + 0x38, data ? &data->sinkD8 : 0);
}
}   // namespace f4m_140c0bfb0
