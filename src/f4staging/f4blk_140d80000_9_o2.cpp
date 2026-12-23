// src/f4staging/f4blk_140d80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x140d89200
namespace f4m_140d89200 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    float mc8; // +0xc8
    uint8_t padcc[0x4];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    void* m100; // +0x100
    uint8_t pad108[0x1f8];
    void* m300; // +0x300
};

void* FUN_14008b5f0(void*);
void* FUN_14008fbc0(void*, void*, float, void*);
void* FUN_14040f290(void*);
void* FUN_140482eb0(void*, void*, void*, void*, float);
void* FUN_140d85160(void*, void*, float, float, void*, void*, unsigned char, unsigned char, unsigned char);
void* FUN_140e2a710(void*);

void FUN_140d89200(Object* apArg1, void* apArg2, float apArg3, void* apArg4, void* apArg5)
{
    FUN_14008fbc0(apArg1->m100, apArg2, apArg3, apArg4);
    FUN_140d85160(apArg1, apArg2, apArg3, 0.0f, apArg4, apArg5, 1, 0, 0);
    void* result3 = FUN_14008b5f0(apArg1->m100);
    void* value9 = apArg2;
    if (result3 != 0 && apArg1->m300 != 0)
    {
        void* __restrict result4 = FUN_140e2a710(apArg1->m300);
        void* value8 = apArg2;
        if (result4 != 0)
        {
            void* value5 = apArg1->mb8;
            FUN_140482eb0(apArg1, (FUN_14040f290(apArg1)), value5, &apArg1->md0, apArg1->mc8);
            value8 = value5;
        }
        value9 = value8;
    }
}
}   // namespace f4m_140d89200

// @f4 0x140d89690
namespace f4m_140d89690 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_1400229c0(void* out, void* src);

struct FUN_140411410_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" uint32_t* FUN_140d89690(FUN_140411410_Struct* self, uint32_t* out)
{
    if (self != nullptr && (self->unk28 & 0x3FF) == 0) {
        *out = DAT_1438cce04;
        return out;
    }
    FUN_1400229c0(out, self);
    return out;
}
}   // namespace f4m_140d89690

// @f4 0x140d896e0
namespace f4m_140d896e0 {
// src: PC_PDB_2019 0x140d896e0 (Actor::GetEyeLevel, Game/AI/Actor.cpp)

class PlayerCamera
{
public:
    float Get3rdPersonCameraEyeHeight();
};

struct CachedValues
{
    char pad00[0x14];
    float cachedEyeLevel;  // 14
    char pad18[0x14];
    uint32_t flags;        // 2c

    bool IsEyeLevelDirty() const { return !((flags >> 9) & 1); }
};

class AIProcess
{
public:
    char pad00[0x58];
    CachedValues* cachedValues;  // 58

    const CachedValues* GetCachedValues() const { return cachedValues; }
};

class Actor;
extern Actor* DAT_1459d6fd0;          // player character
extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera::pinstanceS

class Actor
{
public:
    float GetEyeLevel() const;
    float CalculateCachedEyeLevel() const;

    char pad000[0x300];
    AIProcess* pCurrentProcess;  // 300
};

float Actor::GetEyeLevel() const
{
    if (this == DAT_1459d6fd0) {
        return DAT_1458ceb28->Get3rdPersonCameraEyeHeight();
    }
    const CachedValues* cached = pCurrentProcess ? pCurrentProcess->GetCachedValues() : 0;
    if (cached && !cached->IsEyeLevelDirty()) {
        return cached->cachedEyeLevel;
    }
    return CalculateCachedEyeLevel();
}
}   // namespace f4m_140d896e0

// @f4 0x140d89a10
namespace f4m_140d89a10 {
struct BSIntrusiveRefCounted {
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* ptr = pPtr;
        if (ptr && ptr->DecRef() == 0) {
            delete ptr;
        }
    }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        uint8_t precedingReach[0xcc - sizeof(TBO_InstanceData)];
        float reach;
    };

    uint8_t precedingWeaponData[0x198 - sizeof(TESForm)];
    InstanceData weaponData;
};

class BGSObjectInstance {
protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    const T* GetObject() const { return static_cast<const T*>(pObject); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.get());
    }
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    float GetReach() const;
};

// src: PC_PDB_2019 0x140d89a10
float Actor::GetReach() const
{
    const BGSObjectInstanceT<TESObjectWEAP> weapon = GetUnarmedWeapon();
    const TESObjectWEAP::InstanceData* data = weapon.GetInstanceData();
    return data ? data->reach : weapon.GetObject()->weaponData.reach;
}
}   // namespace f4m_140d89a10

