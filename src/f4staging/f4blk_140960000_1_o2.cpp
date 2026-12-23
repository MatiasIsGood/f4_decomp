// src/f4staging/f4blk_140960000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140961280
namespace f4m_140961280 {
// src: modding community (NiPoint3_140961280)
struct NiPoint3_140961280 {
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
struct SmallFunctor140961280 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140961280 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140961280* heap;
        NiPoint3_140961280 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140961280* allocator) throw();

// BSTSmallArray<NiPoint3_140961280, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140961280 {
    SmallAllocator140961280 allocator;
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

    NiPoint3_140961280* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140961280& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140961280& point)
    {
        SmallFunctor140961280 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140961280* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140961280;
struct ShapeB140961280;

extern const NiPoint3_140961280 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140961280* FUN_140932df0(NiPoint3_140961280* out, const ShapeA140961280* a, const ShapeB140961280* b, const NiPoint3_140961280* direction) throw();
bool FUN_1408cc180(Simplex140961280* simplex, NiPoint3_140961280* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140961280(const ShapeA140961280* a, const ShapeB140961280* b)
{
    Simplex140961280 simplex;
    simplex.Init();
    NiPoint3_140961280 support;
    simplex.PushBack(*FUN_140932df0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140961280 direction;
    {
        NiPoint3_140961280& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932df0(&support, a, b, &direction));
        NiPoint3_140961280& last = simplex.Back();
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
}   // namespace f4m_140961280

// @f4 0x140961510
namespace f4m_140961510 {
// src: modding community (NiPoint3_140961510)
struct NiPoint3_140961510 {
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
struct SmallFunctor140961510 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140961510 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140961510* heap;
        NiPoint3_140961510 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140961510* allocator) throw();

// BSTSmallArray<NiPoint3_140961510, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140961510 {
    SmallAllocator140961510 allocator;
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

    NiPoint3_140961510* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140961510& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140961510& point)
    {
        SmallFunctor140961510 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140961510* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140961510;
struct ShapeB140961510;

extern const NiPoint3_140961510 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140961510* FUN_140932fe0(NiPoint3_140961510* out, const ShapeA140961510* a, const ShapeB140961510* b, const NiPoint3_140961510* direction) throw();
bool FUN_1408cc180(Simplex140961510* simplex, NiPoint3_140961510* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140961510(const ShapeA140961510* a, const ShapeB140961510* b)
{
    Simplex140961510 simplex;
    simplex.Init();
    NiPoint3_140961510 support;
    simplex.PushBack(*FUN_140932fe0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140961510 direction;
    {
        NiPoint3_140961510& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932fe0(&support, a, b, &direction));
        NiPoint3_140961510& last = simplex.Back();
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
}   // namespace f4m_140961510

// @f4 0x1409617a0
namespace f4m_1409617a0 {
// src: modding community (NiPoint3_1409617a0)
struct NiPoint3_1409617a0 {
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
struct SmallFunctor1409617a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409617a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409617a0* heap;
        NiPoint3_1409617a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409617a0* allocator) throw();

// BSTSmallArray<NiPoint3_1409617a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409617a0 {
    SmallAllocator1409617a0 allocator;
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

    NiPoint3_1409617a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409617a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409617a0& point)
    {
        SmallFunctor1409617a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409617a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409617a0;
struct ShapeB1409617a0;

extern const NiPoint3_1409617a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409617a0* FUN_1409331d0(NiPoint3_1409617a0* out, const ShapeA1409617a0* a, const ShapeB1409617a0* b, const NiPoint3_1409617a0* direction) throw();
bool FUN_1408cc180(Simplex1409617a0* simplex, NiPoint3_1409617a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409617a0(const ShapeA1409617a0* a, const ShapeB1409617a0* b)
{
    Simplex1409617a0 simplex;
    simplex.Init();
    NiPoint3_1409617a0 support;
    simplex.PushBack(*FUN_1409331d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409617a0 direction;
    {
        NiPoint3_1409617a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409331d0(&support, a, b, &direction));
        NiPoint3_1409617a0& last = simplex.Back();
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
}   // namespace f4m_1409617a0

// @f4 0x140961a30
namespace f4m_140961a30 {
// src: modding community (NiPoint3_140961a30)
struct NiPoint3_140961a30 {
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
struct SmallFunctor140961a30 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140961a30 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140961a30* heap;
        NiPoint3_140961a30 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140961a30* allocator) throw();

// BSTSmallArray<NiPoint3_140961a30, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140961a30 {
    SmallAllocator140961a30 allocator;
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

    NiPoint3_140961a30* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140961a30& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140961a30& point)
    {
        SmallFunctor140961a30 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140961a30* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140961a30;
struct ShapeB140961a30;

extern const NiPoint3_140961a30 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140961a30* FUN_1409333a0(NiPoint3_140961a30* out, const ShapeA140961a30* a, const ShapeB140961a30* b, const NiPoint3_140961a30* direction) throw();
bool FUN_1408cc180(Simplex140961a30* simplex, NiPoint3_140961a30* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140961a30(const ShapeA140961a30* a, const ShapeB140961a30* b)
{
    Simplex140961a30 simplex;
    simplex.Init();
    NiPoint3_140961a30 support;
    simplex.PushBack(*FUN_1409333a0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140961a30 direction;
    {
        NiPoint3_140961a30& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409333a0(&support, a, b, &direction));
        NiPoint3_140961a30& last = simplex.Back();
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
}   // namespace f4m_140961a30

// @f4 0x140961cc0
namespace f4m_140961cc0 {
// src: modding community (NiPoint3_140961cc0)
struct NiPoint3_140961cc0 {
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
struct SmallFunctor140961cc0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140961cc0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140961cc0* heap;
        NiPoint3_140961cc0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140961cc0* allocator) throw();

// BSTSmallArray<NiPoint3_140961cc0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140961cc0 {
    SmallAllocator140961cc0 allocator;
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

    NiPoint3_140961cc0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140961cc0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140961cc0& point)
    {
        SmallFunctor140961cc0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140961cc0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140961cc0;
struct ShapeB140961cc0;

extern const NiPoint3_140961cc0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140961cc0* FUN_1409335d0(NiPoint3_140961cc0* out, const ShapeA140961cc0* a, const ShapeB140961cc0* b, const NiPoint3_140961cc0* direction) throw();
bool FUN_1408cc180(Simplex140961cc0* simplex, NiPoint3_140961cc0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140961cc0(const ShapeA140961cc0* a, const ShapeB140961cc0* b)
{
    Simplex140961cc0 simplex;
    simplex.Init();
    NiPoint3_140961cc0 support;
    simplex.PushBack(*FUN_1409335d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140961cc0 direction;
    {
        NiPoint3_140961cc0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409335d0(&support, a, b, &direction));
        NiPoint3_140961cc0& last = simplex.Back();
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
}   // namespace f4m_140961cc0

// @f4 0x140961f50
namespace f4m_140961f50 {
// src: modding community (NiPoint3_140961f50)
struct NiPoint3_140961f50 {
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
struct SmallFunctor140961f50 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140961f50 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140961f50* heap;
        NiPoint3_140961f50 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140961f50* allocator) throw();

// BSTSmallArray<NiPoint3_140961f50, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140961f50 {
    SmallAllocator140961f50 allocator;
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

    NiPoint3_140961f50* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140961f50& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140961f50& point)
    {
        SmallFunctor140961f50 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140961f50* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140961f50;
struct ShapeB140961f50;

extern const NiPoint3_140961f50 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140961f50* FUN_1409337c0(NiPoint3_140961f50* out, const ShapeA140961f50* a, const ShapeB140961f50* b, const NiPoint3_140961f50* direction) throw();
bool FUN_1408cc180(Simplex140961f50* simplex, NiPoint3_140961f50* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140961f50(const ShapeA140961f50* a, const ShapeB140961f50* b)
{
    Simplex140961f50 simplex;
    simplex.Init();
    NiPoint3_140961f50 support;
    simplex.PushBack(*FUN_1409337c0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140961f50 direction;
    {
        NiPoint3_140961f50& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409337c0(&support, a, b, &direction));
        NiPoint3_140961f50& last = simplex.Back();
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
}   // namespace f4m_140961f50
