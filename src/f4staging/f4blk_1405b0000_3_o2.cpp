// src/f4staging/f4blk_1405b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1405b31a0
namespace f4m_1405b31a0 {
// FUN_1405b31a0: builds a face-bones model path from a model path by dropping its 4-character
// extension and appending "_female" (when asked) and "_faceBones.nif".

void FUN_1405b31a0(char* a_out, unsigned int a_size, const char* a_model, bool a_female)
{
    if (a_model) {
        size_t len = strlen(a_model);
        if (len > 4) {
            size_t baseLen = len - 4;
            if (a_size > baseLen) {
                strncpy_s(a_out, baseLen + 1, a_model, baseLen);
                a_out[len - 4] = 0;
                if (a_female) {
                    strcat_s(a_out, a_size, "_female");
                }
                strcat_s(a_out, a_size, "_faceBones.nif");
            }
        }
    }
}
}   // namespace f4m_1405b31a0

// @f4 0x1405b3240
namespace f4m_1405b3240 {
class TESRace {
public:
    unsigned short GetBaseXPValue() const
    {
        // RACE_DATA starts at 0x180; its XP value is at 0x84.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x204);
    }
};

class TESNPC {
public:
    class InstanceData {
    public:
        unsigned short GetXPValueOffset() const
        {
            return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x34);
        }
    };

    short GetXPValue(const InstanceData* instance) const;

private:
    const TESRace* GetFormRace() const
    {
        // TESRaceForm starts at 0x1b0; its race pointer is at 0x08.
        return *reinterpret_cast<TESRace* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }

    unsigned short GetXPValueOffset() const
    {
        // TESActorBaseData starts at 0x68; actorData.xpValueOffset is at 0x0c.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x74);
    }
};

// src: PC_PDB_2019 0x1405b3240
short TESNPC::GetXPValue(const InstanceData* instance) const
{
    const TESRace* race = GetFormRace();
    unsigned short raceXP = race ? race->GetBaseXPValue() : 0;
    return static_cast<short>(raceXP + (instance ? instance->GetXPValueOffset() : GetXPValueOffset()));
}
}   // namespace f4m_1405b3240

// @f4 0x1405b36e0
namespace f4m_1405b36e0 {
// addr: 0x1405b36e0
// src: PC_PDB_2019 0x1405b36e0
// src: public symbol name TESNPC::CopyMorphAndHeadDataFromNPC(apSource), copies the morph weight and body morph region values, then the head data

struct NiPoint3_1405b36e0
{
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
};

// A heap array of floats: the block pointer first, the element count at 0x10.
class FloatArray_1405b36e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline const float& operator[](uint32_t aiIndex) const { return ((const float*)data)[aiIndex]; }
};

class BGSCharacterMorph_1405b36e0
{
public:
    enum BODY_MORPH_REGION_1405b36e0
    {
        BMR_TORSO = 0,
        BMR_COUNT = 5
    };
};



class TESNPC_1405b36e0
{
public:
    void FUN_1405b36e0(const TESNPC_1405b36e0* apSource);
    __forceinline float GetBodyMorphRegionValue(BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0 aeRegion) const
    {
        float fValue = 0.0f;
        if (pMorphRegionSliderValuesA && aeRegion != BGSCharacterMorph_1405b36e0::BMR_COUNT)
            fValue = (*pMorphRegionSliderValuesA)[aeRegion];
        return fValue;
    }
    void FUN_1405bfec0(BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0 aeRegion, float afValue);
    void FUN_1405b12f0(const TESNPC_1405b36e0* apSource, bool abCopyHeadParts);

    uint64_t m_unk000, m_unk008, m_unk010, m_unk018;
    uint64_t m_unk020, m_unk028, m_unk030, m_unk038;
    uint64_t m_unk040, m_unk048, m_unk050, m_unk058;
    uint64_t m_unk060, m_unk068, m_unk070, m_unk078;
    uint64_t m_unk080, m_unk088, m_unk090, m_unk098;
    uint64_t m_unk0A0, m_unk0A8, m_unk0B0, m_unk0B8;
    uint64_t m_unk0C0, m_unk0C8, m_unk0D0, m_unk0D8;
    uint64_t m_unk0E0, m_unk0E8, m_unk0F0, m_unk0F8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150, m_unk158;
    uint64_t m_unk160, m_unk168, m_unk170, m_unk178;
    uint64_t m_unk180, m_unk188, m_unk190, m_unk198;
    uint64_t m_unk1A0, m_unk1A8, m_unk1B0, m_unk1B8;
    uint64_t m_unk1C0, m_unk1C8, m_unk1D0, m_unk1D8;
    uint64_t m_unk1E0, m_unk1E8, m_unk1F0, m_unk1F8;
    uint64_t m_unk200, m_unk208, m_unk210, m_unk218;