// @f4 0x140d89a70
namespace f4m_140d89a70 {
// src: reasoned name (DirectXMath SSE path, Windows 8 SDK)
namespace DirectX
{
typedef __m128 XMVECTOR;

struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        XMVECTOR v;
    };
    operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 g_XMIdentityR3;

void XMScalarSinCos(float* pSin, float* pCos, float Value);   // 0x14018a1b0

struct __declspec(align(16)) XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
};
}

// DirectXMath constants without a name in the map
extern const DirectX::XMVECTORF32 DAT_142c5aed0;  // g_XMIdentityR2
extern const DirectX::XMVECTORF32 DAT_142c5af30;  // g_XMNegateX

namespace DirectX
{
inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DAT_142c5af30);
    M.r[1] = vCos;
    M.r[2] = DAT_142c5aed0;
    M.r[3] = g_XMIdentityR3;
    return M;
}
}

// src: PC_PDB_2019 (NiMatrix3: three 16-byte rows)
class NiMatrix3 {
public:
    union NiPoint4 { DirectX::XMVECTOR v; float pt[4]; } entry[3];
    NiMatrix3() {}
    explicit NiMatrix3(const DirectX::XMMATRIX& m)
    {
        _mm_store_ps(entry[0].pt, m.r[0]);
        _mm_store_ps(entry[1].pt, m.r[1]);
        _mm_store_ps(entry[2].pt, m.r[2]);
    }
    DirectX::XMVECTOR GetRowV(int i) const { return _mm_load_ps(entry[i].pt); }
    void MakeZRotation(float fAngle) { *this = NiMatrix3(DirectX::XMMatrixRotationZ(-fAngle)); }
    NiPoint3 GetRow(int i) const
    {
        DirectX::XMVECTOR v = GetRowV(i);
        NiPoint3 r;
        r.x = _mm_cvtss_f32(v);
        r.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)));
        r.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)));
        return r;
    }
};

class PlayerCamera {
public:
    float Get3rdPersonCameraEyeHeight();   // 0x14124a040
};
extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera::pinstanceS

// src: CommonLibF4 (AIProcess cached values, eye level at 0x14, flags at 0x2c)
struct CachedValues {
    float fCachedRadius;        // 0x00
    float fCachedWidth;         // 0x04
    float fCachedLength;        // 0x08
    float fCachedForwardLength; // 0x0c
    float fCachedDPS;           // 0x10
    float fCachedEyeLevel;      // 0x14
    char pad18[0x2c - 0x18];
    union {
        unsigned int uiFlags;       // 0x2c
        struct {
            unsigned int uiLowFlags : 9;
            unsigned int bEyeLevelCached : 1;   // bit 9
            unsigned int uiHighFlags : 22;
        };
    };
    bool IsEyeLevelDirty() const { return !bEyeLevelCached; }
};

class AIProcess {
public:
    char pad00[0x58];
    CachedValues* pCachedValues;   // 0x58

    CachedValues* GetCachedValues() const { return pCachedValues; }
};

class Actor;
extern Actor* DAT_1459d6fd0;   // the player reference

