// src/f4staging/f4blk_140940000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140947260
namespace f4m_140947260 {
// src: modding community (NiPoint3_140947260)
struct NiPoint3_140947260 {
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
struct SmallFunctor140947260 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140947260 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140947260* heap;
        NiPoint3_140947260 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140947260* allocator) throw();

// BSTSmallArray<NiPoint3_140947260, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140947260 {
    SmallAllocator140947260 allocator;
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

    NiPoint3_140947260* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140947260& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140947260& point)
    {
        SmallFunctor140947260 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140947260* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140947260;
struct ShapeB140947260;

extern const NiPoint3_140947260 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140947260* FUN_140921d20(NiPoint3_140947260* out, const ShapeA140947260* a, const ShapeB140947260* b, const NiPoint3_140947260* direction) throw();
bool FUN_1408cc180(Simplex140947260* simplex, NiPoint3_140947260* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140947260(const ShapeA140947260* a, const ShapeB140947260* b)
{
    Simplex140947260 simplex;
    simplex.Init();
    NiPoint3_140947260 support;
    simplex.PushBack(*FUN_140921d20(&support, a, b, &DAT_1438487a0));
    NiPoint3_140947260 direction;
    {
        NiPoint3_140947260& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921d20(&support, a, b, &direction));
        NiPoint3_140947260& last = simplex.Back();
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
}   // namespace f4m_140947260

// @f4 0x1409474f0
namespace f4m_1409474f0 {
// src: modding community (NiPoint3_1409474f0)
struct NiPoint3_1409474f0 {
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
struct SmallFunctor1409474f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409474f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409474f0* heap;
        NiPoint3_1409474f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409474f0* allocator) throw();

// BSTSmallArray<NiPoint3_1409474f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409474f0 {
    SmallAllocator1409474f0 allocator;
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

    NiPoint3_1409474f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409474f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409474f0& point)
    {
        SmallFunctor1409474f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409474f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409474f0;
struct ShapeB1409474f0;

extern const NiPoint3_1409474f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409474f0* FUN_140921f70(NiPoint3_1409474f0* out, const ShapeA1409474f0* a, const ShapeB1409474f0* b, const NiPoint3_1409474f0* direction) throw();
bool FUN_1408cc180(Simplex1409474f0* simplex, NiPoint3_1409474f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409474f0(const ShapeA1409474f0* a, const ShapeB1409474f0* b)
{
    Simplex1409474f0 simplex;
    simplex.Init();
    NiPoint3_1409474f0 support;
    simplex.PushBack(*FUN_140921f70(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409474f0 direction;
    {
        NiPoint3_1409474f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921f70(&support, a, b, &direction));
        NiPoint3_1409474f0& last = simplex.Back();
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
}   // namespace f4m_1409474f0

// @f4 0x140947780
namespace f4m_140947780 {
// src: modding community (NiPoint3_140947780)
struct NiPoint3_140947780 {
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
struct SmallFunctor140947780 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140947780 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140947780* heap;
        NiPoint3_140947780 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140947780* allocator) throw();

// BSTSmallArray<NiPoint3_140947780, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140947780 {
    SmallAllocator140947780 allocator;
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

    NiPoint3_140947780* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140947780& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140947780& point)
    {
        SmallFunctor140947780 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140947780* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140947780;
struct ShapeB140947780;

extern const NiPoint3_140947780 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140947780* FUN_1409221b0(NiPoint3_140947780* out, const ShapeA140947780* a, const ShapeB140947780* b, const NiPoint3_140947780* direction) throw();
bool FUN_1408cc180(Simplex140947780* simplex, NiPoint3_140947780* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140947780(const ShapeA140947780* a, const ShapeB140947780* b)
{
    Simplex140947780 simplex;
    simplex.Init();
    NiPoint3_140947780 support;
    simplex.PushBack(*FUN_1409221b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140947780 direction;
    {
        NiPoint3_140947780& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409221b0(&support, a, b, &direction));
        NiPoint3_140947780& last = simplex.Back();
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
}   // namespace f4m_140947780

// @f4 0x140947a10
namespace f4m_140947a10 {
// src: modding community (NiPoint3_140947a10)
struct NiPoint3_140947a10 {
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
struct SmallFunctor140947a10 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140947a10 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140947a10* heap;
        NiPoint3_140947a10 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140947a10* allocator) throw();

// BSTSmallArray<NiPoint3_140947a10, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140947a10 {
    SmallAllocator140947a10 allocator;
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

    NiPoint3_140947a10* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140947a10& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140947a10& point)
    {
        SmallFunctor140947a10 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140947a10* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140947a10;
struct ShapeB140947a10;

extern const NiPoint3_140947a10 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140947a10* FUN_1409223f0(NiPoint3_140947a10* out, const ShapeA140947a10* a, const ShapeB140947a10* b, const NiPoint3_140947a10* direction) throw();
bool FUN_1408cc180(Simplex140947a10* simplex, NiPoint3_140947a10* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140947a10(const ShapeA140947a10* a, const ShapeB140947a10* b)
{
    Simplex140947a10 simplex;
    simplex.Init();
    NiPoint3_140947a10 support;
    simplex.PushBack(*FUN_1409223f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140947a10 direction;
    {
        NiPoint3_140947a10& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409223f0(&support, a, b, &direction));
        NiPoint3_140947a10& last = simplex.Back();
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
}   // namespace f4m_140947a10

// @f4 0x140947ca0
namespace f4m_140947ca0 {
// src: modding community (NiPoint3_140947ca0)
struct NiPoint3_140947ca0 {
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
struct SmallFunctor140947ca0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140947ca0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140947ca0* heap;
        NiPoint3_140947ca0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140947ca0* allocator) throw();

// BSTSmallArray<NiPoint3_140947ca0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140947ca0 {
    SmallAllocator140947ca0 allocator;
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

    NiPoint3_140947ca0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140947ca0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140947ca0& point)
    {
        SmallFunctor140947ca0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140947ca0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140947ca0;
struct ShapeB140947ca0;

extern const NiPoint3_140947ca0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140947ca0* FUN_140922600(NiPoint3_140947ca0* out, const ShapeA140947ca0* a, const ShapeB140947ca0* b, const NiPoint3_140947ca0* direction) throw();
bool FUN_1408cc180(Simplex140947ca0* simplex, NiPoint3_140947ca0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140947ca0(const ShapeA140947ca0* a, const ShapeB140947ca0* b)
{
    Simplex140947ca0 simplex;
    simplex.Init();
    NiPoint3_140947ca0 support;
    simplex.PushBack(*FUN_140922600(&support, a, b, &DAT_1438487a0));
    NiPoint3_140947ca0 direction;
    {
        NiPoint3_140947ca0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140922600(&support, a, b, &direction));
        NiPoint3_140947ca0& last = simplex.Back();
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
}   // namespace f4m_140947ca0

// @f4 0x140947f30
namespace f4m_140947f30 {
// src: modding community (NiPoint3_140947f30)
struct NiPoint3_140947f30 {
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
struct SmallFunctor140947f30 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140947f30 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140947f30* heap;
        NiPoint3_140947f30 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140947f30* allocator) throw();

// BSTSmallArray<NiPoint3_140947f30, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140947f30 {
    SmallAllocator140947f30 allocator;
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

    NiPoint3_140947f30* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140947f30& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140947f30& point)
    {
        SmallFunctor140947f30 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140947f30* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140947f30;
struct ShapeB140947f30;

extern const NiPoint3_140947f30 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140947f30* FUN_140922870(NiPoint3_140947f30* out, const ShapeA140947f30* a, const ShapeB140947f30* b, const NiPoint3_140947f30* direction) throw();
bool FUN_1408cc180(Simplex140947f30* simplex, NiPoint3_140947f30* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140947f30(const ShapeA140947f30* a, const ShapeB140947f30* b)
{
    Simplex140947f30 simplex;
    simplex.Init();
    NiPoint3_140947f30 support;
    simplex.PushBack(*FUN_140922870(&support, a, b, &DAT_1438487a0));
    NiPoint3_140947f30 direction;
    {
        NiPoint3_140947f30& last = simplex.Back();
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
        simplex.PushBack(*FUN_140922870(&support, a, b, &direction));
        NiPoint3_140947f30& last = simplex.Back();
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
}   // namespace f4m_140947f30
