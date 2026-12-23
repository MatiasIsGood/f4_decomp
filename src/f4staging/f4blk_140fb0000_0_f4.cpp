// src/f4staging/f4blk_140fb0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x140fb0520
namespace f4m_140fb0520 {
// src: PC_PDB_2019 0x140fb0520 (Explosion::GetExplosionArtReady, Game/AI/Combat/Explosion.cpp)
// True once the explosion has its 3D, or once its model entry has finished loading (the 3D is then loaded here).

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiAVObject;

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource entry: the load state is in bits 28-30 of the control word)
    struct EntryBase
    {
        bool IsLoaded() const
        {
            uint32_t state = uiCtrl & 0x70000000;
            return state == 0x30000000 || state == 0x40000000;
        }

        char unk00[0xc];
        uint32_t uiCtrl;   // 0c
    };
}

// src: RTTI (TESObjectREFR); slots 134 (Load3D) and 140 (Get3D) from the vtable and the shared symbol map
class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual NiAVObject* Load3D(bool abBackgroundLoading) throw();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const throw();
};

// src: PC_PDB_2019 (Explosion)
class Explosion : public TESObjectREFR
{
public:
    bool GetExplosionArtReady();

    char unk008[0x520 - 0x8];
    BSResource::EntryBase* hExplosionDBHandle;   // 520
};

bool Explosion::GetExplosionArtReady()
{
    MemoryContextScope scope(0x5d);
    bool bReady = false;
    if (!hExplosionDBHandle || Get3D())
        bReady = true;
    else if (hExplosionDBHandle && hExplosionDBHandle->IsLoaded())
    {
        Load3D(false);
        bReady = true;
    }
    return bReady;
}
}   // namespace f4m_140fb0520

// @f4 0x140fb0a60
namespace f4m_140fb0a60 {
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern const __m128 DAT_142c4a520, DAT_142c5af30, DAT_142c5aed0;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A() {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A(const NiPoint3A &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); }
    NiPoint3A operator-(const NiPoint3A &p) const { return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x))); }
    float Length() const {
        __m128 sq = _mm_load_ps(&x);
        sq = _mm_mul_ps(sq, sq);
        __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
        sq = _mm_add_ss(sq, rest);
        rest = _mm_shuffle_ps(rest, rest, 0x55);
        sq = _mm_add_ss(sq, rest);
        sq = _mm_shuffle_ps(sq, sq, 0);
        __m128 len = _mm_sqrt_ps(sq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(len, DAT_142c4a520), len));
    }
};

namespace BSRandom {
float FloatTwoPi();
}
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
struct RotationAxes {
    __m128 rows[4];
    static __forceinline RotationAxes aroundZ(float radians) {
        float sine, cosine;
        DirectX::XMScalarSinCos(&sine, &cosine, radians);
        __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
        RotationAxes a;
        a.rows[0] = x;
        a.rows[1] = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DAT_142c5af30);
        a.rows[2] = DAT_142c5aed0;
        a.rows[3] = _mm_setr_ps(0, 0, 0, 1);
        return a;
    }
};
class NiMatrix3 {
  public:
    __m128 m_pEntry[3];
};

