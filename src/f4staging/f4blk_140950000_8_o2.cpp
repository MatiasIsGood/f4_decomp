// src/f4staging/f4blk_140950000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x140958100
namespace f4m_140958100 {
// src: modding community (NiPoint3_140958100)
struct NiPoint3_140958100 {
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
struct SmallFunctor140958100 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140958100 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140958100* heap;
        NiPoint3_140958100 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140958100* allocator) throw();

// BSTSmallArray<NiPoint3_140958100, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140958100 {
    SmallAllocator140958100 allocator;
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

    NiPoint3_140958100* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140958100& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140958100& point)
    {
        SmallFunctor140958100 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140958100* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140958100;
struct ShapeB140958100;

extern const NiPoint3_140958100 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140958100* FUN_14092df20(NiPoint3_140958100* out, const ShapeA140958100* a, const ShapeB140958100* b, const NiPoint3_140958100* direction) throw();
bool FUN_1408cc180(Simplex140958100* simplex, NiPoint3_140958100* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140958100(const ShapeA140958100* a, const ShapeB140958100* b)
{
    Simplex140958100 simplex;
    simplex.Init();
    NiPoint3_140958100 support;
    simplex.PushBack(*FUN_14092df20(&support, a, b, &DAT_1438487a0));
    NiPoint3_140958100 direction;
    {
        NiPoint3_140958100& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092df20(&support, a, b, &direction));
        NiPoint3_140958100& last = simplex.Back();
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
}   // namespace f4m_140958100

// @f4 0x140958390
namespace f4m_140958390 {
// src: modding community (NiPoint3_140958390)
struct NiPoint3_140958390 {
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
struct SmallFunctor140958390 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140958390 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140958390* heap;
        NiPoint3_140958390 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140958390* allocator) throw();

// BSTSmallArray<NiPoint3_140958390, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140958390 {
    SmallAllocator140958390 allocator;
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

    NiPoint3_140958390* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140958390& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140958390& point)
    {
        SmallFunctor140958390 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140958390* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140958390;
struct ShapeB140958390;

extern const NiPoint3_140958390 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140958390* FUN_14092e050(NiPoint3_140958390* out, const ShapeA140958390* a, const ShapeB140958390* b, const NiPoint3_140958390* direction) throw();
bool FUN_1408cc180(Simplex140958390* simplex, NiPoint3_140958390* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140958390(const ShapeA140958390* a, const ShapeB140958390* b)
{
    Simplex140958390 simplex;
    simplex.Init();
    NiPoint3_140958390 support;
    simplex.PushBack(*FUN_14092e050(&support, a, b, &DAT_1438487a0));
    NiPoint3_140958390 direction;
    {
        NiPoint3_140958390& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092e050(&support, a, b, &direction));
        NiPoint3_140958390& last = simplex.Back();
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
}   // namespace f4m_140958390

// @f4 0x140958a40
namespace f4m_140958a40 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0 ? Max.x : Min.x, dir.y > 0 ? Max.y : Min.y,
                    dir.z > 0 ? Max.z : Min.z);
  }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 p = mShape.Support(dir);
    float x = p.x, y = p.y, z = p.z;
    float sy = Translation.y, sx = Translation.x, sz = Translation.z;
    if (dir.x * sx + dir.y * sy + dir.z * sz > 0.0f) {
      x += sx;
      y += sy;
      z += sz;
    }
    return NiPoint3(x, y, z);
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  union {
    unsigned capacityAndFlags;
    struct {
      unsigned capacity : 31;
      unsigned local : 1;
    };
  };
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return capacityAndFlags & 0x80000000u ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern unsigned FUN_141b10d80(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11be0(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { FUN_141b10d00(this); }
  ~Simplex() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  void Push(const NiPoint3 &p) {
    unsigned cap = capacity;
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = FUN_141b10d80(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), cap,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

extern NiPoint3 FUN_1409382c0(const SweptShape<AABB> &,
                              const NiPoint3 &) throw();

template <>
// src: PC_PDB_2019 0x140958a40
bool CheckIntersection<SweptShape<AABB>, AABB>(const SweptShape<AABB> &arShape1,
                                               const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 initial;
  {
    NiPoint3 first = FUN_1409382c0(arShape1, DAT_1438487a0);
    NiPoint3 second = arShape2.Support(-DAT_1438487a0);
    initial = first - second;
  }
  simplex.Push(initial);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    NiPoint3 sup2 = arShape2.Support(-dir);
    simplex.Push(sup1 - sup2);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140958a40
