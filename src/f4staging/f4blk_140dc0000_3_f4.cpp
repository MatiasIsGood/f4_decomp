// src/f4staging/f4blk_140dc0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140dc3b10
namespace f4m_140dc3b10 {
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    volatile long uiRefCount;   // 0x08
    unsigned char pad0c[0x54 - 0x0c];
    float fNonDecelerateStopDistanceScale;   // 0x54
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp && _InterlockedDecrement(&pTemp->uiRefCount) == 0)
            delete pTemp;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual void unresolved_vfunc_275();
    virtual void unresolved_vfunc_276();
    virtual bool unresolved_vfunc_277() const throw();   // slot 277 (+0x8a8)
    virtual void unresolved_vfunc_278();
    virtual void unresolved_vfunc_279();
    virtual void unresolved_vfunc_280();
    virtual void unresolved_vfunc_281();
    virtual void unresolved_vfunc_282();
    virtual void unresolved_vfunc_283();
    virtual void unresolved_vfunc_284();
    virtual void unresolved_vfunc_285();
    virtual void unresolved_vfunc_286();
    virtual void unresolved_vfunc_287();
    virtual void unresolved_vfunc_288();
    virtual void unresolved_vfunc_289();
    virtual void unresolved_vfunc_290();
    virtual bool unresolved_vfunc_291() const throw();   // slot 291 (+0x918)
    unsigned char pad08[0x48 - 0x08];
};

class TESObjectREFRHolder : public TESObjectREFR, public IAnimationGraphManagerHolder
{
public:
    unsigned char pad50[0x110 - 0x50];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    unsigned char pad08[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
protected:
    virtual bool DoShouldDecelerateToStop(float afCurrentSpeedC, float& arfNonDecelerateStopDistance) const;
    unsigned char pad08[0x8];
};

class Actor : public TESObjectREFRHolder, public MagicTarget, public ActorState
{
public:
    bool IsGraphSetGraphDriven() const throw();
protected:
    virtual bool DoShouldDecelerateToStop(float afCurrentSpeedC, float& arfNonDecelerateStopDistance) const;
};

extern bool DAT_143792a90;

namespace BGSAnimationSystemUtils
{
bool UseSpeedContoursForMovementCalculations(const Actor& arActor) throw();
}
namespace AnimationSystemUtils
{
bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& arHolder, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& arspContour) throw();
}

// src: PC_PDB_2019 0x140dc3b10
bool Actor::DoShouldDecelerateToStop(float afCurrentSpeedC, float& arfNonDecelerateStopDistance) const
{
    bool bResult = true;
    BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> spcontour;
    if (IsGraphSetGraphDriven() && !unresolved_vfunc_277() && !unresolved_vfunc_291() && DAT_143792a90
        && BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(*this))
    {
        if (AnimationSystemUtils::GetActiveContourFromHolder(*this, spcontour))
        {
            bResult = false;
            arfNonDecelerateStopDistance = afCurrentSpeedC * spcontour->fNonDecelerateStopDistanceScale;
        }
    }
    return bResult;
}
}   // namespace f4m_140dc3b10

// @f4 0x140dc3f20
namespace f4m_140dc3f20 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        explicit const_iterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
        const_iterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }

        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    volatile long iRefCount;
};

class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(uint32_t auiStackID) const;
    uint32_t GetEquippedCount() const;

    TESForm* pObject;
    void* pStackData;
};

class TESWeightForm
{
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class Actor;

namespace BGSEntryPoint
{
    enum ENTRY_POINT
    {
        EP_MOD_EQUIPPED_WEIGHT = 0x20
    };
    bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
}

extern "C" bool FUN_1401a6c20(const BGSInventoryItem* apItem, uint32_t auiStackID);

struct BGSInventoryListEventSource
{
    void* pVtable;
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
};

class BGSInventoryList
{
public:
    BGSInventoryListEventSource kEventSource;
    BSTArray<BGSInventoryItem> aData;
    uint32_t uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class Actor;

class CalcEquippedWeightFunctor
{
public:
    explicit CalcEquippedWeightFunctor(Actor* apActor)
        : pActor(apActor)
        , fWeight(0.0f)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        float fItemWeight = TESWeightForm::GetFormWeight(arItem.pObject, arItem.GetInstanceData(0));
        uint32_t uiCount = 1;
        uint8_t ucType = arItem.pObject->cFormType;
        if (ucType == 0x1d)
        {
            BGSObjectInstance kInstance(arItem.pObject, arItem.GetInstanceData(0));
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::EP_MOD_EQUIPPED_WEIGHT, pActor, &kInstance, &fItemWeight);
            if (kInstance.pInstanceData)
                kInstance.pInstanceData->DecRef();
        }
        else if (ucType == 0x2b)
        {
            uiCount = arItem.GetEquippedCount();
        }
        else if (ucType == 0x2c)
        {
            uiCount = 0;
        }
        fWeight += static_cast<float>(uiCount) * fItemWeight;
        return BSContainer::FER_CONTINUE;
    }

    Actor* pActor;
    float fWeight;
};

struct TESObjectREFRHeader
{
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
};

struct ActorEventSource
{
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
};

struct ActorMagicTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ActorStateData
{
    uint64_t unk00;
    uint64_t unk08;
};

struct ActorValueStorageData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct ActorPoint3
{
    float x;
    float y;
    float z;
};

class TESObjectREFR
{
public:
    template <class F>
    void ForEachEquippedItem(F& arFunctor) const
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
            BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
            BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
            for (; it != itEnd; ++it)
            {
                if (FUN_1401a6c20(&*it, 0) && arFunctor(*it) != BSContainer::FER_CONTINUE)
                    break;
            }
        }
    }

    TESObjectREFRHeader kHeader;
    BGSInventoryList* pInventoryList;
    void* pExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR
{
protected:
    float CalcEquippedWeight();

public:
    ActorMagicTarget kMagicTarget;
    ActorStateData kActorState;
    void* pMovementDataSink;
    void* pTransformDeltaSink;
    void* pSubGraphSink;
    void* pMoveFinishSink;
    void* pNonSupportContactSink;
    void* pStateChangeSink;
    void* pPostAnimUpdateFunctor;
    ActorEventSource kMovementMsgSource;
    ActorEventSource kPerkValueChangedSource;
    ActorEventSource kPerkEntryUpdatedSource;
    ActorEventSource kActorCPMSource;
    uint32_t uiFlags;
    float fUpdateTargetTimer;
    ActorPoint3 kEditorLocCoord;
    ActorPoint3 kEditorLocRot;
    TESForm* pEditorLocForm;
    void* pEditorLocation;
    void* pCurrentProcess;
    void* pActorMover;
    void* pSpeakingAnimArchType;
    void* spMovementController;
    void* pInitialPackage;
    void* pCombatController;
    void* pVendorFaction;
    ActorValueStorageData kAVStorage;
    void* pExclusiveBranch;
    uint32_t eCriticalStage;
    uint32_t hDialogueItemTarget;
    uint32_t hCurrentCombatTarget;
    uint32_t hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int32_t iThiefCrimeStamp;
    int32_t iActionValue;
    float fTimerOnAction;
    float fCalculateVendorFactionTimer;
    uint32_t iIntimidateBribeDayStamp;
    float fEquippedWeight;
};

// src: PC_PDB_2019 0x140dc3f20
float Actor::CalcEquippedWeight()
{
    CalcEquippedWeightFunctor func(this);
    ForEachEquippedItem(func);
    fEquippedWeight = func.fWeight;
    return fEquippedWeight;
}
}   // namespace f4m_140dc3f20
