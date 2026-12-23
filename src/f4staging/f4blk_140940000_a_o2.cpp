// src/f4staging/f4blk_140940000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14094a050
namespace f4m_14094a050 {
// src: modding community (NiPoint3_14094a050)
struct NiPoint3_14094a050 {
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
struct SmallFunctor14094a050 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094a050 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094a050* heap;
        NiPoint3_14094a050 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094a050* allocator) throw();

// BSTSmallArray<NiPoint3_14094a050, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094a050 {
    SmallAllocator14094a050 allocator;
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

    NiPoint3_14094a050* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094a050& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094a050& point)
    {
        SmallFunctor14094a050 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094a050* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094a050;
struct ShapeB14094a050;

extern const NiPoint3_14094a050 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094a050* FUN_140923cc0(NiPoint3_14094a050* out, const ShapeA14094a050* a, const ShapeB14094a050* b, const NiPoint3_14094a050* direction) throw();
bool FUN_1408cc180(Simplex14094a050* simplex, NiPoint3_14094a050* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094a050(const ShapeA14094a050* a, const ShapeB14094a050* b)
{
    Simplex14094a050 simplex;
    simplex.Init();
    NiPoint3_14094a050 support;
    simplex.PushBack(*FUN_140923cc0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094a050 direction;
    {
        NiPoint3_14094a050& last = simplex.Back();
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
        simplex.PushBack(*FUN_140923cc0(&support, a, b, &direction));
        NiPoint3_14094a050& last = simplex.Back();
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
}   // namespace f4m_14094a050

// @f4 0x14094a2e0
namespace f4m_14094a2e0 {
// src: modding community (NiPoint3_14094a2e0)
struct NiPoint3_14094a2e0 {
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
struct SmallFunctor14094a2e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094a2e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094a2e0* heap;
        NiPoint3_14094a2e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094a2e0* allocator) throw();

// BSTSmallArray<NiPoint3_14094a2e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094a2e0 {
    SmallAllocator14094a2e0 allocator;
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

    NiPoint3_14094a2e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094a2e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094a2e0& point)
    {
        SmallFunctor14094a2e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094a2e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094a2e0;
struct ShapeB14094a2e0;

extern const NiPoint3_14094a2e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094a2e0* FUN_140923f00(NiPoint3_14094a2e0* out, const ShapeA14094a2e0* a, const ShapeB14094a2e0* b, const NiPoint3_14094a2e0* direction) throw();
bool FUN_1408cc180(Simplex14094a2e0* simplex, NiPoint3_14094a2e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094a2e0(const ShapeA14094a2e0* a, const ShapeB14094a2e0* b)
{
    Simplex14094a2e0 simplex;
    simplex.Init();
    NiPoint3_14094a2e0 support;
    simplex.PushBack(*FUN_140923f00(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094a2e0 direction;
    {
        NiPoint3_14094a2e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140923f00(&support, a, b, &direction));
        NiPoint3_14094a2e0& last = simplex.Back();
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
}   // namespace f4m_14094a2e0

// @f4 0x14094a570
namespace f4m_14094a570 {
// src: modding community (NiPoint3_14094a570)
struct NiPoint3_14094a570 {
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
struct SmallFunctor14094a570 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094a570 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094a570* heap;
        NiPoint3_14094a570 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094a570* allocator) throw();

// BSTSmallArray<NiPoint3_14094a570, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094a570 {
    SmallAllocator14094a570 allocator;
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

    NiPoint3_14094a570* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094a570& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094a570& point)
    {
        SmallFunctor14094a570 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094a570* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094a570;
struct ShapeB14094a570;

extern const NiPoint3_14094a570 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094a570* FUN_140924180(NiPoint3_14094a570* out, const ShapeA14094a570* a, const ShapeB14094a570* b, const NiPoint3_14094a570* direction) throw();
bool FUN_1408cc180(Simplex14094a570* simplex, NiPoint3_14094a570* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094a570(const ShapeA14094a570* a, const ShapeB14094a570* b)
{
    Simplex14094a570 simplex;
    simplex.Init();
    NiPoint3_14094a570 support;
    simplex.PushBack(*FUN_140924180(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094a570 direction;
    {
        NiPoint3_14094a570& last = simplex.Back();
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
        simplex.PushBack(*FUN_140924180(&support, a, b, &direction));
        NiPoint3_14094a570& last = simplex.Back();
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
}   // namespace f4m_14094a570

// @f4 0x14094a800
namespace f4m_14094a800 {
// src: modding community (NiPoint3_14094a800)
struct NiPoint3_14094a800 {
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
struct SmallFunctor14094a800 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094a800 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094a800* heap;
        NiPoint3_14094a800 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094a800* allocator) throw();

// BSTSmallArray<NiPoint3_14094a800, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094a800 {
    SmallAllocator14094a800 allocator;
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

    NiPoint3_14094a800* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094a800& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094a800& point)
    {
        SmallFunctor14094a800 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094a800* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094a800;
struct ShapeB14094a800;

extern const NiPoint3_14094a800 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094a800* FUN_1409243d0(NiPoint3_14094a800* out, const ShapeA14094a800* a, const ShapeB14094a800* b, const NiPoint3_14094a800* direction) throw();
bool FUN_1408cc180(Simplex14094a800* simplex, NiPoint3_14094a800* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094a800(const ShapeA14094a800* a, const ShapeB14094a800* b)
{
    Simplex14094a800 simplex;
    simplex.Init();
    NiPoint3_14094a800 support;
    simplex.PushBack(*FUN_1409243d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094a800 direction;
    {
        NiPoint3_14094a800& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409243d0(&support, a, b, &direction));
        NiPoint3_14094a800& last = simplex.Back();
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
}   // namespace f4m_14094a800

// @f4 0x14094aa90
namespace f4m_14094aa90 {
// src: modding community (NiPoint3_14094aa90)
struct NiPoint3_14094aa90 {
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
struct SmallFunctor14094aa90 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094aa90 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094aa90* heap;
        NiPoint3_14094aa90 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094aa90* allocator) throw();

// BSTSmallArray<NiPoint3_14094aa90, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094aa90 {
    SmallAllocator14094aa90 allocator;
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

    NiPoint3_14094aa90* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094aa90& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094aa90& point)
    {
        SmallFunctor14094aa90 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094aa90* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094aa90;
struct ShapeB14094aa90;

extern const NiPoint3_14094aa90 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094aa90* FUN_140924610(NiPoint3_14094aa90* out, const ShapeA14094aa90* a, const ShapeB14094aa90* b, const NiPoint3_14094aa90* direction) throw();
bool FUN_1408cc180(Simplex14094aa90* simplex, NiPoint3_14094aa90* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094aa90(const ShapeA14094aa90* a, const ShapeB14094aa90* b)
{
    Simplex14094aa90 simplex;
    simplex.Init();
    NiPoint3_14094aa90 support;
    simplex.PushBack(*FUN_140924610(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094aa90 direction;
    {
        NiPoint3_14094aa90& last = simplex.Back();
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
        simplex.PushBack(*FUN_140924610(&support, a, b, &direction));
        NiPoint3_14094aa90& last = simplex.Back();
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
}   // namespace f4m_14094aa90

// @f4 0x14094ad20
namespace f4m_14094ad20 {
// src: modding community (NiPoint3_14094ad20)
struct NiPoint3_14094ad20 {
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
struct SmallFunctor14094ad20 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094ad20 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094ad20* heap;
        NiPoint3_14094ad20 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094ad20* allocator) throw();

// BSTSmallArray<NiPoint3_14094ad20, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094ad20 {
    SmallAllocator14094ad20 allocator;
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

    NiPoint3_14094ad20* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094ad20& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094ad20& point)
    {
        SmallFunctor14094ad20 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094ad20* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094ad20;
struct ShapeB14094ad20;

extern const NiPoint3_14094ad20 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094ad20* FUN_140924850(NiPoint3_14094ad20* out, const ShapeA14094ad20* a, const ShapeB14094ad20* b, const NiPoint3_14094ad20* direction) throw();
bool FUN_1408cc180(Simplex14094ad20* simplex, NiPoint3_14094ad20* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094ad20(const ShapeA14094ad20* a, const ShapeB14094ad20* b)
{
    Simplex14094ad20 simplex;
    simplex.Init();
    NiPoint3_14094ad20 support;
    simplex.PushBack(*FUN_140924850(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094ad20 direction;
    {
        NiPoint3_14094ad20& last = simplex.Back();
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
        simplex.PushBack(*FUN_140924850(&support, a, b, &direction));
        NiPoint3_14094ad20& last = simplex.Back();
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
}   // namespace f4m_14094ad20

// @f4 0x14094afb0
namespace f4m_14094afb0 {
// src: modding community (NiPoint3_14094afb0)
struct NiPoint3_14094afb0 {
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
struct SmallFunctor14094afb0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094afb0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094afb0* heap;
        NiPoint3_14094afb0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094afb0* allocator) throw();

// BSTSmallArray<NiPoint3_14094afb0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094afb0 {
    SmallAllocator14094afb0 allocator;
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

    NiPoint3_14094afb0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094afb0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094afb0& point)
    {
        SmallFunctor14094afb0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094afb0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094afb0;
struct ShapeB14094afb0;

extern const NiPoint3_14094afb0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094afb0* FUN_140924a60(NiPoint3_14094afb0* out, const ShapeA14094afb0* a, const ShapeB14094afb0* b, const NiPoint3_14094afb0* direction) throw();
bool FUN_1408cc180(Simplex14094afb0* simplex, NiPoint3_14094afb0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094afb0(const ShapeA14094afb0* a, const ShapeB14094afb0* b)
{
    Simplex14094afb0 simplex;
    simplex.Init();
    NiPoint3_14094afb0 support;
    simplex.PushBack(*FUN_140924a60(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094afb0 direction;
    {
        NiPoint3_14094afb0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140924a60(&support, a, b, &direction));
        NiPoint3_14094afb0& last = simplex.Back();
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
}   // namespace f4m_14094afb0
