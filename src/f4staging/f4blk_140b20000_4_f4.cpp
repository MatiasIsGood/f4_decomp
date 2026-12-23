// src/f4staging/f4blk_140b20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b24630
namespace f4m_140b24630 {
// src: symbol map
class BSString;
// src: RTTI
class TESForm;
struct MovieValue_140b24d80;
struct ModValue_140b24630;

void FUN_1420b9c80(void* objectInterface, MovieValue_140b24d80* value, const char* data);
void FUN_1420d05e0(void* objectInterface, void* data, const char* name, MovieValue_140b24d80* value, bool isDisplayObject);
void FUN_1420c2970(void* objectInterface, void* data, const ModValue_140b24630* value);

// A Scaleform value: its object interface, type tag and payload.
struct ModValue_140b24630
{
    void* objectInterface;           // 0x00
    uint32_t type;                   // 0x08
    union
    {
        void* raw;
        bool boolean;
        uint32_t number;
        const char* string;
    };                               // 0x10
    uint64_t field18;

    ModValue_140b24630() : objectInterface(0), type(0) {}
    explicit ModValue_140b24630(bool value) : objectInterface(0), type(2) { boolean = value; }
    explicit ModValue_140b24630(uint32_t value) : objectInterface(0), type(4) { number = value; }
    explicit ModValue_140b24630(const char* value) : objectInterface(0), type(6) { string = value; }
    ~ModValue_140b24630()
    {
        if (IsManaged())
        {
            FUN_1420b9c80(objectInterface, reinterpret_cast<MovieValue_140b24d80*>(this), string);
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
            FUN_1420b9c80(objectInterface, reinterpret_cast<MovieValue_140b24d80*>(this), string);
            objectInterface = 0;
        }
        type = 2;
        boolean = value;
    }

    void SetMember(const char* name, const ModValue_140b24630& value)
    {
        FUN_1420d05e0(objectInterface, raw, name,
                      reinterpret_cast<MovieValue_140b24d80*>(const_cast<ModValue_140b24630*>(&value)), IsDisplayObject());
    }

    void PushBack(const ModValue_140b24630& value)
    {
        FUN_1420c2970(objectInterface, raw, &value);
    }
};

struct OwnedObject;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(uint64_t* manager, int* state);
void FUN_141b0f2e0(uint64_t* manager, OwnedObject* block, int aligned);

// src: symbol map
class BSString
{
public:
    BSString() : text(0), lengths(0) {}
    ~BSString()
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

    char* text;                      // 0x00
    uint32_t lengths;                // 0x08
};

static inline const char* TextOrEmpty_140b24630(const BSString& s) { return s.text ? s.text : ""; }

// src: RTTI TESDescription
class TESDescription
{
public:
    void Get(BSString* text, TESForm* owner);
};

struct NamedPart_140b24630
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual const char* unk40();   // 0x40
    void* field08;
    uint64_t field10;
    uint64_t field18;
};

struct LooseMod_140b24630
{
    uint8_t field00[0x20];
    NamedPart_140b24630* NamePart() { return reinterpret_cast<NamedPart_140b24630*>(reinterpret_cast<uint8_t*>(this) + 0x20); }
    TESDescription* Description() { return reinterpret_cast<TESDescription*>(reinterpret_cast<uint8_t*>(this) + 0x30); }
    uint8_t* Requirements() { return reinterpret_cast<uint8_t*>(this) + 0xb0; }
    uint16_t AttachPoint() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xc0); }
};

struct InventoryForm_140b24630
{
    uint8_t field00[0x10];
    uint32_t flags;                  // 0x10
    uint8_t unk14[6];
    uint8_t formType;                // 0x1a
};

struct ExtraNode_140b24630
{
    uint8_t field00[0x10];
    ExtraNode_140b24630* next;       // 0x10
    void* data;                      // 0x18
};

struct InventoryEntry_140b24630
{
    InventoryForm_140b24630* form;   // 0x00
    ExtraNode_140b24630* extra;      // 0x08
};

struct AttachSlot_140b24630
{
    void* field00;
    void* point;                     // 0x08
};

struct ModMenu_140b24630
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void* unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void* unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual const char* unk200(uint32_t rank);
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual bool unk220(LooseMod_140b24630* mod, uint8_t rank);

    uint8_t* Base() { return reinterpret_cast<uint8_t*>(this); }
    void* View() { return *reinterpret_cast<void**>(Base() + 0x40); }
    uint8_t* KnownMods() { return Base() + 0x2d0; }
    AttachSlot_140b24630* Slots() { return *reinterpret_cast<AttachSlot_140b24630**>(Base() + 0x440); }
    uint32_t SlotIndex() { return *reinterpret_cast<uint32_t*>(Base() + 0x460); }
};

