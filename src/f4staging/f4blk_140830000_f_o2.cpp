// src/f4staging/f4blk_140830000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x14083f2f0
namespace f4m_14083f2f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object3* m20; // +0x20
    Object2* __restrict m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    uint32_t m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d08128[];
extern unsigned char DAT_142d081c8[];
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_14083f2f0(Object* apArg1)
{
    apArg1->m0 = DAT_142d081c8;
    if (apArg1->m28 != 0)
    {
        Object2* value;
        value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    int value6 = -1;
    if (apArg1->m20 != 0)
    {
        Object4* __restrict sub = (Object4*)&apArg1->m20->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (0 == ((result2) & 0x3ff))
        {
            sub->vf1();
        }
        value6 = result2;
    }
    (&apArg1->m0)[0] = DAT_142d08128;
    if (apArg1->m8 != 0)
    {
        FUN_141b111f0(&apArg1->m8);
        apArg1->m18 = 0;
    }
    FUN_141b10fc0(&apArg1->m18);
    FUN_141b11250(&apArg1->m8);
}
}   // namespace f4m_14083f2f0

// @f4 0x14083f390
namespace f4m_14083f390 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    NiPoint4 &operator=(const NiPoint4 &other) {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &other) {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4 &source = other.row[i];
            row[i] = source;
        }
        return *this;
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
extern const NiPoint3 DAT_145c08da0;

struct CameraRef {
    virtual ~CameraRef();
    virtual void deleteThis();
    long refs;
    void retain() { _InterlockedIncrement(&refs); }
    long release() {
        const long remaining = _InterlockedDecrement(&refs);
        if (!remaining)
            deleteThis();
        return remaining;
    }
};
struct HandleRef : CameraRef {
    void release() {
        if ((_InterlockedDecrement(&refs) & 0x3ff) == 0)
            deleteThis();
    }
};
struct CameraTarget {
    unsigned char form[32];
    HandleRef handle;
    void retain() { handle.retain(); }
    void release() { handle.release(); }
};
template <class T> struct CameraPointer {
    T *ptr;
    void set(T *value) {
        T *previous = ptr;
        if (previous != value) {
            if (value)
                value->retain();
            ptr = value;
            if (previous)
                previous->release();
        }
    }
};
bool FUN_14083fac0(CameraTarget *, NiPoint3 &, float &);
struct LookAtInput {
    CameraTarget *target;
    CameraRef *node;
    const NiTransform *transform;
};
template <class T> struct CameraSpring {
    T position, velocity;
    float stiffness, elapsed;
};
class VATSCamera {
  public:
    struct LookAtCameraState;
};

// src: RTTI LookAtCameraState and its camera modifier types
struct VATSCamera::LookAtCameraState {
    void FUN_14083f390(const LookAtInput &input);
    unsigned char baseState[32];
    CameraPointer<CameraTarget> target;
    CameraPointer<CameraRef> node;
    CameraSpring<NiPoint3> angles;
    CameraSpring<float> fov;
    unsigned char modifierData[32];
    NiTransform transform;
    NiPoint3 center, direction;
    float targetScale, radius, speed, targetWeight;
};

void VATSCamera::LookAtCameraState::FUN_14083f390(const LookAtInput &input) {
    angles.position = DAT_145c08da0;
    angles.velocity = DAT_145c08da0;
    angles.stiffness = 1;
    fov.position = 0;
    fov.velocity = 0;
    fov.stiffness = 1;
    center = DAT_145c08da0;
    direction = DAT_145c08da0;
    targetScale = 1;
    radius = 0;
    speed = 0;
    targetWeight = 1;
    node.set(0);
    target.set(0);
    transform = *input.transform;
    if (input.target) {
        target.set(input.target);
        NiPoint3 targetCenter;
        float targetRadius;
        if (FUN_14083fac0(target.ptr, targetCenter, targetRadius)) {
            center = targetCenter;
            radius = targetRadius;
        }
    } else if (input.node) {
        node.set(input.node);
    }
}
}   // namespace f4m_14083f390

// @f4 0x14083f650
namespace f4m_14083f650 {
struct CameraAngles_14083f650 {
    float first;
    float second;
    float third;
};

struct CameraTransform_14083f650 {
    float rotation[3][4];
    float translation[3];
    float scale;
    void GetAngles(CameraAngles_14083f650& output) const;
};

void FUN_141b90ac0(const CameraTransform_14083f650* transform, float& third, float& second, float& first);
inline void CameraTransform_14083f650::GetAngles(CameraAngles_14083f650& output) const
{
    FUN_141b90ac0(this, output.third, output.second, output.first);
}

extern float DAT_14374d4d8;
extern float DAT_14374d4f0;
extern float DAT_14374d4c0;
extern float DAT_14374d4a8;

namespace VATSCamera {

struct LookAtCameraState {
    char unknown0[0x30];
    CameraAngles_14083f650 angles;
    char unknown1[0xc];
    float angleResponse;
    float angleTime;
    float scale;
    char unknown2[4];
    float positionResponse;
    float positionTime;
    char unknown3[0x18];
    float transitionTime;
    char unknown4[0x5c];
    float firstSetting;
    char unknown5[8];
    float secondSetting;

