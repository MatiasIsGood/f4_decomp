// src/f4staging/f4blk_1411f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x1411fa240
namespace f4m_1411fa240 {
void FUN_1411de820(void* self, void* stream) throw();
void FUN_14001de60(void* stream, void* p) throw();
void* FUN_140d06e20(void* stream, void* buf, uint32_t size, uint32_t align) throw();
void FUN_1408ab020(void* p, void* stream) throw();
void FUN_140e8f110(void* p, void* stream) throw();

struct CombatApproachTargetPathController
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void FUN_1411fa240(void* stream);

    char pad8[0x10];
    char f18[4];
    char f1c[4];
    char f20[4];
    char f24[4];
    char f28[4];
    char f2c[4];
    char pad30[4];
    char f34[4];
};

void CombatApproachTargetPathController::FUN_1411fa240(void* stream)
{
    FUN_1411de820(this, stream);
    FUN_14001de60(stream, f18);
    FUN_140d06e20(stream, f1c, 4, 4);
    FUN_140d06e20(stream, f20, 4, 4);
    FUN_140d06e20(stream, f24, 4, 4);
    FUN_1408ab020(f34, stream);
    FUN_140d06e20(stream, f28, 4, 4);
    FUN_140e8f110(f2c, stream);
}
}   // namespace f4m_1411fa240

// @f4 0x1411fa2e0
namespace f4m_1411fa2e0 {
extern uint32_t DAT_145ad9024, DAT_145ad9020;
extern const char DAT_142d69ad0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatApproachTargetPathController; caches the registered type ID.
uint32_t FUN_1411fa2e0() {
    if (!(DAT_145ad9024 & 1)) {
        DAT_145ad9024 |= 1;
        return DAT_145ad9020 = FUN_14108a550(DAT_142d69ad0);
    }
    return DAT_145ad9020;
}
}   // namespace f4m_1411fa2e0

// @f4 0x1411fa370
namespace f4m_1411fa370 {
extern long DAT_145c08e70;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};

class Actor;

template <class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() : pad10(0) {}
    virtual ~CombatPathController() throw();

    void* pad10;            // 0x10
};

class CombatAimController;

struct NiPointer_CombatAimController
{
    NiPointer_CombatAimController() throw() : p(0) {}
    CombatAimController* p;
};

struct AITimer
{
    AITimer() throw() : a(-FLT_MAX), b(-FLT_MAX) {}
    float a;
    float b;
};

class CombatFollowTargetPathController : public CombatPathController
{
public:
    CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags);
    virtual ~CombatFollowTargetPathController() throw();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x18
    float fDistance;                                                  // 0x1c
    AITimer UpdateTimer;                                              // 0x20
    NiPointer_CombatAimController spAimController;                             // 0x28
    CombatFlagsT<int> Flags;                                          // 0x30
};

// src: PC_PDB_2019 0x1411fa370
CombatFollowTargetPathController::CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags)
    : hTarget(ahTarget), fDistance(afDistance), Flags(aFlags)
{
}
}   // namespace f4m_1411fa370

// @f4 0x1411fa9b0
namespace f4m_1411fa9b0 {
extern void FUN_1411da9a0(void* value);

void FUN_1411fa9b0(void*, void* value)
{
    FUN_1411da9a0(value);
}
}   // namespace f4m_1411fa9b0

// @f4 0x1411faaa0
namespace f4m_1411faaa0 {
// Reference-counted base object.  src: reasoned (lock inc/dec at +8, DeleteThis via vtable slot 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Reference-counting smart pointer.  src: reasoned
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object) {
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

struct SaveGameBuffer;

// A record that is read back from a save buffer.  src: reasoned
struct LoadedRecordData {
    void FUN_1411faaa0(SaveGameBuffer* buffer);

    char base[0x18];
    uint32_t id;
    uint32_t flags;
    char block20[8];
    NiPointer<NiRefObject> object;
    char block30[8];
};

void FUN_1411de820(LoadedRecordData* record, SaveGameBuffer* buffer);
void FUN_14001de60(SaveGameBuffer* buffer, uint32_t* value);
void FUN_140d06e20(SaveGameBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void FUN_140e8f110(void* block, SaveGameBuffer* buffer);
NiRefObject* FUN_14108b190(SaveGameBuffer* buffer);
void FUN_1408ab020(void* block, SaveGameBuffer* buffer);

// Reads the record's fields back from the save buffer.
void LoadedRecordData::FUN_1411faaa0(SaveGameBuffer* buffer)
{
    FUN_1411de820(this, buffer);
    FUN_14001de60(buffer, &id);
    FUN_140d06e20(buffer, &flags, 4, 4);
    FUN_140e8f110(block20, buffer);
    object = FUN_14108b190(buffer);
    FUN_1408ab020(block30, buffer);
}
}   // namespace f4m_1411faaa0

// @f4 0x1411fab30
namespace f4m_1411fab30 {
extern int32_t DAT_145a59530;
extern int32_t DAT_145a5952c;

int32_t FUN_14108a550(const char* name);

int32_t FUN_1411fab30()
{
    int32_t flag = DAT_145a59530;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        DAT_145a59530 = flag;
        int32_t result = FUN_14108a550(name);
        DAT_145a5952c = result;
        return result;
    }
    return DAT_145a5952c;
}
}   // namespace f4m_1411fab30

