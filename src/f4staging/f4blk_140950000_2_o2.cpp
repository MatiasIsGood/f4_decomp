// src/f4staging/f4blk_140950000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409520c0
namespace f4m_1409520c0 {
// src: modding community (NiPoint3_1409520c0)
struct NiPoint3_1409520c0 {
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
struct SmallFunctor1409520c0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409520c0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409520c0* heap;
        NiPoint3_1409520c0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409520c0* allocator) throw();

// BSTSmallArray<NiPoint3_1409520c0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409520c0 {
    SmallAllocator1409520c0 allocator;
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

    NiPoint3_1409520c0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409520c0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409520c0& point)
    {
        SmallFunctor1409520c0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409520c0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409520c0;
struct ShapeB1409520c0;

extern const NiPoint3_1409520c0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409520c0* FUN_140929b90(NiPoint3_1409520c0* out, const ShapeA1409520c0* a, const ShapeB1409520c0* b, const NiPoint3_1409520c0* direction) throw();
bool FUN_1408cc180(Simplex1409520c0* simplex, NiPoint3_1409520c0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409520c0(const ShapeA1409520c0* a, const ShapeB1409520c0* b)
{
    Simplex1409520c0 simplex;
    simplex.Init();
    NiPoint3_1409520c0 support;
    simplex.PushBack(*FUN_140929b90(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409520c0 direction;
    {
        NiPoint3_1409520c0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140929b90(&support, a, b, &direction));
        NiPoint3_1409520c0& last = simplex.Back();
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
}   // namespace f4m_1409520c0

// @f4 0x140952350
namespace f4m_140952350 {
// src: modding community (NiPoint3_140952350)
struct NiPoint3_140952350 {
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
struct SmallFunctor140952350 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140952350 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140952350* heap;
        NiPoint3_140952350 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140952350* allocator) throw();

// BSTSmallArray<NiPoint3_140952350, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140952350 {
    SmallAllocator140952350 allocator;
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

    NiPoint3_140952350* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140952350& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140952350& point)
    {
        SmallFunctor140952350 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140952350* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140952350;
struct ShapeB140952350;

extern const NiPoint3_140952350 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140952350* FUN_140929d60(NiPoint3_140952350* out, const ShapeA140952350* a, const ShapeB140952350* b, const NiPoint3_140952350* direction) throw();
bool FUN_1408cc180(Simplex140952350* simplex, NiPoint3_140952350* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140952350(const ShapeA140952350* a, const ShapeB140952350* b)
{
    Simplex140952350 simplex;
    simplex.Init();
    NiPoint3_140952350 support;
    simplex.PushBack(*FUN_140929d60(&support, a, b, &DAT_1438487a0));
    NiPoint3_140952350 direction;
    {
        NiPoint3_140952350& last = simplex.Back();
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
        simplex.PushBack(*FUN_140929d60(&support, a, b, &direction));
        NiPoint3_140952350& last = simplex.Back();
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
}   // namespace f4m_140952350

// @f4 0x1409525e0
namespace f4m_1409525e0 {
// src: modding community (NiPoint3_1409525e0)
struct NiPoint3_1409525e0 {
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
struct SmallFunctor1409525e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409525e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409525e0* heap;
        NiPoint3_1409525e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409525e0* allocator) throw();

// BSTSmallArray<NiPoint3_1409525e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409525e0 {
    SmallAllocator1409525e0 allocator;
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

    NiPoint3_1409525e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409525e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409525e0& point)
    {
        SmallFunctor1409525e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409525e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409525e0;
struct ShapeB1409525e0;

extern const NiPoint3_1409525e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409525e0* FUN_140929ef0(NiPoint3_1409525e0* out, const ShapeA1409525e0* a, const ShapeB1409525e0* b, const NiPoint3_1409525e0* direction) throw();
bool FUN_1408cc180(Simplex1409525e0* simplex, NiPoint3_1409525e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409525e0(const ShapeA1409525e0* a, const ShapeB1409525e0* b)
{
    Simplex1409525e0 simplex;
    simplex.Init();
    NiPoint3_1409525e0 support;
    simplex.PushBack(*FUN_140929ef0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409525e0 direction;
    {
        NiPoint3_1409525e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140929ef0(&support, a, b, &direction));
        NiPoint3_1409525e0& last = simplex.Back();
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
}   // namespace f4m_1409525e0

// @f4 0x140952870
namespace f4m_140952870 {
// src: modding community (NiPoint3_140952870)
struct NiPoint3_140952870 {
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
struct SmallFunctor140952870 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140952870 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140952870* heap;
        NiPoint3_140952870 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140952870* allocator) throw();

// BSTSmallArray<NiPoint3_140952870, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140952870 {
    SmallAllocator140952870 allocator;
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

    NiPoint3_140952870* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140952870& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140952870& point)
    {
        SmallFunctor140952870 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140952870* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140952870;
struct ShapeB140952870;

extern const NiPoint3_140952870 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140952870* FUN_14092a030(NiPoint3_140952870* out, const ShapeA140952870* a, const ShapeB140952870* b, const NiPoint3_140952870* direction) throw();
bool FUN_1408cc180(Simplex140952870* simplex, NiPoint3_140952870* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140952870(const ShapeA140952870* a, const ShapeB140952870* b)
{
    Simplex140952870 simplex;
    simplex.Init();
    NiPoint3_140952870 support;
    simplex.PushBack(*FUN_14092a030(&support, a, b, &DAT_1438487a0));
    NiPoint3_140952870 direction;
    {
        NiPoint3_140952870& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092a030(&support, a, b, &direction));
        NiPoint3_140952870& last = simplex.Back();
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
}   // namespace f4m_140952870

// @f4 0x140952b00
namespace f4m_140952b00 {
// src: modding community (NiPoint3_140952b00)
struct NiPoint3_140952b00 {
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
struct SmallFunctor140952b00 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140952b00 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140952b00* heap;
        NiPoint3_140952b00 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140952b00* allocator) throw();

// BSTSmallArray<NiPoint3_140952b00, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140952b00 {
    SmallAllocator140952b00 allocator;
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

    NiPoint3_140952b00* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140952b00& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140952b00& point)
    {
        SmallFunctor140952b00 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140952b00* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140952b00;
struct ShapeB140952b00;

extern const NiPoint3_140952b00 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140952b00* FUN_14092a170(NiPoint3_140952b00* out, const ShapeA140952b00* a, const ShapeB140952b00* b, const NiPoint3_140952b00* direction) throw();
bool FUN_1408cc180(Simplex140952b00* simplex, NiPoint3_140952b00* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140952b00(const ShapeA140952b00* a, const ShapeB140952b00* b)
{
    Simplex140952b00 simplex;
    simplex.Init();
    NiPoint3_140952b00 support;
    simplex.PushBack(*FUN_14092a170(&support, a, b, &DAT_1438487a0));
    NiPoint3_140952b00 direction;
    {
        NiPoint3_140952b00& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092a170(&support, a, b, &direction));
        NiPoint3_140952b00& last = simplex.Back();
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
}   // namespace f4m_140952b00

// @f4 0x140952d90
namespace f4m_140952d90 {
// src: modding community (NiPoint3_140952d90)
struct NiPoint3_140952d90 {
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
struct SmallFunctor140952d90 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140952d90 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140952d90* heap;
        NiPoint3_140952d90 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140952d90* allocator) throw();

// BSTSmallArray<NiPoint3_140952d90, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140952d90 {
    SmallAllocator140952d90 allocator;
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

    NiPoint3_140952d90* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140952d90& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140952d90& point)
    {
        SmallFunctor140952d90 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140952d90* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140952d90;
struct ShapeB140952d90;

extern const NiPoint3_140952d90 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140952d90* FUN_14092a2b0(NiPoint3_140952d90* out, const ShapeA140952d90* a, const ShapeB140952d90* b, const NiPoint3_140952d90* direction) throw();
bool FUN_1408cc180(Simplex140952d90* simplex, NiPoint3_140952d90* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140952d90(const ShapeA140952d90* a, const ShapeB140952d90* b)
{
    Simplex140952d90 simplex;
    simplex.Init();
    NiPoint3_140952d90 support;
    simplex.PushBack(*FUN_14092a2b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140952d90 direction;
    {
        NiPoint3_140952d90& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092a2b0(&support, a, b, &direction));
        NiPoint3_140952d90& last = simplex.Back();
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
}   // namespace f4m_140952d90
