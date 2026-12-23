// src/f4staging/f4blk_140600000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140604020
namespace f4m_140604020 {
struct FlagsHolder_140604020 {
    uint8_t unk00[0x5f0];
    int flags;
};

bool FUN_140604020(const FlagsHolder_140604020* holder, int bit)
{
    return (holder->flags & (1 << bit)) != 0;
}
}   // namespace f4m_140604020

// @f4 0x140604140
namespace f4m_140604140 {
// The result of a ForEach functor: kContinue keeps iterating, kStop ends the pass.
namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSCharacterTint {
    namespace Template {
        class Entry;       // an entry of the tint template (has Name, ChargenConditions, eSlot, usUniqueID)
        class Group;       // the entries of one slot group
        class Groups;      // the template itself: the BSTArray<Group*> with AddGroup / GetFirstEntryForSlot
    }
}

// The two nested lambdas of GetTintingTemplateEntryByID, by what they capture (their closure types have no name):
// the inner one looks an entry up by ID and remembers it, the outer one runs it over a group and reports eResult.
struct FindEntryByIDFunctor {
    unsigned short* pusID;                           // the ID looked for
    BGSCharacterTint::Template::Entry** ppEntry;      // the entry found (null while not found)
};
struct ForEachGroupFunctor {
    BSContainer::ForEachResult* peResult;
    FindEntryByIDFunctor* pFindEntry;
};

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>::ForEach<lambda> (the functor is taken by reference)
BSContainer::ForEachResult FUN_14060a0a0(BGSCharacterTint::Template::Groups* apGroups, ForEachGroupFunctor& arFunctor);

// src: PC_PDB_2019 (class layout); TESForm at 0, then nine more bases up to 0xC0 (TESFullName, TESDescription,
// TESSpellList, BGSSkinForm, BGSBipedObjectForm, BGSKeywordForm, BGSAttackDataForm, BGSPropertySheet,
// BGSPreloadable) and the race's own data. Members whose type is not in include/ yet keep their size under their
// own name.
class TESRace : public TESForm
{
public:
    struct FaceRelatedData;

