// src/f4staging/f4blk_140d70000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140d7d580
namespace f4m_140d7d580 {
class NiAVObject;
class bhkWorld;

class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x, y, z, w;
    };
    union {
        NiPoint4Struct v;
        float pt[4];
    };
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};

extern void FUN_14018a1b0(float *pSin, float *pCos, float Value) throw();
extern const __m128 DAT_142c5af30;
extern const __m128 DAT_142c5aed0;
struct XMMATRIX {
    __m128 r[4];
};
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination, const XMMATRIX &M) {
    _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
    _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
    _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    FUN_14018a1b0(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    XMMATRIX M;
    __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
    M.r[0] = vTemp;
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
    M.r[1] = _mm_mul_ps(vTemp, DAT_142c5af30);
    M.r[2] = DAT_142c5aed0;
    M.r[3] = DAT_142c5aed0;
    return M;
}

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned uiFilter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const throw();
};

class bhkRagdollPenetrationUtil {
public:
    virtual ~bhkRagdollPenetrationUtil() throw();
    long uiRefCount;
};

template <class T> struct BSTSmartPointer {
    T *pObject;
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T *p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T *operator->() const { return pObject; }
};

class AIProcess;
class Actor;
class TESObjectREFR;

extern NiAVObject *FUN_140405e50(TESObjectREFR const *self) throw();
extern bool FUN_140e72e30(AIProcess const *self, BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen) throw();
extern bhkNPCollisionObject *FUN_140e72d50(AIProcess *self) throw();
extern bool FUN_141db5490(bhkRagdollPenetrationUtil *self, NiAVObject *apRoot, int aiGroup) throw();
extern void FUN_141d98ca0(bhkNPCollisionObject *self, bhkWorld *apWorld) throw();
extern void FUN_140e29120(AIProcess *self) throw();
extern void FUN_140e3cf90(AIProcess *self, float afTimer) throw();
extern float DAT_14371b7f8;

struct RagdollInstantData {
    Actor *pActor;
    bool b0;
    bool b1;
    bool b2;
};
extern void FUN_140d70010(Actor *self, const RagdollInstantData &arData) throw();

struct ActorVTable {
    void *pad0[0x68 / 8];
    bool (*AddChange)(Actor *, unsigned int);
    void *pad1[(0x638 - 0x70) / 8];
    float (*GetHeading)(const Actor *);
    void *pad2[(0x828 - 0x640) / 8];
    void (*SetLifeState)(Actor *, int);
};

class TESObjectREFR {
public:
    ActorVTable *vtable;
};

class Actor : public TESObjectREFR {
public:
    char pad[0x2d0 - 8];
    unsigned int m_uFlags;
    char pad2[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;

    bool GetFlag(unsigned int bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    __forceinline unsigned int GetCollisionGroup() {
        bhkNPCollisionObject *controller = pCurrentProcess ? FUN_140e72d50(pCurrentProcess) : 0;
        return (controller ? controller->GetCollisionFilterInfo() : CFilter()).GetSystemGroup();
    }
    void PotentiallyFixRagdollState();
};

// src: PC_PDB_2019 0x140d7d580
void Actor::PotentiallyFixRagdollState() {
    if (GetFlag(11) && pCurrentProcess) {
        NiAVObject *p3D = FUN_140405e50(this);
        if (p3D) {
            BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
            if (pCurrentProcess && FUN_140e72e30(pCurrentProcess, spragdollPenUtil))
                FUN_141db5490(spragdollPenUtil.pObject, p3D, GetCollisionGroup());
            vtable->SetLifeState(this, 1);
            bhkNPCollisionObject *controller = pCurrentProcess ? FUN_140e72d50(pCurrentProcess) : 0;
            if (controller)
                FUN_141d98ca0(controller, 0);
            NiMatrix3 rot;
            XMStoreFloat3x4A(&rot, XMMatrixRotationZ(-vtable->GetHeading(this)));
            vtable->AddChange(this, 4);
            FUN_140e29120(pCurrentProcess);
            RagdollInstantData data;
            data.b0 = false;
            data.b1 = false;
            data.b2 = true;
            data.pActor = this;
            FUN_140d70010(this, data);
            FUN_140e3cf90(pCurrentProcess, DAT_14371b7f8);
            m_uFlags &= ~0x800u;
        }
    }
}
}   // namespace f4m_140d7d580

// @f4 0x140d7ddf0
namespace f4m_140d7ddf0 {
// Actor::UpdateAnimationMovement (0x140d7ddf0): moves a living, standing actor by its animation (scaled for
// VATS), and updates its 3D and muzzle flashes when the game updates 3D.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }
    unsigned int uiSaved;
};

class NiCamera;
class Actor;
class TESObjectREFR;

class NiAVObject
{
public:
    struct NiUpdateData
    {
        NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiUpdateFlags(0), uiRenderObjects(0) {}
        float fTime;                    // 00
        NiCamera* pCamera;              // 08
        unsigned int uiFlags;           // 10
        unsigned int uiUpdateFlags;     // 14
        unsigned int uiRenderObjects;   // 18
    };
    void FUN_141ba3be0(NiUpdateData& arData);   // Update
};

namespace Main
{
    NiCamera* FUN_140d3c6b0();   // MenuRootCamera
}

class VATS
{
public:
    float FUN_140fe3da0(const TESObjectREFR* apRef) const;   // GetUpdateMult

