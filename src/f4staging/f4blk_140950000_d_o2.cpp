// src/f4staging/f4blk_140950000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14095d5b0
namespace f4m_14095d5b0 {
// src: modding community (NiPoint3_14095d5b0)
struct NiPoint3_14095d5b0 {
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
struct SmallFunctor14095d5b0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095d5b0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095d5b0* heap;
        NiPoint3_14095d5b0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095d5b0* allocator) throw();

// BSTSmallArray<NiPoint3_14095d5b0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095d5b0 {
    SmallAllocator14095d5b0 allocator;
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

    NiPoint3_14095d5b0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095d5b0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095d5b0& point)
    {
        SmallFunctor14095d5b0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095d5b0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095d5b0;
struct ShapeB14095d5b0;

extern const NiPoint3_14095d5b0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095d5b0* FUN_140930670(NiPoint3_14095d5b0* out, const ShapeA14095d5b0* a, const ShapeB14095d5b0* b, const NiPoint3_14095d5b0* direction) throw();
bool FUN_1408cc180(Simplex14095d5b0* simplex, NiPoint3_14095d5b0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095d5b0(const ShapeA14095d5b0* a, const ShapeB14095d5b0* b)
{
    Simplex14095d5b0 simplex;
    simplex.Init();
    NiPoint3_14095d5b0 support;
    simplex.PushBack(*FUN_140930670(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095d5b0 direction;
    {
        NiPoint3_14095d5b0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930670(&support, a, b, &direction));
        NiPoint3_14095d5b0& last = simplex.Back();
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
}   // namespace f4m_14095d5b0

// @f4 0x14095d840
namespace f4m_14095d840 {
// src: modding community (NiPoint3_14095d840)
struct NiPoint3_14095d840 {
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
struct SmallFunctor14095d840 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095d840 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095d840* heap;
        NiPoint3_14095d840 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095d840* allocator) throw();

// BSTSmallArray<NiPoint3_14095d840, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095d840 {
    SmallAllocator14095d840 allocator;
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

    NiPoint3_14095d840* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095d840& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095d840& point)
    {
        SmallFunctor14095d840 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095d840* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095d840;
struct ShapeB14095d840;

extern const NiPoint3_14095d840 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095d840* FUN_140930820(NiPoint3_14095d840* out, const ShapeA14095d840* a, const ShapeB14095d840* b, const NiPoint3_14095d840* direction) throw();
bool FUN_1408cc180(Simplex14095d840* simplex, NiPoint3_14095d840* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095d840(const ShapeA14095d840* a, const ShapeB14095d840* b)
{
    Simplex14095d840 simplex;
    simplex.Init();
    NiPoint3_14095d840 support;
    simplex.PushBack(*FUN_140930820(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095d840 direction;
    {
        NiPoint3_14095d840& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930820(&support, a, b, &direction));
        NiPoint3_14095d840& last = simplex.Back();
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
}   // namespace f4m_14095d840

// @f4 0x14095dad0
namespace f4m_14095dad0 {
// src: modding community (NiPoint3_14095dad0)
struct NiPoint3_14095dad0 {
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
struct SmallFunctor14095dad0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095dad0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095dad0* heap;
        NiPoint3_14095dad0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095dad0* allocator) throw();

// BSTSmallArray<NiPoint3_14095dad0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095dad0 {
    SmallAllocator14095dad0 allocator;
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

    NiPoint3_14095dad0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095dad0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095dad0& point)
    {
        SmallFunctor14095dad0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095dad0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095dad0;
struct ShapeB14095dad0;

extern const NiPoint3_14095dad0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095dad0* FUN_140930a60(NiPoint3_14095dad0* out, const ShapeA14095dad0* a, const ShapeB14095dad0* b, const NiPoint3_14095dad0* direction) throw();
bool FUN_1408cc180(Simplex14095dad0* simplex, NiPoint3_14095dad0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095dad0(const ShapeA14095dad0* a, const ShapeB14095dad0* b)
{
    Simplex14095dad0 simplex;
    simplex.Init();
    NiPoint3_14095dad0 support;
    simplex.PushBack(*FUN_140930a60(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095dad0 direction;
    {
        NiPoint3_14095dad0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930a60(&support, a, b, &direction));
        NiPoint3_14095dad0& last = simplex.Back();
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
}   // namespace f4m_14095dad0

// @f4 0x14095dd60
namespace f4m_14095dd60 {
// src: modding community (NiPoint3_14095dd60)
struct NiPoint3_14095dd60 {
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
struct SmallFunctor14095dd60 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095dd60 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095dd60* heap;
        NiPoint3_14095dd60 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095dd60* allocator) throw();

// BSTSmallArray<NiPoint3_14095dd60, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095dd60 {
    SmallAllocator14095dd60 allocator;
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

    NiPoint3_14095dd60* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095dd60& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095dd60& point)
    {
        SmallFunctor14095dd60 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095dd60* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095dd60;
struct ShapeB14095dd60;

extern const NiPoint3_14095dd60 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095dd60* FUN_140930c70(NiPoint3_14095dd60* out, const ShapeA14095dd60* a, const ShapeB14095dd60* b, const NiPoint3_14095dd60* direction) throw();
bool FUN_1408cc180(Simplex14095dd60* simplex, NiPoint3_14095dd60* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095dd60(const ShapeA14095dd60* a, const ShapeB14095dd60* b)
{
    Simplex14095dd60 simplex;
    simplex.Init();
    NiPoint3_14095dd60 support;
    simplex.PushBack(*FUN_140930c70(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095dd60 direction;
    {
        NiPoint3_14095dd60& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930c70(&support, a, b, &direction));
        NiPoint3_14095dd60& last = simplex.Back();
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
}   // namespace f4m_14095dd60

// @f4 0x14095dff0
namespace f4m_14095dff0 {
// src: modding community (NiPoint3_14095dff0)
struct NiPoint3_14095dff0 {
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
struct SmallFunctor14095dff0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14095dff0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14095dff0* heap;
        NiPoint3_14095dff0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14095dff0* allocator) throw();

// BSTSmallArray<NiPoint3_14095dff0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14095dff0 {
    SmallAllocator14095dff0 allocator;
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

    NiPoint3_14095dff0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14095dff0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14095dff0& point)
    {
        SmallFunctor14095dff0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14095dff0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14095dff0;
struct ShapeB14095dff0;

extern const NiPoint3_14095dff0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14095dff0* FUN_140930e60(NiPoint3_14095dff0* out, const ShapeA14095dff0* a, const ShapeB14095dff0* b, const NiPoint3_14095dff0* direction) throw();
bool FUN_1408cc180(Simplex14095dff0* simplex, NiPoint3_14095dff0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14095dff0(const ShapeA14095dff0* a, const ShapeB14095dff0* b)
{
    Simplex14095dff0 simplex;
    simplex.Init();
    NiPoint3_14095dff0 support;
    simplex.PushBack(*FUN_140930e60(&support, a, b, &DAT_1438487a0));
    NiPoint3_14095dff0 direction;
    {
        NiPoint3_14095dff0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140930e60(&support, a, b, &direction));
        NiPoint3_14095dff0& last = simplex.Back();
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
}   // namespace f4m_14095dff0