// src: PC_PDB_2019 (Actor, 0x490 bytes; vtable slots by offset, GetEyeHeading at 0x638, GetEyeVector slot 231)
class Actor {
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018(); virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058(); virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098(); virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8(); virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198(); virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8();
    virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338();
    virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370(); virtual void v378();
    virtual void v380(); virtual void v388(); virtual void v390(); virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0(); virtual void v3b8();
    virtual void v3c0(); virtual void v3c8(); virtual void v3d0(); virtual void v3d8(); virtual void v3e0(); virtual void v3e8(); virtual void v3f0(); virtual void v3f8();
    virtual void v400(); virtual void v408(); virtual void v410(); virtual void v418(); virtual void v420(); virtual void v428(); virtual void v430(); virtual void v438();
    virtual void v440(); virtual void v448(); virtual void v450(); virtual void v458(); virtual void v460(); virtual void v468(); virtual void v470(); virtual void v478();
    virtual void v480(); virtual void v488(); virtual void v490(); virtual void v498(); virtual void v4a0(); virtual void v4a8(); virtual void v4b0(); virtual void v4b8();
    virtual void v4c0(); virtual void v4c8(); virtual void v4d0(); virtual void v4d8(); virtual void v4e0(); virtual void v4e8(); virtual void v4f0(); virtual void v4f8();
    virtual void v500(); virtual void v508(); virtual void v510(); virtual void v518(); virtual void v520(); virtual void v528(); virtual void v530(); virtual void v538();
    virtual void v540(); virtual void v548(); virtual void v550(); virtual void v558(); virtual void v560(); virtual void v568(); virtual void v570(); virtual void v578();
    virtual void v580(); virtual void v588(); virtual void v590(); virtual void v598(); virtual void v5a0(); virtual void v5a8(); virtual void v5b0(); virtual void v5b8();
    virtual void v5c0(); virtual void v5c8(); virtual void v5d0(); virtual void v5d8(); virtual void v5e0(); virtual void v5e8(); virtual void v5f0(); virtual void v5f8();
    virtual void v600(); virtual void v608(); virtual void v610(); virtual void v618(); virtual void v620(); virtual void v628(); virtual void v630();
    virtual float GetEyeHeading() const;
    virtual void v640(); virtual void v648(); virtual void v650(); virtual void v658(); virtual void v660(); virtual void v668(); virtual void v670(); virtual void v678();
    virtual void v680(); virtual void v688(); virtual void v690(); virtual void v698(); virtual void v6a0(); virtual void v6a8(); virtual void v6b0(); virtual void v6b8();
    virtual void v6c0(); virtual void v6c8(); virtual void v6d0(); virtual void v6d8(); virtual void v6e0(); virtual void v6e8(); virtual void v6f0(); virtual void v6f8();
    virtual void v700(); virtual void v708(); virtual void v710(); virtual void v718(); virtual void v720(); virtual void v728(); virtual void v730();
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;

    float CalculateCachedEyeLevel() const;   // 0x140db0da0
    float GetEyeLevel() const
    {
        if (this == DAT_1459d6fd0)
            return DAT_1458ceb28->Get3rdPersonCameraEyeHeight();
        CachedValues* pCached = pCurrentProcess ? pCurrentProcess->GetCachedValues() : 0;
        if (pCached && !pCached->IsEyeLevelDirty())
            return pCached->fCachedEyeLevel;
        return CalculateCachedEyeLevel();
    }

    char pad008[0xd0 - 0x8];
    NiPoint3 kLocation;            // 0xd0 (data.Location)
    char pad0dc[0x300 - 0xdc];
    AIProcess* pCurrentProcess;    // 0x300
};

// src: PC_PDB_2019 0x140d89a70
void Actor::GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const
{
    aOrigin = kLocation;
    const float fEyeLevel = GetEyeLevel();
    NiPoint3* __restrict pOrigin = &aOrigin;
    pOrigin->z += fEyeLevel;
    NiMatrix3 rot(DirectX::XMMatrixRotationZ(-GetEyeHeading()));
    DirectX::XMVECTOR v = rot.GetRowV(1);
    aDirection.x = _mm_cvtss_f32(v);
    aDirection.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)));
    aDirection.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)));
    aDirection.Unitize();
}
}   // namespace f4m_140d89a70

// @f4 0x140d89ba0
namespace f4m_140d89ba0 {
class AIProcess;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class SpellItem;
class TESFaction;
class TESForm;
class TESPackage;

class bhkNonSupportContactEvent;
class BSTransformDeltaEvent;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}