    char cPad00[0x40];
    unsigned int eMode;         // 40
    char cPad44[0x90 - 0x44];
    Actor* pTarget;             // 90
};
extern VATS* DAT_1458e2a30;     // VATS::pinstanceS

class bhkCharacterController
{
public:
    char cPad000[0x37c];
    float fFallDistance;        // 37c
};

struct UpdateMuzzleFlashLambda
{
    Actor* pActor;
};

class AIProcess
{
public:
    bhkCharacterController* FUN_140e72d50();        // GetCharController
    bool FUN_140e3c5b0() const;
    void FUN_140e3c5f0(Actor* apActor);             // DisableLookAt
    int FUN_140dd97d0(UpdateMuzzleFlashLambda& arFunctor);   // ForEachMuzzleFlash<lambda>

    char cPad00[0xdf];
    unsigned char cProcessLevel;    // df
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void AS001();
    virtual void AS002();
    virtual void AS003();
    virtual void AS004();
    virtual void AS005();
    virtual void AS006();
    virtual void AS007();
    virtual void AS008();
    virtual void AS009();
    virtual void AS010();
    virtual void AS011();
    virtual void AS012();
    virtual void AS013();
    virtual void AS014();
    virtual void AS015();
    virtual void AS016();
    virtual void AS017();
    virtual void AS018();
    virtual void AS019();
    virtual void AS020();
    virtual void AS021();
    virtual void AS022();
    virtual void AS023();
    virtual void AS024();
    virtual void AS025();
    virtual void AS026();
    virtual void AS027();
    virtual void AS028();
    virtual void AS029();
    virtual void AS030();
    virtual void AS031();
    virtual void AS032();
    virtual void AS033();
    virtual void AS034();
    virtual void AS035();
    virtual int GetFlyState() const;   // 120

    unsigned int GetSitSleepState() const { return (uiFlags01 >> 17) & 0xf; }
    unsigned int GetKnockState() const { return (uiFlags01 >> 21) & 0xf; }

