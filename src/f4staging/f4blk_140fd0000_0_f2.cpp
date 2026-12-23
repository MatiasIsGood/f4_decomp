// src/f4staging/f4blk_140fd0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x140fd0a80
namespace f4m_140fd0a80 {
// The base limit.  src: reasoned name
extern "C" float DAT_145ad6f00;

// The scale applied to the limit.  src: reasoned name
extern "C" float DAT_142d46024;

// Applies the clamped value.  src: reasoned name
extern "C" float FUN_14040be70(void* aSelf, float aValue);

// Clamps the value to the symmetric limit.
// src: reasoned name
float FUN_140fd0a80(void* self, float a1)
{
    float limit = DAT_142d46024 * DAT_145ad6f00;
    if (a1 < -limit)
        return FUN_14040be70(self, -limit);

    if (a1 > limit)
        return FUN_14040be70(self, limit);

    return FUN_14040be70(self, a1);
}
}   // namespace f4m_140fd0a80

// @f4 0x140fd0ac0
namespace f4m_140fd0ac0 {
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class bhkNPCollisionObject;

extern const float DAT_145ad6f00;   // DEG_1 (degrees to radians, this unit's copy)

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class NiMatrix3
{
public:
    NiPoint3A entry[3];   // three aligned matrix rows
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESFileContainer
{
public:
    uint64_t uiUnknown0;   // meaning unknown
};

class TESForm
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual ~TESForm();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;      // +08
    unsigned int iFormFlags;           // +10
    unsigned int iFormID;              // +14
    unsigned short sInGameFormFlags;   // +18
    unsigned char cFormType;           // +1A
};

class OBJ_REFR
{
public:
    NiPoint3A Angle;                      // +00
    NiPoint3A Location;                   // +10
    TESBoundObject* pObjectReference;     // +20
};

class TESObjectREFR : public TESForm
{
public:
    void SetAngleOnReferenceX(float afAngle);

    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();

    uint64_t uiUnknown20;    // meaning unknown (other bases)
    uint64_t uiUnknown28;    // meaning unknown (other bases)
    uint64_t uiUnknown30;    // meaning unknown (other bases)
    uint64_t uiUnknown38;    // meaning unknown (other bases)
    uint64_t uiUnknown40;    // meaning unknown (other bases)
    uint64_t uiUnknown48;    // meaning unknown (other bases)
    uint64_t uiUnknown50;    // meaning unknown (other bases)
    uint64_t uiUnknown58;    // meaning unknown (other bases)
    uint64_t uiUnknown60;    // meaning unknown (other bases)
    uint64_t uiUnknown68;    // meaning unknown (other bases)
    uint64_t uiUnknown70;    // meaning unknown (other bases)
    uint64_t uiUnknown78;    // meaning unknown (other bases)
    uint64_t uiUnknown80;    // meaning unknown (other bases)
    uint64_t uiUnknown88;    // meaning unknown (other bases)
    uint64_t uiUnknown90;    // meaning unknown (other bases)
    uint64_t uiUnknown98;    // meaning unknown (other bases)
    uint64_t uiUnknownA0;    // meaning unknown (other bases)
    uint64_t uiUnknownA8;    // meaning unknown (other bases)
    uint64_t uiUnknownB0;    // meaning unknown (other bases)
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Projectile : public TESObjectREFR
{
public:
    class ImpactData;

    bool ApplyGravity(const NiPoint3& arMovementVector, float afTimeDelta);

    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual float GetGravity();   // name is a guess: returns the projectile form's gravity (1 when a form flag is set)

    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;   // +110
    NiTransform kFollowOffset;                              // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject;      // +170
    NiPointer<TESObjectREFR> spDroppedRefr;                 // +178
    NiPoint3 MovementDirection;                             // +180
    NiPoint3 Velocity;                                      // +18C
};

// Arc cosine clamped to [-1, 1].
inline float NiACos(float fValue)
{
    if (fValue > -1.0f)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
}

// src: PC_PDB_2019 0x140fd0ac0
bool Projectile::ApplyGravity(const NiPoint3& arMovementVector, float afTimeDelta)
{
    float fGravity = GetGravity();
    if (fGravity != 0.0f)
    {
        float fDrop = afTimeDelta * 686.37866f * fGravity;   // the game's gravity constant for this unit
        float fX = arMovementVector.x;
        float fY = arMovementVector.y;
        float fZ = arMovementVector.z;
        Velocity.z -= fDrop;
        float fOldLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
        float fNewZ = fZ - fDrop;
        float fNewLength = sqrtf(fX * fX + fY * fY + fNewZ * fNewZ);
        float fCos = (fDrop * fDrop - fOldLength * fOldLength - fNewLength * fNewLength) / (-2.0f * fOldLength * fNewLength);
        float fAngle = NiACos(fCos) + data.Angle.x;

        float fLimit = DAT_145ad6f00 * 89.0f;
        if (fAngle < -fLimit)
            SetAngleOnReferenceX(-fLimit);
        else
            SetAngleOnReferenceX(fAngle > fLimit ? fLimit : fAngle);
        return true;
    }
    return false;
}
}   // namespace f4m_140fd0ac0