// src: PC_PDB_2019 (Actor base class); unidentified virtual declarations preserve the dispatch order.
class TESObjectREFR {
public:
    virtual void UnidentifiedVirtual000();
    virtual void UnidentifiedVirtual001();
    virtual void UnidentifiedVirtual002();
    virtual void UnidentifiedVirtual003();
    virtual void UnidentifiedVirtual004();
    virtual void UnidentifiedVirtual005();
    virtual void UnidentifiedVirtual006();
    virtual void UnidentifiedVirtual007();
    virtual void UnidentifiedVirtual008();
    virtual void UnidentifiedVirtual009();
    virtual void UnidentifiedVirtual00A();
    virtual void UnidentifiedVirtual00B();
    virtual void UnidentifiedVirtual00C();
    virtual void UnidentifiedVirtual00D();
    virtual void UnidentifiedVirtual00E();
    virtual void UnidentifiedVirtual00F();
    virtual void UnidentifiedVirtual010();
    virtual void UnidentifiedVirtual011();
    virtual void UnidentifiedVirtual012();
    virtual void UnidentifiedVirtual013();
    virtual void UnidentifiedVirtual014();
    virtual void UnidentifiedVirtual015();
    virtual void UnidentifiedVirtual016();
    virtual void UnidentifiedVirtual017();
    virtual void UnidentifiedVirtual018();
    virtual void UnidentifiedVirtual019();
    virtual void UnidentifiedVirtual01A();
    virtual void UnidentifiedVirtual01B();
    virtual void UnidentifiedVirtual01C();
    virtual void UnidentifiedVirtual01D();
    virtual void UnidentifiedVirtual01E();
    virtual void UnidentifiedVirtual01F();
    virtual void UnidentifiedVirtual020();
    virtual void UnidentifiedVirtual021();
    virtual void UnidentifiedVirtual022();
    virtual void UnidentifiedVirtual023();
    virtual void UnidentifiedVirtual024();
    virtual void UnidentifiedVirtual025();
    virtual void UnidentifiedVirtual026();
    virtual void UnidentifiedVirtual027();
    virtual void UnidentifiedVirtual028();
    virtual void UnidentifiedVirtual029();
    virtual void UnidentifiedVirtual02A();
    virtual void UnidentifiedVirtual02B();
    virtual void UnidentifiedVirtual02C();
    virtual void UnidentifiedVirtual02D();
    virtual void UnidentifiedVirtual02E();
    virtual void UnidentifiedVirtual02F();
    virtual void UnidentifiedVirtual030();
    virtual void UnidentifiedVirtual031();
    virtual void UnidentifiedVirtual032();
    virtual void UnidentifiedVirtual033();
    virtual void UnidentifiedVirtual034();
    virtual void UnidentifiedVirtual035();
    virtual void UnidentifiedVirtual036();
    virtual void UnidentifiedVirtual037();
    virtual void UnidentifiedVirtual038();
    virtual void UnidentifiedVirtual039();
    virtual void UnidentifiedVirtual03A();
    virtual void UnidentifiedVirtual03B();
    virtual void UnidentifiedVirtual03C();
    virtual void UnidentifiedVirtual03D();
    virtual void UnidentifiedVirtual03E();
    virtual void UnidentifiedVirtual03F();
    virtual void UnidentifiedVirtual040();
    virtual void UnidentifiedVirtual041();
    virtual void UnidentifiedVirtual042();
    virtual void UnidentifiedVirtual043();
    virtual void UnidentifiedVirtual044();
    virtual void UnidentifiedVirtual045();
    virtual void UnidentifiedVirtual046();
    virtual void UnidentifiedVirtual047();
    virtual void UnidentifiedVirtual048();
    virtual void UnidentifiedVirtual049();
    virtual void UnidentifiedVirtual04A();
    virtual void UnidentifiedVirtual04B();
    virtual void UnidentifiedVirtual04C();
    virtual void UnidentifiedVirtual04D();
    virtual void UnidentifiedVirtual04E();
    virtual void UnidentifiedVirtual04F();
    virtual void UnidentifiedVirtual050();
    virtual void UnidentifiedVirtual051();
    virtual void UnidentifiedVirtual052();
    virtual void UnidentifiedVirtual053();
    virtual void UnidentifiedVirtual054();
    virtual void UnidentifiedVirtual055();
    virtual void UnidentifiedVirtual056();
    virtual void UnidentifiedVirtual057();
    virtual void UnidentifiedVirtual058();
    virtual void UnidentifiedVirtual059();
    virtual void UnidentifiedVirtual05A();
    virtual void UnidentifiedVirtual05B();
    virtual void UnidentifiedVirtual05C();
    virtual void UnidentifiedVirtual05D();
    virtual void UnidentifiedVirtual05E();
    virtual void UnidentifiedVirtual05F();
    virtual void UnidentifiedVirtual060();
    virtual void UnidentifiedVirtual061();
    virtual void UnidentifiedVirtual062();
    virtual void UnidentifiedVirtual063();
    virtual void UnidentifiedVirtual064();
    virtual void UnidentifiedVirtual065();
    virtual void UnidentifiedVirtual066();
    virtual void UnidentifiedVirtual067();
    virtual void UnidentifiedVirtual068();
    virtual void UnidentifiedVirtual069();
    virtual void UnidentifiedVirtual06A();
    virtual void UnidentifiedVirtual06B();
    virtual void UnidentifiedVirtual06C();
    virtual void UnidentifiedVirtual06D();
    virtual void UnidentifiedVirtual06E();
    virtual void UnidentifiedVirtual06F();
    virtual void UnidentifiedVirtual070();
    virtual void UnidentifiedVirtual071();
    virtual void UnidentifiedVirtual072();
    virtual void UnidentifiedVirtual073();
    virtual void UnidentifiedVirtual074();
    virtual void UnidentifiedVirtual075();
    virtual void UnidentifiedVirtual076();
    virtual void UnidentifiedVirtual077();
    virtual void UnidentifiedVirtual078();
    virtual void UnidentifiedVirtual079();
    virtual void UnidentifiedVirtual07A();
    virtual void UnidentifiedVirtual07B();
    virtual void UnidentifiedVirtual07C();
    virtual void UnidentifiedVirtual07D();
    virtual void UnidentifiedVirtual07E();
    virtual void UnidentifiedVirtual07F();
    virtual void UnidentifiedVirtual080();
    virtual void UnidentifiedVirtual081();
    virtual void UnidentifiedVirtual082();
    virtual void UnidentifiedVirtual083();
    virtual void UnidentifiedVirtual084();
    virtual void UnidentifiedVirtual085();
    virtual void UnidentifiedVirtual086();
    virtual void UnidentifiedVirtual087();
    virtual void UnidentifiedVirtual088();
    virtual void UnidentifiedVirtual089();
    virtual void UnidentifiedVirtual08A();
    virtual void UnidentifiedVirtual08B();
    virtual void UnidentifiedVirtual08C();
    virtual void UnidentifiedVirtual08D();
    virtual void UnidentifiedVirtual08E();
    virtual void UnidentifiedVirtual08F();
    virtual void UnidentifiedVirtual090();
    virtual void UnidentifiedVirtual091();
    virtual void UnidentifiedVirtual092();
    virtual void UnidentifiedVirtual093();
    virtual void UnidentifiedVirtual094();
    virtual void UnidentifiedVirtual095();
    virtual void UnidentifiedVirtual096();
    virtual void UnidentifiedVirtual097();
    virtual void UnidentifiedVirtual098();
    virtual void UnidentifiedVirtual099();
    virtual void UnidentifiedVirtual09A();
    virtual void UnidentifiedVirtual09B();
    virtual void UnidentifiedVirtual09C();
    virtual void UnidentifiedVirtual09D();
    virtual void UnidentifiedVirtual09E();
    virtual void UnidentifiedVirtual09F();
    virtual void UnidentifiedVirtual0A0();
    virtual void UnidentifiedVirtual0A1();
    virtual void UnidentifiedVirtual0A2();
    virtual void UnidentifiedVirtual0A3();
    virtual void UnidentifiedVirtual0A4();
    virtual void UnidentifiedVirtual0A5();
    virtual void UnidentifiedVirtual0A6();
    virtual void UnidentifiedVirtual0A7();
    virtual void UnidentifiedVirtual0A8();
    virtual void UnidentifiedVirtual0A9();
    virtual void UnidentifiedVirtual0AA();
    virtual void UnidentifiedVirtual0AB();
    virtual void UnidentifiedVirtual0AC();
    virtual void UnidentifiedVirtual0AD();
    virtual void UnidentifiedVirtual0AE();
    virtual void UnidentifiedVirtual0AF();
    virtual void UnidentifiedVirtual0B0();
    virtual void UnidentifiedVirtual0B1();
    virtual void UnidentifiedVirtual0B2();
    virtual void UnidentifiedVirtual0B3();
    virtual void UnidentifiedVirtual0B4();
    virtual void UnidentifiedVirtual0B5();
    virtual void UnidentifiedVirtual0B6();
    virtual void UnidentifiedVirtual0B7();
    virtual void UnidentifiedVirtual0B8();
    virtual void UnidentifiedVirtual0B9();
    virtual void UnidentifiedVirtual0BA();
    virtual void UnidentifiedVirtual0BB();
    virtual void UnidentifiedVirtual0BC();
    virtual void UnidentifiedVirtual0BD();
    virtual void UnidentifiedVirtual0BE();
    virtual void UnidentifiedVirtual0BF();
    virtual bool IsDead(bool checkEssential) const; // src: PC_PDB_2019 0x14040f520

private:
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
    uint64_t unidentified038;
    uint64_t unidentified040;
    uint64_t unidentified048;
    uint64_t unidentified050;
    uint64_t unidentified058;
    uint64_t unidentified060;
    uint64_t unidentified068;
    uint64_t unidentified070;
    uint64_t unidentified078;
    uint64_t unidentified080;
    uint64_t unidentified088;
    uint64_t unidentified090;
    uint64_t unidentified098;
    uint64_t unidentified0A0;
    uint64_t unidentified0A8;
    uint64_t unidentified0B0;
    uint64_t unidentified0B8;
    uint64_t unidentified0C0;
    uint64_t unidentified0C8;
    uint64_t unidentified0D0;
    uint64_t unidentified0D8;
    uint64_t unidentified0E0;
    uint64_t unidentified0E8;
    uint64_t unidentified0F0;
    uint64_t unidentified0F8;
    uint64_t unidentified100;
    uint64_t unidentified108;
};

