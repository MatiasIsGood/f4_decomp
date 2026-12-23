// src/f4staging/f4blk_140570000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140570230
namespace f4m_140570230 {
// Sets the entry's perk, and the perk of its function data when it has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSPerk)
class BGSPerk;

// src: RTTI (BGSEntryPointFunctionData)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    void FUN_1405620f0(BGSPerk* perk);   // sets the data's perk
};

// src: RTTI (BGSPerkEntry)
class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();

    unsigned char unknown008[0x10];
};

// src: RTTI (BGSEntryPointPerkEntry); the function data and perk fields are named in our own words
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    void FUN_140570230(BGSPerk* newPerk);

    BGSEntryPointFunctionData* functionData;   // 018
    unsigned char unknown020[0x8];
    BGSPerk* perk;                             // 028
};

void BGSEntryPointPerkEntry::FUN_140570230(BGSPerk* newPerk)
{
    perk = newPerk;
    if (functionData)
        functionData->FUN_1405620f0(newPerk);
}
}   // namespace f4m_140570230

// @f4 0x140570250
namespace f4m_140570250 {
// The ID of the entry's function data, or 0xFFFF without function data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSPerk)
class BGSPerk;

// src: RTTI (BGSEntryPointFunctionData)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    uint16_t FUN_1405620e0() const;   // the data's ID
};

// src: RTTI (BGSPerkEntry)
class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();

    unsigned char unknown008[0x10];
};

// src: RTTI (BGSEntryPointPerkEntry); the function data and perk fields are named in our own words
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    uint16_t FUN_140570250() const;

    BGSEntryPointFunctionData* functionData;   // 018
    unsigned char unknown020[0x8];
    BGSPerk* perk;                             // 028
};

uint16_t BGSEntryPointPerkEntry::FUN_140570250() const
{
    if (functionData)
        return functionData->FUN_1405620e0();
    return 0xFFFF;
}
}   // namespace f4m_140570250

// @f4 0x140570270
namespace f4m_140570270 {
struct Record_140570270
{
    unsigned __int64 field00, field08;
    unsigned char index;
};

extern void FUN_140560f00(int index, void* context, void* const* values);

void FUN_140570270(const Record_140570270* record, void* context, void* const* values)
{
    FUN_140560f00(record->index, context, values);
}
}   // namespace f4m_140570270

// @f4 0x140570280
namespace f4m_140570280 {
struct Context_140570280
{
    char pad000[0x220];
    char list[0x10];                // 0x220
};

class PerkEffect_140570280
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Apply(Context_140570280* context, void* entry);    // 0x18
};

struct ListItem_140570280
{
    uint32_t value;
    void* entry;
};

// src: RTTI (BGSEntryPointPerkEntry, virtual slot 11)
class BGSEntryPointPerkEntry
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual PerkEffect_140570280* GetEffect();                       // 0x10
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    void FUN_140570280(Context_140570280* context);
};

void FUN_140da6640(Context_140570280* context, void* entry);
uint32_t* FUN_140d89690(Context_140570280* context, uint32_t* out);
void FUN_140573c90(void* list, ListItem_140570280* item);

void BGSEntryPointPerkEntry::FUN_140570280(Context_140570280* context)
{
    FUN_140da6640(context, this);
    uint32_t tmp;
    ListItem_140570280 item;
    item.value = *FUN_140d89690(context, &tmp);
    item.entry = this;
    FUN_140573c90(context->list, &item);
    PerkEffect_140570280* effect = GetEffect();
    if (effect)
        effect->Apply(context, this);
}
}   // namespace f4m_140570280

// @f4 0x140570300
namespace f4m_140570300 {
// The handle templates the actor API returns.  src: RTTI (specialisations)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t m_uHandle;
};

template <class T, class H>
class BSPointerHandle {
public:
    H m_handle;
};

class Actor;
class BGSEntryPointPerkEntry;

namespace PerkValueEvents {

// The event sent when a perk entry changes.  src: reasoned name
struct PerkEntryUpdatedEvent {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actor;   // +0x00
    BGSEntryPointPerkEntry* entry;                                  // +0x08
};

}

