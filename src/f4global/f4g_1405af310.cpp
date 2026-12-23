#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"

// src: PC_PDB_2019 0x1405af310, Shared/TESForms/Character/TESNPC.cpp (names, layouts, local names).

class TESFile;
class TESNPC;
class TESPackage;
class TESFaction;
class TESGlobal;
class TESObjectARMO;
class BGSHeadPart;
class ActorValueInfo;
class CreatureSounds;

struct ACTOR_BASE_DATA
{
    unsigned iActorBaseFlags;
    short sXPValueOffset;
    unsigned short sLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    unsigned short usBaseDisposition;
    unsigned short sTemplateUseFlags;
    short sBleedoutOverride;
    short pad12;
    bool HasOwnFace() const { return ((iActorBaseFlags >> 2) & 1) != 0; }
};
// The record's layout before form version 0x47.
struct OldActorBaseData
{
    unsigned iActorBaseFlags;             // 0x00
    short sActionPointsOffset;            // 0x04
    short sXPValueOffset;                 // 0x06
    unsigned short sLevel;                // 0x08
    unsigned short usCalcLevelMin;        // 0x0a
    unsigned short usCalcLevelMax;        // 0x0c
    unsigned short usSpeedMultiplier;     // 0x0e
    unsigned short usBaseDisposition;     // 0x10
    unsigned short sTemplateUseFlags;     // 0x12
    short sHealthOffset;                  // 0x14
    short sBleedoutOverride;              // 0x16
};
struct AggroRadius { unsigned values[3]; };
struct AIDATA
{
    unsigned char cAggression;
    unsigned char cConfidence;
    unsigned char cEnergy;
    unsigned char cMorality;
    unsigned char cUnused;
    unsigned char cAssistance;
    unsigned char bAggroRadius;
    unsigned char pad07;
    AggroRadius uiAggroRadius;
    unsigned char bNoSlowApproach;
};
// The AI data before form version 0x1d.
struct OldAIData
{
    unsigned char cAggression;
    unsigned char cConfidence;
    unsigned char cEnergy;
    unsigned char cMorality;
    unsigned char cUnused;
    unsigned char cAssistance;
    unsigned char bAggroRadius;
    unsigned char pad07;
    AggroRadius uiAggroRadius;
};
struct NPC_DATA
{
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
    unsigned char pad07;
};
// The player skills data before form version 0x47.
struct OldNPCData
{
    unsigned char unused00[0x12];
    unsigned char skills[8];              // 0x12
    short sHealth;                        // 0x1a
    short sActionPoints;                  // 0x1c
    short pad1e;
    float fFarDistance;                   // 0x20
    unsigned char cGearedUpWeapons;       // 0x24
    unsigned char pad25[3];
};
struct FACTION_RANK { TESFaction* pFaction; char cRank; };
// The count and the form ID as the file has them; also cleared as one value.
union CONTAINER_OBJECT_FILE
{
    struct { int iCount; unsigned uiFormID; };
    uint64_t uiBits;
};


class ContainerItemExtra
{
public:
    ContainerItemExtra() throw();
    bool Load(TESFile* apFile);
private:
    unsigned char storage[0x18];
};
struct ContainerObject
{
    void* storage[2];
    ContainerItemExtra* pExtra;
};

// ---- maps
extern "C" unsigned char DAT_143715824[];      // the end marker of the transform map
extern "C" unsigned char DAT_143715828[];      // the end marker of the slider map
namespace BSCRC32 { void GenerateCRC(unsigned& crc, unsigned value, unsigned start); }

struct MorphPoint { float x, y, z; };
extern "C" const MorphPoint DAT_145c08da0;     // NiPoint3::ZERO
struct MorphTransform
{
    MorphTransform()
    {
        position.x = DAT_145c08da0.x; position.y = DAT_145c08da0.y; position.z = DAT_145c08da0.z;
        rotation.x = DAT_145c08da0.x; rotation.y = DAT_145c08da0.y; rotation.z = DAT_145c08da0.z;
        scale.x = DAT_145c08da0.x; scale.y = DAT_145c08da0.y; scale.z = DAT_145c08da0.z;
    }
    MorphPoint position, rotation, scale;
};
class BGSLocalizedString
{
public:
    BGSLocalizedString() throw();
    BGSLocalizedString(const BGSLocalizedString& other) { FUN_141b42770(other); }
    ~BGSLocalizedString() { FUN_141b427e0(); }
    BGSLocalizedString& operator=(const BGSLocalizedString& other) { FUN_141b42850(other); return *this; }
    void FUN_141b42770(const BGSLocalizedString&);
    void FUN_141b427e0();
    void FUN_141b42850(const BGSLocalizedString&);
    void* text;
};

inline unsigned HashKey(const unsigned& key)
{
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
}
struct NoOpPreviousValue {};