// @f4 0x1411fab70
namespace f4m_1411fab70 {
__forceinline void accumulate(float& innerSum, float& sqB, float& sqC, float& total, float& sqA, float& thresholdBase, __int64& a0, float& thresholdSq)
{
    innerSum = (float)(sqB + sqC);
    total = (float)(innerSum + sqA);
    thresholdBase = (float)(*(float*)((char*)((__int64)(a0)) + 20));
    thresholdSq = (float)(thresholdBase * thresholdBase);
}

unsigned char FUN_1411fab70(__int64 a0, __int64 a1)
{
    float baseC;
    float baseA;
    float diffB;
    float diffA;
    float diffC;
    float sqA;
    float sqB;
    float sqC;
    float innerSum;
    float total;
    float thresholdBase;
    float thresholdSq;
    unsigned char result;

    baseC = (float)(*(float*)((char*)((__int64)(a0)) + 12));
    baseA = (float)(*(float*)((char*)((__int64)(a0)) + 16));
    {
        float baseB;
        baseB = (float)(*(float*)((char*)((__int64)(a0)) + 8));
        diffB = (float)(baseB - (float)*(float*)((char*)((__int64)(a1)) + 0x10));
    }
    diffA = (float)(baseA - (float)*(float*)((char*)((__int64)(a1)) + 24));
    sqA = (float)(diffA * diffA);
    diffC = (float)(baseC - (float)*(float*)((char*)((__int64)(a1)) + 0x14));
    sqB = (float)(diffB * diffB);
    sqC = (float)(diffC * diffC);
    {
        float& innerSumRef = innerSum;
        float& sqBRef = sqB;
        float& sqCRef = sqC;
        float& totalRef = total;
        float& sqARef = sqA;
        float& thresholdBaseRef = thresholdBase;
        __int64& a0Ref = a0;
        float& thresholdSqRef = thresholdSq;
        innerSumRef = (float)(sqBRef + sqCRef);
        totalRef = (float)(innerSumRef + sqARef);
        thresholdBaseRef = (float)(*(float*)((char*)((__int64)(a0Ref)) + 20));
        thresholdSqRef = (float)(thresholdBaseRef * thresholdBaseRef);
    }
    result = (bool)(total >= thresholdSq);
    return (unsigned char)(result);
}
}   // namespace f4m_1411fab70

// @f4 0x1411fac20
namespace f4m_1411fac20 {
// Growable byte stream: data pointer, capacity and write position.
struct ByteStream
{
    void*    vtable;    // 00
    char*    data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(ByteStream* stream, uint32_t required);

struct Point3
{
    float x, y, z;

    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
};

// A point and a radius, written to a byte stream as four floats.
struct PointRadius
{
    void*  vtable;    // 00
    Point3 position;  // 08
    float  radius;    // 14

    void FUN_1411fac20(ByteStream* stream) const;
};

void PointRadius::FUN_1411fac20(ByteStream* stream) const
{
    Point3 pos = position;
    uint32_t end = stream->size + sizeof(Point3);
    if (end > stream->capacity)
        FUN_140d0a110(stream, end);
    Point3* dst = (Point3*)(stream->data + stream->size);
    dst->x = pos.x;
    dst->y = pos.y;
    dst->z = pos.z;
    stream->size = end;

    float r = radius;
    end = stream->size + sizeof(float);
    if (end > stream->capacity)
        FUN_140d0a110(stream, end);
    *(float*)(stream->data + stream->size) = r;
    stream->size = end;
}
}   // namespace f4m_1411fac20

// @f4 0x1411facd0
namespace f4m_1411facd0 {
extern "C" void FUN_140d06e20(void* self, void* out, uint32_t size, uint32_t count);

extern "C" void FUN_1411facd0(void* self, void* reader)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140d06e20(reader, p + 8, 0xC, 4);
    FUN_140d06e20(reader, p + 0x14, 4, 4);
}
}   // namespace f4m_1411facd0