    BGSCharacterTint::Template::Entry* GetTintingTemplateEntryByID(unsigned short ausID) const;

private:
    unsigned char tesFullName[16];                                       // 0x020  TESFullName (base)
    unsigned char tesDescription[24];                                    // 0x030  TESDescription (base)
    unsigned char tesspellList[16];                                      // 0x048  TESSpellList (base)
    unsigned char bgsSkinForm[16];                                       // 0x058  BGSSkinForm (base)
    unsigned char bgsBipedObjectForm[16];                                // 0x068  BGSBipedObjectForm (base)
    unsigned char bgsKeywordForm[32];                                    // 0x078  BGSKeywordForm (base)
    unsigned char bgsAttackDataForm[16];                                 // 0x098  BGSAttackDataForm (base)
    unsigned char bgsPropertySheet[16];                                  // 0x0A8  BGSPropertySheet (base)
    unsigned char bgsPreloadable[8];                                     // 0x0B8  BGSPreloadable (base)
    unsigned char pSkeletonModel[96];                                    // 0x0C0  TESModel
    unsigned char pSkeletonChargenModel[96];                             // 0x120  TESModel
    unsigned char Data[256];                                             // 0x180  RACE_DATA
    float fClampFaceGeoValue;                                            // 0x280
    float fClampFaceGeoValue2;                                           // 0x284
    unsigned char pBodyTextureModels[96];                                // 0x288  BGSTextureModel
    unsigned char pBehaviorGraph[96];                                    // 0x2E8  BGSBehaviorGraphModel
    BSFixedString pRootBehaviorGraphName[2];                             // 0x348
    BSFixedString pBehaviorGraphProjectName[2];                          // 0x358
    class BGSVoiceType* pDefaultVoiceType[2];                            // 0x368
    class BGSBodyPartData* pBodyPartData;                                // 0x378
    void* SoundTagComponent;                                             // 0x380  BGSSoundTagComponent
    unsigned char AttachParents[24];                                     // 0x388  BGSAttachParentArray
    BSFixedString cFormEditorID;                                         // 0x3A0
    class BGSMaterialType* pBloodImpactMaterial;                         // 0x3A8
    class BGSArtObject* pDismemberBlood;                                 // 0x3B0
    class BGSTextureSet* pMeatCapTextureSet;                             // 0x3B8
    class BGSTextureSet* pMeatCollarTextureSet;                          // 0x3C0
    class BGSSoundDescriptorForm* pCorpseOpenSound;                      // 0x3C8
    class BGSSoundDescriptorForm* pCorpseCloseSound;                     // 0x3D0
    BSFixedString cBipedObjectNameA[32];                                 // 0x3D8
    class ActorValueInfo* pBipedObjectConditionA[32];                    // 0x4D8
    unsigned char EquipSlotArray[24];                                    // 0x5D8  BSTArray<EquipSlotData, BSTArrayHeapAllocator>
    unsigned int uiValidEquipTypes;                                      // 0x5F0
    class TESObjectWEAP* pUnarmedWeapon;                                 // 0x5F8
    TESRace* pMorphRace;                                                 // 0x600
    TESRace* pArmorParentRace;                                           // 0x608
    class TESQuest* pDialogueQuest;                                      // 0x610
    unsigned char SpeedOverrideA[24];                                    // 0x618  BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
    unsigned char pPhonemeTargetsA[24];                                  // 0x630  BSTArray<BSFixedString, BSTArrayHeapAllocator>
    unsigned char MorphSliders[48];                                      // 0x648  BSTHashMap<unsigned int, BGSCharacterMorph::Slider*, BSTDefaultScatterTable>
    class BGSMovementType* pBaseMoveTypesA[4];                           // 0x678
    FaceRelatedData* pFaceRelatedData[2];                                // 0x698  male, female
    struct BodyMorphData* pBodyMorphData[2];                             // 0x6A8
    unsigned char HairColorLookupTexture[16];                            // 0x6B8  TESTexture
    unsigned char HairColorLookupTextureExt[16];                         // 0x6C8  TESTexture
};

// The per-sex face data of a race; its tint template (reasoned name) is what this function searches.
struct TESRace::FaceRelatedData {
    BGSCharacterTint::Template::Groups* pTintingTemplate;                // 0x00
};

// src: PC_PDB_2019 0x140604140
BGSCharacterTint::Template::Entry* TESRace::GetTintingTemplateEntryByID(unsigned short ausID) const
{
    BGSCharacterTint::Template::Entry* pret = 0;
    BSContainer::ForEachResult eResult;
    // Q14: a signed counter with an unsigned bound: the loop then walks the array by pointer and keeps the 32-bit test
    for (int i = 0; !pret && i < 2u; ++i) {
        FindEntryByIDFunctor kFindEntry = { &ausID, &pret };
        ForEachGroupFunctor kForEachGroup = { &eResult, &kFindEntry };
        BSContainer::ForEachResult eGroupResult = BSContainer::kContinue;
        FaceRelatedData* pData = pFaceRelatedData[i];
        if (pData && pData->pTintingTemplate)
            eGroupResult = FUN_14060a0a0(pData->pTintingTemplate, kForEachGroup);
        eResult = eGroupResult;
    }
    return pret;
}
}   // namespace f4m_140604140

// @f4 0x1406041e0
namespace f4m_1406041e0 {
struct ObjectData
{
    uint32_t* values;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};
struct Object
{
    void* dispatch;
    void* parent;
    uint64_t flags;
    void* name;
    ObjectData data;
};

struct ObjectList
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Object** At(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }
};

struct ObjectGroup
{
    uint8_t groupState[0x38];
    ObjectList* objects;
};

