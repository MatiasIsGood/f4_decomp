// src/f4staging/f4blk_140940000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140945110
namespace f4m_140945110 {
// src: modding community (NiPoint3_140945110)
struct NiPoint3_140945110 {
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
struct SmallFunctor140945110 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140945110 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140945110* heap;
        NiPoint3_140945110 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140945110* allocator) throw();

// BSTSmallArray<NiPoint3_140945110, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140945110 {
    SmallAllocator140945110 allocator;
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

    NiPoint3_140945110* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140945110& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140945110& point)
    {
        SmallFunctor140945110 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140945110* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140945110;
struct ShapeB140945110;

extern const NiPoint3_140945110 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140945110* FUN_140920530(NiPoint3_140945110* out, const ShapeA140945110* a, const ShapeB140945110* b, const NiPoint3_140945110* direction) throw();
bool FUN_1408cc180(Simplex140945110* simplex, NiPoint3_140945110* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140945110(const ShapeA140945110* a, const ShapeB140945110* b)
{
    Simplex140945110 simplex;
    simplex.Init();
    NiPoint3_140945110 support;
    simplex.PushBack(*FUN_140920530(&support, a, b, &DAT_1438487a0));
    NiPoint3_140945110 direction;
    {
        NiPoint3_140945110& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920530(&support, a, b, &direction));
        NiPoint3_140945110& last = simplex.Back();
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
}   // namespace f4m_140945110

// @f4 0x1409453a0
namespace f4m_1409453a0 {
// src: modding community (NiPoint3_1409453a0)
struct NiPoint3_1409453a0 {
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
struct SmallFunctor1409453a0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409453a0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409453a0* heap;
        NiPoint3_1409453a0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409453a0* allocator) throw();

// BSTSmallArray<NiPoint3_1409453a0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409453a0 {
    SmallAllocator1409453a0 allocator;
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

    NiPoint3_1409453a0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409453a0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409453a0& point)
    {
        SmallFunctor1409453a0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409453a0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409453a0;
struct ShapeB1409453a0;

extern const NiPoint3_1409453a0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409453a0* FUN_140920730(NiPoint3_1409453a0* out, const ShapeA1409453a0* a, const ShapeB1409453a0* b, const NiPoint3_1409453a0* direction) throw();
bool FUN_1408cc180(Simplex1409453a0* simplex, NiPoint3_1409453a0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409453a0(const ShapeA1409453a0* a, const ShapeB1409453a0* b)
{
    Simplex1409453a0 simplex;
    simplex.Init();
    NiPoint3_1409453a0 support;
    simplex.PushBack(*FUN_140920730(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409453a0 direction;
    {
        NiPoint3_1409453a0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920730(&support, a, b, &direction));
        NiPoint3_1409453a0& last = simplex.Back();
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
}   // namespace f4m_1409453a0

// @f4 0x140945630
namespace f4m_140945630 {
// src: modding community (NiPoint3_140945630)
struct NiPoint3_140945630 {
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
struct SmallFunctor140945630 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140945630 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140945630* heap;
        NiPoint3_140945630 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140945630* allocator) throw();

// BSTSmallArray<NiPoint3_140945630, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140945630 {
    SmallAllocator140945630 allocator;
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

    NiPoint3_140945630* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140945630& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140945630& point)
    {
        SmallFunctor140945630 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140945630* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140945630;
struct ShapeB140945630;

extern const NiPoint3_140945630 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140945630* FUN_140920930(NiPoint3_140945630* out, const ShapeA140945630* a, const ShapeB140945630* b, const NiPoint3_140945630* direction) throw();
bool FUN_1408cc180(Simplex140945630* simplex, NiPoint3_140945630* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140945630(const ShapeA140945630* a, const ShapeB140945630* b)
{
    Simplex140945630 simplex;
    simplex.Init();
    NiPoint3_140945630 support;
    simplex.PushBack(*FUN_140920930(&support, a, b, &DAT_1438487a0));
    NiPoint3_140945630 direction;
    {
        NiPoint3_140945630& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920930(&support, a, b, &direction));
        NiPoint3_140945630& last = simplex.Back();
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
}   // namespace f4m_140945630

// @f4 0x1409458c0
namespace f4m_1409458c0 {
// src: modding community (NiPoint3_1409458c0)
struct NiPoint3_1409458c0 {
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
struct SmallFunctor1409458c0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator1409458c0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_1409458c0* heap;
        NiPoint3_1409458c0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator1409458c0* allocator) throw();

// BSTSmallArray<NiPoint3_1409458c0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex1409458c0 {
    SmallAllocator1409458c0 allocator;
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

    NiPoint3_1409458c0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_1409458c0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_1409458c0& point)
    {
        SmallFunctor1409458c0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_1409458c0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA1409458c0;
struct ShapeB1409458c0;

extern const NiPoint3_1409458c0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_1409458c0* FUN_140920b30(NiPoint3_1409458c0* out, const ShapeA1409458c0* a, const ShapeB1409458c0* b, const NiPoint3_1409458c0* direction) throw();
bool FUN_1408cc180(Simplex1409458c0* simplex, NiPoint3_1409458c0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_1409458c0(const ShapeA1409458c0* a, const ShapeB1409458c0* b)
{
    Simplex1409458c0 simplex;
    simplex.Init();
    NiPoint3_1409458c0 support;
    simplex.PushBack(*FUN_140920b30(&support, a, b, &DAT_1438487a0));
    NiPoint3_1409458c0 direction;
    {
        NiPoint3_1409458c0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920b30(&support, a, b, &direction));
        NiPoint3_1409458c0& last = simplex.Back();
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
}   // namespace f4m_1409458c0

// @f4 0x140945b50
namespace f4m_140945b50 {
// src: modding community (NiPoint3_140945b50)
struct NiPoint3_140945b50 {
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
struct SmallFunctor140945b50 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140945b50 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140945b50* heap;
        NiPoint3_140945b50 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140945b50* allocator) throw();

// BSTSmallArray<NiPoint3_140945b50, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140945b50 {
    SmallAllocator140945b50 allocator;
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

    NiPoint3_140945b50* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140945b50& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140945b50& point)
    {
        SmallFunctor140945b50 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140945b50* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140945b50;
struct ShapeB140945b50;

extern const NiPoint3_140945b50 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140945b50* FUN_140920d30(NiPoint3_140945b50* out, const ShapeA140945b50* a, const ShapeB140945b50* b, const NiPoint3_140945b50* direction) throw();
bool FUN_1408cc180(Simplex140945b50* simplex, NiPoint3_140945b50* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140945b50(const ShapeA140945b50* a, const ShapeB140945b50* b)
{
    Simplex140945b50 simplex;
    simplex.Init();
    NiPoint3_140945b50 support;
    simplex.PushBack(*FUN_140920d30(&support, a, b, &DAT_1438487a0));
    NiPoint3_140945b50 direction;
    {
        NiPoint3_140945b50& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920d30(&support, a, b, &direction));
        NiPoint3_140945b50& last = simplex.Back();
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
}   // namespace f4m_140945b50

// @f4 0x140945de0
namespace f4m_140945de0 {
// src: modding community (NiPoint3_140945de0)
struct NiPoint3_140945de0 {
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
struct SmallFunctor140945de0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140945de0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140945de0* heap;
        NiPoint3_140945de0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140945de0* allocator) throw();

// BSTSmallArray<NiPoint3_140945de0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140945de0 {
    SmallAllocator140945de0 allocator;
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

    NiPoint3_140945de0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140945de0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140945de0& point)
    {
        SmallFunctor140945de0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140945de0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140945de0;
struct ShapeB140945de0;

extern const NiPoint3_140945de0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140945de0* FUN_140920f10(NiPoint3_140945de0* out, const ShapeA140945de0* a, const ShapeB140945de0* b, const NiPoint3_140945de0* direction) throw();
bool FUN_1408cc180(Simplex140945de0* simplex, NiPoint3_140945de0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140945de0(const ShapeA140945de0* a, const ShapeB140945de0* b)
{
    Simplex140945de0 simplex;
    simplex.Init();
    NiPoint3_140945de0 support;
    simplex.PushBack(*FUN_140920f10(&support, a, b, &DAT_1438487a0));
    NiPoint3_140945de0 direction;
    {
        NiPoint3_140945de0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140920f10(&support, a, b, &direction));
        NiPoint3_140945de0& last = simplex.Back();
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
}   // namespace f4m_140945de0