    uint64_t AttachParents[3];          // +0x220
    uint64_t data;                      // +0x238
    void* pCl;                          // +0x240
    void* pHeadRelatedData;             // +0x248
    void* pGiftFilter;                  // +0x250
    void* pCombatStyle;                 // +0x258
    uint32_t iFileOffset;               // +0x260
    uint32_t unk264;                    // +0x264
    void* pOriginalRace;                // +0x268
    TESNPC_1405b36e0* pFaceNPC;                   // +0x270
    NiPoint3_1405b36e0 MorphWeight;               // +0x278
    float fHeight;                      // +0x284
    float fHeightMax;                   // +0x288
    void* pSoundCreature;               // +0x290
    uint64_t ShortName;                 // +0x298
    void* pFarSkin;                     // +0x2A0
    void* pPowerArmorFurn;              // +0x2A8
    void* pDefOutfit;                   // +0x2B0
    void* pSleepOutfit;                 // +0x2B8
    void* pDefaultPackList;             // +0x2C0
    void* pCrimeFaction;                // +0x2C8
    void* pHeadPartsA;                  // +0x2D0
    FloatArray_1405b36e0* pMorphRegionSliderValuesA;  // +0x2D8
};

void TESNPC_1405b36e0::FUN_1405b36e0(const TESNPC_1405b36e0* apSource)
{
    MorphWeight = apSource->MorphWeight;

    for (uint32_t i = 0; i < BGSCharacterMorph_1405b36e0::BMR_COUNT; ++i)
    {
        BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0 eRegion = (BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0)i;
        FUN_1405bfec0(eRegion, apSource->GetBodyMorphRegionValue(eRegion));
    }

    FUN_1405b12f0(apSource, false);
}
}   // namespace f4m_1405b36e0

// @f4 0x1405b3770
namespace f4m_1405b3770 {
struct LinkedNode_1405b3770 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    LinkedNode_1405b3770* next; 
};

LinkedNode_1405b3770* FUN_1405b3770(LinkedNode_1405b3770* node)
{
    while (node->next != 0)
        node = node->next;
    return node;
}
}   // namespace f4m_1405b3770

// @f4 0x1405b37a0
namespace f4m_1405b37a0 {
struct LinkedNode_1405b37a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    LinkedNode_1405b37a0* next; 
};

LinkedNode_1405b37a0* FUN_1405b37a0(LinkedNode_1405b37a0* node)
{
    while (node->next != 0)
        node = node->next;
    return node;
}
}   // namespace f4m_1405b37a0

// @f4 0x1405b37d0
namespace f4m_1405b37d0 {
extern "C" void* FUN_1400985c0(const void* extraDataList);
extern "C" void* FUN_1400bf500(void* extraData, void* ref);
extern "C" void* FUN_1405bdac0(void* self, void* ref, void* extra);

extern "C" void* FUN_1405b37d0(void* self, void* ref)
{
    void* extra = FUN_1400985c0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ref) + 0x100));
    if (extra != nullptr) {
        void* result = FUN_1400bf500(extra, ref);
        if (result != nullptr) {
            return result;
        }
    }
    return FUN_1405bdac0(self, ref, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1c8));
}
}   // namespace f4m_1405b37d0

// @f4 0x1405b3830
namespace f4m_1405b3830 {
uint64_t FUN_1400985c0(uint64_t);
uint64_t FUN_1400bf690(uint64_t, uint64_t);
void FUN_1405bdac0(uint64_t, uint64_t, uint64_t);

void FUN_1405b3830(int64_t argument1,int64_t argument2)

{
  int64_t value1;
  
  value1 = FUN_1400985c0((uint64_t)(*(uint64_t *)(argument2 + 0x100)));
  if ((value1 != 0) && (value1 = FUN_1400bf690((uint64_t)(value1),(uint64_t)(argument2)), value1 != 0)) {
    return;
  }
  FUN_1405bdac0((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(*(uint64_t *)(argument1 + 0x1d0)));
  return;
}
}   // namespace f4m_1405b3830

// @f4 0x1405b3890
namespace f4m_1405b3890 {
extern "C" void* FUN_1400985c0(const void* extraDataList);
extern "C" void* FUN_1400bf820(void* extraData, void* ref);
extern "C" void FUN_1405bdac0(void* self, void* ref, void* arg);

struct Cls_1405b3890 {
    uint8_t unk00[0x1d8];
    void* unk1d8;
};

extern "C" void FUN_1405b3890(Cls_1405b3890* self, void* ref)
{
    void* extra = FUN_1400985c0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ref) + 0x100));
    if (extra != nullptr) {
        if (FUN_1400bf820(extra, ref) != nullptr) {
            return;
        }
    }
    FUN_1405bdac0(self, ref, self->unk1d8);
}
}   // namespace f4m_1405b3890

