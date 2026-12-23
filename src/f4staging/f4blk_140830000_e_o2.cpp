// src/f4staging/f4blk_140830000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Actor.h"
#include <string.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14083e0a0
namespace f4m_14083e0a0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct CameraRefObject
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

namespace VATSCamera {

class LookAtCameraState
{
public:
    virtual ~LookAtCameraState() throw();
    char pad08[0x138];
};

class BaseState
{
public:
    virtual ~BaseState() throw();
    char pad08[0x68];
};

class ActorLookCameraState
{
public:
    virtual ~ActorLookCameraState() throw();
    char pad08[0x68];
};

struct CameraData
{
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    LookAtCameraState lookAt;           // 0x000
    BaseState base;                     // 0x140
    ActorLookCameraState actorLook;     // 0x1b0
};

class BaseCamera
{
public:
    char pad00[0x90];
    CameraRefObject* spRef;             // 0x90
    char pad98[0x18];
};

class Camera : public BaseCamera
{
public:
    ~Camera() throw();

    CameraData* pData;                  // 0xb0
};

// src: PC_PDB_2019 0x14083e0a0
Camera::~Camera() throw()
{
    delete pData;
    pData = 0;
    CameraRefObject* ref = spRef;
    if (ref && AtomicDecrement(&ref->refCount) == 0)
        ref->DeleteThis();
}

}
}   // namespace f4m_14083e0a0

// @f4 0x14083e140
namespace f4m_14083e140 {
// src: reasoned name. An object with a void* field at +0xb0.
struct FieldHolder_ptr_b0 {
    char unk00[0xb0];
    void* field;  // b0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_14083e140(const FieldHolder_ptr_b0* holder)
{
    return holder->field;
}
}   // namespace f4m_14083e140

// @f4 0x14083e150
namespace f4m_14083e150 {
// FUN_14083e150: returns the address of the part at +0x140 of the object held at +0xB0.
// src: reasoned (name unknown)
struct Part_14083e150 {
    uint64_t unk00;  // 00
};

struct Inner_14083e150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    Part_14083e150 part;  // 140
};

struct Object_14083e150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_14083e150* inner;  // B0

    Part_14083e150* FUN_14083e150();
};

Part_14083e150* Object_14083e150::FUN_14083e150()
{
    return &inner->part;
}
}   // namespace f4m_14083e150

// @f4 0x14083e170
namespace f4m_14083e170 {
// FUN_14083e170: returns the address of the part at +0x1B0 of the object held at +0xB0.
// src: reasoned (name unknown)
struct Part_14083e170 {
    uint64_t unk00;  // 00
};

struct Inner_14083e170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    Part_14083e170 part;  // 1B0
};

struct Object_14083e170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_14083e170* inner;  // B0

    Part_14083e170* FUN_14083e170();
};

Part_14083e170* Object_14083e170::FUN_14083e170()
{
    return &inner->part;
}
}   // namespace f4m_14083e170

// @f4 0x14083e180
namespace f4m_14083e180 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_140_1b0 {
    void* part0;  // 0
    char unk8[0x138];
    void* part140;  // 140
    char unk148[0x68];
    void* part1b0;  // 1b0
};

void FUN_14083ecd0(void* part);  // constructs one part
void FUN_14083ef60(void* part);  // constructs one part
void FUN_14083f6f0(void* part);  // constructs one part

// src: reasoned name (one instance of a constructor, written out as a free function). Constructs the three parts and returns the record.
ThreePartRecord_0_140_1b0* FUN_14083e180(ThreePartRecord_0_140_1b0* record)
{
    FUN_14083ef60(&record->part0);
    FUN_14083ecd0(&record->part140);
    FUN_14083f6f0(&record->part1b0);
    return record;
}
}   // namespace f4m_14083e180

// @f4 0x14083e250
namespace f4m_14083e250 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_140_1b0 {
    void* part0;  // 0
    char unk8[0x138];
    void* part140;  // 140
    char unk148[0x68];
    void* part1b0;  // 1b0
};

void FUN_14083ebf0(void* part);  // destroys one part
void FUN_14083f2f0(void* part);  // destroys one part
void FUN_14083f8b0(void* part);  // destroys one part

