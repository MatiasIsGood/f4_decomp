// src/f4staging/f4blk_140940000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409400e0
namespace f4m_1409400e0 {
struct Vec3_1409400e0 {
    float x;
    float y;
    float z;
    Vec3_1409400e0() {}
    Vec3_1409400e0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409400e0 operator-() const { return Vec3_1409400e0(-x, -y, -z); }
    Vec3_1409400e0 operator-(const Vec3_1409400e0& o) const { return Vec3_1409400e0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409400e0 operator+(const Vec3_1409400e0& o) const { return Vec3_1409400e0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409400e0& operator+=(const Vec3_1409400e0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409400e0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409400e0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409400e0 {
    Vec3_1409400e0 minPt;
    Vec3_1409400e0 maxPt;
    Vec3_1409400e0 Support(const Vec3_1409400e0& d) const {
        return Vec3_1409400e0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409400e0 {
    Vec3_1409400e0 pt;
    Vec3_1409400e0 Support(const Vec3_1409400e0&) const { return pt; }
};

struct ShapeA_1409400e0 {
    uint32_t headerData[1];
    Vec3_1409400e0 pt;
};
struct ShapeB_1409400e0 {
    uint64_t headerData[1];
    AABB_1409400e0 box;
    Vec3_1409400e0 sweep1;
    Vec3_1409400e0 Support(const Vec3_1409400e0& d) const {
        Vec3_1409400e0 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs aabb(s1))
Vec3_1409400e0 ComputeSupportDiff_1409400e0(const ShapeA_1409400e0& a, const ShapeB_1409400e0& b, const Vec3_1409400e0& dir) {
    Vec3_1409400e0 supA = a.pt;
    Vec3_1409400e0 negDir = -dir;
    Vec3_1409400e0 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_1409400e0

// @f4 0x140940240
namespace f4m_140940240 {
struct Vec3_140940240 {
    float x;
    float y;
    float z;
    Vec3_140940240() {}
    Vec3_140940240(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140940240 operator-() const { return Vec3_140940240(-x, -y, -z); }
    Vec3_140940240 operator-(const Vec3_140940240& o) const { return Vec3_140940240(x - o.x, y - o.y, z - o.z); }
    Vec3_140940240 operator+(const Vec3_140940240& o) const { return Vec3_140940240(x + o.x, y + o.y, z + o.z); }
    Vec3_140940240& operator+=(const Vec3_140940240& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140940240& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140940240& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140940240 {
    Vec3_140940240 minPt;
    Vec3_140940240 maxPt;
    Vec3_140940240 Support(const Vec3_140940240& d) const {
        return Vec3_140940240(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140940240 {
    Vec3_140940240 pt;
    Vec3_140940240 Support(const Vec3_140940240&) const { return pt; }
};

extern Vec3_140940240 FUN_1408cbc50(const void* shape, const Vec3_140940240& dir);
struct ShapeA_140940240 {
    uint32_t headerData[1];
    Vec3_140940240 pt;
};
struct ShapeB_140940240 {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3_140940240 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s1))
Vec3_140940240 ComputeSupportDiff_140940240(const ShapeA_140940240& a, const ShapeB_140940240& b, const Vec3_140940240& dir) {
    Vec3_140940240 supA = a.pt;
    Vec3_140940240 negDir = -dir;
    Vec3_140940240 supB = FUN_1408cbc50(b.baseShape, Vec3_140940240(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140940240

// @f4 0x140940370
namespace f4m_140940370 {
struct Vec3_140940370 {
    float x;
    float y;
    float z;
    Vec3_140940370() {}
    Vec3_140940370(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140940370 operator-() const { return Vec3_140940370(-x, -y, -z); }
    Vec3_140940370 operator-(const Vec3_140940370& o) const { return Vec3_140940370(x - o.x, y - o.y, z - o.z); }
    Vec3_140940370 operator+(const Vec3_140940370& o) const { return Vec3_140940370(x + o.x, y + o.y, z + o.z); }
    Vec3_140940370& operator+=(const Vec3_140940370& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140940370& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140940370& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140940370 {
    Vec3_140940370 minPt;
    Vec3_140940370 maxPt;
    Vec3_140940370 Support(const Vec3_140940370& d) const {
        return Vec3_140940370(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140940370 {
    Vec3_140940370 pt;
    Vec3_140940370 Support(const Vec3_140940370&) const { return pt; }
};

extern Vec3_140940370 FUN_1408cb860(const void* shape, const Vec3_140940370& dir);
struct ShapeA_140940370 {
    uint32_t headerData[1];
    Vec3_140940370 pt;
};
struct ShapeB_140940370 {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3_140940370 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s1))
Vec3_140940370 ComputeSupportDiff_140940370(const ShapeA_140940370& a, const ShapeB_140940370& b, const Vec3_140940370& dir) {
    Vec3_140940370 supA = a.pt;
    Vec3_140940370 negDir = -dir;
    Vec3_140940370 supB = FUN_1408cb860(b.baseShape, Vec3_140940370(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_140940370

// @f4 0x1409404a0
namespace f4m_1409404a0 {
struct Vec3_1409404a0 {
    float x;
    float y;
    float z;
    Vec3_1409404a0() {}
    Vec3_1409404a0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409404a0 operator-() const { return Vec3_1409404a0(-x, -y, -z); }
    Vec3_1409404a0 operator-(const Vec3_1409404a0& o) const { return Vec3_1409404a0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409404a0 operator+(const Vec3_1409404a0& o) const { return Vec3_1409404a0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409404a0& operator+=(const Vec3_1409404a0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409404a0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409404a0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409404a0 {
    Vec3_1409404a0 minPt;
    Vec3_1409404a0 maxPt;
    Vec3_1409404a0 Support(const Vec3_1409404a0& d) const {
        return Vec3_1409404a0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409404a0 {
    Vec3_1409404a0 pt;
    Vec3_1409404a0 Support(const Vec3_1409404a0&) const { return pt; }
};

extern Vec3_1409404a0 FUN_1408cb980(const void* shape, const Vec3_1409404a0& dir);
struct ShapeA_1409404a0 {
    uint32_t headerData[1];
    Vec3_1409404a0 pt;
};
struct ShapeB_1409404a0 {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3_1409404a0 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s1))
Vec3_1409404a0 ComputeSupportDiff_1409404a0(const ShapeA_1409404a0& a, const ShapeB_1409404a0& b, const Vec3_1409404a0& dir) {
    Vec3_1409404a0 supA = a.pt;
    Vec3_1409404a0 negDir = -dir;
    Vec3_1409404a0 supB = FUN_1408cb980(b.baseShape, Vec3_1409404a0(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_1409404a0

// @f4 0x1409405d0
namespace f4m_1409405d0 {
struct Vec3_1409405d0 {
    float x;
    float y;
    float z;
    Vec3_1409405d0() {}
    Vec3_1409405d0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_1409405d0 operator-() const { return Vec3_1409405d0(-x, -y, -z); }
    Vec3_1409405d0 operator-(const Vec3_1409405d0& o) const { return Vec3_1409405d0(x - o.x, y - o.y, z - o.z); }
    Vec3_1409405d0 operator+(const Vec3_1409405d0& o) const { return Vec3_1409405d0(x + o.x, y + o.y, z + o.z); }
    Vec3_1409405d0& operator+=(const Vec3_1409405d0& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_1409405d0& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_1409405d0& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_1409405d0 {
    Vec3_1409405d0 minPt;
    Vec3_1409405d0 maxPt;
    Vec3_1409405d0 Support(const Vec3_1409405d0& d) const {
        return Vec3_1409405d0(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_1409405d0 {
    Vec3_1409405d0 pt;
    Vec3_1409405d0 Support(const Vec3_1409405d0&) const { return pt; }
};

extern Vec3_1409405d0 FUN_1408cbe90(const void* shape, const Vec3_1409405d0& dir);
struct ShapeA_1409405d0 {
    uint32_t headerData[1];
    Vec3_1409405d0 pt;
};
struct ShapeB_1409405d0 {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3_1409405d0 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s1))
Vec3_1409405d0 ComputeSupportDiff_1409405d0(const ShapeA_1409405d0& a, const ShapeB_1409405d0& b, const Vec3_1409405d0& dir) {
    Vec3_1409405d0 supA = a.pt;
    Vec3_1409405d0 negDir = -dir;
    Vec3_1409405d0 supB = FUN_1408cbe90(b.baseShape, Vec3_1409405d0(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace f4m_1409405d0

// @f4 0x140940700
namespace f4m_140940700 {
struct Vec3_140940700 {
    float x;
    float y;
    float z;
    Vec3_140940700() {}
    Vec3_140940700(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3_140940700 operator-() const { return Vec3_140940700(-x, -y, -z); }
    Vec3_140940700 operator-(const Vec3_140940700& o) const { return Vec3_140940700(x - o.x, y - o.y, z - o.z); }
    Vec3_140940700 operator+(const Vec3_140940700& o) const { return Vec3_140940700(x + o.x, y + o.y, z + o.z); }
    Vec3_140940700& operator+=(const Vec3_140940700& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3_140940700& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3_140940700& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB_140940700 {
    Vec3_140940700 minPt;
    Vec3_140940700 maxPt;
    Vec3_140940700 Support(const Vec3_140940700& d) const {
        return Vec3_140940700(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point_140940700 {
    Vec3_140940700 pt;
    Vec3_140940700 Support(const Vec3_140940700&) const { return pt; }
};

struct ShapeA_140940700 {
    uint32_t headerData[1];
    Vec3_140940700 pt;
};
struct ShapeB_140940700 {
    uint64_t headerData[1];
    Point_140940700 base;
    Vec3_140940700 sweep1;
    Vec3_140940700 Support(const Vec3_140940700& d) const {
        Vec3_140940700 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs point(s1))
Vec3_140940700 ComputeSupportDiff_140940700(const ShapeA_140940700& a, const ShapeB_140940700& b, const Vec3_140940700& dir) {
    Vec3_140940700 supA = a.pt;
    Vec3_140940700 negDir = -dir;
    Vec3_140940700 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace f4m_140940700

// @f4 0x1409407f0
namespace f4m_1409407f0 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x18.
struct DirectedShape18 {
    uint32_t unk00;      // 00
    char part[0x14];     // 04
    Float3 direction;    // 18
};

Float3* FUN_1408cb7c0(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* FUN_1409407f0(Float3* result, void* object, const Float3* along)
{
    DirectedShape18* shape = static_cast<DirectedShape18*>(object);
    FUN_1408cb7c0(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace f4m_1409407f0

// @f4 0x140940a10
namespace f4m_140940a10 {
// src: modding community (NiPoint3_140940a10)
struct NiPoint3_140940a10 {
    float x;
    float y;
    float z;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> as the inline code lays it out (vtable by DAT_ address,
// then the base destructor's IAllocatorFunctor vtable store).  src: containers lesson
extern void* DAT_142c5bf48[];
extern void* DAT_142c496c8[];
struct SmallFunctor140940a10 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140940a10 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140940a10* heap;
        NiPoint3_140940a10 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140940a10* allocator) throw();

// BSTSmallArray<NiPoint3_140940a10, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140940a10 {
    SmallAllocator140940a10 allocator;
    BSTArrayBase base;

    void Init()
    {
        allocator.capacity = 0;
        allocator.isLocal = 1;
        FUN_141b10d00(&base);
    }
    void Release()
    {
        if (Data()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    NiPoint3_140940a10* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140940a10& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140940a10& point)
    {
        SmallFunctor140940a10 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140940a10* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140940a10;
struct ShapeB140940a10;

extern const NiPoint3_140940a10 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140940a10* FUN_14091d360(NiPoint3_140940a10* out, const ShapeA140940a10* a, const ShapeB140940a10* b, const NiPoint3_140940a10* direction) throw();
bool FUN_1408cc180(Simplex140940a10* simplex, NiPoint3_140940a10* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140940a10(const ShapeA140940a10* a, const ShapeB140940a10* b)
{
    Simplex140940a10 simplex;
    simplex.Init();
    NiPoint3_140940a10 support;
    simplex.PushBack(*FUN_14091d360(&support, a, b, &DAT_1438487a0));
    NiPoint3_140940a10 direction;
    {
        NiPoint3_140940a10& last = simplex.Back();
        float z = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.z), _mm_load_ss(&DAT_142c49190)));
        float y = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.y), _mm_load_ss(&DAT_142c49190)));
        float x = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.x), _mm_load_ss(&DAT_142c49190)));
        direction.x = x;
        direction.y = y;
        direction.z = z;
    }
    char result = -1;
    uint32_t step = 0;
    while (result == -1) {
        if (step >= 20)
            break;
        simplex.PushBack(*FUN_14091d360(&support, a, b, &direction));
        NiPoint3_140940a10& last = simplex.Back();
        if (!(direction.x * last.x + direction.y * last.y + direction.z * last.z >= 0.0f))
            result = 0;
        else if (FUN_1408cc180(&simplex, &direction))
            result = 1;
        ++step;
    }
    bool hit = result == 1;
    simplex.Release();
    return hit;
}
}   // namespace f4m_140940a10

// @f4 0x140940ca0
namespace f4m_140940ca0 {
// src: modding community (NiPoint3_140940ca0)
struct NiPoint3_140940ca0 {
    float x;
    float y;
    float z;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> as the inline code lays it out (vtable by DAT_ address,
// then the base destructor's IAllocatorFunctor vtable store).  src: containers lesson
extern void* DAT_142c5bf48[];
extern void* DAT_142c496c8[];
struct SmallFunctor140940ca0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140940ca0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140940ca0* heap;
        NiPoint3_140940ca0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140940ca0* allocator) throw();

// BSTSmallArray<NiPoint3_140940ca0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140940ca0 {
    SmallAllocator140940ca0 allocator;
    BSTArrayBase base;

    void Init()
    {
        allocator.capacity = 0;
        allocator.isLocal = 1;
        FUN_141b10d00(&base);
    }
    void Release()
    {
        if (Data()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    NiPoint3_140940ca0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140940ca0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140940ca0& point)
    {
        SmallFunctor140940ca0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140940ca0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140940ca0;
struct ShapeB140940ca0;

extern const NiPoint3_140940ca0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140940ca0* FUN_14091d5a0(NiPoint3_140940ca0* out, const ShapeA140940ca0* a, const ShapeB140940ca0* b, const NiPoint3_140940ca0* direction) throw();
bool FUN_1408cc180(Simplex140940ca0* simplex, NiPoint3_140940ca0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140940ca0(const ShapeA140940ca0* a, const ShapeB140940ca0* b)
{
    Simplex140940ca0 simplex;
    simplex.Init();
    NiPoint3_140940ca0 support;
    simplex.PushBack(*FUN_14091d5a0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140940ca0 direction;
    {
        NiPoint3_140940ca0& last = simplex.Back();
        float z = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.z), _mm_load_ss(&DAT_142c49190)));
        float y = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.y), _mm_load_ss(&DAT_142c49190)));
        float x = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.x), _mm_load_ss(&DAT_142c49190)));
        direction.x = x;
        direction.y = y;
        direction.z = z;
    }
    char result = -1;
    uint32_t step = 0;
    while (result == -1) {
        if (step >= 20)
            break;
        simplex.PushBack(*FUN_14091d5a0(&support, a, b, &direction));
        NiPoint3_140940ca0& last = simplex.Back();
        if (!(direction.x * last.x + direction.y * last.y + direction.z * last.z >= 0.0f))
            result = 0;
        else if (FUN_1408cc180(&simplex, &direction))
            result = 1;
        ++step;
    }
    bool hit = result == 1;
    simplex.Release();
    return hit;
}
}   // namespace f4m_140940ca0

// @f4 0x140940f30
namespace f4m_140940f30 {
// src: modding community (NiPoint3_140940f30)
struct NiPoint3_140940f30 {
    float x;
    float y;
    float z;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> as the inline code lays it out (vtable by DAT_ address,
// then the base destructor's IAllocatorFunctor vtable store).  src: containers lesson
extern void* DAT_142c5bf48[];
extern void* DAT_142c496c8[];
struct SmallFunctor140940f30 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140940f30 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140940f30* heap;
        NiPoint3_140940f30 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140940f30* allocator) throw();

// BSTSmallArray<NiPoint3_140940f30, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140940f30 {
    SmallAllocator140940f30 allocator;
    BSTArrayBase base;

    void Init()
    {
        allocator.capacity = 0;
        allocator.isLocal = 1;
        FUN_141b10d00(&base);
    }
    void Release()
    {
        if (Data()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    NiPoint3_140940f30* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140940f30& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140940f30& point)
    {
        SmallFunctor140940f30 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140940f30* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140940f30;
struct ShapeB140940f30;

extern const NiPoint3_140940f30 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140940f30* FUN_14091d7b0(NiPoint3_140940f30* out, const ShapeA140940f30* a, const ShapeB140940f30* b, const NiPoint3_140940f30* direction) throw();
bool FUN_1408cc180(Simplex140940f30* simplex, NiPoint3_140940f30* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140940f30(const ShapeA140940f30* a, const ShapeB140940f30* b)
{
    Simplex140940f30 simplex;
    simplex.Init();
    NiPoint3_140940f30 support;
    simplex.PushBack(*FUN_14091d7b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140940f30 direction;
    {
        NiPoint3_140940f30& last = simplex.Back();
        float z = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.z), _mm_load_ss(&DAT_142c49190)));
        float y = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.y), _mm_load_ss(&DAT_142c49190)));
        float x = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(last.x), _mm_load_ss(&DAT_142c49190)));
        direction.x = x;
        direction.y = y;
        direction.z = z;
    }
    char result = -1;
    uint32_t step = 0;
    while (result == -1) {
        if (step >= 20)
            break;
        simplex.PushBack(*FUN_14091d7b0(&support, a, b, &direction));
        NiPoint3_140940f30& last = simplex.Back();
        if (!(direction.x * last.x + direction.y * last.y + direction.z * last.z >= 0.0f))
            result = 0;
        else if (FUN_1408cc180(&simplex, &direction))
            result = 1;
        ++step;
    }
    bool hit = result == 1;
    simplex.Release();
    return hit;
}
}   // namespace f4m_140940f30