struct ObjectCollection
{
    uint8_t collectionState[0x698];
    ObjectGroup* groups[1];
};

struct SelectionBuffer
{
    void* allocator;
    uint32_t* allocation;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void FUN_141b114b0(SelectionBuffer* output);
void FUN_1406092f0(ObjectData* objectData, SelectionBuffer* output);

void FUN_1406041e0(ObjectCollection* collection, int32_t groupIndex, SelectionBuffer* output)
{
    if (output->allocation)
    {
        FUN_141b114b0(output);
        output->count = 0;
    }

    ObjectGroup* group = collection->groups[groupIndex];
    if (group && group->objects)
    {
        ObjectList* objects = group->objects;
        Object** current = objects->At(0);
        Object** end = objects->At(objects->count);
        for (; current != end; ++current)
        {
            Object* object = *current;
            FUN_1406092f0(&object->data, output);
        }
    }
}
}   // namespace f4m_1406041e0

// @f4 0x140604490
namespace f4m_140604490 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140604490 { uint32_t key; void* value; Entry_140604490* next; };

struct Table_140604490 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140604490* sentinel;
    uint8_t pad18[0x8];
    Entry_140604490* entries;

    __forceinline Entry_140604490* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140604490* result = 0;
        if (entries) {
            Entry_140604490* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140604490 {
    uint8_t pad0[0x650];
    Table_140604490 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140604490(Owner_140604490* table, uint32_t key)
{
    void* value = 0;
    Entry_140604490* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140604490

// @f4 0x1406047a0
namespace f4m_1406047a0 {
// src: PC_PDB_2019 0x1406047a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4a948[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* FUN_14060c450(uint8_t*);
uint8_t* FUN_14060c4c0(uint8_t*, uint32_t);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* FUN_141b10d00(uint8_t*);
uint8_t* FUN_141b10fd0(uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint8_t* FUN_1406047a0(uint8_t* self, int32_t a1, uint32_t a2)
{
    uint64_t l18[2];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint8_t* r3;
    uint64_t t4;
    uint8_t* r5;
    uint8_t* r6;
    uint64_t t7;
    uint64_t t8;
    uint32_t t9;
    uint32_t r10;
    t0 = *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698);
    if ((t0 == (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        r1 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x68, 0, false);
        if (((uint64_t)r1 != (uint64_t)0)) {
            r2 = FUN_14060c450(r1);
            v0 = r2;
        } else {
            v0 = 0;
        }
        *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698) = (uint64_t)v0;
        v1 = v0;
    } else {
        v1 = (uint8_t*)t0;
    }
    if ((*(uint64_t*)(v1 + 0x40) == (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        r3 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x18, 0, false);
        if (((uint64_t)r3 != (uint64_t)0)) {
            FUN_141b10fd0(r3);
            FUN_141b10d00((r3 + 0x10));
            v2 = r3;
        } else {
            v2 = 0;
        }
        t4 = *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698);
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x40) = (uint64_t)v2;
        v3 = (uint8_t*)t4;
    } else {
        v3 = v1;
    }
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r5 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x90, 0, false);
    if (((uint64_t)r5 != (uint64_t)0)) {
        r6 = FUN_14060c4c0(r5, a2);
        v4 = r6;
        v5 = r6;
    } else {
        v4 = 0;
        v5 = 0;
    }
    t7 = *(uint64_t*)((self + (int64_t)a1 * 8) + 0x698);
    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x40);
    t9 = *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x8);
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
    *(uint64_t*)((uint8_t*)l18 + 0x8) = t8;
    r10 = FUN_141b10d80((uint8_t*)(t8 + (uint64_t)0x10), ((uint8_t*)l18), t9, 8);
    if ((r10 != 0xffffffffu)) {
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)t8) + ((uint64_t)r10 * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t8) + ((uint64_t)r10 * (uint64_t)8))) = (uint64_t)v5;
        }
    }
    return v5;
}
}   // namespace f4m_1406047a0

