// src/f4staging/f4blk_140950000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140950490
namespace f4m_140950490 {
// src: modding community (NiPoint3_140950490)
struct NiPoint3_140950490 {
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
struct SmallFunctor140950490 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140950490 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140950490* heap;
        NiPoint3_140950490 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140950490* allocator) throw();

// BSTSmallArray<NiPoint3_140950490, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140950490 {
    SmallAllocator140950490 allocator;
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

    NiPoint3_140950490* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140950490& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140950490& point)
    {
        SmallFunctor140950490 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140950490* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140950490;
struct ShapeB140950490;

extern const NiPoint3_140950490 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140950490* FUN_140928580(NiPoint3_140950490* out, const ShapeA140950490* a, const ShapeB140950490* b, const NiPoint3_140950490* direction) throw();
bool FUN_1408cc180(Simplex140950490* simplex, NiPoint3_140950490* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140950490(const ShapeA140950490* a, const ShapeB140950490* b)
{
    Simplex140950490 simplex;
    simplex.Init();
    NiPoint3_140950490 support;
    simplex.PushBack(*FUN_140928580(&support, a, b, &DAT_1438487a0));
    NiPoint3_140950490 direction;
    {
        NiPoint3_140950490& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928580(&support, a, b, &direction));
        NiPoint3_140950490& last = simplex.Back();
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
}   // namespace f4m_140950490

// @f4 0x140950720
namespace f4m_140950720 {
// src: modding community (NiPoint3_140950720)
struct NiPoint3_140950720 {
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
struct SmallFunctor140950720 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140950720 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140950720* heap;
        NiPoint3_140950720 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140950720* allocator) throw();

// BSTSmallArray<NiPoint3_140950720, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140950720 {
    SmallAllocator140950720 allocator;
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

    NiPoint3_140950720* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140950720& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140950720& point)
    {
        SmallFunctor140950720 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140950720* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140950720;
struct ShapeB140950720;

extern const NiPoint3_140950720 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140950720* FUN_140928750(NiPoint3_140950720* out, const ShapeA140950720* a, const ShapeB140950720* b, const NiPoint3_140950720* direction) throw();
bool FUN_1408cc180(Simplex140950720* simplex, NiPoint3_140950720* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140950720(const ShapeA140950720* a, const ShapeB140950720* b)
{
    Simplex140950720 simplex;
    simplex.Init();
    NiPoint3_140950720 support;
    simplex.PushBack(*FUN_140928750(&support, a, b, &DAT_1438487a0));
    NiPoint3_140950720 direction;
    {
        NiPoint3_140950720& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928750(&support, a, b, &direction));
        NiPoint3_140950720& last = simplex.Back();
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
}   // namespace f4m_140950720

// @f4 0x1409509b0
namespace f4m_1409509b0 {
// src: modding community (NiPoint3_1409509b0)
struct NiPoint3_1409509b0 {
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
struct SmallFunctor1409509b0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409509b0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409509b0* heap;
        NiPoint3_1409509b0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409509b0* allocator) throw();

// BSTSmallArray<NiPoint3_1409509b0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409509b0 {
    SmallAllocator1409509b0 allocator;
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

    NiPoint3_1409509b0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409509b0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409509b0& point)
    {
        SmallFunctor1409509b0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409509b0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409509b0;
struct ShapeB1409509b0;

extern const NiPoint3_1409509b0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409509b0* FUN_140928990(NiPoint3_1409509b0* out, const ShapeA1409509b0* a, const ShapeB1409509b0* b, const NiPoint3_1409509b0* direction) throw();
bool FUN_1408cc180(Simplex1409509b0* simplex, NiPoint3_1409509b0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409509b0(const ShapeA1409509b0* a, const ShapeB1409509b0* b)
{
    Simplex1409509b0 simplex;
    simplex.Init();
    NiPoint3_1409509b0 support;
    simplex.PushBack(*FUN_140928990(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409509b0 direction;
    {
        NiPoint3_1409509b0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928990(&support, a, b, &direction));
        NiPoint3_1409509b0& last = simplex.Back();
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
}   // namespace f4m_1409509b0

// @f4 0x140950c40
namespace f4m_140950c40 {
// src: modding community (NiPoint3_140950c40)
struct NiPoint3_140950c40 {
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
struct SmallFunctor140950c40 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140950c40 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140950c40* heap;
        NiPoint3_140950c40 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140950c40* allocator) throw();

// BSTSmallArray<NiPoint3_140950c40, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140950c40 {
    SmallAllocator140950c40 allocator;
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

    NiPoint3_140950c40* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140950c40& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140950c40& point)
    {
        SmallFunctor140950c40 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140950c40* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140950c40;
struct ShapeB140950c40;

extern const NiPoint3_140950c40 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140950c40* FUN_140928bc0(NiPoint3_140950c40* out, const ShapeA140950c40* a, const ShapeB140950c40* b, const NiPoint3_140950c40* direction) throw();
bool FUN_1408cc180(Simplex140950c40* simplex, NiPoint3_140950c40* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140950c40(const ShapeA140950c40* a, const ShapeB140950c40* b)
{
    Simplex140950c40 simplex;
    simplex.Init();
    NiPoint3_140950c40 support;
    simplex.PushBack(*FUN_140928bc0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140950c40 direction;
    {
        NiPoint3_140950c40& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928bc0(&support, a, b, &direction));
        NiPoint3_140950c40& last = simplex.Back();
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
}   // namespace f4m_140950c40

// @f4 0x140950ed0
namespace f4m_140950ed0 {
// src: modding community (NiPoint3_140950ed0)
struct NiPoint3_140950ed0 {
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
struct SmallFunctor140950ed0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140950ed0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140950ed0* heap;
        NiPoint3_140950ed0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140950ed0* allocator) throw();

// BSTSmallArray<NiPoint3_140950ed0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140950ed0 {
    SmallAllocator140950ed0 allocator;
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

    NiPoint3_140950ed0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140950ed0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140950ed0& point)
    {
        SmallFunctor140950ed0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140950ed0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140950ed0;
struct ShapeB140950ed0;

extern const NiPoint3_140950ed0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140950ed0* FUN_140928dd0(NiPoint3_140950ed0* out, const ShapeA140950ed0* a, const ShapeB140950ed0* b, const NiPoint3_140950ed0* direction) throw();
bool FUN_1408cc180(Simplex140950ed0* simplex, NiPoint3_140950ed0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140950ed0(const ShapeA140950ed0* a, const ShapeB140950ed0* b)
{
    Simplex140950ed0 simplex;
    simplex.Init();
    NiPoint3_140950ed0 support;
    simplex.PushBack(*FUN_140928dd0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140950ed0 direction;
    {
        NiPoint3_140950ed0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928dd0(&support, a, b, &direction));
        NiPoint3_140950ed0& last = simplex.Back();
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
}   // namespace f4m_140950ed0
