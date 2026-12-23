// src/f4staging/f4blk_141c10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1f020
namespace f4m_141c1f020 {
extern uint8_t DAT_142e1d128[];
extern uint32_t DAT_14384aa70;
extern uint32_t DAT_14384aa74;
extern uint32_t DAT_14384aa78;
extern uint32_t DAT_14384aa7c;
void FUN_141c2cc50();

uint64_t * FUN_141c1f020(uint64_t *argument1,int64_t argument2)

{
  FUN_141c2cc50();
  *argument1 = (uint64_t)DAT_142e1d128;
  *(uint32_t *)(argument1 + 3) = DAT_14384aa70;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = DAT_14384aa74;
  *(uint32_t *)(argument1 + 4) = DAT_14384aa78;
  *(uint32_t *)((int64_t)argument1 + 0x24) = DAT_14384aa7c;
  argument1[5] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  *(uint32_t *)(argument1 + 6) = 0;
  return argument1;
}
}   // namespace f4m_141c1f020

// @f4 0x141c1f090
namespace f4m_141c1f090 {
// Vtable stamped into a fresh color interpolator.  src: RTTI (??_7NiColorInterpolator@@6B@)
extern "C" char DAT_142e1d128;

extern "C" void FUN_141c2cc50(void* self, void* arg);

// src: RTTI (NiColorInterpolator). Source descriptor for the four color keys.
struct NiColorSource {
    uint32_t keys[4];       // 0x00
};

// src: RTTI (NiColorInterpolator). 0x08..0x17 is owned by the interpolator base.
struct NiColorInterpolator {
    void* vtable;           // 0x00
    uint8_t base[0x10];     // 0x08
    uint32_t keys[4];       // 0x18
    uint64_t z28;           // 0x28
    uint32_t z30;           // 0x30
};

// Constructs a color interpolator from a source descriptor.  src: RTTI
void* NiColorInterpolatorCtor(void* self, NiColorSource* src)
{
    NiColorInterpolator* obj = (NiColorInterpolator*)self;
    FUN_141c2cc50(self, src);
    obj->vtable = &DAT_142e1d128;
    obj->keys[0] = src->keys[0];
    obj->keys[1] = src->keys[1];
    obj->keys[2] = src->keys[2];
    obj->keys[3] = src->keys[3];
    obj->z28 = 0;
    obj->z30 = 0;
    return self;
}
}   // namespace f4m_141c1f090

// @f4 0x141c1f250
namespace f4m_141c1f250 {
// Always true (a trivial override).
bool FUN_141c1f250()
{
    return true;
}
}   // namespace f4m_141c1f250

// @f4 0x141c1f260
namespace f4m_141c1f260 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f260_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_141c1f260(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c1f260_2a*>(value131)->Invoke();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value621;
    return value621;
}
}   // namespace f4m_141c1f260

// @f4 0x141c1f2c0
namespace f4m_141c1f2c0 {
// NiColorInterpolator is not yet in the shared headers; declare only what this
// function needs. RTTI places this member at virtual slot 60.
class NiColorInterpolator {
public:
    virtual int FUN_141c1f2c0();
};

// Constant predicate: always reports true.
int NiColorInterpolator::FUN_141c1f2c0()
{
    return 1;
}
}   // namespace f4m_141c1f2c0

// @f4 0x141c1f2d0
namespace f4m_141c1f2d0 {
// Returns the key count of the interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t FUN_141c1f2d0(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::FUN_141c1f2d0(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->numKeys;
}
}   // namespace f4m_141c1f2d0

// @f4 0x141c1f2f0
namespace f4m_141c1f2f0 {
// Returns the key type of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t FUN_141c1f2f0(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::FUN_141c1f2f0(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->interpolation;
}
}   // namespace f4m_141c1f2f0

// @f4 0x141c1f310
namespace f4m_141c1f310 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_141c1f310()
{
    return 3;
}
}   // namespace f4m_141c1f310

// @f4 0x141c1f320
namespace f4m_141c1f320 {
// Returns the key array of the interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void* FUN_141c1f320(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void* NiColorInterpolator::FUN_141c1f320(uint16_t channel) const
{
    if (data == NULL)
        return NULL;
    return data->keys;
}
}   // namespace f4m_141c1f320

