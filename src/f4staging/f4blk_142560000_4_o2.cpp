// src/f4staging/f4blk_142560000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x142564060
namespace f4m_142564060 {
struct Item_142564060 {
    char bytes[0xC];
};

void FUN_142563480(void* object, Item_142564060* item);

// Hands the last 12-byte item of the small-buffer array at +0x18 (count at +0x98) to FUN_142563480, then clears the
// value at +0xA0.
void FUN_142564060(char* object)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(object + 0x98);
    Item_142564060* items;
    if (*reinterpret_cast<uint32_t*>(object + 0x18) & 0x80000000) {
        items = reinterpret_cast<Item_142564060*>(object + 0x20);
    } else {
        items = *reinterpret_cast<Item_142564060**>(object + 0x20);
    }
    FUN_142563480(object, &items[count - 1]);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = 0;
}
}   // namespace f4m_142564060

// @f4 0x1425640c0
namespace f4m_1425640c0 {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// What a test reports back; not looked at here.
struct TestResult {
uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct TestSubject;

struct Segment;

// What a test answers: its lowest bit says whether it hit.
struct TestFlags {
    uint8_t hit : 1;
    uint8_t unk : 7;
};

TestFlags FUN_142563670(Segment* segment, TestSubject* subject, const NiPoint3* target, bool flag,
                        TestResult* result);

// A segment between two points that can be tested against a subject.
struct Segment {
    bool FUN_1425640c0(TestSubject* subject);

    NiPoint3 start;
    NiPoint3 end;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    int32_t state;
};

// Tests the subject against the point as far beyond the end as the start is before it.  Only done in state 0;
// answers whether the test set its lowest flag.
bool Segment::FUN_1425640c0(TestSubject* subject)
{
    if (state == 0) {
        NiPoint3 target = end;
        target += end;
        target -= start;
        TestResult result;
        return FUN_142563670(this, subject, &target, true, &result).hit;
    }
    return false;
}
}   // namespace f4m_1425640c0

// @f4 0x142564140
namespace f4m_142564140 {
void FUN_1425638f0(void* object, void* target);

struct Target_142564140 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Apply(uint32_t value);
};

// Runs FUN_1425638f0 for the object and the target, then hands the object's 32-bit value at +0xA0 to the target's
// fifth virtual function.
void FUN_142564140(char* object, Target_142564140* target)
{
    FUN_1425638f0(object, target);
    target->Apply(*reinterpret_cast<uint32_t*>(object + 0xA0));
}
}   // namespace f4m_142564140

// @f4 0x142564180
namespace f4m_142564180 {
struct Stream_142564180 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

void FUN_1425639f0(void* object, Stream_142564180* stream);

// Reads the object's common part (FUN_1425639f0), then its 32-bit value at +0xA0 from the stream.
void FUN_142564180(char* object, Stream_142564180* stream)
{
    FUN_1425639f0(object, stream);
    uint32_t value;
    stream->Read(&value);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = value;
}
}   // namespace f4m_142564180

// @f4 0x1425641c0
namespace f4m_1425641c0 {
// Does nothing (an empty override or callback).
void FUN_1425641c0()
{
}
}   // namespace f4m_1425641c0

// @f4 0x1425641d0
namespace f4m_1425641d0 {
struct Arg1;
struct Object;
struct Localm18;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Object
{
	float f0;
	float f4;
	float f8;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
};

void FUN_1424c93a0(float, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1425641d0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Localm18 kLocalm18;
	float v0 = apArg1->f4 - apThis->f4;
	kLocalm18.f0 = apArg1->f0 - apThis->f0;
	float v1 = apArg1->f8;
	kLocalm18.f4 = v0;
	float v2 = v1 - apThis->f8;
	kLocalm18.f8 = v2;
	FUN_1424c93a0(v2, &kLocalm18, auiArg2, auiArg3, auiArg4, auiArg5);
}
}   // namespace f4m_1425641d0

// @f4 0x142564230
namespace f4m_142564230 {
struct Vec3_142564230
{
    float x, y, z;
    Vec3_142564230() {}
    Vec3_142564230(float a, float b, float c) : x(a), y(b), z(c) {}
    Vec3_142564230 operator-(const Vec3_142564230& o) const { return Vec3_142564230(x - o.x, y - o.y, z - o.z); }
};

struct Shape_142564230
{
    char pad00[0xc];
    float radius;               // 0x0c
    Vec3_142564230 center;      // 0x10
};

void* FUN_1424c93a0(Vec3_142564230* origin, Vec3_142564230* offset, Shape_142564230* shape, float radius, void* e, void* f);

void* FUN_142564230(Vec3_142564230* origin, Vec3_142564230* point, Shape_142564230* shape, void* e, void* f)
{
    Vec3_142564230 offset = *point - shape->center - *origin;
    return FUN_1424c93a0(origin, &offset, shape, shape->radius, e, f);
}
}   // namespace f4m_142564230

// @f4 0x142564310
namespace f4m_142564310 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

namespace VelocityObstacle {

struct ObstacleMovingSphere {
    ObstacleMovingSphere(const NiPoint3& arCenter, float afRadius, const NiPoint3& arVelocity)
        : Center(arCenter), fRadius(afRadius), Velocity(arVelocity) {}

    NiPoint3 Center;
    float fRadius;
    NiPoint3 Velocity;
};

namespace Utilities {

// src: PC_PDB_2019 0x142564310
bool BuildVOForMovingSphere(float afMyRadius, const NiPoint3& arTargetLocation, float afTargetRadius, const NiPoint3& arTargetVelocity,
                            ObstacleMovingSphere& arOutObstacle) {
    arOutObstacle = ObstacleMovingSphere(arTargetLocation, afMyRadius + afTargetRadius, arTargetVelocity);
    return true;
}

}
}
}   // namespace f4m_142564310

// @f4 0x1425643a0
namespace f4m_1425643a0 {
void FUN_142565180();

void FUN_1425643a0(void)
{
    FUN_142565180();
    return;
}
}   // namespace f4m_1425643a0

// @f4 0x142564d10
namespace f4m_142564d10 {
extern "C" void* FUN_140775990(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t FUN_142564d10(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(FUN_140775990(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_142564d10

// @f4 0x142564ec0
namespace f4m_142564ec0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x142564ec0
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_142564ec0