    void FUN_14083f650(const CameraTransform_14083f650* transform, float duration);
};

void LookAtCameraState::FUN_14083f650(const CameraTransform_14083f650* transform, float duration)
{
    firstSetting = DAT_14374d4d8;
    secondSetting = DAT_14374d4f0;
    transitionTime = duration;
    angleResponse = DAT_14374d4c0;
    transform->GetAngles(angles);
    angleTime = duration;
    positionResponse = DAT_14374d4a8;
    scale = transform->scale;
    positionTime = duration;
}

}
}   // namespace f4m_14083f650

// @f4 0x14083f8b0
namespace f4m_14083f8b0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class StateArray_14083f8b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~StateArray_14083f8b0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct HandleRefObject_14083f8b0
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class TargetObject_14083f8b0
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject_14083f8b0 handleRef;     // 0x20
};

namespace VATSCamera
{

// src: RTTI (class names)
class BaseState
{
public:
    virtual ~BaseState() throw() {}

    StateArray_14083f8b0 array;     // 0x08
};

class ActorLookCameraState : public BaseState
{
public:
    virtual ~ActorLookCameraState() throw();

    char pad20[0x70 - 0x20];
    TargetObject_14083f8b0* target; // 0x70
};

// Destructor: releases the target reference, then runs the base destructor.
ActorLookCameraState::~ActorLookCameraState() throw()
{
    TargetObject_14083f8b0* t = target;
    if (t)
    {
        HandleRefObject_14083f8b0* h = &t->handleRef;
        if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
            h->DeleteThis();
    }
}

}
}   // namespace f4m_14083f8b0

// @f4 0x14083f930
namespace f4m_14083f930 {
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

// The handle-managed part of a reference: the low 10 bits of its count are the references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if ((uiNewRefCount & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor : public TESForm, public BSHandleRefObject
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

    class BaseState
    {
    public:
        virtual ~BaseState();

        void* pCamera;
        unsigned int eStateID;
    };

    class ActorLookCameraState : public BaseState
    {
    public:
        struct Data
        {
            const NiPointer<Actor>& spActor;
            const StateOutput& State;
        };

        void Activate(const Data& arData);

        StateOutput SavedOutput;
        NiPoint3 ActorEuler;
        NiPointer<Actor> spActor;
    };
};

// src: PC_PDB_2019 0x14083f930
void VATSCamera::ActorLookCameraState::Activate(const Data& arData)
{
    spActor = arData.spActor;
    SavedOutput = arData.State;
}
}   // namespace f4m_14083f930

// @f4 0x14083fa20
namespace f4m_14083fa20 {
class CameraActor {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float LookPitch();
};

struct ActorLookCameraState {
    char base[0x60];
    float heading;
    char reserved[4];
    float pitch;
    CameraActor* actor;
};

extern float FUN_140d98240(CameraActor*);

void FUN_14083fa20(ActorLookCameraState* state)
{
    state->pitch = state->actor->LookPitch();
    state->heading = FUN_140d98240(state->actor);
}
}   // namespace f4m_14083fa20

// @f4 0x14083fa70
namespace f4m_14083fa70 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_14083fa70(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_14083fa70

// @f4 0x14083faa0
namespace f4m_14083faa0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_14083faa0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_14083faa0

// @f4 0x14083fd10
namespace f4m_14083fd10 {
// Object whose first member is the value handed to the callback.
struct CallbackSource {
    void* value;
};

// Interface invoked through the vtable's first slot.
struct Invokable {
    virtual void invoke(void* value) = 0;
};

int FUN_14083fd10(CallbackSource* source, Invokable* target)
{
    target->invoke(source->value);
    return true;
}
}   // namespace f4m_14083fd10

// @f4 0x14083fd50
namespace f4m_14083fd50 {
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

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14083fd50(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083fd50

// @f4 0x14083fdd0
namespace f4m_14083fdd0 {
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

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14083fdd0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083fdd0

// @f4 0x14083fe60
namespace f4m_14083fe60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14083fe60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14083fe60

// @f4 0x14083fe80
namespace f4m_14083fe80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14083fe80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14083fe80

// @f4 0x14083fed0
namespace f4m_14083fed0 {
struct ResourceQueue;
struct ResourceManager;

struct ResourceEntry
{
    void* resource;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

extern ResourceManager* DAT_1438ccfd0;
void FUN_1400041b0(ResourceQueue* queue, ResourceEntry* entry);

bool FUN_14083fed0(void*, ResourceEntry* const* handle)
{
    ResourceEntry* entry = *handle;
    ResourceManager* manager = DAT_1438ccfd0;
    const uint32_t state = entry->flags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        ResourceQueue* queue = reinterpret_cast<ResourceQueue*>(
            reinterpret_cast<unsigned char*>(manager) + 0x100);
        FUN_1400041b0(queue, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace f4m_14083fed0

// @f4 0x14083ff20
namespace f4m_14083ff20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14083ff20(ManagedObject* const& object)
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
}   // namespace f4m_14083ff20

// @f4 0x14083ffc0
namespace f4m_14083ffc0 {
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
int FUN_14083ffc0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14083ffc0
