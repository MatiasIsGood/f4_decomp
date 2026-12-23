// src/f4staging/f4blk_140950000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140955050
namespace f4m_140955050 {
// src: modding community (NiPoint3_140955050)
struct NiPoint3_140955050 {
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
struct SmallFunctor140955050 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140955050 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140955050* heap;
        NiPoint3_140955050 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140955050* allocator) throw();

// BSTSmallArray<NiPoint3_140955050, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140955050 {
    SmallAllocator140955050 allocator;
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

    NiPoint3_140955050* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140955050& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140955050& point)
    {
        SmallFunctor140955050 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140955050* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140955050;
struct ShapeB140955050;

extern const NiPoint3_140955050 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140955050* FUN_14092bee0(NiPoint3_140955050* out, const ShapeA140955050* a, const ShapeB140955050* b, const NiPoint3_140955050* direction) throw();
bool FUN_1408cc180(Simplex140955050* simplex, NiPoint3_140955050* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140955050(const ShapeA140955050* a, const ShapeB140955050* b)
{
    Simplex140955050 simplex;
    simplex.Init();
    NiPoint3_140955050 support;
    simplex.PushBack(*FUN_14092bee0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140955050 direction;
    {
        NiPoint3_140955050& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092bee0(&support, a, b, &direction));
        NiPoint3_140955050& last = simplex.Back();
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
}   // namespace f4m_140955050

// @f4 0x1409552e0
namespace f4m_1409552e0 {
// src: modding community (NiPoint3_1409552e0)
struct NiPoint3_1409552e0 {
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
struct SmallFunctor1409552e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409552e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409552e0* heap;
        NiPoint3_1409552e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409552e0* allocator) throw();

// BSTSmallArray<NiPoint3_1409552e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409552e0 {
    SmallAllocator1409552e0 allocator;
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

    NiPoint3_1409552e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409552e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409552e0& point)
    {
        SmallFunctor1409552e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409552e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409552e0;
struct ShapeB1409552e0;

extern const NiPoint3_1409552e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409552e0* FUN_14092c120(NiPoint3_1409552e0* out, const ShapeA1409552e0* a, const ShapeB1409552e0* b, const NiPoint3_1409552e0* direction) throw();
bool FUN_1408cc180(Simplex1409552e0* simplex, NiPoint3_1409552e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409552e0(const ShapeA1409552e0* a, const ShapeB1409552e0* b)
{
    Simplex1409552e0 simplex;
    simplex.Init();
    NiPoint3_1409552e0 support;
    simplex.PushBack(*FUN_14092c120(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409552e0 direction;
    {
        NiPoint3_1409552e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092c120(&support, a, b, &direction));
        NiPoint3_1409552e0& last = simplex.Back();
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
}   // namespace f4m_1409552e0

// @f4 0x140955570
namespace f4m_140955570 {
// src: modding community (NiPoint3_140955570)
struct NiPoint3_140955570 {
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
struct SmallFunctor140955570 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140955570 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140955570* heap;
        NiPoint3_140955570 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140955570* allocator) throw();

// BSTSmallArray<NiPoint3_140955570, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140955570 {
    SmallAllocator140955570 allocator;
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

    NiPoint3_140955570* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140955570& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140955570& point)
    {
        SmallFunctor140955570 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140955570* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140955570;
struct ShapeB140955570;

extern const NiPoint3_140955570 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140955570* FUN_14092c360(NiPoint3_140955570* out, const ShapeA140955570* a, const ShapeB140955570* b, const NiPoint3_140955570* direction) throw();
bool FUN_1408cc180(Simplex140955570* simplex, NiPoint3_140955570* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140955570(const ShapeA140955570* a, const ShapeB140955570* b)
{
    Simplex140955570 simplex;
    simplex.Init();
    NiPoint3_140955570 support;
    simplex.PushBack(*FUN_14092c360(&support, a, b, &DAT_1438487a0));
    NiPoint3_140955570 direction;
    {
        NiPoint3_140955570& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092c360(&support, a, b, &direction));
        NiPoint3_140955570& last = simplex.Back();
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
}   // namespace f4m_140955570

// @f4 0x140955800
namespace f4m_140955800 {
// src: modding community (NiPoint3_140955800)
struct NiPoint3_140955800 {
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
struct SmallFunctor140955800 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140955800 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140955800* heap;
        NiPoint3_140955800 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140955800* allocator) throw();

// BSTSmallArray<NiPoint3_140955800, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140955800 {
    SmallAllocator140955800 allocator;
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

    NiPoint3_140955800* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140955800& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140955800& point)
    {
        SmallFunctor140955800 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140955800* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140955800;
struct ShapeB140955800;

extern const NiPoint3_140955800 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140955800* FUN_14092c560(NiPoint3_140955800* out, const ShapeA140955800* a, const ShapeB140955800* b, const NiPoint3_140955800* direction) throw();
bool FUN_1408cc180(Simplex140955800* simplex, NiPoint3_140955800* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140955800(const ShapeA140955800* a, const ShapeB140955800* b)
{
    Simplex140955800 simplex;
    simplex.Init();
    NiPoint3_140955800 support;
    simplex.PushBack(*FUN_14092c560(&support, a, b, &DAT_1438487a0));
    NiPoint3_140955800 direction;
    {
        NiPoint3_140955800& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092c560(&support, a, b, &direction));
        NiPoint3_140955800& last = simplex.Back();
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
}   // namespace f4m_140955800

// @f4 0x140955a90
namespace f4m_140955a90 {
// src: modding community (NiPoint3_140955a90)
struct NiPoint3_140955a90 {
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
struct SmallFunctor140955a90 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140955a90 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140955a90* heap;
        NiPoint3_140955a90 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140955a90* allocator) throw();

// BSTSmallArray<NiPoint3_140955a90, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140955a90 {
    SmallAllocator140955a90 allocator;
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

    NiPoint3_140955a90* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140955a90& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140955a90& point)
    {
        SmallFunctor140955a90 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140955a90* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140955a90;
struct ShapeB140955a90;

extern const NiPoint3_140955a90 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140955a90* FUN_14092c740(NiPoint3_140955a90* out, const ShapeA140955a90* a, const ShapeB140955a90* b, const NiPoint3_140955a90* direction) throw();
bool FUN_1408cc180(Simplex140955a90* simplex, NiPoint3_140955a90* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140955a90(const ShapeA140955a90* a, const ShapeB140955a90* b)
{
    Simplex140955a90 simplex;
    simplex.Init();
    NiPoint3_140955a90 support;
    simplex.PushBack(*FUN_14092c740(&support, a, b, &DAT_1438487a0));
    NiPoint3_140955a90 direction;
    {
        NiPoint3_140955a90& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092c740(&support, a, b, &direction));
        NiPoint3_140955a90& last = simplex.Back();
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
}   // namespace f4m_140955a90

// @f4 0x140955d20
namespace f4m_140955d20 {
// src: modding community (NiPoint3_140955d20)
struct NiPoint3_140955d20 {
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
struct SmallFunctor140955d20 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140955d20 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140955d20* heap;
        NiPoint3_140955d20 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140955d20* allocator) throw();

// BSTSmallArray<NiPoint3_140955d20, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140955d20 {
    SmallAllocator140955d20 allocator;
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

    NiPoint3_140955d20* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140955d20& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140955d20& point)
    {
        SmallFunctor140955d20 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140955d20* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140955d20;
struct ShapeB140955d20;

extern const NiPoint3_140955d20 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140955d20* FUN_14092c920(NiPoint3_140955d20* out, const ShapeA140955d20* a, const ShapeB140955d20* b, const NiPoint3_140955d20* direction) throw();
bool FUN_1408cc180(Simplex140955d20* simplex, NiPoint3_140955d20* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140955d20(const ShapeA140955d20* a, const ShapeB140955d20* b)
{
    Simplex140955d20 simplex;
    simplex.Init();
    NiPoint3_140955d20 support;
    simplex.PushBack(*FUN_14092c920(&support, a, b, &DAT_1438487a0));
    NiPoint3_140955d20 direction;
    {
        NiPoint3_140955d20& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092c920(&support, a, b, &direction));
        NiPoint3_140955d20& last = simplex.Back();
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
}   // namespace f4m_140955d20

// @f4 0x140955fb0
namespace f4m_140955fb0 {
// src: modding community (NiPoint3_140955fb0)
struct NiPoint3_140955fb0 {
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
struct SmallFunctor140955fb0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140955fb0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140955fb0* heap;
        NiPoint3_140955fb0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140955fb0* allocator) throw();

// BSTSmallArray<NiPoint3_140955fb0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140955fb0 {
    SmallAllocator140955fb0 allocator;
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

    NiPoint3_140955fb0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140955fb0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140955fb0& point)
    {
        SmallFunctor140955fb0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140955fb0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140955fb0;
struct ShapeB140955fb0;

extern const NiPoint3_140955fb0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140955fb0* FUN_14092cb00(NiPoint3_140955fb0* out, const ShapeA140955fb0* a, const ShapeB140955fb0* b, const NiPoint3_140955fb0* direction) throw();
bool FUN_1408cc180(Simplex140955fb0* simplex, NiPoint3_140955fb0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140955fb0(const ShapeA140955fb0* a, const ShapeB140955fb0* b)
{
    Simplex140955fb0 simplex;
    simplex.Init();
    NiPoint3_140955fb0 support;
    simplex.PushBack(*FUN_14092cb00(&support, a, b, &DAT_1438487a0));
    NiPoint3_140955fb0 direction;
    {
        NiPoint3_140955fb0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092cb00(&support, a, b, &direction));
        NiPoint3_140955fb0& last = simplex.Back();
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
}   // namespace f4m_140955fb0
