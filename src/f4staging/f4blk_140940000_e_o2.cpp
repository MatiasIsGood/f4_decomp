// src/f4staging/f4blk_140940000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14094e1d0
namespace f4m_14094e1d0 {
// src: modding community (NiPoint3_14094e1d0)
struct NiPoint3_14094e1d0 {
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
struct SmallFunctor14094e1d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094e1d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094e1d0* heap;
        NiPoint3_14094e1d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094e1d0* allocator) throw();

// BSTSmallArray<NiPoint3_14094e1d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094e1d0 {
    SmallAllocator14094e1d0 allocator;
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

    NiPoint3_14094e1d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094e1d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094e1d0& point)
    {
        SmallFunctor14094e1d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094e1d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094e1d0;
struct ShapeB14094e1d0;

extern const NiPoint3_14094e1d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094e1d0* FUN_140926ec0(NiPoint3_14094e1d0* out, const ShapeA14094e1d0* a, const ShapeB14094e1d0* b, const NiPoint3_14094e1d0* direction) throw();
bool FUN_1408cc180(Simplex14094e1d0* simplex, NiPoint3_14094e1d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094e1d0(const ShapeA14094e1d0* a, const ShapeB14094e1d0* b)
{
    Simplex14094e1d0 simplex;
    simplex.Init();
    NiPoint3_14094e1d0 support;
    simplex.PushBack(*FUN_140926ec0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094e1d0 direction;
    {
        NiPoint3_14094e1d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140926ec0(&support, a, b, &direction));
        NiPoint3_14094e1d0& last = simplex.Back();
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
}   // namespace f4m_14094e1d0

// @f4 0x14094e460
namespace f4m_14094e460 {
// src: modding community (NiPoint3_14094e460)
struct NiPoint3_14094e460 {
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
struct SmallFunctor14094e460 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094e460 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094e460* heap;
        NiPoint3_14094e460 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094e460* allocator) throw();

// BSTSmallArray<NiPoint3_14094e460, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094e460 {
    SmallAllocator14094e460 allocator;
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

    NiPoint3_14094e460* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094e460& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094e460& point)
    {
        SmallFunctor14094e460 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094e460* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094e460;
struct ShapeB14094e460;

extern const NiPoint3_14094e460 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094e460* FUN_140927130(NiPoint3_14094e460* out, const ShapeA14094e460* a, const ShapeB14094e460* b, const NiPoint3_14094e460* direction) throw();
bool FUN_1408cc180(Simplex14094e460* simplex, NiPoint3_14094e460* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094e460(const ShapeA14094e460* a, const ShapeB14094e460* b)
{
    Simplex14094e460 simplex;
    simplex.Init();
    NiPoint3_14094e460 support;
    simplex.PushBack(*FUN_140927130(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094e460 direction;
    {
        NiPoint3_14094e460& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927130(&support, a, b, &direction));
        NiPoint3_14094e460& last = simplex.Back();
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
}   // namespace f4m_14094e460

// @f4 0x14094e6f0
namespace f4m_14094e6f0 {
// src: modding community (NiPoint3_14094e6f0)
struct NiPoint3_14094e6f0 {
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
struct SmallFunctor14094e6f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094e6f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094e6f0* heap;
        NiPoint3_14094e6f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094e6f0* allocator) throw();

// BSTSmallArray<NiPoint3_14094e6f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094e6f0 {
    SmallAllocator14094e6f0 allocator;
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

    NiPoint3_14094e6f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094e6f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094e6f0& point)
    {
        SmallFunctor14094e6f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094e6f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094e6f0;
struct ShapeB14094e6f0;

extern const NiPoint3_14094e6f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094e6f0* FUN_140927360(NiPoint3_14094e6f0* out, const ShapeA14094e6f0* a, const ShapeB14094e6f0* b, const NiPoint3_14094e6f0* direction) throw();
bool FUN_1408cc180(Simplex14094e6f0* simplex, NiPoint3_14094e6f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094e6f0(const ShapeA14094e6f0* a, const ShapeB14094e6f0* b)
{
    Simplex14094e6f0 simplex;
    simplex.Init();
    NiPoint3_14094e6f0 support;
    simplex.PushBack(*FUN_140927360(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094e6f0 direction;
    {
        NiPoint3_14094e6f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927360(&support, a, b, &direction));
        NiPoint3_14094e6f0& last = simplex.Back();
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
}   // namespace f4m_14094e6f0

// @f4 0x14094e980
namespace f4m_14094e980 {
// src: modding community (NiPoint3_14094e980)
struct NiPoint3_14094e980 {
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
struct SmallFunctor14094e980 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094e980 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094e980* heap;
        NiPoint3_14094e980 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094e980* allocator) throw();

// BSTSmallArray<NiPoint3_14094e980, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094e980 {
    SmallAllocator14094e980 allocator;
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

    NiPoint3_14094e980* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094e980& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094e980& point)
    {
        SmallFunctor14094e980 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094e980* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094e980;
struct ShapeB14094e980;

extern const NiPoint3_14094e980 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094e980* FUN_140927550(NiPoint3_14094e980* out, const ShapeA14094e980* a, const ShapeB14094e980* b, const NiPoint3_14094e980* direction) throw();
bool FUN_1408cc180(Simplex14094e980* simplex, NiPoint3_14094e980* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094e980(const ShapeA14094e980* a, const ShapeB14094e980* b)
{
    Simplex14094e980 simplex;
    simplex.Init();
    NiPoint3_14094e980 support;
    simplex.PushBack(*FUN_140927550(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094e980 direction;
    {
        NiPoint3_14094e980& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927550(&support, a, b, &direction));
        NiPoint3_14094e980& last = simplex.Back();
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
}   // namespace f4m_14094e980

// @f4 0x14094ec10
namespace f4m_14094ec10 {
// src: modding community (NiPoint3_14094ec10)
struct NiPoint3_14094ec10 {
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
struct SmallFunctor14094ec10 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094ec10 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094ec10* heap;
        NiPoint3_14094ec10 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094ec10* allocator) throw();

// BSTSmallArray<NiPoint3_14094ec10, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094ec10 {
    SmallAllocator14094ec10 allocator;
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

    NiPoint3_14094ec10* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094ec10& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094ec10& point)
    {
        SmallFunctor14094ec10 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094ec10* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094ec10;
struct ShapeB14094ec10;

extern const NiPoint3_14094ec10 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094ec10* FUN_140927740(NiPoint3_14094ec10* out, const ShapeA14094ec10* a, const ShapeB14094ec10* b, const NiPoint3_14094ec10* direction) throw();
bool FUN_1408cc180(Simplex14094ec10* simplex, NiPoint3_14094ec10* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094ec10(const ShapeA14094ec10* a, const ShapeB14094ec10* b)
{
    Simplex14094ec10 simplex;
    simplex.Init();
    NiPoint3_14094ec10 support;
    simplex.PushBack(*FUN_140927740(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094ec10 direction;
    {
        NiPoint3_14094ec10& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927740(&support, a, b, &direction));
        NiPoint3_14094ec10& last = simplex.Back();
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
}   // namespace f4m_14094ec10

// @f4 0x14094eea0
namespace f4m_14094eea0 {
// src: modding community (NiPoint3_14094eea0)
struct NiPoint3_14094eea0 {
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
struct SmallFunctor14094eea0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094eea0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094eea0* heap;
        NiPoint3_14094eea0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094eea0* allocator) throw();

// BSTSmallArray<NiPoint3_14094eea0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094eea0 {
    SmallAllocator14094eea0 allocator;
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

    NiPoint3_14094eea0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094eea0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094eea0& point)
    {
        SmallFunctor14094eea0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094eea0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094eea0;
struct ShapeB14094eea0;

extern const NiPoint3_14094eea0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094eea0* FUN_140927930(NiPoint3_14094eea0* out, const ShapeA14094eea0* a, const ShapeB14094eea0* b, const NiPoint3_14094eea0* direction) throw();
bool FUN_1408cc180(Simplex14094eea0* simplex, NiPoint3_14094eea0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094eea0(const ShapeA14094eea0* a, const ShapeB14094eea0* b)
{
    Simplex14094eea0 simplex;
    simplex.Init();
    NiPoint3_14094eea0 support;
    simplex.PushBack(*FUN_140927930(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094eea0 direction;
    {
        NiPoint3_14094eea0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927930(&support, a, b, &direction));
        NiPoint3_14094eea0& last = simplex.Back();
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
}   // namespace f4m_14094eea0