// A map from a number to a value: a power-of-two array of entries, chained by pointers.
template <class T> class ScatterTable
{
public:
    struct Entry
    {
        Entry(unsigned entryKey, const T& entryValue, Entry* next) : key(entryKey), value(entryValue), pNext(next) {}
        unsigned key;
        T value;
        Entry* pNext;
    };
    explicit ScatterTable(const void* end) : uiCapacity(0), uiFree(0), uiLastFree(0), pEnd(static_cast<Entry*>(const_cast<void*>(end))), pEntries(nullptr) {}
    // Uses a free home slot, the key's own entry or a chained entry; false when the table is full.
    __forceinline bool Insert(Entry* entries, unsigned hash, const unsigned& key, const T& value)
    {
        if (!entries)
            return false;
        Entry* const home = entries + (hash & (uiCapacity - 1));
        if (!home->pNext) {
            new (home) Entry(key, value, pEnd);
            --uiFree;
            return true;
        }
        for (Entry* entry = home; entry != pEnd; entry = entry->pNext) {
            if (entry->key == key) {
                entry->value = value;
                return true;
            }
        }
        Entry* const spare = GetNewEntry(*this, entries);
        if (!spare)
            return false;
        Entry* previous = entries + (HashKey(home->key) & (uiCapacity - 1));
        if (previous == home) {
            new (spare) Entry(key, value, home->pNext);
            home->pNext = spare;
        } else {
            while (previous->pNext != home)
                previous = previous->pNext;
            memcpy_s(spare, sizeof(Entry), home, sizeof(Entry));
            previous->pNext = spare;
            new (home) Entry(key, value, pEnd);
        }
        return true;
    }
    __forceinline void SetAt(const unsigned& key, const T& value)
    {
        NoOpPreviousValue previousValue;
        const unsigned hash = HashKey(key);
        while (!InsertEntry(*this, pEntries, hash, key, value, previousValue))
            Rehash(*this);
    }
    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* entry = pEntries;
            for (unsigned remaining = uiCapacity; remaining; ++entry) {
                --remaining;
                if (entry->pNext) {
                    DestroyEntry(entry->key, entry->value);
                    entry->pNext = nullptr;
                }
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }
    unsigned pad0;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pEnd;
    void* pad18;
    Entry* pEntries;
};
typedef ScatterTable<float> FloatTable;
typedef ScatterTable<MorphTransform> TransformTable;
typedef ScatterTable<BGSLocalizedString> TextTable;

extern "C" FloatTable::Entry* FUN_1405cff30(FloatTable*, FloatTable::Entry*);
extern "C" TransformTable::Entry* FUN_1405cff80(TransformTable*, TransformTable::Entry*);
extern "C" void FUN_1405d1450(FloatTable*);
extern "C" void FUN_1405d1560(TransformTable*);
extern "C" void FUN_14032ca90(TextTable*);
extern "C" void FUN_1405d0a20(unsigned*, float*);
inline FloatTable::Entry* GetNewEntry(FloatTable& table, FloatTable::Entry* entries) { return FUN_1405cff30(&table, entries); }
inline TransformTable::Entry* GetNewEntry(TransformTable& table, TransformTable::Entry* entries) { return FUN_1405cff80(&table, entries); }
// Searches backwards from the last entry given out.
__forceinline TextTable::Entry* GetNewEntry(TextTable& table, TextTable::Entry* entries)
{
    if (!table.uiFree)
        return nullptr;
    TextTable::Entry* entry;
    do {
        table.uiLastFree = (table.uiCapacity - 1) & (table.uiLastFree - 1);
        entry = entries + table.uiLastFree;
    } while (entry->pNext);
    --table.uiFree;
    return entry;
}
inline void Rehash(FloatTable& table) { FUN_1405d1450(&table); }
inline void Rehash(TransformTable& table) { FUN_1405d1560(&table); }
inline void Rehash(TextTable& table) { FUN_14032ca90(&table); }
inline void DestroyEntry(unsigned& key, float& value) { FUN_1405d0a20(&key, &value); }

extern "C" bool FUN_1405c9a50(FloatTable* table, FloatTable::Entry* entries, unsigned hash, const unsigned& key, const float& value, NoOpPreviousValue&) { return table->Insert(entries, hash, key, value); }
extern "C" bool FUN_1405c9bc0(TransformTable* table, TransformTable::Entry* entries, unsigned hash, const unsigned& key, const MorphTransform& value, NoOpPreviousValue&) { return table->Insert(entries, hash, key, value); }
extern "C" bool FUN_14032aba0(TextTable* table, TextTable::Entry* entries, unsigned hash, const unsigned& key, const BGSLocalizedString& value, NoOpPreviousValue&) { return table->Insert(entries, hash, key, value); }
inline bool InsertEntry(FloatTable& table, FloatTable::Entry* entries, unsigned hash, const unsigned& key, const float& value, NoOpPreviousValue& previous) { return FUN_1405c9a50(&table, entries, hash, key, value, previous); }
inline bool InsertEntry(TransformTable& table, TransformTable::Entry* entries, unsigned hash, const unsigned& key, const MorphTransform& value, NoOpPreviousValue& previous) { return FUN_1405c9bc0(&table, entries, hash, key, value, previous); }
inline bool InsertEntry(TextTable& table, TextTable::Entry* entries, unsigned hash, const unsigned& key, const BGSLocalizedString& value, NoOpPreviousValue& previous) { return FUN_14032aba0(&table, entries, hash, key, value, previous); }

