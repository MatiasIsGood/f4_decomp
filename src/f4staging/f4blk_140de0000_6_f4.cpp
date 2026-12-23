// src/f4staging/f4blk_140de0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140de65a0
namespace f4m_140de65a0 {
class Actor;
class HitData;
class TESObjectREFR;
class GrenadeProjectile;
class bhkNPCollisionObject;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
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
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = apObject;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject; // 00
};

extern __m128 DAT_142c4a520;

class NiPoint3A
{
public:
    // Length of the vector, masked to zero where it compares equal to the
    // reference constant.
    float Length() const
    {
        __m128 v = _mm_load_ps(&x);
        __m128 sq = _mm_mul_ps(v, v);
        __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
        sq = _mm_add_ss(sq, t);
        t = _mm_shuffle_ps(t, t, 0x55);
        sq = _mm_add_ss(sq, t);
        sq = _mm_shuffle_ps(sq, sq, 0);
        __m128 len = _mm_sqrt_ps(sq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DAT_142c4a520, len), len));
    }

    float x;   // 00
    float y;   // 04
    float z;   // 08
    float pad; // 0C
};

class NiAVObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();

    uint32_t m_uiRefCount;    // 08
    NiAVObject* pSceneObject; // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    float GetMass() const;

    uint64_t unk18;               // 18 not identified yet
    void* spSystem;               // 20
    unsigned int uiSystemBodyIdx; // 28
};

struct DamageImpactData
{
    NiPoint3A kLocation;            // 00
    NiPoint3A kNormal;              // 10
    NiPoint3A kVelocity;            // 20
    bhkNPCollisionObject* spColObj; // 30
};

class TESForm
{
public:
    virtual void FormV00(); virtual void FormV01(); virtual void FormV02(); virtual void FormV03();
    virtual void FormV04(); virtual void FormV05(); virtual void FormV06(); virtual void FormV07();
    virtual void FormV08(); virtual void FormV09(); virtual void FormV0A(); virtual void FormV0B();
    virtual void FormV0C(); virtual void FormV0D(); virtual void FormV0E(); virtual void FormV0F();
    virtual void FormV10(); virtual void FormV11(); virtual void FormV12(); virtual void FormV13();
    virtual void FormV14(); virtual void FormV15(); virtual void FormV16(); virtual void FormV17();
    virtual void FormV18(); virtual void FormV19(); virtual void FormV1A(); virtual void FormV1B();
    virtual void FormV1C(); virtual void FormV1D(); virtual void FormV1E(); virtual void FormV1F();
    virtual void FormV20(); virtual void FormV21(); virtual void FormV22(); virtual void FormV23();
    virtual void FormV24(); virtual void FormV25(); virtual void FormV26(); virtual void FormV27();
    virtual void FormV28(); virtual void FormV29(); virtual void FormV2A(); virtual void FormV2B();
    virtual void FormV2C(); virtual void FormV2D(); virtual void FormV2E(); virtual void FormV2F();
    virtual void FormV30(); virtual void FormV31(); virtual void FormV32(); virtual void FormV33();
    virtual void FormV34(); virtual void FormV35(); virtual void FormV36(); virtual void FormV37();
    virtual void FormV38(); virtual void FormV39(); virtual void FormV3A(); virtual void FormV3B();
    virtual void FormV3C(); virtual void FormV3D(); virtual void FormV3E(); virtual void FormV3F();
    virtual void FormV40(); virtual void FormV41(); virtual void FormV42(); virtual void FormV43();
    virtual void FormV44(); virtual void FormV45(); virtual void FormV46(); virtual void FormV47();
    virtual void FormV48(); virtual void FormV49(); virtual void FormV4A(); virtual void FormV4B();
    virtual void FormV4C(); virtual void FormV4D(); virtual void FormV4E(); virtual void FormV4F();
    virtual void FormV50(); virtual void FormV51(); virtual void FormV52(); virtual void FormV53();
    virtual void FormV54(); virtual void FormV55(); virtual void FormV56(); virtual void FormV57();
    virtual void FormV58(); virtual void FormV59(); virtual void FormV5A(); virtual void FormV5B();
    virtual void FormV5C(); virtual void FormV5D(); virtual void FormV5E(); virtual void FormV5F();
    virtual void FormV60(); virtual void FormV61(); virtual void FormV62(); virtual void FormV63();
    virtual void FormV64(); virtual void FormV65(); virtual void FormV66(); virtual void FormV67();
    virtual void FormV68(); virtual void FormV69(); virtual void FormV6A(); virtual void FormV6B();
    virtual void FormV6C(); virtual void FormV6D(); virtual void FormV6E(); virtual void FormV6F();
    virtual void FormV70(); virtual void FormV71(); virtual void FormV72(); virtual void FormV73();
    virtual void FormV74(); virtual void FormV75(); virtual void FormV76(); virtual void FormV77();
    virtual void FormV78(); virtual void FormV79(); virtual void FormV7A(); virtual void FormV7B();
    virtual void FormV7C(); virtual void FormV7D(); virtual void FormV7E(); virtual void FormV7F();
    virtual void FormV80(); virtual void FormV81(); virtual void FormV82(); virtual void FormV83();
    virtual void FormV84(); virtual void FormV85(); virtual void FormV86(); virtual void FormV87();
    virtual void FormV88(); virtual void FormV89(); virtual void FormV8A(); virtual void FormV8B();
    virtual void FormV8C(); virtual void FormV8D(); virtual void FormV8E(); virtual void FormV8F();
    virtual void FormV90(); virtual void FormV91(); virtual void FormV92(); virtual void FormV93();
    virtual void FormV94(); virtual void FormV95(); virtual void FormV96(); virtual void FormV97();
    virtual void FormV98(); virtual void FormV99(); virtual void FormV9A(); virtual void FormV9B();
    virtual void FormV9C(); virtual void FormV9D(); virtual void FormV9E(); virtual void FormV9F();
    virtual void FormVA0(); virtual void FormVA1(); virtual void FormVA2(); virtual void FormVA3();
    virtual void FormVA4(); virtual void FormVA5(); virtual void FormVA6(); virtual void FormVA7();
    virtual void FormVA8(); virtual void FormVA9(); virtual void FormVAA(); virtual void FormVAB();
    virtual void FormVAC(); virtual void FormVAD(); virtual void FormVAE(); virtual void FormVAF();
    virtual void FormVB0(); virtual void FormVB1(); virtual void FormVB2(); virtual void FormVB3();
    virtual void FormVB4(); virtual void FormVB5();