// src: reasoned name (one instance of a destructor, written out as a free function). Destroys the three parts, last first.
void FUN_14083e250(ThreePartRecord_0_140_1b0* record)
{
    FUN_14083f8b0(&record->part1b0);
    FUN_14083ebf0(&record->part140);
    FUN_14083f2f0(&record->part0);
}
}   // namespace f4m_14083e250

// @f4 0x14083e290
namespace f4m_14083e290 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class VATSCamera
{
public:
    struct StateOutput
    {
        StateOutput& operator=(const StateOutput& __that);

        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };
};

// src: PC_PDB_2019 0x14083e290
VATSCamera::StateOutput& VATSCamera::StateOutput::operator=(const StateOutput& __that)
{
    Rotation = __that.Rotation;
    Translation = __that.Translation;
    fFOV = __that.fFOV;
    return *this;
}
}   // namespace f4m_14083e290

// @f4 0x14083e320
namespace f4m_14083e320 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_14083f8b0(void* member) throw(); // destroys the member at 0x1B0
void FUN_14083ebf0(void* member) throw(); // destroys the member at 0x140

// src: reasoned
struct Object_14083e320
{
    Object_14083e320* FUN_14083e320(uint32_t flags);

    uint8_t base[0x140];      // 0x000, the base class part
    uint8_t member140[0x70];  // 0x140
    uint8_t member1B0[0x10];  // 0x1B0
};

void FUN_14083f2f0(Object_14083e320* object) throw(); // base class destructor