// @f4 0x141c1f340
namespace f4m_141c1f340 {
// Returns the size of one key of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint8_t FUN_141c1f340(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint8_t NiColorInterpolator::FUN_141c1f340(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->keySize;
}
}   // namespace f4m_141c1f340

// @f4 0x141c1f510
namespace f4m_141c1f510 {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// Makes a color data's keys cover a time range.
void FUN_141c1e930(NiColorData* data, float start, float end);

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void FUN_141c1f510(float start, float end);

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void NiColorInterpolator::FUN_141c1f510(float start, float end)
{
    if (data)
        FUN_141c1e930(data, start, end);
}
}   // namespace f4m_141c1f510

// @f4 0x141c1f5f0
namespace f4m_141c1f5f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c1ef40();

void FUN_141c1f5f0(void)
{
    FUN_141c1ef40();
    return;
}
}   // namespace f4m_141c1f5f0

// @f4 0x141c1f600
namespace f4m_141c1f600 {
// A ref-counted object whose second virtual slot runs when the count hits zero.
struct RefCounted {
    virtual void reserveSlot() {}
    virtual void onReleased() {}
    volatile long refCount;  // offset 8: vptr(8) then refCount(8)
};

// The owning object stores the ref-counted pointer at offset 0x28.
struct RefOwner {
    unsigned char pad[0x28];
    RefCounted* ref;
};

extern "C" void FUN_141c2c9d0(void* owner);

void FUN_141c1f600(RefOwner* self)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0) {
        ref->onReleased();
    }
    FUN_141c2c9d0(self);
}
}   // namespace f4m_141c1f600

