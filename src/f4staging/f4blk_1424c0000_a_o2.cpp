// src/f4staging/f4blk_1424c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1424ca620
namespace f4m_1424ca620 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& q) { x=q.x; y=q.y; z=q.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }
    float UnitizeGetLength();
};
class BSNavmeshMath
{
public:
    static float CalculateTriangleNormalAndArea(const NiPoint3&, const NiPoint3&, const NiPoint3&, NiPoint3&);
};

// src: PC_PDB_2019 0x1424ca620
float BSNavmeshMath::CalculateTriangleNormalAndArea(const NiPoint3& arP0, const NiPoint3& arP1,
                                                    const NiPoint3& arP2, NiPoint3& arOUTNormal)
{
    const NiPoint3 edge1 = arP1 - arP0;
    const NiPoint3 edge2 = arP2 - arP0;
    arOUTNormal = edge1.Cross(edge2);
    return arOUTNormal.UnitizeGetLength() * 0.5f;
}
}   // namespace f4m_1424ca620

// @f4 0x1424caa90
namespace f4m_1424caa90 {
class BSNavmeshMath {
public:
    static void Intersect2(float const* const aV0, float const* const aV1, float const* const aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float* apIsect0, float* apIsect1, float* const aIntersection0, float* const aIntersection1);
};

void BSNavmeshMath::Intersect2(float const* const aV0, float const* const aV1, float const* const aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float* apIsect0, float* apIsect1, float* const aIntersection0, float* const aIntersection1)
{
    // src: reasoned (Moller tri-tri isect macro)
    float diff[3];
    float tmp = afD0 / (afD0 - afD1);
    diff[0] = aV1[0] - aV0[0];
    diff[1] = aV1[1] - aV0[1];
    diff[2] = aV1[2] - aV0[2];
    *apIsect0 = afVp0 + (afVp1 - afVp0) * tmp;
    diff[0] *= tmp; diff[1] *= tmp; diff[2] *= tmp;
    aIntersection0[0] = diff[0] + aV0[0];
    aIntersection0[1] = diff[1] + aV0[1];
    aIntersection0[2] = diff[2] + aV0[2];
    tmp = afD0 / (afD0 - afD2);
    diff[0] = aV2[0] - aV0[0];
    diff[1] = aV2[1] - aV0[1];
    diff[2] = aV2[2] - aV0[2];
    *apIsect1 = afVp0 + (afVp2 - afVp0) * tmp;
    diff[0] *= tmp; diff[1] *= tmp; diff[2] *= tmp;
    aIntersection1[0] = diff[0] + aV0[0];
    aIntersection1[1] = diff[1] + aV0[1];
    aIntersection1[2] = diff[2] + aV0[2];
}
}   // namespace f4m_1424caa90

// @f4 0x1424cac60
namespace f4m_1424cac60 {
extern void FUN_142488da0(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1424cac60 {
public:
    char pad1[0x2B];        // Q4 debt (0x00-0x2A)
    uint8_t f2b;            // +0x2b
    char pad2[4];           // Q4 debt (0x2c-0x2f)
    uint64_t f30;           // +0x30

    Cls1424cac60* FUN_1424cac60();
};

Cls1424cac60* Cls1424cac60::FUN_1424cac60()
{
    FUN_142488da0(this);
    f30 = 0;
    f2b = 0;
    return this;
}
}   // namespace f4m_1424cac60

// @f4 0x1424cac90
namespace f4m_1424cac90 {
extern "C" void FUN_142488de0(void* self, void* other);

struct RefCounted_1424cac90 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Obj_1424cac90 {
    uint8_t unk00[0x30];
    RefCounted_1424cac90* ptr30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Obj_1424cac90* FUN_1424cac90(Obj_1424cac90* self, Obj_1424cac90* other)
{
    FUN_142488de0(self, other);
    self->ptr30 = other->ptr30;
    if (other->ptr30 != nullptr) {
        _InterlockedIncrement(&other->ptr30->refCount);
    }
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    self->unk40 = other->unk40;
    return self;
}
}   // namespace f4m_1424cac90

// @f4 0x1424cace0
namespace f4m_1424cace0 {
extern "C" void FUN_142488de0(void* self);

struct Sub_1424cace0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Cls_1424cace0 {
    uint8_t unk00[0x2B];
    uint8_t unk2b;
    uint8_t unk2c[0x04];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Cls_1424cace0* FUN_1424cace0(Cls_1424cace0* self, void* a2, Sub_1424cace0* src)
{
    FUN_142488de0(self);
    uint32_t v0 = src->unk00;
    self->unk30 = nullptr;
    self->unk38 = v0;
    uint32_t v1 = src->unk04;
    self->unk3c = v1;
    uint32_t v2 = src->unk08;
    self->unk40 = v2;
    self->unk2b = 0;
    return self;
}
}   // namespace f4m_1424cace0

// @f4 0x1424cad30
namespace f4m_1424cad30 {
struct Object_1424cad30 {
    uint8_t field00[0x30];
};

struct Object2_1424cad30 {
    virtual void unk00();
    virtual void unk08();
    uint32_t refCount;
};

struct RefCountedPtr_1424cad30 {
    Object2_1424cad30* object;
};

struct Message_1424cad30 {
    uint8_t field00[0x2b];
    uint8_t unk2b;
    uint8_t unk2c[4];
    RefCountedPtr_1424cad30 door;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

struct Vec3_1424cad30 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void FUN_142488de0(Object_1424cad30* self, const Object_1424cad30* other);
void FUN_141b0f450(void* lock, int* state);
void* FUN_141b0efd0(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
Object2_1424cad30* FUN_142534da0(Object2_1424cad30* self, const RefCountedPtr_1424cad30* source);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

Message_1424cad30* FUN_1424cad30(Message_1424cad30* self, const Object_1424cad30* location, const RefCountedPtr_1424cad30* door, const Vec3_1424cad30* position)
{
    FUN_142488de0(reinterpret_cast<Object_1424cad30*>(self), location);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* owner = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    Object2_1424cad30* created = owner ? FUN_142534da0(reinterpret_cast<Object2_1424cad30*>(owner), door) : 0;

    self->door.object = created;
    if (created)
        _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));

