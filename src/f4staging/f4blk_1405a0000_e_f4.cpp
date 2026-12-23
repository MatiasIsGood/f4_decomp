// src/f4staging/f4blk_1405a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1405ae800
namespace f4m_1405ae800 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// An actor form's base data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESActorBaseData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBaseData();
    virtual ~TESActorBaseData();
    uint8_t pad08[0x60];
};
// A form's inventory.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESContainer : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESContainer();
    virtual ~TESContainer();
    uint8_t pad08[0x10];
};
// A form's spells.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESSpellList : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESSpellList();
    virtual ~TESSpellList();
    uint8_t pad08[0x8];
};
// A form's skin.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSSkinForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSkinForm();
    virtual ~BGSSkinForm();
    uint8_t pad08[0x8];
};
// A form's attack data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSAttackDataForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttackDataForm();
    virtual ~BGSAttackDataForm();
    uint8_t pad08[0x8];
};
// A form's perks.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPerkRankArray : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPerkRankArray();
    virtual ~BGSPerkRankArray();
    uint8_t pad08[0x10];
};
// A form's race.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A form's override packages.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSOverridePackCollection : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSOverridePackCollection();
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

// A form's AI settings.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESAIForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound names)
    TESAIForm();
    virtual ~TESAIForm();
    void SetAggression(unsigned char aggression, bool modified);
    void SetConfidence(unsigned char confidence, bool modified);
    void SetEnergyLevel(unsigned char energyLevel, bool modified);
    uint8_t pad08[0x20];
};
// Something that has actor values.  src: PC_PDB_2019 (class name)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// The base of the actor forms.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
                     public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray,
                     public BGSPropertySheet {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBase();
    virtual ~TESActorBase();
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class MenuOpenCloseEvent;
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;

// A non-player character.  src: PC_PDB_2019 (class name, bases and field names)
class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection, public BGSForcedLocRefType,
               public BGSNativeTerminalForm, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC();
    virtual ~TESNPC();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    struct HeadRelatedData;

    BGSAttachParentArray AttachParents;     // +220
    // The NPC's data record.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct NPC_DATA {
        NPC_DATA() : value(0), value2(0), flag(true) {}
        uint32_t value;
        uint16_t value2;
        bool flag;
    } data;                                 // +238
    TESClass* pCl;                          // +240
    HeadRelatedData* pHeadRelatedData;      // +248
    BGSListForm* pGiftFilter;               // +250
    TESCombatStyle* pCombatStyle;           // +258
    unsigned int iFileOffset;               // +260
    TESRace* pOriginalRace;                 // +268
    TESNPC* pFaceNPC;                       // +270
    float MorphWeight[3];                   // +278  NiPoint3
    float fHeight;                          // +284
    float fHeightMax;                       // +288
    TESNPC* pSoundCreature;                 // +290
    BGSLocalizedString ShortName;           // +298
    TESObjectARMO* pFarSkin;                // +2A0
    TESFurniture* pPowerArmorFurn;          // +2A8
    BGSOutfit* pDefOutfit;                  // +2B0
    BGSOutfit* pSleepOutfit;                // +2B8
    BGSListForm* pDefaultPackList;          // +2C0
    TESFaction* pCrimeFaction;              // +2C8
    BGSHeadPart** pHeadPartsA;              // +2D0
    void* pMorphRegionSliderValuesA;        // +2D8
    void* pFacialBoneRegionSliderValues;    // +2E0
    unsigned char uiNumHeadParts;           // +2E8
    unsigned char ucSoundLevel;             // +2E9
    unsigned char uiBodyTintColorR;         // +2EA
    unsigned char uiBodyTintColorG;         // +2EB
    unsigned char uiBodyTintColorB;         // +2EC
    unsigned char uiBodyTintColorA;         // +2ED
    void* pRelationshipA;                   // +2F0
    void* pMorphSliderValues;               // +2F8
    void* pTintingData;                     // +300
};

// Builds an empty non-player character with the default data and AI settings.
// src: PC_PDB_2019 0x1405ae800
TESNPC::TESNPC()
    : pHeadRelatedData(0), pFarSkin(0), pHeadPartsA(0), uiNumHeadParts(0), pMorphSliderValues(0)
{
    formType = 0x2d;
    InitializeData();
    SetAggression(0, false);
    SetConfidence(2, false);
    SetEnergyLevel(50, false);
    iFileOffset = 0;
    pRelationshipA = 0;
}
}   // namespace f4m_1405ae800

// @f4 0x1405aece0
namespace f4m_1405aece0 {
struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
};

class ActorValueInfo {
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    uint32_t unk168;
    uint32_t uiFlags;
    int32_t eType;
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);

    void* unk00;
    void* pProperties;
};

