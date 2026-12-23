// src/f4staging/f4blk_140950000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409540f0
namespace f4m_1409540f0 {
// src: modding community (NiPoint3_1409540f0)
struct NiPoint3_1409540f0 {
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
struct SmallFunctor1409540f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409540f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409540f0* heap;
        NiPoint3_1409540f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409540f0* allocator) throw();

// BSTSmallArray<NiPoint3_1409540f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409540f0 {
    SmallAllocator1409540f0 allocator;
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

    NiPoint3_1409540f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409540f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409540f0& point)
    {
        SmallFunctor1409540f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409540f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409540f0;
struct ShapeB1409540f0;

extern const NiPoint3_1409540f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409540f0* FUN_14092b0b0(NiPoint3_1409540f0* out, const ShapeA1409540f0* a, const ShapeB1409540f0* b, const NiPoint3_1409540f0* direction) throw();
bool FUN_1408cc180(Simplex1409540f0* simplex, NiPoint3_1409540f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409540f0(const ShapeA1409540f0* a, const ShapeB1409540f0* b)
{
    Simplex1409540f0 simplex;
    simplex.Init();
    NiPoint3_1409540f0 support;
    simplex.PushBack(*FUN_14092b0b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409540f0 direction;
    {
        NiPoint3_1409540f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092b0b0(&support, a, b, &direction));
        NiPoint3_1409540f0& last = simplex.Back();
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
}   // namespace f4m_1409540f0

// @f4 0x140954380
namespace f4m_140954380 {
// src: modding community (NiPoint3_140954380)
struct NiPoint3_140954380 {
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
struct SmallFunctor140954380 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140954380 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140954380* heap;
        NiPoint3_140954380 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140954380* allocator) throw();

// BSTSmallArray<NiPoint3_140954380, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140954380 {
    SmallAllocator140954380 allocator;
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

    NiPoint3_140954380* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140954380& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140954380& point)
    {
        SmallFunctor140954380 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140954380* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140954380;
struct ShapeB140954380;

extern const NiPoint3_140954380 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140954380* FUN_14092b330(NiPoint3_140954380* out, const ShapeA140954380* a, const ShapeB140954380* b, const NiPoint3_140954380* direction) throw();
bool FUN_1408cc180(Simplex140954380* simplex, NiPoint3_140954380* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140954380(const ShapeA140954380* a, const ShapeB140954380* b)
{
    Simplex140954380 simplex;
    simplex.Init();
    NiPoint3_140954380 support;
    simplex.PushBack(*FUN_14092b330(&support, a, b, &DAT_1438487a0));
    NiPoint3_140954380 direction;
    {
        NiPoint3_140954380& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092b330(&support, a, b, &direction));
        NiPoint3_140954380& last = simplex.Back();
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
}   // namespace f4m_140954380

// @f4 0x140954610
namespace f4m_140954610 {
// src: modding community (NiPoint3_140954610)
struct NiPoint3_140954610 {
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
struct SmallFunctor140954610 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140954610 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140954610* heap;
        NiPoint3_140954610 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140954610* allocator) throw();

// BSTSmallArray<NiPoint3_140954610, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140954610 {
    SmallAllocator140954610 allocator;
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

    NiPoint3_140954610* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140954610& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140954610& point)
    {
        SmallFunctor140954610 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140954610* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140954610;
struct ShapeB140954610;

extern const NiPoint3_140954610 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140954610* FUN_14092b5b0(NiPoint3_140954610* out, const ShapeA140954610* a, const ShapeB140954610* b, const NiPoint3_140954610* direction) throw();
bool FUN_1408cc180(Simplex140954610* simplex, NiPoint3_140954610* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140954610(const ShapeA140954610* a, const ShapeB140954610* b)
{
    Simplex140954610 simplex;
    simplex.Init();
    NiPoint3_140954610 support;
    simplex.PushBack(*FUN_14092b5b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140954610 direction;
    {
        NiPoint3_140954610& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092b5b0(&support, a, b, &direction));
        NiPoint3_140954610& last = simplex.Back();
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
}   // namespace f4m_140954610

// @f4 0x1409548a0
namespace f4m_1409548a0 {
// src: modding community (NiPoint3_1409548a0)
struct NiPoint3_1409548a0 {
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
struct SmallFunctor1409548a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409548a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409548a0* heap;
        NiPoint3_1409548a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409548a0* allocator) throw();

// BSTSmallArray<NiPoint3_1409548a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409548a0 {
    SmallAllocator1409548a0 allocator;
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

    NiPoint3_1409548a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409548a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409548a0& point)
    {
        SmallFunctor1409548a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409548a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409548a0;
struct ShapeB1409548a0;

extern const NiPoint3_1409548a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409548a0* FUN_14092b7f0(NiPoint3_1409548a0* out, const ShapeA1409548a0* a, const ShapeB1409548a0* b, const NiPoint3_1409548a0* direction) throw();
bool FUN_1408cc180(Simplex1409548a0* simplex, NiPoint3_1409548a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409548a0(const ShapeA1409548a0* a, const ShapeB1409548a0* b)
{
    Simplex1409548a0 simplex;
    simplex.Init();
    NiPoint3_1409548a0 support;
    simplex.PushBack(*FUN_14092b7f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409548a0 direction;
    {
        NiPoint3_1409548a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092b7f0(&support, a, b, &direction));
        NiPoint3_1409548a0& last = simplex.Back();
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
}   // namespace f4m_1409548a0

// @f4 0x140954b30
namespace f4m_140954b30 {
// src: modding community (NiPoint3_140954b30)
struct NiPoint3_140954b30 {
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
struct SmallFunctor140954b30 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140954b30 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140954b30* heap;
        NiPoint3_140954b30 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140954b30* allocator) throw();

// BSTSmallArray<NiPoint3_140954b30, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140954b30 {
    SmallAllocator140954b30 allocator;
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

    NiPoint3_140954b30* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140954b30& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140954b30& point)
    {
        SmallFunctor140954b30 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140954b30* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140954b30;
struct ShapeB140954b30;

extern const NiPoint3_140954b30 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140954b30* FUN_14092ba60(NiPoint3_140954b30* out, const ShapeA140954b30* a, const ShapeB140954b30* b, const NiPoint3_140954b30* direction) throw();
bool FUN_1408cc180(Simplex140954b30* simplex, NiPoint3_140954b30* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140954b30(const ShapeA140954b30* a, const ShapeB140954b30* b)
{
    Simplex140954b30 simplex;
    simplex.Init();
    NiPoint3_140954b30 support;
    simplex.PushBack(*FUN_14092ba60(&support, a, b, &DAT_1438487a0));
    NiPoint3_140954b30 direction;
    {
        NiPoint3_140954b30& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092ba60(&support, a, b, &direction));
        NiPoint3_140954b30& last = simplex.Back();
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
}   // namespace f4m_140954b30

// @f4 0x140954dc0
namespace f4m_140954dc0 {
// src: modding community (NiPoint3_140954dc0)
struct NiPoint3_140954dc0 {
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
struct SmallFunctor140954dc0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140954dc0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140954dc0* heap;
        NiPoint3_140954dc0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140954dc0* allocator) throw();

// BSTSmallArray<NiPoint3_140954dc0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140954dc0 {
    SmallAllocator140954dc0 allocator;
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

    NiPoint3_140954dc0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140954dc0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140954dc0& point)
    {
        SmallFunctor140954dc0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140954dc0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140954dc0;
struct ShapeB140954dc0;

extern const NiPoint3_140954dc0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140954dc0* FUN_14092bca0(NiPoint3_140954dc0* out, const ShapeA140954dc0* a, const ShapeB140954dc0* b, const NiPoint3_140954dc0* direction) throw();
bool FUN_1408cc180(Simplex140954dc0* simplex, NiPoint3_140954dc0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140954dc0(const ShapeA140954dc0* a, const ShapeB140954dc0* b)
{
    Simplex140954dc0 simplex;
    simplex.Init();
    NiPoint3_140954dc0 support;
    simplex.PushBack(*FUN_14092bca0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140954dc0 direction;
    {
        NiPoint3_140954dc0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092bca0(&support, a, b, &direction));
        NiPoint3_140954dc0& last = simplex.Back();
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
}   // namespace f4m_140954dc0
