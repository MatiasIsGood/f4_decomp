// src/f4staging/f4blk_141250000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141251cc0
namespace f4m_141251cc0 {
// src: REASONED copies the observed fields in order.
void CopyDword28To0And2CTo4And30To8And34ToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[10];
    dest[1] = src[11];
    dest[2] = src[12];
    dest[3] = src[13];
}
}   // namespace f4m_141251cc0

// @f4 0x141251ce0
namespace f4m_141251ce0 {
// src: REASONED copies the observed fields in order.
void CopyDword48To0And4CTo4And50To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[18];
    dest[1] = src[19];
    dest[2] = src[20];
}
}   // namespace f4m_141251ce0

// @f4 0x141251d00
namespace f4m_141251d00 {
struct Owner_141251d00
{
    uint8_t unk000[0xd0];
    void* unkD0;
    void* unkD8;
};

struct VTableObj_141251d00
{
    virtual void* unk00() = 0;
    virtual void* unk08() = 0;
    virtual void* unk10() = 0;
    virtual void* unk18() = 0;
    virtual void* unk20() = 0;
};

extern void* DAT_145aa4388;
extern uint8_t DAT_1458d4ff8;

void* FUN_140ca5b30(void* allocator, void* arg, uint32_t* local, uint32_t zero);
VTableObj_141251d00* FUN_141c93980(void* arg, void* data, bool flag1, bool flag2);

void FUN_141251d00(Owner_141251d00* owner, void* arg)
{
    uint32_t local = 0x15;
    void* created = FUN_140ca5b30(DAT_145aa4388, arg, &local, 0);
    owner->unkD0 = created;

    bool enabled = true;
    VTableObj_141251d00* found = FUN_141c93980(arg, &DAT_1458d4ff8, enabled, enabled);
    if (found != 0)
        owner->unkD8 = found->unk20();
    else
        owner->unkD8 = 0;
}
}   // namespace f4m_141251d00

// @f4 0x141251d90
namespace f4m_141251d90 {
extern float DAT_143805130;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141251d90(char* arg0, uint8_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x60));
    *reinterpret_cast<uint32_t*>((arg0 + 0x6C)) = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x64));
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x68));
    *reinterpret_cast<uint32_t*>((arg0 + 0x74)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg0 + 0xFC));
    *reinterpret_cast<uint32_t*>((arg0 + 0xE8)) = value4;
    float value5 = DAT_143805130;
    *reinterpret_cast<float*>((arg0 + 0xEC)) = value5;
    if (arg1 == 0) {
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0xEC));
        *reinterpret_cast<uint32_t*>((arg0 + 0xE8)) = value6;
    }
}
}   // namespace f4m_141251d90

// @f4 0x141251de0
namespace f4m_141251de0 {
class BGSEquipIndex { public: uint32_t index; };
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long refCount; };
class TESObjectWEAP { public: uint8_t pad00[0x2cf]; uint8_t animType; };

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData* p = instanceData;
        if (p && _InterlockedDecrement(&p->refCount) == 0) delete p;
    }
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern BGSEquipIndex DAT_1458e2998;
extern Actor* DAT_145aa4388;
extern Setting DAT_143805200;
extern Setting DAT_143805218;
extern Setting DAT_143805230;
extern Setting DAT_143805248;
extern Setting DAT_143805260;
extern Setting DAT_143805278;
extern Setting DAT_143805290;
extern Setting DAT_1438052a8;struct NiPoint3 {
    float x; float y; float z;
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
class ThirdPersonState {
public:
    virtual void ProcessWeaponDrawnChange(bool abDrawn);
    uint8_t pad08[0x58];
    NiPoint3 TargetShoulderOffset;
};
// src: PC_PDB_2019 0x141251de0
void ThirdPersonState::ProcessWeaponDrawnChange(bool abDrawn) {
    if (abDrawn) {
        BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
        TESObjectWEAP* weap = weapon.object;
        if (weap && weap->animType >= 7 && weap->animType <= 9) {
            TargetShoulderOffset = NiPoint3(DAT_143805230.uValue.f, DAT_143805260.uValue.f, DAT_143805248.uValue.f);
        } else {
            TargetShoulderOffset = NiPoint3(DAT_143805278.uValue.f, DAT_1438052a8.uValue.f, DAT_143805290.uValue.f);
        }
    } else {
        TargetShoulderOffset = NiPoint3(DAT_143805200.uValue.f, 0.0f, DAT_143805218.uValue.f);
    }
}
}   // namespace f4m_141251de0