    unsigned int uiFlags01;     // 08
};

class TESRace
{
public:
    char cPad000[0x1ac];
    unsigned int eSize;         // 1ac
};

class GameFlags
{
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    char cPad000[0x360];
    unsigned int uiFlags;       // 360
};
extern GameFlags* DAT_145a73360;

extern float DAT_145b5b6d0;         // the frame time
extern float DAT_14371b0d8;         // the fall distance limit for large races
extern float DAT_14371b078;         // the fall distance limit
extern float DAT_1458d08b4;         // the 3D update time

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void VA001();
    virtual void VA002();
    virtual void VA003();
    virtual void VA004();
    virtual void VA005();
    virtual void VA006();
    virtual void VA007();
    virtual void VA008();
    virtual void VA009();
    virtual void VA010();
    virtual void VA011();
    virtual void VA012();
    virtual void VA013();
    virtual void VA014();
    virtual void VA015();
    virtual void VA016();
    virtual void VA017();
    virtual void VA018();
    virtual void VA019();
    virtual void VA020();
    virtual void VA021();
    virtual void VA022();
    virtual void VA023();
    virtual void VA024();
    virtual void VA025();
    virtual void VA026();
    virtual void VA027();
    virtual void VA028();
    virtual void VA029();
    virtual void VA030();
    virtual void VA031();
    virtual void VA032();
    virtual void VA033();
    virtual void VA034();
    virtual void VA035();
    virtual void VA036();
    virtual void VA037();
    virtual void VA038();
    virtual void VA039();
    virtual void VA040();
    virtual void VA041();
    virtual void VA042();
    virtual void VA043();
    virtual void VA044();
    virtual void VA045();
    virtual void VA046();
    virtual void VA047();
    virtual void VA048();
    virtual void VA049();
    virtual void VA050();
    virtual void VA051();
    virtual void VA052();
    virtual void VA053();
    virtual void VA054();
    virtual void VA055();
    virtual void VA056();
    virtual void VA057();
    virtual void VA058();
    virtual void VA059();
    virtual void VA060();
    virtual void VA061();
    virtual void VA062();
    virtual void VA063();
    virtual void VA064();
    virtual void VA065();
    virtual void VA066();
    virtual void VA067();
    virtual void VA068();
    virtual void VA069();
    virtual void VA070();
    virtual void VA071();
    virtual void VA072();
    virtual void VA073();
    virtual void VA074();
    virtual void VA075();
    virtual void VA076();
    virtual void VA077();
    virtual void VA078();
    virtual void VA079();
    virtual void VA080();
    virtual void VA081();
    virtual void VA082();
    virtual void VA083();
    virtual void VA084();
    virtual void VA085();
    virtual void VA086();
    virtual void VA087();
    virtual void VA088();
    virtual void VA089();
    virtual void VA090();
    virtual void VA091();
    virtual void VA092();
    virtual void VA093();
    virtual void VA094();
    virtual void VA095();
    virtual void VA096();
    virtual void VA097();
    virtual void VA098();
    virtual void VA099();
    virtual void VA100();
    virtual void VA101();
    virtual void VA102();
    virtual void VA103();
    virtual void VA104();
    virtual void VA105();
    virtual void VA106();
    virtual void VA107();
    virtual void VA108();
    virtual void VA109();
    virtual void VA110();
    virtual void VA111();
    virtual void VA112();
    virtual void VA113();
    virtual void VA114();
    virtual void VA115();
    virtual void VA116();
    virtual void VA117();
    virtual void VA118();
    virtual void VA119();
    virtual void VA120();
    virtual void VA121();
    virtual void VA122();
    virtual void VA123();
    virtual void VA124();
    virtual void VA125();
    virtual void VA126();
    virtual void VA127();
    virtual void VA128();
    virtual void VA129();
    virtual void VA130();
    virtual void VA131();
    virtual void VA132();
    virtual void VA133();
    virtual void VA134();
    virtual void VA135();
    virtual void VA136();
    virtual void VA137();
    virtual void VA138();
    virtual void VA139();
    virtual NiAVObject* Get3D() const;          // 460
    virtual void VB141();
    virtual void VB142();
    virtual void VB143();
    virtual void VB144();
    virtual void VB145();
    virtual void VB146();
    virtual void VB147();
    virtual void VB148();
    virtual void VB149();
    virtual void VB150();
    virtual void VB151();
    virtual void VB152();
    virtual void VB153();
    virtual void VB154();
    virtual void VB155();
    virtual void VB156();
    virtual void VB157();
    virtual void VB158();
    virtual void VB159();
    virtual void VB160();
    virtual void VB161();
    virtual void VB162();
    virtual void VB163();
    virtual void VB164();
    virtual void VB165();
    virtual void VB166();
    virtual void VB167();
    virtual void VB168();
    virtual void VB169();
    virtual void VB170();
    virtual void VB171();
    virtual void VB172();
    virtual void VB173();
    virtual void VB174();
    virtual void VB175();
    virtual void VB176();
    virtual void VB177();
    virtual void VB178();
    virtual void VB179();
    virtual void VB180();
    virtual void VB181();
    virtual void VB182();
    virtual void VB183();
    virtual void VB184();
    virtual void VB185();
    virtual void VB186();
    virtual void VB187();
    virtual void VB188();
    virtual void VB189();
    virtual void VB190();
    virtual void VB191();
    virtual bool IsDead(bool abNotEssential) const;    // 600
    virtual void VC193();
    virtual void VC194();
    virtual void VC195();
    virtual void VC196();
    virtual void VC197();
    virtual void VC198();
    virtual void VC199();
    virtual void VC200();
    virtual void VC201();
    virtual void VC202();
    virtual void VC203();
    virtual void VC204();
    virtual void VC205();
    virtual void VC206();
    virtual void VC207();
    virtual void VC208();
    virtual void VC209();
    virtual void VC210();
    virtual void VC211();
    virtual void VC212();
    virtual void VC213();
    virtual void VC214();
    virtual void VC215();
    virtual void VC216();
    virtual void VC217();
    virtual void VC218();
    virtual void VC219();
    virtual void VC220();
    virtual void VC221();
    virtual void VC222();
    virtual void VC223();
    virtual void VC224();
    virtual void VC225();
    virtual void VC226();
    virtual void VC227();
    virtual void VC228();
    virtual void VC229();
    virtual void VC230();
    virtual void VC231();
    virtual void VC232();
    virtual void VC233();
    virtual void VC234();
    virtual void VC235();
    virtual void VC236();
    virtual void VC237();
    virtual void VC238();
    virtual void VC239();
    virtual void VC240();
    virtual void VC241();
    virtual void VC242();
    virtual void VC243();
    virtual void VC244();
    virtual void VC245();
    virtual void VC246();
    virtual void VC247();
    virtual void VC248();
    virtual void VC249();
    virtual void VC250();
    virtual void VC251();
    virtual void VC252();
    virtual void VC253();
    virtual void VC254();
    virtual void VC255();
    virtual void VC256();
    virtual void VC257();
    virtual void VC258();
    virtual void VC259();
    virtual void VC260();
    virtual void VC261();
    virtual void VC262();
    virtual void VC263();
    virtual void VC264();
    virtual void VC265();
    virtual void VC266();
    virtual void VC267();
    virtual void VC268();
    virtual void VC269();
    virtual void VC270();
    virtual void VC271();
    virtual void VC272();
    virtual void VC273();
    virtual void VC274();
    virtual void VC275();
    virtual void VC276();
    virtual void VC277();
    virtual void VC278();
    virtual void VC279();
    virtual void VC280();
    virtual void VC281();
    virtual void VC282();
    virtual void VC283();
    virtual void VC284();
    virtual void VC285();
    virtual void VC286();
    virtual void VC287();
    virtual void VC288();
    virtual void VC289();
    virtual void VC290();
    virtual void VC291();
    virtual void VC292();
    virtual void VC293();
    virtual void VC294();
    virtual void VC295();
    virtual void VC296();
    virtual void VC297();
    virtual void VC298();
    virtual void VC299();
    virtual void VC300();
    virtual void UpdateMovement(float afDelta, bool abForce);   // 968

