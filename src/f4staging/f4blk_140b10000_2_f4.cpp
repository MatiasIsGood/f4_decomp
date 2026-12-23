// src/f4staging/f4blk_140b10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b121b0
namespace f4m_140b121b0 {
// src: symbol map
class BSString;
// src: RTTI
class TESForm;
struct MenuValue_140b121b0;

void FUN_1420b9c80(void* objectInterface, MenuValue_140b121b0* value, uint64_t data);
void FUN_1420d05e0(void* objectInterface, uint64_t data, const char* name, const MenuValue_140b121b0* value, bool isDisplayObject);
void FUN_1420c2970(void* objectInterface, uint64_t data, const MenuValue_140b121b0* value);

// A Scaleform value: its object interface, type tag and payload.
struct MenuValue_140b121b0
{
    void* objectInterface;           // 0x00
    uint32_t type;                   // 0x08
    union
    {
        uint64_t raw;
        bool boolean;
        const char* string;
    };                               // 0x10
    uint64_t unk18;

    MenuValue_140b121b0() : objectInterface(0), type(0) {}
    explicit MenuValue_140b121b0(bool value) : objectInterface(0), type(2) { boolean = value; }
    explicit MenuValue_140b121b0(const char* value) : objectInterface(0), type(6) { string = value; }
    ~MenuValue_140b121b0()
    {
        if (IsManaged())
        {
            FUN_1420b9c80(objectInterface, this, raw);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }

    void SetBoolean(bool value)
    {
        if (IsManaged())
        {
            FUN_1420b9c80(objectInterface, this, raw);
            objectInterface = 0;
        }
        type = 2;
        boolean = value;
    }

    void SetMember(const char* name, const MenuValue_140b121b0& value)
    {
        FUN_1420d05e0(objectInterface, raw, name, &value, IsDisplayObject());
    }

    void PushBack(const MenuValue_140b121b0& value)
    {
        FUN_1420c2970(objectInterface, raw, &value);
    }
};


struct OwnedObject;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(uint64_t* manager, int* state);
void FUN_141b0f2e0(uint64_t* manager, OwnedObject* block, int aligned);

class StringBuffer_140b121b0
{
public:
    StringBuffer_140b121b0() : text(0), lengths(0) {}
    ~StringBuffer_140b121b0()
    {
        char* block = text;
        if (block)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(block), 0);
            text = 0;
        }
    }
    const char* c_str() const { return text ? text : ""; }

    char* text;                      // 0x00
    uint32_t lengths;                // 0x08
};

// src: RTTI TESBoundObject
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI TESDescription
class TESDescription
{
public:
    void Get(BSString* text, TESForm* owner);
};

struct Conditions_140b121b0
{
    void* head;                      // 0x00
};

struct ItemInstance_140b121b0
{
    uint8_t unk00[0x58];
    Conditions_140b121b0 conditions; // 0x58
};

struct PerkEntry_140b121b0
{
    TESBoundObject* form;            // 0x00
    ItemInstance_140b121b0* instance;// 0x08
    void* requirement;               // 0x10
};

struct PerkMenu_140b121b0
{
    uint8_t unk00[0x40];
    void* view;                      // 0x40
    uint8_t unk48[0x250 - 0x48];
    uint8_t requirementContext[0x2e8 - 0x250]; // 0x250
    uint32_t selectedIndex;          // 0x2e8
};

struct AddPerkEntry_140b121b0
{
    PerkMenu_140b121b0* menu;        // 0x00
    MenuValue_140b121b0* list;       // 0x08
    TESBoundObject** selected;       // 0x10
    uint32_t* index;                 // 0x18
};

extern void* DAT_145aa4388;
extern void* DAT_145a5fc90;

void FUN_1420ff480(void* view, MenuValue_140b121b0* value, void* first, void* second, uint32_t count);
void FUN_1420ff050(void* view, MenuValue_140b121b0* value);
const char* FUN_1401599b0(TESBoundObject* form);
void FUN_1412c1230(void* view, MenuValue_140b121b0* value, const char* text);
bool FUN_1402e81e0(void* requirement, void* context, void* first, void* second);
bool FUN_14072af80(Conditions_140b121b0* conditions, void* subject, void* target);
bool FUN_141270670(void* manager, ItemInstance_140b121b0* instance);
void FUN_140b21660(PerkMenu_140b121b0* menu, PerkEntry_140b121b0* entry, MenuValue_140b121b0* value);

