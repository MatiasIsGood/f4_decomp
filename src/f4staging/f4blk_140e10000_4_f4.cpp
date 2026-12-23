// src/f4staging/f4blk_140e10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140e14fa0
namespace f4m_140e14fa0 {
class Actor;
class ActiveEffect;
class AIProcess;
class EffectItem;
class MagicItem;
class TESPackage;
class HandleManager;

template <int IndexBits, int CountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    uint32_t m_uiHandle;
};

template <class T>
class NiPointer;

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    NiPointer<T> Get() const;
};

template <class T>
class NiPointer
{
public:
    struct AdoptTag {};

    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject, AdoptTag) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

bool FUN_140023870(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, Actor*& arOut);
int FUN_140db8920(Actor* apActor);
TESPackage* FUN_140e2a710(AIProcess* apProcess);

static inline NiPointer<Actor> GetActorSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    Actor* pRef = 0;
    FUN_140023870(arHandle, pRef);
    return NiPointer<Actor>(pRef, NiPointer<Actor>::AdoptTag());
}

template <class T, class HandleT>
inline NiPointer<T> BSPointerHandle<T, HandleT>::Get() const
{
    NiPointer<T> spRef;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spRef);
    return spRef;
}

class BSHandleRefObject : public NiRefObject
{
public:
    enum
    {
        kMask_RefCount = 0x3FF
    };

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & kMask_RefCount) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad_0030[0xE0];
};

class MagicItem : public TESForm
{
public:
    struct SkillUsageData
    {
        EffectItem* pEffect;
        void* pSkill;
        float fMagnitude;
        bool bCustom;
    };

    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual bool GetSkillUsageData(SkillUsageData& arData) const;
};

class AIProcess
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCaster() const
    {
        return hCaster;
    }

    bool IsSkillUseAwarded() const
    {
        return (uiFlags >> 19) & 1;
    }

    uint32_t uiRefCount;
    uint32_t pad_000C;
    uint8_t HitEffectController[0x20];
    uint64_t PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    uint32_t pad_003C;
    void* spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad_0110[0x1F0];
    AIProcess* pCurrentProcess;

    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void vfunc_139();
    virtual void vfunc_140();
    virtual void vfunc_141();
    virtual void vfunc_142();
    virtual void vfunc_143();
    virtual void vfunc_144();
    virtual void vfunc_145();
    virtual void vfunc_146();
    virtual void vfunc_147();
    virtual void vfunc_148();
    virtual void vfunc_149();
    virtual void vfunc_150();
    virtual void vfunc_151();
    virtual void vfunc_152();
    virtual void vfunc_153();
    virtual void vfunc_154();
    virtual void vfunc_155();
    virtual void vfunc_156();
    virtual void vfunc_157();
    virtual void vfunc_158();
    virtual void vfunc_159();
    virtual void vfunc_160();
    virtual void vfunc_161();
    virtual void vfunc_162();
    virtual void vfunc_163();
    virtual void vfunc_164();
    virtual void vfunc_165();
    virtual void vfunc_166();
    virtual void vfunc_167();
    virtual void vfunc_168();
    virtual void vfunc_169();
    virtual void vfunc_170();
    virtual void vfunc_171();
    virtual void vfunc_172();
    virtual void vfunc_173();
    virtual void vfunc_174();
    virtual void vfunc_175();
    virtual void vfunc_176();
    virtual void vfunc_177();
    virtual void vfunc_178();
    virtual void vfunc_179();
    virtual void vfunc_180();
    virtual void vfunc_181();
    virtual void vfunc_182();
    virtual void vfunc_183();
    virtual void vfunc_184();
    virtual void vfunc_185();
    virtual void vfunc_186();
    virtual void vfunc_187();
    virtual void vfunc_188();
    virtual void vfunc_189();
    virtual void vfunc_190();
    virtual void vfunc_191();
    virtual void vfunc_192();
    virtual void vfunc_193();
    virtual void vfunc_194();
    virtual void vfunc_195();
    virtual void vfunc_196();
    virtual void vfunc_197();
    virtual void vfunc_198();
    virtual void vfunc_199();
    virtual void vfunc_200();
    virtual void vfunc_201();
    virtual void vfunc_202();
    virtual void vfunc_203();
    virtual void vfunc_204();
    virtual void vfunc_205();
    virtual void vfunc_206();
    virtual void vfunc_207();
    virtual void vfunc_208();
    virtual void vfunc_209();
    virtual void vfunc_210();
    virtual void vfunc_211();
    virtual void vfunc_212();
    virtual void vfunc_213();
    virtual void vfunc_214();
    virtual void vfunc_215();
    virtual void vfunc_216();
    virtual void vfunc_217();
    virtual void vfunc_218();
    virtual void vfunc_219();
    virtual void vfunc_220();
    virtual void vfunc_221();
    virtual void vfunc_222();
    virtual void vfunc_223();
    virtual void vfunc_224();
    virtual void vfunc_225();
    virtual void vfunc_226();
    virtual void vfunc_227();
    virtual void vfunc_228();
    virtual void vfunc_229();
    virtual void vfunc_230();
    virtual void vfunc_231();
    virtual void vfunc_232();
    virtual void vfunc_233();
    virtual void vfunc_234();
    virtual void vfunc_235();
    virtual void vfunc_236();
    virtual void vfunc_237();
    virtual void vfunc_238();
    virtual void vfunc_239();
    virtual void vfunc_240();
    virtual void vfunc_241();
    virtual void vfunc_242();
    virtual void vfunc_243();
    virtual void vfunc_244();
    virtual void vfunc_245();
    virtual void vfunc_246();
    virtual void vfunc_247();
    virtual void vfunc_248();
    virtual void vfunc_249();
    virtual void vfunc_250();
    virtual void vfunc_251();
    virtual void vfunc_252();
    virtual void vfunc_253();
    virtual bool IsDead();
    virtual void vfunc_255();
    virtual void vfunc_256();
    virtual void vfunc_257();
    virtual void vfunc_258();
    virtual void vfunc_259();
    virtual void vfunc_260();
    virtual void vfunc_261();
    virtual void vfunc_262();
    virtual void vfunc_263();
    virtual void AddSkillUsage(void* apSkill, float afAmount, MagicItem* apMagicItem);

    void InitCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect);
    bool IsFollowing(Actor* apActor);
    void InitiateSummonCreatureDefendPackage(Actor* apActor);
    void UpdateCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect);
};

