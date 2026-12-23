// src/f4staging/f4blk_140db0000_a_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140dba280
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140dba280 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemContext {
    uint32_t oldCtx;
    AutoMemContext(uint32_t ctx) : oldCtx(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~AutoMemContext() {
        DAT_146a8c9c0 = oldCtx;
    }
};

extern uint32_t DAT_1438cce04;
extern float DAT_1437929a0;
extern float DAT_1437929b8;
extern NiPoint3 DAT_145c08da0;

namespace BSRandom {
    float Float(float afMin, float afMax);
}

class ActorValueInfo;
class ActorValue {
public:
    uint8_t pad00[0xa8];
    ActorValueInfo* pSomeAV;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo& arAV);
    uint8_t pad[0x38];
};

class AIProcess {
public:
    AIProcess();
    void StartMountDismountTimer();
    void ClearMountDismountTimer();
    uint8_t pad00[0xdf];
    uint8_t ucProcessLevel;
    uint8_t padE0[0xe8 - 0xe0];
};

template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    explicit BSPointerHandle(uint32_t h = 0) { this->handle = h; }
    BSPointerHandle(const BSPointerHandle& o) { this->handle = o.handle; }
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

class Actor;
class ProcessLists {
public:
    void AddActorToTempChangeList(Actor* apActor);
    void AddReference(BSPointerHandle<Actor> aHandle, PROCESS_TYPE aeType);
};

extern BSPointerHandle<Actor> FUN_1400229c0(Actor* apActor);

struct GlobalFlagObj1 {
    uint8_t pad[0x1010];
    bool bFlag1010;
};
extern GlobalFlagObj1* DAT_1458cf080;

struct GlobalFlagObj2 {
    uint8_t pad[0x360];
    uint32_t uiFlags360;
    bool IsFlagBit1Set() const { return (uiFlags360 & 2) != 0; }
};
extern GlobalFlagObj2* DAT_145a73360;

extern ProcessLists* DAT_1458cee98;

struct AITimeStamp {
    float fTimeStamp;
    AITimeStamp() {}
    explicit AITimeStamp(float f) : fTimeStamp(f) {}
};

class ActorVtable {
public:
    virtual void v0();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85();
    virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100();
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105();
    virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140();
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145();
    virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150();
    virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160();
    virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165();
    virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170();
    virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180();
    virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185();
    virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190();
    virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199(); virtual void v200();
    virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204(); virtual void v205();
    virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209(); virtual void v210();
    virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215();
    virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219(); virtual void v220();
    virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225();
    virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229(); virtual void v230();
    virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239(); virtual void v240();
    virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245();
    virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249(); virtual void v250();
    virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255();
    virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259(); virtual void v260();
    virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265();
    virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269(); virtual void v270();
    virtual void v271(); virtual void v272(); virtual void v273();
    virtual void vfunc_274(bool abFlag);
    virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284();
    virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289();
    virtual void v290(); virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294();
    virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299();
    virtual void v300(); virtual void v301();
    virtual void CreateActorMover();
};

