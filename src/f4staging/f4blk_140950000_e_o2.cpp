// src/f4staging/f4blk_140950000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14095e280
namespace f4m_14095e280 {
// src: modding community (NiPoint3_14095e280)
struct NiPoint3_14095e280 {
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
struct SmallFunctor14095e280 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095e280 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095e280* heap;
        NiPoint3_14095e280 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095e280* allocator) throw();

// BSTSmallArray<NiPoint3_14095e280, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095e280 {
    SmallAllocator14095e280 allocator;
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

    NiPoint3_14095e280* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095e280& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095e280& point)
    {
        SmallFunctor14095e280 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095e280* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095e280;
struct ShapeB14095e280;

extern const NiPoint3_14095e280 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095e280* FUN_140931050(NiPoint3_14095e280* out, const ShapeA14095e280* a, const ShapeB14095e280* b, const NiPoint3_14095e280* direction) throw();
bool FUN_1408cc180(Simplex14095e280* simplex, NiPoint3_14095e280* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095e280(const ShapeA14095e280* a, const ShapeB14095e280* b)
{
    Simplex14095e280 simplex;
    simplex.Init();
    NiPoint3_14095e280 support;
    simplex.PushBack(*FUN_140931050(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095e280 direction;
    {
        NiPoint3_14095e280& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931050(&support, a, b, &direction));
        NiPoint3_14095e280& last = simplex.Back();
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
}   // namespace f4m_14095e280

// @f4 0x14095e510
namespace f4m_14095e510 {
// src: modding community (NiPoint3_14095e510)
struct NiPoint3_14095e510 {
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
struct SmallFunctor14095e510 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095e510 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095e510* heap;
        NiPoint3_14095e510 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095e510* allocator) throw();

// BSTSmallArray<NiPoint3_14095e510, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095e510 {
    SmallAllocator14095e510 allocator;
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

    NiPoint3_14095e510* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095e510& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095e510& point)
    {
        SmallFunctor14095e510 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095e510* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095e510;
struct ShapeB14095e510;

extern const NiPoint3_14095e510 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095e510* FUN_140931240(NiPoint3_14095e510* out, const ShapeA14095e510* a, const ShapeB14095e510* b, const NiPoint3_14095e510* direction) throw();
bool FUN_1408cc180(Simplex14095e510* simplex, NiPoint3_14095e510* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095e510(const ShapeA14095e510* a, const ShapeB14095e510* b)
{
    Simplex14095e510 simplex;
    simplex.Init();
    NiPoint3_14095e510 support;
    simplex.PushBack(*FUN_140931240(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095e510 direction;
    {
        NiPoint3_14095e510& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931240(&support, a, b, &direction));
        NiPoint3_14095e510& last = simplex.Back();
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
}   // namespace f4m_14095e510

// @f4 0x14095e7a0
namespace f4m_14095e7a0 {
// src: modding community (NiPoint3_14095e7a0)
struct NiPoint3_14095e7a0 {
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
struct SmallFunctor14095e7a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095e7a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095e7a0* heap;
        NiPoint3_14095e7a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095e7a0* allocator) throw();

// BSTSmallArray<NiPoint3_14095e7a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095e7a0 {
    SmallAllocator14095e7a0 allocator;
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

    NiPoint3_14095e7a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095e7a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095e7a0& point)
    {
        SmallFunctor14095e7a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095e7a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095e7a0;
struct ShapeB14095e7a0;

extern const NiPoint3_14095e7a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095e7a0* FUN_140931410(NiPoint3_14095e7a0* out, const ShapeA14095e7a0* a, const ShapeB14095e7a0* b, const NiPoint3_14095e7a0* direction) throw();
bool FUN_1408cc180(Simplex14095e7a0* simplex, NiPoint3_14095e7a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095e7a0(const ShapeA14095e7a0* a, const ShapeB14095e7a0* b)
{
    Simplex14095e7a0 simplex;
    simplex.Init();
    NiPoint3_14095e7a0 support;
    simplex.PushBack(*FUN_140931410(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095e7a0 direction;
    {
        NiPoint3_14095e7a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931410(&support, a, b, &direction));
        NiPoint3_14095e7a0& last = simplex.Back();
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
}   // namespace f4m_14095e7a0

// @f4 0x14095ea30
namespace f4m_14095ea30 {
// src: modding community (NiPoint3_14095ea30)
struct NiPoint3_14095ea30 {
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
struct SmallFunctor14095ea30 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095ea30 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095ea30* heap;
        NiPoint3_14095ea30 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095ea30* allocator) throw();

// BSTSmallArray<NiPoint3_14095ea30, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095ea30 {
    SmallAllocator14095ea30 allocator;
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

    NiPoint3_14095ea30* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095ea30& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095ea30& point)
    {
        SmallFunctor14095ea30 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095ea30* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095ea30;
struct ShapeB14095ea30;

extern const NiPoint3_14095ea30 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095ea30* FUN_140931640(NiPoint3_14095ea30* out, const ShapeA14095ea30* a, const ShapeB14095ea30* b, const NiPoint3_14095ea30* direction) throw();
bool FUN_1408cc180(Simplex14095ea30* simplex, NiPoint3_14095ea30* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095ea30(const ShapeA14095ea30* a, const ShapeB14095ea30* b)
{
    Simplex14095ea30 simplex;
    simplex.Init();
    NiPoint3_14095ea30 support;
    simplex.PushBack(*FUN_140931640(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095ea30 direction;
    {
        NiPoint3_14095ea30& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931640(&support, a, b, &direction));
        NiPoint3_14095ea30& last = simplex.Back();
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
}   // namespace f4m_14095ea30

// @f4 0x14095ecc0
namespace f4m_14095ecc0 {
// src: modding community (NiPoint3_14095ecc0)
struct NiPoint3_14095ecc0 {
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
struct SmallFunctor14095ecc0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095ecc0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095ecc0* heap;
        NiPoint3_14095ecc0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095ecc0* allocator) throw();

// BSTSmallArray<NiPoint3_14095ecc0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095ecc0 {
    SmallAllocator14095ecc0 allocator;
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

    NiPoint3_14095ecc0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095ecc0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095ecc0& point)
    {
        SmallFunctor14095ecc0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095ecc0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095ecc0;
struct ShapeB14095ecc0;

extern const NiPoint3_14095ecc0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095ecc0* FUN_140931830(NiPoint3_14095ecc0* out, const ShapeA14095ecc0* a, const ShapeB14095ecc0* b, const NiPoint3_14095ecc0* direction) throw();
bool FUN_1408cc180(Simplex14095ecc0* simplex, NiPoint3_14095ecc0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095ecc0(const ShapeA14095ecc0* a, const ShapeB14095ecc0* b)
{
    Simplex14095ecc0 simplex;
    simplex.Init();
    NiPoint3_14095ecc0 support;
    simplex.PushBack(*FUN_140931830(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095ecc0 direction;
    {
        NiPoint3_14095ecc0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931830(&support, a, b, &direction));
        NiPoint3_14095ecc0& last = simplex.Back();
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
}   // namespace f4m_14095ecc0

// @f4 0x14095ef50
namespace f4m_14095ef50 {
// src: modding community (NiPoint3_14095ef50)
struct NiPoint3_14095ef50 {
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
struct SmallFunctor14095ef50 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095ef50 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095ef50* heap;
        NiPoint3_14095ef50 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095ef50* allocator) throw();

// BSTSmallArray<NiPoint3_14095ef50, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095ef50 {
    SmallAllocator14095ef50 allocator;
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

    NiPoint3_14095ef50* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095ef50& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095ef50& point)
    {
        SmallFunctor14095ef50 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095ef50* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095ef50;
struct ShapeB14095ef50;

extern const NiPoint3_14095ef50 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095ef50* FUN_1409319e0(NiPoint3_14095ef50* out, const ShapeA14095ef50* a, const ShapeB14095ef50* b, const NiPoint3_14095ef50* direction) throw();
bool FUN_1408cc180(Simplex14095ef50* simplex, NiPoint3_14095ef50* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095ef50(const ShapeA14095ef50* a, const ShapeB14095ef50* b)
{
    Simplex14095ef50 simplex;
    simplex.Init();
    NiPoint3_14095ef50 support;
    simplex.PushBack(*FUN_1409319e0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095ef50 direction;
    {
        NiPoint3_14095ef50& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409319e0(&support, a, b, &direction));
        NiPoint3_14095ef50& last = simplex.Back();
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
}   // namespace f4m_14095ef50
