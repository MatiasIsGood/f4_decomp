// src/f4staging/f4blk_141dc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141dc50c0
namespace f4m_141dc50c0 {
// src: PC_PDB_2019 0x141dc50c0 (symbol map: bhkCharProxyController::SyncProxy(), hknpBSCharacterProxy::setWorld and
//      syncBody; vtable slot 0x208 of the bhkCharacterController base is GetBodyIdImpl, which returns an hknpBodyId)

class hknpBSWorld;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
};

class hknpBSCharacterProxy
{
public:
    void setWorld(hknpBSWorld* world);
    void syncBody();

    uint8_t pad00[0x30];
    hknpBodyId m_bodyId;   // 30
};

class bhkCharacterController;
hknpBSWorld* FUN_141d7f880(bhkCharacterController* controller);

class bhkCharacterController
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual hknpBodyId GetBodyIdImpl() const = 0;

    hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
};

class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener() {}
    uint32_t m_memSizeAndRefCount;
};

// src: RTTI
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    void SyncProxy();

    uint8_t pad10[0x480 - 0x18];
    hknpBSCharacterProxy* m_proxy;   // 480
};

void bhkCharProxyController::SyncProxy()
{
    hknpBSCharacterProxy* proxy = m_proxy;
    proxy->setWorld(FUN_141d7f880(this));
    m_proxy->m_bodyId = GetBodyId();
    m_proxy->syncBody();
}
}   // namespace f4m_141dc50c0

// @f4 0x141dc5460
namespace f4m_141dc5460 {
struct IndexedSource_141dc5460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
    uint32_t sourceKey;
};

uint32_t* FUN_141d83d10(void* source, uint32_t* outValue, uint32_t key);

uint32_t* FUN_141dc5460(IndexedSource_141dc5460* self, uint32_t* result)
{
    uint32_t localValue;
    uint32_t* found;

    if (self->source != 0)
    {
        found = FUN_141d83d10(self->source, &localValue, self->sourceKey);
    }
    else
    {
        localValue = 0x7fffffff;
        found = &localValue;
    }

    *result = *found;
    return result;
}
}   // namespace f4m_141dc5460

// @f4 0x141dc54b0
namespace f4m_141dc54b0 {
void FUN_141d7f660();

void FUN_141dc54b0(void)
{
    FUN_141d7f660();
    return;
}
}   // namespace f4m_141dc54b0

// @f4 0x141dc54c0
namespace f4m_141dc54c0 {
struct Object;
struct Type1_470;

struct Object
{
	char pad00[0x470];
	Type1_470* p470;
};

struct Type1_470
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void FUN_141a6e0d0(Type1_470*);

unsigned char FUN_141dc54c0(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_470* v0 = apThis->p470;
	if (v0)
	{
	unsigned char v1 = auiArg1 != v0->u20;
	if ((v1))
	{
	FUN_141a6e0d0(v0);
	}
	return (unsigned char)v1;
	}
	return 0;
}
}   // namespace f4m_141dc54c0

// @f4 0x141dc5500
namespace f4m_141dc5500 {
uint64_t FUN_14082c130();
typedef uint64_t (*MemberCallback141dc5500_27)(uint64_t);
uint64_t FUN_141e1d0c0(uint64_t);
typedef uint64_t (*MemberCallback141dc5500_5d)(uint64_t, uint64_t);
uint64_t FUN_141dc8c90(uint64_t);
typedef uint64_t (*MemberCallback141dc5500_49)(uint64_t);

uint64_t FUN_141dc5500(uint64_t arg1, uint64_t arg2)
{
    FUN_14082c130();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
    const uint64_t callResult391 = (*reinterpret_cast<const MemberCallback141dc5500_27*>(value261 + 0x200))(arg1);
    if (callResult391 == arg2) {
        return callResult391;
    } else {
        if (!(callResult391 == 0)) {
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
            FUN_141dc8c90(value551);
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
            (*reinterpret_cast<const MemberCallback141dc5500_49*>(value671 + 0x178))(arg1);
        }
        if (!(arg2 == 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1);
            (*reinterpret_cast<const MemberCallback141dc5500_5d*>(value841 + 0x170))(arg1, arg2);
        }
        *reinterpret_cast<uint32_t*>(value291 + 0x18) = 0;
        const uint64_t callResult1131 = FUN_141e1d0c0(arg1 + 0x460);
        return callResult1131;
    }
}
}   // namespace f4m_141dc5500

