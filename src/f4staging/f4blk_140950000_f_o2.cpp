// src/f4staging/f4blk_140950000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14095f1e0
namespace f4m_14095f1e0 {
// src: modding community (NiPoint3_14095f1e0)
struct NiPoint3_14095f1e0 {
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
struct SmallFunctor14095f1e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095f1e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095f1e0* heap;
        NiPoint3_14095f1e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095f1e0* allocator) throw();

// BSTSmallArray<NiPoint3_14095f1e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095f1e0 {
    SmallAllocator14095f1e0 allocator;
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

    NiPoint3_14095f1e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095f1e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095f1e0& point)
    {
        SmallFunctor14095f1e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095f1e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095f1e0;
struct ShapeB14095f1e0;

extern const NiPoint3_14095f1e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095f1e0* FUN_140931b90(NiPoint3_14095f1e0* out, const ShapeA14095f1e0* a, const ShapeB14095f1e0* b, const NiPoint3_14095f1e0* direction) throw();
bool FUN_1408cc180(Simplex14095f1e0* simplex, NiPoint3_14095f1e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095f1e0(const ShapeA14095f1e0* a, const ShapeB14095f1e0* b)
{
    Simplex14095f1e0 simplex;
    simplex.Init();
    NiPoint3_14095f1e0 support;
    simplex.PushBack(*FUN_140931b90(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095f1e0 direction;
    {
        NiPoint3_14095f1e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931b90(&support, a, b, &direction));
        NiPoint3_14095f1e0& last = simplex.Back();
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
}   // namespace f4m_14095f1e0

// @f4 0x14095f470
namespace f4m_14095f470 {
// src: modding community (NiPoint3_14095f470)
struct NiPoint3_14095f470 {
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
struct SmallFunctor14095f470 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095f470 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095f470* heap;
        NiPoint3_14095f470 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095f470* allocator) throw();

// BSTSmallArray<NiPoint3_14095f470, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095f470 {
    SmallAllocator14095f470 allocator;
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

    NiPoint3_14095f470* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095f470& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095f470& point)
    {
        SmallFunctor14095f470 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095f470* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095f470;
struct ShapeB14095f470;

extern const NiPoint3_14095f470 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095f470* FUN_140931d40(NiPoint3_14095f470* out, const ShapeA14095f470* a, const ShapeB14095f470* b, const NiPoint3_14095f470* direction) throw();
bool FUN_1408cc180(Simplex14095f470* simplex, NiPoint3_14095f470* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095f470(const ShapeA14095f470* a, const ShapeB14095f470* b)
{
    Simplex14095f470 simplex;
    simplex.Init();
    NiPoint3_14095f470 support;
    simplex.PushBack(*FUN_140931d40(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095f470 direction;
    {
        NiPoint3_14095f470& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931d40(&support, a, b, &direction));
        NiPoint3_14095f470& last = simplex.Back();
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
}   // namespace f4m_14095f470

// @f4 0x14095f700
namespace f4m_14095f700 {
// src: modding community (NiPoint3_14095f700)
struct NiPoint3_14095f700 {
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
struct SmallFunctor14095f700 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095f700 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095f700* heap;
        NiPoint3_14095f700 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095f700* allocator) throw();

// BSTSmallArray<NiPoint3_14095f700, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095f700 {
    SmallAllocator14095f700 allocator;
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

    NiPoint3_14095f700* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095f700& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095f700& point)
    {
        SmallFunctor14095f700 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095f700* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095f700;
struct ShapeB14095f700;

extern const NiPoint3_14095f700 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095f700* FUN_140931ed0(NiPoint3_14095f700* out, const ShapeA14095f700* a, const ShapeB14095f700* b, const NiPoint3_14095f700* direction) throw();
bool FUN_1408cc180(Simplex14095f700* simplex, NiPoint3_14095f700* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095f700(const ShapeA14095f700* a, const ShapeB14095f700* b)
{
    Simplex14095f700 simplex;
    simplex.Init();
    NiPoint3_14095f700 support;
    simplex.PushBack(*FUN_140931ed0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095f700 direction;
    {
        NiPoint3_14095f700& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931ed0(&support, a, b, &direction));
        NiPoint3_14095f700& last = simplex.Back();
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
}   // namespace f4m_14095f700

// @f4 0x14095f990
namespace f4m_14095f990 {
// src: modding community (NiPoint3_14095f990)
struct NiPoint3_14095f990 {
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
struct SmallFunctor14095f990 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095f990 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095f990* heap;
        NiPoint3_14095f990 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095f990* allocator) throw();

// BSTSmallArray<NiPoint3_14095f990, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095f990 {
    SmallAllocator14095f990 allocator;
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

    NiPoint3_14095f990* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095f990& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095f990& point)
    {
        SmallFunctor14095f990 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095f990* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095f990;
struct ShapeB14095f990;

extern const NiPoint3_14095f990 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095f990* FUN_140931ff0(NiPoint3_14095f990* out, const ShapeA14095f990* a, const ShapeB14095f990* b, const NiPoint3_14095f990* direction) throw();
bool FUN_1408cc180(Simplex14095f990* simplex, NiPoint3_14095f990* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095f990(const ShapeA14095f990* a, const ShapeB14095f990* b)
{
    Simplex14095f990 simplex;
    simplex.Init();
    NiPoint3_14095f990 support;
    simplex.PushBack(*FUN_140931ff0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095f990 direction;
    {
        NiPoint3_14095f990& last = simplex.Back();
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
        simplex.PushBack(*FUN_140931ff0(&support, a, b, &direction));
        NiPoint3_14095f990& last = simplex.Back();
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
}   // namespace f4m_14095f990

// @f4 0x14095fc20
namespace f4m_14095fc20 {
// src: modding community (NiPoint3_14095fc20)
struct NiPoint3_14095fc20 {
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
struct SmallFunctor14095fc20 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095fc20 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095fc20* heap;
        NiPoint3_14095fc20 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095fc20* allocator) throw();

// BSTSmallArray<NiPoint3_14095fc20, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095fc20 {
    SmallAllocator14095fc20 allocator;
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

    NiPoint3_14095fc20* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095fc20& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095fc20& point)
    {
        SmallFunctor14095fc20 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095fc20* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095fc20;
struct ShapeB14095fc20;

extern const NiPoint3_14095fc20 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095fc20* FUN_140932120(NiPoint3_14095fc20* out, const ShapeA14095fc20* a, const ShapeB14095fc20* b, const NiPoint3_14095fc20* direction) throw();
bool FUN_1408cc180(Simplex14095fc20* simplex, NiPoint3_14095fc20* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095fc20(const ShapeA14095fc20* a, const ShapeB14095fc20* b)
{
    Simplex14095fc20 simplex;
    simplex.Init();
    NiPoint3_14095fc20 support;
    simplex.PushBack(*FUN_140932120(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095fc20 direction;
    {
        NiPoint3_14095fc20& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932120(&support, a, b, &direction));
        NiPoint3_14095fc20& last = simplex.Back();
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
}   // namespace f4m_14095fc20

// @f4 0x14095feb0
namespace f4m_14095feb0 {
// src: modding community (NiPoint3_14095feb0)
struct NiPoint3_14095feb0 {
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
struct SmallFunctor14095feb0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095feb0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095feb0* heap;
        NiPoint3_14095feb0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095feb0* allocator) throw();

// BSTSmallArray<NiPoint3_14095feb0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095feb0 {
    SmallAllocator14095feb0 allocator;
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

    NiPoint3_14095feb0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095feb0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095feb0& point)
    {
        SmallFunctor14095feb0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095feb0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095feb0;
struct ShapeB14095feb0;

extern const NiPoint3_14095feb0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095feb0* FUN_140932250(NiPoint3_14095feb0* out, const ShapeA14095feb0* a, const ShapeB14095feb0* b, const NiPoint3_14095feb0* direction) throw();
bool FUN_1408cc180(Simplex14095feb0* simplex, NiPoint3_14095feb0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095feb0(const ShapeA14095feb0* a, const ShapeB14095feb0* b)
{
    Simplex14095feb0 simplex;
    simplex.Init();
    NiPoint3_14095feb0 support;
    simplex.PushBack(*FUN_140932250(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095feb0 direction;
    {
        NiPoint3_14095feb0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932250(&support, a, b, &direction));
        NiPoint3_14095feb0& last = simplex.Back();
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
}   // namespace f4m_14095feb0
