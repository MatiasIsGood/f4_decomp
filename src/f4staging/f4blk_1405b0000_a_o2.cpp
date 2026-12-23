// src/f4staging/f4blk_1405b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405ba130
namespace f4m_1405ba130 {
struct Obj {
    char m_pad_0x0[0x258];
    void* m_value;
};

void* FUN_1405ba130(Obj* self) { return self->m_value; }
}   // namespace f4m_1405ba130

// @f4 0x1405ba140
namespace f4m_1405ba140 {
struct Object;

struct Object
{
	char pad00[0x2e9];
	unsigned char u2e9;
};

void FUN_14065cb60(unsigned int, float);

void FUN_1405ba140(Object* apThis)
{
	FUN_14065cb60(apThis->u2e9, 1.0f);
}
}   // namespace f4m_1405ba140

// @f4 0x1405ba160
namespace f4m_1405ba160 {
struct LinkedObject
{
    uint8_t objectState[0x70];
    uint32_t flags;
    uint8_t objectData[0x21c];
    LinkedObject* linkedObject;

    bool HasDirectLink() const { return (flags & 0x100) ? true : false; }
    LinkedObject* GetDirectLink() const { return HasDirectLink() ? linkedObject : 0; }
};

LinkedObject* FUN_1405ba160(LinkedObject* object)
{
    LinkedObject* result = object->GetDirectLink();
    if (result)
        return result;
    if (!object->HasDirectLink())
    {
        object = object->linkedObject;
        if (object)
            result = object->GetDirectLink();
    }
    return result;
}
}   // namespace f4m_1405ba160

// @f4 0x1405ba1b0
namespace f4m_1405ba1b0 {
enum SEX { kMale, kFemale };

class BGSHeadPart {
public:
    enum HeadPartType : int;

    bool SupportsFemale() const { return (~(static_cast<unsigned int>(flags) >> 1) & 1) != 0; }
    bool SupportsMale() const { return (~(static_cast<unsigned int>(flags) >> 2) & 1) != 0; }
    HeadPartType GetType() const { return type; }

private:
    uint8_t formAndModels[0x70];
    int8_t flags;
    HeadPartType type;
};

class TESRace {
public:
    BGSHeadPart* GetDefaultHeadPart(SEX sex, BGSHeadPart::HeadPartType type) const;
};

// src: reasoned; recognizes head parts with race defaults.
bool IsSelectedValue(int type);

class TESNPC {
public:
    void RemoveInvalidHeadParts(bool checkRace, bool addDefaults, bool includeExtraParts);
    SEX GetSex();
    void RemoveHeadPart(BGSHeadPart* part, bool includeExtraParts);
    bool AddHeadPart(BGSHeadPart* part, bool replaceSameType, bool rejectDefault, bool includeExtraParts);

private:
    BGSHeadPart* GetHeadPart(int index) const { return headParts ? headParts[index] : nullptr; }

    uint8_t actorBaseAndRaceComponent[0x1B8];
    TESRace* race;
    uint8_t npcAppearance[0x110];
    BGSHeadPart** headParts;
    uint8_t faceData[0x10];
    uint8_t numHeadParts;
};

// src: PC_PDB_2019 0x1405ba1b0
void TESNPC::RemoveInvalidHeadParts(bool, bool addDefaults, bool includeExtraParts) {
    for (int index = 0; index < numHeadParts; ++index) {
        BGSHeadPart* headPart = GetHeadPart(index);
        if (!headPart)
            continue;

        SEX sex = GetSex();
        if ((sex != kFemale || headPart->SupportsFemale()) && (sex != kMale || headPart->SupportsMale()))
            continue;

        RemoveHeadPart(headPart, includeExtraParts);
        --index;
        if (addDefaults && race && IsSelectedValue(headPart->GetType())) {
            BGSHeadPart::HeadPartType type = headPart->GetType();
            TESRace* npcRace = race;
            BGSHeadPart* defaultPart = npcRace->GetDefaultHeadPart(GetSex(), type);
            AddHeadPart(defaultPart, true, false, includeExtraParts);
        }
    }
}
}   // namespace f4m_1405ba1b0

// @f4 0x1405ba430
namespace f4m_1405ba430 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class TESRace
{
public:
    bool IsFlagSet() const { return (flags >> 1) & 1; }

    char pad00[0x1a0];
    uint32_t flags;                 // 0x1a0
};

// Stand-in for the scatter table base; its destructor is FUN_1405cc030.
class Table_FUN_1405cc030
{
public:
    ~Table_FUN_1405cc030() throw();
    void* data[4];
};

struct RemoveInvalidFunctor
{
    TESRace*& prace;
    bool& abWarn;
};

void FUN_1405c4e80(Table_FUN_1405cc030* table, const RemoveInvalidFunctor& functor);

class SliderMap_1405ba430
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    char pad00[8];
    Table_FUN_1405cc030 table;      // 0x08
};

class TESNPC
{
public:
    void RemoveInvalidSliderValues(bool abWarn);

