// src/f4staging/f4blk_141250000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>

// @f4 0x1412500c0
namespace f4m_1412500c0 {
struct Ref_1412500c0 {
    virtual void Destroy(uint32_t flags);
    uint64_t unk08;
    long refCount;
};

struct Arr_1412500c0 {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        Ref_1412500c0** ptr;
        Ref_1412500c0* inlineBuf[13];
    } data;
    BSTArrayBase base;

    Ref_1412500c0** GetData() {
        return (capacityAndFlags >> 31) ? data.inlineBuf : data.ptr;
    }
};

// src: PC_PDB_2019 0x1412500c0
void FUN_1412500c0(Arr_1412500c0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->GetData()) {
            Ref_1412500c0** it = arr->GetData();
            if (size) {
                size_t i = size;
                do {
                    Ref_1412500c0* p = *it;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref_1412500c0** it = arr->GetData() + index;
    if (count) {
        size_t i = count;
        do {
            Ref_1412500c0* p = *it;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->GetData(), index, index + count, moveCount, sizeof(Ref_1412500c0*));
    arr->base.size -= count;
}
}   // namespace f4m_1412500c0

// @f4 0x1412501e0
namespace f4m_1412501e0 {
struct StackValue
{
    virtual void Destroy(uint32_t deleteFlags);

    void* typeInfo;
    long referenceCount;
};

struct ValueStack
{
    uint32_t storageFlags;
    union
    {
        StackValue** heapValues;
        StackValue* inlineValues[13];
    };
    uint32_t count;

    void FUN_1412501e0();

    StackValue** Data()
    {
        if (storageFlags & 0x80000000)
            return inlineValues;
        return heapValues;
    }
};

void ValueStack::FUN_1412501e0()
{
    uint32_t last = count - 1;
    StackValue* value = Data()[last];
    if (value && _InterlockedDecrement(&value->referenceCount) == 0)
        value->Destroy(1);
    --count;
}
}   // namespace f4m_1412501e0

// @f4 0x1412504e0
namespace f4m_1412504e0 {
// src: PC_PDB_2019 0x1412504e0

struct BSTSmartPointerIntrusiveRefCount {};

class TESCameraState {
public:
    void** vtbl;            // +0
    char pad08[8];          // +8
    volatile long refCount; // +0x10
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr; // +0

    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr) _InterlockedIncrement(&((TESCameraState*)o.ptr)->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) throw()
    {
        T* p = o.ptr;
        T* old = ptr;
        if (p != old)
        {
            if (p) _InterlockedIncrement(&((TESCameraState*)p)->refCount);
            ptr = p;
            if (old && _InterlockedDecrement(&((TESCameraState*)old)->refCount) == 0)
                ((void (**)(void*, int))*(void***)old)[0](old, 1);
        }
        return *this;
    }
    ~BSTSmartPointer() throw() {}
    operator bool() const throw() { return ptr != 0; }
};

class PlayerCameraTransitionState {
public:
    enum InterpolationType { INTERP_LINEAR = 0 };

    char pad00[0x28];                          // +0x00
    unsigned __int64 uiStartTime;              // +0x28
    unsigned int uiDuration;                   // +0x30
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spStartState; // +0x38
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spEndState;   // +0x40
    InterpolationType eInterpolation;          // +0x48
    bool bUpdateStartState;                    // +0x4c
    bool bUpdateEndState;                      // +0x4d

    void SetTargets(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arStartState,
                    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arEndState,
                    unsigned int auiDuration, InterpolationType aeInterpType);
};

void PlayerCameraTransitionState::SetTargets(
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arStartState,
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arEndState,
    unsigned int auiDuration, InterpolationType aeInterpType)
{
    if (!arStartState || !arEndState)
    {
        bUpdateStartState = false;
        bUpdateEndState = false;
        return;
    }

    spStartState = arStartState;
    spEndState = arEndState;

    uiDuration = auiDuration;
    eInterpolation = aeInterpType;
    bUpdateStartState = false;
    bUpdateEndState = false;
}
}   // namespace f4m_1412504e0

// @f4 0x1412505b0
namespace f4m_1412505b0 {
uint64_t FUN_14082e7c0(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1412505b0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141ba94c0(uint64_t, uint64_t);

extern uint32_t DAT_143848c00;
extern uint32_t DAT_143848c04;
extern uint32_t DAT_143848c08;
extern uint32_t DAT_143848c0c;

uint64_t FUN_1412505b0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    outputValue1 = 0;
    const uint64_t callResult271 = FUN_14082e7c0(value61, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = outputValue1;
        const uint64_t callResult481 = FUN_141ba94c0(arg2, (value361 + 0x70));
        const uint64_t value901 = outputValue1;
        if (!(value901 == 0)) {
            const uint32_t atomicValue1001 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value));
            if (!(atomicValue1001 != 0)) {
                const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(value901);
                const uint64_t callResult1091 = reinterpret_cast<DispatchInterface1412505b0_6d*>(value901)->Invoke();
                return callResult1091;
            } else {
                return callResult481;
            }
        } else {
            return callResult481;
        }
    } else {
        const uint32_t value551 = DAT_143848c00;
        *reinterpret_cast<uint32_t*>(arg2) = value551;
        const uint32_t value631 = DAT_143848c04;
        *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value631;
        const uint32_t value721 = DAT_143848c08;
        *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value721;
        const uint32_t value811 = DAT_143848c0c;
        *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value811;
        const uint64_t value901 = outputValue1;
        if (!(value901 == 0)) {
            const uint32_t atomicValue1001 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value));
            if (!(atomicValue1001 != 0)) {
                const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(value901);
                const uint64_t callResult1091 = reinterpret_cast<DispatchInterface1412505b0_6d*>(value901)->Invoke();
                return callResult1091;
            } else {
                return static_cast<uint64_t>(value811);
            }
        } else {
            return static_cast<uint64_t>(value811);
        }
    }
}
}   // namespace f4m_1412505b0