// Scalar deleting destructor: destroys the members and the base part, then frees the block when asked.
Object_14083e320* Object_14083e320::FUN_14083e320(uint32_t flags)
{
    FUN_14083f8b0(member1B0);
    FUN_14083ebf0(member140);
    FUN_14083f2f0(this);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_14083e320

// @f4 0x14083e400
namespace f4m_14083e400 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14083e400(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083e400

// @f4 0x14083e450
namespace f4m_14083e450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14083e450(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14083e450

// @f4 0x14083e830
namespace f4m_14083e830 {
// src: PC_PDB_2019 0x14083e830
// VATSCamera::ModFuncLookAtObject::Execute:
// aim the camera rotation and field of view at the tracked object, then apply
// the first-person offset when the player is riding a moving object.

class NiMatrix3
{
public:
    float m_afData[12];
};

class NiAVObject
{
public:
    char acPad[0xa0];
    NiPoint3 kWorldTranslation;
};

class NiPointerNiAVObject
{
public:
    NiAVObject* m_pObject;
};

class PlayerCamera
{
public:
    char acPad[8];
};

class StateOutput
{
public:
    NiMatrix3 kRotation;
    NiPoint3 kTranslation;
    float fFOV;
};

extern "C" const float DAT_1438c7bd8;
extern "C" Actor* DAT_145aa4388;
extern "C" PlayerCamera* DAT_1458ceb28;

extern "C" float FUN_1424e9fc0(const NiPoint3& rkVector);
extern "C" float FUN_1424e9fa0(const NiPoint3& rkVector);
extern "C" void FUN_141b92840(NiMatrix3* pkMatrix, float f0, float f1, float f2);
extern "C" bool FUN_140d72ae0(Actor* pkActor, bool bCheck);
extern "C" void FUN_141249f70(PlayerCamera* pkCamera, NiPoint3& rkPosition);


inline void ApplyMovingOffset(bool bMoving, NiPoint3& rkPosition)
{
    if (!bMoving)
        return;
    FUN_141249f70(DAT_1458ceb28, rkPosition);
    Actor* pkActor = DAT_145aa4388;
    rkPosition.x += pkActor->data.Location.x;
    rkPosition.y += pkActor->data.Location.y;
    rkPosition.z += pkActor->data.Location.z;
}

extern "C" void FUN_14083e830(StateOutput& arOutput, const NiPointerNiAVObject& arspInput)
{
    NiAVObject* pkObject = arspInput.m_pObject;
    if (pkObject == 0)
        return;

    float fDx = pkObject->kWorldTranslation.x - arOutput.kTranslation.x;
    float fDz = pkObject->kWorldTranslation.z - arOutput.kTranslation.z;
    float fDy = pkObject->kWorldTranslation.y - arOutput.kTranslation.y;
    NiPoint3 kPartDir;
    kPartDir.x = fDx;
    kPartDir.y = fDy;
    kPartDir.z = fDz;

    float fPitch = FUN_1424e9fc0(kPartDir);
    float fNegPitch = -fPitch;
    float fHeading = FUN_1424e9fa0(kPartDir);
    FUN_141b92840(&arOutput.kRotation, fHeading, fNegPitch, 0.0f);
    arOutput.fFOV = DAT_1438c7bd8;

    ApplyMovingOffset(FUN_140d72ae0(DAT_145aa4388, false), arOutput.kTranslation);
}
}   // namespace f4m_14083e830

// @f4 0x14083e940
namespace f4m_14083e940 {
struct NiMatrix3 {
    char pad00[0x30];
};

namespace VATSCamera {
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    struct ModFuncLookAtEuler {
        static void Execute(StateOutput& arOutput, const NiPoint3& arInput);
    };
}

struct MovingActor14083e940 {
    char pad00[0xd0];
    float x;
    float y;
    float z;
};

void FUN_141b92840(NiMatrix3* matrix, float x, float y, float z);
bool FUN_140d72ae0(MovingActor14083e940* actor, bool check);
void FUN_141249f70(void* camera, NiPoint3* out);

extern MovingActor14083e940* DAT_145aa4388;
extern void* DAT_1458ceb28;

// src: PC_PDB_2019 0x14083e940
void VATSCamera::ModFuncLookAtEuler::Execute(StateOutput& arOutput, const NiPoint3& arInput)
{
    NiMatrix3* output = &arOutput.Rotation;
    FUN_141b92840(output, arInput.z, arInput.x, arInput.y);
    if (FUN_140d72ae0(DAT_145aa4388, false)) {
        FUN_141249f70(DAT_1458ceb28, (NiPoint3*)((uint8_t*)output + 0x30));
        MovingActor14083e940* actor = DAT_145aa4388;
        NiPoint3* translation = (NiPoint3*)((uint8_t*)output + 0x30);
        translation->x = translation->x + actor->x;
        translation->y = translation->y + actor->y;
        translation->z = translation->z + actor->z;
    }
}
}   // namespace f4m_14083e940

// @f4 0x14083e9d0
namespace f4m_14083e9d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class NiPoint2
{
public:
    float unknown000;
    float unknown004;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float&, float&, float&) const;
    void FromEulerAnglesZXY(float, float, float);
};

struct VATSCamera_StateOutput
{
    NiMatrix3 matrix;
};

void FUN_14083e9d0(VATSCamera_StateOutput& arOutput, const NiPoint2& arInput)
{
    NiPoint3 currentEuler;
    arOutput.matrix.ToEulerAnglesZYX(currentEuler.z, currentEuler.y, currentEuler.x);
    currentEuler.x -= arInput.unknown004;
    currentEuler.z += arInput.unknown000;
    arOutput.matrix.FromEulerAnglesZXY(currentEuler.z, currentEuler.x, currentEuler.y);
}
}   // namespace f4m_14083e9d0

// @f4 0x14083ea70
namespace f4m_14083ea70 {
struct DampedPosition
{
    float position;
    float velocity;
    float stiffness;
    float timeStep;
};

struct PositionController
{
    uint8_t controllerState[0x3c];
    float position;
};

void FUN_1404a68a0(DampedPosition* spring, float timeStep, const float* target);

void FUN_14083ea70(PositionController* controller, DampedPosition* spring)
{
    float& position = controller->position;
    FUN_1404a68a0(spring, spring->timeStep, &position);
    memcpy(&position, &spring->position, sizeof(position));
}
}   // namespace f4m_14083ea70

// @f4 0x14083eab0
namespace f4m_14083eab0 {
class NiPoint3 {
public:
    float components[3];
};

class NiMatrix3 {
public:
    bool ToEulerAnglesZYX(float& z, float& y, float& x) const;
    void FromEulerAnglesZXY(float z, float x, float y);

private:
    float entry[3][3];
};

namespace BSSpring {
template <class T> class SpringState {
public:
    void Simulate(float seconds, const T& target);

    T position;
    T velocity;
    float stiffness;
};
}

extern const NiPoint3 DAT_145c08da0;

class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 rotation;
    };

    template <class T> class ModFuncSpringData : public BSSpring::SpringState<T> {
    public:
        float deltaTime;
    };

    struct ModFuncEulerAngleSpring {
        static void Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring);
    };
};