// The event source that delivers the event.  src: RTTI (template argument)
template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

// The actor (only the two members this function touches).  src: reasoned name
class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    uint8_t m_pad000[0x220];
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> m_perkEntryUpdatedEventSource;   // +0x220
};

// The actor-side half of the removal.  src: traced callee
extern "C" void FUN_140da6660(Actor* apActor, BGSEntryPointPerkEntry* pEntry);

// A perk entry at one of the entry points.  src: PC_PDB_2019 0x140570300
class BGSEntryPointPerkEntry {
public:
    virtual void RemovePerkEntry(Actor* apActor);
};

// Removes the entry from the actor and tells the perk-value listeners.
void BGSEntryPointPerkEntry::RemovePerkEntry(Actor* apActor)
{
    FUN_140da6660(apActor, this);

    PerkValueEvents::PerkEntryUpdatedEvent event;
    event.actor = apActor->GetActorHandle();
    event.entry = this;
    apActor->m_perkEntryUpdatedEventSource.Notify(event);
}
}   // namespace f4m_140570300

// @f4 0x140570360
namespace f4m_140570360 {
struct Reader
{
    uint64_t unk00;
    uint64_t unk08;
    unsigned char* cursor;
};

struct PackedResult
{
    uint64_t packed;
    unsigned char tail;
};

union Acc
{
    uint32_t value;
    unsigned char bytes[4];
};

void FUN_140570360(PackedResult* out, Reader* reader)
{
    Acc acc;
    acc.value = 0;
    acc.bytes[0] = *reader->cursor++;
    acc.bytes[1] = *reader->cursor++;
    acc.bytes[2] = *reader->cursor++;
    acc.bytes[3] = *reader->cursor++;
    out->tail = *reader->cursor++;
    out->packed = acc.value;
}
}   // namespace f4m_140570360

// @f4 0x1405703d0
namespace f4m_1405703d0 {
struct Key
{
    uint64_t unknown000;
    uint8_t unknown008;
};

bool FUN_1405703d0(const Key* left, const Key* right)
{
    uint64_t value = right->unknown000;
    if (left->unknown000 == value && left->unknown008 == right->unknown008)
        return true;
    return false;
}
}   // namespace f4m_1405703d0

// @f4 0x1405704c0
namespace f4m_1405704c0 {
// Base class subobject vtable fields of BGSPerk.  src: PDB 1.10.155
extern const unsigned char DAT_142cb62c8[]; // BGSPerk vftable for TESForm
extern const unsigned char DAT_142cb6528[]; // BGSPerk vftable for TESFullName
extern const unsigned char DAT_142cb6578[]; // BGSPerk vftable for TESDescription
extern const unsigned char DAT_142cb65b8[]; // BGSPerk vftable for TESIcon
extern const unsigned char DAT_142c4bf38[]; // BaseFormComponent vftable

struct BSFixedString
{
    void* data;
};

struct TESForm
{
    void* vftable;
    unsigned char formData[0x18];
};

struct TESFullName
{
    void* vftable;
    BSFixedString strFullName;
};

struct TESDescription
{
    void* vftable;
    unsigned char description[0x10];
};

struct TESTexture
{
    void* vftable;
    unsigned char texture[0x10];
};

struct TESIcon : TESTexture
{
};

struct TESCondition
{
    void* conditionList;
};

// BGSPerk, laid out as the PDB records it.  src: PDB 1.10.155
class BGSPerk
{
public:
    TESForm form;
    TESFullName fullName;
    TESDescription description;
    TESIcon icon;
    TESCondition perkConditions;
    BSTArrayHeapAllocator perkEntries;
    BSTArrayBase entryCount;
    void* pNextPerk;
    void* pSound;
    BSFixedString swfFile;
};

void FUN_140152030(void* form);
void FUN_1401690c0(void* texture);
void FUN_1405706e0(void* perk);
void FUN_14072aa20(void* condition);
void FUN_141b10fc0(void* arrayBase);
void FUN_141b111f0(void* allocator);
void FUN_141b11250(void* allocator);
void FUN_141b427e0(void* fixedString);

// BGSPerk::~BGSPerk  src: PDB 1.10.155
void FUN_1405704c0(BGSPerk* perk)
{
    perk->form.vftable = (void*)DAT_142cb62c8;
    perk->fullName.vftable = (void*)DAT_142cb6528;
    perk->description.vftable = (void*)DAT_142cb6578;
    perk->icon.vftable = (void*)DAT_142cb65b8;
    FUN_1405706e0(perk);
    FUN_141b427e0(&perk->swfFile);
    if (perk->perkEntries.data != nullptr)
    {
        FUN_141b111f0(&perk->perkEntries);
        perk->entryCount.size = 0;
    }
    FUN_141b10fc0(&perk->entryCount);
    FUN_141b11250(&perk->perkEntries);
    FUN_14072aa20(&perk->perkConditions);
    FUN_1401690c0(&perk->icon);
    perk->description.vftable = (void*)DAT_142c4bf38;
    FUN_141b427e0(&perk->fullName.strFullName);
    perk->fullName.vftable = (void*)DAT_142c4bf38;
    FUN_140152030(perk);
}
}   // namespace f4m_1405704c0

