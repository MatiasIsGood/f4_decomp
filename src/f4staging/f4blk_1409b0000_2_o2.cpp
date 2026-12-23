// src/f4staging/f4blk_1409b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1409b2030
namespace f4m_1409b2030 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace f4m_1409b2030

// @f4 0x1409b2080
namespace f4m_1409b2080 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Sphere& otherSphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace f4m_1409b2080

// @f4 0x1409b20d0
namespace f4m_1409b20d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0990();

void FUN_1409b20d0(void)
{
    FUN_1409a0990();
    return;
}
}   // namespace f4m_1409b20d0

// @f4 0x1409b20e0
namespace f4m_1409b20e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0a70();

void FUN_1409b20e0(void)
{
    FUN_1409a0a70();
    return;
}
}   // namespace f4m_1409b20e0

// @f4 0x1409b20f0
namespace f4m_1409b20f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0b50();

void FUN_1409b20f0(void)
{
    FUN_1409a0b50();
    return;
}
}   // namespace f4m_1409b20f0

// @f4 0x1409b2100
namespace f4m_1409b2100 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0cb0();

void FUN_1409b2100(void)
{
    FUN_1409a0cb0();
    return;
}
}   // namespace f4m_1409b2100

// @f4 0x1409b2110
namespace f4m_1409b2110 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0d90();

void FUN_1409b2110(void)
{
    FUN_1409a0d90();
    return;
}
}   // namespace f4m_1409b2110

// @f4 0x1409b2120
namespace f4m_1409b2120 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0e70();

void FUN_1409b2120(void)
{
    FUN_1409a0e70();
    return;
}
}   // namespace f4m_1409b2120

// @f4 0x1409b2130
namespace f4m_1409b2130 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a0f50();

void FUN_1409b2130(void)
{
    FUN_1409a0f50();
    return;
}
}   // namespace f4m_1409b2130

// @f4 0x1409b2140
namespace f4m_1409b2140 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a10d0();

void FUN_1409b2140(void)
{
    FUN_1409a10d0();
    return;
}
}   // namespace f4m_1409b2140

// @f4 0x1409b2150
namespace f4m_1409b2150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a11b0();

void FUN_1409b2150(void)
{
    FUN_1409a11b0();
    return;
}
}   // namespace f4m_1409b2150

// @f4 0x1409b2160
namespace f4m_1409b2160 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a1290();

void FUN_1409b2160(void)
{
    FUN_1409a1290();
    return;
}
}   // namespace f4m_1409b2160

// @f4 0x1409b2170
namespace f4m_1409b2170 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a1380();

void FUN_1409b2170(void)
{
    FUN_1409a1380();
    return;
}
}   // namespace f4m_1409b2170

// @f4 0x1409b2180
namespace f4m_1409b2180 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a1460();

void FUN_1409b2180(void)
{
    FUN_1409a1460();
    return;
}
}   // namespace f4m_1409b2180

// @f4 0x1409b2190
namespace f4m_1409b2190 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a1540();

void FUN_1409b2190(void)
{
    FUN_1409a1540();
    return;
}
}   // namespace f4m_1409b2190

// @f4 0x1409b21a0
namespace f4m_1409b21a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a1620();

void FUN_1409b21a0(void)
{
    FUN_1409a1620();
    return;
}
}   // namespace f4m_1409b21a0

// @f4 0x1409b21b0
namespace f4m_1409b21b0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409b21b0(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b21b0

// @f4 0x1409b21f0
namespace f4m_1409b21f0 {
extern "C" {
    float FUN_1408c6f50(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409b21f0(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6f50(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409b21f0

// @f4 0x1409b2220
namespace f4m_1409b2220 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool FUN_1409b2220(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b2220

// @f4 0x1409b2260
namespace f4m_1409b2260 {
extern "C" {
    float FUN_1408c6a40(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409b2260(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6a40(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409b2260

// @f4 0x1409b22d0
namespace f4m_1409b22d0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Point>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace f4m_1409b22d0

// @f4 0x1409b23a0
namespace f4m_1409b23a0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool FUN_1409b23a0(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409b23a0

// @f4 0x1409b2470
namespace f4m_1409b2470 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409b2470(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b2470

// @f4 0x1409b24b0
namespace f4m_1409b24b0 {
extern "C" {
    float FUN_1408c6f50(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409b24b0(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6f50(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409b24b0

// @f4 0x1409b24e0
namespace f4m_1409b24e0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool FUN_1409b24e0(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b24e0

// @f4 0x1409b2520
namespace f4m_1409b2520 {
extern "C" {
    float FUN_1408c6a40(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409b2520(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6a40(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409b2520

// @f4 0x1409b25c0
namespace f4m_1409b25c0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void FUN_1409b25c0(SmallArray30* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            FUN_141b11be0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_1409b25c0

// @f4 0x1409b2600
namespace f4m_1409b2600 {
// src: reasoned name. A small array of items kept inline when the top bit of its capacity word is set, with its count
// at +0x148.
struct ClearedInlineArray148 {
    uint32_t capacityAndFlag;  // 000
    uint32_t pad004;           // 004
    union {
        void* heapItems;         // 008
        char inlineItems[0x140]; // 008
    };
    uint32_t count;            // 148
};

void FUN_141b11be0(ClearedInlineArray148* array);  // frees the items

// src: reasoned name (one instance of a clear template). Frees the items, when there are any, and empties the array.
void FUN_1409b2600(ClearedInlineArray148* array)
{
    void* items = (array->capacityAndFlag & 0x80000000) ? array->inlineItems : array->heapItems;
    if (items) {
        FUN_141b11be0(array);
        array->count = 0;
    }
}
}   // namespace f4m_1409b2600

// @f4 0x1409b2a20
namespace f4m_1409b2a20 {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};



unsigned char FUN_1409b2a20(Object* apThis)
{
	unsigned int v0 = apThis->uc;
	unsigned int v1 = ((v0 >> 0xb) & 7) - 2;
	if ((v1) <= 3)
	{
	if (!((((v0 >> 0xe) & 0xf) - 6) & 0xfffffffd))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1409b2a20

// @f4 0x1409b2a50
namespace f4m_1409b2a50 {
// src: reasoned name. The fields this function touches.
struct Record_1409b2a50 {
    char unk0[0xc];
    uint32_t bits;  // c
};

// src: reasoned name. Whether the 3-bit field at bits 11-13 is 4 or 5.
bool FUN_1409b2a50(const Record_1409b2a50* record)
{
    return ((record->bits >> 11) & 7) - 4 <= 1;
}
}   // namespace f4m_1409b2a50

// @f4 0x1409b2a70
namespace f4m_1409b2a70 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0xa0-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void FUN_1409b2a70(SmallArray140* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0xa0);
}
}   // namespace f4m_1409b2a70

// @f4 0x1409b2ab0
namespace f4m_1409b2ab0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0xc-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void FUN_1409b2ab0(SmallArray30* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0xc);
}
}   // namespace f4m_1409b2ab0
