// src/f4staging/f4blk_140da0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include "Setting.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x140daf050
namespace f4m_140daf050 {
extern __declspec(thread) int DAT_146a8c9c0;

struct MemContextScope_140daf050
{
    int saved;
    MemContextScope_140daf050(int ctx) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemContextScope_140daf050() throw() { DAT_146a8c9c0 = saved; }
};

struct NiPoint3_140daf050;
struct TESObjectCELL_140daf050;
struct TESWorldSpace_140daf050;
struct BSPathingRequest_140daf050;
struct BSPathingAvoidNodeArray_140daf050;

// ~BSPathingLocation
void FUN_1424891c0(void* apThis) throw();

struct BSPathingLocation_140daf050
{
    char data[0x38];
    ~BSPathingLocation_140daf050() throw() { FUN_1424891c0(this); }
};

struct Pathing_140daf050
{
    // MakePathingLocation
    BSPathingLocation_140daf050 FUN_140768860(const NiPoint3_140daf050& aLocation, TESObjectCELL_140daf050* apCell, TESWorldSpace_140daf050* apWorldSpace) throw();
};

extern Pathing_140daf050* DAT_1458cd038;

struct BSHandleRefObject_140daf050
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct BSTSmartPointer_140daf050
{
    BSPathingRequest_140daf050* pPtr;
};

struct Actor_140daf050;

struct NiPointer_140daf050
{
    Actor_140daf050* m_pObject;
    NiPointer_140daf050() throw() : m_pObject(0) {}
    ~NiPointer_140daf050() throw();
    Actor_140daf050* operator->() const throw() { return m_pObject; }
};

struct Actor_140daf050
{
    char pad00[0x20];
    BSHandleRefObject_140daf050 handleRefObject;

    // GetControllingActor
    bool FUN_140e0f810(NiPointer_140daf050& aspActor) throw();
    // BuildRequest
    void FUN_140daef70(const BSTSmartPointer_140daf050& aspRequest, BSPathingLocation_140daf050& aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray_140daf050* apAvoidNodes, bool bWalkingExitsOnly) throw();
    void FUN_140daf050(const BSTSmartPointer_140daf050& aspRequest, const NiPoint3_140daf050& aGoalLocation, TESObjectCELL_140daf050* apCell, TESWorldSpace_140daf050* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray_140daf050* apAvoidNodes, bool bWalkingExitsOnly);
};

inline NiPointer_140daf050::~NiPointer_140daf050() throw()
{
    if (m_pObject) {
        BSHandleRefObject_140daf050* o = &m_pObject->handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
}

// addr: 0x140daf050
// src: public symbol PC_PDB_2019 0x140daf050
// Actor::BuildRequest
void Actor_140daf050::FUN_140daf050(const BSTSmartPointer_140daf050& aspRequest, const NiPoint3_140daf050& aGoalLocation, TESObjectCELL_140daf050* apCell, TESWorldSpace_140daf050* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray_140daf050* apAvoidNodes, bool bWalkingExitsOnly)
{
    MemContextScope_140daf050 scope(0x4a);
    BSPathingLocation_140daf050 goalLocation = DAT_1458cd038->FUN_140768860(aGoalLocation, apCell, apWorldSpace);
    NiPointer_140daf050 spactor;
    FUN_140e0f810(spactor);
    spactor->FUN_140daef70(aspRequest, goalLocation, afTargetRadius, apAvoidNodes, bWalkingExitsOnly);
}
}   // namespace f4m_140daf050

// @f4 0x140daf290
namespace f4m_140daf290 {
// rewrite: frame (insights hand-0x142105bb0)

// src: PC_PDB_2019 0x140daf290 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1465948e0[];
bool FUN_140f20d70(uint8_t*);
bool FUN_14248acf0(uint8_t*, float);
float FUN_140d864d0(uint8_t*);
uint8_t* FUN_140dadfb0(uint8_t*);
uint8_t* FUN_142489110(uint8_t*, uint8_t*, uint8_t*);
uint8_t* FUN_1424891f0(uint8_t*, uint8_t*);
void FUN_1424891c0(uint8_t*);

bool FUN_140daf290(uint8_t* self, float a1, uint8_t* a2)
{
    uint64_t l58[2];
    uint64_t l48[6];
    uint8_t* r0;
    bool r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint64_t r9;
    uint8_t* t10;
    uint8_t* r11;
    float r12;
    bool r13;
    r0 = FUN_140dadfb0(self);
    r1 = FUN_140f20d70(r0);
    if (((uint8_t)r1 != (uint8_t)0x0)) {
        t2 = *(uint64_t*)(self + 0x318);
        if ((t2 != (uint64_t)0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x18))(t2, DAT_1465948e0);
            t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x18);
            if ((r4 != (uint64_t)0)) {
                t6 = *(uint64_t*)((uint8_t*)(uint8_t*)r4);
                r7 = ((uint64_t (*)(uint64_t, float, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x58))(r4, a1, ((uint8_t*)l58));
                if (((uint8_t)r7 != (uint8_t)0x0)) {
                    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)r4);
                    r9 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0xb8))(r4);
                    t10 = *(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0xb8);
                    if ((r9 != (uint64_t)0)) {
                        r11 = FUN_142489110(((uint8_t*)l48), ((uint8_t*)l58), (uint8_t*)r9);
                        FUN_1424891f0(a2, r11);
                        FUN_1424891c0(((uint8_t*)l48));
                        r12 = FUN_140d864d0(self);
                        r13 = FUN_14248acf0(a2, r12);
                        return r13;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace f4m_140daf290

// @f4 0x140daf470
namespace f4m_140daf470 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern const float DAT_142c48d60;
extern float DAT_143792600;
extern float DAT_143792604;
extern float DAT_143792608;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state) throw();

public:
    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
};

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) throw() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() throw() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