    char cPad008[0x128 - 0x08];
};

class Actor : public TESObjectREFR
{
public:
    void UpdateAnimationMovement(float afDelta);
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

    ActorState kActorState;         // 128
    char cPad138[0x2d0 - 0x138];
    unsigned int uiActorFlags;      // 2d0
    char cPad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;      // 300
    char cPad308[0x418 - 0x308];
    TESRace* pRace;                 // 418
};

// src: PC_PDB_2019 0x140d7ddf0
void Actor::UpdateAnimationMovement(float afDelta)
{
    const bool bCanMove = !IsDead(true) && kActorState.GetSitSleepState() != 1 &&
                          (kActorState.GetKnockState() == 0 || kActorState.GetKnockState() == 7) && kActorState.GetFlyState() != 7;
    float fDelta = DAT_145b5b6d0;
    VATS* pVATS = DAT_1458e2a30;
    if (pVATS->eMode == 1 && this == pVATS->pTarget)
        fDelta *= pVATS->FUN_140fe3da0(this);
    if (bCanMove && GetProcessLevel() == 0)
    {
        bhkCharacterController* pController = currentProcess->FUN_140e72d50();
        if (pController && pController->fFallDistance >= 0.0f &&
            !(pController->fFallDistance > (pRace->eSize == 3 ? DAT_14371b0d8 : DAT_14371b078)))
            UpdateMovement(fDelta, false);
        else if (currentProcess->FUN_140e3c5b0())
            currentProcess->FUN_140e3c5f0(this);
    }

    MemoryContextScope kScope(0x65);
    if (!DAT_145a73360->QFlag1())
    {
        uiActorFlags |= 1;
    }
    else
    {
        NiAVObject* p3D = Get3D();
        if (p3D)
        {
            NiAVObject::NiUpdateData kData(DAT_1458d08b4, 0x301);
            kData.pCamera = Main::FUN_140d3c6b0();
            p3D->FUN_141ba3be0(kData);
            UpdateMuzzleFlashLambda kLambda = { this };
            currentProcess->FUN_140dd97d0(kLambda);
        }
    }
}
}   // namespace f4m_140d7ddf0