// @f4 0x140604930
namespace f4m_140604930 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

// src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion; its ID at 0x88, from the offsets this function reads)
class BGSCharacterMorph
{
public:
    class FacialBoneRegion
    {
    public:
        char cData[0x88];
        unsigned int uiID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its facial bone regions at 0x40).
    struct FaceRelatedData
    {
        char cData[0x40];
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegions;
    };

    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: keeps the region with the ID.
class FindFacialBoneRegionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterMorph::FacialBoneRegion* apRegion) const
    {
        if (apRegion->uiID == ruiID)
            rpRegion = apRegion;
        return rpRegion ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiID;
    BGSCharacterMorph::FacialBoneRegion*& rpRegion;
};

// The facial bone region with the ID, from either sex's face data.
// src: PC_PDB_2019 0x140604930
BGSCharacterMorph::FacialBoneRegion* TESRace::GetFacialBoneRegion(unsigned int auiID) const
{
    BGSCharacterMorph::FacialBoneRegion* pRegion = 0;
    for (unsigned int uiSex = 0; !pRegion && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pFacialBoneRegions)
        {
            const FindFacialBoneRegionFunctor func = { auiID, pRegion };
            pData->pFacialBoneRegions->ForEach(func);
        }
    }
    return pRegion;
}
}   // namespace f4m_140604930

// @f4 0x1406049c0
namespace f4m_1406049c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

// A facial bone region of a race (its ID at 0x88).  src: layout from the offsets this function reads
class BGSFacialBoneRegion
{
public:
    char cData[0x88];
    unsigned int uiID;
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its facial bone regions at 0x40).
    struct FaceRelatedData
    {
        char cData[0x40];
        BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegions;
    };

    SEX GetFacialBoneRegionSex(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: notes the sex whose face data has the region.
class FindFacialBoneRegionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSFacialBoneRegion* apRegion) const
    {
        if (apRegion->uiID == ruiID)
            reSex = static_cast<SEX>(ruiSex);
        return reSex == SEX_COUNT ? BSContainer::Continue : BSContainer::Stop;
    }

    const unsigned int& ruiID;
    SEX& reSex;
    const unsigned int& ruiSex;
};

// The sex whose face data has the facial bone region with the ID (SEX_COUNT if none).
// src: PC_PDB_2019 0x1406049c0
SEX TESRace::GetFacialBoneRegionSex(unsigned int auiID) const
{
    SEX eSex = SEX_COUNT;
    for (unsigned int uiSex = 0; eSex == SEX_COUNT && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pFacialBoneRegions)
        {
            const FindFacialBoneRegionFunctor func = { auiID, eSex, uiSex };
            pData->pFacialBoneRegions->ForEach(func);
        }
    }
    return eSex;
}
}   // namespace f4m_1406049c0

// @f4 0x140604a50
namespace f4m_140604a50 {
uint64_t FUN_140604a50(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 8) + 0x698);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x40);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x10);
            if (!(static_cast<uint32_t>(arg3) >= value3)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8));
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140604a50

// @f4 0x140604a90
namespace f4m_140604a90 {
extern "C" __declspec(dllimport) int _stricmp(const char*, const char*);

namespace detail
{
    template <class T, bool B> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& arString);

enum SEX_140604a90 { SEX_MALE = 0, SEX_FEMALE = 1 };

namespace BGSCharacterMorph
{
    class FacialBoneRegion_140604a90
    {
    public:
        char pad00[0x28];
        char Name[8];    // 0x28
    };
}

struct RegionIter_140604a90
{
    BGSCharacterMorph::FacialBoneRegion_140604a90** p;
    RegionIter_140604a90(BGSCharacterMorph::FacialBoneRegion_140604a90** ap) : p(ap) {}
    bool operator!=(const RegionIter_140604a90& o) const { return p != o.p; }
    RegionIter_140604a90& operator++() { ++p; return *this; }
    BGSCharacterMorph::FacialBoneRegion_140604a90* operator*() const { return *p; }
};

struct RegionList_140604a90
{
    BGSCharacterMorph::FacialBoneRegion_140604a90** data;    // 0x00
    uint32_t capacity;                             // 0x08
    uint32_t pad0c;
    uint32_t size;                                 // 0x10