// @f4 0x1405b38f0
namespace f4m_1405b38f0 {
extern "C" void* FUN_1400985c0(const void* extraDataList);
extern "C" void* FUN_1400bf9b0(void* extraData, void* obj);
extern "C" void FUN_1405bdac0(void* self, void* obj, void* arg);

struct Cls_1405b38f0 {
    uint8_t unk00[0x1e0];
    void* unk1e0;
};

struct Cls_1405b38f0_arg {
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" void FUN_1405b38f0(Cls_1405b38f0* self, Cls_1405b38f0_arg* obj)
{
    void* extra = FUN_1400985c0(obj->unk100);
    if (extra != nullptr) {
        if (FUN_1400bf9b0(extra, obj) != nullptr) {
            return;
        }
    }
    FUN_1405bdac0(self, obj, self->unk1e0);
}
}   // namespace f4m_1405b38f0

// @f4 0x1405b3950
namespace f4m_1405b3950 {
struct Object_1405b3950;

void FUN_1405bdac0(Object_1405b3950* object, void* argument, void* member);

struct Object_1405b3950
{
    void FUN_1405b3950(void* argument);

    uint8_t unk00[0x1E8];
    void* member; // 0x1E8
};

// Forwards with the member.
void Object_1405b3950::FUN_1405b3950(void* argument)
{
    FUN_1405bdac0(this, argument, member);
}
}   // namespace f4m_1405b3950

// @f4 0x1405b3970
namespace f4m_1405b3970 {
struct Object_1405b3970;

void FUN_1405bdac0(Object_1405b3970* object, void* argument, void* member);

struct Object_1405b3970
{
    void FUN_1405b3970(void* argument);

    uint8_t unk00[0x1F0];
    void* member; // 0x1F0
};

// Forwards with the member.
void Object_1405b3970::FUN_1405b3970(void* argument)
{
    FUN_1405bdac0(this, argument, member);
}
}   // namespace f4m_1405b3970

// @f4 0x1405b3a30
namespace f4m_1405b3a30 {
struct Target;

struct TargetList {
    Target** data;
    uint64_t capacity;
    uint32_t size;
};

struct Owner {
    uint8_t unk00[0x2f0];
    TargetList* list;
};

void FUN_1405d1c50(TargetList* list, uint32_t index, uint32_t count);
void FUN_1405cd8b0(TargetList* list, int flags);

void FUN_1405b3a30(Owner* owner, Target* target)
{
    TargetList* list = owner->list;
    if (list) {
        uint32_t found = 0xFFFFFFFF;
        uint32_t size = list->size;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (list->data[i] == target)
                found = i;
        }
        if (found != 0xFFFFFFFF) {
            FUN_1405d1c50(list, found, 1);
            if (owner->list->size == 0) {
                if (owner->list)
                    FUN_1405cd8b0(owner->list, 1);
                owner->list = 0;
            }
        }
    }
}
}   // namespace f4m_1405b3a30

// @f4 0x1405b3ac0
namespace f4m_1405b3ac0 {
class BGSAssociationType;
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindAssociationType {
    BGSAssociationType* pSearchType;
    bool bFound;

    explicit FindAssociationType(BGSAssociationType* apType)
        : pSearchType(apType), bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType == pSearchType) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

template <class T>
class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasAssociationType(BGSAssociationType* apType) const;
};

// src: PC_PDB_2019 0x1405b3ac0, character/TESNPC.cpp:5597-5609.
bool TESNPC::HasAssociationType(BGSAssociationType* apType) const
{
    if (pRelationshipA) {
        FindAssociationType visitor(apType);
        pRelationshipA->ForEach(visitor);
        return visitor.bFound;
    }
    return false;
}
}   // namespace f4m_1405b3ac0

