// src/f4staging/f4blk_140950000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140953020
namespace f4m_140953020 {
// src: modding community (NiPoint3_140953020)
struct NiPoint3_140953020 {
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
struct SmallFunctor140953020 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140953020 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140953020* heap;
        NiPoint3_140953020 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140953020* allocator) throw();

// BSTSmallArray<NiPoint3_140953020, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140953020 {
    SmallAllocator140953020 allocator;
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

    NiPoint3_140953020* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140953020& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140953020& point)
    {
        SmallFunctor140953020 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140953020* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140953020;
struct ShapeB140953020;

extern const NiPoint3_140953020 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140953020* FUN_14092a3f0(NiPoint3_140953020* out, const ShapeA140953020* a, const ShapeB140953020* b, const NiPoint3_140953020* direction) throw();
bool FUN_1408cc180(Simplex140953020* simplex, NiPoint3_140953020* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140953020(const ShapeA140953020* a, const ShapeB140953020* b)
{
    Simplex140953020 simplex;
    simplex.Init();
    NiPoint3_140953020 support;
    simplex.PushBack(*FUN_14092a3f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140953020 direction;
    {
        NiPoint3_140953020& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092a3f0(&support, a, b, &direction));
        NiPoint3_140953020& last = simplex.Back();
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
}   // namespace f4m_140953020

// @f4 0x1409536b0
namespace f4m_1409536b0 {
// src: modding community (NiPoint3_1409536b0)
struct NiPoint3_1409536b0 {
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
struct SmallFunctor1409536b0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409536b0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409536b0* heap;
        NiPoint3_1409536b0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409536b0* allocator) throw();

// BSTSmallArray<NiPoint3_1409536b0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409536b0 {
    SmallAllocator1409536b0 allocator;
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

    NiPoint3_1409536b0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409536b0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409536b0& point)
    {
        SmallFunctor1409536b0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409536b0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409536b0;
struct ShapeB1409536b0;

extern const NiPoint3_1409536b0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409536b0* FUN_14092a600(NiPoint3_1409536b0* out, const ShapeA1409536b0* a, const ShapeB1409536b0* b, const NiPoint3_1409536b0* direction) throw();
bool FUN_1408cc180(Simplex1409536b0* simplex, NiPoint3_1409536b0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409536b0(const ShapeA1409536b0* a, const ShapeB1409536b0* b)
{
    Simplex1409536b0 simplex;
    simplex.Init();
    NiPoint3_1409536b0 support;
    simplex.PushBack(*FUN_14092a600(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409536b0 direction;
    {
        NiPoint3_1409536b0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092a600(&support, a, b, &direction));
        NiPoint3_1409536b0& last = simplex.Back();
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
}   // namespace f4m_1409536b0

// @f4 0x140953940
namespace f4m_140953940 {
// src: modding community (NiPoint3_140953940)
struct NiPoint3_140953940 {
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
struct SmallFunctor140953940 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140953940 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140953940* heap;
        NiPoint3_140953940 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140953940* allocator) throw();

// BSTSmallArray<NiPoint3_140953940, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140953940 {
    SmallAllocator140953940 allocator;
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

    NiPoint3_140953940* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140953940& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140953940& point)
    {
        SmallFunctor140953940 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140953940* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140953940;
struct ShapeB140953940;

extern const NiPoint3_140953940 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140953940* FUN_14092a8e0(NiPoint3_140953940* out, const ShapeA140953940* a, const ShapeB140953940* b, const NiPoint3_140953940* direction) throw();
bool FUN_1408cc180(Simplex140953940* simplex, NiPoint3_140953940* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140953940(const ShapeA140953940* a, const ShapeB140953940* b)
{
    Simplex140953940 simplex;
    simplex.Init();
    NiPoint3_140953940 support;
    simplex.PushBack(*FUN_14092a8e0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140953940 direction;
    {
        NiPoint3_140953940& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092a8e0(&support, a, b, &direction));
        NiPoint3_140953940& last = simplex.Back();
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
}   // namespace f4m_140953940

// @f4 0x140953bd0
namespace f4m_140953bd0 {
// src: modding community (NiPoint3_140953bd0)
struct NiPoint3_140953bd0 {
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
struct SmallFunctor140953bd0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140953bd0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140953bd0* heap;
        NiPoint3_140953bd0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140953bd0* allocator) throw();

// BSTSmallArray<NiPoint3_140953bd0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140953bd0 {
    SmallAllocator140953bd0 allocator;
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

    NiPoint3_140953bd0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140953bd0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140953bd0& point)
    {
        SmallFunctor140953bd0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140953bd0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140953bd0;
struct ShapeB140953bd0;

extern const NiPoint3_140953bd0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140953bd0* FUN_14092ab90(NiPoint3_140953bd0* out, const ShapeA140953bd0* a, const ShapeB140953bd0* b, const NiPoint3_140953bd0* direction) throw();
bool FUN_1408cc180(Simplex140953bd0* simplex, NiPoint3_140953bd0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140953bd0(const ShapeA140953bd0* a, const ShapeB140953bd0* b)
{
    Simplex140953bd0 simplex;
    simplex.Init();
    NiPoint3_140953bd0 support;
    simplex.PushBack(*FUN_14092ab90(&support, a, b, &DAT_1438487a0));
    NiPoint3_140953bd0 direction;
    {
        NiPoint3_140953bd0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ab90(&support, a, b, &direction));
        NiPoint3_140953bd0& last = simplex.Back();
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
}   // namespace f4m_140953bd0

// @f4 0x140953e60
namespace f4m_140953e60 {
// src: modding community (NiPoint3_140953e60)
struct NiPoint3_140953e60 {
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
struct SmallFunctor140953e60 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140953e60 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140953e60* heap;
        NiPoint3_140953e60 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140953e60* allocator) throw();

// BSTSmallArray<NiPoint3_140953e60, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140953e60 {
    SmallAllocator140953e60 allocator;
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

    NiPoint3_140953e60* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140953e60& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140953e60& point)
    {
        SmallFunctor140953e60 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140953e60* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140953e60;
struct ShapeB140953e60;

extern const NiPoint3_140953e60 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140953e60* FUN_14092ae30(NiPoint3_140953e60* out, const ShapeA140953e60* a, const ShapeB140953e60* b, const NiPoint3_140953e60* direction) throw();
bool FUN_1408cc180(Simplex140953e60* simplex, NiPoint3_140953e60* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140953e60(const ShapeA140953e60* a, const ShapeB140953e60* b)
{
    Simplex140953e60 simplex;
    simplex.Init();
    NiPoint3_140953e60 support;
    simplex.PushBack(*FUN_14092ae30(&support, a, b, &DAT_1438487a0));
    NiPoint3_140953e60 direction;
    {
        NiPoint3_140953e60& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ae30(&support, a, b, &direction));
        NiPoint3_140953e60& last = simplex.Back();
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
}   // namespace f4m_140953e60
