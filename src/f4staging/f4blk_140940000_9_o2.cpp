// src/f4staging/f4blk_140940000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140949120
namespace f4m_140949120 {
// src: modding community (NiPoint3_140949120)
struct NiPoint3_140949120 {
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
struct SmallFunctor140949120 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140949120 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140949120* heap;
        NiPoint3_140949120 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140949120* allocator) throw();

// BSTSmallArray<NiPoint3_140949120, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140949120 {
    SmallAllocator140949120 allocator;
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

    NiPoint3_140949120* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140949120& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140949120& point)
    {
        SmallFunctor140949120 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140949120* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140949120;
struct ShapeB140949120;

extern const NiPoint3_140949120 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140949120* FUN_1409235b0(NiPoint3_140949120* out, const ShapeA140949120* a, const ShapeB140949120* b, const NiPoint3_140949120* direction) throw();
bool FUN_1408cc180(Simplex140949120* simplex, NiPoint3_140949120* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140949120(const ShapeA140949120* a, const ShapeB140949120* b)
{
    Simplex140949120 simplex;
    simplex.Init();
    NiPoint3_140949120 support;
    simplex.PushBack(*FUN_1409235b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140949120 direction;
    {
        NiPoint3_140949120& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409235b0(&support, a, b, &direction));
        NiPoint3_140949120& last = simplex.Back();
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
}   // namespace f4m_140949120

// @f4 0x1409493b0
namespace f4m_1409493b0 {
// src: modding community (NiPoint3_1409493b0)
struct NiPoint3_1409493b0 {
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
struct SmallFunctor1409493b0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409493b0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409493b0* heap;
        NiPoint3_1409493b0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409493b0* allocator) throw();

// BSTSmallArray<NiPoint3_1409493b0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409493b0 {
    SmallAllocator1409493b0 allocator;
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

    NiPoint3_1409493b0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409493b0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409493b0& point)
    {
        SmallFunctor1409493b0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409493b0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409493b0;
struct ShapeB1409493b0;

extern const NiPoint3_1409493b0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409493b0* FUN_140923730(NiPoint3_1409493b0* out, const ShapeA1409493b0* a, const ShapeB1409493b0* b, const NiPoint3_1409493b0* direction) throw();
bool FUN_1408cc180(Simplex1409493b0* simplex, NiPoint3_1409493b0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409493b0(const ShapeA1409493b0* a, const ShapeB1409493b0* b)
{
    Simplex1409493b0 simplex;
    simplex.Init();
    NiPoint3_1409493b0 support;
    simplex.PushBack(*FUN_140923730(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409493b0 direction;
    {
        NiPoint3_1409493b0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140923730(&support, a, b, &direction));
        NiPoint3_1409493b0& last = simplex.Back();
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
}   // namespace f4m_1409493b0

// @f4 0x140949640
namespace f4m_140949640 {
// src: modding community (NiPoint3_140949640)
struct NiPoint3_140949640 {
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
struct SmallFunctor140949640 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140949640 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140949640* heap;
        NiPoint3_140949640 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140949640* allocator) throw();

// BSTSmallArray<NiPoint3_140949640, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140949640 {
    SmallAllocator140949640 allocator;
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

    NiPoint3_140949640* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140949640& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140949640& point)
    {
        SmallFunctor140949640 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140949640* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140949640;
struct ShapeB140949640;

extern const NiPoint3_140949640 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140949640* FUN_1409238b0(NiPoint3_140949640* out, const ShapeA140949640* a, const ShapeB140949640* b, const NiPoint3_140949640* direction) throw();
bool FUN_1408cc180(Simplex140949640* simplex, NiPoint3_140949640* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140949640(const ShapeA140949640* a, const ShapeB140949640* b)
{
    Simplex140949640 simplex;
    simplex.Init();
    NiPoint3_140949640 support;
    simplex.PushBack(*FUN_1409238b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140949640 direction;
    {
        NiPoint3_140949640& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409238b0(&support, a, b, &direction));
        NiPoint3_140949640& last = simplex.Back();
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
}   // namespace f4m_140949640

// @f4 0x1409498d0
namespace f4m_1409498d0 {
// src: modding community (NiPoint3_1409498d0)
struct NiPoint3_1409498d0 {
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
struct SmallFunctor1409498d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409498d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409498d0* heap;
        NiPoint3_1409498d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409498d0* allocator) throw();

// BSTSmallArray<NiPoint3_1409498d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409498d0 {
    SmallAllocator1409498d0 allocator;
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

    NiPoint3_1409498d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409498d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409498d0& point)
    {
        SmallFunctor1409498d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409498d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409498d0;
struct ShapeB1409498d0;

extern const NiPoint3_1409498d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409498d0* FUN_140923a30(NiPoint3_1409498d0* out, const ShapeA1409498d0* a, const ShapeB1409498d0* b, const NiPoint3_1409498d0* direction) throw();
bool FUN_1408cc180(Simplex1409498d0* simplex, NiPoint3_1409498d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409498d0(const ShapeA1409498d0* a, const ShapeB1409498d0* b)
{
    Simplex1409498d0 simplex;
    simplex.Init();
    NiPoint3_1409498d0 support;
    simplex.PushBack(*FUN_140923a30(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409498d0 direction;
    {
        NiPoint3_1409498d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140923a30(&support, a, b, &direction));
        NiPoint3_1409498d0& last = simplex.Back();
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
}   // namespace f4m_1409498d0