// @f4 0x1405b3b20
namespace f4m_1405b3b20 {
class BGSAssociationType {
public:
    unsigned char formAndLabelData[0x40];
    enum FLAGS { FAMILY = 1 };
    unsigned int uiFlags;

    bool QFamilyAssociation() const { return (uiFlags & FAMILY) != 0; }
};
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindFamilyType {

    bool bFound;

    FindFamilyType()
        : bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType && apRel->pAssocType->QFamilyAssociation()) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

template <class T>
class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasFamilyRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b20, character/TESNPC.cpp:5640-5652.
bool TESNPC::HasFamilyRelationship() const
{
    bool found = false;
    if (pRelationshipA) {
        FindFamilyType visitor;
        pRelationshipA->ForEach(visitor);
        found = visitor.bFound;
    }
    return found;
}
}   // namespace f4m_1405b3b20

// @f4 0x1405b3b80
namespace f4m_1405b3b80 {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator_1405b3b80 {
    T const* pCurr;
};

template<class T, class A> class BSTArray_1405b3b80 : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    BSTArray_1405b3b80<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetBestRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b80
const BGSRelationship* TESNPC::GetBestRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* best = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        BSTArray_1405b3b80<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator_1405b3b80<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest) {
                    highest = value;
                    best = relationship;
                }
                if (value < lowest)
                    lowest = value;
            }
        }
        result = best;
    }
    return result;
}
}   // namespace f4m_1405b3b80

// @f4 0x1405b3c40
namespace f4m_1405b3c40 {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator_1405b3c40 {
    T const* pCurr;
};

template<class T, class A> class BSTArray_1405b3c40 : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    BSTArray_1405b3c40<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetWorstRelationship() const;
};

// src: PC_PDB_2019 0x1405b3c40
const BGSRelationship* TESNPC::GetWorstRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* worst = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        BSTArray_1405b3c40<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator_1405b3c40<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest)
                    highest = value;
                if (value < lowest) {
                    lowest = value;
                    worst = relationship;
                }
            }
        }
        result = worst;
    }
    return result;
}
}   // namespace f4m_1405b3c40

// @f4 0x1405b3d00
namespace f4m_1405b3d00 {
struct Actor;
struct ActorBase;

// The other side of a relationship.
struct RelationshipOwner {
    void FUN_140588910(ActorBase* other, uint32_t level);
};

// A relationship between two characters.
struct Relationship {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RelationshipOwner* owner;
};

int32_t FUN_1405887b0(Relationship* relationship);
ActorBase* FUN_140da4320(Actor* actor);

// The player.
extern Actor* DAT_145aa4388;

struct RelationshipArray : BSTArrayHeapAllocator, BSTArrayBase {
    Relationship** begin()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data);
        }
        return result;
    }
    Relationship** end()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data) + size;
        }
        return result;
    }
};

struct Character {
    void FUN_1405b3d00();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    RelationshipArray* relationships;
};

// Sets every relationship of level 3 or lower to level 6 toward the player.
void Character::FUN_1405b3d00()
{
    RelationshipArray* list = relationships;
    if (list) {
        Relationship** it = list->begin();
        Relationship** last = list->end();
        for (; it != last; ++it) {
            Relationship* relationship = *it;
            if (relationship && FUN_1405887b0(relationship) <= 3) {
                RelationshipOwner* owner = relationship->owner;
                owner->FUN_140588910(FUN_140da4320(DAT_145aa4388), 6);
            }
        }
    }
}
}   // namespace f4m_1405b3d00

// @f4 0x1405b3da0
namespace f4m_1405b3da0 {
class BSFixedString {
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

namespace InterfaceStrings {
const BSFixedString& QContainerMenu();
}

enum BSEventNotifyControl {
    kContinue = 0
};

class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* a_source) = 0;
};

template <typename T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

class BGSSoundDescriptorForm;
class NiAVObject;

namespace BGSAudio {
void PlayOneShot(const BGSSoundDescriptorForm* apSound, uint32_t auiFlags, const NiPoint3* apPosition, NiAVObject* apObject);
}

class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;
};

extern UI* DAT_1458d0898;

class PlayerPosHolder {
public:
    uint8_t pad00[0xD0];
    NiPoint3 pos;
};

extern PlayerPosHolder* DAT_145aa4388;

class TESRace {
public:
    uint8_t pad00[0x3D0];
    BGSSoundDescriptorForm* pCloseLootSound;
};

class TESActorBase {
public:
    virtual ~TESActorBase();
    uint8_t pad08[0x1A8];
};