struct MapHeader { uint64_t unused; };
class FloatMap : public MapHeader, public FloatTable { public: FloatMap() : FloatTable(DAT_143715828) {} };
class TransformMap : public MapHeader, public TransformTable { public: TransformMap() : TransformTable(DAT_143715824) {} };
extern "C" TextTable DAT_1437153a0;            // the activation texts of the actors

__forceinline void ResetMap(FloatMap*& map)
{
    if (map)
        map->Clear();
    else
        map = new FloatMap();
}

struct TintEntry;
class TintEntries : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline TintEntries() throw() { Clear(); size = 0; }
    void Clear() { if (data) size = 0; }
    void FUN_1402a45b0(TintEntry*, void*);   // Add
};

class BGSPropertySheet
{
public:
    void FUN_140054d90(const ActorValueInfo&, float);   // SetPropertyValue
    void FUN_140054e20(TESFile*);                       // Load
    void* storage[3];
};

// ---- the form
struct TESActorBaseData
{
    void* vftable;
    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESForm* pDeathItem;
    void* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    unsigned char FactionsA[0x18];
};
struct HeadPartPointer
{
    BGSHeadPart* pPart;
    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

class TESNPC : public TESForm
{
public:
    virtual bool Load(TESFile* apFile);

    struct HeadRelatedData
    {
        HeadRelatedData() : pHairColor(nullptr), pFacialHairColor(nullptr), pFaceDetails(nullptr) {}
        TESForm* pHairColor;
        TESForm* pFacialHairColor;
        TESForm* pFaceDetails;
    };
    __forceinline void SetHairColor(const unsigned& formID)
    {
        if (formID && !pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData();
        if (pHeadRelatedData)
            pHeadRelatedData->pHairColor = reinterpret_cast<TESForm*>(static_cast<uintptr_t>(formID));
    }
    __forceinline void SetFacialHairColor(const unsigned& formID)
    {
        if (formID && !pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData();
        if (pHeadRelatedData)
            pHeadRelatedData->pFacialHairColor = reinterpret_cast<TESForm*>(static_cast<uintptr_t>(formID));
    }
    __forceinline void SetFaceDetails(const unsigned& formID)
    {
        if (formID && !pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData();
        if (pHeadRelatedData)
            pHeadRelatedData->pFaceDetails = reinterpret_cast<TESForm*>(static_cast<uintptr_t>(formID));
    }
    void SetCombatStyle(TESForm* form)
    {
        typedef void (*Function)(TESNPC*, TESForm*);
        (*reinterpret_cast<Function* const*>(this))[0x348 / 8](this, form);
    }
    __forceinline bool UsesOwnTints(TESFile* apFile) const;

    unsigned char boundObjectData[0x48];
    TESActorBaseData actorBaseData;       // 0x068
    unsigned char container[0x18];        // 0x0d0
    unsigned char spellList[0x10];        // 0x0e8
    unsigned char aiForm[0x28];           // 0x0f8
    unsigned char fullName[0x10];         // 0x120
    unsigned char actorValueOwner[8];     // 0x130
    unsigned char destructible[0x10];     // 0x138
    void* skinTable;                      // 0x148
    void* pFormSkin;                      // 0x150
    unsigned char keywords[0x20];         // 0x158
    unsigned char attackData[0x10];       // 0x178
    unsigned char perks[0x18];            // 0x188
    BGSPropertySheet properties;         // 0x1a0
    void* pFormRace;                      // 0x1b8
    unsigned char overridePack[0x38];     // 0x1c0
    void* forcedLocRefTable;              // 0x1f8
    void* forcedLocRefForm;               // 0x200
    void* nativeTerminalTable;            // 0x208
    void* nativeTerminalForm;             // 0x210
    void* eventSink;                      // 0x218
    unsigned char attachParents[0x18];    // 0x220
    NPC_DATA data;                        // 0x238
    void* pCl;                            // 0x240
    HeadRelatedData* pHeadRelatedData;    // 0x248
    void* pGiftFilter;                    // 0x250
    void* pCombatStyle;                   // 0x258
    unsigned iFileOffset;                 // 0x260
    void* pOriginalRace;                  // 0x268
    TESNPC* pFaceNPC;                     // 0x270
    float fMorphWeightX;                  // 0x278
    float fMorphWeightY;                  // 0x27c
    float fMorphWeightZ;                  // 0x280
    float fHeight;                        // 0x284
    float fHeightMax;                     // 0x288
    CreatureSounds* pCreatureSounds;      // 0x290
    void* ShortName;                      // 0x298
    TESObjectARMO* pFarSkin;              // 0x2a0
    void* pPowerArmorFurn;                // 0x2a8
    void* pDefOutfit;                     // 0x2b0
    void* pSleepOutfit;                   // 0x2b8
    void* pDefaultPackList;               // 0x2c0
    TESFaction* pCrimeFaction;            // 0x2c8
    HeadPartPointer* pHeadPartsA;         // 0x2d0
    void* pMorphRegionSliderValuesA;      // 0x2d8
    TransformMap* pFacialBoneRegionSliderValues; // 0x2e0
    unsigned char uiNumHeadParts;         // 0x2e8
    unsigned char ucSoundLevel;           // 0x2e9
    unsigned char uiBodyTintColorR;       // 0x2ea
    unsigned char uiBodyTintColorG;       // 0x2eb
    unsigned char uiBodyTintColorB;       // 0x2ec
    unsigned char uiBodyTintColorA;       // 0x2ed
    void* pRelationshipA;                 // 0x2f0
    FloatMap* pMorphSliderValues;         // 0x2f8
    TintEntries* pTintingData;            // 0x300
};
static_assert(sizeof(TESNPC) == 0x308, "TESNPC layout");
static_assert(sizeof(FloatMap) == 0x30, "map layout");

class TESFile
{
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    unsigned char GetCompileIndex();
    bool GetChunkData(void* destination, unsigned size);

    unsigned char state[0x70];
    char fileName[260];                   // 0x070
    unsigned char gap174[0x13c];
    unsigned short version;               // 0x2b0
    unsigned char gap2b2[6];
    unsigned chunkSize;                   // 0x2b8
    unsigned fileSize;                    // 0x2bc
    unsigned recordOffset;                // 0x2c0
};

// The player, as far as this function knows it.
class PlayerReference
{
public:
    void SetObjectReference(TESNPC* form)
    {
        typedef void (*Function)(PlayerReference*, TESNPC*);
        (*reinterpret_cast<Function* const*>(this))[0x550 / 8](this, form);
    }
    unsigned char storage[0xe0];
    void* pObjectReference;               // 0x0e0
};

extern "C" __declspec(thread) unsigned DAT_146a8c9c0;
extern "C" bool DAT_143733ce0;
extern "C" TintEntry* DAT_1459daf50;           // the tint entry being read
extern "C" ContainerObject* DAT_1459daf58;     // the container entry being read
extern "C" PlayerReference* DAT_145aa4388;


extern "C" void FUN_140154520(TESNPC*, TESFile*);
extern "C" void FUN_140153d70(TESNPC*, bool);
extern "C" bool FUN_14292bbe0(const char*);
extern "C" void* FUN_14006b1f0();
extern "C" bool FUN_1405c8360(TESFile*, unsigned, FloatMap*);
extern "C" bool FUN_1405c8620(TESFile*, TintEntry*);
extern "C" bool FUN_1405c85a0(TESFile*, MorphTransform&);
extern "C" bool FUN_1405c86a0(TESFile*, void*&);
extern "C" void* FUN_140154b60(TESNPC*, unsigned);
extern "C" void FUN_1401523a0(TESNPC*, TESFile*, void*, unsigned);
extern "C" void FUN_140154230(TESNPC*, TESFile*);
extern "C" void FUN_1401544d0(TESNPC*, TESFile*);
extern "C" void FUN_140139650(void*, TESFile*);
extern "C" void FUN_140159870(void*, TESFile*);
extern "C" void FUN_14014cf40(void*, TESPackage*);
extern "C" void FUN_14014ccd0(void*, AIDATA*);
extern "C" void FUN_140149ad0(TESActorBaseData*, TESFaction*, char);
extern "C" bool FUN_140167830(void*, TESForm*);
extern "C" void FUN_1405ce8b0(void*, unsigned);
extern "C" void FUN_1401b30b0(void*, TESFile*);
extern "C" CreatureSounds* FUN_1405c0fc0(TESNPC*);
extern "C" bool FUN_1405a1880(CreatureSounds*, TESFile*, bool&);
extern "C" void FUN_1405b4c30(TESNPC*, float);
extern "C" void FUN_1405c0ef0(TESNPC*, TESNPC*);
extern "C" void FUN_1405bfec0(TESNPC*, unsigned, float);
extern "C" TintEntry* FUN_1402a5750(unsigned);
extern "C" void FUN_140319620(void*, unsigned);
extern "C" ContainerObject* FUN_14014eba0(void*, const CONTAINER_OBJECT_FILE&);
extern "C" void FUN_140051400(BGSMod::Template::Items*, TESFile*);
extern "C" void FUN_140138210(void*, TESNPC*, TESFile*);
extern "C" void FUN_140146500(void*, TESFile*);
extern "C" void FUN_1401410d0(void*, TESFile*);
extern "C" void FUN_140145b20(void*, TESFile*);
extern "C" void FUN_140047620(void*, TESFile*, TESNPC*);
extern "C" void* FUN_140042ee0(size_t);

// An actor value form, as far as this function knows it.
class ActorValueInfo : public TESForm
{
public:
    bool IsUnused() const { return ((uiFlags >> 1) & 1) != 0; }
    unsigned char storage[0x14c];
    unsigned uiFlags;                     // 0x16c
    unsigned uiType;                      // 0x170
};
struct FormList { TESForm** pForms; uint64_t uiCapacity; unsigned uiCount; };
struct FormLists { unsigned char storage[0x68]; FormList lists[1]; };
extern "C" FormLists* DAT_1458cf080;           // the data handler

// Copies the skills of an old record, in the order of their forms.
struct SkillSetter
{
    SkillSetter(TESNPC* npc, const OldNPCData& oldData, unsigned& skill) : pNPC(npc), pData(&oldData), pSkill(&skill) {}
    void operator()(const ActorValueInfo& info) const { pNPC->properties.FUN_140054d90(info, static_cast<float>(pData->skills[(*pSkill)++])); }
    TESNPC* pNPC;
    const OldNPCData* pData;
    unsigned* pSkill;
};
template <class T> struct ActorValueVisitor { const unsigned* pType; const T* pVisitor; };
extern "C" void FUN_1405c6b60(FormLists* handler, int formType, const ActorValueVisitor<SkillSetter>& visitor)
{
    const FormList& list = handler->lists[formType];
    TESForm** const first = list.uiCount ? list.pForms : nullptr;
    TESForm** const last = list.uiCount ? list.pForms + list.uiCount : nullptr;
    for (TESForm** form = first; form != last; ++form) {
        if (const ActorValueInfo* info = static_cast<const ActorValueInfo*>(*form)) {
            const unsigned type = *visitor.pType;
            if ((type == 10 || info->uiType == type) && !info->IsUnused())
                (*visitor.pVisitor)(*info);
        }
    }
}
inline void ForEachActorValue(unsigned type, const SkillSetter& visitor)
{
    const ActorValueVisitor<SkillSetter> forms = { &type, &visitor };
    FUN_1405c6b60(DAT_1458cf080, 0x62, forms);
}

// A chunk read into scrap memory and then field by field.
class ChunkStream
{
public:
    explicit ChunkStream(unsigned size) : uiSize(size) { FUN_141b47f50(); }
    ~ChunkStream() { FUN_141b47fb0(); }
    void FUN_141b47f50();
    void FUN_141b47fb0();
    void* pData;
    unsigned uiSize;
    unsigned pad0c;
    void* pRead;
    unsigned short usVersion;
};
extern "C" void FUN_1405a44b0(FACTION_RANK&, const ChunkStream&);
__forceinline bool GetChunkDataStructStream(TESFile* apFile, FACTION_RANK& destination)
{
    ChunkStream stream(apFile->chunkSize);
    stream.pRead = stream.pData;
    stream.usVersion = apFile->version;
    if (!apFile->GetChunkData(stream.pData, stream.uiSize))
        return false;
    FUN_1405a44b0(destination, stream);
    return true;
}

__forceinline bool TESNPC::UsesOwnTints(TESFile* apFile) const
{
    return actorBaseData.actorData.HasOwnFace() || !DAT_143733ce0
        || (apFile->GetCompileIndex() && !FUN_14292bbe0(apFile->fileName));
}

class HeadPartScrap : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    explicit HeadPartScrap(unsigned count)
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(BGSHeadPart*));
    }
    ~HeadPartScrap()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void Add(BGSHeadPart* const& part)
    {
        const unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(BGSHeadPart*));
        new (static_cast<BGSHeadPart**>(data) + index) BGSHeadPart*(part);
    }
};

// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

inline const ActorValueInfo& QActorValue(unsigned offset)
{
    return **reinterpret_cast<const ActorValueInfo* const*>(static_cast<const unsigned char*>(FUN_14006b1f0()) + offset);
}
template <class T> inline T* AsPointer(unsigned formID) { return reinterpret_cast<T*>(static_cast<uintptr_t>(formID)); }

inline bool IsNearlyEqual(float left, float right, float tolerance)
{
    if (left > right)
        return left - right < tolerance;
    return right - left < tolerance;
}

bool TESNPC::Load(TESFile* apFile)
{
    if (static_cast<unsigned char>(apFile->GetTESForm()) != 45)
        return false;

    iFileOffset = apFile->recordOffset;
    FUN_140154520(this, apFile);
    FUN_140153d70(this, false);

    bool persist = false;
    HeadPartScrap tempHeadPartsA(8);
    for (unsigned chunk = apFile->GetTESChunk(); chunk; chunk = apFile->GetTESChunk()) {
        bool bskipChunkAdvance = false;
        switch (static_cast<int>(chunk)) {
        case '0MAN': case '1MAN': case '2MAN': case '3MAN':
            if (!persist)
                persist = true;
            break;
        case '4MAN':
            apFile->GetChunkData(&fHeightMax, sizeof(fHeightMax));
            if (fHeightMax == 0.0f)
                fHeightMax = 1.0f;
            if (fHeightMax < fHeight)
                fHeight = fHeightMax;
            break;
        case '6MAN':
            apFile->GetChunkData(&fHeight, sizeof(fHeight));
            if (fHeight == 0.0f)
                fHeight = 1.0f;
            if (fHeight > fHeightMax)
                fHeightMax = fHeight;
            break;
        case '8MAN':
        {
            unsigned itemp;
            apFile->GetChunkData(&itemp, sizeof(itemp));
            unsigned char level = static_cast<unsigned char>(itemp);
            if (itemp >= 5)
                level = 1;
            ucSoundLevel = level;
            break;
        }
        case '9MAN':
        {
            float pmorphSliderValuesA[19];
            apFile->GetChunkData(pmorphSliderValuesA, sizeof(pmorphSliderValuesA));
            ResetMap(pMorphSliderValues);
            for (unsigned i = 0; i < 19; ++i)
                pMorphSliderValues->SetAt(i, pmorphSliderValuesA[i]);
            break;
        }
        case 'ATAD':
            FUN_1401523a0(this, apFile, 0, 0);
            break;
        case 'DAEH':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            tempHeadPartsA.Add(AsPointer<BGSHeadPart>(iid));
            break;
        }
        case 'CPTL':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            actorBaseData.pLegendChance = AsPointer<TESGlobal>(iid);
            break;
        }
        case 'ATPT':
        {
            if (!actorBaseData.ppTemplateFormA)
                actorBaseData.ppTemplateFormA = static_cast<TESForm**>(FUN_140042ee0(13 * sizeof(TESForm*)));
            unsigned uiIDA[13];
            apFile->GetChunkData(uiIDA, sizeof(uiIDA));
            for (unsigned i = 0; i < 13; ++i)
                actorBaseData.ppTemplateFormA[i] = AsPointer<TESForm>(uiIDA[i]);
            break;
        }
        case 'DAMV':
            FUN_140154230(this, apFile);
            break;
        case 'DIDE':
        {
            MemoryContextScope context(98);
            MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
            char* name = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(name, apFile->chunkSize);
            SetFormEditorID(name);
            break;
        }
        case 'DIKP':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            FUN_14014cf40(aiForm, AsPointer<TESPackage>(uiid));
            break;
        }
        case 'CMAD': case 'TSED': case 'DTSD':
            FUN_140139650(destructible, apFile);
            break;
        case 'DNET':
            if (UsesOwnTints(apFile)) {
                if (DAT_1459daf50)
                    FUN_1405c8620(apFile, DAT_1459daf50);
            }
            break;
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'FLCH':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            SetHairColor(uiid);
            break;
        }
        case 'FLCB':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            SetFacialHairColor(uiid);
            break;
        }
        case 'FIRC':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pCrimeFaction = AsPointer<TESFaction>(uiid);
            break;
        }
        case 'H2SC':
            if (CreatureSounds* sounds = FUN_1405c0fc0(this))
                FUN_1405a1880(sounds, apFile, bskipChunkAdvance);
            break;
        case 'KCTV':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            actorBaseData.pVoiceType = AsPointer<void>(iid);
            break;
        }
        case 'ITET':
            if (UsesOwnTints(apFile)) {
                unsigned uiheader = 0;
                apFile->GetChunkData(&uiheader, sizeof(uiheader));
                TintEntry* entry = FUN_1402a5750(uiheader);
                if (!pTintingData) {
                    DAT_1459daf50 = entry;
                    TintEntries* const created = new TintEntries();
                    entry = DAT_1459daf50;
                    pTintingData = created;
                } else {
                    DAT_1459daf50 = entry;
                }
                pTintingData->FUN_1402a45b0(entry, nullptr);
            }
            break;
        case 'IRMF':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            apFile->NextChunk();
            MorphTransform ktransform;
            FUN_1405c85a0(apFile, ktransform);
            if (!pFacialBoneRegionSliderValues)
                pFacialBoneRegionSliderValues = new TransformMap();
            pFacialBoneRegionSliderValues->SetAt(uiid, ktransform);
            break;
        }
        case 'KDSM':
            ResetMap(pMorphSliderValues);
            FUN_1405c8360(apFile, 0x5644534d, pMorphSliderValues);
            break;
        case 'LLUF':
            FUN_140159870(fullName, apFile);
            break;
        case 'MANA':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pFarSkin = AsPointer<TESObjectARMO>(uiid);
            break;
        }
        case 'MANS':
        {
            FACTION_RANK temp;
            memset(&temp, 0, sizeof(temp));
            GetChunkDataStructStream(apFile, temp);
            FUN_140149ad0(&actorBaseData, temp.pFaction, temp.cRank);
            break;
        }
        case 'MANI':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            actorBaseData.pDeathItem = AsPointer<TESForm>(uiid);
            break;
        }
        case 'MANR':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pFormRace = AsPointer<void>(uiid);
            break;
        }
        case 'MANW':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pFormSkin = AsPointer<void>(uiid);
            break;
        }
        case 'MAND':
            if (apFile->version < 0x47) {
                OldNPCData olddata;
                apFile->GetChunkData(&olddata, sizeof(olddata));
                data.sAutoCalcHealth = olddata.sHealth;
                data.sAutoCalcActionPoints = olddata.sActionPoints;
                float farDistance = olddata.fFarDistance;
                if (farDistance >= 65535.0f)
                    farDistance = 65535.0f;
                data.usFarDistance = static_cast<unsigned short>(farDistance);
                data.cGearedUpWeapons = olddata.cGearedUpWeapons;
                unsigned skill = 0;
                ForEachActorValue(1, SkillSetter(this, olddata, skill));
                properties.FUN_140054d90(QActorValue(0xd8), static_cast<float>(olddata.sHealth));
                properties.FUN_140054d90(QActorValue(8), static_cast<float>(olddata.sActionPoints));
            } else {
                apFile->GetChunkData(&data, sizeof(data));
            }
            break;
        case 'MANP':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            tempHeadPartsA.Add(AsPointer<BGSHeadPart>(iid));
            break;
        }
        case 'MANE':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            tempHeadPartsA.Add(AsPointer<BGSHeadPart>(iid));
            break;
        }
        case 'MANQ':
        {
            float pcolorsA[4];
            apFile->GetChunkData(pcolorsA, sizeof(pcolorsA));
            uiBodyTintColorR = static_cast<unsigned char>(pcolorsA[0] * 255.0f);
            uiBodyTintColorG = static_cast<unsigned char>(pcolorsA[1] * 255.0f);
            uiBodyTintColorB = static_cast<unsigned char>(pcolorsA[2] * 255.0f);
            uiBodyTintColorA = static_cast<unsigned char>(pcolorsA[3] * 255.0f);
            break;
        }
        case 'MANC':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pCl = AsPointer<void>(uiid);
            break;
        }
        case 'MANZ':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            SetCombatStyle(AsPointer<TESForm>(iid));
            break;
        }
        case 'MANG':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            pGiftFilter = AsPointer<void>(iid);
            break;
        }
        case 'MANF':
            if (apFile->chunkSize >= 2) {
                unsigned short itempint;
                apFile->GetChunkData(&itempint, sizeof(itempint));
            }
            break;
        case 'MRTN':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            nativeTerminalForm = AsPointer<void>(uiid);
            break;
        }
        case 'OLPS':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            FUN_140167830(spellList, AsPointer<TESForm>(uiid));
            break;
        }
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        case 'NRFP':
            FUN_1405c86a0(apFile, pPowerArmorFurn);
            break;
        case 'NIMF':
        {
            float intensity = 1.0f;
            apFile->GetChunkData(&intensity, sizeof(intensity));
            FUN_1405b4c30(this, intensity);
            break;
        }
        case 'DKTA': case 'SKTA': case 'TKTA': case 'WKTA': case 'RKTA':
            FUN_140138210(attackData, this, apFile);
            break;
        case 'RCSC':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            FUN_1405c0ef0(this, AsPointer<TESNPC>(uiid));
            break;
        }
        case 'PYTF':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            forcedLocRefForm = AsPointer<void>(uiid);
            break;
        }
        case 'PCTS':
            FUN_1401544d0(this, apFile);
            break;
        case 'LPCF': case 'RLCR': case 'ROCE': case 'ROCO': case 'ROPS': case 'ROWG':
            FUN_140145b20(overridePack, apFile);
            break;
        case 'DGPA': case 'RPPA':
            FUN_140047620(attachParents, apFile, this);
            break;
        case 'DEOC': case 'OTNC': case 'TCOC':
        {
            MemoryContextScope context(98);
            switch (static_cast<int>(apFile->GetTESChunk())) {
            case 'TCOC':
            {
                unsigned uicount = 0;
                apFile->GetChunkData(&uicount, sizeof(uicount));
                if (uicount)
                    FUN_140319620(FUN_140154b60(this, 'TNCC'), uicount);
                break;
            }
            case 'OTNC':
            {
                CONTAINER_OBJECT_FILE cfile;
                memset(&cfile, 0, sizeof(cfile));
                apFile->GetChunkData(&cfile, sizeof(cfile));
                DAT_1459daf58 = FUN_14014eba0(FUN_140154b60(this, 'TNCC'), cfile);
                break;
            }
            case 'DEOC':
                if (DAT_1459daf58) {
                    DAT_1459daf58->pExtra = new ContainerItemExtra();
                    DAT_1459daf58->pExtra->Load(apFile);
                    DAT_1459daf58 = nullptr;
                }
                break;
            }
            break;
        }
        case 'SPRP':
            properties.FUN_140054e20(apFile);
            break;
        case 'SBCA':
            if (apFile->version < 0x47) {
                OldActorBaseData oldData;
                apFile->GetChunkData(&oldData, sizeof(oldData));
                actorBaseData.actorData.iActorBaseFlags = oldData.iActorBaseFlags;
                actorBaseData.actorData.sBleedoutOverride = oldData.sBleedoutOverride;
                actorBaseData.actorData.sLevel = oldData.sLevel;
                actorBaseData.actorData.sTemplateUseFlags = oldData.sTemplateUseFlags;
                actorBaseData.actorData.sXPValueOffset = oldData.sXPValueOffset;
                actorBaseData.actorData.usBaseDisposition = oldData.usBaseDisposition;
                actorBaseData.actorData.usCalcLevelMax = oldData.usCalcLevelMax;
                actorBaseData.actorData.usCalcLevelMin = oldData.usCalcLevelMin;
                properties.FUN_140054d90(QActorValue(0xd8), static_cast<float>(oldData.sHealthOffset));
                properties.FUN_140054d90(QActorValue(8), static_cast<float>(oldData.sActionPointsOffset));
                properties.FUN_140054d90(QActorValue(0x238), static_cast<float>(oldData.usSpeedMultiplier));
            } else {
                apFile->GetChunkData(&actorBaseData.actorData, sizeof(actorBaseData.actorData));
            }
            break;
        case 'TCPS':
        {
            unsigned uicount = 0;
            apFile->GetChunkData(&uicount, sizeof(uicount));
            if (uicount)
                FUN_1405ce8b0(spellList, uicount);
            break;
        }
        case 'TGWM':
            apFile->GetChunkData(&fMorphWeightX, 12);
            break;
        case 'TFOS':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pSleepOutfit = AsPointer<void>(uiid);
            break;
        }
        case 'TFOD':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pDefOutfit = AsPointer<void>(uiid);
            break;
        }
        case 'TDIA':
        {
            AIDATA kAIData;
            if (apFile->version < 0x1d) {
                OldAIData olddata;
                apFile->GetChunkData(&olddata, sizeof(olddata));
                kAIData.cAggression = olddata.cAggression;
                kAIData.cConfidence = olddata.cConfidence;
                kAIData.cEnergy = olddata.cEnergy;
                kAIData.cMorality = olddata.cMorality;
                kAIData.cUnused = olddata.cUnused;
                kAIData.cAssistance = olddata.cAssistance;
                kAIData.bAggroRadius = olddata.bAggroRadius;
                kAIData.uiAggroRadius = olddata.uiAggroRadius;
            } else {
                apFile->GetChunkData(&kAIData, sizeof(kAIData));
            }
            if (apFile->version < 4 && kAIData.cAggression > 1)
                ++kAIData.cAggression;
            if (apFile->version < 6) {
                switch (kAIData.cAggression) {
                case 1:
                    kAIData.cAggression = 0;
                    kAIData.cAssistance = 1;
                    break;
                case 2:
                    kAIData.cAggression = 1;
                    kAIData.cAssistance = 1;
                    break;
                case 3:
                    kAIData.cAggression = 1;
                    kAIData.cAssistance = 2;
                    break;
                case 4:
                    kAIData.cAggression = 2;
                    kAIData.cAssistance = 2;
                    break;
                case 5:
                    kAIData.cAggression = 3;
                    // fall through
                case 0:
                    kAIData.cAssistance = 0;
                    break;
                }
            }
            if (apFile->version < 7)
                kAIData.cConfidence = 4 - kAIData.cConfidence;
            if (apFile->version < 0x21) {
                kAIData.uiAggroRadius.values[1] = kAIData.uiAggroRadius.values[0];
                kAIData.uiAggroRadius.values[2] = kAIData.uiAggroRadius.values[0] >> 2;
                kAIData.uiAggroRadius.values[0] = 0;
            }
            FUN_14014ccd0(aiForm, &kAIData);
            break;
        }
        case 'TPTL':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            actorBaseData.pLegendTemplate = AsPointer<TESForm>(iid);
            break;
        }
        case 'TLPT':
        {
            unsigned iid;
            apFile->GetChunkData(&iid, sizeof(iid));
            actorBaseData.pBaseTemplateForm = AsPointer<TESForm>(iid);
            break;
        }
        case 'TLPD':
        {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            pDefaultPackList = AsPointer<void>(uiid);
            break;
        }
        case 'ETBO': case 'LMBO': case 'TLBO':
            if (BGSMod::Template::Items* items = GetObjectTemplate())
                FUN_140051400(items, apFile);
            break;
        case 'TRHS':
            FUN_1401b30b0(&ShortName, apFile);
            break;
        case 'VSRM':
        {
            float fvalues[5];
            apFile->GetChunkData(fvalues, sizeof(fvalues));
            for (unsigned i = 0; i < 5; ++i)
                FUN_1405bfec0(this, i, fvalues[i]);
            break;
        }
        case 'TWXM':
        {
            float maxMorphWeightDeprecated[3];
            apFile->GetChunkData(maxMorphWeightDeprecated, sizeof(maxMorphWeightDeprecated));
            if (!IsNearlyEqual(fMorphWeightX, maxMorphWeightDeprecated[0], 0.001f))
                fMorphWeightX = FLT_MAX;
            if (!IsNearlyEqual(fMorphWeightY, maxMorphWeightDeprecated[1], 0.001f))
                fMorphWeightY = FLT_MAX;
            if (!IsNearlyEqual(fMorphWeightZ, maxMorphWeightDeprecated[2], 0.001f))
                fMorphWeightZ = FLT_MAX;
            break;
        }
        case 'TSTF':
        {
            unsigned uiid;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            SetFaceDetails(uiid);
            break;
        }
        case 'ZKRP':
            FUN_140146500(perks, apFile);
            break;
        case 'ZISK':
            FUN_1401410d0(keywords, apFile);
            break;
        case 'XTTA':
        {
            BGSLocalizedString text;
            FUN_1401b30b0(&text, apFile);
            const unsigned formID = iFormID;
            DAT_1437153a0.SetAt(formID, text);
            break;
        }
        }
        if (!bskipChunkAdvance && !apFile->NextChunk())
            break;
    }

    HeadPartPointer* const oldParts = pHeadPartsA;
    unsigned partCount = uiNumHeadParts;
    if (oldParts) {
        delete[] oldParts;
        pHeadPartsA = nullptr;
        partCount = 0;
    }
    uiNumHeadParts = static_cast<unsigned char>(partCount);
    const unsigned char count = static_cast<unsigned char>(tempHeadPartsA.size);
    if (count) {
        uiNumHeadParts = count;
        pHeadPartsA = new HeadPartPointer[count];
        for (unsigned i = 0; i < count; ++i)
            pHeadPartsA[i].pPart = *(static_cast<BGSHeadPart**>(tempHeadPartsA.data) + i);
    }

    if (iFormID == 7 && DAT_145aa4388 && !DAT_145aa4388->pObjectReference)
        DAT_145aa4388->SetObjectReference(this);
    return true;
}
