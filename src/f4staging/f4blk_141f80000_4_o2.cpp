// src/f4staging/f4blk_141f80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f840b0
namespace f4m_141f840b0 {
struct Transform
{
	__m128 m_row00;
	__m128 m_row10;
	__m128 m_row20;
	__m128 m_translation;

	void FUN_141507f00(const void* a_source, const void* a_frame);
};

struct FadeSource
{
	__m128 m_quad00;
	__m128 m_quad10;
	__m128 m_quad20;
	__m128 m_quad30;
	__m128 m_quad40;
	__m128 m_quad50;
	__m128 m_frame60;
	__m128 m_quad70;
	__m128 m_quad80;
	__m128 m_quad90;
	float m_unkA0;
	float m_unkA4;
	float m_unkA8;
	float m_range;
};

struct PositionAndRadius
{
	__m128 m_position;
	__m128 m_radiusSquared;
};

PositionAndRadius& FUN_141f840b0(PositionAndRadius& a_result, FadeSource* a_source, const __m128& a_radius, const void* a_input)
{
	Transform transform;
	transform.FUN_141507f00(a_input, &a_source->m_frame60);
	a_result.m_position = transform.m_translation;
	float radius = _mm_cvtss_f32(a_radius) + 255.0f / a_source->m_range;
	a_result.m_radiusSquared = _mm_set1_ps(radius * radius);
	return a_result;
}
}   // namespace f4m_141f840b0

// @f4 0x141f84710
namespace f4m_141f84710 {
extern const unsigned char DAT_142dcab90[16];  // src: reasoned name, last set component
extern const __m128 DAT_142c68f70;  // src: reasoned name, half scale
extern const __m128 DAT_142ea8240;  // src: PC_PDB_2019, magicQuad

// src: RTTI, shape base class
class hclShape : public hkReferencedObject
{
protected:
    unsigned int m_type;  // src: reasoned name, shape discriminator
};

// src: PC_PDB_2019 0x141f84710
class hclConvexHeightFieldShape : public hclShape
{
protected:
    void _resolve(const hkVector4f& mapSpaceDir, unsigned int& faceIndex,
                  unsigned int& x, unsigned int& y, float& fx, float& fy) const;

    unsigned short m_res;
    unsigned short m_resIncBorder;
    hkVector4f m_floatCorrectionOffset;
    hkArray<unsigned char, hkContainerHeapAllocator> m_heights;
    int m_faces[6];
    hkTransformf m_localToMapTransform;
    hkVector4f m_localToMapScale;
};

// src: PC_PDB_2019 0x141f84710
void hclConvexHeightFieldShape::_resolve(
    const hkVector4f& mapSpaceDir, unsigned int& faceIndex,
    unsigned int& x, unsigned int& y, float& fx, float& fy) const
{
    const int table[6] = {0, 2, 4, 1, 3, 5};
    hkVector4f absDir;
    absDir.setAbs(mapSpaceDir);
    // Q14: Keep the two maximum reductions and the comparison mask explicit.
    hkVector4f absY;
    absY.setBroadcast<1>(absDir);
    hkVector4f absX;
    absX.setBroadcast<0>(absDir);
    hkVector4f maxXY;
    maxXY.setMax(absY, absX);
    hkVector4f absZ;
    absZ.setBroadcast<2>(absDir);
    hkVector4f maxAbs;
    maxAbs.setMax(absZ, maxXY);
    hkVector4fComparison isMax = absDir.greaterEqual(maxAbs);
    const hkVector4fComparison xyzMask =
        hkVector4fComparison::convert(_mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0)));
    isMax.setAnd(isMax, xyzMask);
    const unsigned int axis = DAT_142dcab90[isMax.getMask()];

    const __m128 zero = _mm_setzero_ps();
    if (mapSpaceDir.m_quad.m128_f32[axis] < _mm_cvtss_f32(zero))
        faceIndex = (table + 3)[axis];
    else
        faceIndex = table[axis];

    hkVector4f direction = mapSpaceDir;
    const float component = mapSpaceDir.m_quad.m128_f32[axis];
    const __m128 magnitude = hkMath::quadFabs(_mm_load_ss(&component));
    if (_mm_ucomineq_ss(magnitude, zero))
        direction.m_quad = _mm_mul_ps(direction.m_quad, _mm_set1_ps(1.0f / _mm_cvtss_f32(magnitude)));

    // Convert the projected direction to heightfield coordinates.
    hkVector4f position;
    // Q14: Initialize the offset vector before adding the projected direction.
    position.set(1.0f, 1.0f, 1.0f, 0.0f);
    position.add(direction);
    position.m_quad = _mm_mul_ps(position.m_quad, DAT_142c68f70);
    position.mul(m_localToMapScale);

    // The bias places the cell coordinates in the mantissas.
    // Q14: Keep the bias and position operand order.
    const __m128i biased = _mm_castps_si128(_mm_add_ps(DAT_142ea8240, position.m_quad));
    const unsigned int cellX = static_cast<unsigned short>(biased.m128i_u32[0] >> 6);
    const unsigned int cellY = static_cast<unsigned short>(biased.m128i_u32[1] >> 6);
    const unsigned int cellZ = static_cast<unsigned short>(biased.m128i_u32[2] >> 6);
    hkVector4f cells;
    cells.set(static_cast<float>(cellX), static_cast<float>(cellY), static_cast<float>(cellZ), _mm_cvtss_f32(zero));

    hkVector4f remains;
    remains.setSub(position, cells);

    switch (axis)
    {
    case 0:
        x = cellZ;
        y = cellY;
        fx = remains(2);
        fy = remains(1);
        break;
    case 1:
        x = cellX;
        y = cellZ;
        fx = remains(0);
        fy = remains(2);
        break;
    case 2:
        x = cellX;
        y = cellY;
        fx = remains(0);
        fy = remains(1);
        break;
    }
}
}   // namespace f4m_141f84710