class ActorValue {
public:
    ActorValueInfo* unk000;
    ActorValueInfo* unk008;
    Unk40 unk010;
    Unk40 unk050;
    Unk40 unk090;
    ActorValueInfo* unk0D0;
    ActorValueInfo* unk0D8;
    Unk40 unk0E0;
    Unk40 unk120;
    Unk40 unk160;
    Unk40 unk1A0;
    Unk40 unk1E0;
    ActorValueInfo* unk220;
    ActorValueInfo* unk228;
    ActorValueInfo* unk230;
    ActorValueInfo* unk238;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
};

class TESDataHandler {
public:
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk40 unk800;
    Unk40 unk840;
    Unk40 unk880;
    Unk40 unk8C0;
    Unk40 unk900;
    Unk40 unk940;
    void* unk980;
    void* unk988;
    void* unk990;
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* DAT_1458cf080;

// the default morph weight: one third each
extern const NiPoint3 DAT_143715478;

// Copies a point one float at a time through references, as the function's code does
inline void CopyPoint(NiPoint3& arDest, const NiPoint3& arSrc)
{
    arDest.x = arSrc.x;
    arDest.y = arSrc.y;
    arDest.z = arSrc.z;
}

// Q14: the constant 100.0f in the image (__real@42c80000), which the shared symbol map does not name yet
extern const float DAT_142c4b7a8;

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d0698;
extern BGSLocalizedString DAT_1458d0690;
void FUN_142b543e0();

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;
class BGSRelationship;

// Q14: stand-in for the part of TESActorBase that lies before its BGSPropertySheet base
class TESActorBaseStart {
public:
    virtual void InitializeData();

    Unk40 unk008;
    Unk40 unk048;
    Unk40 unk088;
    Unk40 unk0C8;
    Unk40 unk108;
    Unk40 unk148;
    void* unk188;
    void* unk190;
    void* unk198;
};

class TESNPC : public TESActorBaseStart, public BGSPropertySheet {
public:
    struct HeadRelatedData {
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        void* unk00;
    };

    virtual void InitializeData();

    void ClearHeadParts();
    void ResetMorphSliderValues();

    Unk40 unk1B0;
    Unk40 unk1F0;
    void* unk230;
    void* unk238;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    uint32_t iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    TESNPC* pSoundCreature;
    BGSLocalizedString ShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    uint8_t uiNumHeadParts;
    uint8_t ucSoundLevel;
    uint8_t uiBodyTintColorR;
    uint8_t uiBodyTintColorG;
    uint8_t uiBodyTintColorB;
    uint8_t uiBodyTintColorA;
    void* pRelationshipA;
    void* pMorphSliderValues;
    void* pTintingData;
};

// src: PC_PDB_2019 0x1405aece0
void TESNPC::InitializeData()
{
    fHeight = 1.0f;
    fHeightMax = 1.0f;
    CopyPoint(MorphWeight, DAT_143715478);
    if (pHeadRelatedData) {
        delete pHeadRelatedData;
        pHeadRelatedData = 0;
    }
    pCl = 0;
    pGiftFilter = 0;
    pCombatStyle = 0;
    ClearHeadParts();
    pOriginalRace = 0;
    pFaceNPC = 0;
    ucSoundLevel = 1;
    pSoundCreature = 0;
    pPowerArmorFurn = 0;
    pDefOutfit = 0;
    pSleepOutfit = 0;
    pDefaultPackList = 0;
    pCrimeFaction = 0;
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no name for its
    // guard yet
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        new (&DAT_1458d0690) BGSLocalizedString(DAT_142c4bb83);
        atexit(FUN_142b543e0);
    }
    ShortName = DAT_1458d0690;
    uiBodyTintColorR = 0;
    uiBodyTintColorG = 0;
    uiBodyTintColorB = 0;
    uiBodyTintColorA = 0;
    pMorphSliderValues = 0;
    ResetMorphSliderValues();
    pTintingData = 0;
    pMorphRegionSliderValuesA = 0;
    pFacialBoneRegionSliderValues = 0;
    BSTArray<ActorValueInfo*>& rInfos = DAT_1458cf080->kActorValueInfos;
    for (BSTArray<ActorValueInfo*>::iterator it = rInfos.begin(), itEnd = rInfos.end(); it != itEnd; ++it) {
        ActorValueInfo* pInfo = *it;
        if (pInfo && pInfo->eType == 1 && !pInfo->QFlag1())
            SetPropertyValue(*pInfo, 0.0f);
    }
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk0D8, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk008, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk238, DAT_142c4b7a8);
}
}   // namespace f4m_1405aece0