static inline bool ConditionsPass_140b121b0(ItemInstance_140b121b0* instance)
{
    return !instance->conditions.head || FUN_14072af80(&instance->conditions, DAT_145aa4388, DAT_145aa4388);
}

// Builds one perk's display object and appends it to the menu's list.
int FUN_140b121b0(AddPerkEntry_140b121b0* context, PerkEntry_140b121b0* entry)
{
    MenuValue_140b121b0 perk;
    FUN_1420ff480(context->menu->view, &perk, 0, 0, 0);

    MenuValue_140b121b0 text;
    void* view = context->menu->view;
    FUN_1412c1230(view, &text, FUN_1401599b0(entry->form));
    perk.SetMember("text", text);
    perk.SetMember("noScroll", MenuValue_140b121b0(true));

    TESDescription* source = dynamic_cast<TESDescription*>(entry->form);
    StringBuffer_140b121b0 description;
    if (source)
        source->Get((BSString*)&description, 0);
    perk.SetMember("description", MenuValue_140b121b0(description.c_str()));

    const bool hasRequired = FUN_1402e81e0(entry->requirement, context->menu->requirementContext, 0, 0)
        && ConditionsPass_140b121b0(entry->instance);
    perk.SetMember("hasRequired", MenuValue_140b121b0(hasRequired));

    MenuValue_140b121b0 tagged;
    tagged.SetBoolean(FUN_141270670(DAT_145a5fc90, entry->instance));
    perk.SetMember("modTaggedForSearch", tagged);

    MenuValue_140b121b0 perkData;
    FUN_1420ff050(context->menu->view, &perkData);
    FUN_140b21660(context->menu, entry, &perkData);
    perk.SetMember("perkData", perkData);

    context->list->PushBack(perk);
    if (entry->form == *context->selected)
        context->menu->selectedIndex = *context->index;
    ++*context->index;
    return 1;
}
}   // namespace f4m_140b121b0

// @f4 0x140b125d0
namespace f4m_140b125d0 {
// src: PC_PDB_2019 0x140b125d0 (<lambda_a56343be926347fb7db98628a45fd6f6>::operator(), Game/Interface/Menus/CookingMenu.cpp)
// Builds a Scaleform object {text, slotName, enabled} for one keyword entry and appends it to the captured array.

class BGSKeyword {
public:
    const char* GetDisplayName() const;
};

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_TypeMask = 0x8f
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        bool BValue;
        const char* pString;
        void* pData;
    } mValue;                            // 10
    unsigned __int64 DataAux;            // 18
};

// src: PC_PDB_2019 (Scaleform::GFx::Movie, the call used here)
class Movie
{
public:
    // Movie::CreateObject
    void FUN_1420ff480(Value* pvalue, const char* className = 0, const Value* pargs = 0, unsigned nargs = 0);
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (CookingMenu, the member used here)
class CookingMenu {
public:
    char unk00[0x40];
    Scaleform::GFx::Movie* uiMovie;   // 40
};

// src: PC_PDB_2019 (the member-name strings "text", "slotName" and "enabled" in .rdata)
extern const char DAT_142d1a378[];
extern const char DAT_142d1bd28[];
extern const char DAT_142c9e610[];

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The element visited: a keyword after its key.
struct CookingKeywordEntry {
    unsigned int uiKey;      // 00
    BGSKeyword* pKeyword;    // 08
};

// The lambda's captures: the menu and the array (by reference).
struct AddKeywordLambda140b125d0
{
    BSContainer::ForEachResult FUN_140b125d0(const CookingKeywordEntry& arEntry) const;

    CookingMenu* pMenu;                // 00
    Scaleform::GFx::Value* pArray;     // 08
};

BSContainer::ForEachResult AddKeywordLambda140b125d0::FUN_140b125d0(const CookingKeywordEntry& arEntry) const
{
    BGSKeyword* pKeyword = arEntry.pKeyword;
    Scaleform::GFx::Value tmpObj;
    pMenu->uiMovie->FUN_1420ff480(&tmpObj);
    tmpObj.SetMember(DAT_142d1a378, Scaleform::GFx::Value(pKeyword->GetDisplayName()));
    tmpObj.SetMember(DAT_142d1bd28, Scaleform::GFx::Value(pKeyword->GetDisplayName()));
    tmpObj.SetMember(DAT_142c9e610, Scaleform::GFx::Value(true));
    pArray->PushBack(tmpObj);
    return BSContainer::kContinue;
}
}   // namespace f4m_140b125d0
