// src/f4staging/f4blk_140cb0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140cb11a0
namespace f4m_140cb11a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern NiPoint3 DAT_145c08da0;
struct MorphTransform {
  NiPoint3 kPosition, kRotation, kScale;
  MorphTransform() {
    kPosition = DAT_145c08da0;
    kRotation = DAT_145c08da0;
    kScale = DAT_145c08da0;
  }
};
class Actor;
class TESNPC {
public:
  char appearance[0x278];
  struct {
    float thin, muscular, large;
  } weight;
  char customization[0x300 - 0x284];
  void *tintEntries;
};
class BGSChargenUtils {
public:
  enum UndoType { Weight, Bone, HairColor, Hair, FacialHair, Tint, SkinTone, Sliders };
  struct UndoData {
    struct Vec3 {
      float x, y, z;
    };
    struct Transform {
      Vec3 Pos, Rot;
      float Scale;
    };
    UndoType eType;
    unsigned uiTargetID;
    float fFeatureModifier;
    union {
      unsigned uiFeatureIndex;
      Vec3 kWeight;
      Transform kTransform;
    };
    struct {
      void *entries;
      unsigned capacity;
      unsigned allocatorState;
      unsigned count;
    } kTintEntries;
    char MorphSliderValues[48];
  };
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;

private:
  void CreatePoint(UndoData &, UndoType, unsigned);
};
struct PlayerCharacter {
  char playerState[0xd00];
  void *tintEntries;
};
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern void FUN_1402a4740(void *, void *);
extern void FUN_1402aa9c0(void *);
extern void FUN_1405b4790(TESNPC const *self, unsigned int auiRegionID, void *arTransform);
extern unsigned int FUN_140cad4e0(BGSChargenUtils const *self);
extern unsigned int FUN_140cad760(BGSChargenUtils const *self, int aeType);
extern unsigned int FUN_140cad910(BGSChargenUtils const *self, int aeType);
extern unsigned int FUN_140caf8d0(BGSChargenUtils const *self);
extern void FUN_140cb89b0(TESNPC const *self, void *arCopyTo);
// src: PC_PDB_2019 0x140cb11a0
void BGSChargenUtils::CreatePoint(UndoData &arData, UndoType aeType, unsigned auiTargetRegion) {
  arData.uiFeatureIndex = ~0u;
  arData.fFeatureModifier = 0;
  arData.eType = aeType;
  arData.uiTargetID = auiTargetRegion;
  switch (aeType) {
  case Weight: {
    const TESNPC *npc = pTargetNPC;
    arData.kWeight.x = npc->weight.thin;
    arData.kWeight.y = npc->weight.muscular;
    arData.kWeight.z = npc->weight.large;
    break;
  }
  case Bone: {
    MorphTransform ktransform;
    FUN_1405b4790(pTargetNPC, auiTargetRegion, &ktransform);
    arData.uiTargetID = auiTargetRegion;
    arData.kTransform.Pos.x = ktransform.kPosition.x;
    arData.kTransform.Pos.y = ktransform.kPosition.y;
    arData.kTransform.Pos.z = ktransform.kPosition.z;
    arData.kTransform.Rot.x = ktransform.kRotation.x;
    arData.kTransform.Rot.y = ktransform.kRotation.y;
    arData.kTransform.Rot.z = ktransform.kRotation.z;
    arData.kTransform.Scale = ktransform.kScale.x;
    FUN_140cb89b0(pTargetNPC, arData.MorphSliderValues);
    break;
  }
  case HairColor:
    arData.uiFeatureIndex = FUN_140cad4e0(this);
    break;
  case Hair:
    arData.uiFeatureIndex = FUN_140cad760(this, 3);
    break;
  case FacialHair:
    arData.uiFeatureIndex = FUN_140cad760(this, 4);
    break;
  case Tint: {
    void *entries = &rTargetActor == DAT_1459d6fd0 ? DAT_145aa4388->tintEntries : pTargetNPC->tintEntries;
    if (entries)
      FUN_1402a4740(&arData.kTintEntries, entries);
    else
      FUN_1402aa9c0(&arData.kTintEntries);
    break;
  }
  case SkinTone: {
    const unsigned region = FUN_140cad910(this, 2);
    if (arData.uiTargetID == region)
      arData.uiFeatureIndex = FUN_140cad760(this, 2);
    else
      arData.uiFeatureIndex = FUN_140caf8d0(this);
    break;
  }
  case Sliders:
    FUN_140cb89b0(pTargetNPC, arData.MorphSliderValues);
    break;
  }
}
}   // namespace f4m_140cb11a0