extern Actor* DAT_1459d6fd0;

// src: PC_PDB_2019 0x140e14fa0
void Actor::UpdateCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect)
{
    if (pCurrentProcess && FUN_140db8920(this) <= 1)
    {
        if (pCurrentProcess->GetCommandingActor().Get() != apCommander)
            InitCommandedActor(apCommander, apActiveEffect);

        if (!IsDead())
        {
            TESPackage* pCommanderPkg = 0;
            if (apCommander && apCommander != DAT_1459d6fd0 && apCommander->pCurrentProcess)
                pCommanderPkg = FUN_140e2a710(apCommander->pCurrentProcess);

            TESPackage* pMyPkg = FUN_140e2a710(pCurrentProcess);
            if ((!pCommanderPkg || apCommander->IsDead()) && (!pMyPkg || !IsFollowing(apCommander)))
                InitiateSummonCreatureDefendPackage(apCommander);
        }
    }

    if (apActiveEffect && !apActiveEffect->IsSkillUseAwarded() && IsDead())
    {
        NiPointer<Actor> spcaster = GetActorSmartPointer(apActiveEffect->GetCaster());

        if (spcaster && apActiveEffect->pSpell)
        {
            MagicItem::SkillUsageData data;
            data.pEffect = apActiveEffect->pEffect;
            data.pSkill = 0;
            data.fMagnitude = 0.0f;
            data.bCustom = false;
            if (apActiveEffect->pSpell->GetSkillUsageData(data) && data.bCustom)
                spcaster->AddSkillUsage(data.pSkill, data.fMagnitude, apActiveEffect->pSpell);
        }

        apActiveEffect->uiFlags |= 0x80000;
    }
}
}   // namespace f4m_140e14fa0