// @f4 0x141250630
namespace f4m_141250630 {
extern "C" bool FUN_14082e7c0(void* self, void** out);
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Vec3_141250630 {
    float x;
    float y;
    float z;
};

struct RefCounted_141250630 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_141250630 {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" void FUN_141250630(Cls_141250630* self, Vec3_141250630* out)
{
    void* result = nullptr;
    bool ok = FUN_14082e7c0(self->unk18, &result);
    void* rc = result;
    if (ok) {
        out->x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa0);
        out->y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa4);
        out->z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rc) + 0xa8);
    } else {
        out->x = DAT_145c08da0;
        out->y = DAT_145c08da4;
        out->z = DAT_145c08da8;
    }
    if (rc != nullptr) {
        RefCounted_141250630* r = reinterpret_cast<RefCounted_141250630*>(rc);
        long count40 = _InterlockedDecrement(&r->refCount);
        if (count40 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_141250630

// @f4 0x141250990
namespace f4m_141250990 {
// Begins the transition: the value at +0x28 takes the value of a global time.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern uint64_t DAT_145b5b6d8;   // a global time

class TESCamera;

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (PlayerCameraTransitionState)
class PlayerCameraTransitionState : public TESCameraState
{
public:
    void FUN_141250990();   // PlayerCameraTransitionState's Begin (src: CommonLibF4 TESCamera.h, slot 09)

    unsigned char unknown020[0x8];
    uint64_t unknown028;   // 028
};

void PlayerCameraTransitionState::FUN_141250990()
{
    unknown028 = DAT_145b5b6d8;
}
}   // namespace f4m_141250990

// @f4 0x1412509a0
namespace f4m_1412509a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1412509a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1412509a0

// @f4 0x1412509c0
namespace f4m_1412509c0 {
extern char DAT_141b45660[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1412509c0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = value2 == 0 ? 0 : DAT_141b45660;
    char* value4 = *reinterpret_cast<char**>(arg1);
    char* value5 = value4 == 0 ? 0 : DAT_141b45660;
    if (value5 == value3) {
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<char**>(value6) = arg1;
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value9 = *reinterpret_cast<char**>(value8);
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace f4m_1412509c0

// @f4 0x141250a00
namespace f4m_141250a00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141250a00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141250a00

// @f4 0x141250a10
namespace f4m_141250a10 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141250a10(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141250a10

// @f4 0x141250a60
namespace f4m_141250a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141250a60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141250a60

// @f4 0x141250ab0
namespace f4m_141250ab0 {
struct TESCamera;

struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;
};

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    void Set(float xVal, float yVal, float zVal) {
        x = xVal;
        y = yVal;
        z = zVal;
    }
};

struct NiPoint2 {
    float x;
    float y;
};

struct BSFixedString;
extern "C" BSFixedString* FUN_141b41ca0(BSFixedString* str);

struct BSFixedString {
    const char* data;

    BSFixedString() {
        FUN_141b41ca0(this);
    }
};

extern "C" const NiQuaternion DAT_143848c00;
extern "C" const NiPoint3 DAT_145c08da0;
extern "C" const NiPoint2 DAT_145c08fd8;
extern "C" float DAT_143805208;
extern "C" float DAT_143805220;

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser() {}

    bool inputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    TESCameraState(TESCamera* cameraPtr, uint32_t stateId)
        : camera(cameraPtr), id(stateId) {}

    TESCamera* camera;
    uint32_t id;
};

// ThirdPersonState::ThirdPersonState  // src: RTTI
class ThirdPersonState : public TESCameraState {
public:
    ThirdPersonState(TESCamera* cameraPtr, uint32_t stateId);

    NiQuaternion rotation;
    NiQuaternion prevRotation;
    NiPoint3 translation;
    NiPoint3 targetPos;
    NiPoint3 overShoulderOffset;
    NiPoint3 posOffsetExpected;
    NiPoint3 posOffsetActual;
    NiPoint3 targetOffset;
    NiPoint3 dampedPos;
    NiPoint3 shoulderOffset;
    NiPoint3 cameraVelocity;
    NiPoint3 lookOffset;
    NiPoint2 freeRotation;
    BSFixedString animatedBoneName;
    void* thirdPersonNode;
    void* cameraNode;
    void* collisionNode;
    void* controllerPtr;
    void* boneNode;
    void* targetNode;
    float savedZoom;
    float f104;
    float f108;
    float f10C;
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    float f124;
    bool b128;
    bool b129;
    bool b12A;
    bool b12B;
    bool b12C;
    bool b12D;
    bool b12E;
    bool b12F;
    bool b130;
};

ThirdPersonState::ThirdPersonState(TESCamera* cameraPtr, uint32_t stateId)
    : TESCameraState(cameraPtr, stateId),
      rotation(DAT_143848c00),
      prevRotation(DAT_143848c00),
      translation(DAT_145c08da0),
      targetPos(DAT_145c08da0),
      posOffsetExpected(DAT_145c08da0),
      posOffsetActual(DAT_145c08da0),
      targetOffset(DAT_145c08da0),
      dampedPos(DAT_145c08da0),
      shoulderOffset(DAT_145c08da0),
      cameraVelocity(DAT_145c08da0),
      lookOffset(DAT_145c08da0),
      freeRotation(DAT_145c08fd8),
      animatedBoneName(),
      thirdPersonNode(nullptr),
      cameraNode(nullptr),
      collisionNode(nullptr),
      controllerPtr(nullptr),
      boneNode(nullptr),
      targetNode(nullptr),
      savedZoom(0.0f),
      f104(FLT_MAX),
      f108(FLT_MAX),
      f10C(FLT_MAX),
      f110(FLT_MAX),
      f114(0.0f),
      f118(0.0f),
      f11C(1.0f),
      f120(0.0f),
      f124(0.0f),
      b128(true),
      b129(false),
      b12A(false),
      b12B(false),
      b12C(false),
      b12D(true),
      b12E(false),
      b12F(false),
      b130(false) {
    overShoulderOffset.Set(DAT_143805208, 0.0f, DAT_143805220);
}
}   // namespace f4m_141250ab0
