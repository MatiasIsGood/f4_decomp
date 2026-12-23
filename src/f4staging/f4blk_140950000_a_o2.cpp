// src/f4staging/f4blk_140950000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14095a410
namespace f4m_14095a410 {
// src: modding community (NiPoint3_14095a410)
struct NiPoint3_14095a410 {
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
struct SmallFunctor14095a410 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095a410 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095a410* heap;
        NiPoint3_14095a410 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095a410* allocator) throw();

// BSTSmallArray<NiPoint3_14095a410, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095a410 {
    SmallAllocator14095a410 allocator;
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

    NiPoint3_14095a410* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095a410& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095a410& point)
    {
        SmallFunctor14095a410 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095a410* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095a410;
struct ShapeB14095a410;

extern const NiPoint3_14095a410 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095a410* FUN_14092e6e0(NiPoint3_14095a410* out, const ShapeA14095a410* a, const ShapeB14095a410* b, const NiPoint3_14095a410* direction) throw();
bool FUN_1408cc180(Simplex14095a410* simplex, NiPoint3_14095a410* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095a410(const ShapeA14095a410* a, const ShapeB14095a410* b)
{
    Simplex14095a410 simplex;
    simplex.Init();
    NiPoint3_14095a410 support;
    simplex.PushBack(*FUN_14092e6e0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095a410 direction;
    {
        NiPoint3_14095a410& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092e6e0(&support, a, b, &direction));
        NiPoint3_14095a410& last = simplex.Back();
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
}   // namespace f4m_14095a410

// @f4 0x14095a6a0
namespace f4m_14095a6a0 {
// src: modding community (NiPoint3_14095a6a0)
struct NiPoint3_14095a6a0 {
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
struct SmallFunctor14095a6a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095a6a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095a6a0* heap;
        NiPoint3_14095a6a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095a6a0* allocator) throw();

// BSTSmallArray<NiPoint3_14095a6a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095a6a0 {
    SmallAllocator14095a6a0 allocator;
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

    NiPoint3_14095a6a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095a6a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095a6a0& point)
    {
        SmallFunctor14095a6a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095a6a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095a6a0;
struct ShapeB14095a6a0;

extern const NiPoint3_14095a6a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095a6a0* FUN_14092e890(NiPoint3_14095a6a0* out, const ShapeA14095a6a0* a, const ShapeB14095a6a0* b, const NiPoint3_14095a6a0* direction) throw();
bool FUN_1408cc180(Simplex14095a6a0* simplex, NiPoint3_14095a6a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095a6a0(const ShapeA14095a6a0* a, const ShapeB14095a6a0* b)
{
    Simplex14095a6a0 simplex;
    simplex.Init();
    NiPoint3_14095a6a0 support;
    simplex.PushBack(*FUN_14092e890(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095a6a0 direction;
    {
        NiPoint3_14095a6a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092e890(&support, a, b, &direction));
        NiPoint3_14095a6a0& last = simplex.Back();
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
}   // namespace f4m_14095a6a0

// @f4 0x14095a930
namespace f4m_14095a930 {
// src: modding community (NiPoint3_14095a930)
struct NiPoint3_14095a930 {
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
struct SmallFunctor14095a930 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095a930 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095a930* heap;
        NiPoint3_14095a930 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095a930* allocator) throw();

// BSTSmallArray<NiPoint3_14095a930, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095a930 {
    SmallAllocator14095a930 allocator;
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

    NiPoint3_14095a930* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095a930& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095a930& point)
    {
        SmallFunctor14095a930 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095a930* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095a930;
struct ShapeB14095a930;

extern const NiPoint3_14095a930 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095a930* FUN_14092ead0(NiPoint3_14095a930* out, const ShapeA14095a930* a, const ShapeB14095a930* b, const NiPoint3_14095a930* direction) throw();
bool FUN_1408cc180(Simplex14095a930* simplex, NiPoint3_14095a930* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095a930(const ShapeA14095a930* a, const ShapeB14095a930* b)
{
    Simplex14095a930 simplex;
    simplex.Init();
    NiPoint3_14095a930 support;
    simplex.PushBack(*FUN_14092ead0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095a930 direction;
    {
        NiPoint3_14095a930& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ead0(&support, a, b, &direction));
        NiPoint3_14095a930& last = simplex.Back();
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
}   // namespace f4m_14095a930

// @f4 0x14095abc0
namespace f4m_14095abc0 {
// src: modding community (NiPoint3_14095abc0)
struct NiPoint3_14095abc0 {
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
struct SmallFunctor14095abc0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095abc0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095abc0* heap;
        NiPoint3_14095abc0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095abc0* allocator) throw();

// BSTSmallArray<NiPoint3_14095abc0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095abc0 {
    SmallAllocator14095abc0 allocator;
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

    NiPoint3_14095abc0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095abc0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095abc0& point)
    {
        SmallFunctor14095abc0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095abc0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095abc0;
struct ShapeB14095abc0;

extern const NiPoint3_14095abc0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095abc0* FUN_14092ece0(NiPoint3_14095abc0* out, const ShapeA14095abc0* a, const ShapeB14095abc0* b, const NiPoint3_14095abc0* direction) throw();
bool FUN_1408cc180(Simplex14095abc0* simplex, NiPoint3_14095abc0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095abc0(const ShapeA14095abc0* a, const ShapeB14095abc0* b)
{
    Simplex14095abc0 simplex;
    simplex.Init();
    NiPoint3_14095abc0 support;
    simplex.PushBack(*FUN_14092ece0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095abc0 direction;
    {
        NiPoint3_14095abc0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ece0(&support, a, b, &direction));
        NiPoint3_14095abc0& last = simplex.Back();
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
}   // namespace f4m_14095abc0

// @f4 0x14095ae50
namespace f4m_14095ae50 {
// src: modding community (NiPoint3_14095ae50)
struct NiPoint3_14095ae50 {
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
struct SmallFunctor14095ae50 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095ae50 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095ae50* heap;
        NiPoint3_14095ae50 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095ae50* allocator) throw();

// BSTSmallArray<NiPoint3_14095ae50, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095ae50 {
    SmallAllocator14095ae50 allocator;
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

    NiPoint3_14095ae50* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095ae50& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095ae50& point)
    {
        SmallFunctor14095ae50 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095ae50* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095ae50;
struct ShapeB14095ae50;

extern const NiPoint3_14095ae50 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095ae50* FUN_14092eed0(NiPoint3_14095ae50* out, const ShapeA14095ae50* a, const ShapeB14095ae50* b, const NiPoint3_14095ae50* direction) throw();
bool FUN_1408cc180(Simplex14095ae50* simplex, NiPoint3_14095ae50* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095ae50(const ShapeA14095ae50* a, const ShapeB14095ae50* b)
{
    Simplex14095ae50 simplex;
    simplex.Init();
    NiPoint3_14095ae50 support;
    simplex.PushBack(*FUN_14092eed0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095ae50 direction;
    {
        NiPoint3_14095ae50& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092eed0(&support, a, b, &direction));
        NiPoint3_14095ae50& last = simplex.Back();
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
}   // namespace f4m_14095ae50
