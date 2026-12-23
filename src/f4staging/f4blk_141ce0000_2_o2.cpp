// src/f4staging/f4blk_141ce0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141ce2000
namespace f4m_141ce2000 {
uint64_t FUN_141ce3060(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32d30[];

uint64_t FUN_141ce2000(uint64_t arg1, float arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32d30);
    localState1.value3 = static_cast<uint32_t>(arg6);
    FUN_141ce3060(arg1, reinterpret_cast<uintptr_t>(&localState1), arg3, arg4, arg5);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce2000

// @f4 0x141ce2050
namespace f4m_141ce2050 {
extern "C" void* DAT_142e32d50;
extern "C" void FUN_141ce2ee0(void* self, void* desc, void* a, void* b, void* c);
extern "C" void FUN_141d03be0(void* self);

struct BSCylinderConstructor_141ce2050 {
    void* vtable;
    float f08;
    float f0c;
    float f10;
    uint32_t u14;
    uint8_t b18;
};

extern "C" void FUN_141ce2050(void* self, float radius, float height, void* a, void* b, void* c)
{
    BSCylinderConstructor_141ce2050 desc;
    desc.vtable = &DAT_142e32d50;
    desc.f08 = radius;
    desc.f0c = radius;
    desc.f10 = height;
    desc.u14 = 0x24;
    desc.b18 = 0;
    FUN_141ce2ee0(self, &desc, a, b, c);
    FUN_141d03be0(&desc);
}
}   // namespace f4m_141ce2050

// @f4 0x141ce20c0
namespace f4m_141ce20c0 {
uint64_t FUN_141ce2ee0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32d50[];

uint64_t FUN_141ce20c0(uint64_t arg1, float arg2, float arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        float value4;
        uint32_t value5;
        uint8_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value3 = arg2;
    localState1.value4 = arg3;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32d50);
    localState1.value5 = 0x24;
    localState1.value6 = 1;
    FUN_141ce2ee0(arg1, reinterpret_cast<uintptr_t>(&localState1), arg4, arg5, arg6);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce20c0

// @f4 0x141ce2130
namespace f4m_141ce2130 {
uint64_t FUN_141ce2ee0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32d50[];

uint64_t FUN_141ce2130(uint64_t arg1, float arg2, float arg3, float arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        float value4;
        uint32_t value5;
        uint8_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value3 = arg3;
    localState1.value4 = arg4;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32d50);
    localState1.value5 = 0x24;
    localState1.value6 = 0;
    FUN_141ce2ee0(arg1, reinterpret_cast<uintptr_t>(&localState1), arg5, arg6, arg7);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce2130

// @f4 0x141ce24c0
namespace f4m_141ce24c0 {
class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class NiMatrix3 {
public:
    float entries[12];
};

class BSShapeConstructor {
public:
    const void* const* vtable;
};

extern "C" const void* const DAT_142e32e30[];

extern "C" void FUN_141ce2ee0(void* self, void* shape, const NiPoint3& center,
                              const NiColorA& color, const NiMatrix3& orientation);
extern "C" void FUN_141d03be0(void* self);

class BSGeometryConstructor {
public:
    void AddRoundedCone(float afAngle, float afHeight, const NiPoint3& arCenter,
                        const NiColorA& arColor, const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce24c0
void BSGeometryConstructor::AddRoundedCone(float afAngle, float afHeight,
                                           const NiPoint3& arCenter, const NiColorA& arColor,
                                           const NiMatrix3& arOrientation)
{
    char functorStorage[8];
    struct ConeConstructor {
        const void* const* vtable;
        void* functor;
    } coneConstructor;

    coneConstructor.vtable = DAT_142e32e30;
    coneConstructor.functor = functorStorage;

    FUN_141ce2ee0(this, &coneConstructor, arCenter, arColor, arOrientation);
    FUN_141d03be0(&coneConstructor);
}
}   // namespace f4m_141ce24c0

// @f4 0x141ce2520
namespace f4m_141ce2520 {
struct ShapeMesh;
struct ShapeTransform;
struct ShapeColor;
struct ShapeMaterial;

struct CapsuleMeshBuilder
{
    const void* vtable;
    float radius;
    float length;
    uint32_t segments;
};

extern const void* DAT_142e32d70[];
void FUN_141ce2ee0(ShapeMesh* mesh, CapsuleMeshBuilder* builder,
    const ShapeTransform* transform, const ShapeColor* color, const ShapeMaterial* material);
void FUN_141d03be0(CapsuleMeshBuilder* builder);

void FUN_141ce2520(ShapeMesh* mesh, float radius, float length,
    const ShapeTransform* transform, const ShapeColor* color, const ShapeMaterial* material)
{
    CapsuleMeshBuilder builder;
    builder.radius = radius;
    builder.length = length;
    builder.vtable = DAT_142e32d70;
    builder.segments = 36;
    FUN_141ce2ee0(mesh, &builder, transform, color, material);
    FUN_141d03be0(&builder);
}
}   // namespace f4m_141ce2520

// @f4 0x141ce2700
namespace f4m_141ce2700 {
extern "C" void* DAT_142e32d70;
extern "C" void FUN_141ce3060(void* self, void* desc, void* a, void* b, void* c);
extern "C" void FUN_141d03be0(void* self);

struct BSCapsuleConstructor_141ce2700 {
    void* vtable;
    float f08;
    float f0c;
    uint32_t unk10;
};

extern "C" void FUN_141ce2700(BSCapsuleConstructor_141ce2700* self, float a, float b, void* p1, void* p2, void* p3, void* p4)
{
    struct {
        void* vtable;
        float f08;
        float f0c;
        uint32_t unk10;
    } desc;
    desc.vtable = &DAT_142e32d70;
    desc.f08 = a;
    desc.f0c = b;
    desc.unk10 = 0x14;
    FUN_141ce3060(self, &desc, p1, p2, p3);
    FUN_141d03be0(&desc);
}
}   // namespace f4m_141ce2700

// @f4 0x141ce28e0
namespace f4m_141ce28e0 {
struct Arg1;
struct Localm28;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm28
{
	void** pVtable;
	float f8;
	float fc;
	float f10;
};

extern void* DAT_142e32cf0[];
void FUN_141ce2ee0(float, void*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_141d03be0(void*);

void FUN_141ce28e0(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm28 kLocalm28;
	float v0 = apArg1->f0;
	float v1 = apArg1->f4;
	kLocalm28.pVtable = DAT_142e32cf0;
	kLocalm28.f8 = v0;
	float v2 = apArg1->f8;
	kLocalm28.fc = v1;
	kLocalm28.f10 = v2;
	FUN_141ce2ee0(v2, &kLocalm28, auiArg2, auiArg3, auiArg4);
	FUN_141d03be0(&kLocalm28);
}
}   // namespace f4m_141ce28e0

// @f4 0x141ce2940
namespace f4m_141ce2940 {
class BSBoxConstructor
{
public:
    BSBoxConstructor(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    virtual void Construct();

    float x;
    float y;
    float z;
};

extern void FUN_141ce3060(void* self, BSBoxConstructor* box, void* a3, void* a4, void* a5);
extern void FUN_141d03be0(BSBoxConstructor* box);

void FUN_141ce2940(void* self, const float* size, void* a3, void* a4, void* a5)
{
    BSBoxConstructor box(size[0], size[1], size[2]);
    FUN_141ce3060(self, &box, a3, a4, a5);
    FUN_141d03be0(&box);
}
}   // namespace f4m_141ce2940

// @f4 0x141ce29a0
namespace f4m_141ce29a0 {
struct Object;
struct Object2;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
};

extern unsigned char DAT_142e32d10[];
extern unsigned char DAT_145c08da0[];
void FUN_141ce2ee0(float, void*, void*, void*, void*);
void FUN_141d03be0(void*);

void FUN_141ce29a0(void* __restrict apArg1, Object* apArg2, Object2* __restrict apArg3, float apArg4, float apArg5, void* apArg6, void* apArg7)
{
    StackObj30 tmp;
    float value = apArg2->m0;
    float value2 = apArg2->m4;
    tmp.m0 = DAT_142e32d10;
    tmp.m8 = value;
    float value3 = apArg2->m8;
    tmp.mc = value2;
    float value4 = apArg3->m0;
    tmp.m10 = value3;
    tmp.m14 = value4;
    tmp.m18 = apArg3->m4;
    float value5 = apArg3->m8;
    tmp.m24 = apArg5;
    tmp.m20 = apArg4;
    tmp.m1c = value5;
    FUN_141ce2ee0(apArg5, &tmp, DAT_145c08da0, apArg6, apArg7);
    FUN_141d03be0(&tmp);
}
}   // namespace f4m_141ce29a0

// @f4 0x141ce2b00
namespace f4m_141ce2b00 {
struct Point3 {
    float x;
    float y;
    float z;
    Point3(const Point3& a, const Point3& b) : x(b.x - a.x), y(b.y - a.y), z(b.z - a.z) {}
};

class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor() throw();
    virtual void Unk01();
};

class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float w, const Point3& d) : delta(d) { width = w; }
    virtual void Unk01() {}
    float width;
    Point3 delta;
};

struct Builder {
    uint8_t unk00;
};

void FUN_141ce2ee0(Builder* self, BSShapeConstructor* shape, const Point3* from, void* arg5, void* arg6) throw();

void FUN_141ce2b00(Builder* self, const Point3* from, const Point3* to, float width, void* arg5, void* arg6)
{
    BSArrowConstructor arrow(width, Point3(*from, *to));
    FUN_141ce2ee0(self, &arrow, from, arg5, arg6);
}
}   // namespace f4m_141ce2b00

// @f4 0x141ce2b80
namespace f4m_141ce2b80 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct BSArrowConstructor
{
    virtual void unknown000();
    float unknown008;
    Vector3 unknown00c;
};

void FUN_141ce2ee0(uint64_t object, BSArrowConstructor* arrow, uint64_t target, uint64_t firstInfo, uint64_t secondInfo);
void FUN_141d03be0(BSArrowConstructor* arrow);

void FUN_141ce2b80(uint64_t object, float value, const Vector3* source, uint64_t target, uint64_t firstInfo, uint64_t secondInfo)
{
    BSArrowConstructor arrow;
    arrow.unknown008 = value;
    arrow.unknown00c = *source;
    FUN_141ce2ee0(object, &arrow, target, firstInfo, secondInfo);
    FUN_141d03be0(&arrow);
}
}   // namespace f4m_141ce2b80

// @f4 0x141ce2c80
namespace f4m_141ce2c80 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct BSArrowConstructor
{
    virtual void unknown000();
    float unknown008;
    Vector3 unknown00c;
};

void FUN_141ce3060(uint64_t object, BSArrowConstructor* arrow, uint64_t target, uint64_t firstInfo, uint64_t secondInfo);
void FUN_141d03be0(BSArrowConstructor* arrow);

void FUN_141ce2c80(uint64_t object, float value, const Vector3* source, uint64_t target, uint64_t firstInfo, uint64_t secondInfo)
{
    BSArrowConstructor arrow;
    arrow.unknown008 = value;
    arrow.unknown00c = *source;
    FUN_141ce3060(object, &arrow, target, firstInfo, secondInfo);
    FUN_141d03be0(&arrow);
}
}   // namespace f4m_141ce2c80

// @f4 0x141ce2d00
namespace f4m_141ce2d00 {
uint64_t FUN_141ce3060(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32db0[];

uint64_t FUN_141ce2d00(uint64_t arg1, float arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32db0);
    localState1.value3 = 0x24;
    FUN_141ce3060(arg1, reinterpret_cast<uintptr_t>(&localState1), arg3, arg4, arg5);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce2d00

// @f4 0x141ce2d50
namespace f4m_141ce2d50 {
uint64_t FUN_141ce2ee0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32dd0[];

uint64_t FUN_141ce2d50(uint64_t arg1, float arg2, float arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        uint32_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg3;
    localState1.value3 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32dd0);
    localState1.value4 = 0x24;
    FUN_141ce2ee0(arg1, reinterpret_cast<uintptr_t>(&localState1), arg4, arg5, arg6);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce2d50

// @f4 0x141ce2db0
namespace f4m_141ce2db0 {
uint64_t FUN_141ce2ee0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141d03be0(uint64_t);

extern unsigned char DAT_142e32df0[];

uint64_t FUN_141ce2db0(uint64_t arg1, float arg2, float arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value3 = arg3;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e32df0);
    FUN_141ce2ee0(arg1, reinterpret_cast<uintptr_t>(&localState1), arg4, arg5, arg6);
    const uint64_t callResult2 = FUN_141d03be0(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141ce2db0

// @f4 0x141ce2e70
namespace f4m_141ce2e70 {
// Disk-construction request built on the stack before dispatch.  src: RTTI (??_7BSDiskConstructor@@6B@)
class BSDiskConstructor {
public:
    virtual void describe();
    float x;
    float y;
    float z;
    int count;
};

extern "C" void FUN_141ce2ee0(void* ctx, BSDiskConstructor* obj, uint64_t arg5, uint64_t arg6, uint64_t arg7);
extern "C" void FUN_141d03be0(BSDiskConstructor* obj);

// src: reasoned name — builds a disk-construction request and hands it to the pipeline.
void FUN_141ce2e70(void* ctx, float x, float y, float z, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    BSDiskConstructor obj;
    obj.x = x;
    obj.y = y;
    obj.z = z;
    obj.count = 0x24;
    FUN_141ce2ee0(ctx, &obj, arg5, arg6, arg7);
    FUN_141d03be0(&obj);
}
}   // namespace f4m_141ce2e70
