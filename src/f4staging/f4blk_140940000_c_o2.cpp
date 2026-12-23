// src/f4staging/f4blk_140940000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14094c1a0
namespace f4m_14094c1a0 {
// src: modding community (NiPoint3_14094c1a0)
struct NiPoint3_14094c1a0 {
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
struct SmallFunctor14094c1a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094c1a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094c1a0* heap;
        NiPoint3_14094c1a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094c1a0* allocator) throw();

// BSTSmallArray<NiPoint3_14094c1a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094c1a0 {
    SmallAllocator14094c1a0 allocator;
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

    NiPoint3_14094c1a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094c1a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094c1a0& point)
    {
        SmallFunctor14094c1a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094c1a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094c1a0;
struct ShapeB14094c1a0;

extern const NiPoint3_14094c1a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094c1a0* FUN_140925890(NiPoint3_14094c1a0* out, const ShapeA14094c1a0* a, const ShapeB14094c1a0* b, const NiPoint3_14094c1a0* direction) throw();
bool FUN_1408cc180(Simplex14094c1a0* simplex, NiPoint3_14094c1a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094c1a0(const ShapeA14094c1a0* a, const ShapeB14094c1a0* b)
{
    Simplex14094c1a0 simplex;
    simplex.Init();
    NiPoint3_14094c1a0 support;
    simplex.PushBack(*FUN_140925890(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094c1a0 direction;
    {
        NiPoint3_14094c1a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140925890(&support, a, b, &direction));
        NiPoint3_14094c1a0& last = simplex.Back();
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
}   // namespace f4m_14094c1a0

// @f4 0x14094c430
namespace f4m_14094c430 {
// src: modding community (NiPoint3_14094c430)
struct NiPoint3_14094c430 {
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
struct SmallFunctor14094c430 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094c430 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094c430* heap;
        NiPoint3_14094c430 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094c430* allocator) throw();

// BSTSmallArray<NiPoint3_14094c430, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094c430 {
    SmallAllocator14094c430 allocator;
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

    NiPoint3_14094c430* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094c430& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094c430& point)
    {
        SmallFunctor14094c430 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094c430* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094c430;
struct ShapeB14094c430;

extern const NiPoint3_14094c430 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094c430* FUN_140925a10(NiPoint3_14094c430* out, const ShapeA14094c430* a, const ShapeB14094c430* b, const NiPoint3_14094c430* direction) throw();
bool FUN_1408cc180(Simplex14094c430* simplex, NiPoint3_14094c430* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094c430(const ShapeA14094c430* a, const ShapeB14094c430* b)
{
    Simplex14094c430 simplex;
    simplex.Init();
    NiPoint3_14094c430 support;
    simplex.PushBack(*FUN_140925a10(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094c430 direction;
    {
        NiPoint3_14094c430& last = simplex.Back();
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
        simplex.PushBack(*FUN_140925a10(&support, a, b, &direction));
        NiPoint3_14094c430& last = simplex.Back();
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
}   // namespace f4m_14094c430

// @f4 0x14094c6c0
namespace f4m_14094c6c0 {
// src: modding community (NiPoint3_14094c6c0)
struct NiPoint3_14094c6c0 {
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
struct SmallFunctor14094c6c0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094c6c0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094c6c0* heap;
        NiPoint3_14094c6c0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094c6c0* allocator) throw();

// BSTSmallArray<NiPoint3_14094c6c0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094c6c0 {
    SmallAllocator14094c6c0 allocator;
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

    NiPoint3_14094c6c0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094c6c0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094c6c0& point)
    {
        SmallFunctor14094c6c0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094c6c0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094c6c0;
struct ShapeB14094c6c0;

extern const NiPoint3_14094c6c0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094c6c0* FUN_140925b90(NiPoint3_14094c6c0* out, const ShapeA14094c6c0* a, const ShapeB14094c6c0* b, const NiPoint3_14094c6c0* direction) throw();
bool FUN_1408cc180(Simplex14094c6c0* simplex, NiPoint3_14094c6c0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094c6c0(const ShapeA14094c6c0* a, const ShapeB14094c6c0* b)
{
    Simplex14094c6c0 simplex;
    simplex.Init();
    NiPoint3_14094c6c0 support;
    simplex.PushBack(*FUN_140925b90(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094c6c0 direction;
    {
        NiPoint3_14094c6c0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140925b90(&support, a, b, &direction));
        NiPoint3_14094c6c0& last = simplex.Back();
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
}   // namespace f4m_14094c6c0

// @f4 0x14094c950
namespace f4m_14094c950 {
// src: modding community (NiPoint3_14094c950)
struct NiPoint3_14094c950 {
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
struct SmallFunctor14094c950 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094c950 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094c950* heap;
        NiPoint3_14094c950 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094c950* allocator) throw();

// BSTSmallArray<NiPoint3_14094c950, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094c950 {
    SmallAllocator14094c950 allocator;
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

    NiPoint3_14094c950* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094c950& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094c950& point)
    {
        SmallFunctor14094c950 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094c950* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094c950;
struct ShapeB14094c950;

extern const NiPoint3_14094c950 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094c950* FUN_140925d10(NiPoint3_14094c950* out, const ShapeA14094c950* a, const ShapeB14094c950* b, const NiPoint3_14094c950* direction) throw();
bool FUN_1408cc180(Simplex14094c950* simplex, NiPoint3_14094c950* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094c950(const ShapeA14094c950* a, const ShapeB14094c950* b)
{
    Simplex14094c950 simplex;
    simplex.Init();
    NiPoint3_14094c950 support;
    simplex.PushBack(*FUN_140925d10(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094c950 direction;
    {
        NiPoint3_14094c950& last = simplex.Back();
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
        simplex.PushBack(*FUN_140925d10(&support, a, b, &direction));
        NiPoint3_14094c950& last = simplex.Back();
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
}   // namespace f4m_14094c950

// @f4 0x14094cbe0
namespace f4m_14094cbe0 {
// src: modding community (NiPoint3_14094cbe0)
struct NiPoint3_14094cbe0 {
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
struct SmallFunctor14094cbe0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094cbe0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094cbe0* heap;
        NiPoint3_14094cbe0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094cbe0* allocator) throw();

// BSTSmallArray<NiPoint3_14094cbe0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094cbe0 {
    SmallAllocator14094cbe0 allocator;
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

    NiPoint3_14094cbe0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094cbe0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094cbe0& point)
    {
        SmallFunctor14094cbe0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094cbe0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094cbe0;
struct ShapeB14094cbe0;

extern const NiPoint3_14094cbe0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094cbe0* FUN_140925e90(NiPoint3_14094cbe0* out, const ShapeA14094cbe0* a, const ShapeB14094cbe0* b, const NiPoint3_14094cbe0* direction) throw();
bool FUN_1408cc180(Simplex14094cbe0* simplex, NiPoint3_14094cbe0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094cbe0(const ShapeA14094cbe0* a, const ShapeB14094cbe0* b)
{
    Simplex14094cbe0 simplex;
    simplex.Init();
    NiPoint3_14094cbe0 support;
    simplex.PushBack(*FUN_140925e90(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094cbe0 direction;
    {
        NiPoint3_14094cbe0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140925e90(&support, a, b, &direction));
        NiPoint3_14094cbe0& last = simplex.Back();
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
}   // namespace f4m_14094cbe0