class Actor : public ActorVtable {
public:
    void SetProcessMe(bool abProcessMe, bool abFlag);
    BSPointerHandle<Actor> CreateRefHandle() {
        if ((uiRefCount & 0x3ff) == 0) {
            return BSPointerHandle<Actor>(DAT_1438cce04);
        }
        return FUN_1400229c0(this);
    }
    int GetProcessLevel() const {
        return pCurrentProcess ? static_cast<int>(pCurrentProcess->ucProcessLevel) : -1;
    }
    void SetMountDismount(bool abVal) {
        if (abVal) actorFlags.uiFlags |= 8u;
        else actorFlags.uiFlags &= ~8u;
        if (GetProcessLevel() <= 1 && GetProcessLevel() >= 0) {
            if (abVal) pCurrentProcess->StartMountDismountTimer();
            else pCurrentProcess->ClearMountDismountTimer();
        }
    }

protected:
    void ConstructorInitialize(bool abAddToProcessLists);

public:
    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;                 // 0x010
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;                   // 0x01a
    uint8_t pad1B[0x28 - 0x1b];
    uint32_t uiRefCount;                 // 0x028
    uint8_t pad2C[0x130 - 0x2c];
    struct ActorStateData {
        uint32_t state1;
        uint32_t state2;
        void SetAllowFlying(bool b) { if (b) state2 |= 0x100; else state2 &= ~0x100; }
    } actorState;
    uint8_t pad138[0x2d0 - 0x138];
    struct NiTFlags {
        uint32_t m_uFlags;
        void ClearAll() { m_uFlags = 0; }
        void SetFlags(uint32_t f) { m_uFlags |= f; }
    } m_uFlags;
    float fUpdateTargetTimer;            // 0x2d4
    NiPoint3 EditorLocCoord;             // 0x2d8
    NiPoint3 EditorLocRot;               // 0x2e4
    void* pEditorLocForm;                // 0x2f0
    void* pEditorLocation;               // 0x2f8
    AIProcess* pCurrentProcess;          // 0x300
    void* pActorMover;                   // 0x308
    void* pSpeakingAnimArchType;         // 0x310
    uint8_t pad318[0x320 - 0x318];
    void* pInitialPackage;               // 0x320
    void* pCombatController;             // 0x328
    void* pVendorFaction;                // 0x330
    ActorValueStorage AVStorage;         // 0x338
    void* pExclusiveBranch;              // 0x370
    uint32_t eCriticalStage;             // 0x378
    uint32_t hDialogueItemTarget;        // 0x37c
    uint8_t pad380[0x384 - 0x380];
    uint32_t hMyKiller;                  // 0x384
    float fCheckMyDeadBodyTimer;         // 0x388
    float fVoiceTimer;                   // 0x38c
    float fVoiceLengthTotal;             // 0x390
    float fUnderWaterTimer;              // 0x394
    uint8_t pad398[0x39c - 0x398];
    int32_t iActionValue;                // 0x39c
    float fTimeronAction;                // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer; // 0x3a4
    uint32_t iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;               // 0x3ac
    uint8_t pad3B0[0x3c8 - 0x3b0];
    void* pMagicCastersA[4];             // 0x3c8
    void* pSelectedSpell[4];             // 0x3e8
    void* pCastPowerItems;               // 0x408
    void* pSelectedPower;                // 0x410
    void* pRace;                         // 0x418
    void* pPerks;                        // 0x420
    uint8_t pad428[0x43c - 0x428];
    struct ActorFlags {
        uint32_t uiFlags;
        uint32_t uiMoreFlags;
        void Clear() { uiFlags = 0; uiMoreFlags = 0; }
        void InitFlags() { uiFlags = (uiFlags & ~3u) | 0x104u; }
        void SetBit3(bool b) { if (b) uiFlags |= 8u; else uiFlags &= ~8u; }
    } actorFlags;
    uint8_t pad444[0x474 - 0x444];
    float fLastUpdate;                   // 0x474
    uint32_t iLastSeenTime;              // 0x478
    float fArmorRating;                  // 0x47c
    float fArmorBaseFactorSum;           // 0x480
    uint32_t nVisFlags : 4;              // 0x484
    bool bRaceSwitchPending : 1;         // 0x488
    int8_t cSoundCallBackSet;            // 0x489
};

// src: PC_PDB_2019 0x140dba280
void Actor::ConstructorInitialize(bool abAddToProcessLists) {
    AutoMemContext memCtx(0x65);
    iFormFlags |= 0x200000;
    pActorMover = 0;
    pCurrentProcess = 0;
    pCastPowerItems = 0;
    cFormType = 0x41;
    pRace = 0;
    fEquippedWeight = -1.0f;
    fLastUpdate = -1.0f;
    iLastSeenTime = 0;
    eCriticalStage = 0;
    m_uFlags.ClearAll();
    actorFlags.Clear();
    SetProcessMe(true, false);
    m_uFlags.SetFlags(0x10602180);
    vfunc_274(true);
    m_uFlags.SetFlags(0x20000000);
    actorState.SetAllowFlying(true);
    actorFlags.InitFlags();
    hMyKiller = DAT_1438cce04;
    fUpdateTargetTimer = BSRandom::Float(DAT_1437929a0, DAT_1437929b8);
    nVisFlags = 0;
    pEditorLocation = 0;
    pEditorLocForm = 0;
    EditorLocCoord = DAT_145c08da0;
    EditorLocRot = DAT_145c08da0;
    fCheckMyDeadBodyTimer = 0.0f;
    CreateActorMover();
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    AVStorage.RemoveBaseActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pSomeAV);
    iActionValue = 0;
    fTimeronAction = 0.0f;
    pSpeakingAnimArchType = 0;
    pInitialPackage = 0;
    pCurrentProcess = 0;
    hDialogueItemTarget = 0;
    cSoundCallBackSet = -1;
    fVoiceTimer = -1.0f;
    fVoiceLengthTotal = -1.0f;
    pCombatController = 0;
    AIProcess* pProc = static_cast<AIProcess*>(MemoryManager::Instance().Allocate(sizeof(AIProcess), 0, false));
    pCurrentProcess = pProc ? new (pProc) AIProcess() : 0;
    if (abAddToProcessLists) {
        if (!DAT_1458cf080->bFlag1010 && !DAT_145a73360->IsFlagBit1Set()) {
            DAT_1458cee98->AddActorToTempChangeList(this);
        } else {
            DAT_1458cee98->AddReference(CreateRefHandle(), PROCESS_TYPE_LOW);
        }
    }
    for (int i = 0; i < 4; ++i) {
        pMagicCastersA[i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        pSelectedSpell[i] = 0;
    }
    bRaceSwitchPending = false;
    fCalculateVendorFactionTimer = AITimeStamp(-3.402823466e+38f);
    pSelectedPower = 0;
    pExclusiveBranch = 0;
    pVendorFaction = 0;
    iIntimidateBribeDayStamp = 0x7fffffff;
    fUnderWaterTimer = 0.0f;
    SetMountDismount(false);
    pPerks = 0;
}
}   // namespace f4m_140dba280
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
