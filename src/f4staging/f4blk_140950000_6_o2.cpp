// src/f4staging/f4blk_140950000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140956240
namespace f4m_140956240 {
// src: modding community (NiPoint3_140956240)
struct NiPoint3_140956240 {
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
struct SmallFunctor140956240 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140956240 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140956240* heap;
        NiPoint3_140956240 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140956240* allocator) throw();

// BSTSmallArray<NiPoint3_140956240, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140956240 {
    SmallAllocator140956240 allocator;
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

    NiPoint3_140956240* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140956240& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140956240& point)
    {
        SmallFunctor140956240 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140956240* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140956240;
struct ShapeB140956240;

extern const NiPoint3_140956240 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140956240* FUN_14092cce0(NiPoint3_140956240* out, const ShapeA140956240* a, const ShapeB140956240* b, const NiPoint3_140956240* direction) throw();
bool FUN_1408cc180(Simplex140956240* simplex, NiPoint3_140956240* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140956240(const ShapeA140956240* a, const ShapeB140956240* b)
{
    Simplex140956240 simplex;
    simplex.Init();
    NiPoint3_140956240 support;
    simplex.PushBack(*FUN_14092cce0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140956240 direction;
    {
        NiPoint3_140956240& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092cce0(&support, a, b, &direction));
        NiPoint3_140956240& last = simplex.Back();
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
}   // namespace f4m_140956240

// @f4 0x1409564d0
namespace f4m_1409564d0 {
// src: modding community (NiPoint3_1409564d0)
struct NiPoint3_1409564d0 {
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
struct SmallFunctor1409564d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409564d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409564d0* heap;
        NiPoint3_1409564d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409564d0* allocator) throw();

// BSTSmallArray<NiPoint3_1409564d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409564d0 {
    SmallAllocator1409564d0 allocator;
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

    NiPoint3_1409564d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409564d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409564d0& point)
    {
        SmallFunctor1409564d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409564d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409564d0;
struct ShapeB1409564d0;

extern const NiPoint3_1409564d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409564d0* FUN_14092cec0(NiPoint3_1409564d0* out, const ShapeA1409564d0* a, const ShapeB1409564d0* b, const NiPoint3_1409564d0* direction) throw();
bool FUN_1408cc180(Simplex1409564d0* simplex, NiPoint3_1409564d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409564d0(const ShapeA1409564d0* a, const ShapeB1409564d0* b)
{
    Simplex1409564d0 simplex;
    simplex.Init();
    NiPoint3_1409564d0 support;
    simplex.PushBack(*FUN_14092cec0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409564d0 direction;
    {
        NiPoint3_1409564d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092cec0(&support, a, b, &direction));
        NiPoint3_1409564d0& last = simplex.Back();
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
}   // namespace f4m_1409564d0

// @f4 0x140956760
namespace f4m_140956760 {
// src: modding community (NiPoint3_140956760)
struct NiPoint3_140956760 {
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
struct SmallFunctor140956760 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140956760 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140956760* heap;
        NiPoint3_140956760 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140956760* allocator) throw();

// BSTSmallArray<NiPoint3_140956760, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140956760 {
    SmallAllocator140956760 allocator;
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

    NiPoint3_140956760* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140956760& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140956760& point)
    {
        SmallFunctor140956760 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140956760* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140956760;
struct ShapeB140956760;

extern const NiPoint3_140956760 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140956760* FUN_14092d0b0(NiPoint3_140956760* out, const ShapeA140956760* a, const ShapeB140956760* b, const NiPoint3_140956760* direction) throw();
bool FUN_1408cc180(Simplex140956760* simplex, NiPoint3_140956760* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140956760(const ShapeA140956760* a, const ShapeB140956760* b)
{
    Simplex140956760 simplex;
    simplex.Init();
    NiPoint3_140956760 support;
    simplex.PushBack(*FUN_14092d0b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140956760 direction;
    {
        NiPoint3_140956760& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092d0b0(&support, a, b, &direction));
        NiPoint3_140956760& last = simplex.Back();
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
}   // namespace f4m_140956760

// @f4 0x1409569f0
namespace f4m_1409569f0 {
// src: modding community (NiPoint3_1409569f0)
struct NiPoint3_1409569f0 {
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
struct SmallFunctor1409569f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409569f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409569f0* heap;
        NiPoint3_1409569f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409569f0* allocator) throw();

// BSTSmallArray<NiPoint3_1409569f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409569f0 {
    SmallAllocator1409569f0 allocator;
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

    NiPoint3_1409569f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409569f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409569f0& point)
    {
        SmallFunctor1409569f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409569f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409569f0;
struct ShapeB1409569f0;

extern const NiPoint3_1409569f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409569f0* FUN_14092d200(NiPoint3_1409569f0* out, const ShapeA1409569f0* a, const ShapeB1409569f0* b, const NiPoint3_1409569f0* direction) throw();
bool FUN_1408cc180(Simplex1409569f0* simplex, NiPoint3_1409569f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409569f0(const ShapeA1409569f0* a, const ShapeB1409569f0* b)
{
    Simplex1409569f0 simplex;
    simplex.Init();
    NiPoint3_1409569f0 support;
    simplex.PushBack(*FUN_14092d200(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409569f0 direction;
    {
        NiPoint3_1409569f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092d200(&support, a, b, &direction));
        NiPoint3_1409569f0& last = simplex.Back();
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
}   // namespace f4m_1409569f0

// @f4 0x140956c80
namespace f4m_140956c80 {
// src: modding community (NiPoint3_140956c80)
struct NiPoint3_140956c80 {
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
struct SmallFunctor140956c80 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140956c80 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140956c80* heap;
        NiPoint3_140956c80 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140956c80* allocator) throw();

// BSTSmallArray<NiPoint3_140956c80, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140956c80 {
    SmallAllocator140956c80 allocator;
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

    NiPoint3_140956c80* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140956c80& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140956c80& point)
    {
        SmallFunctor140956c80 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140956c80* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140956c80;
struct ShapeB140956c80;

extern const NiPoint3_140956c80 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140956c80* FUN_14092d3b0(NiPoint3_140956c80* out, const ShapeA140956c80* a, const ShapeB140956c80* b, const NiPoint3_140956c80* direction) throw();
bool FUN_1408cc180(Simplex140956c80* simplex, NiPoint3_140956c80* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140956c80(const ShapeA140956c80* a, const ShapeB140956c80* b)
{
    Simplex140956c80 simplex;
    simplex.Init();
    NiPoint3_140956c80 support;
    simplex.PushBack(*FUN_14092d3b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140956c80 direction;
    {
        NiPoint3_140956c80& last = simplex.Back();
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
        simplex.PushBack(*FUN_14092d3b0(&support, a, b, &direction));
        NiPoint3_140956c80& last = simplex.Back();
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
}   // namespace f4m_140956c80
