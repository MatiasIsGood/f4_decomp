// src/f4staging/f4blk_140940000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409411c0
namespace f4m_1409411c0 {
// src: modding community (NiPoint3_1409411c0)
struct NiPoint3_1409411c0 {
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
struct SmallFunctor1409411c0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409411c0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409411c0* heap;
        NiPoint3_1409411c0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409411c0* allocator) throw();

// BSTSmallArray<NiPoint3_1409411c0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409411c0 {
    SmallAllocator1409411c0 allocator;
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

    NiPoint3_1409411c0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409411c0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409411c0& point)
    {
        SmallFunctor1409411c0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409411c0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409411c0;
struct ShapeB1409411c0;

extern const NiPoint3_1409411c0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409411c0* FUN_14091d9a0(NiPoint3_1409411c0* out, const ShapeA1409411c0* a, const ShapeB1409411c0* b, const NiPoint3_1409411c0* direction) throw();
bool FUN_1408cc180(Simplex1409411c0* simplex, NiPoint3_1409411c0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409411c0(const ShapeA1409411c0* a, const ShapeB1409411c0* b)
{
    Simplex1409411c0 simplex;
    simplex.Init();
    NiPoint3_1409411c0 support;
    simplex.PushBack(*FUN_14091d9a0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409411c0 direction;
    {
        NiPoint3_1409411c0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091d9a0(&support, a, b, &direction));
        NiPoint3_1409411c0& last = simplex.Back();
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
}   // namespace f4m_1409411c0

// @f4 0x140941450
namespace f4m_140941450 {
// src: modding community (NiPoint3_140941450)
struct NiPoint3_140941450 {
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
struct SmallFunctor140941450 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140941450 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140941450* heap;
        NiPoint3_140941450 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140941450* allocator) throw();

// BSTSmallArray<NiPoint3_140941450, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140941450 {
    SmallAllocator140941450 allocator;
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

    NiPoint3_140941450* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140941450& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140941450& point)
    {
        SmallFunctor140941450 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140941450* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140941450;
struct ShapeB140941450;

extern const NiPoint3_140941450 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140941450* FUN_14091db90(NiPoint3_140941450* out, const ShapeA140941450* a, const ShapeB140941450* b, const NiPoint3_140941450* direction) throw();
bool FUN_1408cc180(Simplex140941450* simplex, NiPoint3_140941450* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140941450(const ShapeA140941450* a, const ShapeB140941450* b)
{
    Simplex140941450 simplex;
    simplex.Init();
    NiPoint3_140941450 support;
    simplex.PushBack(*FUN_14091db90(&support, a, b, &DAT_1438487a0));
    NiPoint3_140941450 direction;
    {
        NiPoint3_140941450& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091db90(&support, a, b, &direction));
        NiPoint3_140941450& last = simplex.Back();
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
}   // namespace f4m_140941450

// @f4 0x1409416e0
namespace f4m_1409416e0 {
// src: modding community (NiPoint3_1409416e0)
struct NiPoint3_1409416e0 {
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
struct SmallFunctor1409416e0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409416e0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409416e0* heap;
        NiPoint3_1409416e0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409416e0* allocator) throw();

// BSTSmallArray<NiPoint3_1409416e0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409416e0 {
    SmallAllocator1409416e0 allocator;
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

    NiPoint3_1409416e0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409416e0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409416e0& point)
    {
        SmallFunctor1409416e0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409416e0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409416e0;
struct ShapeB1409416e0;

extern const NiPoint3_1409416e0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409416e0* FUN_14091dd80(NiPoint3_1409416e0* out, const ShapeA1409416e0* a, const ShapeB1409416e0* b, const NiPoint3_1409416e0* direction) throw();
bool FUN_1408cc180(Simplex1409416e0* simplex, NiPoint3_1409416e0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409416e0(const ShapeA1409416e0* a, const ShapeB1409416e0* b)
{
    Simplex1409416e0 simplex;
    simplex.Init();
    NiPoint3_1409416e0 support;
    simplex.PushBack(*FUN_14091dd80(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409416e0 direction;
    {
        NiPoint3_1409416e0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091dd80(&support, a, b, &direction));
        NiPoint3_1409416e0& last = simplex.Back();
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
}   // namespace f4m_1409416e0

// @f4 0x140941970
namespace f4m_140941970 {
// src: modding community (NiPoint3_140941970)
struct NiPoint3_140941970 {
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
struct SmallFunctor140941970 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140941970 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140941970* heap;
        NiPoint3_140941970 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140941970* allocator) throw();

// BSTSmallArray<NiPoint3_140941970, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140941970 {
    SmallAllocator140941970 allocator;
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

    NiPoint3_140941970* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140941970& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140941970& point)
    {
        SmallFunctor140941970 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140941970* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140941970;
struct ShapeB140941970;

extern const NiPoint3_140941970 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140941970* FUN_14091df50(NiPoint3_140941970* out, const ShapeA140941970* a, const ShapeB140941970* b, const NiPoint3_140941970* direction) throw();
bool FUN_1408cc180(Simplex140941970* simplex, NiPoint3_140941970* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140941970(const ShapeA140941970* a, const ShapeB140941970* b)
{
    Simplex140941970 simplex;
    simplex.Init();
    NiPoint3_140941970 support;
    simplex.PushBack(*FUN_14091df50(&support, a, b, &DAT_1438487a0));
    NiPoint3_140941970 direction;
    {
        NiPoint3_140941970& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091df50(&support, a, b, &direction));
        NiPoint3_140941970& last = simplex.Back();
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
}   // namespace f4m_140941970

// @f4 0x140941c00
namespace f4m_140941c00 {
// src: modding community (NiPoint3_140941c00)
struct NiPoint3_140941c00 {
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
struct SmallFunctor140941c00 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140941c00 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140941c00* heap;
        NiPoint3_140941c00 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140941c00* allocator) throw();

// BSTSmallArray<NiPoint3_140941c00, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140941c00 {
    SmallAllocator140941c00 allocator;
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

    NiPoint3_140941c00* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140941c00& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140941c00& point)
    {
        SmallFunctor140941c00 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140941c00* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140941c00;
struct ShapeB140941c00;

extern const NiPoint3_140941c00 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140941c00* FUN_14091e180(NiPoint3_140941c00* out, const ShapeA140941c00* a, const ShapeB140941c00* b, const NiPoint3_140941c00* direction) throw();
bool FUN_1408cc180(Simplex140941c00* simplex, NiPoint3_140941c00* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140941c00(const ShapeA140941c00* a, const ShapeB140941c00* b)
{
    Simplex140941c00 simplex;
    simplex.Init();
    NiPoint3_140941c00 support;
    simplex.PushBack(*FUN_14091e180(&support, a, b, &DAT_1438487a0));
    NiPoint3_140941c00 direction;
    {
        NiPoint3_140941c00& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091e180(&support, a, b, &direction));
        NiPoint3_140941c00& last = simplex.Back();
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
}   // namespace f4m_140941c00

// @f4 0x140941e90
namespace f4m_140941e90 {
// src: modding community (NiPoint3_140941e90)
struct NiPoint3_140941e90 {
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
struct SmallFunctor140941e90 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140941e90 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140941e90* heap;
        NiPoint3_140941e90 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140941e90* allocator) throw();

// BSTSmallArray<NiPoint3_140941e90, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140941e90 {
    SmallAllocator140941e90 allocator;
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

    NiPoint3_140941e90* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140941e90& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140941e90& point)
    {
        SmallFunctor140941e90 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140941e90* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140941e90;
struct ShapeB140941e90;

extern const NiPoint3_140941e90 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140941e90* FUN_14091e370(NiPoint3_140941e90* out, const ShapeA140941e90* a, const ShapeB140941e90* b, const NiPoint3_140941e90* direction) throw();
bool FUN_1408cc180(Simplex140941e90* simplex, NiPoint3_140941e90* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140941e90(const ShapeA140941e90* a, const ShapeB140941e90* b)
{
    Simplex140941e90 simplex;
    simplex.Init();
    NiPoint3_140941e90 support;
    simplex.PushBack(*FUN_14091e370(&support, a, b, &DAT_1438487a0));
    NiPoint3_140941e90 direction;
    {
        NiPoint3_140941e90& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091e370(&support, a, b, &direction));
        NiPoint3_140941e90& last = simplex.Back();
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
}   // namespace f4m_140941e90
