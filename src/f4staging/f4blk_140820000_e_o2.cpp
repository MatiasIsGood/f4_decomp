// src/f4staging/f4blk_140820000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14082e030
namespace f4m_14082e030 {
extern float DAT_145a589d0;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return DAT_145a589d0;
}
}   // namespace f4m_14082e030

// @f4 0x14082e040
namespace f4m_14082e040 {
extern float DAT_145a589d4;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return DAT_145a589d4;
}
}   // namespace f4m_14082e040

// @f4 0x14082e050
namespace f4m_14082e050 {
extern float DAT_145a589d0;
extern float DAT_145a589d4;

void SetCameraShakeData(float value, float value2)
{
    DAT_145a589d0 = value;
    DAT_145a589d4 = value2;
}
}   // namespace f4m_14082e050

// @f4 0x14082e070
namespace f4m_14082e070 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_14082e070(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_14082e070(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14082e070

// @f4 0x14082e080
namespace f4m_14082e080 {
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
bool FUN_14082e080(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14082e080

// @f4 0x14082e100
namespace f4m_14082e100 {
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
bool FUN_14082e100(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14082e100

// @f4 0x14082e190
namespace f4m_14082e190 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14082e190(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14082e190

// @f4 0x14082e1b0
namespace f4m_14082e1b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14082e1b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14082e1b0

// @f4 0x14082e220
namespace f4m_14082e220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14082e220(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14082e220

// @f4 0x14082e270
namespace f4m_14082e270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14082e270(ManagedObject* const& object)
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
}   // namespace f4m_14082e270

// @f4 0x14082e4b0
namespace f4m_14082e4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14082e420(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14082e4b0(void* apArg1, int apArg2)
{
    FUN_14082e420(apArg1, apArg2);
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
}   // namespace f4m_14082e4b0

// @f4 0x14082e530
namespace f4m_14082e530 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14082e300(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_14082e530()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = FUN_14082e300(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082e530

// @f4 0x14082e560
namespace f4m_14082e560 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14082e300(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_14082e560()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = FUN_14082e300(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082e560

// @f4 0x14082e590
namespace f4m_14082e590 {
extern void* DAT_145a589e0;
void FUN_14082e420(void*);

void FUN_14082e590()
{
    if (DAT_145a589e0 != 0)
    {
        FUN_14082e420(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082e590

// @f4 0x14082e5c0
namespace f4m_14082e5c0 {
extern void* DAT_145a589e0;
void FUN_14082e420(void*);

void FUN_14082e5c0()
{
    if (DAT_145a589e0 != 0)
    {
        FUN_14082e420(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082e5c0

// @f4 0x14082e640
namespace f4m_14082e640 {
extern float DAT_143845a70;
extern float DAT_143845a74;
extern float DAT_143845b98;
extern float DAT_143845b9c;
extern float DAT_143845ba0;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class TESCamera
{
public:
    TESCamera();
    virtual ~TESCamera();

    Field<float> unk08;   // 08
    Field<float> unk0c;   // 0c
    Field<float> unk10;   // 10
    Field<float> unk14;   // 14
    Field<float> unk18;   // 18
    Field<uint32_t> unk1c;   // 1c
    Field<uint64_t> unk20;   // 20
    Field<uint64_t> unk28;   // 28
    Field<uint8_t> unk30;   // 30
};

TESCamera::TESCamera() : unk08(DAT_143845a70), unk0c(DAT_143845a74), unk10(DAT_143845b98), unk14(DAT_143845b9c), unk18(DAT_143845ba0), unk1c(0), unk20(0), unk28(0), unk30(1)
{
}
}   // namespace f4m_14082e640

// @f4 0x14082e6b0
namespace f4m_14082e6b0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14082e6b0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At10 {
    uint8_t precedingFields[16];
    volatile long value;
};
class DispatchInterface14082e6b0_2e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d06480[];

void FUN_14082e6b0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d06480);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value231 == 0)) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At10*>(value231)->value));
        if (!(atomicValue321 != 0)) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface14082e6b0_2e*>(value231)->Invoke(1);
        }
    }
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value481 == 0)) {
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value481);
            reinterpret_cast<DispatchInterface14082e6b0_42*>(value481)->Invoke();
        }
    }
}
}   // namespace f4m_14082e6b0

// @f4 0x14082e780
namespace f4m_14082e780 {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};

extern "C" void FUN_140313390_Destructor(void* self);

extern "C" void FUN_14082e780(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace f4m_14082e780

// @f4 0x14082e7c0
namespace f4m_14082e7c0 {
struct RefCounted_14082e7c0 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_14082e7c0(RefCounted_14082e7c0* self, RefCounted_14082e7c0** out)
{
    RefCounted_14082e7c0* old = *out;
    RefCounted_14082e7c0* src = *reinterpret_cast<RefCounted_14082e7c0**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (old != src) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        *out = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(old);
                typedef void (*DtorFn)(RefCounted_14082e7c0*);
                reinterpret_cast<DtorFn>(vt[1])(old);
            }
        }
    }
    return *out != nullptr;
}
}   // namespace f4m_14082e7c0

// @f4 0x14082e810
namespace f4m_14082e810 {
// src: reasoned name. An object with a uint8_t field at +0x30.
struct FieldHolder_u8_30 {
    char unk00[0x30];
    uint8_t field;  // 30
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_14082e810(FieldHolder_u8_30* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_14082e810

// @f4 0x14082e930
namespace f4m_14082e930 {
// Switches the camera to a new state: the current state ends, the camera holds the new one, and that one begins.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 TESCamera.h and BSTSmartPointer.h,
// virtual slots CommonLibF4 does not name are named by their offsets.

// src: CommonLibF4 BSTSmartPointer.h
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

struct InputEvent;
struct ButtonEvent;
struct CharacterEvent;
struct MouseMoveEvent;
struct CursorMoveEvent;
struct ThumbstickEvent;
struct DeviceConnectEvent;
struct KinectEvent;

// src: CommonLibF4 BSInputEventUser.h (the overloads declared in reverse, as there)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                          // 00
    virtual bool ShouldHandleEvent(const InputEvent*);    // 01
    virtual void HandleEvent(const ButtonEvent*);         // 08
    virtual void HandleEvent(const CharacterEvent*);      // 07
    virtual void HandleEvent(const MouseMoveEvent*);      // 06
    virtual void HandleEvent(const CursorMoveEvent*);     // 05
    virtual void HandleEvent(const ThumbstickEvent*);     // 04
    virtual void HandleEvent(const DeviceConnectEvent*);  // 03
    virtual void HandleEvent(const KinectEvent*);         // 02

    bool inputEventHandlingEnabled;                       // 08
};

// src: RTTI (TESCameraState); bases and slots 09/0A after CommonLibF4 TESCamera.h
class TESCameraState :
    public BSIntrusiveRefCounted,   // 10
    public BSInputEventUser         // 00
{
public:
    virtual ~TESCameraState();   // 00
    virtual void Begin();        // 09
    virtual void End();          // 0A
};

// After CommonLibF4 BSTSmartPointer.h; assigning a new object takes it first and then releases the old one, as
// the game's code does (CommonLibF4's reset releases first).
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old) {
            if (ptr) {
                ptr->IncRef();
            }
            _ptr = ptr;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (TESCamera); members after CommonLibF4 TESCamera.h
class TESCamera
{
public:
    void SetCameraState(TESCameraState* state);   // src: F4SE 0.6.23 GameCamera.h

    uint8_t unknown000[0x28];
    BSTSmartPointer<TESCameraState> currentState;   // 28
};

void TESCamera::SetCameraState(TESCameraState* state)
{
    if (currentState.get()) {
        currentState.get()->End();
    }
    currentState = state;
    if (currentState.get()) {
        currentState.get()->Begin();
    }
}
}   // namespace f4m_14082e930

// @f4 0x14082ea60
namespace f4m_14082ea60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d06480[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14082ea60(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d06480;
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m10);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m20 != 0)
    {
        Object3* value3 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value3->vf1();
        }
    }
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
}   // namespace f4m_14082ea60

// @f4 0x14082eb30
namespace f4m_14082eb30 {
extern "C" long _InterlockedIncrement(volatile long*);
extern "C" long _InterlockedDecrement(volatile long*);

// Ref-counted object with attach/detach hooks in its vtable.  src: vtable layout
struct RC {
    virtual void Release(int) = 0;
    virtual void hook01() = 0;
    virtual void hook02() = 0;
    virtual void hook03() = 0;
    virtual void hook04() = 0;
    virtual void hook05() = 0;
    virtual void hook06() = 0;
    virtual void hook07() = 0;
    virtual void hook08() = 0;
    virtual void OnAttach() = 0;
    virtual void OnDetach() = 0;

    void* reserved;
    volatile long refCount;
};

struct Holder {
    void* reserved[5];
    RC* ptr;
};

void FUN_14082eb30(Holder* self, RC** pending) {
    RC* incoming = *pending;
    if (self->ptr) self->ptr->OnDetach();
    if (incoming != self->ptr) {
        RC* old = self->ptr;
        if (incoming) _InterlockedIncrement(&incoming->refCount);
        self->ptr = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Release(1);
    }
    if (self->ptr) self->ptr->OnAttach();
}
}   // namespace f4m_14082eb30

// @f4 0x14082eba0
namespace f4m_14082eba0 {
struct TransformSource;
struct TransformSourceDispatch
{
    void (*destroy)(TransformSource* source, uint32_t flags);
    void (*operations[11])();
    void (*GetOrientation)(TransformSource* source, float* orientation);
    void (*GetPosition)(TransformSource* source, float* position);
};

struct TransformSource
{
    const TransformSourceDispatch* dispatch;
    uint64_t objectState;
    volatile long references;
};

struct TransformSourcePtr
{
    TransformSource* source;

    void Assign(TransformSource* replacement)
    {
        TransformSource* previous = source;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            source = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct TransformFollower
{
    uint8_t controllerState[0x38];
    float orientation[7];
    float position[3];
    uint64_t interpolationState;
    float blend;
    uint8_t trackingState[0x14];
    TransformSourcePtr target;

    void FUN_14082eba0(const TransformSourcePtr& replacement, float weight);
};

void TransformFollower::FUN_14082eba0(const TransformSourcePtr& replacement, float weight)
{
    target.Assign(replacement.source);
    if (target.source)
    {
        target.source->dispatch->GetOrientation(target.source, orientation);
        target.source->dispatch->GetPosition(target.source, position);
    }
    blend = weight;
}
}   // namespace f4m_14082eba0

// @f4 0x14082ef50
namespace f4m_14082ef50 {
class NiMatrix3;
class NiQuaternion;
class TransitionState;
class NiQuaternion {
public:
    void FromRotation(NiMatrix3 const &);
};
class TransitionState {
public:
    static void CorrectQuaternion(NiQuaternion &, NiQuaternion const &);
protected:
    virtual void Begin();
};

extern uint64_t DAT_145b5b6d8;
bool FUN_14082e7c0(uint8_t *, uint8_t *);

inline uint32_t decref_16(int64_t * v1, int64_t * home_10)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*home_10 + 8))(home_10);
    }
    return count;
}

// src: PC_PDB_2019 0x14082ef50
void TransitionState::Begin()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    bool v2;
    int64_t *home_10;

    home_10 = (int64_t *)0x0;
    v2 = FUN_14082e7c0(*(uint8_t **)(self + 0x18),(uint8_t *)&home_10);
    if (v2) {
        ((NiQuaternion *)((uint8_t *)(self + 0x28)))->FromRotation(*(NiMatrix3 const *)((uint8_t *)(home_10 + 6)));
        TransitionState::CorrectQuaternion(*(NiQuaternion *)((uint8_t *)(self + 0x28)), *(NiQuaternion const *)((uint8_t *)(self + 0x38)));
        *(int *)(self + 0x48) = (int)home_10[0x14];
        *(uint32_t *)(self + 0x4c) = *(uint32_t *)((int64_t)home_10 + 0xa4);
        *(int *)(self + 0x50) = (int)home_10[0x15];
        *(uint64_t *)(self + 0x60) = DAT_145b5b6d8;
    }
    if (home_10 != (int64_t *)0x0) {
        v1 = home_10 + 1;
        decref_16(v1, home_10);
    }
    return;
}
}   // namespace f4m_14082ef50

// @f4 0x14082eff0
namespace f4m_14082eff0 {
struct RefCounted_14082eff0 {
    virtual void Release(int flag);
    uint8_t unk08[8];
    volatile long refCount;
};

extern "C" RefCounted_14082eff0** FUN_14082eff0(RefCounted_14082eff0** self, RefCounted_14082eff0** other)
{
    RefCounted_14082eff0* incoming = *other;
    RefCounted_14082eff0* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14082eff0
