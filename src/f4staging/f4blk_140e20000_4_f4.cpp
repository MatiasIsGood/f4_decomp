// src/f4staging/f4blk_140e20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140e24290
namespace f4m_140e24290 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo &arActorValue) const;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
template <class T> class NiPointer {
public:
    NiPointer() : p(0) {}
    ~NiPointer() {
        T *ptr = p;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    operator T *() const { return p; }
    T *operator->() const { return p; }
    T *p;
};
class BGSAttackData : public NiRefObject {
public:
    char name[0x28 - 0x10];
    unsigned int flags;
    bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class BGSAttackDataMap : public NiRefObject {
public:
    bool FindAttackData(const BSFixedString &arEvent, NiPointer<BGSAttackData> &arspAttackData) const;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
template <class T> class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T *ptr = p;
        if (ptr) {
            unsigned int uiCount = _InterlockedDecrement(&ptr->refCount);
            if (uiCount == 0)
                delete ptr;
        }
    }
    T *p;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
    T *pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};
class AIProcess {
public:
    char pad000[0x18b];
    bool b18b;
    bool b18c;
};
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void v266();
    virtual void v267();
    virtual void v268();
    virtual void v269();
    virtual void v270();
    char pad08[0x12];
    unsigned char cFormType;
};
class Actor : public TESObjectREFR {
public:
    virtual bool IsPowerAttackCoolingDown() const;
    const NiPointer<BGSAttackDataMap> &GetAttackDataMap() const;
    const ActorValueInfo &GetActionCostActorValue() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    char pad20[0x58 - 0x20];
    ActorValueOwner avOwner;
    char pad60[0x328 - 0x60];
    AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *DAT_1459d6fd0;

class CombatFormulas {
public:
    static float CalcAttackActionPointsDrain(ActorValueOwner *apActor, BGSAttackData *apAttackData, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
};
namespace SendHUDMessage {
void SendFlashMeterMessage(const ActorValueInfo &arActorValue);
}

class BGSActionData {
public:
    virtual ~BGSActionData();
    TESObjectREFR *pSource;
    char pad10[0x24 - 0x10];
    BGSEquipIndex EquipIndex;
    BSFixedString strAttack;
    char pad30[0x38 - 0x30];
    int iResult;
};

namespace ActorStateManager {
// src: PC_PDB_2019 0x140e24290
bool TestInterpretedAction(BGSActionData &arData)
{
    bool bResult = true;
    TESObjectREFR *pSource = arData.pSource;
    if (pSource) {
        Actor *pActor = pSource->cFormType == 0x41 ? static_cast<Actor *>(pSource) : 0;
        if (pActor) {
            AIProcess *pProcess = pActor->currentProcess;
            if (!pProcess || pProcess->b18c || pProcess->b18b) {
                NiPointer<BGSAttackData> spattackData;
                pActor->GetAttackDataMap()->FindAttackData(arData.strAttack, spattackData);
                if (spattackData) {
                    const ActorValueInfo &rCost = pActor->GetActionCostActorValue();
                    if (spattackData->GetFlag(2) && pActor->IsPowerAttackCoolingDown()) {
                        if (pActor == DAT_1459d6fd0)
                            SendHUDMessage::SendFlashMeterMessage(rCost);
                        arData.iResult = -1;
                        bResult = false;
                    } else {
                        BGSObjectInstanceT<TESObjectWEAP> weapon = pActor->GetCurrentWeapon(arData.EquipIndex);
                        float fDrain = CombatFormulas::CalcAttackActionPointsDrain(&pActor->avOwner, spattackData, weapon);
                        float fCurrent = pActor->avOwner.GetActorValue(rCost);
                        if (fDrain > 0.0f && !(fCurrent > 0.0f && fCurrent >= fDrain)) {
                            if (pActor == DAT_1459d6fd0)
                                SendHUDMessage::SendFlashMeterMessage(rCost);
                            arData.iResult = -1;
                            bResult = false;
                        }
                    }
                }
            }
        }
    } else {
        bResult = false;
    }
    return bResult;
}
}
}   // namespace f4m_140e24290