// @f4 0x140cb1420
namespace f4m_140cb1420 {
struct Actor;

struct TESNPC {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual void slot_05() = 0;
    virtual void slot_06() = 0;
    virtual void slot_07() = 0;
    virtual void slot_08() = 0;
    virtual void slot_09() = 0;
    virtual void slot_0a() = 0;
    virtual void slot_0b() = 0;
    virtual void slot_0c() = 0;
    virtual void Notify(uint32_t flags) = 0;
};

struct Entry {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual int GetKind() = 0;
    uint64_t field_08;
    uint16_t index;
    uint8_t weight;
    uint8_t field_13;
    uint32_t field_14;
};

struct PaletteEntry : Entry {
    uint32_t color;
};

struct Entries {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    struct iterator {
        Entry** p;
        iterator(Entry** ptr) : p(ptr) {}
        Entry* operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() const { return iterator(base.size == 0 ? 0 : static_cast<Entry**>(allocator.data)); }
    iterator end() const { return iterator(base.size == 0 ? 0 : static_cast<Entry**>(allocator.data) + base.size); }
};

struct Manager {
    char pad[0x3228];
    BSSpinLock lock;
};

struct Transform {
    float values[9];
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct ScratchInner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    const void* vtable;
    void* field_18;
    void* data;
};

struct Scratch {
    uint32_t field_00;
    uint32_t field_04;
    ScratchInner inner;
};

extern Manager* DAT_1458d0880;
extern Actor* DAT_1459d6fd0;
extern void* DAT_145aa4388;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern char DAT_143715828;

void FUN_1405bac40(TESNPC* record, Vec3* values);
void FUN_1405b4890(TESNPC* record, uint32_t id, Transform* transform);
void FUN_140cb89b0(TESNPC* record, Scratch* scratch);
bool FUN_140cb3ab0(Scratch* scratch, void* data);
void FUN_1405bde80(TESNPC* record, void* data);
void FUN_1405cc030(ScratchInner* object);
void FUN_1405bdb50(TESNPC* record, uint32_t arg);
void FUN_140eb8aa0(void* player);
void FUN_1405bdd00(TESNPC* record, uint32_t index, float weight, uint32_t color);
void FUN_140eb8ac0(void* player, uint32_t index, float weight, uint32_t color);

class BGSChargenUtils {
public:
    enum UndoType {
        kWeightType = 0,
        kTransformType = 1,
        kHairColorType = 2,
        kHeadPart3 = 3,
        kHeadPart4 = 4,
        kTintType = 5,
        kSkinToneType = 6,
        kMorphSlidersType = 7
    };

    struct UndoData {
        UndoType eType;
        uint32_t uiTargetID;
        float fFeatureModifier;
        union {
            Vec3 kWeight;
            float kTransform[7];
            uint32_t uiFeatureIndex;
        };
        Entries kTintEntries;
        char MorphSliderValues[0x30];
    };