// @f4 0x1411fad20
namespace f4m_1411fad20 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    float m30;
    float m34;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
    uint8_t pad49[0x7];
    __int64 m50;
    void* m58;
    int m60;
};

float FUN_140d86500(void*);
void FUN_140d89690(void*, void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

Object* FUN_1411fad20(Object* apArg1, void* apArg2, float apArg3)
{
    apArg1->m0 = 0;
    FUN_140d89690(apArg2, &apArg1->m28);
    apArg1->m2c = 0;
    float result2 = FUN_140d86500(apArg2);
    apArg1->m34 = apArg3;
    apArg1->m30 = result2;
    FUN_141b10fd0(&apArg1->m38);
    FUN_141b10d00(&apArg1->m48);
    (&apArg1->m50)[0] = -1;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace f4m_1411fad20

// @f4 0x1411fadb0
namespace f4m_1411fadb0 {
extern "C" void FUN_14000d7d0(void* dst, void* src);

struct Cls_1411fadb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[6];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[0x20];
    uint64_t unk58;
    uint32_t unk60;
};

extern "C" void FUN_1411fadb0(Cls_1411fadb0* self, Cls_1411fadb0* other)
{
    uint64_t* src58 = &other->unk58;
    uint64_t* dst58 = &self->unk58;
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    self->unk28 = other->unk28;
    self->unk30 = other->unk30;
    self->unk2c = other->unk2c;
    self->unk34 = other->unk34;
    FUN_14000d7d0(dst58, src58);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(dst58) + 8) =
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src58) + 8);
}
}   // namespace f4m_1411fadb0

// @f4 0x1411fae30
namespace f4m_1411fae30 {
// Resolves the form id to its object and swaps the object into the intrusive-pointer
// slot at `object`.  src: reasoned name
extern "C" void FUN_140023740(uint32_t* key, void** object);

// Reads the object's measured value.  src: reasoned name
extern "C" float FUN_140db6ec0(void* object);

// Copies the object's current state into the slot; false when there is none.  src: reasoned name
extern "C" bool FUN_1411f91a0(void* object, void* slot);

// Drops whatever the slot holds.  src: reasoned name
extern "C" void FUN_14121d1e0(void* slot);

// The value used when the object is missing.  src: reasoned name
extern "C" const float DAT_142c48d68;

struct RefObject;

// The virtual table of the ref-counted payload.  src: reasoned name
struct RefObjectVtbl {
    void (*unknown0)(RefObject*);  // +0x00
    void (*release)(RefObject*);   // +0x08
};

// The ref-counted payload embedded in the object at +0x20.  src: reasoned name
struct RefObject {
    RefObjectVtbl* vtbl;     // +0x00
    volatile long refCount;  // +0x08
};

// The intrusive-pointer slot the form lookup fills; the resolved object is in the
// first word, the lookup's outgoing pointer in the second.  src: reasoned name
struct ObjectSlot {
    void* object;    // +0x00
    void* previous;  // +0x08
};

// The holder: the current form id, a cached value and a managed slot.  src: reasoned name
struct ValueHolder {
    char pad28[0x28];
    uint32_t formId;      // +0x28
    float value;          // +0x2c
    char pad30[0x58 - 0x30];
    void* slot;           // +0x58
};

// Refreshes the cached value from the object the form id resolves to.
void FUN_1411fae30(ValueHolder* self)
{
    uint32_t key = self->formId;
    ObjectSlot found;
    found.object = NULL;
    FUN_140023740(&key, &found.object);
    void* object = found.object;

    self->value = object != NULL ? FUN_140db6ec0(object) : DAT_142c48d68;

    if (object == NULL || !FUN_1411f91a0(object, &self->slot))
        FUN_14121d1e0(&self->slot);

    if (object != NULL) {
        RefObject* ref = reinterpret_cast<RefObject*>(static_cast<char*>(object) + 0x20);
        long count = _InterlockedDecrement(&ref->refCount);
        if ((count & 0x3ff) == 0)
            ref->vtbl->release(ref);
    }
}
}   // namespace f4m_1411fae30
