// src/f4staging/f4blk_140940000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14094d270
namespace f4m_14094d270 {
// src: modding community (NiPoint3_14094d270)
struct NiPoint3_14094d270 {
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
struct SmallFunctor14094d270 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094d270 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094d270* heap;
        NiPoint3_14094d270 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094d270* allocator) throw();

// BSTSmallArray<NiPoint3_14094d270, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094d270 {
    SmallAllocator14094d270 allocator;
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

    NiPoint3_14094d270* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094d270& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094d270& point)
    {
        SmallFunctor14094d270 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094d270* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094d270;
struct ShapeB14094d270;

extern const NiPoint3_14094d270 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094d270* FUN_140926120(NiPoint3_14094d270* out, const ShapeA14094d270* a, const ShapeB14094d270* b, const NiPoint3_14094d270* direction) throw();
bool FUN_1408cc180(Simplex14094d270* simplex, NiPoint3_14094d270* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094d270(const ShapeA14094d270* a, const ShapeB14094d270* b)
{
    Simplex14094d270 simplex;
    simplex.Init();
    NiPoint3_14094d270 support;
    simplex.PushBack(*FUN_140926120(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094d270 direction;
    {
        NiPoint3_14094d270& last = simplex.Back();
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
        simplex.PushBack(*FUN_140926120(&support, a, b, &direction));
        NiPoint3_14094d270& last = simplex.Back();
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
}   // namespace f4m_14094d270

// @f4 0x14094d500
namespace f4m_14094d500 {
// src: modding community (NiPoint3_14094d500)
struct NiPoint3_14094d500 {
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
struct SmallFunctor14094d500 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094d500 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094d500* heap;
        NiPoint3_14094d500 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094d500* allocator) throw();

// BSTSmallArray<NiPoint3_14094d500, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094d500 {
    SmallAllocator14094d500 allocator;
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

    NiPoint3_14094d500* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094d500& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094d500& point)
    {
        SmallFunctor14094d500 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094d500* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094d500;
struct ShapeB14094d500;

extern const NiPoint3_14094d500 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094d500* FUN_140926360(NiPoint3_14094d500* out, const ShapeA14094d500* a, const ShapeB14094d500* b, const NiPoint3_14094d500* direction) throw();
bool FUN_1408cc180(Simplex14094d500* simplex, NiPoint3_14094d500* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094d500(const ShapeA14094d500* a, const ShapeB14094d500* b)
{
    Simplex14094d500 simplex;
    simplex.Init();
    NiPoint3_14094d500 support;
    simplex.PushBack(*FUN_140926360(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094d500 direction;
    {
        NiPoint3_14094d500& last = simplex.Back();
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
        simplex.PushBack(*FUN_140926360(&support, a, b, &direction));
        NiPoint3_14094d500& last = simplex.Back();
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
}   // namespace f4m_14094d500

// @f4 0x14094d790
namespace f4m_14094d790 {
// src: modding community (NiPoint3_14094d790)
struct NiPoint3_14094d790 {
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
struct SmallFunctor14094d790 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094d790 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094d790* heap;
        NiPoint3_14094d790 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094d790* allocator) throw();

// BSTSmallArray<NiPoint3_14094d790, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094d790 {
    SmallAllocator14094d790 allocator;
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

    NiPoint3_14094d790* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094d790& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094d790& point)
    {
        SmallFunctor14094d790 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094d790* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094d790;
struct ShapeB14094d790;

extern const NiPoint3_14094d790 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094d790* FUN_1409265e0(NiPoint3_14094d790* out, const ShapeA14094d790* a, const ShapeB14094d790* b, const NiPoint3_14094d790* direction) throw();
bool FUN_1408cc180(Simplex14094d790* simplex, NiPoint3_14094d790* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094d790(const ShapeA14094d790* a, const ShapeB14094d790* b)
{
    Simplex14094d790 simplex;
    simplex.Init();
    NiPoint3_14094d790 support;
    simplex.PushBack(*FUN_1409265e0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094d790 direction;
    {
        NiPoint3_14094d790& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409265e0(&support, a, b, &direction));
        NiPoint3_14094d790& last = simplex.Back();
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
}   // namespace f4m_14094d790

// @f4 0x14094da20
namespace f4m_14094da20 {
// src: modding community (NiPoint3_14094da20)
struct NiPoint3_14094da20 {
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
struct SmallFunctor14094da20 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094da20 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094da20* heap;
        NiPoint3_14094da20 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094da20* allocator) throw();

// BSTSmallArray<NiPoint3_14094da20, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094da20 {
    SmallAllocator14094da20 allocator;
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

    NiPoint3_14094da20* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094da20& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094da20& point)
    {
        SmallFunctor14094da20 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094da20* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094da20;
struct ShapeB14094da20;

extern const NiPoint3_14094da20 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094da20* FUN_140926830(NiPoint3_14094da20* out, const ShapeA14094da20* a, const ShapeB14094da20* b, const NiPoint3_14094da20* direction) throw();
bool FUN_1408cc180(Simplex14094da20* simplex, NiPoint3_14094da20* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094da20(const ShapeA14094da20* a, const ShapeB14094da20* b)
{
    Simplex14094da20 simplex;
    simplex.Init();
    NiPoint3_14094da20 support;
    simplex.PushBack(*FUN_140926830(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094da20 direction;
    {
        NiPoint3_14094da20& last = simplex.Back();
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
        simplex.PushBack(*FUN_140926830(&support, a, b, &direction));
        NiPoint3_14094da20& last = simplex.Back();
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
}   // namespace f4m_14094da20

// @f4 0x14094dcb0
namespace f4m_14094dcb0 {
// src: modding community (NiPoint3_14094dcb0)
struct NiPoint3_14094dcb0 {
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
struct SmallFunctor14094dcb0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094dcb0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094dcb0* heap;
        NiPoint3_14094dcb0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094dcb0* allocator) throw();

// BSTSmallArray<NiPoint3_14094dcb0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094dcb0 {
    SmallAllocator14094dcb0 allocator;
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

    NiPoint3_14094dcb0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094dcb0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094dcb0& point)
    {
        SmallFunctor14094dcb0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094dcb0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094dcb0;
struct ShapeB14094dcb0;

extern const NiPoint3_14094dcb0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094dcb0* FUN_140926a70(NiPoint3_14094dcb0* out, const ShapeA14094dcb0* a, const ShapeB14094dcb0* b, const NiPoint3_14094dcb0* direction) throw();
bool FUN_1408cc180(Simplex14094dcb0* simplex, NiPoint3_14094dcb0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094dcb0(const ShapeA14094dcb0* a, const ShapeB14094dcb0* b)
{
    Simplex14094dcb0 simplex;
    simplex.Init();
    NiPoint3_14094dcb0 support;
    simplex.PushBack(*FUN_140926a70(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094dcb0 direction;
    {
        NiPoint3_14094dcb0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140926a70(&support, a, b, &direction));
        NiPoint3_14094dcb0& last = simplex.Back();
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
}   // namespace f4m_14094dcb0

// @f4 0x14094df40
namespace f4m_14094df40 {
// src: modding community (NiPoint3_14094df40)
struct NiPoint3_14094df40 {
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
struct SmallFunctor14094df40 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator14094df40 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_14094df40* heap;
        NiPoint3_14094df40 local[4];
    };
};

void FUN_141b11be0(SmallAllocator14094df40* allocator) throw();

// BSTSmallArray<NiPoint3_14094df40, 4>: the GJK simplex.  src: reasoned layout
struct Simplex14094df40 {
    SmallAllocator14094df40 allocator;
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

    NiPoint3_14094df40* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_14094df40& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_14094df40& point)
    {
        SmallFunctor14094df40 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_14094df40* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA14094df40;
struct ShapeB14094df40;

extern const NiPoint3_14094df40 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_14094df40* FUN_140926cb0(NiPoint3_14094df40* out, const ShapeA14094df40* a, const ShapeB14094df40* b, const NiPoint3_14094df40* direction) throw();
bool FUN_1408cc180(Simplex14094df40* simplex, NiPoint3_14094df40* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_14094df40(const ShapeA14094df40* a, const ShapeB14094df40* b)
{
    Simplex14094df40 simplex;
    simplex.Init();
    NiPoint3_14094df40 support;
    simplex.PushBack(*FUN_140926cb0(&support, a, b, &DAT_1438487a0));
    NiPoint3_14094df40 direction;
    {
        NiPoint3_14094df40& last = simplex.Back();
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
        simplex.PushBack(*FUN_140926cb0(&support, a, b, &direction));
        NiPoint3_14094df40& last = simplex.Back();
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
}   // namespace f4m_14094df40