class BSHandleRefObject : public NiRefObject {
  public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

extern unsigned DAT_1438cce04;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
  public:
    BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
class Actor;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorSmartPointer;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

extern unsigned int FUN_1400d8290(void *self, ObjectRefHandle &amValue);

class BSFadeNode;
class NiAVObject;
template <class T, class Owner> class NiTFlags {
  public:
    T m_uFlags;
    bool GetBit(unsigned pos) const { return ((m_uFlags >> pos) & 1) != 0; }
    void SetBit(bool bVal, T uMask) {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
};
class NiAVObject {
  public:
    virtual ~NiAVObject();
    virtual void objectVf1(); virtual void objectVf2(); virtual void objectVf3(); virtual void objectVf4();
    virtual void objectVf5();
    virtual BSFadeNode *IsFadeNode();
    virtual void objectVf7(); virtual void objectVf8(); virtual void objectVf9(); virtual void objectVf10();
    virtual void objectVf11(); virtual void objectVf12(); virtual void objectVf13(); virtual void objectVf14();
    virtual void objectVf15(); virtual void objectVf16(); virtual void objectVf17(); virtual void objectVf18();
    virtual void objectVf19(); virtual void objectVf20(); virtual void objectVf21(); virtual void objectVf22();
    virtual void objectVf23(); virtual void objectVf24(); virtual void objectVf25(); virtual void objectVf26();
    virtual void objectVf27(); virtual void objectVf28(); virtual void objectVf29(); virtual void objectVf30();
    virtual void objectVf31(); virtual void objectVf32(); virtual void objectVf33(); virtual void objectVf34();
    virtual void objectVf35(); virtual void objectVf36(); virtual void objectVf37(); virtual void objectVf38();
    virtual void objectVf39(); virtual void objectVf40(); virtual void objectVf41(); virtual void objectVf42();
    virtual void objectVf43(); virtual void objectVf44();
    virtual void SetAppCulled(bool bAppCulled);
    char pad08[0x100];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    bool GetFlag(unsigned bit) const { return m_uFlags.GetBit(bit); }
};
class BSFadeNode : public NiAVObject {
  public:
    char pad110[0x1a0 - 0x110];
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fFadeDistance;
    int iFrameCounter;
    float fPreviousMaxA;
};

class TESBoundObject {};
class BGSExplosion : public TESBoundObject {};
extern int FUN_1402edb00(const BGSExplosion *self); // BGSExplosion::GetSoundLevelValue
class TESObjectCELL {
  public:
    void AttachReference3D(TESObjectREFR *apRef, bool abOnTop, bool abQueueAttach);
    bool GetWaterHeight(const NiPoint3 &arPos, float &arHeight, ObjectRefHandle *aphOutWaterRef);
};
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject *pObjectReference;
};
class ActorCause {
  public:
    ActorHandle hActor;
    ActorHandle GetActor() const { return hActor; }
};
class TESForm {
  public:
    virtual ~TESForm();
    virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4();
    virtual void formVf5(); virtual void formVf6(); virtual void formVf7(); virtual void formVf8();
    virtual void formVf9(); virtual void formVf10(); virtual void formVf11(); virtual void formVf12();
    virtual void formVf13(); virtual void formVf14(); virtual void formVf15(); virtual void formVf16();
    virtual void formVf17(); virtual void formVf18(); virtual void formVf19(); virtual void formVf20();
    virtual void formVf21(); virtual void formVf22(); virtual void formVf23(); virtual void formVf24();
    virtual void formVf25(); virtual void formVf26(); virtual void formVf27(); virtual void formVf28();
    virtual void formVf29(); virtual void formVf30(); virtual void formVf31(); virtual void formVf32();
    virtual void formVf33(); virtual void formVf34(); virtual void formVf35(); virtual void formVf36();
    virtual void formVf37(); virtual void formVf38(); virtual void formVf39(); virtual void formVf40();
    virtual void formVf41(); virtual void formVf42(); virtual void formVf43(); virtual void formVf44();
    virtual void formVf45(); virtual void formVf46(); virtual void formVf47(); virtual void formVf48();
    virtual void formVf49(); virtual void formVf50(); virtual void formVf51(); virtual void formVf52();
    virtual void formVf53(); virtual void formVf54(); virtual void formVf55(); virtual void formVf56();
    virtual void formVf57(); virtual void formVf58(); virtual void formVf59(); virtual void formVf60();
    virtual void formVf61(); virtual void formVf62(); virtual void formVf63(); virtual void formVf64();
    virtual void formVf65(); virtual void formVf66(); virtual void formVf67(); virtual void formVf68();
    virtual void formVf69(); virtual void formVf70(); virtual void formVf71(); virtual void formVf72();
    virtual void formVf73(); virtual void formVf74(); virtual void formVf75(); virtual void formVf76();
    virtual void formVf77(); virtual void formVf78(); virtual void formVf79(); virtual void formVf80();
    virtual void formVf81(); virtual void formVf82(); virtual void formVf83(); virtual void formVf84();
    virtual void formVf85(); virtual void formVf86(); virtual void formVf87(); virtual void formVf88();
    virtual void formVf89(); virtual void formVf90(); virtual void formVf91(); virtual void formVf92();
    virtual void formVf93(); virtual void formVf94(); virtual void formVf95(); virtual void formVf96();
    virtual void formVf97(); virtual void formVf98(); virtual void formVf99(); virtual void formVf100();
    virtual void formVf101();
    virtual ActorCause *GetActorCause() const;
    virtual void formVf103(); virtual void formVf104(); virtual void formVf105(); virtual void formVf106();
    virtual void formVf107(); virtual void formVf108(); virtual void formVf109(); virtual void formVf110();
    virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
    virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
    virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
    virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
    virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
    virtual void formVf131(); virtual void formVf132();
    virtual void InitHavok();
    virtual void formVf134(); virtual void formVf135(); virtual void formVf136(); virtual void formVf137();
    virtual void formVf138(); virtual void formVf139();
    virtual NiAVObject *Get3D() const;
    char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    ObjectRefHandle GetHandle();

    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padf0[0x110 - 0xf0];
};
class AIProcess {
  public:
    void SetActorsDetectionEvent(Actor *, const NiPoint3 &arLocation, int aiSoundLevel, TESObjectREFR *apRef);
};
class Actor : public TESObjectREFR {
  public:
    char pad110[0x300 - 0x110];
    AIProcess *pCurrentProcess;
};
class PlayerCamera {
  public:
    bool GetCameraPosition(NiPoint3 &arPosition, bool abAddPlayerPos);
};
class TESImageSpaceModifier {
  public:
    static TESImageSpaceModifier *GetExplosionInFace();
};
class ImageSpaceModifierInstanceForm {
  public:
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *apMod, float afStrength,
                                                   NiAVObject *apTarget);
};
class CombatFormulas {
  public:
    static float CalcExplosionPower(float afExplosionInnerRadius, float afExplosionOuterRadius, float afDistance);
};
class BSTempEffectParticle {
  public:
    static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime, const char *apParticleFilename,
                                       const NiMatrix3 &aRotation, const NiPoint3 &aPosition, float afScale,
                                       unsigned int auiFlags, NiAVObject *apFollowObject);
};
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance {
  public:
    BGSObjectInstance(const BGSObjectInstance &);
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
  public:
    BGSObjectInstanceT(const BGSObjectInstanceT &rhs) : BGSObjectInstance(rhs) {}
};
namespace NVFlex {
void SpawnExplosion(TESObjectCELL *cell, BGSExplosion *expBase, BGSObjectInstanceT<TESObjectWEAP> weapInst,
                    const NiPoint3 &position, float radius, float bias, float lifetime);
}
float FindTimeForNoteKey(NiAVObject *pObject, const char *pcSequenceName, const char *pcKeyName);
void ShakeCamera(float afMult, const NiPoint3 &arPos, float afDuration, float afDistanceMult);

