// src/f4staging/f4blk_140940000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140942120
namespace f4m_140942120 {
// src: modding community (NiPoint3_140942120)
struct NiPoint3_140942120 {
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
struct SmallFunctor140942120 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140942120 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140942120* heap;
        NiPoint3_140942120 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140942120* allocator) throw();

// BSTSmallArray<NiPoint3_140942120, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140942120 {
    SmallAllocator140942120 allocator;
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

    NiPoint3_140942120* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140942120& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140942120& point)
    {
        SmallFunctor140942120 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140942120* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140942120;
struct ShapeB140942120;

extern const NiPoint3_140942120 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140942120* FUN_14091e520(NiPoint3_140942120* out, const ShapeA140942120* a, const ShapeB140942120* b, const NiPoint3_140942120* direction) throw();
bool FUN_1408cc180(Simplex140942120* simplex, NiPoint3_140942120* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140942120(const ShapeA140942120* a, const ShapeB140942120* b)
{
    Simplex140942120 simplex;
    simplex.Init();
    NiPoint3_140942120 support;
    simplex.PushBack(*FUN_14091e520(&support, a, b, &DAT_1438487a0));
    NiPoint3_140942120 direction;
    {
        NiPoint3_140942120& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091e520(&support, a, b, &direction));
        NiPoint3_140942120& last = simplex.Back();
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
}   // namespace f4m_140942120

// @f4 0x1409423b0
namespace f4m_1409423b0 {
// src: modding community (NiPoint3_1409423b0)
struct NiPoint3_1409423b0 {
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
struct SmallFunctor1409423b0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409423b0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409423b0* heap;
        NiPoint3_1409423b0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409423b0* allocator) throw();

// BSTSmallArray<NiPoint3_1409423b0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409423b0 {
    SmallAllocator1409423b0 allocator;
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

    NiPoint3_1409423b0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409423b0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409423b0& point)
    {
        SmallFunctor1409423b0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409423b0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409423b0;
struct ShapeB1409423b0;

extern const NiPoint3_1409423b0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409423b0* FUN_14091e6d0(NiPoint3_1409423b0* out, const ShapeA1409423b0* a, const ShapeB1409423b0* b, const NiPoint3_1409423b0* direction) throw();
bool FUN_1408cc180(Simplex1409423b0* simplex, NiPoint3_1409423b0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409423b0(const ShapeA1409423b0* a, const ShapeB1409423b0* b)
{
    Simplex1409423b0 simplex;
    simplex.Init();
    NiPoint3_1409423b0 support;
    simplex.PushBack(*FUN_14091e6d0(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409423b0 direction;
    {
        NiPoint3_1409423b0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091e6d0(&support, a, b, &direction));
        NiPoint3_1409423b0& last = simplex.Back();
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
}   // namespace f4m_1409423b0

// @f4 0x140942640
namespace f4m_140942640 {
// src: modding community (NiPoint3_140942640)
struct NiPoint3_140942640 {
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
struct SmallFunctor140942640 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140942640 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140942640* heap;
        NiPoint3_140942640 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140942640* allocator) throw();

// BSTSmallArray<NiPoint3_140942640, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140942640 {
    SmallAllocator140942640 allocator;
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

    NiPoint3_140942640* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140942640& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140942640& point)
    {
        SmallFunctor140942640 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140942640* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140942640;
struct ShapeB140942640;

extern const NiPoint3_140942640 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140942640* FUN_14091e880(NiPoint3_140942640* out, const ShapeA140942640* a, const ShapeB140942640* b, const NiPoint3_140942640* direction) throw();
bool FUN_1408cc180(Simplex140942640* simplex, NiPoint3_140942640* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140942640(const ShapeA140942640* a, const ShapeB140942640* b)
{
    Simplex140942640 simplex;
    simplex.Init();
    NiPoint3_140942640 support;
    simplex.PushBack(*FUN_14091e880(&support, a, b, &DAT_1438487a0));
    NiPoint3_140942640 direction;
    {
        NiPoint3_140942640& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091e880(&support, a, b, &direction));
        NiPoint3_140942640& last = simplex.Back();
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
}   // namespace f4m_140942640

// @f4 0x1409428d0
namespace f4m_1409428d0 {
// src: modding community (NiPoint3_1409428d0)
struct NiPoint3_1409428d0 {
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
struct SmallFunctor1409428d0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409428d0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409428d0* heap;
        NiPoint3_1409428d0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409428d0* allocator) throw();

// BSTSmallArray<NiPoint3_1409428d0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409428d0 {
    SmallAllocator1409428d0 allocator;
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

    NiPoint3_1409428d0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409428d0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409428d0& point)
    {
        SmallFunctor1409428d0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409428d0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409428d0;
struct ShapeB1409428d0;

extern const NiPoint3_1409428d0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409428d0* FUN_14091ea30(NiPoint3_1409428d0* out, const ShapeA1409428d0* a, const ShapeB1409428d0* b, const NiPoint3_1409428d0* direction) throw();
bool FUN_1408cc180(Simplex1409428d0* simplex, NiPoint3_1409428d0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409428d0(const ShapeA1409428d0* a, const ShapeB1409428d0* b)
{
    Simplex1409428d0 simplex;
    simplex.Init();
    NiPoint3_1409428d0 support;
    simplex.PushBack(*FUN_14091ea30(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409428d0 direction;
    {
        NiPoint3_1409428d0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091ea30(&support, a, b, &direction));
        NiPoint3_1409428d0& last = simplex.Back();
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
}   // namespace f4m_1409428d0

// @f4 0x140942b60
namespace f4m_140942b60 {
// src: modding community (NiPoint3_140942b60)
struct NiPoint3_140942b60 {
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
struct SmallFunctor140942b60 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140942b60 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140942b60* heap;
        NiPoint3_140942b60 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140942b60* allocator) throw();

// BSTSmallArray<NiPoint3_140942b60, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140942b60 {
    SmallAllocator140942b60 allocator;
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

    NiPoint3_140942b60* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140942b60& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140942b60& point)
    {
        SmallFunctor140942b60 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140942b60* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140942b60;
struct ShapeB140942b60;

extern const NiPoint3_140942b60 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140942b60* FUN_14091ebc0(NiPoint3_140942b60* out, const ShapeA140942b60* a, const ShapeB140942b60* b, const NiPoint3_140942b60* direction) throw();
bool FUN_1408cc180(Simplex140942b60* simplex, NiPoint3_140942b60* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140942b60(const ShapeA140942b60* a, const ShapeB140942b60* b)
{
    Simplex140942b60 simplex;
    simplex.Init();
    NiPoint3_140942b60 support;
    simplex.PushBack(*FUN_14091ebc0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140942b60 direction;
    {
        NiPoint3_140942b60& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091ebc0(&support, a, b, &direction));
        NiPoint3_140942b60& last = simplex.Back();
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
}   // namespace f4m_140942b60

// @f4 0x140942df0
namespace f4m_140942df0 {
// src: modding community (NiPoint3_140942df0)
struct NiPoint3_140942df0 {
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
struct SmallFunctor140942df0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140942df0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140942df0* heap;
        NiPoint3_140942df0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140942df0* allocator) throw();

// BSTSmallArray<NiPoint3_140942df0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140942df0 {
    SmallAllocator140942df0 allocator;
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

    NiPoint3_140942df0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140942df0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140942df0& point)
    {
        SmallFunctor140942df0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140942df0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140942df0;
struct ShapeB140942df0;

extern const NiPoint3_140942df0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140942df0* FUN_14091ece0(NiPoint3_140942df0* out, const ShapeA140942df0* a, const ShapeB140942df0* b, const NiPoint3_140942df0* direction) throw();
bool FUN_1408cc180(Simplex140942df0* simplex, NiPoint3_140942df0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140942df0(const ShapeA140942df0* a, const ShapeB140942df0* b)
{
    Simplex140942df0 simplex;
    simplex.Init();
    NiPoint3_140942df0 support;
    simplex.PushBack(*FUN_14091ece0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140942df0 direction;
    {
        NiPoint3_140942df0& last = simplex.Back();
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
        simplex.PushBack(*FUN_14091ece0(&support, a, b, &direction));
        NiPoint3_140942df0& last = simplex.Back();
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
}   // namespace f4m_140942df0
