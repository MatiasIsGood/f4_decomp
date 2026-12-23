// src/f4staging/f4blk_140ba0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140baf800
namespace f4m_140baf800 {

// Builds a Scaleform object (slotName, enabled, filterFlag, text) for one
// equipment slot entry unless a visitor already handled it, and appends it
// to a Scaleform array.

struct GFxValue;
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }
};

void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420ff050(void* movie, GFxValue* out);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

struct TextBase_FUN_141b41e60
{
    void* data;

    ~TextBase_FUN_141b41e60();
};

struct EmptyText_FUN_141b41ca0 : TextBase_FUN_141b41e60
{
    EmptyText_FUN_141b41ca0();
};

struct SlotObject;

struct SlotObjectVtbl
{
    void*       unk000[58];
    const char* (*GetTypeName)(SlotObject* self);    // 1D0
};

struct SlotObject
{
    SlotObjectVtbl* vtbl;
};

struct SlotInfo
{
    uint8_t pad00[0x4c];
    uint8_t group;               // 4C
};

struct SlotOwner;

struct SlotOwnerVtbl
{
    void* unk000[38];
    void* (*GetSource)(SlotOwner* self);              // 130
};

struct SlotOwner
{
    SlotOwnerVtbl* vtbl;         // 000
    uint8_t        pad008[0x38];
    void*          movie;        // 040
    uint8_t        pad048[0x7b8];
    PipboyObject   slots;        // 800
};

struct SlotItem
{
    FixedText   key;             // 00
    SlotObject* object;          // 08
};

struct SlotContext
{
    SlotOwner* owner;            // 00
    GFxValue*  list;             // 08
};

struct SlotVisit
{
    SlotItem*    item;
    uint8_t*     group;
    SlotContext* ctx;
    GFxValue*    entry;
    GFxValue*    list;
    bool*        handled;
};

struct SlotVisitRef
{
    bool*      stop;
    SlotVisit* visit;
};

const char* FUN_140568f60(SlotObject* object);
void FUN_140bb3650(void* source, SlotVisitRef** visitor);
void FUN_140bae330(SlotObject* object, uint8_t group, EmptyText_FUN_141b41ca0* out, bool flag);
uint32_t FUN_141b42170(const TextBase_FUN_141b41e60* text);
const char* FUN_141b41fe0(const TextBase_FUN_141b41e60* text);
bool FUN_140baafc0(SlotOwner* owner, SlotObject* object, uint8_t group);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c50118[];

inline const char* DisplayName(SlotItem* item)
{
    const char* name = FUN_140568f60(item->object);
    return (name && *name) ? FUN_140568f60(item->object) : item->object->vtbl->GetTypeName(item->object);
}

int FUN_140baf800(SlotContext* ctx, SlotItem* item)
{
    GFxValue entry;
    FUN_1420ff480(ctx->owner->movie, &entry, 0, 0, 0);
    bool handled = false;
    GFxValue slotName(FUN_140568f60(item->object));
    entry.SetMember("slotName", slotName);
    entry.SetMember("enabled", true);
    uint8_t group;
    {
        PipboyObject* slots = &ctx->owner->slots;
        SlotInfo* info = 0;
        uint32_t hash;
        FUN_141b10830(&hash, item->key.data, 0);
        if (slots->entries) {
            MemberEntry* found = slots->FindEntry(item->key.data, hash);
            if (found)
                info = (SlotInfo*)found->value;
        }
        group = info ? info->group : 0;
    }
    void* source = ctx->owner->vtbl->GetSource(ctx->owner);
    if (source) {
        SlotVisit visit = { item, &group, ctx, &entry, ctx->list, &handled };
        bool stop = false;
        SlotVisitRef ref = { &stop, &visit };
        SlotVisitRef* visitor = &ref;
        FUN_140bb3650(source, &visitor);
    }
    if (!handled && FUN_140568f60(item->object)) {
        EmptyText_FUN_141b41ca0 text;
        FUN_140bae330(item->object, group, &text, true);
        char buffer[0x104];
        memset(buffer, 0, 0x104);
        FormatTextBuffer(buffer, 0x104, "%s%s%s", FUN_141b41fe0(&text), FUN_141b42170(&text) == 0 ? DAT_142c4bb83 : DAT_142c50118, DisplayName(item));
        entry.SetMember("filterFlag", FUN_140baafc0(ctx->owner, item->object, group) ? 1 : 2);
        entry.SetMember("text", buffer);
        ctx->list->PushBack(entry);
    }
    return 1;
}
}   // namespace f4m_140baf800