// @f4 0x141dc5590
namespace f4m_141dc5590 {
typedef uint64_t (*MemberCallback141dc5590_11)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback141dc5590_27)(uint64_t);
uint64_t FUN_141d80ff0(uint64_t, uint32_t);

uint64_t FUN_141dc5590(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    (*reinterpret_cast<const MemberCallback141dc5590_11*>(value61 + 0x208))(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value231 = outputValue1;
    if (!(value231 == 0x7fffffff)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult391 = (*reinterpret_cast<const MemberCallback141dc5590_27*>(value331 + 0x210))(arg1);
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x6c);
        if (!((value451 + 1) != 0)) {
            const uint64_t callResult551 = FUN_141d80ff0(arg1, (value451 + 1));
            if (!(static_cast<uint8_t>(callResult551) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x38);
                if (!(value711 == 0)) {
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                    return value801;
                } else {
                    return static_cast<uint64_t>(0);
                }
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x38);
            if (!(value711 == 0)) {
                const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                return value801;
            } else {
                return static_cast<uint64_t>(0);
            }
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_141dc5590

// @f4 0x141dc5600
namespace f4m_141dc5600 {
extern float DAT_142c67568;

float FUN_141dc5600()
{
    return DAT_142c67568;
}
}   // namespace f4m_141dc5600

// @f4 0x141dc5610
namespace f4m_141dc5610 {
struct Obj {
    char m_pad_0x0[0x470];
    char* m_value;
};

float FUN_141dc5610(Obj* self) { return *(float*)(self->m_value + 0xe0); }
}   // namespace f4m_141dc5610

// @f4 0x141dc5630
namespace f4m_141dc5630 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMatrix3f
{
public:
    uint8_t unknown000[0x40];
};

class hkVector4f
{
public:
    __m128 quad;
    void setRotatedDir(const hkMatrix3f& matrix, const hkVector4f& direction);
};

class RotationState
{
public:
    uint8_t unknown000[0x40];
    hkMatrix3f rotation;
};

class bhkCharacterProxy
{
public:
    uint8_t unknown000[0x10];
    void SetPosition(const hkVector4f& position);
};

class bhkCharProxyController
{
public:
    uint8_t unknown000[0x1a0];
    hkVector4f centerOffset;
    uint8_t unknown1b0[0x2b0];
    bhkCharacterProxy Proxy;
    RotationState* state;
};

extern hkVector4f DAT_143828470;

void FUN_141dc5630(bhkCharProxyController* object, const hkVector4f& position, bool applyCenterOffset, bool formal)
{
    hkVector4f cntr = DAT_143828470;
    if (applyCenterOffset)
    {
        cntr.setRotatedDir(object->state->rotation, object->centerOffset);
    }
    hkVector4f hkp;
    hkp.quad = _mm_add_ps(position.quad, cntr.quad);
    object->Proxy.SetPosition(hkp);
}
}   // namespace f4m_141dc5630

// @f4 0x141dc56a0
namespace f4m_141dc56a0 {
extern const __m128 DAT_143828470;

struct MotionState
{
    uint8_t objectState[0x40];
    __m128 frame[3];
    __m128 position;
};

struct MotionQuery
{
    uint8_t objectState[0x1a0];
    uint8_t localFrame[0x2d0];
    MotionState* motion;

    void FUN_141dc56a0(__m128& displacement, bool transformOrigin);
};

void FUN_1416540a0(__m128& origin, const __m128* frame, const void* localFrame);

void MotionQuery::FUN_141dc56a0(__m128& displacement, bool transformOrigin)
{
    __m128 origin = DAT_143828470;
    if (transformOrigin)
        FUN_1416540a0(origin, motion->frame, localFrame);

    const __m128* position = &DAT_143828470;
    if (motion)
        position = &motion->position;
    displacement = _mm_sub_ps(*position, origin);
}
}   // namespace f4m_141dc56a0

// @f4 0x141dc5720
#pragma push_macro("g_vectorfConstants")
namespace f4m_141dc5720 {
#define g_vectorfConstants DAT_143828450

template <class T>
class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) throw() {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() throw() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

struct hkSurfaceConstraintInfo {
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};
struct hkSurfaceConstraintInteraction {
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    int m_status;
};
struct hkSimplexSolverInput {
    hkSimplexSolverInput() {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo *m_constraints;
    int m_numConstraints;
};
struct hkSimplexSolverOutput {
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction *m_planeInteractions;
};
extern "C" void hkSimplexSolverSolve(const hkSimplexSolverInput &input, hkSimplexSolverOutput &output) throw();

class hknpCharacterProxyInternals;
extern hknpCharacterProxyInternals *FUN_141a6e260(class hknpCharacterProxy *proxy) throw();
extern void FUN_141a8ae50(hknpCharacterProxyInternals *self) throw();
extern void FUN_141a8b000(hknpCharacterProxyInternals const *self, float timeTravelled,
                          hkArray<hkSurfaceConstraintInfo> &constraints) throw();
extern void FUN_1416540a0(hkVector4f *self, const hkMatrix3f &a, const hkVector4f &b) throw();
extern float DAT_146542c24;

class hknpCharacterProxy {
  public:
    char pad00[0x18];
    int m_manifoldSize;
    char pad1c[0x40 - 0x1c];
    hkTransformf m_transform;
    char pad80[0xa0 - 0x80];
    hkVector4f m_velocity;
    char pad_b0[0xf0 - 0xb0];
    float m_maxSurfaceSpeed;
};

class bhkCharProxyController {
  public:
    virtual void pad00();
    virtual void pad01();
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void pad09();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void pad61();
    virtual void pad62();
    virtual void pad63();
    virtual void *GetCharacterProxy() const;
    virtual void pad65();
    virtual void pad66();
    virtual void pad67();
    virtual void pad68();
    virtual void pad69();
    virtual bool IsPredictionEnabled() const;

    void GetPredictedPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const;

    char padData08[0x1a0 - 8];
    hkVector4f CenterOffset;
    char pad1b0[0x1d0 - 0x1b0];
    hkVector4f UpVector;
    char pad1e0[0x450 - 0x1e0];
    mutable hkVector4f CachedPredictedPosition;
    char pad460[0x470 - 0x460];
    hknpCharacterProxy *pProxy;
};

// src: PC_PDB_2019 0x141dc5720
void bhkCharProxyController::GetPredictedPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const {
    hkVector4f cntr;
    if (IsPredictionEnabled()) {
        const hkVector4f &invalid = hkVector4f::getConstant<HK_QUADREAL_MAX>();
        hkVector4f cached = CachedPredictedPosition;
        if (_mm_movemask_ps(_mm_cmpeq_ps(invalid.m_quad, cached.m_quad))) {
            const hkVector4f *position = &hkVector4f::getZero();
            if (pProxy)
                position = &pProxy->m_transform.getTranslation();
            arPos = *position;
            if (GetCharacterProxy()) {
                hkLocalArray<hkSurfaceConstraintInfo> constraints(pProxy->m_manifoldSize + 10);
                FUN_141a8ae50(FUN_141a6e260(pProxy));
                FUN_141a8b000(FUN_141a6e260(pProxy), 0.0f, constraints);
                hkSimplexSolverInput input;
                input.m_constraints = constraints.begin();
                input.m_numConstraints = constraints.getSize();
                input.m_velocity = pProxy->m_velocity;
                input.m_deltaTime = DAT_146542c24;
                input.m_minDeltaTime = 0.0f;
                input.m_position.setZero();
                input.m_upVector = UpVector;
                input.m_maxSurfaceVelocity.setXYZ(hkSimdFloat32::fromFloat(pProxy->m_maxSurfaceSpeed));
                hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize());
                hkSimplexSolverOutput output;
                output.m_planeInteractions = interactions.begin();
                hkSimplexSolverSolve(input, output);
                hkVector4f originalPosition = arPos;
                arPos = output.m_position;
                arPos.add(originalPosition);
            }
            cntr = hkVector4f::getZero();
            if (abApplyCenterOffset)
                FUN_1416540a0(&cntr, pProxy->m_transform.getRotation(), CenterOffset);
            arPos.sub(cntr);
            CachedPredictedPosition = arPos;
        } else
            arPos = cached;
    } else {
        const hkVector4f *position = &hkVector4f::getZero();
        if (pProxy)
            position = &pProxy->m_transform.getTranslation();
        arPos = *position;
        cntr = hkVector4f::getZero();
        if (abApplyCenterOffset)
            FUN_1416540a0(&cntr, pProxy->m_transform.getRotation(), CenterOffset);
        arPos.sub(cntr);
    }
}
}   // namespace f4m_141dc5720
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141dc5b30
namespace f4m_141dc5b30 {
struct Rotation
{
    __m128 xAxis;
    __m128 yAxis;
    __m128 zAxis;
};

struct Transform
{
    Rotation rotation;
    __m128 translation;
};

struct MotionState
{
    uint8_t state[0x40];
    Transform transform;
};

struct MotionOwner
{
    uint8_t state[0x470];
    MotionState* motion;

    void FUN_141dc5b30(Transform& output) const;
};

void MotionOwner::FUN_141dc5b30(Transform& output) const
{
    output.translation = motion->transform.translation;
    output.rotation = motion->transform.rotation;
}
}   // namespace f4m_141dc5b30

// @f4 0x141dc5c50
namespace f4m_141dc5c50 {
// FUN_141dc5c50: bhkCharProxyController, virtual function slot 57: returns the character
// proxy's position (or the zero vector when there is no proxy).

extern __m128 DAT_143828470;

struct CharacterProxy
{
    unsigned char pad00[0xa0];
    __m128 position;
};

class bhkCharProxyController
{
public:
    void FUN_141dc5c50(__m128* a_out) const;

    unsigned char pad000[0x470];
    CharacterProxy* proxy;
};

void bhkCharProxyController::FUN_141dc5c50(__m128* a_out) const
{
    if (proxy) {
        *a_out = proxy->position;
    } else {
        *a_out = DAT_143828470;
    }
}
}   // namespace f4m_141dc5c50

// @f4 0x141dc5c80
namespace f4m_141dc5c80 {
class bhkCharProxyController;

// src: RTTI (slot 58 of bhkCharProxyController's vtable); the function's name is not known. Stores the vector it is
// given at +0xA0 of the controller's proxy (+0x470), when there is one.
void FUN_141dc5c80(bhkCharProxyController* object, const __m128* value)
{
    char* proxy = *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x470);
    if (proxy) {
        *reinterpret_cast<__m128*>(proxy + 0xA0) = *value;
    }
}
}   // namespace f4m_141dc5c80

// @f4 0x141dc5e70
namespace f4m_141dc5e70 {
struct Context_141dc5e70 {
    char unk00[0x29];
    uint8_t flag;
};

struct Holder_141dc5e70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void *unk200();
};

void FUN_141d722a0(void *target, void *arg);

void FUN_141dc5e70(Holder_141dc5e70 *holder, Context_141dc5e70 *context)
{
    if (context->flag == 0)
        return;

    void *inner = holder->unk200();
    if (inner == 0)
        return;

    FUN_141d722a0(inner, (char *)holder - 0x10 != 0 ? (void *)holder : 0);
}
}   // namespace f4m_141dc5e70

// @f4 0x141dc5ec0
namespace f4m_141dc5ec0 {
struct Object;

struct Member270_Object
{
	char data[0x90];
};

struct Member460_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x270];
	Member270_Object k270;
	unsigned int u300;
	char pad304[0x15c];
	Member460_Object k460;
};

extern char DAT_146543e30[];
void FUN_141dc7910(void*, void*, void*);

void FUN_141dc5ec0(Object* apThis)
{
	apThis->u300 = apThis->u300 & 0xfffffbff;
	FUN_141dc7910(&apThis->k460, DAT_146543e30, &apThis->k270);
}
}   // namespace f4m_141dc5ec0