// @f4 0x141f84b50
namespace f4m_141f84b50 {
class Allocator_141f8cb90;

extern Allocator_141f8cb90 DAT_14382a4d0;
extern uint8_t DAT_142e882f8[];

class Allocator_141f84b50 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t& byteCount);
    virtual void unk20(void* block, uint32_t byteCount);
};

struct Source_141f84b50 {
    __m128* data;       
    int32_t count;      
};

struct Plane4_141f84b50 {
    float unk00;        
    float unk04;        
    float unk08;        
    float unk0c;        
};

struct Object_141f84b50 {
    void* vptr;                         
    uint32_t unk08;                     
    uint32_t unk0c;                     
    uint32_t unk10;                     
    uint32_t unk14;                     
    __m128* data;                       
    int32_t size;                       
    int32_t capacity;                   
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
    uint64_t unka0;                     
    uint64_t unka8;                     
    Plane4_141f84b50 plane0;            
    Plane4_141f84b50 plane1;            
    Plane4_141f84b50 plane2;            
};

Object_141f84b50* FUN_141f84b50(Object_141f84b50* object, Source_141f84b50* source, const __m128* first, const __m128* second)
{
    object->unk08 = 0xffff0001;
    object->unk10 = 0xb;
    (&object->vptr)[0] = DAT_142e882f8;
    object->capacity = 0x80000000;
    object->data = 0;
    object->size = 0;

    _mm_storeu_ps(&object->plane0.unk00, first[0]);
    _mm_storeu_ps(&object->plane1.unk00, first[1]);
    _mm_storeu_ps(&object->plane2.unk00, second[0]);

    Allocator_141f84b50* allocator = reinterpret_cast<Allocator_141f84b50*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
    uint32_t cap = (uint32_t)object->capacity & 0x3fffffff;
    if ((int32_t)cap < source->count)
    {
        if (object->capacity >= 0)
            allocator->unk20(object->data, cap * 16);
        int32_t byteCount = source->count * 16;
        object->data = static_cast<__m128*>(allocator->unk18(byteCount));
        object->capacity = byteCount / 16;
    }

    int32_t count = source->count;
    __m128* destination = object->data;
    object->size = count;
    __m128* origin = source->data;
    for (int i = 0; i < count; ++i)
        destination[i] = origin[i];

    return object;
}
}   // namespace f4m_141f84b50

// @f4 0x141f84c60
namespace f4m_141f84c60 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct Plane_141f84c60 { float v[4]; };

struct PlaneArray_141f84c60
{
    ~PlaneArray_141f84c60() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(planes, (capacity & 0x3fffffff) * sizeof(Plane_141f84c60));
        }
        planes = 0;
        capacityAndFlags = 0x80000000;
    }

    Plane_141f84c60* planes;    // 0x18
    int count;                  // 0x20
    uint32_t capacityAndFlags;  // 0x24
};

// src: RTTI (class name)
class hclConvexPlanesShape : public hkBaseObject
{
public:
    virtual ~hclConvexPlanesShape() throw() {}

    char pad08[0x10];
    PlaneArray_141f84c60 planes;
};

void FUN_141f84c60(hclConvexPlanesShape* shape)
{
    shape->hclConvexPlanesShape::~hclConvexPlanesShape();
}
}   // namespace f4m_141f84c60

// @f4 0x141f84f10
namespace f4m_141f84f10 {
struct Transform_141f84f10
{
    float values[4];
};

struct Node_141f84f10
{
    uint8_t unk00[0x30];
    uint8_t unk30[0x40];
    Transform_141f84f10 unk70;
    Transform_141f84f10 unk80;
    Transform_141f84f10 unk90;
    Transform_141f84f10 unkA0;
};

void FUN_1416550a0(Node_141f84f10* self, void* arg, uint32_t size);
void FUN_141507990(void* target, const void* source);

Node_141f84f10* FUN_141f84f10(void* arg1, const Transform_141f84f10* source, Node_141f84f10* node)
{
    FUN_1416550a0(node, arg1, 0xe0);
    __m128* dst = (__m128*)&node->unk70;
    const __m128* src = (const __m128*)source;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    FUN_141507990(&node->unk30, source);
    return node;
}
}   // namespace f4m_141f84f10