    char pad_00[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char pad_68[0x514 - 0x68];
    uint8_t flag514;
    uint8_t flag515;
    uint8_t flag516;
    uint8_t flag517;
    uint8_t flag518;

    void RestorePoint(UndoData& arData);
};

void FUN_140cad540(BGSChargenUtils* handler, uint32_t value);
void FUN_140cad7d0(BGSChargenUtils* handler, uint32_t kind, uint32_t value);
uint32_t FUN_140cad910(BGSChargenUtils* handler, uint32_t kind);
void FUN_140caf980(BGSChargenUtils* handler, uint32_t value);

void BGSChargenUtils::RestorePoint(BGSChargenUtils::UndoData& arData)
{
    switch (arData.eType) {
    case kWeightType: {
        Vec3 kweight;
        kweight.x = arData.kWeight.x;
        kweight.y = arData.kWeight.y;
        kweight.z = arData.kWeight.z;
        FUN_1405bac40(pTargetNPC, &kweight);
        pTargetNPC->Notify(0x4000);
        flag516 = 1;
        break;
    }
    case kTransformType: {
        Transform ktransform;
        ktransform.values[7] = DAT_145c08da4;
        ktransform.values[8] = DAT_145c08da8;
        ktransform.values[0] = arData.kTransform[0];
        ktransform.values[1] = arData.kTransform[1];
        ktransform.values[2] = arData.kTransform[2];
        ktransform.values[3] = arData.kTransform[3];
        ktransform.values[4] = arData.kTransform[4];
        ktransform.values[5] = arData.kTransform[5];
        ktransform.values[6] = arData.kTransform[6];
        FUN_1405b4890(pTargetNPC, arData.uiTargetID, &ktransform);
        Scratch compareMap;
        compareMap.inner.count = 0;
        compareMap.inner.field_08 = 0;
        compareMap.inner.field_0c = 0;
        compareMap.inner.data = 0;
        compareMap.inner.vtable = &DAT_143715828;
        FUN_140cb89b0(pTargetNPC, &compareMap);
        if (!FUN_140cb3ab0(&compareMap, arData.MorphSliderValues)) {
            FUN_1405bde80(pTargetNPC, arData.MorphSliderValues);
            flag518 = 1;
        } else {
            flag515 = 1;
        }
        pTargetNPC->Notify(0x800);
        FUN_1405cc030(&compareMap.inner);
        break;
    }
    case kHairColorType:
        FUN_140cad540(this, arData.uiFeatureIndex);
        break;
    case kHeadPart3:
        FUN_140cad7d0(this, 3, arData.uiFeatureIndex);
        break;
    case kHeadPart4:
        FUN_140cad7d0(this, 4, arData.uiFeatureIndex);
        break;
    case kTintType: {
        DAT_1458d0880->lock.Lock();
        FUN_1405bdb50(pTargetNPC, 0);
        if (&rTargetActor == DAT_1459d6fd0) {
            FUN_140eb8aa0(DAT_145aa4388);
        }
        uint32_t color = 0xFFFFFFFF;
        for (Entry* entry : arData.kTintEntries) {
            if (entry->GetKind() == 1) {
                color = static_cast<PaletteEntry*>(entry)->color;
            }
            FUN_1405bdd00(pTargetNPC, entry->index, entry->weight * 0.01f, color);
            if (&rTargetActor == DAT_1459d6fd0) {
                FUN_140eb8ac0(DAT_145aa4388, entry->index, entry->weight * 0.01f, color);
            }
        }
        DAT_1458d0880->lock.Unlock();
        pTargetNPC->Notify(0x800);
        flag514 = 1;
        break;
    }
    case kSkinToneType:
        if (arData.uiTargetID == FUN_140cad910(this, 2)) {
            FUN_140cad7d0(this, 2, arData.uiFeatureIndex);
        } else {
            FUN_140caf980(this, arData.uiFeatureIndex);
        }
        break;
    case kMorphSlidersType:
        FUN_1405bde80(pTargetNPC, arData.MorphSliderValues);
        flag518 = 1;
        break;
    }
}
}   // namespace f4m_140cb1420

// @f4 0x140cb1840
namespace f4m_140cb1840 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140cb1840(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140cb1840

// @f4 0x140cb1870
namespace f4m_140cb1870 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140cb1870(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140cb1870

// @f4 0x140cb18b0
namespace f4m_140cb18b0 {
void FUN_1405b36e0();
char* FUN_140da4320(char*);
char* FUN_140eb8aa0(char*, char*);
char* FUN_1402a4740(char*, char*);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140cb18b0(char* arg0)
{
    FUN_1405b36e0();
    char* value2 = DAT_145aa4388;
    char* result3 = FUN_140da4320(value2);
    if (arg0 == result3) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x300));
        char* value5 = DAT_145aa4388;
        if (value4 != 0) {
            char* value6 = *reinterpret_cast<char**>((value5 + 0xD00));
            return FUN_1402a4740(value6, value4);
        }
        return FUN_140eb8aa0(value5, value4);
    }
    return result3;
}
}   // namespace f4m_140cb18b0

// @f4 0x140cb1910
namespace f4m_140cb1910 {
uint64_t FUN_140da4320(uint64_t);
uint64_t FUN_1405b36e0(uint64_t, uint64_t);
class DispatchInterface140cb1910_6c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140cb1910_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_140eb8aa0(uint64_t, uint64_t);
uint64_t FUN_1402a4740(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

uint8_t FUN_140cb1910(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult131 = FUN_140da4320(arg1);
    if (!(callResult131 == 0)) {
        if (!(arg2 == 0)) {
            FUN_1405b36e0(callResult131, arg2);
            const uint64_t value421 = DAT_145aa4388;
            const uint64_t callResult491 = FUN_140da4320(value421);
            if (!(callResult131 != callResult491)) {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(callResult131 + 0x300);
                const uint64_t value661 = DAT_145aa4388;
                if (!(value591 == 0)) {
                    const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value661 + 0xd00);
                    FUN_1402a4740(value781, value591);
                } else {
                    FUN_140eb8aa0(value661, value591);
                }
            }
            const uint64_t value971 = *reinterpret_cast<const uint64_t*>(callResult131);
            reinterpret_cast<DispatchInterface140cb1910_6c*>(callResult131)->Invoke(0x800);
            const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(callResult131);
            reinterpret_cast<DispatchInterface140cb1910_7a*>(callResult131)->Invoke(0x4000);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_140cb1910

// @f4 0x140cb19b0
namespace f4m_140cb19b0 {
struct Object;
void FUN_140d8a1f0(Object* object, void* a, void* b, bool c, uint32_t d);

// Calls the worker with defaults.
void FUN_140cb19b0(Object* object)
{
    FUN_140d8a1f0(object, 0, 0, true, 0);
}
}   // namespace f4m_140cb19b0

// @f4 0x140cb1a00
namespace f4m_140cb1a00 {
// Facial bone region data used by the character generation face copy. // src: PDB 1.10.155
struct FacialBoneRegion
{
    void* pOwner;           // +0x00
    const void* pTransform; // +0x08
};

// Owner object holding the target actor. // src: PDB 1.10.155
struct RegionOwner
{
    char pad[0x60];
    void* pNpc;             // +0x60
};

// Source of the bone-region index. // src: PDB 1.10.155
struct RegionIndexSource
{
    char pad[0x88];
    int regionIndex;        // +0x88
};

// TESNPC::SetFacialBoneRegionTransform // src: PDB 1.10.155
void FUN_1405b4890(void* pNpc, int regionIndex, const void* pTransform);

// ChargenUtils lambda operator() // src: PDB 1.10.155
__int64 FUN_140cb1a00(const FacialBoneRegion* apRegion, const RegionIndexSource* a2)
{
    const RegionOwner* owner = (const RegionOwner*)apRegion->pOwner;
    FUN_1405b4890(owner->pNpc, a2->regionIndex, apRegion->pTransform);
    return 1;
}
}   // namespace f4m_140cb1a00

// @f4 0x140cb1a50
namespace f4m_140cb1a50 {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;

struct Arg1
{
	char pad00[0x88];
	unsigned int u88;
};

struct Object
{
	Type2_0* p0;
	Type3_8* p8;
};

struct Type2_0
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
};

struct Type3_8
{
	char pad00[0x60];
	unsigned __int64 u60;
};

float FUN_141b12f30();
void FUN_1405b4890(unsigned __int64, unsigned int, Type2_0*);

unsigned int FUN_140cb1a50(Object* apThis, Arg1* apArg1)
{
	float r0 = FUN_141b12f30();
	apThis->p0->f0 = r0;
	float r1 = FUN_141b12f30();
	apThis->p0->f4 = r1;
	float r2 = FUN_141b12f30();
	apThis->p0->f8 = r2;
	float r3 = FUN_141b12f30();
	apThis->p0->fc = r3;
	float r4 = FUN_141b12f30();
	apThis->p0->f10 = r4;
	float r5 = FUN_141b12f30();
	apThis->p0->f14 = r5;
	float r6 = FUN_141b12f30();
	apThis->p0->f20 = r6;
	apThis->p0->f1c = r6;
	apThis->p0->f18 = r6;
	FUN_1405b4890(apThis->p8->u60, apArg1->u88, apThis->p0);
	return 1;
}
}   // namespace f4m_140cb1a50

// @f4 0x140cb1b10
namespace f4m_140cb1b10 {
class TESForm;

class FormOrder
{
public:
    int FUN_1404b07c0(const TESForm* form) const;
};

// Orders two forms by their position in the referenced list; missing forms sort first.
struct FormOrderCompare
{
    const FormOrder* const* order;

    int FUN_140cb1b10(const TESForm* first, const TESForm* second) const;
};

int FormOrderCompare::FUN_140cb1b10(const TESForm* first, const TESForm* second) const
{
    int firstIndex = first ? (*order)->FUN_1404b07c0(first) : -2;
    int secondIndex = second ? (*order)->FUN_1404b07c0(second) : -2;
    if (firstIndex < secondIndex)
        return -1;
    return firstIndex > secondIndex;
}
}   // namespace f4m_140cb1b10

// @f4 0x140cb1bb0
namespace f4m_140cb1bb0 {
// addr: 0x140cb1bb0
// src: public symbol name, PC_PDB_2019 0x140cb1bb0

class TESObjectREFR;
class TESRace;

class TESCondition_140cb1bb0
{
public:
    bool FUN_14072af80(TESObjectREFR* apRef, TESObjectREFR* apTarget) const;
};

class BGSHeadPart_140cb1bb0
{
public:
    bool FUN_140566bc0();
    bool FUN_140566bf0(TESRace* apRace) const;

private:
    char cPad0[0x70];

public:
    char cFlags;                        // 0x070
    int  iType;                         // 0x074

private:
    char cPad1[0x168 - 0x078];

public:
    TESCondition_140cb1bb0 kCondition;            // 0x168
};

bool FUN_140566c20(int aiValue);

// One per-type list of head parts: an inline heap allocator followed by the element count.
struct HeadPartList_140cb1bb0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

// The head part lists of one character, one list per head part type.
class ChargenHeadPartStore_140cb1bb0
{
public:
    char cPad0[0x58];
    TESObjectREFR* pRef;                // 0x058
    char cPad1[0x98 - 0x60];
    HeadPartList_140cb1bb0 kParts[25];            // 0x098
    char cPad2[0x519 - (0x98 + 25 * 0x18)];

    bool bTestConditions;               // 0x519
};

class Functor_140cb1bb0
{
public:
    int FUN_140cb1bb0(BGSHeadPart_140cb1bb0* apPart);

private:
    TESRace*& m_race;                   // 0x00
    int& m_gender;                      // 0x08
    ChargenHeadPartStore_140cb1bb0* m_store;      // 0x10
    TESObjectREFR*& m_ref;              // 0x18
};

static inline bool AddPartX(HeadPartList_140cb1bb0& kList, BGSHeadPart_140cb1bb0* apPart)
{
    const uint32_t uiCapacity = kList.allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kList.allocator);
    const uint32_t uiIndex = kList.base.AddUninitialized(kFunctor, uiCapacity, sizeof(BGSHeadPart_140cb1bb0*));
    if (uiIndex == (uint32_t)-1)
        return false;
    BGSHeadPart_140cb1bb0** ppSlot = reinterpret_cast<BGSHeadPart_140cb1bb0**>(kList.allocator.data) + uiIndex;
    if (ppSlot)
        *ppSlot = apPart;
    return true;
}

int Functor_140cb1bb0::FUN_140cb1bb0(BGSHeadPart_140cb1bb0* apPart)
{
    int bResult = 1;
    if (FUN_140566c20(apPart->iType) && apPart->FUN_140566bf0(m_race))
    {
        bool bFits;
        if (!m_gender)
            bFits = !(((unsigned int)apPart->cFlags >> 2) & 1);
        else
            bFits = !(((unsigned int)apPart->cFlags >> 1) & 1);
        if (bFits && (!m_store->bTestConditions || (apPart->FUN_140566bc0() && apPart->kCondition.FUN_14072af80(m_store->pRef, m_ref))))
        {
            HeadPartList_140cb1bb0& kList = m_store->kParts[apPart->iType];
            const uint32_t uiCapacity = kList.allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kList.allocator);
            const uint32_t uiIndex = kList.base.AddUninitialized(kFunctor, uiCapacity, sizeof(BGSHeadPart_140cb1bb0*));
            if (uiIndex != (uint32_t)-1)
            {
                BGSHeadPart_140cb1bb0** ppSlot = reinterpret_cast<BGSHeadPart_140cb1bb0**>(kList.allocator.data) + uiIndex;
                if (ppSlot)
                    *ppSlot = apPart;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140cb1bb0

// @f4 0x140cb1cc0
namespace f4m_140cb1cc0 {
// The axis-mapping lambda of the character generator: reads one axis from a string such as "x", "-Y" or "z".
struct lambda_e31c5500fd32bcae62008a944175aa26
{
    bool operator()(int* arAxes, int aeAxisEntry, const char* apStringToParse) const;
};

// True when the string exists and is not empty.
static __forceinline bool HasText(const char* apString)
{
    return apString && *apString;
}

// src: PC_PDB_2019 0x140cb1cc0
// Lower-case letters name the first three axes and upper-case the next three; a leading '-' flips the axis. Returns
// whether the axis read differs from the default for that entry. An absent or empty string leaves the default.
// Q14: the null-or-empty test goes through the inlined HasText helper and the empty case falls into the common
// return: written as one condition with an early return the compiler folds the return value instead of reading it.
bool lambda_e31c5500fd32bcae62008a944175aa26::operator()(int* arAxes, int aeAxisEntry, const char* apStringToParse) const
{
    bool bChanged = false;
    if (!HasText(apStringToParse))
    {
        arAxes[aeAxisEntry] = aeAxisEntry;
    }
    else
    {
        unsigned int iNegative = (*apStringToParse == '-') ? 1 : 0;
        char cAxis = apStringToParse[iNegative];
        int iAxis;
        if (cAxis > 'a')
            iAxis = (char)(cAxis - 'x');
        else
            iAxis = (char)(cAxis - 'X');
        if (aeAxisEntry >= 3)
            iAxis += 3;
        ++iAxis;
        if (iNegative == 1)
            iAxis = -iAxis;
        arAxes[aeAxisEntry] = iAxis;
        if (iAxis != aeAxisEntry + 1)
            bChanged = true;
    }
    return bChanged;
}
}   // namespace f4m_140cb1cc0

// @f4 0x140cb1ff0
namespace f4m_140cb1ff0 {
namespace BGSCharacterMorph
{
    struct Group
    {
        BSFixedString name;
    };

    struct Region
    {
        char pad00[0x30];
        BSFixedString groupName;
        int regionType;
        int headPartType;
        char pad40[0x48];
        unsigned int formID;
    };
}

struct HeadPart;
struct HeadPartList : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const { return size == 0; }
    HeadPart* const* begin() const
    {
        return empty() ? 0 : static_cast<HeadPart* const*>(data);
    }

    HeadPart* const* end() const
    {
        return empty() ? 0 : static_cast<HeadPart* const*>(data) + size;
    }
};

struct RaceChargenData
{
    char pad00[0x698];
    const HeadPartList* const* headParts[2];
};

struct ChargenNPC
{
    char pad00[0x1b8];
    const RaceChargenData* race;
};

struct NoOpPreviousValueFunctor {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);

    template <class T>
    inline unsigned int CRC(const T& val, unsigned int seed = 0)
    {
        unsigned int crc;
        GenerateCRC(crc, static_cast<unsigned int>(val), seed);
        return crc;
    }
}

template <class Key, class Value>
struct ChargenTable;

typedef ChargenTable<unsigned int, const BGSCharacterMorph::Group*> MorphGroupTable;
typedef ChargenTable<int, unsigned int> HeadPartTable;

struct RegionVisitor;
struct HeadPartVisitor;

extern "C"
{
    unsigned int FUN_141b42170(const BSFixedString* string);
    int FUN_1405a2560(ChargenNPC* npc);
    int FUN_140cb23d0(const HeadPartVisitor* visitor, HeadPart* part);
    bool FUN_140cb5340(MorphGroupTable* table, void* entries, unsigned int crc,
                       const unsigned int& formID, const BGSCharacterMorph::Group* const& group,
                       NoOpPreviousValueFunctor& previous);
    void FUN_140cba2f0(MorphGroupTable* table);
    bool FUN_140b439e0(HeadPartTable* table, void* entries, unsigned int crc,
                       const int& type, const unsigned int& formID, NoOpPreviousValueFunctor& previous);
    void FUN_140b45880(HeadPartTable* table);
}

template <class Key, class Value>
struct ChargenTable
{
    char pad00[0x20];
    void* entries;
};

struct ChargenState
{
    char pad00[0x60];
    ChargenNPC* npc;
    char pad68[0x1b8];
    MorphGroupTable morphGroupMap;
    char pad248[0x38];
    HeadPartTable headPartMap;
    char pad2a8[0x30];
    const BGSCharacterMorph::Group* const* morphGroups;
};

struct RegionVisitor
{
    const unsigned int& groupCount;
    ChargenState* state;
};

struct HeadPartVisitor
{
    const BGSCharacterMorph::Region*& region;
    ChargenState*& state;
};

inline void SetAtMorph(MorphGroupTable* table, const unsigned int& key, const BGSCharacterMorph::Group* const& val)
{
    const unsigned int crc = BSCRC32::CRC(key);
    NoOpPreviousValueFunctor prev;
    while (!FUN_140cb5340(table, table->entries, crc, key, val, prev))
        FUN_140cba2f0(table);
}
inline void SetAtHeadPart(HeadPartTable* table, const int& key, const unsigned int& val)
{
    const unsigned int crc = BSCRC32::CRC(key);
    NoOpPreviousValueFunctor prev;
    while (!FUN_140b439e0(table, table->entries, crc, key, val, prev))
        FUN_140b45880(table);
}

// src: PC_PDB_2019 0x140cb1ff0
extern "C" int FUN_140cb1ff0(RegionVisitor* visitor, const BGSCharacterMorph::Region* apRegion)
{
    if (FUN_141b42170(&apRegion->groupName) != 0)
    {
        unsigned int index = 0;
        const unsigned int count = visitor->groupCount;
        if (count != 0)
        {
            ChargenState* state = visitor->state;
            const BSStringPool::Entry* name = apRegion->groupName.pData;
            const BGSCharacterMorph::Group* const* groups = state->morphGroups;
            do
            {
                const BGSCharacterMorph::Group* pgroup = *groups;
                if (pgroup->name.pData == name)
                {
                    unsigned int formID = apRegion->formID;
                    SetAtMorph(&state->morphGroupMap, formID, pgroup);

                    break;
                }
                ++index;
                ++groups;
            } while (index < count);
        }
    }

    if (apRegion->regionType < 0x1a)
    {
        HeadPartVisitor headPartVisitor = {apRegion, visitor->state};
        ChargenNPC* npc = headPartVisitor.state->npc;
        const RaceChargenData* race = npc->race;
        const int sex = FUN_1405a2560(npc);
        const HeadPartList* const* headParts = race->headParts[sex];
        if (headParts && *headParts)
        {
            const HeadPartList& parts = **headParts;
            HeadPart* const* part = parts.begin();
            HeadPart* const* end = parts.end();
            for (; part != end; ++part)
            {
                if (FUN_140cb23d0(&headPartVisitor, *part) != 1)
                    break;
            }
        }
    }

    {
        const int etype = apRegion->headPartType;
        if (etype != 10)
        {
            unsigned int formID = apRegion->formID;
            SetAtHeadPart(&visitor->state->headPartMap, etype, formID);
        }
    }
    return 1;
}
}   // namespace f4m_140cb1ff0