// @f4 0x141c1f630
namespace f4m_141c1f630 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c1f630(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c1f630

// @f4 0x141c1f680
namespace f4m_141c1f680 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void FUN_141c2c9d0(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiColorInterpolatorMemberRef {
public:
    virtual ~NiColorInterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiColorInterpolator@@); the reference it holds at +0x28
struct NiColorInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiColorInterpolatorMemberRef* member;  // 28
};

// src: RTTI (slot 0 of NiColorInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiColorInterpolatorDtorView* object, unsigned int flags)
{
    NiColorInterpolatorMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141c2c9d0(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c1f680

// @f4 0x141c1f750
namespace f4m_141c1f750 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a8a0;

class NiColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorInterpolator::GetRTTI() const
{
    return &DAT_145c0a8a0;
}
}   // namespace f4m_141c1f750

// @f4 0x141c1f760
namespace f4m_141c1f760 {
struct RefObject_141c1f760 {
    void* vtable;
    long refCount;
};

struct RefHolder_141c1f760 {
    uint8_t unk00[0x28];
    RefObject_141c1f760* object;
};

void FUN_141c1f760(RefHolder_141c1f760* holder, RefObject_141c1f760* incoming)
{
    RefObject_141c1f760* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject_141c1f760*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}
}   // namespace f4m_141c1f760

// @f4 0x141c1f790
namespace f4m_141c1f790 {
extern "C" bool FUN_141c2bd50(void* self, float time, void* target, float& value);
// src: PC_PDB_2019 0x141c1f790
bool FUN_141c1f790(void* self, float time, void* target, float& value) { return FUN_141c2bd50(self, time, target, value); }
}   // namespace f4m_141c1f790

// @f4 0x141c1f7a0
namespace f4m_141c1f7a0 {
void FUN_141c2bd70();

void FUN_141c1f7a0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c1f7a0

// @f4 0x141c1f7b0
namespace f4m_141c1f7b0 {
void FUN_141c2bd90();

void FUN_141c1f7b0(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c1f7b0

// @f4 0x141c1f7c0
namespace f4m_141c1f7c0 {
void FUN_141c2bd60();

void FUN_141c1f7c0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c1f7c0

// @f4 0x141c1f7d0
namespace f4m_141c1f7d0 {
void FUN_141c2bd40();

void FUN_141c1f7d0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c1f7d0

// @f4 0x141c1f7e0
namespace f4m_141c1f7e0 {
uint64_t FUN_141c1b5f0();
uint64_t FUN_141b94c30(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f7e0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c1f7e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = FUN_141c1b5f0();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value291 == 0)) {
        const uint64_t callResult411 = FUN_141b94c30(value291, arg3);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
        if (!(value461 == callResult411)) {
            if (!(callResult411 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult411)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x48) = callResult411;
            if (!(value461 == 0)) {
                const uint32_t atomicValue731 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value461)->value));
                if (!(atomicValue731 != 0)) {
                    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value461);
                    const uint64_t callResult821 = reinterpret_cast<DispatchInterface141c1f7e0_52*>(value461)->Invoke();
                    return callResult821;
                } else {
                    return callResult411;
                }
            } else {
                return callResult411;
            }
        } else {
            return callResult411;
        }
    } else {
        return callResult241;
    }
}
}   // namespace f4m_141c1f7e0

// @f4 0x141c1f850
namespace f4m_141c1f850 {
// Reads a single-interpolator controller: its base class's data, then the link to its interpolator.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    // NiRefObject's reference count (src: CommonLibF4 NiRefObject.h).
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
    unsigned char unknown00C[0x4];
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

class NiStream
{
public:
    NiObject* FUN_141bba130();   // the next linked object of the stream being loaded
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiObject
{
public:
    void FUN_141c1b600(NiStream& stream);   // NiInterpController::LoadBinary, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiInterpController
{
public:
    void FUN_141c1f850(NiStream& stream);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;
};

void NiSingleInterpController::FUN_141c1f850(NiStream& stream)
{
    NiInterpController::FUN_141c1b600(stream);
    interpolator = static_cast<NiInterpolator*>(stream.FUN_141bba130());
}
}   // namespace f4m_141c1f850

// @f4 0x141c1f8b0
namespace f4m_141c1f8b0 {
void FUN_141c1b610();

void FUN_141c1f8b0(void)
{
    FUN_141c1b610();
    return;
}
}   // namespace f4m_141c1f8b0

// @f4 0x141c1f8c0
namespace f4m_141c1f8c0 {
struct SceneObject;
struct UpdateContext;

typedef void (*UpdateCallback)(SceneObject* object, UpdateContext* context);

struct SceneDispatch
{
    void (*objectOperations[29])();
    UpdateCallback update;
};

struct SceneObject
{
    const SceneDispatch* dispatch;
    uint8_t objectState[0x40];
    SceneObject* attachedObject;
};

bool FUN_141c1b620(SceneObject* object, UpdateContext* context);

bool FUN_141c1f8c0(SceneObject* object, UpdateContext* context)
{
    const bool updated = FUN_141c1b620(object, context);
    if (!updated)
    {
        return updated;
    }
    SceneObject* attached = object->attachedObject;
    if (attached)
    {
        attached->dispatch->update(attached, context);
    }
    return true;
}
}   // namespace f4m_141c1f8c0

// @f4 0x141c1f910
namespace f4m_141c1f910 {
class NiStream_141c1f910
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual bool Process(void* object);   // 0x58
};

// src: RTTI (NiSingleInterpController, virtual slot 30)
class NiSingleInterpController
{
public:
    char pad00[0x48];
    void* interpolator;   // 0x48

    bool FUN_141c1f910(NiStream_141c1f910* stream);
};

void FUN_141c1b630(NiSingleInterpController* controller, NiStream_141c1f910* stream);

// Runs the base step for the stream, then hands the interpolator to the stream.
bool NiSingleInterpController::FUN_141c1f910(NiStream_141c1f910* stream)
{
    FUN_141c1b630(this, stream);
    return stream->Process(interpolator);
}
}   // namespace f4m_141c1f910

// @f4 0x141c1f950
namespace f4m_141c1f950 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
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
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiInterpolator* interpolator;  // 48
};

bool FUN_141c1b640(NiSingleInterpController* controller, NiSingleInterpController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiSingleInterpController) and RTTI. Equal when the base is equal and
// both hold an equal interpolator, or neither holds one.
bool IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other)
{
    if (!FUN_141c1b640(controller, other)) {
        return false;
    }
    if ((controller->interpolator && !other->interpolator) || (!controller->interpolator && other->interpolator)) {
        return false;
    }
    if (controller->interpolator && !controller->interpolator->IsEqual(other->interpolator)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c1f950

// @f4 0x141c1f9c0
namespace f4m_141c1f9c0 {
// NiSingleInterpController virtual slot 50: reports a fixed affirmative result.
int FUN_141c1f9c0()
{
    return 1;
}
}   // namespace f4m_141c1f9c0

// @f4 0x141c1f9d0
namespace f4m_141c1f9d0 {
// NiSingleInterpController virtual slot 51 (src: RTTI): default stub returning zero.
int FUN_141c1f9d0()
{
    return 0;
}
}   // namespace f4m_141c1f9d0

// @f4 0x141c1f9e0
namespace f4m_141c1f9e0 {
// src: RTTI — virtual slot 52 of NiSingleInterpController: returns 0.
int FUN_141c1f9e0(void) { return 0; }
}   // namespace f4m_141c1f9e0

// @f4 0x141c1f9f0
namespace f4m_141c1f9f0 {
// The index of a single-interpolator controller's interpolator by name: 0 when the name is its target's, else the
// invalid index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint16_t DAT_142e1cc04;   // the invalid interpolator index

// Private stand-ins until include/ has the types; fields after CommonLibF4 BSFixedString.h, NiObjectNET.h and
// NiTimeController.h.
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }

    const char* _data;
};

// src: RTTI (NiObjectNET)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown008[0x8];
    BSFixedString name;
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    virtual ~NiSingleInterpController();
    uint16_t FUN_141c1f9f0(const BSFixedString& id) const;

    unsigned char unknown008[0x30];
    NiObjectNET* target;
};