// src: PC_PDB_2019 (Actor base class).
class MagicTarget {
protected:
    virtual ~MagicTarget();

    uint64_t unidentified008;
    uint64_t unidentified010;
};

// src: reasoned names for the movement states.
enum ActorLifeState {
    kAlive = 0,
    kBleedout = 7
};

enum KnockState {
    kKnockedDown = 3,
    kGettingUp = 6
};

enum SitSleepState {
    kNormal = 0
};

// src: PC_PDB_2019 (Actor base class and DoGetSitSleepState override).
class ActorState {
public:
    virtual void UnidentifiedVirtual000();
    virtual void UnidentifiedVirtual001();
    virtual void UnidentifiedVirtual002();
    virtual void UnidentifiedVirtual003();
    virtual void UnidentifiedVirtual004();
    virtual void UnidentifiedVirtual005();
    virtual void UnidentifiedVirtual006();
    virtual void UnidentifiedVirtual007();
    virtual void UnidentifiedVirtual008();
    virtual void UnidentifiedVirtual009();
    virtual void UnidentifiedVirtual00A();
    virtual void UnidentifiedVirtual00B();
    virtual void UnidentifiedVirtual00C();
    virtual void UnidentifiedVirtual00D();
    virtual void UnidentifiedVirtual00E();
    virtual void UnidentifiedVirtual00F();
    virtual void UnidentifiedVirtual010();
    virtual void UnidentifiedVirtual011();
    virtual void UnidentifiedVirtual012();
    virtual void UnidentifiedVirtual013();
    virtual void UnidentifiedVirtual014();
    virtual void UnidentifiedVirtual015();
    virtual void UnidentifiedVirtual016();
    virtual void UnidentifiedVirtual017();
    virtual void UnidentifiedVirtual018();
    virtual void UnidentifiedVirtual019();
    virtual void UnidentifiedVirtual01A();
    virtual void UnidentifiedVirtual01B();
    virtual void UnidentifiedVirtual01C();
    virtual void UnidentifiedVirtual01D();
    virtual void UnidentifiedVirtual01E();
    virtual void UnidentifiedVirtual01F();
    virtual void UnidentifiedVirtual020();
    virtual void UnidentifiedVirtual021();
    virtual void UnidentifiedVirtual022();
    virtual void UnidentifiedVirtual023();
    virtual SitSleepState DoGetSitSleepState() const;

protected:
    unsigned int movementFlags : 17;
    unsigned int knockState : 4;
    unsigned int lifeState : 4;
    unsigned int otherMovementFlags : 7;
    unsigned int secondaryMovementFlags;
};

