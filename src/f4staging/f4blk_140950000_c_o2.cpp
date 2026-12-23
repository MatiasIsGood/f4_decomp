// src/f4staging/f4blk_140950000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14095c040
namespace f4m_14095c040 {
// src: modding community (NiPoint3_14095c040)
struct NiPoint3_14095c040 {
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
struct SmallFunctor14095c040 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095c040 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095c040* heap;
        NiPoint3_14095c040 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095c040* allocator) throw();

// BSTSmallArray<NiPoint3_14095c040, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095c040 {
    SmallAllocator14095c040 allocator;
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

    NiPoint3_14095c040* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095c040& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095c040& point)
    {
        SmallFunctor14095c040 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095c040* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095c040;
struct ShapeB14095c040;

extern const NiPoint3_14095c040 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095c040* FUN_14092fc00(NiPoint3_14095c040* out, const ShapeA14095c040* a, const ShapeB14095c040* b, const NiPoint3_14095c040* direction) throw();
bool FUN_1408cc180(Simplex14095c040* simplex, NiPoint3_14095c040* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095c040(const ShapeA14095c040* a, const ShapeB14095c040* b)
{
    Simplex14095c040 simplex;
    simplex.Init();
    NiPoint3_14095c040 support;
    simplex.PushBack(*FUN_14092fc00(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095c040 direction;
    {
        NiPoint3_14095c040& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092fc00(&support, a, b, &direction));
        NiPoint3_14095c040& last = simplex.Back();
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
}   // namespace f4m_14095c040

// @f4 0x14095c2d0
namespace f4m_14095c2d0 {
// src: modding community (NiPoint3_14095c2d0)
struct NiPoint3_14095c2d0 {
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
struct SmallFunctor14095c2d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095c2d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095c2d0* heap;
        NiPoint3_14095c2d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095c2d0* allocator) throw();

// BSTSmallArray<NiPoint3_14095c2d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095c2d0 {
    SmallAllocator14095c2d0 allocator;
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

    NiPoint3_14095c2d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095c2d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095c2d0& point)
    {
        SmallFunctor14095c2d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095c2d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095c2d0;
struct ShapeB14095c2d0;

extern const NiPoint3_14095c2d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095c2d0* FUN_14092fdb0(NiPoint3_14095c2d0* out, const ShapeA14095c2d0* a, const ShapeB14095c2d0* b, const NiPoint3_14095c2d0* direction) throw();
bool FUN_1408cc180(Simplex14095c2d0* simplex, NiPoint3_14095c2d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095c2d0(const ShapeA14095c2d0* a, const ShapeB14095c2d0* b)
{
    Simplex14095c2d0 simplex;
    simplex.Init();
    NiPoint3_14095c2d0 support;
    simplex.PushBack(*FUN_14092fdb0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095c2d0 direction;
    {
        NiPoint3_14095c2d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092fdb0(&support, a, b, &direction));
        NiPoint3_14095c2d0& last = simplex.Back();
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
}   // namespace f4m_14095c2d0

// @f4 0x14095c560
namespace f4m_14095c560 {
// src: modding community (NiPoint3_14095c560)
struct NiPoint3_14095c560 {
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
struct SmallFunctor14095c560 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095c560 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095c560* heap;
        NiPoint3_14095c560 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095c560* allocator) throw();

// BSTSmallArray<NiPoint3_14095c560, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095c560 {
    SmallAllocator14095c560 allocator;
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

    NiPoint3_14095c560* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095c560& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095c560& point)
    {
        SmallFunctor14095c560 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095c560* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095c560;
struct ShapeB14095c560;

extern const NiPoint3_14095c560 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095c560* FUN_14092ff40(NiPoint3_14095c560* out, const ShapeA14095c560* a, const ShapeB14095c560* b, const NiPoint3_14095c560* direction) throw();
bool FUN_1408cc180(Simplex14095c560* simplex, NiPoint3_14095c560* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095c560(const ShapeA14095c560* a, const ShapeB14095c560* b)
{
    Simplex14095c560 simplex;
    simplex.Init();
    NiPoint3_14095c560 support;
    simplex.PushBack(*FUN_14092ff40(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095c560 direction;
    {
        NiPoint3_14095c560& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ff40(&support, a, b, &direction));
        NiPoint3_14095c560& last = simplex.Back();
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
}   // namespace f4m_14095c560

// @f4 0x14095c7f0
namespace f4m_14095c7f0 {
// src: modding community (NiPoint3_14095c7f0)
struct NiPoint3_14095c7f0 {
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
struct SmallFunctor14095c7f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095c7f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095c7f0* heap;
        NiPoint3_14095c7f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095c7f0* allocator) throw();

// BSTSmallArray<NiPoint3_14095c7f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095c7f0 {
    SmallAllocator14095c7f0 allocator;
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

    NiPoint3_14095c7f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095c7f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095c7f0& point)
    {
        SmallFunctor14095c7f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095c7f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095c7f0;
struct ShapeB14095c7f0;

extern const NiPoint3_14095c7f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095c7f0* FUN_140930060(NiPoint3_14095c7f0* out, const ShapeA14095c7f0* a, const ShapeB14095c7f0* b, const NiPoint3_14095c7f0* direction) throw();
bool FUN_1408cc180(Simplex14095c7f0* simplex, NiPoint3_14095c7f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095c7f0(const ShapeA14095c7f0* a, const ShapeB14095c7f0* b)
{
    Simplex14095c7f0 simplex;
    simplex.Init();
    NiPoint3_14095c7f0 support;
    simplex.PushBack(*FUN_140930060(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095c7f0 direction;
    {
        NiPoint3_14095c7f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930060(&support, a, b, &direction));
        NiPoint3_14095c7f0& last = simplex.Back();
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
}   // namespace f4m_14095c7f0

// @f4 0x14095ca80
namespace f4m_14095ca80 {
// src: modding community (NiPoint3_14095ca80)
struct NiPoint3_14095ca80 {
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
struct SmallFunctor14095ca80 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095ca80 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095ca80* heap;
        NiPoint3_14095ca80 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095ca80* allocator) throw();

// BSTSmallArray<NiPoint3_14095ca80, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095ca80 {
    SmallAllocator14095ca80 allocator;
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

    NiPoint3_14095ca80* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095ca80& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095ca80& point)
    {
        SmallFunctor14095ca80 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095ca80* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095ca80;
struct ShapeB14095ca80;

extern const NiPoint3_14095ca80 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095ca80* FUN_140930190(NiPoint3_14095ca80* out, const ShapeA14095ca80* a, const ShapeB14095ca80* b, const NiPoint3_14095ca80* direction) throw();
bool FUN_1408cc180(Simplex14095ca80* simplex, NiPoint3_14095ca80* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095ca80(const ShapeA14095ca80* a, const ShapeB14095ca80* b)
{
    Simplex14095ca80 simplex;
    simplex.Init();
    NiPoint3_14095ca80 support;
    simplex.PushBack(*FUN_140930190(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095ca80 direction;
    {
        NiPoint3_14095ca80& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930190(&support, a, b, &direction));
        NiPoint3_14095ca80& last = simplex.Back();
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
}   // namespace f4m_14095ca80

// @f4 0x14095cd10
namespace f4m_14095cd10 {
// src: modding community (NiPoint3_14095cd10)
struct NiPoint3_14095cd10 {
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
struct SmallFunctor14095cd10 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095cd10 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095cd10* heap;
        NiPoint3_14095cd10 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095cd10* allocator) throw();

// BSTSmallArray<NiPoint3_14095cd10, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095cd10 {
    SmallAllocator14095cd10 allocator;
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

    NiPoint3_14095cd10* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095cd10& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095cd10& point)
    {
        SmallFunctor14095cd10 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095cd10* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095cd10;
struct ShapeB14095cd10;

extern const NiPoint3_14095cd10 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095cd10* FUN_1409302c0(NiPoint3_14095cd10* out, const ShapeA14095cd10* a, const ShapeB14095cd10* b, const NiPoint3_14095cd10* direction) throw();
bool FUN_1408cc180(Simplex14095cd10* simplex, NiPoint3_14095cd10* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095cd10(const ShapeA14095cd10* a, const ShapeB14095cd10* b)
{
    Simplex14095cd10 simplex;
    simplex.Init();
    NiPoint3_14095cd10 support;
    simplex.PushBack(*FUN_1409302c0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095cd10 direction;
    {
        NiPoint3_14095cd10& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409302c0(&support, a, b, &direction));
        NiPoint3_14095cd10& last = simplex.Back();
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
}   // namespace f4m_14095cd10

// @f4 0x14095cfa0
namespace f4m_14095cfa0 {
// src: modding community (NiPoint3_14095cfa0)
struct NiPoint3_14095cfa0 {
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
struct SmallFunctor14095cfa0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095cfa0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095cfa0* heap;
        NiPoint3_14095cfa0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095cfa0* allocator) throw();

// BSTSmallArray<NiPoint3_14095cfa0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095cfa0 {
    SmallAllocator14095cfa0 allocator;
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

    NiPoint3_14095cfa0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095cfa0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095cfa0& point)
    {
        SmallFunctor14095cfa0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095cfa0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095cfa0;
struct ShapeB14095cfa0;

extern const NiPoint3_14095cfa0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095cfa0* FUN_1409303f0(NiPoint3_14095cfa0* out, const ShapeA14095cfa0* a, const ShapeB14095cfa0* b, const NiPoint3_14095cfa0* direction) throw();
bool FUN_1408cc180(Simplex14095cfa0* simplex, NiPoint3_14095cfa0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095cfa0(const ShapeA14095cfa0* a, const ShapeB14095cfa0* b)
{
    Simplex14095cfa0 simplex;
    simplex.Init();
    NiPoint3_14095cfa0 support;
    simplex.PushBack(*FUN_1409303f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095cfa0 direction;
    {
        NiPoint3_14095cfa0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409303f0(&support, a, b, &direction));
        NiPoint3_14095cfa0& last = simplex.Back();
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
}   // namespace f4m_14095cfa0