// src: PC_PDB_2019 0x14083eab0
void VATSCamera::ModFuncEulerAngleSpring::Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring) {
    NiPoint3 angles;
    output.rotation.ToEulerAnglesZYX(angles.components[2], angles.components[1], angles.components[0]);
    const float pi = 3.14159265358979323846f;
    const float negativePi = -pi;
    const float fullTurn = 2.0f * pi;
    for (unsigned int axis = 0; axis < 3; ++axis) {
        float difference = spring.position.components[axis] - angles.components[axis];
        if (difference > pi) {
            difference = fmodf(difference - negativePi, fullTurn) - pi;
        } else if (!(difference >= negativePi)) {
            difference = fmodf(difference - negativePi, fullTurn) + pi;
        }
        spring.position.components[axis] = difference;
    }
    spring.Simulate(spring.deltaTime, DAT_145c08da0);
    for (unsigned int axis = 0; axis < 3; ++axis) {
        angles.components[axis] += spring.position.components[axis];
    }
    output.rotation.FromEulerAnglesZXY(angles.components[2], angles.components[0], angles.components[1]);
}
}   // namespace f4m_14083eab0

// @f4 0x14083ebf0
namespace f4m_14083ebf0 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// src: RTTI VATSCamera::BaseState
extern void* DAT_142d08128[];

// src: RTTI VATSCamera::BaseState
struct VATSCameraBaseState {
    void** vtable;
    HeapArray array;

    void FUN_14083ebf0();
};

// The visitor's destructor body: back to its own vtable, then the array is torn down.
void VATSCameraBaseState::FUN_14083ebf0()
{
    vtable = DAT_142d08128;
    array.Destroy();
}
}   // namespace f4m_14083ebf0

// @f4 0x14083ec40
namespace f4m_14083ec40 {
// Does nothing (an empty override or callback).
void FUN_14083ec40()
{
}
}   // namespace f4m_14083ec40

// @f4 0x14083ec50
namespace f4m_14083ec50 {
class Element
{
public:
    virtual void unknown000(void* object);
};

class Collection
{
public:
    void FUN_14083ec50(void* object);

    uint8_t unknown000[0x8];
    Element** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void Collection::FUN_14083ec50(void* object)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        item->unknown000(object);
    }
}
}   // namespace f4m_14083ec50

// @f4 0x14083ecb0
namespace f4m_14083ecb0 {
// Does nothing (an empty override or callback).
void FUN_14083ecb0()
{
}
}   // namespace f4m_14083ecb0

// @f4 0x14083ecc0
namespace f4m_14083ecc0 {
// Does nothing (an empty override or callback).
void FUN_14083ecc0()
{
}
}   // namespace f4m_14083ecc0

// @f4 0x14083ecd0
namespace f4m_14083ecd0 {
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10f40(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator,
                   uint32_t auiCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiPoint4 m_pEntry[3];
};

extern const NiMatrix3 DAT_143848810;   // identity matrix
extern const NiPoint3 DAT_145c08da0;    // zero point

template <class T>
class BSTArray {
public:
    BSTArray() { FUN_141b10fd0(&kAllocator); FUN_141b10d00(&kBase); }
    // Makes room for at least auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        return FUN_141b10f40(&kBase, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, auiCount, sizeof(T));
    }
    void Push(const T& arItem)
    {
        uint32_t uiIndex = kBase.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
            new (static_cast<T*>(kAllocator.data) + uiIndex) T(arItem);
    }

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

namespace VATSCamera {

struct ModFuncStateCopy;

struct StateOutput {
    StateOutput() : kRotate(DAT_143848810), kTranslate(DAT_145c08da0), fFOV(0.0f) {}
    NiMatrix3 kRotate;    // field names are guesses
    NiPoint3 kTranslate;
    float fFOV;
};

struct ModifierBase {
    virtual void UnknownVirtual0();
};

template <class Func, class Output>
struct Modifier : ModifierBase {
    Modifier(Output& arOutput) : pOutput(&arOutput) {}
    Output* pOutput;
};

class BaseState {
public:
    BaseState() {}
    virtual void UnknownVirtual0();

