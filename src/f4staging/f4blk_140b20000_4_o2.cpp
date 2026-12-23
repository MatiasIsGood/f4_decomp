// src/f4staging/f4blk_140b20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b24ca0
namespace f4m_140b24ca0 {
class BGSKeyword {
public:
    enum KeywordType { KT_NONE = 0, KT_TYPE1 = 1, KT_TYPE2 = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};
class TESFullName {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual const char* GetFullName() const;   // 40
};
struct KeywordEntry {
    uint64_t unk00;
    BGSKeyword* pKeyword;   // 08
};
struct ItemOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    KeywordEntry* pEntries;   // 440
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    unsigned int uiCurrent;   // 460
};
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiFlags;        // 10
    bool GetFlag7() const { return (uiFlags >> 7) & 1; }
    uint32_t unk14;
    uint64_t unk18;
    TESFullName kName;       // 20
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    unsigned short usKeywordIndex;   // c0
};
struct FindItemFunctor {
    int FUN_140b24ca0(Item* apItem, void* apUnused, bool abValue);
    ItemOwner* pOwner;    // 00
    Item** ppItemOut;     // 08
    bool* pbValueOut;     // 10
};

int FindItemFunctor::FUN_140b24ca0(Item* apItem, void* apUnused, bool abValue) {
    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_TYPE2, apItem->usKeywordIndex);
    if (pKeyword == pOwner->pEntries[pOwner->uiCurrent].pKeyword && !apItem->GetFlag7() && strlen(apItem->kName.GetFullName()) != 0) {
        *ppItemOut = apItem;
        *pbValueOut = abValue;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140b24ca0

// @f4 0x140b24d80
namespace f4m_140b24d80 {
// A value handed to the movie.
struct MovieValue_140b24d80 {
    void* objectInterface; // 00
    uint32_t type;         // 08
    union {
        bool boolean;
        const char* string;
    } data;                // 10
};

struct MenuState_140b24d80 {
    void* movie;           // 00
    uint32_t flags;        // 08
    uint32_t unk0c;
    void* root;            // 10
};

struct Candidate_140b24d80 {
    uint64_t key;          // 00
    uint64_t unk08;
    void* item;            // 10
    uint8_t unk18[0x18];
    uint8_t kind;          // 30
};

struct Owner_140b24d80 {
    uint8_t unk00[0x250];
    uint8_t requirements;  // 250
};

struct Closure_140b24d80 {
    uint64_t* key;                 // 00
    uint8_t* kind;                 // 08
    MenuState_140b24d80* menu;     // 10
    Owner_140b24d80* owner;        // 18
    uint8_t* found;                // 20
};

bool FUN_1402e81e0(void* item, uint8_t* requirements, bool a, bool b);
void FUN_1420d05e0(void* movie, void* root, const char* name, MovieValue_140b24d80* value, bool isDisplayObject);
void FUN_1420b9c80(void* objectInterface, MovieValue_140b24d80* value, const char* data);

int FUN_140b24d80(Closure_140b24d80* closure, Candidate_140b24d80* candidate)
{
    if (candidate->key != *closure->key || candidate->kind != *closure->kind)
        return 1;

    bool hasRequired = FUN_1402e81e0(candidate->item, &closure->owner->requirements, false, false);
    MenuState_140b24d80* menu = closure->menu;
    MovieValue_140b24d80 value;
    value.objectInterface = 0;
    value.data.boolean = hasRequired;
    value.type = 2;
    FUN_1420d05e0(menu->movie, menu->root, "hasRequired", &value, (menu->flags & 0x8F) == 0xA);
    if ((uint8_t)(value.type >> 6) & 1)
        FUN_1420b9c80(value.objectInterface, &value, value.data.string);
    *closure->found = 1;
    return 0;
}
}   // namespace f4m_140b24d80

// @f4 0x140b24e70
namespace f4m_140b24e70 {
// Scaleform GFx value.  src: PC_PDB_2019 0x140b24e70
namespace GFx {
namespace Scaleform {
struct Value {
    void* obj;             // 0x00
    uint32_t type;         // 0x08
    uint32_t pad0c;        // 0x0c
    union {
        uint64_t q;
        uint32_t d;
        uint8_t b;
    } data;                // 0x10
};
}
}

extern "C" uint32_t FUN_140089600(void* source);
extern "C" void* FUN_140344dd0(void* form);
extern "C" bool FUN_1420d05e0(void* iface, void* object, const char* name,
                              const GFx::Scaleform::Value& value, bool flag);
extern "C" void FUN_1420b9c80(void* iface, GFx::Scaleform::Value* value, void* object);

extern const char DAT_142d1ccc8[];
extern const char DAT_142d1ccd8[];

// A mod record.  src: PC_PDB_2019 0x140b24e70
struct Mod {};

// The form being inspected.  src: PC_PDB_2019 0x140b24e70
struct TESForm {
    uint8_t pad00[0x10];     // 0x00
    uint32_t flags;          // 0x10
    uint8_t pad14[6];        // 0x14
    uint8_t formType;        // 0x1a
};

// A link in the extra data chain.  src: PC_PDB_2019 0x140b24e70
struct ChainNode {
    uint64_t unk00[2];
    ChainNode* next;         // 0x10
    void* modSource;         // 0x18
};

// The item handed to the lambda.  src: PC_PDB_2019 0x140b24e70
struct Item {
    TESForm* form;           // 0x00
    ChainNode* extra;        // 0x08
};

// A host object with the queried virtual slot.  src: PC_PDB_2019 0x140b24e70
struct ModHost {
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0a() = 0;
    virtual void Unk0b() = 0;
    virtual void Unk0c() = 0;
    virtual void Unk0d() = 0;
    virtual void Unk0e() = 0;
    virtual void Unk0f() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1a() = 0;
    virtual void Unk1b() = 0;
    virtual void Unk1c() = 0;
    virtual void Unk1d() = 0;
    virtual void Unk1e() = 0;
    virtual void Unk1f() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2a() = 0;
    virtual void Unk2b() = 0;
    virtual void Unk2c() = 0;
    virtual void Unk2d() = 0;
    virtual void Unk2e() = 0;
    virtual void Unk2f() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3a() = 0;
    virtual void Unk3b() = 0;
    virtual void Unk3c() = 0;
    virtual void Unk3d() = 0;
    virtual void Unk3e() = 0;
    virtual void Unk3f() = 0;
    virtual void Unk40() = 0;
    virtual bool IsFiltered() = 0;   // slot at +0x208
};

struct HostHolder { ModHost* host; };

struct ItemState {
    Mod* mod;                // 0x00
    uint8_t pad08[0x28];     // 0x08
    uint8_t rank;            // 0x30
};

struct Capture {
    ItemState* state;                    // 0x00
    HostHolder* holder;                  // 0x08
    GFx::Scaleform::Value* container;    // 0x10
    uint8_t* flag;                       // 0x18
};

static inline bool TestBit(uint32_t value, uint32_t bit)
{
    return ((value >> bit) & 1) != 0;
}

// <lambda_9bab4bf8b9420d100f09f54bb1970a28>::operator()  // src: PC_PDB_2019 0x140b24e70
uint32_t FUN_140b24e70(Capture* capture, Item* arItem)
{
    uint32_t result = 0;
    TESForm* form = arItem->form;
    if (!form)
        goto done;
    if (form->formType != 0x23)
        goto done;

    uint32_t rank = 0;
    ChainNode* node = arItem->extra;
    for (;;) {
        if (!node)
            break;
        rank = FUN_140089600(node->modSource);
        node = node->next;
        if (!rank)
            continue;
        break;
    }

    if (form->formType != 0x23)
        goto done;
    if (!TestBit(form->flags, 7))
        goto done;
    Mod* defaultMod = static_cast<Mod*>(FUN_140344dd0(form));
    if (capture->state->mod != defaultMod)
        goto done;
    if (!capture->holder->host->IsFiltered() && capture->state->rank != rank)
        goto done;

    __declspec(align(16)) GFx::Scaleform::Value value;
    value.obj = nullptr;
    value.type = 2;
    value.data.b = 1;
    bool flag = (capture->container->type & 0x8f) == 0x0a;
    FUN_1420d05e0(capture->container->obj,
                  reinterpret_cast<void*>(capture->container->data.q),
                  DAT_142d1ccc8, value, flag);
    if (TestBit(value.type, 6))
        FUN_1420b9c80(value.obj, &value, reinterpret_cast<void*>(value.data.q));

    value.obj = nullptr;
    value.type = 4;
    value.data.d = rank;
    flag = (capture->container->type & 0x8f) == 0x0a;
    FUN_1420d05e0(capture->container->obj,
                  reinterpret_cast<void*>(capture->container->data.q),
                  DAT_142d1ccd8, value, flag);
    if (TestBit(value.type, 6))
        FUN_1420b9c80(value.obj, &value, reinterpret_cast<void*>(value.data.q));

    *capture->flag = 1;

done:
    result = *capture->flag == 0;
    return result;
}
}   // namespace f4m_140b24e70