// @f4 0x141251eb0
namespace f4m_141251eb0 {
struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
    void FUN_1401a27b0(struct NiMatrix3& rotation) const;
};

struct NiMatrix3
{
    float entry[3][4];
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class RotationController
{
public:
    virtual ~RotationController();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void GetRotation(NiQuaternion& rotation);

    void FUN_141251eb0();
    void FUN_141252c90(const NiMatrix3& rotation, bool immediate);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiPoint3 angularVelocity;
};

void RotationController::FUN_141251eb0()
{
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 matrix;
    rotation.FUN_1401a27b0(matrix);
    angularVelocity.x = DAT_145c08da0;
    angularVelocity.y = DAT_145c08da4;
    angularVelocity.z = DAT_145c08da8;
    FUN_141252c90(matrix, false);
}
}   // namespace f4m_141251eb0

// @f4 0x141251f20
namespace f4m_141251f20 {
// src: PC_PDB_2019 0x141251f20 (ThirdPersonState::GetShoulderOffset, Game/AI/Camera/ThirdPersonState.cpp)
// Rotates the current shoulder offset by the camera rotation; abIgnoreY drops the forward component first.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& rkPt) { x = rkPt.x; y = rkPt.y; z = rkPt.z; return *this; }

    float x;
    float y;
    float z;
};

// src: modding community (NiMatrix3, rows padded to four floats in Fallout 4)
class NiMatrix3
{
public:
    float entry[3][4];
};

// v * M: the offset is transformed by the transposed rotation
inline NiPoint3 operator*(const NiPoint3& rkPt, const NiMatrix3& rkMat)
{
    return NiPoint3(rkPt.x * rkMat.entry[0][0] + rkPt.y * rkMat.entry[1][0] + rkPt.z * rkMat.entry[2][0],
                    rkPt.x * rkMat.entry[0][1] + rkPt.y * rkMat.entry[1][1] + rkPt.z * rkMat.entry[2][1],
                    rkPt.x * rkMat.entry[0][2] + rkPt.y * rkMat.entry[1][2] + rkPt.z * rkMat.entry[2][2]);
}

// src: modding community (NiQuaternion)
class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& rkRot) const;

    float w;
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (TESCameraState; slot 12 reads the camera rotation)
class TESCameraState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetRotation(NiQuaternion& arRotation);

    char stateData[0x20];   // 08
};

class ThirdPersonState : public TESCameraState
{
public:
    void GetShoulderOffset(NiPoint3& arOffset, bool abIgnoreY);

    NiQuaternion Rotation;                 // 28
    NiQuaternion AnimationRotation;        // 38
    NiPoint3 Translation;                  // 48
    NiPoint3 PreCollisionTranslation;      // 54
    NiPoint3 TargetShoulderOffset;         // 60
    NiPoint3 CurrentShoulderOffset;        // 6C
};

void ThirdPersonState::GetShoulderOffset(NiPoint3& arOffset, bool abIgnoreY)
{
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 rotMatrix;
    rotation.ToRotation(rotMatrix);
    if (abIgnoreY)
        arOffset = NiPoint3(CurrentShoulderOffset.x, 0.0f, CurrentShoulderOffset.z) * rotMatrix;
    else
        arOffset = CurrentShoulderOffset * rotMatrix;
}
}   // namespace f4m_141251f20
