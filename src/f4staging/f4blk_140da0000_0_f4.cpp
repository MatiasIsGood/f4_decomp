// src/f4staging/f4blk_140da0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140da0350
namespace f4m_140da0350 {
// Actor::InitLoadGame (0x140da0350): finishes loading an actor from a save: restores ragdoll data, the AI process
// (creating one if the actor has none), 3D state, worn items, combat state, equipped item 3D and animation subgraphs.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();
    void DecRef()
    {
        if (!_InterlockedDecrement(&lRefCount))
            delete this;
    }
    long lRefCount;     // 08
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

class bhkRagdollPenetrationUtil : public BSIntrusiveRefCounted
{
public:
    void ResetSystems();
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
};

class BGSLoadFormBuffer
{
public:
    bool QFlag3() const { return ((usFlags >> 3) & 1) != 0; }
    bool QFlag4() const { return ((usFlags >> 4) & 1) != 0; }

    char cPad00[0x40];
    unsigned int uiChangeFlags;         // 40
    unsigned int uiOldChangeFlags;      // 44
    unsigned short usFlags;             // 48
};

class NiAVObject;
class RagDollData;
class bhkCharacterController;
class Actor;

class CombatController
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer);
};

enum RESET_3D_FLAGS
{
    RESET_3D_FLAG_20 = 0x20
};

// The lambda the symbol map names after ForEachEquippedItem's address: it captures the actor and whether its
// weapon is drawn.
struct EquippedItemCaptures
{
    Actor* pActor;
    bool* pbWeaponDrawn;
};
struct Unknown140dd7000Lambda
{
    EquippedItemCaptures* pCaptures;
};

class AIProcess
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem);

    AIProcess();
    void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    bhkCharacterController* GetCharController();
    unsigned short GetAll3DUpdateFlags() const;
    void Update3dModel(Actor* apActor, bool abReset);
    void ClearAll3DUpdateFlags();
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& arspUtil) const;
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aucFlags, const F& arFunctor) const;
    bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    bool LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arManager);

    char cPad00[0xdf];
    bool IsMiddleLowOrLow() const
    {
        return (unsigned int)(cProcessLevel - 2) <= 1;
    }

    unsigned char cProcessLevel;    // df
    void* pPadE0;                   // e0
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void A002();
    virtual void A003();
    virtual void A004();
    virtual void A005();
    virtual void A006();
    virtual void A007();
    virtual void A008();
    virtual void A009();
    virtual void A010();
    virtual void A011();
    virtual void A012();
    virtual void A013();
    virtual void A014();
    virtual void A015();
    virtual void A016();
    virtual void A017();
    virtual void A018();
    virtual void A019();
    virtual void A020();
    virtual void A021();
    virtual void A022();
    virtual void A023();
    virtual void A024();
    virtual void A025();
    virtual void A026();
    virtual void A027();
    virtual void A028();
    virtual void A029();
    virtual void A030();
    virtual void A031();
    virtual void A032();
    virtual void A033();
    virtual void A034();
    virtual void A035();
    virtual void A036();
    virtual void A037();
    virtual void A038();
    virtual void A039();
    virtual void A040();
    virtual void A041();
    virtual void A042();
    virtual void A043();
    virtual void A044();
    virtual void A045();
    virtual void A046();
    virtual void A047();
    virtual void A048();
    virtual void A049();
    virtual void A050();
    virtual void A051();
    virtual void A052();
    virtual void A053();
    virtual void A054();
    virtual void A055();
    virtual void A056();
    virtual void A057();
    virtual void A058();
    virtual void A059();
    virtual void A060();
    virtual void A061();
    virtual void A062();
    virtual void A063();
    virtual void A064();
    virtual void A065();
    virtual void A066();
    virtual void A067();
    virtual void A068();
    virtual void A069();
    virtual void A070();
    virtual void A071();
    virtual void A072();
    virtual void A073();
    virtual void A074();
    virtual void A075();
    virtual void A076();
    virtual void A077();
    virtual void A078();
    virtual void A079();
    virtual void A080();
    virtual void A081();
    virtual void A082();
    virtual void A083();
    virtual void A084();
    virtual void A085();
    virtual void A086();
    virtual void A087();
    virtual void A088();
    virtual void A089();
    virtual void A090();
    virtual void A091();
    virtual void A092();
    virtual void A093();
    virtual void A094();
    virtual void A095();
    virtual void A096();
    virtual void A097();
    virtual void A098();
    virtual void A099();
    virtual void A100();
    virtual void A101();
    virtual void A102();
    virtual void A103();
    virtual void A104();
    virtual void A105();
    virtual void A106();
    virtual void A107();
    virtual void A108();
    virtual void A109();
    virtual void A110();
    virtual void A111();
    virtual void A112();
    virtual void A113();
    virtual void A114();
    virtual void A115();
    virtual void A116();
    virtual void A117();
    virtual void A118();
    virtual void A119();
    virtual void A120();
    virtual void A121();
    virtual void A122();
    virtual void A123();
    virtual void A124();
    virtual void A125();
    virtual void A126();
    virtual void A127();
    virtual void A128();
    virtual void A129();
    virtual void A130();
    virtual void A131();
    virtual void A132();
    virtual void InitHavok();                                   // 428
    virtual void VA430();
    virtual void VA438();
    virtual void Set3D(NiAVObject* apObject, bool abQueue);     // 440
    virtual void VA448();
    virtual void VA450();
    virtual void VA458();
    virtual NiAVObject* Get3D() const;                          // 460

    bool IsInitiallyDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((uiFormFlags >> 5) & 1) != 0; }

    char cPad08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 10
    char cPad14[0x48 - 0x14];
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VG08();
    virtual void VG10();
    virtual void VG18();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;    // 20
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual NiAVObject* Get3D() const;
    void RestoreRagDollData(RagDollData* apData);
    void InitDefaultWorn(bool abForce, bool abUpdate);

    char cPad50[0x110 - 0x50];
};