// @f4 0x140570580
namespace f4m_140570580 {
extern uint8_t DAT_143713f10;
void* FUN_140d3e560(void*);

void* FUN_140570580(void) {
    return FUN_140d3e560(&DAT_143713f10);
}
}   // namespace f4m_140570580

// @f4 0x1405705a0
namespace f4m_1405705a0 {
struct TESObjectREFR; // src: PDB 1.10.155

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int handle;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 0x08
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject; // 0x20
};

extern "C" BSPointerHandle *__fastcall FUN_140411410(TESObjectREFR *a_refr, BSPointerHandle *a_handle);
extern "C" void __fastcall FUN_140127fd0(BSPointerHandle *a_handle);

extern TESObjectREFR *DAT_1459da658; // src: PDB 1.10.155 spTempConditionsRefG.m_pObject

// BGSPerk::Kill  // src: PDB 1.10.155
void __fastcall FUN_1405705a0()
{
    if (DAT_1459da658 != nullptr)
    {
        {
            BSPointerHandle handle;
            FUN_140127fd0(FUN_140411410(DAT_1459da658, &handle));
        }

        if (DAT_1459da658 != nullptr)
        {
            BSHandleRefObject *ref = &DAT_1459da658->handleRefObject;
            DAT_1459da658 = nullptr;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1405705a0

// @f4 0x140570610
namespace f4m_140570610 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

// src: PC_PDB_2019 (TESForm: its flags at 0x10, form ID at 0x14, form type at 0x1a)
class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char cTESForm[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSPerk: the next perk of its chain at 0x80)
class BGSPerk : public TESForm
{
public:
    static void ValidatePerkChains();

    char cPerkData[0x80 - sizeof(TESForm)];
    BGSPerk* pNextPerk;   // 0x80
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68, so the perks at 0x950)
class TESDataHandler
{
public:
    char cData00[0x950];
    BSTArray<BGSPerk*> kPerks;   // 0x950
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// Checks the rank chain of every perk: a valid chain leads back round to the perk itself. A chain that runs out
// (after at least one link) or is longer than 100 links is cut at the perk.
// src: PC_PDB_2019 0x140570610
void BGSPerk::ValidatePerkChains()
{
    const BSTArray<BGSPerk*>& kPerks = DAT_1458cf080->kPerks;
    for (BSTArray<BGSPerk*>::const_iterator it = kPerks.begin(), itEnd = kPerks.end(); it != itEnd; ++it)
    {
        BGSPerk* pPerk = *it;
        if (!pPerk || pPerk->IsDeleted())
            continue;
        BGSPerk* pNext = pPerk->pNextPerk;
        unsigned int uiLength = 0;
        while (pNext && pNext != pPerk && uiLength < 100)
        {
            pNext = pNext->pNextPerk;
            ++uiLength;
        }
        if (uiLength >= 100 || (!pNext && uiLength))
            pPerk->pNextPerk = 0;
    }
}
}   // namespace f4m_140570610

// @f4 0x1405706b0
namespace f4m_1405706b0 {
// Sets a perk form's data to its defaults: one rank, playable, no next perk and no sound.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSSoundDescriptorForm;

struct PerkData
{
    bool trait;
    int8_t level;
    int8_t numRanks;
    bool playable;
    bool hidden;
};

// src: RTTI (BGSPerk)
class BGSPerk
{
public:
    void FUN_1405706b0();

    unsigned char unknown000[0x58];
    PerkData data;
    unsigned char unknown05D[0x23];
    BGSPerk* nextPerk;
    BGSSoundDescriptorForm* sound;
};

void BGSPerk::FUN_1405706b0()
{
    data.trait = false;
    data.level = 0;
    data.numRanks = 1;
    data.playable = true;
    data.hidden = false;
    nextPerk = 0;
    sound = 0;
}
}   // namespace f4m_1405706b0

// @f4 0x1405706e0
namespace f4m_1405706e0 {
class NiObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void DeleteThis(uint32_t flags);
};

struct NiPointer {
    NiObject* object;
};

template <class T>
struct Array_1405706e0 : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

struct ConditionItem1405706e0 {
    NiPointer item;
};

class TESCondition {
};

class BSFixedStringCS {
};

extern "C" void FUN_14072aec0(void*);
extern "C" void FUN_141b111f0(void*);
extern "C" void FUN_141b42740(char*, const char*);
extern "C" void FUN_141b42850(void*, void*);
extern "C" void FUN_142b543f0();
extern "C" int atexit(void (*callback)());

extern uint32_t DAT_1458d0688;
extern char DAT_1458d0680[];
extern char DAT_142c4bb83[];

struct BGSPerk {
    uint8_t pad[0x60];
    TESCondition PerkConditions;
    Array_1405706e0<ConditionItem1405706e0> PerkEntries;
    uint8_t pad2[0x10];
    BSFixedStringCS SWFFile;

    void FUN_1405706e0();
};

void BGSPerk::FUN_1405706e0()
{
    Array_1405706e0<ConditionItem1405706e0>& arr = PerkEntries;
    ConditionItem1405706e0* it = arr.begin();
    ConditionItem1405706e0* last = arr.end();
    for (; it != last; ++it) {
        if (it->item.object)
            it->item.object->DeleteThis(1);
    }
    if (arr.data) {
        FUN_141b111f0(&arr);
        arr.size = 0;
    }
    FUN_14072aec0(&PerkConditions);
    if (!(DAT_1458d0688 & 1)) {
        DAT_1458d0688 |= 1;
        FUN_141b42740(DAT_1458d0680, DAT_142c4bb83);
        atexit(FUN_142b543f0);
    }
    FUN_141b42850(&SWFFile, DAT_1458d0680);
}
}   // namespace f4m_1405706e0

// @f4 0x1405707c0
namespace f4m_1405707c0 {
struct BGSPerk;
struct Object2;
struct Object3;

struct BGSPerk
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0x4c];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
    uint8_t pad7c[0x4];
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(BGSPerk*);
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cfbb0[];
extern unsigned char DAT_1436e0428[];
void* FUN_140152c90(int);
void* FUN_140153690(BGSPerk*, int);
void* FUN_140153d70(BGSPerk*, unsigned char);
void* FUN_1401549f0(void*, void*);
void* FUN_14072aae0(void*, BGSPerk*);
void* FUN_142936c62(void*, int, void*, void*, int);

void FUN_1405707c0(BGSPerk* apThis)
{
    int tmp;
    if ((((uint8_t)(apThis->m10 >> 3) & 1)) == 0)
    {
        FUN_14072aae0(&apThis->m60, apThis);
        void* value2;
        if (apThis->m78 == 0)
        {
            value2 = 0;
        }
        else
        {
            value2 = apThis->m68;
        }
        void* value4;
        if (apThis->m78 == 0)
        {
            value4 = 0;
        }
        else
        {
            value4 = (uint8_t*)apThis->m68 + ((unsigned __int64)(unsigned int)apThis->m78) * 8;
        }
        Object2* value7 = (Object2*)value2;
        if ((void*)value2 != (void*)value4)
        {
            Object2* cur = (Object2*)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    cur->m0->vf6(apThis);
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
            } while (((void*)(cur)) != (void*)value4);
            value7 = cur;
        }
        tmp = apThis->m80;
        if (apThis->m80 != 0)
        {
            void* result3 = FUN_140153690(apThis, -1);
            FUN_1401549f0(&tmp, result3);
            void* result5 = FUN_140152c90(tmp);
            void* result6 = FUN_142936c62(result5, 0, DAT_1436cb140, DAT_1436cfbb0, 0);
            (*(void**)&apThis->m80) = result6;
        }
        tmp = apThis->m88;
        if (apThis->m88 != 0)
        {
            void* result7 = FUN_140153690(apThis, -1);
            FUN_1401549f0(&tmp, result7);
            void* result9 = FUN_140152c90(tmp);
            void* result10 = FUN_142936c62(result9, 0, DAT_1436cb140, DAT_1436e0428, 0);
            (*(void**)&apThis->m88) = result10;
        }
        FUN_140153d70(apThis, 1);
    }
}
}   // namespace f4m_1405707c0

