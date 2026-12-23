// src/f4staging/f4blk_140950000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14095b0e0
namespace f4m_14095b0e0 {
// src: modding community (NiPoint3_14095b0e0)
struct NiPoint3_14095b0e0 {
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
struct SmallFunctor14095b0e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095b0e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095b0e0* heap;
        NiPoint3_14095b0e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095b0e0* allocator) throw();

// BSTSmallArray<NiPoint3_14095b0e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095b0e0 {
    SmallAllocator14095b0e0 allocator;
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

    NiPoint3_14095b0e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095b0e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095b0e0& point)
    {
        SmallFunctor14095b0e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095b0e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095b0e0;
struct ShapeB14095b0e0;

extern const NiPoint3_14095b0e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095b0e0* FUN_14092f0c0(NiPoint3_14095b0e0* out, const ShapeA14095b0e0* a, const ShapeB14095b0e0* b, const NiPoint3_14095b0e0* direction) throw();
bool FUN_1408cc180(Simplex14095b0e0* simplex, NiPoint3_14095b0e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095b0e0(const ShapeA14095b0e0* a, const ShapeB14095b0e0* b)
{
    Simplex14095b0e0 simplex;
    simplex.Init();
    NiPoint3_14095b0e0 support;
    simplex.PushBack(*FUN_14092f0c0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095b0e0 direction;
    {
        NiPoint3_14095b0e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092f0c0(&support, a, b, &direction));
        NiPoint3_14095b0e0& last = simplex.Back();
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
}   // namespace f4m_14095b0e0

// @f4 0x14095b370
namespace f4m_14095b370 {
// src: modding community (NiPoint3_14095b370)
struct NiPoint3_14095b370 {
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
struct SmallFunctor14095b370 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095b370 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095b370* heap;
        NiPoint3_14095b370 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095b370* allocator) throw();

// BSTSmallArray<NiPoint3_14095b370, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095b370 {
    SmallAllocator14095b370 allocator;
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

    NiPoint3_14095b370* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095b370& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095b370& point)
    {
        SmallFunctor14095b370 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095b370* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095b370;
struct ShapeB14095b370;

extern const NiPoint3_14095b370 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095b370* FUN_14092f2b0(NiPoint3_14095b370* out, const ShapeA14095b370* a, const ShapeB14095b370* b, const NiPoint3_14095b370* direction) throw();
bool FUN_1408cc180(Simplex14095b370* simplex, NiPoint3_14095b370* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095b370(const ShapeA14095b370* a, const ShapeB14095b370* b)
{
    Simplex14095b370 simplex;
    simplex.Init();
    NiPoint3_14095b370 support;
    simplex.PushBack(*FUN_14092f2b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095b370 direction;
    {
        NiPoint3_14095b370& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092f2b0(&support, a, b, &direction));
        NiPoint3_14095b370& last = simplex.Back();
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
}   // namespace f4m_14095b370

// @f4 0x14095b600
namespace f4m_14095b600 {
// src: modding community (NiPoint3_14095b600)
struct NiPoint3_14095b600 {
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
struct SmallFunctor14095b600 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095b600 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095b600* heap;
        NiPoint3_14095b600 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095b600* allocator) throw();

// BSTSmallArray<NiPoint3_14095b600, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095b600 {
    SmallAllocator14095b600 allocator;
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

    NiPoint3_14095b600* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095b600& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095b600& point)
    {
        SmallFunctor14095b600 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095b600* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095b600;
struct ShapeB14095b600;

extern const NiPoint3_14095b600 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095b600* FUN_14092f480(NiPoint3_14095b600* out, const ShapeA14095b600* a, const ShapeB14095b600* b, const NiPoint3_14095b600* direction) throw();
bool FUN_1408cc180(Simplex14095b600* simplex, NiPoint3_14095b600* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095b600(const ShapeA14095b600* a, const ShapeB14095b600* b)
{
    Simplex14095b600 simplex;
    simplex.Init();
    NiPoint3_14095b600 support;
    simplex.PushBack(*FUN_14092f480(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095b600 direction;
    {
        NiPoint3_14095b600& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092f480(&support, a, b, &direction));
        NiPoint3_14095b600& last = simplex.Back();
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
}   // namespace f4m_14095b600

// @f4 0x14095b890
namespace f4m_14095b890 {
// src: modding community (NiPoint3_14095b890)
struct NiPoint3_14095b890 {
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
struct SmallFunctor14095b890 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095b890 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095b890* heap;
        NiPoint3_14095b890 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095b890* allocator) throw();

// BSTSmallArray<NiPoint3_14095b890, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095b890 {
    SmallAllocator14095b890 allocator;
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

    NiPoint3_14095b890* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095b890& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095b890& point)
    {
        SmallFunctor14095b890 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095b890* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095b890;
struct ShapeB14095b890;

extern const NiPoint3_14095b890 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095b890* FUN_14092f6b0(NiPoint3_14095b890* out, const ShapeA14095b890* a, const ShapeB14095b890* b, const NiPoint3_14095b890* direction) throw();
bool FUN_1408cc180(Simplex14095b890* simplex, NiPoint3_14095b890* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095b890(const ShapeA14095b890* a, const ShapeB14095b890* b)
{
    Simplex14095b890 simplex;
    simplex.Init();
    NiPoint3_14095b890 support;
    simplex.PushBack(*FUN_14092f6b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095b890 direction;
    {
        NiPoint3_14095b890& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092f6b0(&support, a, b, &direction));
        NiPoint3_14095b890& last = simplex.Back();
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
}   // namespace f4m_14095b890

// @f4 0x14095bb20
namespace f4m_14095bb20 {
// src: modding community (NiPoint3_14095bb20)
struct NiPoint3_14095bb20 {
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
struct SmallFunctor14095bb20 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095bb20 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095bb20* heap;
        NiPoint3_14095bb20 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095bb20* allocator) throw();

// BSTSmallArray<NiPoint3_14095bb20, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095bb20 {
    SmallAllocator14095bb20 allocator;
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

    NiPoint3_14095bb20* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095bb20& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095bb20& point)
    {
        SmallFunctor14095bb20 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095bb20* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095bb20;
struct ShapeB14095bb20;

extern const NiPoint3_14095bb20 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095bb20* FUN_14092f8a0(NiPoint3_14095bb20* out, const ShapeA14095bb20* a, const ShapeB14095bb20* b, const NiPoint3_14095bb20* direction) throw();
bool FUN_1408cc180(Simplex14095bb20* simplex, NiPoint3_14095bb20* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095bb20(const ShapeA14095bb20* a, const ShapeB14095bb20* b)
{
    Simplex14095bb20 simplex;
    simplex.Init();
    NiPoint3_14095bb20 support;
    simplex.PushBack(*FUN_14092f8a0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095bb20 direction;
    {
        NiPoint3_14095bb20& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092f8a0(&support, a, b, &direction));
        NiPoint3_14095bb20& last = simplex.Back();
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
}   // namespace f4m_14095bb20

// @f4 0x14095bdb0
namespace f4m_14095bdb0 {
// src: modding community (NiPoint3_14095bdb0)
struct NiPoint3_14095bdb0 {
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
struct SmallFunctor14095bdb0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095bdb0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095bdb0* heap;
        NiPoint3_14095bdb0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095bdb0* allocator) throw();

// BSTSmallArray<NiPoint3_14095bdb0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095bdb0 {
    SmallAllocator14095bdb0 allocator;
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

    NiPoint3_14095bdb0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095bdb0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095bdb0& point)
    {
        SmallFunctor14095bdb0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095bdb0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095bdb0;
struct ShapeB14095bdb0;

extern const NiPoint3_14095bdb0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095bdb0* FUN_14092fa50(NiPoint3_14095bdb0* out, const ShapeA14095bdb0* a, const ShapeB14095bdb0* b, const NiPoint3_14095bdb0* direction) throw();
bool FUN_1408cc180(Simplex14095bdb0* simplex, NiPoint3_14095bdb0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095bdb0(const ShapeA14095bdb0* a, const ShapeB14095bdb0* b)
{
    Simplex14095bdb0 simplex;
    simplex.Init();
    NiPoint3_14095bdb0 support;
    simplex.PushBack(*FUN_14092fa50(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095bdb0 direction;
    {
        NiPoint3_14095bdb0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092fa50(&support, a, b, &direction));
        NiPoint3_14095bdb0& last = simplex.Back();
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
}   // namespace f4m_14095bdb0
