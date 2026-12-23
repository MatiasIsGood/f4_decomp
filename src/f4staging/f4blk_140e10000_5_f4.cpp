// src/f4staging/f4blk_140e10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e15250
namespace f4m_140e15250 {
class HandleManager;
class ActiveEffect;

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arRhs) { this->uiHandle = arRhs.uiHandle; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class Actor;
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;
class TESObjectREFR;

class AIProcess
{
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    void TransferEffect(ActiveEffect* apEffect, MagicTarget* apTarget);
    char pad08[0x18 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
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
    char pad30[0x110 - 0x30];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    virtual void StopCombatAlarmAndMusic();

    BSPointerHandle<TESObjectREFR> QCommandingActor() const
    {
        return pCurrentProcess ? BSPointerHandle<TESObjectREFR>(pCurrentProcess->GetCommandingActor()) : DAT_1438cce04;
    }
    ActiveEffect* CheckSummonedActor(bool abRemove);
    void InitCommandedActor(Actor* apCommander, ActiveEffect* apEffect);
    void TransferCommandedActor(Actor* apNewCommander);

    char pad128[0x300 - 0x128];
    AIProcess* pCurrentProcess;
};

class ProcessLists
{
public:
    void StopCombatandAlarmonActor(Actor* apActor, bool abNotAlarm);
};
extern ProcessLists* DAT_1458cee98;

void Actor::TransferCommandedActor(Actor* apNewCommander)
{
    if (apNewCommander)
    {
        BSPointerHandle<Actor> hCommander(QCommandingActor());
        NiPointer<Actor> spoldCommander;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCommander, spoldCommander);
        if (spoldCommander && spoldCommander != apNewCommander)
        {
            StopCombatAlarmAndMusic();
            DAT_1458cee98->StopCombatandAlarmonActor(this, false);
            ActiveEffect* pEffect = CheckSummonedActor(false);
            if (pEffect)
                spoldCommander->TransferEffect(pEffect, apNewCommander);
            InitCommandedActor(apNewCommander, pEffect);
        }
    }
}
}   // namespace f4m_140e15250
