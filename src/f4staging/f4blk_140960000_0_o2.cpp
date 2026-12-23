// src/f4staging/f4blk_140960000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140960140
namespace f4m_140960140 {
// src: modding community (NiPoint3_140960140)
struct NiPoint3_140960140 {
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
struct SmallFunctor140960140 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140960140 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140960140* heap;
        NiPoint3_140960140 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140960140* allocator) throw();

// BSTSmallArray<NiPoint3_140960140, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140960140 {
    SmallAllocator140960140 allocator;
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

    NiPoint3_140960140* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140960140& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140960140& point)
    {
        SmallFunctor140960140 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140960140* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140960140;
struct ShapeB140960140;

extern const NiPoint3_140960140 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140960140* FUN_140932380(NiPoint3_140960140* out, const ShapeA140960140* a, const ShapeB140960140* b, const NiPoint3_140960140* direction) throw();
bool FUN_1408cc180(Simplex140960140* simplex, NiPoint3_140960140* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140960140(const ShapeA140960140* a, const ShapeB140960140* b)
{
    Simplex140960140 simplex;
    simplex.Init();
    NiPoint3_140960140 support;
    simplex.PushBack(*FUN_140932380(&support, a, b, &DAT_1438487a0));
    NiPoint3_140960140 direction;
    {
        NiPoint3_140960140& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932380(&support, a, b, &direction));
        NiPoint3_140960140& last = simplex.Back();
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
}   // namespace f4m_140960140

// @f4 0x140960840
namespace f4m_140960840 {
// src: modding community (NiPoint3_140960840)
struct NiPoint3_140960840 {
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
struct SmallFunctor140960840 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140960840 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140960840* heap;
        NiPoint3_140960840 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140960840* allocator) throw();

// BSTSmallArray<NiPoint3_140960840, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140960840 {
    SmallAllocator140960840 allocator;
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

    NiPoint3_140960840* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140960840& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140960840& point)
    {
        SmallFunctor140960840 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140960840* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140960840;
struct ShapeB140960840;

extern const NiPoint3_140960840 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140960840* FUN_140932600(NiPoint3_140960840* out, const ShapeA140960840* a, const ShapeB140960840* b, const NiPoint3_140960840* direction) throw();
bool FUN_1408cc180(Simplex140960840* simplex, NiPoint3_140960840* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140960840(const ShapeA140960840* a, const ShapeB140960840* b)
{
    Simplex140960840 simplex;
    simplex.Init();
    NiPoint3_140960840 support;
    simplex.PushBack(*FUN_140932600(&support, a, b, &DAT_1438487a0));
    NiPoint3_140960840 direction;
    {
        NiPoint3_140960840& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932600(&support, a, b, &direction));
        NiPoint3_140960840& last = simplex.Back();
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
}   // namespace f4m_140960840

// @f4 0x140960ad0
namespace f4m_140960ad0 {
// src: modding community (NiPoint3_140960ad0)
struct NiPoint3_140960ad0 {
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
struct SmallFunctor140960ad0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140960ad0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140960ad0* heap;
        NiPoint3_140960ad0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140960ad0* allocator) throw();

// BSTSmallArray<NiPoint3_140960ad0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140960ad0 {
    SmallAllocator140960ad0 allocator;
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

    NiPoint3_140960ad0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140960ad0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140960ad0& point)
    {
        SmallFunctor140960ad0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140960ad0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140960ad0;
struct ShapeB140960ad0;

extern const NiPoint3_140960ad0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140960ad0* FUN_1409327b0(NiPoint3_140960ad0* out, const ShapeA140960ad0* a, const ShapeB140960ad0* b, const NiPoint3_140960ad0* direction) throw();
bool FUN_1408cc180(Simplex140960ad0* simplex, NiPoint3_140960ad0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140960ad0(const ShapeA140960ad0* a, const ShapeB140960ad0* b)
{
    Simplex140960ad0 simplex;
    simplex.Init();
    NiPoint3_140960ad0 support;
    simplex.PushBack(*FUN_1409327b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140960ad0 direction;
    {
        NiPoint3_140960ad0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409327b0(&support, a, b, &direction));
        NiPoint3_140960ad0& last = simplex.Back();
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
}   // namespace f4m_140960ad0

// @f4 0x140960d60
namespace f4m_140960d60 {
// src: modding community (NiPoint3_140960d60)
struct NiPoint3_140960d60 {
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
struct SmallFunctor140960d60 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140960d60 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140960d60* heap;
        NiPoint3_140960d60 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140960d60* allocator) throw();

// BSTSmallArray<NiPoint3_140960d60, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140960d60 {
    SmallAllocator140960d60 allocator;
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

    NiPoint3_140960d60* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140960d60& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140960d60& point)
    {
        SmallFunctor140960d60 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140960d60* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140960d60;
struct ShapeB140960d60;

extern const NiPoint3_140960d60 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140960d60* FUN_1409329f0(NiPoint3_140960d60* out, const ShapeA140960d60* a, const ShapeB140960d60* b, const NiPoint3_140960d60* direction) throw();
bool FUN_1408cc180(Simplex140960d60* simplex, NiPoint3_140960d60* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140960d60(const ShapeA140960d60* a, const ShapeB140960d60* b)
{
    Simplex140960d60 simplex;
    simplex.Init();
    NiPoint3_140960d60 support;
    simplex.PushBack(*FUN_1409329f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140960d60 direction;
    {
        NiPoint3_140960d60& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409329f0(&support, a, b, &direction));
        NiPoint3_140960d60& last = simplex.Back();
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
}   // namespace f4m_140960d60

// @f4 0x140960ff0
namespace f4m_140960ff0 {
// src: modding community (NiPoint3_140960ff0)
struct NiPoint3_140960ff0 {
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
struct SmallFunctor140960ff0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140960ff0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140960ff0* heap;
        NiPoint3_140960ff0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140960ff0* allocator) throw();

// BSTSmallArray<NiPoint3_140960ff0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140960ff0 {
    SmallAllocator140960ff0 allocator;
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

    NiPoint3_140960ff0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140960ff0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140960ff0& point)
    {
        SmallFunctor140960ff0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140960ff0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140960ff0;
struct ShapeB140960ff0;

extern const NiPoint3_140960ff0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140960ff0* FUN_140932c00(NiPoint3_140960ff0* out, const ShapeA140960ff0* a, const ShapeB140960ff0* b, const NiPoint3_140960ff0* direction) throw();
bool FUN_1408cc180(Simplex140960ff0* simplex, NiPoint3_140960ff0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140960ff0(const ShapeA140960ff0* a, const ShapeB140960ff0* b)
{
    Simplex140960ff0 simplex;
    simplex.Init();
    NiPoint3_140960ff0 support;
    simplex.PushBack(*FUN_140932c00(&support, a, b, &DAT_1438487a0));
    NiPoint3_140960ff0 direction;
    {
        NiPoint3_140960ff0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140932c00(&support, a, b, &direction));
        NiPoint3_140960ff0& last = simplex.Back();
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
}   // namespace f4m_140960ff0