struct VATS {
    char pad00[0x40];
    unsigned eMode;
};
struct BGSSaveLoadManager {
    char pad000[0x360];
    unsigned uiFlags;
    bool GetFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
extern VATS *DAT_1458e2a30;
extern PlayerCamera *DAT_1458ceb28;
extern TESObjectREFR *DAT_145aa4388;
extern BGSSaveLoadManager *DAT_145a73360;
extern Setting DAT_14372bd40, DAT_14372c340, DAT_14372bd70, DAT_14372bd58, DAT_14372bce0;
extern const char DAT_142c8b808[];
extern bool DAT_14374a6b0;
extern BSTArrayBase DAT_145a57ac0;

class Explosion : public TESObjectREFR {
  public:
    bool TestExplosionUnderWater();
    void Init3D();
    void AttachLight();
    bool StartSounds();

  protected:
    bool GetExplosionArtReady();

  private:
    bool CheckInit3D();
    bool GetFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }

    char pad110[0x528 - 0x110];
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    char pad540[0x594 - 0x540];
    ObjectRefHandle hExplodedRef;
    char pad598[0x5b0 - 0x598];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    char pad5c0[0x5f8 - 0x5c0];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140fb0a60
bool Explosion::CheckInit3D() {
    ScopedMemoryContext context(0x5d);
    if (!GetFlag(8))
        TestExplosionUnderWater();
    if (!GetExplosionArtReady())
        return false;
    bool bInit = GetFlag(6);
    {
        NiAVObject *p3D = Get3D();
        if (!bInit && p3D) {
            uiFlags |= 0x40;
            bInit = true;
            float fDistance;
            if (DAT_1458e2a30->eMode != 0) {
                NiPoint3 cameraLoc;
                DAT_1458ceb28->GetCameraPosition(cameraLoc, true);
                NiPoint3A offset;
                offset.x = cameraLoc.x - data.Location.x;
                offset.y = cameraLoc.y - data.Location.y;
                offset.z = cameraLoc.z - data.Location.z;
                fDistance = offset.Length();
            } else {
                fDistance = (DAT_145aa4388->data.Location - data.Location).Length();
            }
            float fPower = CombatFormulas::CalcExplosionPower(fInnerRadius, fOuterRadius, fDistance);
            if (fPower > DAT_14372bd40.uValue.f && !GetFlag(4))
                ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetExplosionInFace(), 1.0f, 0);
            Init3D();
            if (fAge < f3dLifetime)
                AttachLight();
            InitHavok();
            p3D = Get3D();
            if (p3D && pParentCell) {
                p3D->SetAppCulled(fPower > DAT_14372bd40.uValue.f && !GetFlag(4));
                pParentCell->AttachReference3D(this, false, true);
                if (p3D->GetFlag(14)) {
                    BSFadeNode *pFadeNode = p3D->IsFadeNode();
                    if (pFadeNode) {
                        pFadeNode->fPreviousMaxA = 1.0f;
                        pFadeNode->fCurrentDecalFade = 1.0f;
                        pFadeNode->fCurrentFade = 1.0f;
                        pFadeNode->m_uFlags.SetBit(true, 0x2000000000);
                    }
                }
            }
            fBuildTime = FindTimeForNoteKey(p3D, "SpecialIdle_AreaEffect", DAT_142c8b808);
            if (!DAT_145a73360->GetFlag(1)) {
                ActorCause *pActorCause = GetActorCause();
                ActorSmartPointer spactorCause(pActorCause ? pActorCause->GetActor() : ActorHandle());
                if (spactorCause && spactorCause->pCurrentProcess) {
                    ObjectRefSmartPointer spexpRef(hExplodedRef);
                    AIProcess *pProcess = spactorCause->pCurrentProcess;
                    int iSoundLevel = FUN_1402edb00(static_cast<BGSExplosion *>(data.pObjectReference));
                    pProcess->SetActorsDetectionEvent(spactorCause, data.Location, iSoundLevel, spexpRef);
                }
                if (StartSounds() && DAT_1458e2a30->eMode == 0)
                    ShakeCamera(DAT_14372c340.uValue.f * fOuterRadius, data.Location, 0.0f, 1.0f);
                if (pParentCell && GetFlag(5)) {
                    NiPoint3A splashLocation = data.Location;
                    pParentCell->GetWaterHeight(splashLocation, splashLocation.z, 0);
                    float fScale = fOuterRadius / DAT_14372bd70.uValue.f;
                    RotationAxes spin = RotationAxes::aroundZ(-BSRandom::FloatTwoPi());
                    NiMatrix3 rotation;
                    rotation.m_pEntry[0] = spin.rows[0];
                    rotation.m_pEntry[1] = spin.rows[1];
                    rotation.m_pEntry[2] = spin.rows[2];
                    BSTempEffectParticle::Spawn(DAT_145aa4388->pParentCell, 1.0f, DAT_14372bd58.uValue.str, rotation,
                                                splashLocation, fScale, 7, 0);
                }
                float fBias = DAT_14372bce0.uValue.f;
                float fRadius = fOuterRadius;
                NVFlex::SpawnExplosion(pParentCell, static_cast<BGSExplosion *>(data.pObjectReference), WeaponSource,
                                       data.Location, fRadius, fBias, 0.0f);
            }
            if (DAT_14374a6b0)
                FUN_1400d8290(&DAT_145a57ac0, GetHandle());
        }
    }
    return bInit;
}
}   // namespace f4m_140fb0a60
