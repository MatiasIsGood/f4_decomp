// src/f4staging/f4blk_140940000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140943080
namespace f4m_140943080 {
// src: modding community (NiPoint3_140943080)
struct NiPoint3_140943080 {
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
struct SmallFunctor140943080 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140943080 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140943080* heap;
        NiPoint3_140943080 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140943080* allocator) throw();

// BSTSmallArray<NiPoint3_140943080, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140943080 {
    SmallAllocator140943080 allocator;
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

    NiPoint3_140943080* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140943080& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140943080& point)
    {
        SmallFunctor140943080 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140943080* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140943080;
struct ShapeB140943080;

extern const NiPoint3_140943080 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140943080* FUN_14091ee10(NiPoint3_140943080* out, const ShapeA140943080* a, const ShapeB140943080* b, const NiPoint3_140943080* direction) throw();
bool FUN_1408cc180(Simplex140943080* simplex, NiPoint3_140943080* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140943080(const ShapeA140943080* a, const ShapeB140943080* b)
{
    Simplex140943080 simplex;
    simplex.Init();
    NiPoint3_140943080 support;
    simplex.PushBack(*FUN_14091ee10(&support, a, b, &DAT_1438487a0));
    NiPoint3_140943080 direction;
    {
        NiPoint3_140943080& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091ee10(&support, a, b, &direction));
        NiPoint3_140943080& last = simplex.Back();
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
}   // namespace f4m_140943080

// @f4 0x140943310
namespace f4m_140943310 {
// src: modding community (NiPoint3_140943310)
struct NiPoint3_140943310 {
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
struct SmallFunctor140943310 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140943310 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140943310* heap;
        NiPoint3_140943310 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140943310* allocator) throw();

// BSTSmallArray<NiPoint3_140943310, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140943310 {
    SmallAllocator140943310 allocator;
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

    NiPoint3_140943310* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140943310& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140943310& point)
    {
        SmallFunctor140943310 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140943310* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140943310;
struct ShapeB140943310;

extern const NiPoint3_140943310 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140943310* FUN_14091ef40(NiPoint3_140943310* out, const ShapeA140943310* a, const ShapeB140943310* b, const NiPoint3_140943310* direction) throw();
bool FUN_1408cc180(Simplex140943310* simplex, NiPoint3_140943310* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140943310(const ShapeA140943310* a, const ShapeB140943310* b)
{
    Simplex140943310 simplex;
    simplex.Init();
    NiPoint3_140943310 support;
    simplex.PushBack(*FUN_14091ef40(&support, a, b, &DAT_1438487a0));
    NiPoint3_140943310 direction;
    {
        NiPoint3_140943310& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091ef40(&support, a, b, &direction));
        NiPoint3_140943310& last = simplex.Back();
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
}   // namespace f4m_140943310

// @f4 0x1409435a0
namespace f4m_1409435a0 {
// src: modding community (NiPoint3_1409435a0)
struct NiPoint3_1409435a0 {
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
struct SmallFunctor1409435a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409435a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409435a0* heap;
        NiPoint3_1409435a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409435a0* allocator) throw();

// BSTSmallArray<NiPoint3_1409435a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409435a0 {
    SmallAllocator1409435a0 allocator;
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

    NiPoint3_1409435a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409435a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409435a0& point)
    {
        SmallFunctor1409435a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409435a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409435a0;
struct ShapeB1409435a0;

extern const NiPoint3_1409435a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409435a0* FUN_14091f070(NiPoint3_1409435a0* out, const ShapeA1409435a0* a, const ShapeB1409435a0* b, const NiPoint3_1409435a0* direction) throw();
bool FUN_1408cc180(Simplex1409435a0* simplex, NiPoint3_1409435a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409435a0(const ShapeA1409435a0* a, const ShapeB1409435a0* b)
{
    Simplex1409435a0 simplex;
    simplex.Init();
    NiPoint3_1409435a0 support;
    simplex.PushBack(*FUN_14091f070(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409435a0 direction;
    {
        NiPoint3_1409435a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091f070(&support, a, b, &direction));
        NiPoint3_1409435a0& last = simplex.Back();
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
}   // namespace f4m_1409435a0

// @f4 0x140943c90
namespace f4m_140943c90 {
// src: modding community (NiPoint3_140943c90)
struct NiPoint3_140943c90 {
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
struct SmallFunctor140943c90 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140943c90 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140943c90* heap;
        NiPoint3_140943c90 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140943c90* allocator) throw();

// BSTSmallArray<NiPoint3_140943c90, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140943c90 {
    SmallAllocator140943c90 allocator;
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

    NiPoint3_140943c90* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140943c90& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140943c90& point)
    {
        SmallFunctor140943c90 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140943c90* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140943c90;
struct ShapeB140943c90;

extern const NiPoint3_140943c90 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140943c90* FUN_14091f260(NiPoint3_140943c90* out, const ShapeA140943c90* a, const ShapeB140943c90* b, const NiPoint3_140943c90* direction) throw();
bool FUN_1408cc180(Simplex140943c90* simplex, NiPoint3_140943c90* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140943c90(const ShapeA140943c90* a, const ShapeB140943c90* b)
{
    Simplex140943c90 simplex;
    simplex.Init();
    NiPoint3_140943c90 support;
    simplex.PushBack(*FUN_14091f260(&support, a, b, &DAT_1438487a0));
    NiPoint3_140943c90 direction;
    {
        NiPoint3_140943c90& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091f260(&support, a, b, &direction));
        NiPoint3_140943c90& last = simplex.Back();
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
}   // namespace f4m_140943c90

// @f4 0x140943f20
namespace f4m_140943f20 {
// src: modding community (NiPoint3_140943f20)
struct NiPoint3_140943f20 {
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
struct SmallFunctor140943f20 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140943f20 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140943f20* heap;
        NiPoint3_140943f20 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140943f20* allocator) throw();

// BSTSmallArray<NiPoint3_140943f20, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140943f20 {
    SmallAllocator140943f20 allocator;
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

    NiPoint3_140943f20* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140943f20& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140943f20& point)
    {
        SmallFunctor140943f20 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140943f20* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140943f20;
struct ShapeB140943f20;

extern const NiPoint3_140943f20 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140943f20* FUN_14091f4d0(NiPoint3_140943f20* out, const ShapeA140943f20* a, const ShapeB140943f20* b, const NiPoint3_140943f20* direction) throw();
bool FUN_1408cc180(Simplex140943f20* simplex, NiPoint3_140943f20* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140943f20(const ShapeA140943f20* a, const ShapeB140943f20* b)
{
    Simplex140943f20 simplex;
    simplex.Init();
    NiPoint3_140943f20 support;
    simplex.PushBack(*FUN_14091f4d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140943f20 direction;
    {
        NiPoint3_140943f20& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091f4d0(&support, a, b, &direction));
        NiPoint3_140943f20& last = simplex.Back();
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
}   // namespace f4m_140943f20
