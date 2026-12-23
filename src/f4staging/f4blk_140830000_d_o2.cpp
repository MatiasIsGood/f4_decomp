// src/f4staging/f4blk_140830000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x14083d060
namespace f4m_14083d060 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14083d060(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14083d060

// @f4 0x14083d080
namespace f4m_14083d080 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14083d080(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14083d080

// @f4 0x14083d0d0
namespace f4m_14083d0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14083d0d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14083d0d0

// @f4 0x14083d120
namespace f4m_14083d120 {
// FUN_14083d120: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void FUN_1400041b0(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* DAT_1438ccfd0;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.FUN_1400041b0(a_object);
        state = a_object->stateFlags;
    }
}

bool FUN_14083d120(StatefulObject** a_object)
{
    QueueIfPending(*a_object, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_14083d120

// @f4 0x14083d1e0
namespace f4m_14083d1e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14083d1e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14083d1e0

// @f4 0x14083d220
namespace f4m_14083d220 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_14083d220(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_14083d220

// @f4 0x14083d260
namespace f4m_14083d260 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14083d260(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14083d260

// @f4 0x14083d2a0
namespace f4m_14083d2a0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d07a38;
extern "C" void* DAT_142c5fba8;

struct RefCounted_14083d2a0 {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState_14083d2a0 {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted_14083d2a0* unkE0;
};

extern "C" void FUN_14083d2a0(ThirdPersonState_14083d2a0* self)
{
    self->vtable = &DAT_142d07a38;
    RefCounted_14083d2a0* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_14083d2a0*)>(ref->vtable[1])(ref);
        }
    }
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_14083d2a0

// @f4 0x14083d2f0
namespace f4m_14083d2f0 {
class Counted_14083d2f0
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_14083d2f0
{
    char pad00[0x20];
    Counted_14083d2f0 counted;  // 0x20
};

struct Ref_14083d2f0
{
    Ref_14083d2f0* FUN_14083d2f0(Ref_14083d2f0* source);

    Target_14083d2f0* ptr;
};

Ref_14083d2f0* Ref_14083d2f0::FUN_14083d2f0(Ref_14083d2f0* source)
{
    Target_14083d2f0* newObj = source->ptr;
    Target_14083d2f0* old = ptr;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->counted.refCount);
        ptr = newObj;
        if (old)
        {
            Counted_14083d2f0* c = &old->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    return this;
}
}   // namespace f4m_14083d2f0

// @f4 0x14083d340
namespace f4m_14083d340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140839130(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14083d340(void* apArg1, int apArg2)
{
    FUN_140839130(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14083d340

// @f4 0x14083d3a0
namespace f4m_14083d3a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    Object2* me0; // +0xe0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c5fba8[];
extern unsigned char DAT_142d07a38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_14083d3a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d07a38;
    if (apArg1->me0 != 0)
    {
        Object2* value = apArg1->me0;
        if (_InterlockedDecrement((long*)&apArg1->me0->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    FUN_141b41e60(&apArg1->mc8);
    apArg1->m0 = DAT_142c5fba8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14083d3a0

// @f4 0x14083d480
namespace f4m_14083d480 {
extern int DAT_145a591c8;
extern unsigned char DAT_145a591c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc3a80();

void* FUN_14083d480()
{
    if ((DAT_145a591c8 & 1) == 0)
    {
        DAT_145a591c8 = DAT_145a591c8 | 1;
        FUN_141b41d40(DAT_145a591c0, "Back");
        FUN_142936bcc(FUN_142bc3a80);
    }
    return DAT_145a591c0;
}
}   // namespace f4m_14083d480

// @f4 0x14083d4f0
namespace f4m_14083d4f0 {
extern int DAT_145a591d8;
extern unsigned char DAT_145a591d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc3a90();

void* FUN_14083d4f0()
{
    if ((DAT_145a591d8 & 1) == 0)
    {
        DAT_145a591d8 = DAT_145a591d8 | 1;
        FUN_141b41d40(DAT_145a591d0, "Forward");
        FUN_142936bcc(FUN_142bc3a90);
    }
    return DAT_145a591d0;
}
}   // namespace f4m_14083d4f0

// @f4 0x14083d5a0
namespace f4m_14083d5a0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a591e0;
extern uint32_t DAT_145a591e8;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());
void FUN_142bc3aa0();

const FixedString* FUN_14083d5a0()
{
    if ((DAT_145a591e8 & 1) == 0)
    {
        DAT_145a591e8 |= 1;
        FUN_141b41d40(&DAT_145a591e0, "Look");
        FUN_142936bcc(FUN_142bc3aa0);
    }
    return &DAT_145a591e0;
}
}   // namespace f4m_14083d5a0

// @f4 0x14083d630
namespace f4m_14083d630 {
extern int DAT_145a591f8;
extern unsigned char DAT_145a591f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc3ab0();

void* FUN_14083d630()
{
    if ((DAT_145a591f8 & 1) == 0)
    {
        DAT_145a591f8 = DAT_145a591f8 | 1;
        FUN_141b41d40(DAT_145a591f0, "Move");
        FUN_142936bcc(FUN_142bc3ab0);
    }
    return DAT_145a591f0;
}
}   // namespace f4m_14083d630

// @f4 0x14083d6b0
namespace f4m_14083d6b0 {
extern int DAT_145a59208;
extern unsigned char DAT_145a59200[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc3ac0();

void* FUN_14083d6b0()
{
    if ((DAT_145a59208 & 1) == 0)
    {
        DAT_145a59208 = DAT_145a59208 | 1;
        FUN_141b41d40(DAT_145a59200, "StrafeLeft");
        FUN_142936bcc(FUN_142bc3ac0);
    }
    return DAT_145a59200;
}
}   // namespace f4m_14083d6b0

// @f4 0x14083d710
namespace f4m_14083d710 {
extern int DAT_145a59218;
extern unsigned char DAT_145a59210[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc3ad0();

void* FUN_14083d710()
{
    if ((DAT_145a59218 & 1) == 0)
    {
        DAT_145a59218 = DAT_145a59218 | 1;
        FUN_141b41d40(DAT_145a59210, "StrafeRight");
        FUN_142936bcc(FUN_142bc3ad0);
    }
    return DAT_145a59210;
}
}   // namespace f4m_14083d710

// @f4 0x14083d780
namespace f4m_14083d780 {
extern int DAT_145a59228;
extern unsigned char DAT_145a59220[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc3ae0();

void* FUN_14083d780()
{
    if ((DAT_145a59228 & 1) == 0)
    {
        DAT_145a59228 = DAT_145a59228 | 1;
        FUN_141b41d40(DAT_145a59220, "TogglePOV");
        FUN_142936bcc(FUN_142bc3ae0);
    }
    return DAT_145a59220;
}
}   // namespace f4m_14083d780

// @f4 0x14083dc80
namespace f4m_14083dc80 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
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

class NiNode : public NiRefObject
{
};

class VATSCamera
{
public:
    struct StateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseState;
    class IStateTransitionCallback;

    class BaseCamera
    {
    public:
        void InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                            const NiMatrix3& arInitialRotation, float afInitialFOV);

        StateOutput CurrentStateData;
        StateOutput PrevStateData;
        BaseState* pCurrentState;
        IStateTransitionCallback* pStateTransitionCallback;
        NiPointer<NiNode> spRoot;
    };
};

// src: PC_PDB_2019 0x14083dc80
void VATSCamera::BaseCamera::InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                                            const NiMatrix3& arInitialRotation, float afInitialFOV)
{
    spRoot = aspRoot;
    CurrentStateData.Translation = arInitialPosition;
    CurrentStateData.Rotation = arInitialRotation;
    CurrentStateData.fFOV = afInitialFOV;
    PrevStateData = CurrentStateData;
}
}   // namespace f4m_14083dc80

// @f4 0x14083ddf0
namespace f4m_14083ddf0 {
// addr: 0x14083ddf0
// src: public symbol name, PC_PDB_2019 0x14083ddf0

class BaseState_14083ddf0;
struct NiPoint3_14083ddf0 {
    float x, y, z;
    NiPoint3_14083ddf0(const NiPoint3_14083ddf0& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3_14083ddf0& operator=(const NiPoint3_14083ddf0& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }
};
struct CameraVector_14083ddf0 {
    unsigned type;
    NiPoint3_14083ddf0 value;
    CameraVector_14083ddf0& operator=(CameraVector_14083ddf0 src) { type = src.type; value = src.value; return *this; }
};
struct PosPoint_14083ddf0 {
    float x, y, z;
    PosPoint_14083ddf0(const PosPoint_14083ddf0& r) { y = r.y; x = r.x; z = r.z; }
    PosPoint_14083ddf0& operator=(const PosPoint_14083ddf0& r) { x = r.x; y = r.y; z = r.z; return *this; }
};
struct PosVec_14083ddf0 {
    unsigned type;
    PosPoint_14083ddf0 value;
    PosVec_14083ddf0& operator=(PosVec_14083ddf0 s) { value.x = s.value.x; value.y = s.value.y; type = s.type; value.z = s.value.z; return *this; }
};
struct StateOutput_14083ddf0 {
    PosVec_14083ddf0 position;
    CameraVector_14083ddf0 target, rotation;
    float fieldOfView, roll, blend, distance;
};
struct IStateTransitionCallback_14083ddf0 {
    virtual ~IStateTransitionCallback_14083ddf0();
    virtual void OnTransition();
};
class BaseCamera_14083ddf0 {
    StateOutput_14083ddf0 CurrentStateData, PrevStateData;
    BaseState_14083ddf0* pCurrentState;
    IStateTransitionCallback_14083ddf0* pStateTransitionCallback;
    void* spRoot;
    float fTransitionDurationSec, fTransitionElapsedSec;
    bool bApplyTransform, bStateFirstUpdate;
public:
    void FUN_14083ddf0(BaseState_14083ddf0* apState, float afTransitionSec);
};

void BaseCamera_14083ddf0::FUN_14083ddf0(BaseState_14083ddf0* apState, float afTransitionSec) {
    if (pCurrentState) {
        PrevStateData = CurrentStateData;
        if (pStateTransitionCallback) pStateTransitionCallback->OnTransition();
    }
    fTransitionDurationSec = afTransitionSec;
    fTransitionElapsedSec = 0;
    pCurrentState = apState;
    bStateFirstUpdate = true;
}
}   // namespace f4m_14083ddf0

// @f4 0x14083def0
namespace f4m_14083def0 {
// src: reasoned layout for the three aligned rows of the rotation matrix
struct __declspec(align(16)) CameraRotation
{
    float rows[3][4];
};

extern const CameraRotation DAT_143848810;
extern const NiPoint3 DAT_145c08da0;

class NiNode;

template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}

private:
    T* object; // src: reasoned name for the stored pointer
};

namespace VATSCamera
{
class BaseState;
class IStateTransitionCallback;

// src: PC_PDB_2019, BaseCamera field types
struct StateOutput
{
    // src: reasoned names from the three aligned rotation rows and three position coordinates
    CameraRotation rotation;
    NiPoint3 position;
    uint32_t flags; // src: reasoned name for the zero-initialized camera output word

    StateOutput()
    {
        _mm_store_ps(rotation.rows[0], _mm_load_ps(DAT_143848810.rows[0]));
        _mm_store_ps(rotation.rows[1], _mm_load_ps(DAT_143848810.rows[1]));
        _mm_store_ps(rotation.rows[2], _mm_load_ps(DAT_143848810.rows[2]));
        _mm_store_ss(&position.x, _mm_load_ss(&DAT_145c08da0.x));
        _mm_store_ss(&position.y, _mm_load_ss(&DAT_145c08da0.y));
        _mm_store_ss(&position.z, _mm_load_ss(&DAT_145c08da0.z));
        flags = 0;
    }
};

// src: PC_PDB_2019, BaseCamera layout
class BaseCamera
{
protected:
    BaseCamera();

    StateOutput CurrentStateData;
    StateOutput PrevStateData;
    BaseState* pCurrentState;
    IStateTransitionCallback* pStateTransitionCallback;
    NiPointer<NiNode> spRoot;
    float fTransitionDurationSec;
    float fTransitionElapsedSec;
    bool bApplyTransform;
    bool bStateFirstUpdate;
};
}

// src: PC_PDB_2019 0x14083def0
VATSCamera::BaseCamera::BaseCamera()
    : pCurrentState(nullptr),
      pStateTransitionCallback(nullptr),
      fTransitionDurationSec(0.0f),
      fTransitionElapsedSec(0.0f),
      bApplyTransform(true),
      bStateFirstUpdate(false)
{
}
}   // namespace f4m_14083def0

// @f4 0x14083dfc0
namespace f4m_14083dfc0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedAt90 {
public:
    virtual ~CountedAt90();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x90.
struct HolderAt90 {
    char unk00[0x90];
    CountedAt90* object;  // 90
};

// src: reasoned name (a member release, written out). Releases the counted reference at +0x90.
void FUN_14083dfc0(HolderAt90* holder)
{
    CountedAt90* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
}
}   // namespace f4m_14083dfc0

// @f4 0x14083dff0
namespace f4m_14083dff0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_14083def0();
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_14083ef60(uint64_t);
void FUN_14083ecd0(uint64_t);
void FUN_14083f6f0(uint64_t);

int64_t FUN_14083dff0(int64_t argument1)

{
  int64_t value1;
  
  FUN_14083def0();
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x250),(uint64_t)(0),(uint64_t)(0));
  if (value1 != 0) {
    FUN_14083ef60((uint64_t)(value1));
    FUN_14083ecd0((uint64_t)(value1 + 0x140));
    FUN_14083f6f0((uint64_t)(value1 + 0x1b0));
    *(int64_t *)(argument1 + 0xb0) = value1;
    return argument1;
  }
  *(uint64_t *)(argument1 + 0xb0) = 0;
  return argument1;
}
}   // namespace f4m_14083dff0
