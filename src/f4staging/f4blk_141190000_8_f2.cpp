// src/f4staging/f4blk_141190000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>

// @f4 0x141198580
namespace f4m_141198580 {
struct Bounds_141198580
{
    uint8_t unk00[0x20];
};

struct Source_141198580
{
    uint8_t unk00[0x20];
};

struct Object_141198580
{
    uint8_t unk00[0x30];
    Bounds_141198580 unk30;
    uint8_t unk50[4];
    float unk54;
    uint8_t unk58[8];
    uint8_t unk60[0x20];
};

extern float DAT_143723cd8;

void FUN_14040bcb0(const Source_141198580* source, Bounds_141198580* destination);
float FUN_140390da0(const Bounds_141198580* left, const Bounds_141198580* right);
void FUN_14248aa70(uint8_t* entry);
bool FUN_1410b4720(uint8_t* entry, const Bounds_141198580* bounds);

bool FUN_141198580(Object_141198580* object, const Source_141198580* source)
{
    bool changed = false;
    Bounds_141198580 bounds;
    FUN_14040bcb0(source, &bounds);
    float limit = DAT_143723cd8 + object->unk54;
    float distance = FUN_140390da0(&bounds, &object->unk30);
    if (distance < limit * limit)
    {
        FUN_14248aa70(object->unk60);
        if (FUN_1410b4720(object->unk60, &bounds))
            changed = true;
    }
    return changed;
}
}   // namespace f4m_141198580

// @f4 0x141198f90
namespace f4m_141198f90 {
extern const float DAT_142c4b1f4;

// DEG_360 and DEG_180.

extern const float DAT_145ada010;

extern const float DAT_145ada014;



class NiRefObject {

public:

    virtual ~NiRefObject();

    virtual void DeleteThis();



    long uiRefCount;

};



// The low 10 bits of the count are references.

class BSHandleRefObject : public NiRefObject {

public:

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }

    void DecRefCount()

    {

        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {

            DeleteThis();

        }

    }

};



class BaseFormComponent {

public:

    virtual ~BaseFormComponent();

};



class TESFile;



class TESForm : public BaseFormComponent {

public:

    TESFile** pSourceFiles;

    uint32_t iFormFlags;

    uint32_t iFormID;

    uint16_t iInGameFormFlags;

    uint8_t cFormType;

};



// The virtual functions before the heading getter are not named here.

class TESObjectREFR : public TESForm, public BSHandleRefObject {

public:

    virtual void Unk000();

    virtual void Unk001();

    virtual void Unk002();

    virtual void Unk003();

    virtual void Unk004();

    virtual void Unk005();

    virtual void Unk006();

    virtual void Unk007();

    virtual void Unk008();

    virtual void Unk009();

    virtual void Unk00A();

    virtual void Unk00B();

    virtual void Unk00C();

    virtual void Unk00D();

    virtual void Unk00E();

    virtual void Unk00F();

    virtual void Unk010();

    virtual void Unk011();

    virtual void Unk012();

    virtual void Unk013();

    virtual void Unk014();

    virtual void Unk015();

    virtual void Unk016();

    virtual void Unk017();

    virtual void Unk018();

    virtual void Unk019();

    virtual void Unk01A();

    virtual void Unk01B();

    virtual void Unk01C();

    virtual void Unk01D();

    virtual void Unk01E();

    virtual void Unk01F();

    virtual void Unk020();

    virtual void Unk021();

    virtual void Unk022();

    virtual void Unk023();

    virtual void Unk024();

    virtual void Unk025();

    virtual void Unk026();

    virtual void Unk027();

    virtual void Unk028();

    virtual void Unk029();

    virtual void Unk02A();

    virtual void Unk02B();

    virtual void Unk02C();

    virtual void Unk02D();

    virtual void Unk02E();

    virtual void Unk02F();

    virtual void Unk030();

    virtual void Unk031();

    virtual void Unk032();

    virtual void Unk033();

    virtual void Unk034();

    virtual void Unk035();

    virtual void Unk036();

    virtual void Unk037();

    virtual void Unk038();

    virtual void Unk039();

    virtual void Unk03A();

    virtual void Unk03B();

    virtual void Unk03C();

    virtual void Unk03D();

    virtual void Unk03E();

    virtual void Unk03F();

    virtual void Unk040();

    virtual void Unk041();

