// src/f4staging/f4blk_140e70000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x140e725c0
namespace f4m_140e725c0 {
// src: PC_PDB_2019 0x140e725c0

enum ACTOR_STANCE { ACTOR_STANCE_COUNT = 6 };
enum ACTOR_STANCE_MODIFIER { ACTOR_STANCE_MODIFIER_COUNT = 2 };

unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier);

// AnimationStanceNodeLocationData<NiPoint3>'s unset location
extern "C" NiPoint3 DAT_145c08da0;
// the stance height used when an actor has no data for a stance
extern "C" float DAT_142c4b1f0;

template <class T>
class AnimationStanceNodeLocationData {
public:
    ~AnimationStanceNodeLocationData();

    T Location;
    char pad0C[0x18];
};

struct AnimationStanceData {
    unsigned int uiKey;
    AnimationStanceNodeLocationData<NiPoint3> LocationData;
};

class AnimationStanceDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void clear() {
        AnimationStanceData* pData = (AnimationStanceData*)data;
        if (pData) {
            unsigned int uiSize = size;
            for (unsigned int i = 0; i < uiSize; ++i) pData[i].LocationData.~AnimationStanceNodeLocationData();
            Deallocate();
            size = 0;
        }
    }
    unsigned int find(unsigned int auiKey) const {
        unsigned int uiIndex = 0xFFFFFFFF;
        unsigned int uiSize = size;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i) {
            if (auiKey == ((const AnimationStanceData*)data)[i].uiKey) uiIndex = i;
        }
        return uiIndex;
    }
};

class AnimationStanceDataProvider {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void GetStanceData(void* apGraph, AnimationStanceDataArray& arStanceData);
};

class MiddleHighProcessData {
public:
    char pad00[0x350];
    AnimationStanceDataProvider* pStanceDataProvider;   // 0x350
    AnimationStanceDataArray StanceData;                // 0x358
    float fStanceHeight[6][2];                          // 0x370
    float fStanceBaseHeight;                            // 0x3a0
};

class TESRace {
public:
    char pad00[0x278];
    float fHeightScale;                                 // 0x278
};

class TESObjectREFR {
public:
    float GetScale() const;

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void* GetAnimationGraph(unsigned int auiIndex) const;   // 0x458
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual TESRace* GetVisualsRace() const;                        // 0x488
};

class Actor : public TESObjectREFR {
public:
    float GetHeight() const;
};

class AIProcess;

struct EquippedItemHeightFunctor {
    const Actor* const* ppActor;
};

void FUN_140e8a690(AIProcess* apThis, unsigned char aucSlotCount, const EquippedItemHeightFunctor& arFunctor);
struct ClearEquippedItemHeightFunctor {};

void FUN_140e8aad0(AIProcess* apThis, const ClearEquippedItemHeightFunctor& arFunctor);

class AIProcess {
public:
    void GenerateStanceData(const Actor& arActor);

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;                 // 0x08
};

void AIProcess::GenerateStanceData(const Actor& arActor) {
    if (!pMiddleHigh) return;
    void* pGraph = arActor.GetAnimationGraph(0);
    MiddleHighProcessData* pData = pMiddleHigh;
    if (pData->pStanceDataProvider && pGraph) {
        pData->pStanceDataProvider->GetStanceData(pGraph, pData->StanceData);
        const Actor* pActor = &arActor;
        EquippedItemHeightFunctor functor = {&pActor};
        FUN_140e8a690(this, 43, functor);
        float fHeight = arActor.GetHeight();
        float fRaceScale = arActor.GetVisualsRace()->fHeightScale;
        float fRaceHeight = arActor.GetScale() * fRaceScale;
        float fBase;
        if (fRaceHeight > 0.0f && fHeight - fRaceHeight > 0.0f) {
            fBase = fHeight - fRaceHeight;
        } else {
            fBase = 0.0f;
        }
        float fDefault = DAT_142c4b1f0;
        pMiddleHigh->fStanceBaseHeight = fBase;
        for (unsigned int uiStance = 0; uiStance < ACTOR_STANCE_COUNT; ++uiStance) {
            for (unsigned int uiModifier = 0; uiModifier < ACTOR_STANCE_MODIFIER_COUNT; ++uiModifier) {
                unsigned int uiKey = GetStanceKey((ACTOR_STANCE)uiStance, (ACTOR_STANCE_MODIFIER)uiModifier);
                float fValue;
                MiddleHighProcessData* pMH = pMiddleHigh;
                const NiPoint3* pLocation = 0;
                if (pMH) {
                    unsigned int uiIndex = pMH->StanceData.find(uiKey);
                    if (uiIndex < pMH->StanceData.size) {
                        pLocation = &((AnimationStanceData*)pMH->StanceData.data)[uiIndex].LocationData.Location;
                    }
                }
                if (pLocation && (DAT_145c08da0.x != pLocation->x || DAT_145c08da0.y != pLocation->y ||
                                  DAT_145c08da0.z != pLocation->z)) {
                    fValue = pMH->fStanceBaseHeight + pLocation->z;
                    if (fValue >= fHeight) fValue = fHeight;
                } else {
                    fValue = fDefault;
                }
                pMH->fStanceHeight[uiStance][uiModifier] = fValue;
            }
        }
    } else {
        pData->StanceData.clear();
        FUN_140e8aad0(this, ClearEquippedItemHeightFunctor());
        float (*pHeight)[2] = pMiddleHigh->fStanceHeight;
        const size_t halfStanceCount = ACTOR_STANCE_COUNT / 2;
        memset(pHeight, 0, halfStanceCount * sizeof(*pHeight));
        memset(pHeight + halfStanceCount, 0, (ACTOR_STANCE_COUNT - halfStanceCount) * sizeof(*pHeight));
    }
}
}   // namespace f4m_140e725c0
