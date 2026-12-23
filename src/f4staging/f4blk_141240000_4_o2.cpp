// src/f4staging/f4blk_141240000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1412441e0
namespace f4m_1412441e0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_1412441e0 {
    uint8_t unk00[0x60];
    float f60;
    float f64;
    float f68;
    float f6c;
    uint8_t unk70[0x10];
    uint8_t b80;
    uint8_t b81;
    uint8_t b82;
};

struct Dst_1412441e0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1412441e0(Src_1412441e0* src, Dst_1412441e0* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f60;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f64;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f68;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f6c;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint8_t b0 = src->b80;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *(dst->data + dst->size) = b0;
    dst->size = idx;

    uint8_t b1 = src->b81;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *(dst->data + dst->size) = b1;
    dst->size = idx;

    uint8_t b2 = src->b82;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *(dst->data + dst->size) = b2;
    dst->size = idx;
}
}   // namespace f4m_1412441e0

// @f4 0x141244330
namespace f4m_141244330 {
class FirstPersonStateLoadBuffer;
void FUN_140d06e20(FirstPersonStateLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes

// src: RTTI (.?AVFirstPersonState@@, a camera state); fields from this function
struct FirstPersonStateLoadView {
    uint8_t unk00[0x60];
    uint32_t unk60;    // 60
    uint32_t unk64;    // 64
    uint32_t unk68;    // 68
    uint32_t unk6C;    // 6C
    uint8_t unk70[0x10];
    uint8_t unk80;     // 80
    uint8_t unk81;     // 81
    uint8_t unk82;     // 82
};

// src: RTTI (slot 15 of FirstPersonState's vtable); the function's name is not known. Reads the 4-byte fields at
// +0x60 to +0x6C and the bytes at +0x80, +0x81 and +0x82.
void FUN_141244330(FirstPersonStateLoadView* state, FirstPersonStateLoadBuffer* buffer)
{
    FUN_140d06e20(buffer, &state->unk60, 4, 4);
    FUN_140d06e20(buffer, &state->unk64, 4, 4);
    FUN_140d06e20(buffer, &state->unk68, 4, 4);
    FUN_140d06e20(buffer, &state->unk6C, 4, 4);
    FUN_140d06e20(buffer, &state->unk80, 1, 1);
    FUN_140d06e20(buffer, &state->unk81, 1, 1);
    FUN_140d06e20(buffer, &state->unk82, 1, 1);
}
}   // namespace f4m_141244330

// @f4 0x1412443f0
namespace f4m_1412443f0 {
// FirstPersonState::Revert: puts the first-person camera's state back to its defaults (scales to 1, offsets to zero,
// the last position to "none yet" (FLT_MAX), the flags cleared, one flag set).
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the Revert slot of FirstPersonState's
// vtable)

struct BGSLoadFormBuffer;  // src: RTTI

// A point or direction in world space.  src: modding community
struct NiPoint3 {
    NiPoint3& operator-=(const NiPoint3& a_other)
    {
        x -= a_other.x;
        y -= a_other.y;
        z -= a_other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

// Copies a point component by component.
inline void CopyPoint_1412443f0(NiPoint3& a_to, const NiPoint3& a_from)
{
    a_to.x = a_from.x;
    a_to.y = a_from.y;
    a_to.z = a_from.z;
}

// A scene graph object; only its world position is used here.  src: modding community (NiAVObject's world transform)
struct NiAVObject_141243ba0;

// The first-person camera state (the fields its GetTranslation and Revert use).  src: RTTI
class FirstPersonState {
public:
    void FUN_141244460(NiPoint3& a_offset) const;  // the camera's current offset
    void GetTranslation(NiPoint3& a_translation) const;
    void Revert(BGSLoadFormBuffer* a_buffer);

    uint64_t              unk00;         // 00
    uint64_t              unk08;         // 08
    uint64_t              unk10;         // 10
    uint64_t              unk18;         // 18
    uint64_t              unk20;         // 20
    NiPoint3              lastPosition;  // 28
    NiPoint3              offset;        // 34
    uint64_t              unk40;         // 40
    uint64_t              unk48;         // 48
    NiAVObject_141243ba0* cameraNode;    // 50
    uint64_t              unk58;         // 58
    uint64_t              unk60;         // 60
    float                 scale68;       // 68
    float                 scale6C;       // 6C
    uint32_t              unk70;         // 70
    uint32_t              unk74;         // 74
    uint32_t              unk78;         // 78
    float                 scale7C;       // 7C
    bool                  flag80;        // 80
    bool                  flag81;        // 81
    bool                  flag82;        // 82
};

void FirstPersonState::Revert(BGSLoadFormBuffer* a_buffer)
{
    scale68 = 1.0f;
    scale6C = 1.0f;
    unk70 = 0;
    unk60 = 0;
    unk74 = 0;
    CopyPoint_1412443f0(offset, DAT_145c08da0);
    scale7C = 1.0f;
    lastPosition.x = 3.402823466e+38f;
    lastPosition.y = 3.402823466e+38f;
    lastPosition.z = 3.402823466e+38f;
    flag80 = false;
    flag81 = false;
    flag82 = true;
}
}   // namespace f4m_1412443f0

// @f4 0x141244460
namespace f4m_141244460 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A {
public:
    union {
        struct { float x, y, z; };
        float data[4];
    };
};

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiAVObject {
public:
    char object[0x70];
    NiMatrix3 worldRotate;
};

class BGSAimModel {
public:
    char form[0x2c];
    NiPoint3 geometryOffset;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class TESObjectWEAP {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char weaponData[0x80];
        BGSAimModel* aimModel;
    };

