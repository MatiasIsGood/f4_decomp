// src/f4staging/f4blk_1416d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416df030
namespace f4m_1416df030 {
struct Item8_1416dead0;

struct Object_1416df030 {
    void* items;              
    int32_t size;             
    uint32_t sizeAndFlags;    
};

void FUN_1414d7200(void* lock, Object_1416df030* array, int32_t itemSize);
void FUN_1414b0180(Item8_1416dead0*,void*);

void FUN_1416df030(Object_1416df030* array, void* lock, void* src)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        FUN_1414b0180((Item8_1416dead0*)slot, src);

    ++array->size;
}
}   // namespace f4m_1416df030

// @f4 0x1416df090
namespace f4m_1416df090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414b0180(void*, void*);
void FUN_1414d7200(void*, Object*, int);

void FUN_1416df090(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        FUN_1414b0180(&sub->m8, &apArg2->m8);
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1416df090

// @f4 0x1416df150
namespace f4m_1416df150 {
class hkStringPtr
{
    char* m_string;

public:
    ~hkStringPtr();
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x1416df150
template <>
void hkArrayBase<hkStringPtr>::popBack(int numToRemove)
{
    __int64 newSize = static_cast<__int64>(m_size) - numToRemove;
    hkStringPtr* p = m_data + newSize;
    for (int i = numToRemove - 1; i >= 0; --i)
    {
        p[i].~hkStringPtr();
    }
    m_size -= numToRemove;
}
}   // namespace f4m_1416df150

// @f4 0x1416df1b0
namespace f4m_1416df1b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414b0180(void*, void*);
void FUN_1414d7200(void*, Object*, int);

void FUN_1416df1b0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        FUN_1414b0180(&sub->m8, &apArg2->m8);
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1416df1b0

// @f4 0x1416df240
namespace f4m_1416df240 {
struct Item8_1416dead0;
struct Object_1416df030;

struct Object_1416df240 {
    void* items;              
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,Object_1416df030*,int32_t);
void FUN_1414b0180(Item8_1416dead0*,void*);

void FUN_1416df240(Object_1416df240* array, const void* item)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (Object_1416df030*)array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        FUN_1414b0180((Item8_1416dead0*)slot, (void*)item);

    ++array->size;
}
}   // namespace f4m_1416df240

// @f4 0x1416df480
namespace f4m_1416df480 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141897710(ConstructedObject* object);

extern const char DAT_142dc1108;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1416df480(ConstructedObject* object)
{
    FUN_141897710(object);
    object->vtable = &DAT_142dc1108;
    return object;
}
}   // namespace f4m_1416df480

// @f4 0x1416df4b0
namespace f4m_1416df4b0 {
struct Obj_1416df4b0
{
    int FUN_1416df4b0();
};

int Obj_1416df4b0::FUN_1416df4b0()
{
    return 0x60;
}
}   // namespace f4m_1416df4b0

// @f4 0x1416df630
namespace f4m_1416df630 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void FUN_1416df630(Object* apArg1)
{
    apArg1->m30->vf8();
}
}   // namespace f4m_1416df630

// @f4 0x1416df650
namespace f4m_1416df650 {
class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    int getSize() const
    {
        return m_size;
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
public:
    hkUint32 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkUint8 m_pad17;
    hkReal m_convexRadius;
    hkUint32 m_pad1c;
    hkUint64 m_userData;
    hkUint64 m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape;
    hkUint64 m_pad38;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    hkVector4f m_scale;
    hkVector4f m_translation;

    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
};

// src: PC_PDB_2019 0x1416df650
hkcdVertex const* hknpScaledConvexShapeBase::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_coreShape);
    const hkcdVertex* src = child->m_vertices.begin();
    int numVertices = child->m_vertices.getSize();
    hkcdVertex* __restrict dst = vertexBuffer;

    for (int i = 0; i < numVertices; ++i)
    {
        hkVector4f t = src[i];
        hkVector4f v = m_scale;
        v.mul(t);
        v.add(m_translation);
        dst[i].setXYZ_W(v, t);
    }
    return vertexBuffer;
}
}   // namespace f4m_1416df650

// @f4 0x1416dfad0
namespace f4m_1416dfad0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void FUN_1416dfad0(Object* apArg1)
{
    apArg1->m30->vf12();
}
}   // namespace f4m_1416dfad0

// @f4 0x1416dfaf0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1416dfaf0 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkcdVertex : public hkVector4f {};
class hknpShapeSignals;
struct hknpShapeType {
    enum Enum : int;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

private:
    hkUint8 m_shapeState[0x20];
};

class hknpDecoratorShape : public hknpShape
{
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

private:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfaf0
int hknpScaledConvexShapeBase::getFaceVertices(int index, hkVector4f& planeOut, hkcdVertex* const vertices) const
{
    const int numVertices = m_childShape->getFaceVertices(index, planeOut, vertices);
    hkVector4f plane = planeOut;
    for (int i = 0; i < numVertices; ++i) {
        hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(m_translation, m_scale, vertex);
        vertex.setXYZ_W(scaled, vertex);
    }

    if (m_scale.getInt24W()) {
        hkVector4f scaledPlane;
        scaledPlane.setMul(m_scale.getComponent<0>(), plane);
        plane.setXYZ_W(plane, scaledPlane);
    } else {
        hkVector4f inverseScale;
        inverseScale.setReciprocal(m_scale);
        const hkSimdFloat32 distance = plane.getComponent<3>();
        plane.mul(inverseScale);
        const hkSimdFloat32 inverseLength = plane.lengthInverse<3, HK_ACC_MID, HK_SQRT_IGNORE>();
        plane.setXYZ_W(plane, distance);
        plane.mul(inverseLength);
    }
    const hkSimdFloat32 translatedDistance = plane.getComponent<3>() - m_translation.dot<3>(plane);
    plane.setXYZ_W(plane, translatedDistance);
    planeOut = plane;
    return numVertices;
}
}   // namespace f4m_1416dfaf0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