class IMovementParameters {
public:
    IMovementParameters() throw() : refCount(0) {}
    virtual ~IMovementParameters() throw();

    void AddRef() throw() { _InterlockedIncrement(&refCount); }
    void Release() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

private:
    long refCount;
};

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float forward, float strafe, float turn) throw()
    {
        walkSpeed = DAT_143792600;
        runSpeed = DAT_143792604;
        _mm_store_ss(&turnSpeed, _mm_load_ss(&DAT_143792608));
        forwardScale = forward;
        strafeScale = strafe;
        verticalScale = 1.0f;
        turnScale = turn;
    }
    virtual ~MovementParameters() throw();

private:
    float walkSpeed;
    float runSpeed;
    float turnSpeed;
    float verticalScale;
    float forwardScale;
    float strafeScale;
    float turnScale;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    void reset(T* value) throw()
    {
        T* old = pointer;
        if (value != old) {
            if (value) {
                value->AddRef();
            }
            pointer = value;
            if (old) {
                old->Release();
            }
        }
    }

private:
    T* pointer;
};

class TESRace {
    char prefix[0x1a4];

public:
    float forwardSpeed;
    float strafeSpeed;

private:
    char movementData[0x24];

public:
    float turnSpeed;
};

class Actor {
    char prefix[0x418];
    TESRace* race;

public:
    void MakeMovementParametersWalk(
        BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters);
};

// src: PC_PDB_2019 0x140daf470
void Actor::MakeMovementParametersWalk(
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters)
{
    AutoMemContext context(0x4a);
    MovementParameters* movement = static_cast<MovementParameters*>(
        MemoryManager::GetSingleton().Allocate(sizeof(MovementParameters), 0, false));
    if (movement) {
        const TESRace* actorRace = race;
        const float normalScale = DAT_142c48d60;
        const __m128 zero = _mm_setzero_ps();
        float turn = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->turnSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                turn /= _mm_cvtss_f32(speed);
            }
        }
        float strafe = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->strafeSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                strafe /= _mm_cvtss_f32(speed);
            }
        }
        float forward = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->forwardSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                forward /= _mm_cvtss_f32(speed);
            }
        }
        new (movement) MovementParameters(forward, strafe, turn);
    }
    parameters.reset(movement);
}
}   // namespace f4m_140daf470

// @f4 0x140daf5f0
namespace f4m_140daf5f0 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern const float DAT_142c48d60;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state) throw();
};

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    void Restore() const
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    unsigned int previousContext;
};