    char pad000[0x1b8];
    TESRace* pRace;                 // 0x1b8
    char pad1c0[0x2f8 - 0x1c0];
    SliderMap_1405ba430* pMorphSliderValues;    // 0x2f8
};

// src: PC_PDB_2019 0x1405ba430
void TESNPC::RemoveInvalidSliderValues(bool abWarn)
{
    if (pMorphSliderValues)
    {
        TESRace* prace = pRace;
        if (prace)
        {
            if (prace->IsFlagSet())
            {
                RemoveInvalidFunctor functor = { prace, abWarn };
                FUN_1405c4e80(&pMorphSliderValues->table, functor);
            }
            else
            {
                delete pMorphSliderValues;
                pMorphSliderValues = 0;
            }
        }
    }
}
}   // namespace f4m_1405ba430

// @f4 0x1405ba690
namespace f4m_1405ba690 {
// src: PC_PDB_2019 0x1405ba690
extern "C" float DAT_142c48d60;
extern "C" int FUN_1405a2560(void* npc);
struct Race { char pad[0x180]; float heights[2]; };
struct NPC { char pad[0x14]; int kind; char pad2[0x102]; Race* race; };
float FUN_1405ba690(NPC* self, Race* overrideRace) {
    float result = DAT_142c48d60;
    if (self->kind != 7) {
        Race* race = overrideRace ? overrideRace : *(Race**)((char*)self + 0x1b8);
        if (race) {
            int sex = FUN_1405a2560(self);
            if ((unsigned int)sex <= 1) result = race->heights[sex];
            else result = 0.0f;
        }
    }
    return result;
}
}   // namespace f4m_1405ba690

// @f4 0x1405bac40
namespace f4m_1405bac40 {
// src: REASONED copies the observed fields in order.
void CopyDword0To278And4To27CAnd8To280(uint32_t* dest, const uint32_t* src) {
    dest[158] = src[0];
    dest[159] = src[1];
    dest[160] = src[2];
}
}   // namespace f4m_1405bac40

// @f4 0x1405bac70
namespace f4m_1405bac70 {
// addr: 0x1405bac70
// src: PC_PDB_2019 0x1405bac70
// src: reasoned from the name TESNPC::ConvertFloatToMorphWeight(afWeight, arkWeight), blends the three body morph corners over a weight of 0 to 100

struct NiPoint3_1405bac70
{
    float x, y, z;

    NiPoint3_1405bac70() {}
    NiPoint3_1405bac70(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3_1405bac70& operator=(const NiPoint3_1405bac70& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; return *this; }
    NiPoint3_1405bac70 operator+(const NiPoint3_1405bac70& arPt) const { return NiPoint3_1405bac70(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3_1405bac70 operator*(float afScalar) const { return NiPoint3_1405bac70(x * afScalar, y * afScalar, z * afScalar); }
};

extern NiPoint3_1405bac70 DAT_1438487a0;     // morph weight at 0
extern NiPoint3_1405bac70 DAT_1438487b0;     // morph weight at 100
extern NiPoint3_1405bac70 DAT_1438487c0;     // morph weight at 50

class TESNPC_1405bac70
{
public:
    static void FUN_1405bac70(float afWeight, NiPoint3_1405bac70& arkWeight);
};

void TESNPC_1405bac70::FUN_1405bac70(float afWeight, NiPoint3_1405bac70& arkWeight)
{
    if (!(afWeight >= 50.0f))
    {
        float t = afWeight * 0.02f;
        arkWeight = DAT_1438487a0 * (1.0f - t) + DAT_1438487c0 * t;
    }
    else
    {
        float t = (afWeight - 50.0f) * 0.02f;
        arkWeight = DAT_1438487c0 * (1.0f - t) + DAT_1438487b0 * t;
    }
}
}   // namespace f4m_1405bac70

// @f4 0x1405bad50
namespace f4m_1405bad50 {
extern void* DAT_143715478;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143715478.
void* FUN_1405bad50()
{
    return &DAT_143715478;
}
}   // namespace f4m_1405bad50

// @f4 0x1405bad60
namespace f4m_1405bad60 {
extern "C" int FUN_1405a2560(void* self);
extern "C" void* FUN_14006b2a0();

struct Cls_1405bad60 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x78];
    void* unk90;
    uint8_t unk98[0x120];
    void* unk1b8;
};

extern "C" void* FUN_1405bad60(Cls_1405bad60* self)
{
    void* result = nullptr;
    if (self->unk14 == 7) {
        if (FUN_1405a2560(self) == 1) {
            FUN_14006b2a0();
            void* p = FUN_14006b2a0();
            result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x88);
            if (result != nullptr) {
                return result;
            }
        }
        FUN_14006b2a0();
        void* p = FUN_14006b2a0();
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x78);
        if (result != nullptr) {
            return result;
        }
    }
    result = self->unk90;
    if (result != nullptr) {
        return result;
    }
    void* rdi = self->unk1b8;
    if (rdi != nullptr) {
        int sex = FUN_1405a2560(self);
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + static_cast<int64_t>(sex) * 8 + 0x368);
    }
    return result;
}
}   // namespace f4m_1405bad60