class TESRaceForm {
public:
    virtual ~TESRaceForm();
    TESRace* pFormRace;
};

class BGSOverridePackCollection {
public:
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

class BGSForcedLocRefType {
public:
    virtual ~BGSForcedLocRefType();
    uint8_t pad08[0x08];
};

class BGSNativeTerminalForm {
public:
    virtual ~BGSNativeTerminalForm();
    uint8_t pad08[0x08];
};

class TESNPC
    : public TESActorBase
    , public TESRaceForm
    , public BGSOverridePackCollection
    , public BGSForcedLocRefType
    , public BGSNativeTerminalForm
    , public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal);
};

// src: PC_PDB_2019 0x1405b3da0
BSEventNotifyControl TESNPC::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal) {
    (void)__formal;
    if (arEvent.MenuName == InterfaceStrings::QContainerMenu() && !arEvent.bOpening) {
        if (pFormRace && pFormRace->pCloseLootSound) {
            BGSAudio::PlayOneShot(pFormRace->pCloseLootSound, 0, &DAT_145aa4388->pos, nullptr);
        }
        DAT_1458d0898->menuOpenCloseEventSource.UnregisterSink(this);
    }
    return kContinue;
}
}   // namespace f4m_1405b3da0

// @f4 0x1405b3e30
namespace f4m_1405b3e30 {
extern unsigned char DAT_1437154a8[];
extern unsigned char DAT_1437154c8[];
extern unsigned char DAT_1459dae90[];
__int64 FUN_14040bc80();
__declspec(noalias) __int64 FUN_1405c98d0(__int64, __int64, int, void* __restrict, void* __restrict, void* __restrict);
void FUN_1405d1890(__int64);
__declspec(noalias) void FUN_141b10830(void* __restrict, __int64, int);
void FUN_141b109b0(__int64);
void FUN_141b10c00(__int64);

void FUN_1405b3e30(__int64 a0)
{
    __int64 v1006;
    __int64 v1015;
    __int64 v1016;
    __int64 v_lh2;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    unsigned int v1046;
    int v_lh1;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1057;
    __int64 v1066;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned char v1090;
    __int64 v1099;
    __int64 v_lh3;
    v1006 = (__int64)FUN_14040bc80();
    v1015 = (__int64)((__int64)DAT_1459dae90);
    v1016 = (__int64)(v1006);
    v_lh2 = (__int64)(v1006);
    FUN_141b109b0((__int64)(v1015));
    v1030 = (__int64)((__int64)&v_lh1);
    v1031 = (unsigned int)((unsigned int)0);
    v1032 = (__int64)(v1016);
    FUN_141b10830((void*)((__int64)(v1030)), (__int64)(v1032), (int)((int)(v1031)));
    v1046 = (unsigned int)(v_lh1);
    v1047 = (__int64)((__int64)(*(__int64*)DAT_1437154c8));
    v1048 = (__int64)((__int64)&v_lh3);
    v1049 = (__int64)((__int64)&v_lh2);
    v1050 = (__int64)((__int64)DAT_1437154a8);
    v1051 = (__int64)((__int64)&a0);
    v1052 = (unsigned int)(v1046);
    v1057 = (__int64)FUN_1405c98d0((__int64)(v1050), (__int64)(v1047), (int)((int)(v1052)), (void*)((__int64)(v1049)), (void*)((__int64)(v1051)), (void*)((__int64)(v1048)));
    if ((unsigned char)(v1057) == (unsigned char)0) {
        do {
            v1066 = (__int64)((__int64)DAT_1437154a8);
            FUN_1405d1890((__int64)(v1066));
            v1080 = (__int64)((__int64)(*(__int64*)DAT_1437154c8));
            v1081 = (__int64)((__int64)&v_lh3);
            v1082 = (__int64)((__int64)&a0);
            v1083 = (__int64)((__int64)&v_lh2);
            v1084 = (__int64)((__int64)DAT_1437154a8);
            v1085 = (unsigned int)(v1046);
            v1090 = (unsigned char)FUN_1405c98d0((__int64)(v1084), (__int64)(v1080), (int)((int)(v1085)), (void*)((__int64)(v1083)), (void*)((__int64)(v1082)), (void*)((__int64)(v1081)));
        } while (v1090 == (unsigned char)0);
    }
    v1099 = (__int64)((__int64)DAT_1459dae90);
    FUN_141b10c00((__int64)(v1099));
    return;
}
}   // namespace f4m_1405b3e30