class IMovementParameters {
public:
    IMovementParameters() throw() : refCount(0) {}
    virtual ~IMovementParameters() throw();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(IMovementParameters* pointer)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }

    static void Release(IMovementParameters* pointer)
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* pointer)
    {
        T* previous = value;
        if (pointer != previous) {
            RefCount::Acquire(pointer);
            value = pointer;
            RefCount::Release(previous);
        }
        return *this;
    }

private:
    T* value;
};

struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_143792600;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float forwardScale, float lateralScale, float turnScale) throw()
        : baseParameters(DAT_143792600)
    {
        rateScale.x = forwardScale;
        rateScale.y = lateralScale;
        gain = 2.0f;
        rateScale.z = turnScale;
    }

    virtual ~MovementParameters() throw();

private:
    NiPoint3 baseParameters;
    float gain;
    NiPoint3 rateScale;
};

class TESRace {
public:
    char raceData[0x1a4];
    float runForwardRate;
    float runLateralRate;
    char movementData[0x24];
    float runTurnRate;
};

class Actor {
public:
    void MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters);

private:
    char actorData[0x418];
    TESRace* race;
};

// src: PC_PDB_2019 0x140daf5f0
void Actor::MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters)
{
    const MemoryContext memoryContext(74);
    MovementParameters* movement = static_cast<MovementParameters*>(
        MemoryManager::GetSingleton().Allocate(sizeof(MovementParameters), 0, false));
    if (movement) {
        const TESRace* movementRace = race;
        const __m128 one = _mm_load_ss(&DAT_142c48d60);
        const __m128 zero = _mm_setzero_ps();
        __m128 turnScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runTurnRate);
            if (_mm_ucomineq_ss(rate, zero))
                turnScale = _mm_div_ss(turnScale, rate);
        }
        __m128 lateralScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runLateralRate);
            if (_mm_ucomineq_ss(rate, zero))
                lateralScale = _mm_div_ss(lateralScale, rate);
        }
        __m128 forwardScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runForwardRate);
            if (_mm_ucomineq_ss(rate, zero))
                forwardScale = _mm_div_ss(forwardScale, rate);
        }
        new (movement) MovementParameters(_mm_cvtss_f32(forwardScale), _mm_cvtss_f32(lateralScale),
                                         _mm_cvtss_f32(turnScale));
    }
    parameters = movement;
    memoryContext.Restore();
}
}   // namespace f4m_140daf5f0

// @f4 0x140daf770
namespace f4m_140daf770 {
struct FUN_140da2320_Object
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk300;
};

extern "C" void FUN_140e48eb0(void* rcx, FUN_140da2320_Object* rdx, void* r8);

extern "C" void FUN_140daf770(FUN_140da2320_Object* rcx, void* rdx)
{
    void* target = rcx->unk300;

    if (target != nullptr)
    {
        FUN_140e48eb0(target, rcx, rdx);
    }
}
}   // namespace f4m_140daf770

// @f4 0x140daf7a0
namespace f4m_140daf7a0 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f20ee0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140daf7a0(Arg* arg)
{
    FUN_140f20ee0(FUN_140dadfb0(arg));
}
}   // namespace f4m_140daf7a0

// @f4 0x140daf7c0
namespace f4m_140daf7c0 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f209f0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140daf7c0(Arg* arg)
{
    FUN_140f209f0(FUN_140dadfb0(arg));
}
}   // namespace f4m_140daf7c0

// @f4 0x140daf7e0
namespace f4m_140daf7e0 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f20cf0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140daf7e0(Arg* arg)
{
    FUN_140f20cf0(FUN_140dadfb0(arg));
}
}   // namespace f4m_140daf7e0

// @f4 0x140daf800
namespace f4m_140daf800 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f20d70(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140daf800(Arg* arg)
{
    FUN_140f20d70(FUN_140dadfb0(arg));
}
}   // namespace f4m_140daf800

// @f4 0x140daf820
namespace f4m_140daf820 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f20df0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140daf820(Arg* arg)
{
    FUN_140f20df0(FUN_140dadfb0(arg));
}
}   // namespace f4m_140daf820

// @f4 0x140daf840
namespace f4m_140daf840 {
// src: reasoned name

void FUN_140dadfb0();

bool FUN_140daf840()
{
    FUN_140dadfb0();
    return 0;
}
}   // namespace f4m_140daf840

