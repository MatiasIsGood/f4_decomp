// src/f4staging/f4blk_140940000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x1409441b0
namespace f4m_1409441b0 {
// src: modding community (NiPoint3_1409441b0)
struct NiPoint3_1409441b0 {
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
struct SmallFunctor1409441b0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409441b0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409441b0* heap;
        NiPoint3_1409441b0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409441b0* allocator) throw();

// BSTSmallArray<NiPoint3_1409441b0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409441b0 {
    SmallAllocator1409441b0 allocator;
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

    NiPoint3_1409441b0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409441b0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409441b0& point)
    {
        SmallFunctor1409441b0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409441b0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409441b0;
struct ShapeB1409441b0;

extern const NiPoint3_1409441b0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409441b0* FUN_14091f760(NiPoint3_1409441b0* out, const ShapeA1409441b0* a, const ShapeB1409441b0* b, const NiPoint3_1409441b0* direction) throw();
bool FUN_1408cc180(Simplex1409441b0* simplex, NiPoint3_1409441b0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409441b0(const ShapeA1409441b0* a, const ShapeB1409441b0* b)
{
    Simplex1409441b0 simplex;
    simplex.Init();
    NiPoint3_1409441b0 support;
    simplex.PushBack(*FUN_14091f760(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409441b0 direction;
    {
        NiPoint3_1409441b0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091f760(&support, a, b, &direction));
        NiPoint3_1409441b0& last = simplex.Back();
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
}   // namespace f4m_1409441b0

// @f4 0x140944440
namespace f4m_140944440 {
// src: modding community (NiPoint3_140944440)
struct NiPoint3_140944440 {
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
struct SmallFunctor140944440 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140944440 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140944440* heap;
        NiPoint3_140944440 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140944440* allocator) throw();

// BSTSmallArray<NiPoint3_140944440, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140944440 {
    SmallAllocator140944440 allocator;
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

    NiPoint3_140944440* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140944440& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140944440& point)
    {
        SmallFunctor140944440 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140944440* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140944440;
struct ShapeB140944440;

extern const NiPoint3_140944440 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140944440* FUN_14091f9b0(NiPoint3_140944440* out, const ShapeA140944440* a, const ShapeB140944440* b, const NiPoint3_140944440* direction) throw();
bool FUN_1408cc180(Simplex140944440* simplex, NiPoint3_140944440* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140944440(const ShapeA140944440* a, const ShapeB140944440* b)
{
    Simplex140944440 simplex;
    simplex.Init();
    NiPoint3_140944440 support;
    simplex.PushBack(*FUN_14091f9b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140944440 direction;
    {
        NiPoint3_140944440& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091f9b0(&support, a, b, &direction));
        NiPoint3_140944440& last = simplex.Back();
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
}   // namespace f4m_140944440

// @f4 0x1409446d0
namespace f4m_1409446d0 {
// src: modding community (NiPoint3_1409446d0)
struct NiPoint3_1409446d0 {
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
struct SmallFunctor1409446d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409446d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409446d0* heap;
        NiPoint3_1409446d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409446d0* allocator) throw();

// BSTSmallArray<NiPoint3_1409446d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409446d0 {
    SmallAllocator1409446d0 allocator;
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

    NiPoint3_1409446d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409446d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409446d0& point)
    {
        SmallFunctor1409446d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409446d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409446d0;
struct ShapeB1409446d0;

extern const NiPoint3_1409446d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409446d0* FUN_14091fc00(NiPoint3_1409446d0* out, const ShapeA1409446d0* a, const ShapeB1409446d0* b, const NiPoint3_1409446d0* direction) throw();
bool FUN_1408cc180(Simplex1409446d0* simplex, NiPoint3_1409446d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409446d0(const ShapeA1409446d0* a, const ShapeB1409446d0* b)
{
    Simplex1409446d0 simplex;
    simplex.Init();
    NiPoint3_1409446d0 support;
    simplex.PushBack(*FUN_14091fc00(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409446d0 direction;
    {
        NiPoint3_1409446d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091fc00(&support, a, b, &direction));
        NiPoint3_1409446d0& last = simplex.Back();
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
}   // namespace f4m_1409446d0

// @f4 0x140944960
namespace f4m_140944960 {
// src: modding community (NiPoint3_140944960)
struct NiPoint3_140944960 {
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
struct SmallFunctor140944960 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140944960 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140944960* heap;
        NiPoint3_140944960 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140944960* allocator) throw();

// BSTSmallArray<NiPoint3_140944960, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140944960 {
    SmallAllocator140944960 allocator;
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

    NiPoint3_140944960* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140944960& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140944960& point)
    {
        SmallFunctor140944960 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140944960* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140944960;
struct ShapeB140944960;

extern const NiPoint3_140944960 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140944960* FUN_14091fe50(NiPoint3_140944960* out, const ShapeA140944960* a, const ShapeB140944960* b, const NiPoint3_140944960* direction) throw();
bool FUN_1408cc180(Simplex140944960* simplex, NiPoint3_140944960* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140944960(const ShapeA140944960* a, const ShapeB140944960* b)
{
    Simplex140944960 simplex;
    simplex.Init();
    NiPoint3_140944960 support;
    simplex.PushBack(*FUN_14091fe50(&support, a, b, &DAT_1438487a0));
    NiPoint3_140944960 direction;
    {
        NiPoint3_140944960& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091fe50(&support, a, b, &direction));
        NiPoint3_140944960& last = simplex.Back();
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
}   // namespace f4m_140944960

// @f4 0x140944bf0
namespace f4m_140944bf0 {
// src: modding community (NiPoint3_140944bf0)
struct NiPoint3_140944bf0 {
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
struct SmallFunctor140944bf0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140944bf0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140944bf0* heap;
        NiPoint3_140944bf0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140944bf0* allocator) throw();

// BSTSmallArray<NiPoint3_140944bf0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140944bf0 {
    SmallAllocator140944bf0 allocator;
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

    NiPoint3_140944bf0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140944bf0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140944bf0& point)
    {
        SmallFunctor140944bf0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140944bf0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140944bf0;
struct ShapeB140944bf0;

extern const NiPoint3_140944bf0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140944bf0* FUN_140920070(NiPoint3_140944bf0* out, const ShapeA140944bf0* a, const ShapeB140944bf0* b, const NiPoint3_140944bf0* direction) throw();
bool FUN_1408cc180(Simplex140944bf0* simplex, NiPoint3_140944bf0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140944bf0(const ShapeA140944bf0* a, const ShapeB140944bf0* b)
{
    Simplex140944bf0 simplex;
    simplex.Init();
    NiPoint3_140944bf0 support;
    simplex.PushBack(*FUN_140920070(&support, a, b, &DAT_1438487a0));
    NiPoint3_140944bf0 direction;
    {
        NiPoint3_140944bf0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920070(&support, a, b, &direction));
        NiPoint3_140944bf0& last = simplex.Back();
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
}   // namespace f4m_140944bf0

// @f4 0x140944e80
namespace f4m_140944e80 {
// src: modding community (NiPoint3_140944e80)
struct NiPoint3_140944e80 {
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
struct SmallFunctor140944e80 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140944e80 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140944e80* heap;
        NiPoint3_140944e80 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140944e80* allocator) throw();

// BSTSmallArray<NiPoint3_140944e80, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140944e80 {
    SmallAllocator140944e80 allocator;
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

    NiPoint3_140944e80* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140944e80& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140944e80& point)
    {
        SmallFunctor140944e80 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140944e80* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140944e80;
struct ShapeB140944e80;

extern const NiPoint3_140944e80 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140944e80* FUN_1409202f0(NiPoint3_140944e80* out, const ShapeA140944e80* a, const ShapeB140944e80* b, const NiPoint3_140944e80* direction) throw();
bool FUN_1408cc180(Simplex140944e80* simplex, NiPoint3_140944e80* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140944e80(const ShapeA140944e80* a, const ShapeB140944e80* b)
{
    Simplex140944e80 simplex;
    simplex.Init();
    NiPoint3_140944e80 support;
    simplex.PushBack(*FUN_1409202f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140944e80 direction;
    {
        NiPoint3_140944e80& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409202f0(&support, a, b, &direction));
        NiPoint3_140944e80& last = simplex.Back();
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
}   // namespace f4m_140944e80
