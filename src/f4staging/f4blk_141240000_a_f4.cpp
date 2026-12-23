// src/f4staging/f4blk_141240000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <intrin.h>

// @f4 0x14124a090
namespace f4m_14124a090 {
class HandleManager;

// vtable stand-ins: only the slots this function calls are named
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk001();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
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
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual float GetHeading() const;   // slot 199 (+0x638)
};

class Actor : public TESObjectREFR {
public:
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual void Unk266();
    virtual void Unk267();
    virtual void Unk268();
    virtual void Unk269();
    virtual void Unk270();
    virtual void Unk271();
    virtual void Unk272();
    virtual void Unk273();
    virtual void Unk274();
    virtual void Unk275();
    virtual void Unk276();
    virtual bool IsZeroHeadingMode() const;   // slot 277 (+0x8a8)

    bool UseScreenSpaceMovement() const;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return FUN_140023870(arHandle, arSmartPointer);
    }
};

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    void UpdateCameraHeading();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    ActorHandle hCameraTarget;   // 0x64
    uint64_t TempReturnStatesA[15];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>, 0x78)
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
};

// src: PC_PDB_2019 0x14124a090
void PlayerCamera::UpdateCameraHeading()
{
    NiPointer<Actor> sptarget;
    BSTSmartPointer<TESCameraState> spFirstPersonState;
    if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, sptarget)) {
        if (spCurrentState && spCurrentState == (spFirstPersonState = CameraStatesA[0])) {
            const float fOffset = spFirstPersonState->fUnk60;
            fHeading = sptarget->GetHeading() + fOffset;
        } else if (spCurrentState && spCurrentState->uiId >= 8) {
            if (sptarget->IsZeroHeadingMode())
                fHeading = 0.0f;
            else
                fHeading = (sptarget->UseScreenSpaceMovement() ? 0.0f : sptarget->GetHeading()) + static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->fFreeRotationX;
        }
    }
}
}   // namespace f4m_14124a090