uint16_t NiSingleInterpController::FUN_141c1f9f0(const BSFixedString& id) const
{
    if (target->name == id)
        return 0;
    return DAT_142e1cc04;
}
}   // namespace f4m_141c1f9f0

// @f4 0x141c1fa10
namespace f4m_141c1fa10 {
// NiSingleInterpController virtual function slot 54; only the field read below is known.
class NiSingleInterpController {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;

    void* FUN_141c1fa10();
};

static_assert(offsetof(NiSingleInterpController, unk48) == 0x48, "field offset");

void* NiSingleInterpController::FUN_141c1fa10()
{
    return unk48;
}
}   // namespace f4m_141c1fa10

// @f4 0x141c1fa20
namespace f4m_141c1fa20 {
// Sets the controller's interpolator (any index): a reference-counted pointer assignment.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    // src: CommonLibF4 NiRefObject.h
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;   // 008
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h), assigned from a plain pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); the interpolator field as the
// NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiObject
{
public:
    void FUN_141c1fa20(NiInterpolator* value, uint16_t index);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;   // 048
};

void NiSingleInterpController::FUN_141c1fa20(NiInterpolator* value, uint16_t index)
{
    interpolator = value;
}
}   // namespace f4m_141c1fa20

// @f4 0x141c1fa60
namespace f4m_141c1fa60 {
struct Target_141c1fa60;

class NiSingleInterpController
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void FUN_141c1fa60();           // slot 56

    bool IsFlagged() const { return flagged; }

    void FUN_141c1b650();

    char pad08[0x10 - 0x8];
    uint16_t flagBits : 5;          // 0x10
    uint16_t flagged : 1;
    uint16_t flagRest : 10;
    char pad12[0x1c - 0x12];
    float startTime;                // 0x1c
    float endTime;                  // 0x20
    char pad24[0x48 - 0x24];
    Target_141c1fa60* target;       // 0x48
};

void FUN_141c2be10(Target_141c1fa60* target, float* start, float* end, bool flag);

void NiSingleInterpController::FUN_141c1fa60()
{
    if (!IsFlagged())
    {
        FUN_141c1b650();
        if (target)
            FUN_141c2be10(target, &startTime, &endTime, true);
    }
}
}   // namespace f4m_141c1fa60

// @f4 0x141c1fab0
namespace f4m_141c1fab0 {
// Makes the controller's interpolator cover a time range, when it has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8(float start, float end);
};

class NiObjectNET;

// src: RTTI (NiTimeController); fields after CommonLibF4 NiTimeController.h and NiFlags.h
class NiTimeController : public NiObject
{
public:
    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
    unsigned char unknown040[0x8];
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiTimeController
{
};

// src: RTTI (NiSingleInterpController); the interpolator field as the NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiInterpController
{
public:
    void FUN_141c1fab0(float start, float end);

    NiInterpolator* interpolator;   // 048
};

void NiSingleInterpController::FUN_141c1fab0(float start, float end)
{
    if (interpolator)
        interpolator->unknown1A8(start, end);
}
}   // namespace f4m_141c1fab0