    uint64_t unk08[3]; // 08 not identified yet
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount; // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual GrenadeProjectile* AsGrenadeProjectile(); // B6

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
};

class GrenadeProjectile : public TESObjectREFR
{
public:
    virtual void RefrVB7(); virtual void RefrVB8(); virtual void RefrVB9(); virtual void RefrVBA();
    virtual void RefrVBB(); virtual void RefrVBC(); virtual void RefrVBD(); virtual void RefrVBE();
    virtual void RefrVBF(); virtual void RefrVC0(); virtual void RefrVC1(); virtual void RefrVC2();
    virtual void RefrVC3(); virtual void RefrVC4(); virtual void RefrVC5(); virtual void RefrVC6();
    virtual bool CanReportCollision(); // C7

    void ReportCollision(Actor* apActor, const NiPoint3A& arLocation, const NiPoint3A& arNormal);
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle; // 00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Fills the smart pointer from the handle and does not keep its address;
    // the game's code relies on that (callers keep the result in a register).
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& arSmartPointerOut);
};

class HitData
{
public:
    HitData();
    ~HitData();

    void InitializeImpactData(TESObjectREFR* apSource, Actor* apTarget, float afDamage,
                              DamageImpactData* apData);

    uint64_t unk00[18]; // 00 not identified yet
    float fTotalDamage; // 90
    uint32_t unk94[19]; // 94 not identified yet
};

class Actor
{
public:
    void HitMe(const HitData& arHitData);
};

class PlayerCharacter
{
public:
    ObjectRefHandle QGrabbedRef() const { return hGrabbedRef; }

    uint8_t unk000[0xB5C];       // 000 not identified yet
    ObjectRefHandle hGrabbedRef; // B5C
};

namespace TESHavokUtilities
{
float GetDamageForImpact(float afMass, float afSpeed);
const bool IsTelekinesisObject(bhkNPCollisionObject* apColObj);
bool IsPlayerGrabThrownObject(bhkNPCollisionObject* apColObj);
}

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

extern PlayerCharacter* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;

namespace
{
class ProcessDamageImpactsVisitor
{
public:
    BSContainer::ForEachResult operator()(bhkNPCollisionObject*, DamageImpactData* apData);

    Actor* pActor; // 00
};

// Handles one queued physics impact against the visitor's actor: a grenade
// that hit the actor is told about the collision, and any other object that
// is not held or thrown by the player deals impact damage based on its mass
// and speed.
// src: PC_PDB_2019 0x140de65a0
BSContainer::ForEachResult ProcessDamageImpactsVisitor::operator()(bhkNPCollisionObject*,
                                                                   DamageImpactData* apData)
{
    if (apData)
    {
        NiAVObject* pObject = apData->spColObj ? apData->spColObj->pSceneObject : 0;
        NiPointer<TESObjectREFR> spRef;
        NiPointer<TESObjectREFR> spgrab;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            DAT_145aa4388->QGrabbedRef(), spgrab);
        if (pObject)
        {
            spRef = TESObjectREFR::FindReferenceFor3D(pObject);
            if (spRef && spRef != spgrab)
            {
                GrenadeProjectile* pGrenade = spRef->AsGrenadeProjectile();
                if (pGrenade)
                {
                    if (pGrenade->CanReportCollision())
                        pGrenade->ReportCollision(pActor, apData->kLocation, apData->kNormal);
                }
                else if (!TESHavokUtilities::IsPlayerGrabThrownObject(apData->spColObj) &&
                         (pActor != DAT_1459d6fd0 ||
                          !TESHavokUtilities::IsTelekinesisObject(apData->spColObj)))
                {
                    float fDamage = TESHavokUtilities::GetDamageForImpact(
                        apData->spColObj->GetMass(), apData->kVelocity.Length());
                    HitData hitData;
                    hitData.InitializeImpactData(spRef, pActor, fDamage, apData);
                    if (hitData.fTotalDamage > 0.0f)
                        pActor->HitMe(hitData);
                }
            }
        }
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_140de65a0