struct SelectContext_140b24630
{
    LooseMod_140b24630** mod;
    uint8_t* rank;
    uint32_t* index;
    void* field18;
    void* field20;
};

struct SelectResult_140b24630
{
    bool* found;
    SelectContext_140b24630* context;
};

struct SelectVisitor_140b24630
{
    SelectResult_140b24630* result;
};

struct AddLooseMod_140b24630
{
    ModMenu_140b24630* menu;         // 0x00
    ModValue_140b24630* list;        // 0x08
    void** selection;                // 0x10
    uint32_t* index;                 // 0x18
    void* field20;
    void* field28;
};

LooseMod_140b24630* FUN_140344dd0(InventoryForm_140b24630* form);
void* FUN_140569070(uint32_t kind, uint16_t attachPoint);
bool FUN_1402f1b70(LooseMod_140b24630* mod, void* instance, void* item);
int FUN_140b2a530(uint8_t* known, InventoryEntry_140b24630* entry, uint32_t start, AddLooseMod_140b24630** context);
void FUN_1420ff480(void* view, ModValue_140b24630* value, void* first, void* second, uint32_t count);
uint8_t* FUN_14006b2a0();
bool FUN_1402f6810(uint8_t* requirements, void* player);
uint32_t FUN_140089600(void* data);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1412c1230(void* view, ModValue_140b24630* value, const char* text);
void FUN_140b2c9c0(void*,void*);

static inline int FindKnownMod_140b24630(AddLooseMod_140b24630* context, InventoryEntry_140b24630* entry)
{
    uint8_t* known = context->menu->KnownMods();
    AddLooseMod_140b24630* self = context;
    return FUN_140b2a530(known, entry, 0, &self);
}



// Adds a loose weapon or armor mod from the inventory to the menu's list.
int FUN_140b24630(AddLooseMod_140b24630* context, InventoryEntry_140b24630* entry)
{
    InventoryForm_140b24630* form = entry->form;
    if (form && form->formType == 0x23 && (static_cast<uint8_t>(form->flags >> 7) & 1))
    {
        LooseMod_140b24630* mod = FUN_140344dd0(form);
        void* slotPoint = context->menu->Slots()[context->menu->SlotIndex()].point;
        if (FUN_140569070(2, mod->AttachPoint()) == slotPoint)
        {
            if (FUN_1402f1b70(mod, context->menu->unkf0(), context->menu->unk138()))
            {
                if (FindKnownMod_140b24630(context, entry) == -1)
                {
                    ModValue_140b24630 row;
                    ModValue_140b24630 nullMod;
                    FUN_1420ff480(context->menu->View(), &row, 0, 0, 0);
                    void* player = *reinterpret_cast<void**>(FUN_14006b2a0() + 0xb18);
                    nullMod.SetBoolean(FUN_1402f6810(mod->Requirements(), player));
                    row.SetMember("nullMod", nullMod);

                    uint32_t rank = 0;
                    ExtraNode_140b24630* node = entry->extra;
                    do
                    {
                        if (!node)
                            break;
                        rank = FUN_140089600(node->data);
                        node = node->next;
                    } while (!rank);

                    char name[260];
                    memset(name, 0, sizeof(name));
                    if (rank > 1 && !nullMod.boolean)
                    {
                        LooseMod_140b24630* named = mod;
                        const char* rankName = context->menu->unk200(rank);
                        FUN_1400431d0(name, sizeof(name), "%s %s", named->NamePart()->unk40(), rankName);
                    }
                    else
                    {
                        strcpy_s(name, sizeof(name), mod->NamePart()->unk40());
                    }

                    ModValue_140b24630 text;
                    FUN_1412c1230(context->menu->View(), &text, name);
                    row.SetMember("text", text);
                    row.SetMember("hasLooseMod", ModValue_140b24630(true));
                    row.SetMember("looseModRank", ModValue_140b24630(rank));
                    row.SetMember("rank", ModValue_140b24630(rank));

                    BSString description;
                    mod->Description()->Get(&description, 0);
                    row.SetMember("description", ModValue_140b24630(TextOrEmpty_140b24630(description)));
                    row.SetMember("hasRequired", ModValue_140b24630(true));

                    uint8_t rankByte = static_cast<uint8_t>(rank);
                    if (context->menu->unk220(mod, rankByte))
                        context->list->PushBack(row);

                    void* selection = *context->selection;
                    if (selection && *context->index == static_cast<uint32_t>(-1))
                    {
                        SelectContext_140b24630 selectContext = { &mod, &rankByte, context->index, context->field20, context->field28 };
                        bool found = false;
                        SelectResult_140b24630 result = { &found, &selectContext };
                        SelectVisitor_140b24630 visitor = { &result };
                        FUN_140b2c9c0(selection, (void*)&visitor);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b24630