// @f4 0x140570900
namespace f4m_140570900 {
// Loads a form record from the plugin file: reads every chunk (bounds, name,
// description, icon, colour data, perk-style entries, conditions).

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class AVFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};


class AVFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class AVDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class AVIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

struct EntryData
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
    uint8_t e;
};

class LoadedEntry
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06();
    virtual bool Load(TESFile* file);    // +0x38

    uint8_t rank;                // +0x08
    uint8_t priority;            // +0x09
};

class EntryForm : public AVFormPart, public AVFullName, public AVDescription, public AVIcon
{
public:
    bool FUN_140570900(TESFile* file);

    EntryData data;              // +0x58
    uint8_t   unk5d[3];
    uint8_t   conditions[0x20];  // +0x60
    uint64_t  nextID;            // +0x80
    uint64_t  soundID;           // +0x88
    uint64_t  modelName;         // +0x90
};

struct Bytes3
{
    uint8_t v[3];
};

struct Bytes4
{
    uint8_t v[4];
};

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(EntryForm* form, TESFile* file);
void    FUN_140153d70(EntryForm* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_14014fc20(AVDescription* description, TESFile* file);
void    FUN_140154230(EntryForm* form, TESFile* file);
void    FUN_14072aa30(void* conditions, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
LoadedEntry* FUN_14056f3c0(uint8_t type, EntryForm* owner);
void    FUN_140570d60(EntryForm* form, LoadedEntry* entry);
void    FUN_140159870(AVFullName* fullName, TESFile* file);
void    FUN_140169570(AVIcon* icon, TESFile* file);
void    FUN_141b427f0(uint64_t* name, const char* text);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401544d0(EntryForm* form, TESFile* file);

bool EntryForm::FUN_140570900(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x5f)
        return false;
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x43534544:
            FUN_14014fc20(static_cast<AVDescription*>(this), file);
            break;
        case 0x41544144:
            {
                uint32_t size = file->chunkSize;
                if (size != 5) {
                if (size == 3) {
                    Bytes3 value;
                    value.v[0] = 0;
                    value.v[1] = 0;
                    value.v[2] = 1;
                    FUN_1401317f0(file, &value, size);
                    data.a = value.v[0];
                    data.b = value.v[1];
                    data.c = value.v[2];
                } else if (size == 4) {
                    Bytes4 value;
                    value.v[0] = 0;
                    value.v[1] = 0;
                    value.v[2] = 1;
                    value.v[3] = 1;
                    FUN_1401317f0(file, &value, size);
                    data.a = value.v[0];
                    data.b = value.v[1];
                    data.c = value.v[2];
                    data.d = value.v[3];
                } else {
                    return false;
                }
                } else {
                    FUN_1401317f0(file, &data, 5);
                }
            }
            break;
        case 0x41445443:
            FUN_14072aa30(conditions, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x454b5250:
            {
                if (file->chunkSize != 3)
                    return false;
                Bytes3 value;
                FUN_1401317f0(file, &value, 3);
                LoadedEntry* entry = FUN_14056f3c0(value.v[0], this);
                if (!entry)
                    return false;
                entry->rank = value.v[1];
                entry->priority = value.v[2];
                if (!entry->Load(file))
                    return false;
                FUN_140570d60(this, entry);
            }
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 0x4c4c5546:
            FUN_140159870(static_cast<AVFullName*>(this), file);
            break;
        case 0x4e4f4349:
            FUN_140169570(static_cast<AVIcon*>(this), file);
            break;
        case 0x4d414e46:
            {
                char text[0x104];
                FUN_1401317f0(file, text, 0x104);
                FUN_141b427f0(&modelName, text);
            }
            break;
        case 0x4d414e4e:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                nextID = value;
            }
            break;
        case 0x4d414e53:
            {
                uint32_t value;
                FUN_1401317f0(file, &value, 4);
                soundID = value;
            }
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_140570900

// @f4 0x140570e60
namespace f4m_140570e60 {
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(uint32_t auiNumArgs, void** apArgs);  // slot 0 (names as in the Skyrim layout)
    virtual uint8_t GetFunction();
    virtual void* GetFunctionData();
    virtual ~BGSPerkEntry();                                                  // slot 3

    unsigned char cRank;      // 0x08
    unsigned char cPriority;  // 0x09
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }

    template <class U>
    uint32_t Find(const U& arItem)
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

template <class T, class Allocator, class U>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const U& arItem)
{
    uint32_t uiIndex = arArray.Find(arItem);
    if (uiIndex != (uint32_t)-1)
        arArray.RemoveFast(uiIndex);
    return uiIndex != (uint32_t)-1;
}

class BGSPerk
{
public:
    void RemovePerkEntry(BGSPerkEntry* apPerkEntry);

    char pad00[0x68];
    BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator> PerkEntries;  // 0x68
};

// src: PC_PDB_2019 0x140570e60
void BGSPerk::RemovePerkEntry(BGSPerkEntry* apPerkEntry)
{
    RemoveFirstEqual(PerkEntries, apPerkEntry);
    delete apPerkEntry;
}
}   // namespace f4m_140570e60