// @f4 0x1405aef10
namespace f4m_1405aef10 {
// FUN_1405aef10: TESNPC, virtual function slot 8 (src: pack). Frees the NPC's owned arrays and blocks and
// removes its entries from two global hash tables (one keyed by form ID, one keyed by the form pointer).

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);

extern void FUN_141b10fc0(BSTArrayBase* base);
extern void FUN_141b11250(BSTArrayHeapAllocator* alloc);

struct HeapObject {
    static void operator delete(void* p)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
};

struct PlainArray : HeapObject, BSTArrayHeapAllocator, BSTArrayBase {
    ~PlainArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

void FUN_1402aa9c0(void* list);

struct ClearedArray : PlainArray {
    ~ClearedArray() { FUN_1402aa9c0(this); }
};

struct Part1 {
    uint64_t unk00;
};
void FUN_1405cc030(void* part);
void FUN_1405cc0f0(void* part);

struct Block1 : HeapObject {
    uint64_t unk00;
    char part[8];
    ~Block1() { FUN_1405cc030(part); }
};

struct Block2 : HeapObject {
    uint64_t unk00;
    char part[8];
    ~Block2() { FUN_1405cc0f0(part); }
};

void FUN_141b427e0(void* value);

struct FormIDEntry {
    uint32_t key;
    uint64_t value;
    FormIDEntry* next;
};

struct PointerEntry {
    void* key;
    void* value;
    PointerEntry* next;
};

template <class Entry>
struct ScatterTable {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t pad20;
    Entry* entries;
};

extern ScatterTable<FormIDEntry> DAT_143715398;
extern ScatterTable<PointerEntry> DAT_143715368;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

void FUN_1405b97c0(void* npc);
void FUN_1405b43e0(void* npc);



struct NPC_FUN_1405aef10 {
    char pad00[0x14];
    uint32_t formID;            // +0x14
    char pad18[0x70 - 0x18];
    uint32_t flags;             // +0x70
    char pad74[0x248 - 0x74];
    void* block248;             // +0x248
    char pad250[0x290 - 0x250];
    PlainArray* array290;       // +0x290
    char pad298[0x2d8 - 0x298];
    PlainArray* array2d8;       // +0x2d8
    Block2* block2e0;           // +0x2e0
    bool flag2e8;               // +0x2e8
    char pad2e9[0x2f0 - 0x2e9];
    PlainArray* array2f0;       // +0x2f0
    Block1* block2f8;           // +0x2f8
    ClearedArray* array300;     // +0x300
};

void FUN_1405aef10(NPC_FUN_1405aef10* npc)
{
    void* block = npc->block248;
    if (block) {
        HeapObject::operator delete(block);
        npc->block248 = 0;
    }
    FUN_1405b97c0(npc);
    npc->flag2e8 = false;
    if ((bool)((npc->flags >> 8) & 1)) {
        delete npc->array290;
        npc->array290 = 0;
    }

    {
        uint32_t key = npc->formID;
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterTable<FormIDEntry>& table = DAT_143715398;
        if (table.entries) {
            FormIDEntry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                FormIDEntry* prev = 0;
                do {
                    if (entry->key == key)
                        goto found1;
                    prev = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
                goto done1;
            found1:
                FormIDEntry* tail = entry->next;
                if (tail == table.sentinel) {
                    if (prev)
                        prev->next = table.sentinel;
                    entry->next = 0;
                    FUN_141b427e0(&entry->value);
                } else {
                    entry->next = 0;
                    FUN_141b427e0(&entry->value);
                    memcpy_s(entry, sizeof(FormIDEntry), tail, sizeof(FormIDEntry));
                    tail->next = 0;
                }
                ++table.free;
            }
        }
    done1:;
    }

    PlainArray* a = npc->array2f0;
    if (a) {
        delete a;
        npc->array2f0 = 0;
    }
    delete npc->array300;
    npc->array300 = 0;
    delete npc->block2f8;
    npc->block2f8 = 0;
    delete npc->array2d8;
    npc->array2d8 = 0;
    delete npc->block2e0;
    npc->block2e0 = 0;
    FUN_1405b43e0(npc);

    {
        uint32_t hash;
        FUN_141b10830(&hash, npc, 0);
        ScatterTable<PointerEntry>& table = DAT_143715368;
        if (table.entries) {
            PointerEntry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                PointerEntry* prev = 0;
                do {
                    if (entry->key == npc)
                        goto found2;
                    prev = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
                return;
            found2:
                PointerEntry* tail = entry->next;
                if (tail == table.sentinel) {
                    if (prev)
                        prev->next = table.sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(PointerEntry), tail, sizeof(PointerEntry));
                    tail->next = 0;
                }
                ++table.free;
            }
        }
    }
}
}   // namespace f4m_1405aef10