// @f4 0x141c1fad0
namespace f4m_141c1fad0 {
// Finishes cloning a single-interpolator controller: its base class's part, then its interpolator.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void FUN_141ba6f70(NiCloningProcess& cloning);   // NiTimeController::ProcessClone, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiTimeController
{
public:
    void FUN_141c1fad0(NiCloningProcess& cloning);

    unsigned char unknown010[0x38];
    NiInterpolator* interpolator;
};

void NiSingleInterpController::FUN_141c1fad0(NiCloningProcess& cloning)
{
    NiTimeController::FUN_141ba6f70(cloning);
    if (interpolator)
        interpolator->ProcessClone(cloning);
}
}   // namespace f4m_141c1fad0

// @f4 0x141c1fb10
namespace f4m_141c1fb10 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142e1d368[];
void FUN_141c1b820(Object* apThis);

Object* FUN_141c1fb10(Object* apThis)
{
	FUN_141c1b820(apThis);
	apThis->pVtable = DAT_142e1d368;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141c1fb10

// @f4 0x141c1fb40
namespace f4m_141c1fb40 {
// Whether the controller's target is of a type it can control, by its virtual at +0x1F8.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

class NiObjectNET;

// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); slots after NiObject's
// by their vtable offset; the target field after CommonLibF4 NiTimeController.h
class NiSingleInterpController : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual bool FUN_141c1fb40() const;
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual bool unknown1F8(NiObjectNET* object) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

bool NiSingleInterpController::FUN_141c1fb40() const
{
    return unknown1F8(target);
}
}   // namespace f4m_141c1fb40

// @f4 0x141c1fb50
namespace f4m_141c1fb50 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x48];
    RefCounted* refCounted;
};

void FUN_141ba6950(Owner* object);

void FUN_141c1fb50(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    FUN_141ba6950(object);
}
}   // namespace f4m_141c1fb50

// @f4 0x141c1fb80
namespace f4m_141c1fb80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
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
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiInterpolator* interpolator;  // 48
};

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: the reference count at +8)
struct InterpolatorRefCount {
    void* vtable;
    volatile long refCount;  // 08
};

// src: RTTI (slot 0 of NiSingleInterpController's vtable: its scalar deleting destructor, written out). Releases the
// interpolator (NiPointer at +0x48: DeleteThis, slot 1, at zero), runs NiInterpController's destructor, and returns
// the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSingleInterpController* object, unsigned int flags)
{
    NiInterpolator* interpolator = object->interpolator;
    if (interpolator && _InterlockedDecrement(&reinterpret_cast<InterpolatorRefCount*>(interpolator)->refCount) == 0) {
        interpolator->Unk01();
    }
    FUN_141ba6950(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c1fb80

// @f4 0x141c1fbf0
namespace f4m_141c1fbf0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a8b0;

class NiSingleInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSingleInterpController::GetRTTI() const
{
    return &DAT_145c0a8b0;
}
}   // namespace f4m_141c1fbf0

// @f4 0x141c1fc00
namespace f4m_141c1fc00 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern float DAT_14384a538;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern unsigned int DAT_145c0a848;
extern unsigned int DAT_145c0a84c;
extern unsigned int DAT_145c0a850;
extern unsigned int DAT_145c0a854;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_interpolatorState[8];
};

class NiTransformData : public NiObject
{
};

class NiTransformInterpolator;
extern "C" void FUN_141c1fd40(NiTransformInterpolator* source, NiTransformInterpolator* clone,
    NiCloningProcess& kCloning);

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiTransformInterpolator() : NiKeyBasedInterpolator()
    {
        m_afRotation[0] = DAT_14384a538;
        m_afRotation[1] = DAT_14384a53c;
        m_afRotation[2] = DAT_14384a540;
        m_uiRotationW = DAT_145c0a848;
        m_auiTranslate[0] = DAT_145c0a84c;
        m_auiTranslate[1] = DAT_145c0a850;
        m_auiTranslate[2] = DAT_145c0a854;
        m_spData = nullptr;
        m_uiIndices = 0;
        m_usLastScaleIdx = 0;
        m_bPose = 0;
        *reinterpret_cast<unsigned int*>(&m_afRotation[0]) = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_auiTranslate[0]) = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_fScale) = 0xff7fffff;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_afRotation[3];
    unsigned int m_uiRotationW;
    unsigned int m_auiTranslate[3];
    float m_fScale;
    NiTransformData* m_spData;
    unsigned int m_uiIndices;
    unsigned short m_usLastScaleIdx;
    unsigned char m_bPose;
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