// @f4 0x140bafc90
namespace f4m_140bafc90 {
// Perk list visitor for the Pipboy perks page: for a perk of the wanted
// kind it builds the display text (name plus rank), fills the Scaleform
// entry (text, noScroll, rank, filterFlag) and appends it to the list.

struct GFxValue;

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

void        FUN_141b41ca0(BSFixedString* text);
int32_t     FUN_141b42170(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
const char* FUN_1402f2ca0(uint32_t rank);
int         FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
void*       FUN_140569070(int kind, uint16_t id);
void        FUN_140bae330(void* owner, uint8_t filter, BSFixedString* out, void* extra);
bool        FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void        FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool        FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
extern const char DAT_142c4bb83[];
extern const char DAT_142c50118[];

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

struct Movie
{
    void FUN_1412c1230(GFxValue* out, const char* text);
};

struct NameComponent
{
    virtual void        Unk00();
    virtual void        Unk01();
    virtual void        Unk02();
    virtual void        Unk03();
    virtual void        Unk04();
    virtual void        Unk05();
    virtual void        Unk06();
    virtual void        Unk07();
    virtual const char* GetName();
};

struct Perk
{
    void*         vtable;        // 00
    uint64_t      unk08;
    uint32_t      flags;         // 10
    uint32_t      unk14;
    uint64_t      unk18;
    NameComponent fullName;      // 20
    uint8_t       padA8[0x98];
    uint16_t      kindId;        // C0
};

struct LinkedForm
{
    void*    vtable;             // 00
    uint64_t unk08;
    uint32_t flags;              // 10
    uint32_t unk14;
    uint16_t unk18;
    uint8_t  formType;           // 1A
    uint8_t  pad1B[0x35];
    void*    next;               // 50
    uint64_t unk58;
    Perk*    perk;               // 60
};

struct FormIterator
{
    LinkedForm** current;

    FormIterator(LinkedForm** start) : current(start) {}
    bool operator!=(const FormIterator& other) const { return current != other.current; }
    FormIterator& operator++() { ++current; return *this; }
    LinkedForm* operator*() const { return *current; }
};

struct FormArray
{
    LinkedForm** data;           // 00
    uint64_t     capacity;       // 08
    uint32_t     size;           // 10

    FormIterator begin() { return FormIterator(size == 0 ? 0 : data); }
    FormIterator end() { return FormIterator(size == 0 ? 0 : data + size); }
};

struct DataStore
{
    uint8_t   pad000[0xdd0];
    FormArray forms;             // DD0
};

extern DataStore* DAT_1458cf080;

struct Owner
{
    uint64_t unk00;
    void*    kind;               // 08
};

struct Menu
{
    uint8_t pad00[0x40];
    Movie*  movie;               // 40
};

bool FUN_140baafc0(Menu* menu, void* kind, uint8_t filter);

struct PerkVisitor
{
    Owner*    owner;             // 00
    uint8_t*  filter;            // 08
    Menu**    menu;              // 10
    GFxValue* entry;             // 18
    GFxValue* list;              // 20
    bool*     added;             // 28

    int FUN_140bafc90(Perk* perk, uint8_t filterKind, uint8_t rank);
};

int PerkVisitor::FUN_140bafc90(Perk* perk, uint8_t filterKind, uint8_t rank)
{
    if (FUN_140569070(2, perk->kindId) == owner->kind && !(bool)((perk->flags >> 7) & 1)) {
        NameComponent* fullName = &perk->fullName;
        const char* name = fullName->GetName();
        if (name && *name && *filter == filterKind) {
            bool last = true;
            FormArray* forms = &DAT_1458cf080->forms;
            for (LinkedForm* form : *forms) {
                if (form && form->formType == 0x8f && !(bool)((form->flags >> 5) & 1) && form->perk == perk)
                    last = form->next != 0;
            }

            BSFixedString text;
            FUN_141b41ca0(&text);
            FUN_140bae330(FUN_140569070(2, perk->kindId), filterKind, &text, 0);
            char buffer[0x104];
            memset(buffer, 0, sizeof(buffer));
            if (last && rank > 1) {
                bool empty = FUN_141b42170(&text) == 0;
                const char* prefix = FUN_141b41fe0(&text);
                const char* rankText = FUN_1402f2ca0(rank);
                FormatTextBuffer(buffer, 0x104, "%s%s%s %s", prefix, empty ? DAT_142c4bb83 : DAT_142c50118, fullName->GetName(), rankText);
            } else {
                bool empty = FUN_141b42170(&text) == 0;
                const char* prefix = FUN_141b41fe0(&text);
                FormatTextBuffer(buffer, 0x104, "%s%s%s", prefix, empty ? DAT_142c4bb83 : DAT_142c50118, fullName->GetName());
            }

            GFxValue value;
            (*menu)->movie->FUN_1412c1230(&value, buffer);
            entry->SetMember("text", value);
            entry->SetMember("noScroll", GFxValue(true));
            entry->SetMember("rank", GFxValue((uint32_t)rank));
            value.SetUndefined();
            entry->SetMember("filterFlag", GFxValue(FUN_140baafc0(*menu, owner->kind, *filter) ? 1 : 2));
            list->PushBack(*entry);
            *added = true;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140bafc90