    BSTArray<ModifierBase*> kModifiers;  // name is a guess
};

class StationaryCameraState : public BaseState {
public:
    StationaryCameraState();

    StateOutput StateData;
    Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
};

// src: PC_PDB_2019 0x14083ecd0
StationaryCameraState::StationaryCameraState()
    : CopyStateMod(StateData)
{
    kModifiers.Reserve(1);
    kModifiers.Push(&CopyStateMod);
}

}
}   // namespace f4m_14083ecd0

// @f4 0x14083eea0
namespace f4m_14083eea0 {
// src: modding community (TESObjectREFR: its BSHandleRefObject reference count at +0x28)
struct CountedReference28 {
    char unk00[0x28];
    volatile long refCount;  // 28
};

// src: reasoned name. A held reference, an empty word and an extra value.
struct HeldReferenceEntry {
    CountedReference28* reference;  // 00
    void* unk08;                    // 08
    void* extra;                    // 10
};

// src: reasoned name. Fills the entry: takes a reference to the source's object, clears the middle word and stores
// the extra value.
HeldReferenceEntry* FUN_14083eea0(HeldReferenceEntry* entry, CountedReference28* const* source, void* extra)
{
    entry->reference = *source;
    CountedReference28* reference = *source;
    if (reference) {
        _InterlockedIncrement(&reference->refCount);
    }
    entry->reference = reference;
    entry->unk08 = 0;
    entry->extra = extra;
    return entry;
}
}   // namespace f4m_14083eea0

// @f4 0x14083eed0
namespace f4m_14083eed0 {
// src: reasoned name. An object with its reference count at +8.
struct CountedObject8 {
    void* unk00;
    volatile long refCount;  // 08
};

// src: reasoned name. An empty word, a held object and an extra value.
struct HeldObjectEntry {
    void* unk00;              // 00
    CountedObject8* object;   // 08
    void* extra;              // 10
};

// src: reasoned name. Fills the entry: clears the first word, takes a reference to the source's object and stores
// the extra value.
HeldObjectEntry* FUN_14083eed0(HeldObjectEntry* entry, CountedObject8* const* source, void* extra)
{
    entry->unk00 = 0;
    entry->object = *source;
    CountedObject8* object = *source;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    entry->object = object;
    entry->extra = extra;
    return entry;
}
}   // namespace f4m_14083eed0

// @f4 0x14083ef00
namespace f4m_14083ef00 {
// The handle-refcount base of a reference.  src: reasoned name
class BSHandleRefObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A scene-graph object, released through its own refcount.  src: reasoned name
class NiAVObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A placed reference; its handle-refcount base sits at +0x20.  src: reasoned name
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    BSHandleRefObject m_handleRef;  // +0x20
};

class VATSCamera {
public:
    class LookAtCameraState {
    public:
        // The look-at state's targets.  src: PC_PDB_2019 0x14083ef00
        struct Data {
            TESObjectREFR* m_pRefr;    // +0x00
            NiAVObject* m_pObj;        // +0x08
            const void* m_state;       // +0x10
            ~Data();
        };
    };
};

// Releases both targets.
VATSCamera::LookAtCameraState::Data::~Data()
{
    NiAVObject* pObj = m_pObj;
    if (pObj)
    {
        long refs = _InterlockedDecrement(&pObj->m_uiRefCount);
        if (refs == 0)
            pObj->DeleteThis();
    }

    TESObjectREFR* pRefr = m_pRefr;
    if (pRefr)
    {
        BSHandleRefObject* pRef = &pRefr->m_handleRef;
        long refs = _InterlockedDecrement(&pRef->m_uiRefCount);
        if ((refs & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace f4m_14083ef00