// src: PC_PDB_2019 (Actor base classes).
template <class Event>
class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};

class IPostAnimationChannelUpdateFunctor {
protected:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

template <class Event>
class BSTEventSource {
    uint64_t unidentified000;
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
    uint64_t unidentified038;
    uint64_t unidentified040;
    uint64_t unidentified048;
    uint64_t unidentified050;
};

class ActorMagicCaster;
class CastPowerItem;
class BGSDialogueBranch;

// src: PC_PDB_2019 (Actor::AVStorage type and extent).
class ActorValueStorage {
    uint64_t unidentified000;
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
};

// src: PC_PDB_2019 (Actor layout); the race flags are named for their use here.
class TESRace {
    uint64_t unidentified000;
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
    uint64_t unidentified038;
    uint64_t unidentified040;
    uint64_t unidentified048;
    uint64_t unidentified050;
    uint64_t unidentified058;
    uint64_t unidentified060;
    uint64_t unidentified068;
    uint64_t unidentified070;
    uint64_t unidentified078;
    uint64_t unidentified080;
    uint64_t unidentified088;
    uint64_t unidentified090;
    uint64_t unidentified098;
    uint64_t unidentified0A0;
    uint64_t unidentified0A8;
    uint64_t unidentified0B0;
    uint64_t unidentified0B8;
    uint64_t unidentified0C0;
    uint64_t unidentified0C8;
    uint64_t unidentified0D0;
    uint64_t unidentified0D8;
    uint64_t unidentified0E0;
    uint64_t unidentified0E8;
    uint64_t unidentified0F0;
    uint64_t unidentified0F8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    uint64_t unidentified110;
    uint64_t unidentified118;
    uint64_t unidentified120;
    uint64_t unidentified128;
    uint64_t unidentified130;
    uint64_t unidentified138;
    uint64_t unidentified140;
    uint64_t unidentified148;
    uint64_t unidentified150;
    uint64_t unidentified158;
    uint64_t unidentified160;
    uint64_t unidentified168;
    uint64_t unidentified170;
    uint64_t unidentified178;
    uint64_t unidentified180;
    uint64_t unidentified188;
    uint64_t unidentified190;
    uint64_t unidentified198;
public:
    unsigned int raceFlags;

