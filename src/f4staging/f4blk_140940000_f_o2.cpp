// src/f4staging/f4blk_140940000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14094f130
namespace f4m_14094f130 {
// src: modding community (NiPoint3_14094f130)
struct NiPoint3_14094f130 {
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
struct SmallFunctor14094f130 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094f130 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094f130* heap;
        NiPoint3_14094f130 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094f130* allocator) throw();

// BSTSmallArray<NiPoint3_14094f130, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094f130 {
    SmallAllocator14094f130 allocator;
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

    NiPoint3_14094f130* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094f130& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094f130& point)
    {
        SmallFunctor14094f130 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094f130* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094f130;
struct ShapeB14094f130;

extern const NiPoint3_14094f130 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094f130* FUN_140927b20(NiPoint3_14094f130* out, const ShapeA14094f130* a, const ShapeB14094f130* b, const NiPoint3_14094f130* direction) throw();
bool FUN_1408cc180(Simplex14094f130* simplex, NiPoint3_14094f130* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094f130(const ShapeA14094f130* a, const ShapeB14094f130* b)
{
    Simplex14094f130 simplex;
    simplex.Init();
    NiPoint3_14094f130 support;
    simplex.PushBack(*FUN_140927b20(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094f130 direction;
    {
        NiPoint3_14094f130& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927b20(&support, a, b, &direction));
        NiPoint3_14094f130& last = simplex.Back();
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
}   // namespace f4m_14094f130

// @f4 0x14094f3c0
namespace f4m_14094f3c0 {
// src: modding community (NiPoint3_14094f3c0)
struct NiPoint3_14094f3c0 {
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
struct SmallFunctor14094f3c0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094f3c0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094f3c0* heap;
        NiPoint3_14094f3c0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094f3c0* allocator) throw();

// BSTSmallArray<NiPoint3_14094f3c0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094f3c0 {
    SmallAllocator14094f3c0 allocator;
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

    NiPoint3_14094f3c0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094f3c0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094f3c0& point)
    {
        SmallFunctor14094f3c0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094f3c0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094f3c0;
struct ShapeB14094f3c0;

extern const NiPoint3_14094f3c0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094f3c0* FUN_140927cf0(NiPoint3_14094f3c0* out, const ShapeA14094f3c0* a, const ShapeB14094f3c0* b, const NiPoint3_14094f3c0* direction) throw();
bool FUN_1408cc180(Simplex14094f3c0* simplex, NiPoint3_14094f3c0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094f3c0(const ShapeA14094f3c0* a, const ShapeB14094f3c0* b)
{
    Simplex14094f3c0 simplex;
    simplex.Init();
    NiPoint3_14094f3c0 support;
    simplex.PushBack(*FUN_140927cf0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094f3c0 direction;
    {
        NiPoint3_14094f3c0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927cf0(&support, a, b, &direction));
        NiPoint3_14094f3c0& last = simplex.Back();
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
}   // namespace f4m_14094f3c0

// @f4 0x14094f650
namespace f4m_14094f650 {
// src: modding community (NiPoint3_14094f650)
struct NiPoint3_14094f650 {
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
struct SmallFunctor14094f650 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094f650 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094f650* heap;
        NiPoint3_14094f650 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094f650* allocator) throw();

// BSTSmallArray<NiPoint3_14094f650, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094f650 {
    SmallAllocator14094f650 allocator;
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

    NiPoint3_14094f650* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094f650& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094f650& point)
    {
        SmallFunctor14094f650 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094f650* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094f650;
struct ShapeB14094f650;

extern const NiPoint3_14094f650 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094f650* FUN_140927e70(NiPoint3_14094f650* out, const ShapeA14094f650* a, const ShapeB14094f650* b, const NiPoint3_14094f650* direction) throw();
bool FUN_1408cc180(Simplex14094f650* simplex, NiPoint3_14094f650* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094f650(const ShapeA14094f650* a, const ShapeB14094f650* b)
{
    Simplex14094f650 simplex;
    simplex.Init();
    NiPoint3_14094f650 support;
    simplex.PushBack(*FUN_140927e70(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094f650 direction;
    {
        NiPoint3_14094f650& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927e70(&support, a, b, &direction));
        NiPoint3_14094f650& last = simplex.Back();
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
}   // namespace f4m_14094f650

// @f4 0x14094f8e0
namespace f4m_14094f8e0 {
// src: modding community (NiPoint3_14094f8e0)
struct NiPoint3_14094f8e0 {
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
struct SmallFunctor14094f8e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094f8e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094f8e0* heap;
        NiPoint3_14094f8e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094f8e0* allocator) throw();

// BSTSmallArray<NiPoint3_14094f8e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094f8e0 {
    SmallAllocator14094f8e0 allocator;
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

    NiPoint3_14094f8e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094f8e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094f8e0& point)
    {
        SmallFunctor14094f8e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094f8e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094f8e0;
struct ShapeB14094f8e0;

extern const NiPoint3_14094f8e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094f8e0* FUN_140927ff0(NiPoint3_14094f8e0* out, const ShapeA14094f8e0* a, const ShapeB14094f8e0* b, const NiPoint3_14094f8e0* direction) throw();
bool FUN_1408cc180(Simplex14094f8e0* simplex, NiPoint3_14094f8e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094f8e0(const ShapeA14094f8e0* a, const ShapeB14094f8e0* b)
{
    Simplex14094f8e0 simplex;
    simplex.Init();
    NiPoint3_14094f8e0 support;
    simplex.PushBack(*FUN_140927ff0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094f8e0 direction;
    {
        NiPoint3_14094f8e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140927ff0(&support, a, b, &direction));
        NiPoint3_14094f8e0& last = simplex.Back();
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
}   // namespace f4m_14094f8e0

// @f4 0x14094fb70
namespace f4m_14094fb70 {
// src: modding community (NiPoint3_14094fb70)
struct NiPoint3_14094fb70 {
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
struct SmallFunctor14094fb70 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094fb70 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094fb70* heap;
        NiPoint3_14094fb70 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094fb70* allocator) throw();

// BSTSmallArray<NiPoint3_14094fb70, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094fb70 {
    SmallAllocator14094fb70 allocator;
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

    NiPoint3_14094fb70* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094fb70& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094fb70& point)
    {
        SmallFunctor14094fb70 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094fb70* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094fb70;
struct ShapeB14094fb70;

extern const NiPoint3_14094fb70 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094fb70* FUN_140928170(NiPoint3_14094fb70* out, const ShapeA14094fb70* a, const ShapeB14094fb70* b, const NiPoint3_14094fb70* direction) throw();
bool FUN_1408cc180(Simplex14094fb70* simplex, NiPoint3_14094fb70* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094fb70(const ShapeA14094fb70* a, const ShapeB14094fb70* b)
{
    Simplex14094fb70 simplex;
    simplex.Init();
    NiPoint3_14094fb70 support;
    simplex.PushBack(*FUN_140928170(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094fb70 direction;
    {
        NiPoint3_14094fb70& last = simplex.Back();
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
        simplex.PushBack(*FUN_140928170(&support, a, b, &direction));
        NiPoint3_14094fb70& last = simplex.Back();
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
}   // namespace f4m_14094fb70

// @f4 0x14094fe00
namespace f4m_14094fe00 {
// src: modding community (NiPoint3_14094fe00)
struct NiPoint3_14094fe00 {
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
struct SmallFunctor14094fe00 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094fe00 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094fe00* heap;
        NiPoint3_14094fe00 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094fe00* allocator) throw();

// BSTSmallArray<NiPoint3_14094fe00, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094fe00 {
    SmallAllocator14094fe00 allocator;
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

    NiPoint3_14094fe00* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094fe00& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094fe00& point)
    {
        SmallFunctor14094fe00 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094fe00* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094fe00;
struct ShapeB14094fe00;

extern const NiPoint3_14094fe00 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094fe00* FUN_1409282f0(NiPoint3_14094fe00* out, const ShapeA14094fe00* a, const ShapeB14094fe00* b, const NiPoint3_14094fe00* direction) throw();
bool FUN_1408cc180(Simplex14094fe00* simplex, NiPoint3_14094fe00* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094fe00(const ShapeA14094fe00* a, const ShapeB14094fe00* b)
{
    Simplex14094fe00 simplex;
    simplex.Init();
    NiPoint3_14094fe00 support;
    simplex.PushBack(*FUN_1409282f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094fe00 direction;
    {
        NiPoint3_14094fe00& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409282f0(&support, a, b, &direction));
        NiPoint3_14094fe00& last = simplex.Back();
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
}   // namespace f4m_14094fe00