    virtual void Unk042();

    virtual void Unk043();

    virtual void Unk044();

    virtual void Unk045();

    virtual void Unk046();

    virtual void Unk047();

    virtual void Unk048();

    virtual void Unk049();

    virtual void Unk04A();

    virtual void Unk04B();

    virtual void Unk04C();

    virtual void Unk04D();

    virtual void Unk04E();

    virtual void Unk04F();

    virtual void Unk050();

    virtual void Unk051();

    virtual void Unk052();

    virtual void Unk053();

    virtual void Unk054();

    virtual void Unk055();

    virtual void Unk056();

    virtual void Unk057();

    virtual void Unk058();

    virtual void Unk059();

    virtual void Unk05A();

    virtual void Unk05B();

    virtual void Unk05C();

    virtual void Unk05D();

    virtual void Unk05E();

    virtual void Unk05F();

    virtual void Unk060();

    virtual void Unk061();

    virtual void Unk062();

    virtual void Unk063();

    virtual void Unk064();

    virtual void Unk065();

    virtual void Unk066();

    virtual void Unk067();

    virtual void Unk068();

    virtual void Unk069();

    virtual void Unk06A();

    virtual void Unk06B();

    virtual void Unk06C();

    virtual void Unk06D();

    virtual void Unk06E();

    virtual void Unk06F();

    virtual void Unk070();

    virtual void Unk071();

    virtual void Unk072();

    virtual void Unk073();

    virtual void Unk074();

    virtual void Unk075();

    virtual void Unk076();

    virtual void Unk077();

    virtual void Unk078();

    virtual void Unk079();

    virtual void Unk07A();

    virtual void Unk07B();

    virtual void Unk07C();

    virtual void Unk07D();

    virtual void Unk07E();

    virtual void Unk07F();

    virtual void Unk080();

    virtual void Unk081();

    virtual void Unk082();

    virtual void Unk083();

    virtual void Unk084();

    virtual void Unk085();

    virtual void Unk086();

    virtual void Unk087();

    virtual void Unk088();

    virtual void Unk089();

    virtual void Unk08A();

    virtual void Unk08B();

    virtual void Unk08C();

    virtual void Unk08D();

    virtual void Unk08E();

    virtual void Unk08F();

    virtual void Unk090();

    virtual void Unk091();

    virtual void Unk092();

    virtual void Unk093();

    virtual void Unk094();

    virtual void Unk095();

    virtual void Unk096();

    virtual void Unk097();

    virtual void Unk098();

    virtual void Unk099();

    virtual void Unk09A();

    virtual void Unk09B();

    virtual void Unk09C();

    virtual void Unk09D();

    virtual void Unk09E();

    virtual void Unk09F();

    virtual void Unk0A0();

    virtual void Unk0A1();

    virtual void Unk0A2();

    virtual void Unk0A3();

    virtual void Unk0A4();

    virtual void Unk0A5();

    virtual void Unk0A6();

    virtual void Unk0A7();

    virtual void Unk0A8();

    virtual void Unk0A9();

    virtual void Unk0AA();

    virtual void Unk0AB();

    virtual void Unk0AC();

    virtual void Unk0AD();

    virtual void Unk0AE();

    virtual void Unk0AF();

    virtual void Unk0B0();

    virtual void Unk0B1();

    virtual void Unk0B2();

    virtual void Unk0B3();

    virtual void Unk0B4();

    virtual void Unk0B5();

    virtual void Unk0B6();

    virtual void Unk0B7();

    virtual void Unk0B8();

    virtual void Unk0B9();

    virtual void Unk0BA();

    virtual void Unk0BB();

    virtual void Unk0BC();

    virtual void Unk0BD();

    virtual void Unk0BE();

    virtual void Unk0BF();

    virtual void Unk0C0();

    virtual void Unk0C1();

    virtual void Unk0C2();

    virtual void Unk0C3();

    virtual void Unk0C4();

    virtual void Unk0C5();

    virtual float GetHeadingAngle() const;

};



class Actor : public TESObjectREFR {

public:

    // src: PC_PDB_2019 0x140d720c0

    void SetHeading(float afAngle);

    // src: PC_PDB_2019 0x140d96fc0

    void FadeIn();

};



template <class T>

class NiPointer {

public:

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()

    {

        if (m_pObject) {

            m_pObject->DecRefCount();

        }

    }