// src: PC_PDB_2019 0x141c1fc00
NiObject* NiTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiTransformInterpolator* clone = new NiTransformInterpolator;
    FUN_141c1fd40(this, clone, kCloning);
    return clone;
}
}   // namespace f4m_141c1fc00

// @f4 0x141c1fd40
namespace f4m_141c1fd40 {
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiTransformInterpolator;
struct NiTransformData;

class NiKeyBasedInterpolator
{
public:
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiTransformInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    NiPointer<NiTransformData> m_spData;
    uint16_t m_usLastTransIdx;
    uint16_t m_usLastRotIdx;
    uint16_t m_usLastScaleIdx;
};

struct NiTransformData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c1fd40 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiTransformInterpolator::CopyMembers(NiTransformInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::FUN_141c2c970(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->unknown024 = this->unknown024;
    dest->unknown028 = this->unknown028;
    dest->unknown02c = this->unknown02c;
    dest->unknown030 = this->unknown030;
    dest->unknown034 = this->unknown034;
    dest->m_spData = this->m_spData;
    dest->m_usLastTransIdx = this->m_usLastTransIdx;
    dest->m_usLastRotIdx = this->m_usLastRotIdx;
    dest->m_usLastScaleIdx = this->m_usLastScaleIdx;
}
}   // namespace f4m_141c1fd40

// @f4 0x141c1fe90
namespace f4m_141c1fe90 {
void FUN_141c2c990();

void FUN_141c1fe90(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c1fe90

// @f4 0x141c1fea0
namespace f4m_141c1fea0 {
// Registers a transform interpolator with the stream: its base class's objects, then its transform data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool FUN_141c2c9a0(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    bool FUN_141c1fea0(NiStream& stream);

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

bool NiTransformInterpolator::FUN_141c1fea0(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::FUN_141c2c9a0(stream))
        return false;
    if (data)
        data->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c1fea0

// @f4 0x141c1fef0
namespace f4m_141c1fef0 {
// Writes a transform interpolator: its base class's data, its constant transform, then a link to its data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void FUN_141c2c9b0(NiStream& stream);   // NiKeyBasedInterpolator::SaveBinary, the base class's own
};

// The transform the interpolator holds when it has no keys (NifTools nif.xml: NiQuatTransform).
class NiQuatTransform
{
public:
    void FUN_141c1c050(NiStream& stream);

    unsigned char unknown000[0x20];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
};

// src: RTTI (NiTransformInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void FUN_141c1fef0(NiStream& stream);

    unsigned char unknown010[0x8];
    NiQuatTransform transform;
    NiTransformData* data;
};

void NiTransformInterpolator::FUN_141c1fef0(NiStream& stream)
{
    NiKeyBasedInterpolator::FUN_141c2c9b0(stream);
    transform.FUN_141c1c050(stream);
    stream.SaveLinkID(data);
}
}   // namespace f4m_141c1fef0

// @f4 0x141c1ff30
namespace f4m_141c1ff30 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class TransformInterpData {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual bool IsEqual(TransformInterpData* other);  // slot 31
};

// src: modding community (NiQuatTransform)
struct TransformInterpValue {
    uint8_t storage[0x20];
};

bool FUN_141c20d60(const TransformInterpValue* value, const TransformInterpValue* other);  // NiQuatTransform::operator!=

// src: RTTI (.?AVNiTransformInterpolator@@, a NiKeyBasedInterpolator); fields from this function, names from the
// modding community (Gamebryo)
struct TransformInterpolatorEqualView {
    void* vtable;
    void* unk08;
    void* unk10;
    TransformInterpValue transformValue;  // 18
    TransformInterpData* data;            // 38
};

bool FUN_141c2c9c0(TransformInterpolatorEqualView* interpolator, TransformInterpolatorEqualView* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiTransformInterpolator) and RTTI. Equal when the
// base part, the stored transform and the data (both or neither, and then equal) agree.
bool IsEqual(TransformInterpolatorEqualView* interpolator, TransformInterpolatorEqualView* other)
{
    if (!FUN_141c2c9c0(interpolator, other)) {
        return false;
    }
    if (FUN_141c20d60(&interpolator->transformValue, &other->transformValue)) {
        return false;
    }
    if ((interpolator->data && !other->data) || (!interpolator->data && other->data)) {
        return false;
    }
    if (interpolator->data && !interpolator->data->IsEqual(other->data)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c1ff30
