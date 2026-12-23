// src/f4staging/f4blk_140950000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409576c0
namespace f4m_1409576c0 {
// src: modding community (NiPoint3_1409576c0)
struct NiPoint3_1409576c0 {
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
struct SmallFunctor1409576c0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409576c0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409576c0* heap;
        NiPoint3_1409576c0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409576c0* allocator) throw();

// BSTSmallArray<NiPoint3_1409576c0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409576c0 {
    SmallAllocator1409576c0 allocator;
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

    NiPoint3_1409576c0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409576c0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409576c0& point)
    {
        SmallFunctor1409576c0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409576c0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409576c0;
struct ShapeB1409576c0;

extern const NiPoint3_1409576c0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409576c0* FUN_14092d9d0(NiPoint3_1409576c0* out, const ShapeA1409576c0* a, const ShapeB1409576c0* b, const NiPoint3_1409576c0* direction) throw();
bool FUN_1408cc180(Simplex1409576c0* simplex, NiPoint3_1409576c0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409576c0(const ShapeA1409576c0* a, const ShapeB1409576c0* b)
{
    Simplex1409576c0 simplex;
    simplex.Init();
    NiPoint3_1409576c0 support;
    simplex.PushBack(*FUN_14092d9d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409576c0 direction;
    {
        NiPoint3_1409576c0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092d9d0(&support, a, b, &direction));
        NiPoint3_1409576c0& last = simplex.Back();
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
}   // namespace f4m_1409576c0

// @f4 0x140957950
namespace f4m_140957950 {
// src: modding community (NiPoint3_140957950)
struct NiPoint3_140957950 {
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
struct SmallFunctor140957950 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140957950 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140957950* heap;
        NiPoint3_140957950 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140957950* allocator) throw();

// BSTSmallArray<NiPoint3_140957950, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140957950 {
    SmallAllocator140957950 allocator;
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

    NiPoint3_140957950* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140957950& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140957950& point)
    {
        SmallFunctor140957950 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140957950* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140957950;
struct ShapeB140957950;

extern const NiPoint3_140957950 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140957950* FUN_14092db10(NiPoint3_140957950* out, const ShapeA140957950* a, const ShapeB140957950* b, const NiPoint3_140957950* direction) throw();
bool FUN_1408cc180(Simplex140957950* simplex, NiPoint3_140957950* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140957950(const ShapeA140957950* a, const ShapeB140957950* b)
{
    Simplex140957950 simplex;
    simplex.Init();
    NiPoint3_140957950 support;
    simplex.PushBack(*FUN_14092db10(&support, a, b, &DAT_1438487a0));
    NiPoint3_140957950 direction;
    {
        NiPoint3_140957950& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092db10(&support, a, b, &direction));
        NiPoint3_140957950& last = simplex.Back();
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
}   // namespace f4m_140957950

// @f4 0x140957be0
namespace f4m_140957be0 {
// src: modding community (NiPoint3_140957be0)
struct NiPoint3_140957be0 {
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
struct SmallFunctor140957be0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140957be0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140957be0* heap;
        NiPoint3_140957be0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140957be0* allocator) throw();

// BSTSmallArray<NiPoint3_140957be0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140957be0 {
    SmallAllocator140957be0 allocator;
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

    NiPoint3_140957be0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140957be0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140957be0& point)
    {
        SmallFunctor140957be0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140957be0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140957be0;
struct ShapeB140957be0;

extern const NiPoint3_140957be0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140957be0* FUN_14092dcc0(NiPoint3_140957be0* out, const ShapeA140957be0* a, const ShapeB140957be0* b, const NiPoint3_140957be0* direction) throw();
bool FUN_1408cc180(Simplex140957be0* simplex, NiPoint3_140957be0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140957be0(const ShapeA140957be0* a, const ShapeB140957be0* b)
{
    Simplex140957be0 simplex;
    simplex.Init();
    NiPoint3_140957be0 support;
    simplex.PushBack(*FUN_14092dcc0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140957be0 direction;
    {
        NiPoint3_140957be0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092dcc0(&support, a, b, &direction));
        NiPoint3_140957be0& last = simplex.Back();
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
}   // namespace f4m_140957be0

// @f4 0x140957e70
namespace f4m_140957e70 {
// src: modding community (NiPoint3_140957e70)
struct NiPoint3_140957e70 {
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
struct SmallFunctor140957e70 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140957e70 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140957e70* heap;
        NiPoint3_140957e70 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140957e70* allocator) throw();

// BSTSmallArray<NiPoint3_140957e70, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140957e70 {
    SmallAllocator140957e70 allocator;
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

    NiPoint3_140957e70* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140957e70& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140957e70& point)
    {
        SmallFunctor140957e70 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140957e70* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140957e70;
struct ShapeB140957e70;

extern const NiPoint3_140957e70 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140957e70* FUN_14092ddf0(NiPoint3_140957e70* out, const ShapeA140957e70* a, const ShapeB140957e70* b, const NiPoint3_140957e70* direction) throw();
bool FUN_1408cc180(Simplex140957e70* simplex, NiPoint3_140957e70* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140957e70(const ShapeA140957e70* a, const ShapeB140957e70* b)
{
    Simplex140957e70 simplex;
    simplex.Init();
    NiPoint3_140957e70 support;
    simplex.PushBack(*FUN_14092ddf0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140957e70 direction;
    {
        NiPoint3_140957e70& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ddf0(&support, a, b, &direction));
        NiPoint3_140957e70& last = simplex.Back();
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
}   // namespace f4m_140957e70