    NiPointer& operator=(T* apObject)

    {

        T* pOld = m_pObject;

        if (pOld != apObject) {

            if (apObject) {

                apObject->IncRefCount();

            }

            m_pObject = apObject;

            if (pOld) {

                pOld->DecRefCount();

            }

        }

        return *this;

    }



    T* m_pObject;

};



template <int I, int J>

class BSUntypedPointerHandle {

public:

    BSUntypedPointerHandle() : iBits(0) {}

    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}



    unsigned int iBits;

};



template <class T, class Handle>

class BSPointerHandle : public Handle {

public:

    BSPointerHandle() {}

    bool IsValid() const { return this->iBits != 0; }

};



typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;



// The handle that names no object.

extern const ActorHandle DAT_1438cce04;



template <class Handle>

class BSPointerHandleManager {

public:

    struct Entry {

        unsigned int iHandleEntryBits;

        NiPointer<BSHandleRefObject> spPointer;

    };

};



class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {

};



// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];



template <class T, class Manager>

class BSPointerHandleManagerInterface {

public:

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);

};



// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.

// src: PC_PDB_2019 0x140023870 (Actor)

template <class T, class Manager>

bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)

{

    const unsigned int iBits = aHandle.iBits;

    if (iBits) {

        const unsigned int iIndex = iBits & 0x1fffff;

        const unsigned int iAge = iBits & 0x3e00000;

        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);

        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge

            || (static_cast<unsigned int>(spSmartPointerOut.m_pObject->uiRefCount) >> 11) != iIndex) {

            spSmartPointerOut = nullptr;

        }

    } else {

        spSmartPointerOut = nullptr;

    }

    return spSmartPointerOut.m_pObject != nullptr;

}



// A cached object, or a handle to look up when nothing is cached.

template <class T>

struct CombatHandlePtrProxy {

    T* pObject;

    ActorHandle handle;



    CombatHandlePtrProxy(T* pCached, const ActorHandle& aFallback)

        : pObject(pCached)

        , handle(pCached ? DAT_1438cce04 : aFallback) {}

};



template <class T>

class CombatHandlePtr {

public:

    NiPointer<T> spObject;

    T* pObject;



    CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy) : spObject()

    {

        if (aProxy.handle.IsValid()) {

            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.handle, spObject);

            pObject = spObject.m_pObject;

        } else {

            pObject = aProxy.pObject;

        }

    }



    operator T*() const { return pObject; }

    T* operator->() const { return pObject; }

};



class CombatController {

public:

    ActorHandle GetAttackerHandle() const { return attackerHandle; }

    CombatHandlePtrProxy<Actor> GetAttacker() const

    {

        return CombatHandlePtrProxy<Actor>(pCachedAttacker, GetAttackerHandle());

    }



    uint64_t unk00[13];

    ActorHandle attackerHandle;   // +0x68

    uint32_t unk6c;

    uint64_t unk70[33];

    Actor* pCachedAttacker;       // +0x178

};



class CombatBehaviorController {

public:

    uint64_t unk00[13];

    CombatController* pCombatController; // +0x68

};



class CombatBehaviorThread {

public:

    uint64_t unk00[43];

    CombatBehaviorController* pController; // +0x158

};



// The behavior thread being run on this thread.

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;



struct AITimer {

    float fStartTime;

    float fTimer;



    bool IsActive() const { return DAT_142c4b1f4 < fTimer; }

};



class CombatPath;

class TESObjectREFR;



class CombatBehaviorAction {

};



class CombatBehaviorSearchInvestigateDoor : public CombatBehaviorAction {

public:

    void Exit() throw();



    NiPointer<CombatPath> spPath;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSearchDoor;

    AITimer FadeTimer;

};



// An attacker still fading out is turned around and faded back in.

// src: PC_PDB_2019 0x141198f90

void CombatBehaviorSearchInvestigateDoor::Exit() throw()

{

    if (FadeTimer.IsActive()) {

        CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());

        if (spattacker) {

            float fHeading = fmodf(spattacker->GetHeadingAngle() + DAT_145ada014, DAT_145ada010);

            if (!(fHeading >= 0.0f)) {

                fHeading += DAT_145ada010;

            }

            spattacker->SetHeading(fHeading);

            spattacker->FadeIn();

        }

    }

}
}   // namespace f4m_141198f90