namespace TESHavokUtilities
{
    bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D);
}

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char cPad08[0x18 - 0x08];
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED = 0,
    WEAPON_STATE_DRAWN = 3
};

class ActorState
{
public:
    virtual ~ActorState();

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }

    unsigned int uiFlags01;     // 08
    unsigned int bReanimating : 1;   // 0c
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_HIGH = 0
};

class PlayerCharacter
{
public:
    char cPad000[0xcb0];
    int iLoadedActorCount;      // cb0
};
extern PlayerCharacter* DAT_145aa4388;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    bool QFlag26() const { return ((uiActorFlags >> 26) & 1) != 0; }
    PROCESS_TYPE GetDesiredProcessLevel() const;
    bool ChangeProcessLevel(PROCESS_TYPE aeType);

    char cPad138[0x2d0 - 0x138];
    unsigned int uiActorFlags;      // 2d0
    char cPad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;      // 300
    char cPad308[0x328 - 0x308];
    CombatController* pCombatController;    // 328
};

// src: PC_PDB_2019 0x140da0350
void Actor::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR::InitLoadGame(apLoadGameBuffer);
    if (Get3D() && TESHavokUtilities::Should3DRagDoll(this, Get3D()))
        RestoreRagDollData(0);
    if (currentProcess)
        currentProcess->InitLoadGame(apLoadGameBuffer);
    else
        nInteractingState = 0;
    if (Get3D() && (!currentProcess || !currentProcess->GetCharController()))
        InitHavok();
    if (!currentProcess && !IsInitiallyDisabled() && !IsDeleted())
    {
        currentProcess = new AIProcess;
        ChangeProcessLevel(GetDesiredProcessLevel());
    }
    if (TESObjectREFR::Get3D() && (!currentProcess || currentProcess->IsMiddleLowOrLow()))
        Set3D(0, true);
    if (QFlag26())
        ++DAT_145aa4388->iLoadedActorCount;
    if (Get3D() && !(apLoadGameBuffer->uiChangeFlags & 0x8000020))
    {
        if (apLoadGameBuffer->QFlag3() || (apLoadGameBuffer->uiOldChangeFlags & 0x8000020))
            InitDefaultWorn(true, true);
    }
    if (currentProcess && currentProcess->GetAll3DUpdateFlags())
    {
        if (Get3D())
            currentProcess->Update3dModel(this, true);
        else
            currentProcess->ClearAll3DUpdateFlags();
    }
    BSTSmartPointer<bhkRagdollPenetrationUtil> spPenetrationUtil;
    if (currentProcess && currentProcess->GetRagdollPenetrationUtil(spPenetrationUtil))
        spPenetrationUtil->ResetSystems();
    if (pCombatController)
        pCombatController->InitLoadGame(apLoadGameBuffer);
    if (Get3D() && currentProcess)
    {
        bool bWeaponDrawn = GetWeaponState() >= WEAPON_STATE_DRAWN;
        EquippedItemCaptures kCaptures = { this, &bWeaponDrawn };
        Unknown140dd7000Lambda kLambda = { &kCaptures };
        currentProcess->ForEachEquippedItem(0x2b, kLambda);
    }
    if (currentProcess && !apLoadGameBuffer->QFlag4() && !currentProcess->Get3DUpdateFlag(RESET_3D_FLAG_20))
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManagerImpl(spManager))
            currentProcess->LoadSubGraphsForLoadGame(*this, *spManager);
    }
}
}   // namespace f4m_140da0350
