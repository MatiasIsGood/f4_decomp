// src/f4staging/f4blk_140960000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409621e0
namespace f4m_1409621e0 {
// src: modding community (NiPoint3_1409621e0)
struct NiPoint3_1409621e0 {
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
struct SmallFunctor1409621e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409621e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409621e0* heap;
        NiPoint3_1409621e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409621e0* allocator) throw();

// BSTSmallArray<NiPoint3_1409621e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409621e0 {
    SmallAllocator1409621e0 allocator;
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

    NiPoint3_1409621e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409621e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409621e0& point)
    {
        SmallFunctor1409621e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409621e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409621e0;
struct ShapeB1409621e0;

extern const NiPoint3_1409621e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409621e0* FUN_140933970(NiPoint3_1409621e0* out, const ShapeA1409621e0* a, const ShapeB1409621e0* b, const NiPoint3_1409621e0* direction) throw();
bool FUN_1408cc180(Simplex1409621e0* simplex, NiPoint3_1409621e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409621e0(const ShapeA1409621e0* a, const ShapeB1409621e0* b)
{
    Simplex1409621e0 simplex;
    simplex.Init();
    NiPoint3_1409621e0 support;
    simplex.PushBack(*FUN_140933970(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409621e0 direction;
    {
        NiPoint3_1409621e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140933970(&support, a, b, &direction));
        NiPoint3_1409621e0& last = simplex.Back();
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
}   // namespace f4m_1409621e0

// @f4 0x140962470
namespace f4m_140962470 {
// src: modding community (NiPoint3_140962470)
struct NiPoint3_140962470 {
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
struct SmallFunctor140962470 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140962470 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140962470* heap;
        NiPoint3_140962470 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140962470* allocator) throw();

// BSTSmallArray<NiPoint3_140962470, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140962470 {
    SmallAllocator140962470 allocator;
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

    NiPoint3_140962470* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140962470& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140962470& point)
    {
        SmallFunctor140962470 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140962470* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140962470;
struct ShapeB140962470;

extern const NiPoint3_140962470 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140962470* FUN_140933b20(NiPoint3_140962470* out, const ShapeA140962470* a, const ShapeB140962470* b, const NiPoint3_140962470* direction) throw();
bool FUN_1408cc180(Simplex140962470* simplex, NiPoint3_140962470* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140962470(const ShapeA140962470* a, const ShapeB140962470* b)
{
    Simplex140962470 simplex;
    simplex.Init();
    NiPoint3_140962470 support;
    simplex.PushBack(*FUN_140933b20(&support, a, b, &DAT_1438487a0));
    NiPoint3_140962470 direction;
    {
        NiPoint3_140962470& last = simplex.Back();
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
        simplex.PushBack(*FUN_140933b20(&support, a, b, &direction));
        NiPoint3_140962470& last = simplex.Back();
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
}   // namespace f4m_140962470