// @f4 0x140570ea0
namespace f4m_140570ea0 {
extern uint64_t DAT_145aa4388;
uint64_t FUN_14072c4f0(uint64_t, uint64_t, uint64_t);

void FUN_140570ea0(int64_t argument1)

{
  char value1;
  uint64_t *value2;
  
  value1 = *(char *)(argument1 + 0x5b);
  if (value1 != '\0') {
    value2 = *(uint64_t **)(argument1 + 0x60);
    do {
      if (value2 == (uint64_t *)0x0) {
        return;
      }
      if (*(short *)(value2 + 3) == 0x46) {
        value1 = (char)(FUN_14072c4f0((uint64_t)(value2),(uint64_t)(DAT_145aa4388),(uint64_t)(0)));
      }
      value2 = (uint64_t *)*value2;
    } while (value1 != '\0');
  }
  return;
}
}   // namespace f4m_140570ea0

// @f4 0x140570fa0
namespace f4m_140570fa0 {
struct CompareItem_140570fa0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20();
    uint8_t priority;   
    uint8_t subPriority; 
};

int FUN_140570fa0(CompareItem_140570fa0* a, CompareItem_140570fa0* b)
{
    if (a->priority < b->priority)
        return -1;
    if (a->priority > b->priority)
        return 1;
    if (a->subPriority > b->subPriority)
        return -1;
    if (a->subPriority < b->subPriority)
        return 1;
    int va = a->unk20();
    int vb = b->unk20();
    if (va < vb)
        return -1;
    va = a->unk20();
    vb = b->unk20();
    return va > vb ? 1 : 0;
}
}   // namespace f4m_140570fa0