    char weaponForm[0x228];
    BGSAimModel* aimModel;
};

template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT() {
        typename T::InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    T* object;
    typename T::InstanceData* instanceData;
};

class BGSEquipIndex {
public:
    uint32_t index;
};

class Actor {
public:
    enum WeaponState : int { kDrawn = 3 };

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    WeaponState GetWeaponState() const { return static_cast<WeaponState>((actorStateFlags >> 1) & 7); }
    bool IsWeaponDrawn() const { return GetWeaponState() >= kDrawn; }

    char actor[0x134];
    uint32_t actorStateFlags;
};

class VATS {
public:
    char cameraData[0x40];
    int mode;
};

extern NiPoint3 DAT_145c08da0;
extern Actor* DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;
extern VATS* DAT_1458e2a30;
extern SettingT<GameSettingCollection> fVATS1stPersonOffset;

class FirstPersonState {
public:
    void GetGeometryOffset(NiPoint3& offset) const;

private:
    char cameraState[0x50];
    NiAVObject* cameraNode;
    char firstPersonData[0x20];
    float pitchOffsetMult;
};

// src: PC_PDB_2019 0x141244460
void FirstPersonState::GetGeometryOffset(NiPoint3& offset) const {
    offset = DAT_145c08da0;
    if (DAT_145aa4388->IsWeaponDrawn()) {
        const BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
        if (weapon.object && cameraNode) {
            const BGSAimModel* aimModel = weapon.instanceData ? weapon.instanceData->aimModel : weapon.object->aimModel;
            if (aimModel) {
                NiPoint3A rotated;
                const NiPoint3& point = aimModel->geometryOffset;
                const NiMatrix3& rotate = cameraNode->worldRotate;
                rotated.x = point.x * rotate.entry[0][0] + point.y * rotate.entry[1][0] + point.z * rotate.entry[2][0];
                rotated.y = point.x * rotate.entry[0][1] + point.y * rotate.entry[1][1] + point.z * rotate.entry[2][1];
                rotated.z = point.x * rotate.entry[0][2] + point.y * rotate.entry[1][2] + point.z * rotate.entry[2][2];
                const __m128 scaled = _mm_mul_ps(_mm_set1_ps(-pitchOffsetMult), _mm_load_ps(rotated.data));
                offset.x = scaled.m128_f32[0];
                offset.y = scaled.m128_f32[1];
                offset.z = scaled.m128_f32[2];
            }
            if (DAT_1458e2a30->mode)
                offset.z = fVATS1stPersonOffset.uValue.f + offset.z;
        }
    }
}
}   // namespace f4m_141244460

// @f4 0x1412447c0
namespace f4m_1412447c0 {
class NiAVObject;
class NiNode;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class FirstPersonState : public TESCameraState {
public:
    void Set3rdPersonSittingValues();

    NiPoint3 LastPosition;              // 0x28
    NiPoint3 LastFrameSpringVelocity;   // 0x34
    NiPoint3 DampeningOffset;           // 0x40
    NiAVObject* p1stPersonCameraObj;    // 0x50
    NiNode* p1stPersonFOVControl;       // 0x58
    float fSittingRotation;             // 0x60
    float fSittingPitch;                // 0x64
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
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
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void SetSittingRotationPitch(float afRotation, float afPitch);
};

// vtable stand-ins for the player: only the slots this function calls are named
class TESObjectREFR {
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

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    uint64_t uiUnkD0;   // 0xd0
    uint64_t uiUnkD8;   // 0xd8
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    uint64_t uiUnk100;   // 0x100
    uint64_t uiUnk108;   // 0x108
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
};

class ActorState {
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
    virtual int GetSitSleepState() const;   // slot 36 (+0x120)
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget, public ActorState {
public:
};

extern PlayerCharacter* DAT_145aa4388;   // PlayerCharacter singleton
extern PlayerCamera* DAT_1458ceb28;      // PlayerCamera singleton

// src: PC_PDB_2019 0x1412447c0
void FirstPersonState::Set3rdPersonSittingValues()
{
    if (DAT_145aa4388->GetSitSleepState() == 3) {
        PlayerCamera* pCamera = DAT_1458ceb28;
        if (pCamera->IsInThirdPerson()) {
            const float fRotation = DAT_145aa4388->GetHeading() + fSittingRotation;
            pCamera->SetSittingRotationPitch(fRotation, fSittingPitch);
        }
    }
    fSittingRotation = 0.0f;
    fSittingPitch = 0.0f;
}
}   // namespace f4m_1412447c0

// @f4 0x141244c10
namespace f4m_141244c10 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141244c10(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141244c10

// @f4 0x141244c40
namespace f4m_141244c40 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141244c40(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141244c40

// @f4 0x141244c70
namespace f4m_141244c70 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141244c70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244c70

// @f4 0x141244cf0
namespace f4m_141244cf0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141244cf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244cf0

// @f4 0x141244d70
namespace f4m_141244d70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141244d70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244d70

// @f4 0x141244df0
namespace f4m_141244df0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141244df0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244df0

// @f4 0x141244e70
namespace f4m_141244e70 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141244e70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141244e70

// @f4 0x141244f00
namespace f4m_141244f00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141244f00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141244f00

// @f4 0x141244f20
namespace f4m_141244f20 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141244f20(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141244f20

// @f4 0x141244f70
namespace f4m_141244f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141244f70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141244f70

// @f4 0x141244fc0
namespace f4m_141244fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141244fc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141244fc0