// @f4 0x140daf860
namespace f4m_140daf860 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f20970(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140daf860(Arg* arg)
{
    FUN_140f20970(FUN_140dadfb0(arg));
}
}   // namespace f4m_140daf860

// @f4 0x140daf880
namespace f4m_140daf880 {
void* FUN_140dadfb0();
uint8_t FUN_140f20df0(void*);
uint8_t FUN_140f20ee0(void*);

bool FUN_140daf880()
{
    void* result = FUN_140dadfb0();
    if (FUN_140f20ee0(result) != 0) {
        if (FUN_140f20df0(result) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140daf880

// @f4 0x140dafad0
namespace f4m_140dafad0 {
// Builds a description of the supplied values and forwards it to the writer.  src: reasoned name
void* FUN_140dadfb0(void* owner, void* arg, float a, float b);

// Writes the prepared description for the given owner.  src: reasoned name
void* FUN_140f1f890(void* owner, void* arg, float a, float b, float c);

// Prepares and then writes a description of the owner, threading the third value through unchanged.
void* FUN_140dafad0(void* owner, void* arg, float a, float b, float c)
{
    return FUN_140f1f890(FUN_140dadfb0(owner, arg, a, b), arg, a, b, c);
}
}   // namespace f4m_140dafad0

// @f4 0x140dafb20
namespace f4m_140dafb20 {
struct Target_140dafb20;
Target_140dafb20* FUN_140dadfb0(void* self);
void FUN_140f1f920(Target_140dafb20* target, void* data, float a, float b, float e, float f);
void FUN_140dafb20(void* self, float a, float b, void* data, float e, float f)
{
    FUN_140f1f920(FUN_140dadfb0(self), data, a, b, e, f);
}
}   // namespace f4m_140dafb20

// @f4 0x140dafb70
namespace f4m_140dafb70 {
void* FUN_140dadfb0(void*);  // Actor::GetCurrentActorMover (src: PDB 1.10.155)
void FUN_140f1fa10(void*, float, float, float, float);  // ActorMover::SetLookAtTarget (src: PDB 1.10.155)

void FUN_140dafb70(void* object, float amount, float scale, float factor, float weight)
{
    void* entry;

    entry = FUN_140dadfb0(object);
    FUN_140f1fa10(entry, amount, scale, factor, weight);
}
}   // namespace f4m_140dafb70

// @f4 0x140dafbc0
namespace f4m_140dafbc0 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f1fb40(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140dafbc0(Arg* arg)
{
    FUN_140f1fb40(FUN_140dadfb0(arg));
}
}   // namespace f4m_140dafbc0

// @f4 0x140dafbe0
namespace f4m_140dafbe0 {
struct Obj_140dafbe0;
extern Obj_140dafbe0* DAT_1459d6fd0;

bool FUN_140d89ba0(Obj_140dafbe0* self);
bool FUN_140d72ae0(Obj_140dafbe0* self, bool flag);
void* FUN_140dadfb0(Obj_140dafbe0* self);
bool FUN_140f20d70(void* p);
bool FUN_1424cba60(void* p);

struct Obj_140dafbe0
{
    char pad[0x128];
    char sub[0x1a8];
    uint32_t flags;
    bool IsBit4() const { return (flags >> 4) & 1; }
};

bool FUN_140dafbe0(Obj_140dafbe0* self)
{
    if (FUN_140d89ba0(self))
    {
        if (self == DAT_1459d6fd0 || !FUN_140d72ae0(self, true))
        {
            if (!self->IsBit4())
            {
                if (!FUN_140f20d70(FUN_140dadfb0(self)) || FUN_1424cba60(self->sub))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140dafbe0

// @f4 0x140dafc50
namespace f4m_140dafc50 {
extern uint8_t DAT_146594890;

struct Result_140dafc50
{
    uint32_t type;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
};

struct InterfaceB_140dafc50
{
    virtual void unk00();
    virtual Result_140dafc50* resolve();
};

struct InterfaceA_140dafc50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual InterfaceB_140dafc50* find(uint8_t* key);
};

struct Self_140dafc50
{
    uint8_t pad00[0x318];
    InterfaceA_140dafc50* component;
};

struct Output_140dafc50
{
    uint32_t value0;
    uint32_t value4;
    uint32_t value8;
};

bool FUN_140dafc50(Self_140dafc50* self, Output_140dafc50* out)
{
    InterfaceA_140dafc50* component = self->component;
    bool result = false;
    if (component != 0)
    {
        InterfaceB_140dafc50* source = component->find(&DAT_146594890);
        if (source != 0)
        {
            Result_140dafc50* value = source->resolve();
            uint32_t type = value->type;
            if ((uint32_t)(type - 2) <= 1)
            {
                out->value0 = value->field04;
                out->value4 = value->field08;
                out->value8 = value->field0c;
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140dafc50

// @f4 0x140dafcc0
namespace f4m_140dafcc0 {
extern uint8_t DAT_146594890[];

struct FaceTargetInfo {
    int32_t type;
    float x;
    float y;
    float z;
    float heading;
};

struct FaceTargetProvider {
    virtual void unk00();
    virtual FaceTargetInfo* GetFaceTargetInfo() const;
};

struct FaceTargetLink {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual FaceTargetProvider* GetFaceTargetProvider(void* arg) const;
};

struct PositionSource {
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
    virtual void GetFaceTargetInfo(NiPoint3& source, NiPoint3& orientation) const;
};

class Actor {
public:
    bool GetLookAtVector(NiPoint3& arVector) const;

    char pad00[0x128];
    PositionSource positionSource;
    char pad148[0x1f0];
    char pad318[8];
    FaceTargetLink* faceTargetLink;
};

extern NiPoint3& FUN_1410b7830(float heading, NiPoint3& result);

// src: PC_PDB_2019 0x140dafcc0
bool Actor::GetLookAtVector(NiPoint3& arVector) const
{
    FaceTargetLink* link = *(FaceTargetLink**)((uint8_t*)this + 0x318);
    bool result = false;
    if (link) {
        FaceTargetProvider* provider = link->GetFaceTargetProvider(DAT_146594890);
        if (provider) {
            FaceTargetInfo* info = provider->GetFaceTargetInfo();
            int32_t type = info->type;
            if (type == 1) {
                FUN_1410b7830(info->heading, arVector);
                result = true;
            } else {
                uint32_t index = (uint32_t)(type - 2);
                if (index <= 1) {
                    NiPoint3 faceTargetSource;
                    NiPoint3 faceTargetOrientation;
                    positionSource.GetFaceTargetInfo(faceTargetSource, faceTargetOrientation);

                    float dx = info->x - faceTargetSource.x;
                    float dy = info->y - faceTargetSource.y;
                    float dz = info->z - faceTargetSource.z;
                    arVector.z = dz;
                    arVector.x = dx;
                    arVector.y = dy;
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dafcc0

// @f4 0x140dafed0
namespace f4m_140dafed0 {
struct Arg;
struct Result;
Result* FUN_140dadfb0(Arg* arg);
void FUN_140f1fbc0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140dafed0(Arg* arg)
{
    FUN_140f1fbc0(FUN_140dadfb0(arg));
}
}   // namespace f4m_140dafed0

// @f4 0x140dafef0
namespace f4m_140dafef0 {
struct Inventory
{
    virtual void Destroy(uint32_t deleteFlags);
    long references;
};
struct InventorySource
{
    virtual void Destroy();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual bool GetInventory(Inventory** inventory);
};
struct InventoryOwner
{
    uint8_t objectState[0x48];
    InventorySource inventorySource;
};
struct ItemQuery
{
    const void* item;
    bool found;
};

void FUN_140ddfbd0(Inventory* inventory, ItemQuery* query);

bool FUN_140dafef0(InventoryOwner* owner, const void* item)
{
    bool found = false;
    Inventory* inventory = 0;
    InventorySource* source = &owner->inventorySource;
    if (source->GetInventory(&inventory))
    {
        ItemQuery query = { item, false };
        FUN_140ddfbd0(inventory, &query);
        found = query.found;
    }
    Inventory* shared = inventory;
    if (shared && !_InterlockedDecrement(&shared->references))
        shared->Destroy(1);
    return found;
}
}   // namespace f4m_140dafef0