    RegionIter_140604a90 begin() const { return RegionIter_140604a90(size == 0 ? 0 : data); }
    RegionIter_140604a90 end() const { return RegionIter_140604a90(size == 0 ? 0 : data + size); }
};

struct FaceRelatedData_140604a90
{
    char pad00[0x40];
    RegionList_140604a90* pRegions;     // 0x40
};

class TESRace_140604a90
{
public:
    BGSCharacterMorph::FacialBoneRegion_140604a90* FUN_140604a90(SEX_140604a90 aeSex, const char* apName) const;

    char pad00[0x698];
    FaceRelatedData_140604a90* pFaceRelatedData[2];     // 0x698
};

// addr: 0x140604a90
// src: reasoned from PC_PDB_2019 0x140604a90 (TESRace::GetFacialBoneRegion)
BGSCharacterMorph::FacialBoneRegion_140604a90* TESRace_140604a90::FUN_140604a90(SEX_140604a90 aeSex, const char* apName) const
{
    FaceRelatedData_140604a90* face = pFaceRelatedData[aeSex];
    BGSCharacterMorph::FacialBoneRegion_140604a90* result = 0;
    if (face && face->pRegions)
    {
        const RegionList_140604a90& list = *face->pRegions;
        for (RegionIter_140604a90 it = list.begin(), last = list.end(); it != last; ++it)
        {
            BGSCharacterMorph::FacialBoneRegion_140604a90* region = *it;
            if (_stricmp(apName, GetTextAfterLocalizationId_1401b2e10(*reinterpret_cast<const detail::BSFixedString<char, true>*>(region->Name))) == 0)
            {
                result = region;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140604a90

// @f4 0x140604cd0
namespace f4m_140604cd0 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

class EffectTarget;
struct EffectEntry {
    uint64_t key;
    EffectTarget* value;
    EffectEntry* next;
};

// A BSTHashMap of 64-bit keys to targets.  src: modding community (BSTHashMap)
struct EffectMap {
    bool GetAt(const uint64_t& key, EffectTarget*& value) const {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        EffectEntry* found = 0;
        if (entries) {
            EffectEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result) {
            value = found->value;
        }
        return result;
    }

    uint8_t unk00[0x4c];
    uint32_t capacity;
    uint64_t unk50;
    EffectEntry* sentinel;
    uint64_t unk60;
    EffectEntry* entries;
};

struct EffectManager;
EffectMap* FUN_140604930(EffectManager* manager, uint32_t index);
void FUN_1402a3300(EffectTarget* target, void* source, void* data, float strength);

// Applies the effect to the target stored for key in map index; false when there is none.
bool FUN_140604cd0(EffectManager* manager, void* source, const uint64_t* key, uint32_t index, void* data, float strength) {
    EffectMap* map = FUN_140604930(manager, index);
    if (!map) {
        return false;
    }
    EffectTarget* target;
    if (map->GetAt(*key, target) && target) {
        FUN_1402a3300(target, source, data, strength);
        return true;
    }
    return false;
}
}   // namespace f4m_140604cd0

// @f4 0x140604da0
namespace f4m_140604da0 {
namespace BGSCharacterMorph
{
    struct Group
    {
        BSFixedString Name;   // 0x00
        char PresetsA[0x18];  // 0x08
        char SlidersA[0x18];  // 0x20
        unsigned short usPresetMaskID;  // 0x38
    };
}

// The closure of the lambda the original passes to ForEach: [&auiPresetID, &pret]
struct FindPresetGroup_140604da0
{
    FindPresetGroup_140604da0(unsigned int& arPresetID, const BGSCharacterMorph::Group*& arRet) throw()
        : pPresetID(&arPresetID), ppRet(&arRet) {}

    unsigned int* pPresetID;
    const BGSCharacterMorph::Group** ppRet;
};

struct GroupArray_140604da0
{
    // BSTArray<BGSCharacterMorph::Group*>::ForEach<lambda>; the lambda type cannot be named in a declaration
    void FUN_140609ed0(FindPresetGroup_140604da0& arFunctor) const;
};

class TESRace
{
public:
    struct FaceRelatedData
    {
        char pad00[0x38];
        GroupArray_140604da0* pMorphGroups;  // 0x38
    };

    const BGSCharacterMorph::Group* GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const;

    char pad000[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

// src: PC_PDB_2019 0x140604da0
const BGSCharacterMorph::Group* TESRace::GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const
{
    const BGSCharacterMorph::Group* pret = 0;
    for (int i = 0; !pret && i < 2u; ++i)
    {
        FindPresetGroup_140604da0 fn(auiPresetID, pret);
        if (pFaceRelatedData[i] && pFaceRelatedData[i]->pMorphGroups)
            pFaceRelatedData[i]->pMorphGroups->FUN_140609ed0(fn);
    }
    return pret;
}
}   // namespace f4m_140604da0

// @f4 0x140604e20
namespace f4m_140604e20 {
// TESRace::GetOwnerMorphGroupForPreset  // src: PDB 1.10.155

struct FaceRelatedData;  // src: PDB 1.10.155

struct TESRace {  // src: PDB 1.10.155
    char pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

struct FaceRelatedData {  // src: PDB 1.10.155
    char pad0[0x38];
    void* pMorphGroupsA;
};

extern "C" void FUN_140609ff0(void* morphGroups, void* visitor);

extern "C" void* FUN_140604e20(void* pThis, int aeSex, unsigned int aPresetID)
{
    void* found = nullptr;

    auto visitor = [&aPresetID, &found](void* group) {
        if (group != nullptr && aPresetID != 0)
            found = group;
    };

    FaceRelatedData* faceData = ((TESRace*)pThis)->pFaceRelatedData[aeSex];
    void* morphGroups = nullptr;
    if (faceData != nullptr)
        morphGroups = faceData->pMorphGroupsA;
    if (morphGroups != nullptr)
        FUN_140609ff0(morphGroups, &visitor);

    return found;
}
}   // namespace f4m_140604e20

// @f4 0x140604e80
namespace f4m_140604e80 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // The index of the first element equal to the item, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

// src: PC_PDB_2019 (BGSCharacterMorph::Group, 64 bytes: its slider IDs at 0x20)
class BGSCharacterMorph
{
public:
    class Group
    {
    public:
        char cName[0x20];
        BSTArray<unsigned int> SlidersA;
        unsigned short usPresetMaskID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its morph groups at 0x38).
    struct FaceRelatedData
    {
        char cData[0x38];
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroups;
    };

    const BGSCharacterMorph::Group* GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const;

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The morph group of one sex's face data that owns the slider.
// src: PC_PDB_2019 0x140604e80
const BGSCharacterMorph::Group* TESRace::GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const
{
    FaceRelatedData* pData = pFaceRelatedData[aeSex];
    if (!pData || !pData->pMorphGroups)
        return 0;

    const BSTArray<BGSCharacterMorph::Group*>& kGroups = *pData->pMorphGroups;
    for (BSTArray<BGSCharacterMorph::Group*>::const_iterator it = kGroups.begin(), itEnd = kGroups.end(); it != itEnd; ++it)
    {
        if ((*it)->SlidersA.GetItemIndex(auiSliderID) != 0xffffffff)
            return *it;
    }
    return 0;
}
}   // namespace f4m_140604e80