    bool IsImmobile() const { return (raceFlags >> 9) & 1; }

private:
    uint32_t unidentified1A4;
    uint64_t unidentified1A8;
    uint64_t unidentified1B0;
    uint64_t unidentified1B8;
    uint64_t unidentified1C0;
    uint64_t unidentified1C8;
    uint64_t unidentified1D0;
public:
    unsigned int extendedRaceFlags;

    bool AllowsBleedoutMovement() const { return (extendedRaceFlags >> 10) & 1; }
};

// src: PC_PDB_2019 (Actor base classes and fields through pRace).
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent> {
public:
    bool IsOnMount() const; // src: PC_PDB_2019 0x140024370
    bool IsOnFlyingMount() const; // src: PC_PDB_2019 0x140db4f80
    bool IsMobile() const;

private:
    bool IsImmobilized() const { return (m_uFlags >> 31) & 1; }

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    uint32_t eCriticalStage;
    uint32_t hDialogueItemTarget;
    uint32_t hCurrentCombatTarget;
    uint32_t hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    float fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    SpellItem** addedSpellsData;
    unsigned int addedSpellsCapacity;
    unsigned int addedSpellsCount;
    SpellItem* addedSpellsLocal;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140d89ba0
bool Actor::IsMobile() const {
    if (IsImmobilized())
        return false;
    if (IsDead(false))
        return false;

    const TESRace* race = pRace;
    const bool raceIsImmobile = race ? race->IsImmobile() : false;
    if (raceIsImmobile || !(lifeState == kAlive || lifeState == kBleedout) ||
        (lifeState == kBleedout && !race->AllowsBleedoutMovement()))
        return false;

    const unsigned int currentKnockState = knockState;
    if (currentKnockState == kGettingUp || currentKnockState == kKnockedDown)
        return false;

    if (DoGetSitSleepState() != kNormal && (!IsOnMount() || IsOnFlyingMount()))
        return false;

    return true;
}
}   // namespace f4m_140d89ba0

// @f4 0x140d89c60
namespace f4m_140d89c60 {
// src: PC_PDB_2019 0x140d89c60
// An actor can move when it is mobile, unless it is standing on a moving object (the player always can).

class Actor
{
public:
    bool CanMove() const;
    bool IsMobile() const;
    bool IsOnMovingObject(bool abCheckParent) const;
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* DAT_1459d6fd0;   // PlayerCharacter singleton

bool Actor::CanMove() const
{
    bool bCanMove = true;
    if (!IsMobile())
        bCanMove = false;
    else if (this != DAT_1459d6fd0 && IsOnMovingObject(true))
        bCanMove = false;
    return bCanMove;
}
}   // namespace f4m_140d89c60

// @f4 0x140d89cd0
namespace f4m_140d89cd0 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess, kMiddleHighProcess, kMiddleLowProcess, kLowProcess };

class AIProcess
{
public:
    ObjectRefHandle GetPathLookAtTarget() const;
    PROCESS_TYPE ProcessType() const { return static_cast<PROCESS_TYPE>(FieldAt<uint8_t>(this, 0xdf)); }
};

class Actor
{
public:
    bool IsMobile() const;
    unsigned FlyState() const { return (FieldAt<uint32_t>(this, 0x130) >> 14) & 7; }
    PROCESS_TYPE GetCurrentProcessType() const
    {
        const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
        return process ? process->ProcessType() : kInvalidProcess;
    }
    bool CanRotate();
};

// src: PC_PDB_2019 0x140d89cd0
bool Actor::CanRotate()
{
    if (IsMobile()) {
        const unsigned fly = FlyState();
        if (fly == 0 || fly == 3) {
            const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
            if (GetCurrentProcessType() != kHighProcess || process->GetPathLookAtTarget().value == 0)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140d89cd0

// @f4 0x140d89d40
namespace f4m_140d89d40 {
// Whether the actor is dead by its life state: dying (1), dead (2) or recycled (5); unless only states that are
// not essential count, an essential down actor (7) too.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (MagicTarget)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    unsigned char unknown008[0x10];
};

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17 (ACTOR_LIFE_STATE)
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

// src: RTTI (Actor; TESObjectREFR, MagicTarget at +110, ActorState at +128 after CommonLibF4 Actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsDead(bool notEssential) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot C0; vtable from the f4decomp symbol map)
};

bool Actor::IsDead(bool notEssential) const
{
    uint32_t state = lifeState;
    if (notEssential)
    {
        switch (state)
        {
        case 1:
        case 2:
        case 5:
            return true;
        }
    }
    else
    {
        switch (state)
        {
        case 1:
        case 2:
        case 5:
        case 7:
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140d89d40

// @f4 0x140d89d90
namespace f4m_140d89d90 {
struct TargetStruct
{
    uint8_t unk00[0x130];
    uint32_t unk130;
};

extern "C" bool FUN_140d89d90(TargetStruct* self)
{
    uint32_t val = self->unk130;
    uint32_t extracted = (val >> 0x15) & 0xF;

    if (extracted != 0 && extracted != 7)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140d89d90

// @f4 0x140d89db0
namespace f4m_140d89db0 {
class Form_140d89db0
{
public:
    bool FUN_140d89db0();

    char pad[0x130];
    uint32_t flags;
};

bool Form_140d89db0::FUN_140d89db0()
{
    return (flags & 0x1e00000) == 0xe00000;
}
}   // namespace f4m_140d89db0

// @f4 0x140d89dd0
namespace f4m_140d89dd0 {
// The race form; only its flag word at +0x1A0 is read here.
class TESRace {
public:
    bool GetFlag9() const { return ((uiRaceFlags >> 9) & 1) != 0; }
    bool GetFlag22() const { return ((uiRaceFlags >> 22) & 1) != 0; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    uint32_t uiRaceFlags;
};

// uiNumLegsToConsiderFullyCrippledSC (2 in the executable).
extern unsigned int DAT_1437925c4;

class Actor {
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
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsDead(bool abNotEssential) const;

    bool CanKnockDown(bool abAllowDeadActors);
    unsigned char GetMobilityCrippled() const;

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    uint32_t uiActorStateFlags1;  // ActorState (+0x128) first flag word
    uint32_t uiActorStateFlags2;  // ActorState second flag word
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140d89dd0
bool Actor::CanKnockDown(bool abAllowDeadActors) {
    return (abAllowDeadActors || !IsDead(false) || (uiActorStateFlags2 & 0xC0000) == 0x80000) &&
           !(pRace ? pRace->GetFlag9() : false) && (uiActorStateFlags1 & 0x1E0000) != 0xC0000 && !pRace->GetFlag22() &&
           GetMobilityCrippled() != DAT_1437925c4;
}
}   // namespace f4m_140d89dd0

// @f4 0x140d89e60
namespace f4m_140d89e60 {
class IAnimationGraphManagerHolder
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual bool GetGraphVariableImplBool(uint32_t aeVar, bool& abValue) const;
};

struct ActorBasePad
{
    virtual ~ActorBasePad();
    uint64_t pad[8]; // +0x08..+0x48
};

class Actor : public ActorBasePad, public IAnimationGraphManagerHolder
{
public:
    bool IsAnimationDriven() const;
};

// src: PC_PDB_2019 0x140d89e60
bool Actor::IsAnimationDriven() const
{
    bool bResult = false;
    bool bgraphVariableValue = false;
    if (GetGraphVariableImplBool(1, bgraphVariableValue) && bgraphVariableValue)
    {
        bResult = true;
    }
    else if (GetGraphVariableImplBool(0, bgraphVariableValue) && bgraphVariableValue)
    {
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140d89e60

// @f4 0x140d89f00
namespace f4m_140d89f00 {
// True when the actor's movement controller hands out an object for the key global and that object's slot 4
// answers false.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; type names other than RTTI's are our own words, virtual slots
// are named by their offsets.
struct ControllerKey;
extern const ControllerKey DAT_1465946b8;   // the key the object is looked up by

struct ControllerPart
{
    virtual ~ControllerPart();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020();
};

// src: RTTI
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void unknown008();
    virtual void unknown010();
    virtual ControllerPart* unknown018(const ControllerKey& key);
};

// src: RTTI (Actor); movementController after CommonLibF4 Actor.h (a BSTSmartPointer there)
class Actor
{
public:
    bool FUN_140d89f00() const;

    uint8_t unknown000[0x318];
    MovementControllerNPC* movementController;   // 318
};

bool Actor::FUN_140d89f00() const
{
    if (movementController) {
        ControllerPart* part = movementController->unknown018(DAT_1465946b8);
        if (part && !part->unknown020()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140d89f00
