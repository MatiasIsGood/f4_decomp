// src/f4staging/f4blk_140940000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14094b240
namespace f4m_14094b240 {
// src: modding community (NiPoint3_14094b240)
struct NiPoint3_14094b240 {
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
struct SmallFunctor14094b240 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094b240 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094b240* heap;
        NiPoint3_14094b240 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094b240* allocator) throw();

// BSTSmallArray<NiPoint3_14094b240, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094b240 {
    SmallAllocator14094b240 allocator;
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

    NiPoint3_14094b240* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094b240& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094b240& point)
    {
        SmallFunctor14094b240 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094b240* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094b240;
struct ShapeB14094b240;

extern const NiPoint3_14094b240 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094b240* FUN_140924cd0(NiPoint3_14094b240* out, const ShapeA14094b240* a, const ShapeB14094b240* b, const NiPoint3_14094b240* direction) throw();
bool FUN_1408cc180(Simplex14094b240* simplex, NiPoint3_14094b240* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094b240(const ShapeA14094b240* a, const ShapeB14094b240* b)
{
    Simplex14094b240 simplex;
    simplex.Init();
    NiPoint3_14094b240 support;
    simplex.PushBack(*FUN_140924cd0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094b240 direction;
    {
        NiPoint3_14094b240& last = simplex.Back();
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
        simplex.PushBack(*FUN_140924cd0(&support, a, b, &direction));
        NiPoint3_14094b240& last = simplex.Back();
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
}   // namespace f4m_14094b240

// @f4 0x14094b4d0
namespace f4m_14094b4d0 {
// src: modding community (NiPoint3_14094b4d0)
struct NiPoint3_14094b4d0 {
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
struct SmallFunctor14094b4d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094b4d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094b4d0* heap;
        NiPoint3_14094b4d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094b4d0* allocator) throw();

// BSTSmallArray<NiPoint3_14094b4d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094b4d0 {
    SmallAllocator14094b4d0 allocator;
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

    NiPoint3_14094b4d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094b4d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094b4d0& point)
    {
        SmallFunctor14094b4d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094b4d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094b4d0;
struct ShapeB14094b4d0;

extern const NiPoint3_14094b4d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094b4d0* FUN_140924f00(NiPoint3_14094b4d0* out, const ShapeA14094b4d0* a, const ShapeB14094b4d0* b, const NiPoint3_14094b4d0* direction) throw();
bool FUN_1408cc180(Simplex14094b4d0* simplex, NiPoint3_14094b4d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094b4d0(const ShapeA14094b4d0* a, const ShapeB14094b4d0* b)
{
    Simplex14094b4d0 simplex;
    simplex.Init();
    NiPoint3_14094b4d0 support;
    simplex.PushBack(*FUN_140924f00(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094b4d0 direction;
    {
        NiPoint3_14094b4d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140924f00(&support, a, b, &direction));
        NiPoint3_14094b4d0& last = simplex.Back();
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
}   // namespace f4m_14094b4d0

// @f4 0x14094b760
namespace f4m_14094b760 {
// src: modding community (NiPoint3_14094b760)
struct NiPoint3_14094b760 {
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
struct SmallFunctor14094b760 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094b760 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094b760* heap;
        NiPoint3_14094b760 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094b760* allocator) throw();

// BSTSmallArray<NiPoint3_14094b760, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094b760 {
    SmallAllocator14094b760 allocator;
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

    NiPoint3_14094b760* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094b760& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094b760& point)
    {
        SmallFunctor14094b760 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094b760* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094b760;
struct ShapeB14094b760;

extern const NiPoint3_14094b760 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094b760* FUN_1409250f0(NiPoint3_14094b760* out, const ShapeA14094b760* a, const ShapeB14094b760* b, const NiPoint3_14094b760* direction) throw();
bool FUN_1408cc180(Simplex14094b760* simplex, NiPoint3_14094b760* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094b760(const ShapeA14094b760* a, const ShapeB14094b760* b)
{
    Simplex14094b760 simplex;
    simplex.Init();
    NiPoint3_14094b760 support;
    simplex.PushBack(*FUN_1409250f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094b760 direction;
    {
        NiPoint3_14094b760& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409250f0(&support, a, b, &direction));
        NiPoint3_14094b760& last = simplex.Back();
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
}   // namespace f4m_14094b760

// @f4 0x14094b9f0
namespace f4m_14094b9f0 {
// src: modding community (NiPoint3_14094b9f0)
struct NiPoint3_14094b9f0 {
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
struct SmallFunctor14094b9f0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094b9f0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094b9f0* heap;
        NiPoint3_14094b9f0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094b9f0* allocator) throw();

// BSTSmallArray<NiPoint3_14094b9f0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094b9f0 {
    SmallAllocator14094b9f0 allocator;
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

    NiPoint3_14094b9f0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094b9f0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094b9f0& point)
    {
        SmallFunctor14094b9f0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094b9f0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094b9f0;
struct ShapeB14094b9f0;

extern const NiPoint3_14094b9f0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094b9f0* FUN_1409252e0(NiPoint3_14094b9f0* out, const ShapeA14094b9f0* a, const ShapeB14094b9f0* b, const NiPoint3_14094b9f0* direction) throw();
bool FUN_1408cc180(Simplex14094b9f0* simplex, NiPoint3_14094b9f0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094b9f0(const ShapeA14094b9f0* a, const ShapeB14094b9f0* b)
{
    Simplex14094b9f0 simplex;
    simplex.Init();
    NiPoint3_14094b9f0 support;
    simplex.PushBack(*FUN_1409252e0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094b9f0 direction;
    {
        NiPoint3_14094b9f0& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409252e0(&support, a, b, &direction));
        NiPoint3_14094b9f0& last = simplex.Back();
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
}   // namespace f4m_14094b9f0

// @f4 0x14094bc80
namespace f4m_14094bc80 {
// src: modding community (NiPoint3_14094bc80)
struct NiPoint3_14094bc80 {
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
struct SmallFunctor14094bc80 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094bc80 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094bc80* heap;
        NiPoint3_14094bc80 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094bc80* allocator) throw();

// BSTSmallArray<NiPoint3_14094bc80, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094bc80 {
    SmallAllocator14094bc80 allocator;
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

    NiPoint3_14094bc80* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094bc80& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094bc80& point)
    {
        SmallFunctor14094bc80 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094bc80* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094bc80;
struct ShapeB14094bc80;

extern const NiPoint3_14094bc80 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094bc80* FUN_1409254d0(NiPoint3_14094bc80* out, const ShapeA14094bc80* a, const ShapeB14094bc80* b, const NiPoint3_14094bc80* direction) throw();
bool FUN_1408cc180(Simplex14094bc80* simplex, NiPoint3_14094bc80* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094bc80(const ShapeA14094bc80* a, const ShapeB14094bc80* b)
{
    Simplex14094bc80 simplex;
    simplex.Init();
    NiPoint3_14094bc80 support;
    simplex.PushBack(*FUN_1409254d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094bc80 direction;
    {
        NiPoint3_14094bc80& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409254d0(&support, a, b, &direction));
        NiPoint3_14094bc80& last = simplex.Back();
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
}   // namespace f4m_14094bc80

// @f4 0x14094bf10
namespace f4m_14094bf10 {
// src: modding community (NiPoint3_14094bf10)
struct NiPoint3_14094bf10 {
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
struct SmallFunctor14094bf10 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094bf10 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094bf10* heap;
        NiPoint3_14094bf10 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094bf10* allocator) throw();

// BSTSmallArray<NiPoint3_14094bf10, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094bf10 {
    SmallAllocator14094bf10 allocator;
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

    NiPoint3_14094bf10* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094bf10& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094bf10& point)
    {
        SmallFunctor14094bf10 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094bf10* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094bf10;
struct ShapeB14094bf10;

extern const NiPoint3_14094bf10 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094bf10* FUN_1409256c0(NiPoint3_14094bf10* out, const ShapeA14094bf10* a, const ShapeB14094bf10* b, const NiPoint3_14094bf10* direction) throw();
bool FUN_1408cc180(Simplex14094bf10* simplex, NiPoint3_14094bf10* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094bf10(const ShapeA14094bf10* a, const ShapeB14094bf10* b)
{
    Simplex14094bf10 simplex;
    simplex.Init();
    NiPoint3_14094bf10 support;
    simplex.PushBack(*FUN_1409256c0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094bf10 direction;
    {
        NiPoint3_14094bf10& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409256c0(&support, a, b, &direction));
        NiPoint3_14094bf10& last = simplex.Back();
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
}   // namespace f4m_14094bf10
