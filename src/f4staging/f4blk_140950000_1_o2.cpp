// src/f4staging/f4blk_140950000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140951160
namespace f4m_140951160 {
// src: modding community (NiPoint3_140951160)
struct NiPoint3_140951160 {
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
struct SmallFunctor140951160 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140951160 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140951160* heap;
        NiPoint3_140951160 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140951160* allocator) throw();

// BSTSmallArray<NiPoint3_140951160, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140951160 {
    SmallAllocator140951160 allocator;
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

    NiPoint3_140951160* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140951160& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140951160& point)
    {
        SmallFunctor140951160 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140951160* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140951160;
struct ShapeB140951160;

extern const NiPoint3_140951160 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140951160* FUN_140928fe0(NiPoint3_140951160* out, const ShapeA140951160* a, const ShapeB140951160* b, const NiPoint3_140951160* direction) throw();
bool FUN_1408cc180(Simplex140951160* simplex, NiPoint3_140951160* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140951160(const ShapeA140951160* a, const ShapeB140951160* b)
{
    Simplex140951160 simplex;
    simplex.Init();
    NiPoint3_140951160 support;
    simplex.PushBack(*FUN_140928fe0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140951160 direction;
    {
        NiPoint3_140951160& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928fe0(&support, a, b, &direction));
        NiPoint3_140951160& last = simplex.Back();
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
}   // namespace f4m_140951160

// @f4 0x1409513f0
namespace f4m_1409513f0 {
// src: modding community (NiPoint3_1409513f0)
struct NiPoint3_1409513f0 {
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
struct SmallFunctor1409513f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409513f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409513f0* heap;
        NiPoint3_1409513f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409513f0* allocator) throw();

// BSTSmallArray<NiPoint3_1409513f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409513f0 {
    SmallAllocator1409513f0 allocator;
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

    NiPoint3_1409513f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409513f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409513f0& point)
    {
        SmallFunctor1409513f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409513f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409513f0;
struct ShapeB1409513f0;

extern const NiPoint3_1409513f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409513f0* FUN_1409291f0(NiPoint3_1409513f0* out, const ShapeA1409513f0* a, const ShapeB1409513f0* b, const NiPoint3_1409513f0* direction) throw();
bool FUN_1408cc180(Simplex1409513f0* simplex, NiPoint3_1409513f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409513f0(const ShapeA1409513f0* a, const ShapeB1409513f0* b)
{
    Simplex1409513f0 simplex;
    simplex.Init();
    NiPoint3_1409513f0 support;
    simplex.PushBack(*FUN_1409291f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409513f0 direction;
    {
        NiPoint3_1409513f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409291f0(&support, a, b, &direction));
        NiPoint3_1409513f0& last = simplex.Back();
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
}   // namespace f4m_1409513f0

// @f4 0x140951680
namespace f4m_140951680 {
// src: modding community (NiPoint3_140951680)
struct NiPoint3_140951680 {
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
struct SmallFunctor140951680 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140951680 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140951680* heap;
        NiPoint3_140951680 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140951680* allocator) throw();

// BSTSmallArray<NiPoint3_140951680, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140951680 {
    SmallAllocator140951680 allocator;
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

    NiPoint3_140951680* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140951680& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140951680& point)
    {
        SmallFunctor140951680 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140951680* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140951680;
struct ShapeB140951680;

extern const NiPoint3_140951680 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140951680* FUN_140929430(NiPoint3_140951680* out, const ShapeA140951680* a, const ShapeB140951680* b, const NiPoint3_140951680* direction) throw();
bool FUN_1408cc180(Simplex140951680* simplex, NiPoint3_140951680* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140951680(const ShapeA140951680* a, const ShapeB140951680* b)
{
    Simplex140951680 simplex;
    simplex.Init();
    NiPoint3_140951680 support;
    simplex.PushBack(*FUN_140929430(&support, a, b, &DAT_1438487a0));
    NiPoint3_140951680 direction;
    {
        NiPoint3_140951680& last = simplex.Back();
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
        simplex.PushBack(*FUN_140929430(&support, a, b, &direction));
        NiPoint3_140951680& last = simplex.Back();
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
}   // namespace f4m_140951680

// @f4 0x140951910
namespace f4m_140951910 {
// src: modding community (NiPoint3_140951910)
struct NiPoint3_140951910 {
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
struct SmallFunctor140951910 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140951910 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140951910* heap;
        NiPoint3_140951910 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140951910* allocator) throw();

// BSTSmallArray<NiPoint3_140951910, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140951910 {
    SmallAllocator140951910 allocator;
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

    NiPoint3_140951910* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140951910& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140951910& point)
    {
        SmallFunctor140951910 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140951910* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140951910;
struct ShapeB140951910;

extern const NiPoint3_140951910 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140951910* FUN_140929620(NiPoint3_140951910* out, const ShapeA140951910* a, const ShapeB140951910* b, const NiPoint3_140951910* direction) throw();
bool FUN_1408cc180(Simplex140951910* simplex, NiPoint3_140951910* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140951910(const ShapeA140951910* a, const ShapeB140951910* b)
{
    Simplex140951910 simplex;
    simplex.Init();
    NiPoint3_140951910 support;
    simplex.PushBack(*FUN_140929620(&support, a, b, &DAT_1438487a0));
    NiPoint3_140951910 direction;
    {
        NiPoint3_140951910& last = simplex.Back();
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
        simplex.PushBack(*FUN_140929620(&support, a, b, &direction));
        NiPoint3_140951910& last = simplex.Back();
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
}   // namespace f4m_140951910

// @f4 0x140951ba0
namespace f4m_140951ba0 {
// src: modding community (NiPoint3_140951ba0)
struct NiPoint3_140951ba0 {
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
struct SmallFunctor140951ba0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140951ba0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140951ba0* heap;
        NiPoint3_140951ba0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140951ba0* allocator) throw();

// BSTSmallArray<NiPoint3_140951ba0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140951ba0 {
    SmallAllocator140951ba0 allocator;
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

    NiPoint3_140951ba0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140951ba0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140951ba0& point)
    {
        SmallFunctor140951ba0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140951ba0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140951ba0;
struct ShapeB140951ba0;

extern const NiPoint3_140951ba0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140951ba0* FUN_1409297f0(NiPoint3_140951ba0* out, const ShapeA140951ba0* a, const ShapeB140951ba0* b, const NiPoint3_140951ba0* direction) throw();
bool FUN_1408cc180(Simplex140951ba0* simplex, NiPoint3_140951ba0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140951ba0(const ShapeA140951ba0* a, const ShapeB140951ba0* b)
{
    Simplex140951ba0 simplex;
    simplex.Init();
    NiPoint3_140951ba0 support;
    simplex.PushBack(*FUN_1409297f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140951ba0 direction;
    {
        NiPoint3_140951ba0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409297f0(&support, a, b, &direction));
        NiPoint3_140951ba0& last = simplex.Back();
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
}   // namespace f4m_140951ba0

// @f4 0x140951e30
namespace f4m_140951e30 {
// src: modding community (NiPoint3_140951e30)
struct NiPoint3_140951e30 {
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
struct SmallFunctor140951e30 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140951e30 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140951e30* heap;
        NiPoint3_140951e30 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140951e30* allocator) throw();

// BSTSmallArray<NiPoint3_140951e30, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140951e30 {
    SmallAllocator140951e30 allocator;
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

    NiPoint3_140951e30* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140951e30& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140951e30& point)
    {
        SmallFunctor140951e30 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140951e30* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140951e30;
struct ShapeB140951e30;

extern const NiPoint3_140951e30 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140951e30* FUN_1409299c0(NiPoint3_140951e30* out, const ShapeA140951e30* a, const ShapeB140951e30* b, const NiPoint3_140951e30* direction) throw();
bool FUN_1408cc180(Simplex140951e30* simplex, NiPoint3_140951e30* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140951e30(const ShapeA140951e30* a, const ShapeB140951e30* b)
{
    Simplex140951e30 simplex;
    simplex.Init();
    NiPoint3_140951e30 support;
    simplex.PushBack(*FUN_1409299c0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140951e30 direction;
    {
        NiPoint3_140951e30& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409299c0(&support, a, b, &direction));
        NiPoint3_140951e30& last = simplex.Back();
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
}   // namespace f4m_140951e30