// @f4 0x1405badf0
namespace f4m_1405badf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class ActorValueInfo;
class TESClass;

class ActorValue
{
public:
    void* pad00;
    ActorValueInfo* pActionPoints;      // +0x08
    char pad10[0xd8 - 0x10];
    ActorValueInfo* pHealth;            // +0xd8
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSPropertySheet
{
public:
    float GetPropertyValue(const ActorValueInfo& arActorValue) const throw();

    void* vfptr;
    void* pProperties;
};

class TESRace
{
public:
    char pad00[0xa8];
    BGSPropertySheet PropertySheet;
};

class TESActorBaseData
{
public:
    unsigned short GetLevel() const throw();

    char pad00[0x1a0 - 0x68];
};

namespace NPCAutoCalc
{
    class AVWeightPairPool
    {
    public:
        char Attributes[0x20];
        char Skills[0x20];
    };
    AVWeightPairPool* GetAVWeightPairPool() throw();
}

struct NPC_DATA
{
    short sHealth;
    short sActionPoints;
};

struct WeightedAttributeList
{
    void* pHead;
};

extern int FUN_1405c17c0(WeightedAttributeList* apList, void* apPool, ActorValueInfo* apActorValue, TESClass* apClass) throw();
extern void FUN_1405c1880(void* apNPC, int aiLevel, WeightedAttributeList* apList, int aiCount, int aiTotal, int aiValue) throw();

extern int DAT_1437152d8, DAT_1437152dc, DAT_143715520, DAT_143715568, DAT_143715550;
extern float DAT_14372afc8, DAT_14372afe0;

class TESNPC
{
public:
    virtual ~TESNPC();
    void AutoCalcSkillsAttributes();

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    char pad18[0x68 - 0x18];
    TESActorBaseData ActorData;         // +0x068
    BGSPropertySheet PropertySheet;     // +0x1a0
    void* pRaceFormVtable;              // +0x1b0
    TESRace* pFormRace;                 // +0x1b8
    char pad1c0[0x238 - 0x1c0];
    NPC_DATA data;                      // +0x238
    TESClass* pCl;                      // +0x240
};

// src: PC_PDB_2019 0x1405badf0
void TESNPC::AutoCalcSkillsAttributes()
{
    ScopedMemoryContext scope(0x65);
    NPCAutoCalc::AVWeightPairPool* pool = NPCAutoCalc::GetAVWeightPairPool();
    TESRace* race = pFormRace;
    TESClass* npcClass = pCl;
    DAT_1437152d8 = DAT_1437152d8 < 0 ? DAT_143715520 : DAT_1437152d8;
    DAT_1437152dc = DAT_1437152dc < 0 ? DAT_143715568 : DAT_1437152dc;
    int level = ActorData.GetLevel() - 1;
    int levelHealth = (int)(level * (uiFormID == 7 ? DAT_14372afc8 : DAT_14372afe0));

    int raceHealth = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) : 0;
    data.sHealth = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) + raceHealth + levelHealth;

    int raceActionPoints = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) : 0;
    data.sActionPoints = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) + raceActionPoints;

    WeightedAttributeList weightedAttributeList;
    weightedAttributeList.pHead = 0;
    int total = FUN_1405c17c0(&weightedAttributeList, pool->Attributes, BSTSingletonImplicit<ActorValue>::QInstance().pHealth, npcClass);
    total += FUN_1405c17c0(&weightedAttributeList, pool->Skills, BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints, npcClass);
    FUN_1405c1880(this, level, &weightedAttributeList, 3, total, DAT_143715550);
}
}   // namespace f4m_1405badf0

// @f4 0x1405bafe0
namespace f4m_1405bafe0 {
struct ActorValueInfo;

// Singleton of actor values returned by BSTSingletonImplicit<ActorValue>::QInstance.
struct ActorValueSingleton {
    char reserved0[8];
    const ActorValueInfo* pACTION_POINTS; // +0x08
    char reserved1[0xC8];
    const ActorValueInfo* pHEALTH; // +0xD8
};

// src: PDB 1.10.155
// Auto-calculated actor value fields in the NPC record.
struct TESNPCData {
    char reserved0[0x238];
    short sAutoCalcHealth; // +0x238
    short sAutoCalcActionPoints; // +0x23A
};

struct TESNPC {
    TESNPCData data;
};

// src: PDB 1.10.155
extern "C" ActorValueSingleton* FUN_14006b1f0();

// src: PDB 1.10.155 - TESNPC::ModAutoCalcActorValue
__int64 FUN_1405bafe0(TESNPC* pNpc, const ActorValueInfo* arInfo, int aiAmount, bool* abCapped)
{
    *abCapped = false;
    if (aiAmount > 0)
    {
        if (arInfo == FUN_14006b1f0()->pHEALTH)
        {
            pNpc->data.sAutoCalcHealth += aiAmount;
            return 0;
        }
        if (arInfo == FUN_14006b1f0()->pACTION_POINTS)
            pNpc->data.sAutoCalcActionPoints += aiAmount;
    }
    return 0;
}
}   // namespace f4m_1405bafe0