    self->unk38 = position->x;
    self->unk3c = position->y;
    self->unk40 = position->z;

    uint8_t* flagSlot = &self->unk2b;
    *flagSlot = 0;

    return self;
}
}   // namespace f4m_1424cad30

// @f4 0x1424cadd0
namespace f4m_1424cadd0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct ObjectPointer
{
    NiRefObject* object;
};

struct RecordBase
{
    uint32_t unk00;          // 00
    uint32_t unk04;          // 04
    uint32_t unk08;          // 08
    uint64_t unk10;          // 10
    uint64_t unk18;          // 18
    ObjectPointer unk20;     // 20
    uint16_t unk28;          // 28
    uint8_t unk2A;           // 2A
    uint8_t unk2B;           // 2B
};

// Copy constructor of the base record.
RecordBase* FUN_142488de0(RecordBase* self, const RecordBase& other);

struct PlacedRecord : RecordBase
{
    ObjectPointer object;  // 30
    NiPoint3 position;     // 38

    PlacedRecord* FUN_1424cadd0(const RecordBase& base, const ObjectPointer& source, const NiPoint3& point);
};

// Builds the record from a base record, a counted object reference and a position.
PlacedRecord* PlacedRecord::FUN_1424cadd0(const RecordBase& base, const ObjectPointer& source, const NiPoint3& point)
{
    FUN_142488de0(this, base);
    object.object = source.object;
    if (source.object)
        _InterlockedIncrement(&source.object->refCount);
    position.x = point.x;
    position.y = point.y;
    position.z = point.z;
    unk2B = 0;
    return this;
}
}   // namespace f4m_1424cadd0

// @f4 0x1424cae30
namespace f4m_1424cae30 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void FUN_1424cae30();
};

void FUN_1424891c0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1424cae30()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1424891c0(this);
}
}   // namespace f4m_1424cae30

// @f4 0x1424cae70
namespace f4m_1424cae70 {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* data);
};

struct NiPoint3
{
    float x; // +0x38
    float y; // +0x3c
    float z; // +0x40

    void Read(BSPathingStreamRead& arStream)
    {
        arStream.Read(&x);
        arStream.Read(&y);
        arStream.Read(&z);
    }
};

struct BSPathingNode
{
    char pad0[0x30];
    void* spActionAtNode; // +0x30
    NiPoint3 Tangent; // +0x38

    void Read(BSPathingStreamRead& arStream);
};

void FUN_14248b130(BSPathingNode* self, BSPathingStreamRead& arStream);
void FUN_140f2fae0(BSPathingStreamRead& arStream, void*& spActionAtNode);

void BSPathingNode::Read(BSPathingStreamRead& arStream)
{
    FUN_14248b130(this, arStream);
    Tangent.Read(arStream);
    return FUN_140f2fae0(arStream, spActionAtNode);
}
}   // namespace f4m_1424cae70

// @f4 0x1424caee0
namespace f4m_1424caee0 {
class SaveStream {
public:
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteUInt32(uint32_t value);
};

class SavedChild {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual uint32_t GetSaveType();
    virtual void Save(SaveStream* stream);
};

struct SavedVector {
    void FUN_1424caee0(SaveStream* stream);

    uint8_t unk00[0x30];
    SavedChild* child;
    float x;
    float y;
    float z;
};

void FUN_14248b260(SavedVector* object, SaveStream* stream);

// Saves the base part, the three components, then the child's type and data (type 0 when there is none).
void SavedVector::FUN_1424caee0(SaveStream* stream) {
    FUN_14248b260(this, stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    if (child) {
        uint32_t type = child->GetSaveType();
        stream->WriteUInt32(type);
        child->Save(stream);
    } else {
        stream->WriteUInt32(0);
    }
}
}   // namespace f4m_1424caee0

// @f4 0x1424caf70
namespace f4m_1424caf70 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct MovementMessage
{
    virtual ~MovementMessage();
    volatile long uiRefCount;       // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    T* pPtr;
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& aOther) throw();
    char pad[0x30];
};

class BSPathingNode
{
public:
    BSPathingNode* Copy() const;

    static void* operator new(size_t aSize) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
    }

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x1424caf70
BSPathingNode* BSPathingNode::Copy() const
{
    return new BSPathingNode(*this);
}
}   // namespace f4m_1424caf70
