// src/f4staging/f4blk_140940000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140946070
namespace f4m_140946070 {
// src: modding community (NiPoint3_140946070)
struct NiPoint3_140946070 {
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
struct SmallFunctor140946070 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946070 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946070* heap;
        NiPoint3_140946070 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946070* allocator) throw();

// BSTSmallArray<NiPoint3_140946070, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946070 {
    SmallAllocator140946070 allocator;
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

    NiPoint3_140946070* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946070& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946070& point)
    {
        SmallFunctor140946070 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946070* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946070;
struct ShapeB140946070;

extern const NiPoint3_140946070 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946070* FUN_1409210b0(NiPoint3_140946070* out, const ShapeA140946070* a, const ShapeB140946070* b, const NiPoint3_140946070* direction) throw();
bool FUN_1408cc180(Simplex140946070* simplex, NiPoint3_140946070* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946070(const ShapeA140946070* a, const ShapeB140946070* b)
{
    Simplex140946070 simplex;
    simplex.Init();
    NiPoint3_140946070 support;
    simplex.PushBack(*FUN_1409210b0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946070 direction;
    {
        NiPoint3_140946070& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409210b0(&support, a, b, &direction));
        NiPoint3_140946070& last = simplex.Back();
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
}   // namespace f4m_140946070

// @f4 0x140946300
namespace f4m_140946300 {
// src: modding community (NiPoint3_140946300)
struct NiPoint3_140946300 {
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
struct SmallFunctor140946300 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946300 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946300* heap;
        NiPoint3_140946300 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946300* allocator) throw();

// BSTSmallArray<NiPoint3_140946300, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946300 {
    SmallAllocator140946300 allocator;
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

    NiPoint3_140946300* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946300& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946300& point)
    {
        SmallFunctor140946300 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946300* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946300;
struct ShapeB140946300;

extern const NiPoint3_140946300 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946300* FUN_140921250(NiPoint3_140946300* out, const ShapeA140946300* a, const ShapeB140946300* b, const NiPoint3_140946300* direction) throw();
bool FUN_1408cc180(Simplex140946300* simplex, NiPoint3_140946300* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946300(const ShapeA140946300* a, const ShapeB140946300* b)
{
    Simplex140946300 simplex;
    simplex.Init();
    NiPoint3_140946300 support;
    simplex.PushBack(*FUN_140921250(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946300 direction;
    {
        NiPoint3_140946300& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921250(&support, a, b, &direction));
        NiPoint3_140946300& last = simplex.Back();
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
}   // namespace f4m_140946300

// @f4 0x140946590
namespace f4m_140946590 {
// src: modding community (NiPoint3_140946590)
struct NiPoint3_140946590 {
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
struct SmallFunctor140946590 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946590 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946590* heap;
        NiPoint3_140946590 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946590* allocator) throw();

// BSTSmallArray<NiPoint3_140946590, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946590 {
    SmallAllocator140946590 allocator;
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

    NiPoint3_140946590* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946590& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946590& point)
    {
        SmallFunctor140946590 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946590* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946590;
struct ShapeB140946590;

extern const NiPoint3_140946590 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946590* FUN_1409213f0(NiPoint3_140946590* out, const ShapeA140946590* a, const ShapeB140946590* b, const NiPoint3_140946590* direction) throw();
bool FUN_1408cc180(Simplex140946590* simplex, NiPoint3_140946590* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946590(const ShapeA140946590* a, const ShapeB140946590* b)
{
    Simplex140946590 simplex;
    simplex.Init();
    NiPoint3_140946590 support;
    simplex.PushBack(*FUN_1409213f0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946590 direction;
    {
        NiPoint3_140946590& last = simplex.Back();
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
        simplex.PushBack(*FUN_1409213f0(&support, a, b, &direction));
        NiPoint3_140946590& last = simplex.Back();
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
}   // namespace f4m_140946590

// @f4 0x140946820
namespace f4m_140946820 {
// src: modding community (NiPoint3_140946820)
struct NiPoint3_140946820 {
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
struct SmallFunctor140946820 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946820 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946820* heap;
        NiPoint3_140946820 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946820* allocator) throw();

// BSTSmallArray<NiPoint3_140946820, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946820 {
    SmallAllocator140946820 allocator;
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

    NiPoint3_140946820* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946820& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946820& point)
    {
        SmallFunctor140946820 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946820* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946820;
struct ShapeB140946820;

extern const NiPoint3_140946820 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946820* FUN_140921590(NiPoint3_140946820* out, const ShapeA140946820* a, const ShapeB140946820* b, const NiPoint3_140946820* direction) throw();
bool FUN_1408cc180(Simplex140946820* simplex, NiPoint3_140946820* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946820(const ShapeA140946820* a, const ShapeB140946820* b)
{
    Simplex140946820 simplex;
    simplex.Init();
    NiPoint3_140946820 support;
    simplex.PushBack(*FUN_140921590(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946820 direction;
    {
        NiPoint3_140946820& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921590(&support, a, b, &direction));
        NiPoint3_140946820& last = simplex.Back();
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
}   // namespace f4m_140946820

// @f4 0x140946ab0
namespace f4m_140946ab0 {
// src: modding community (NiPoint3_140946ab0)
struct NiPoint3_140946ab0 {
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
struct SmallFunctor140946ab0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946ab0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946ab0* heap;
        NiPoint3_140946ab0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946ab0* allocator) throw();

// BSTSmallArray<NiPoint3_140946ab0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946ab0 {
    SmallAllocator140946ab0 allocator;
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

    NiPoint3_140946ab0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946ab0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946ab0& point)
    {
        SmallFunctor140946ab0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946ab0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946ab0;
struct ShapeB140946ab0;

extern const NiPoint3_140946ab0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946ab0* FUN_140921730(NiPoint3_140946ab0* out, const ShapeA140946ab0* a, const ShapeB140946ab0* b, const NiPoint3_140946ab0* direction) throw();
bool FUN_1408cc180(Simplex140946ab0* simplex, NiPoint3_140946ab0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946ab0(const ShapeA140946ab0* a, const ShapeB140946ab0* b)
{
    Simplex140946ab0 simplex;
    simplex.Init();
    NiPoint3_140946ab0 support;
    simplex.PushBack(*FUN_140921730(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946ab0 direction;
    {
        NiPoint3_140946ab0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921730(&support, a, b, &direction));
        NiPoint3_140946ab0& last = simplex.Back();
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
}   // namespace f4m_140946ab0

// @f4 0x140946d40
namespace f4m_140946d40 {
// src: modding community (NiPoint3_140946d40)
struct NiPoint3_140946d40 {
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
struct SmallFunctor140946d40 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946d40 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946d40* heap;
        NiPoint3_140946d40 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946d40* allocator) throw();

// BSTSmallArray<NiPoint3_140946d40, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946d40 {
    SmallAllocator140946d40 allocator;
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

    NiPoint3_140946d40* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946d40& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946d40& point)
    {
        SmallFunctor140946d40 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946d40* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946d40;
struct ShapeB140946d40;

extern const NiPoint3_140946d40 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946d40* FUN_140921860(NiPoint3_140946d40* out, const ShapeA140946d40* a, const ShapeB140946d40* b, const NiPoint3_140946d40* direction) throw();
bool FUN_1408cc180(Simplex140946d40* simplex, NiPoint3_140946d40* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946d40(const ShapeA140946d40* a, const ShapeB140946d40* b)
{
    Simplex140946d40 simplex;
    simplex.Init();
    NiPoint3_140946d40 support;
    simplex.PushBack(*FUN_140921860(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946d40 direction;
    {
        NiPoint3_140946d40& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921860(&support, a, b, &direction));
        NiPoint3_140946d40& last = simplex.Back();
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
}   // namespace f4m_140946d40

// @f4 0x140946fd0
namespace f4m_140946fd0 {
// src: modding community (NiPoint3_140946fd0)
struct NiPoint3_140946fd0 {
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
struct SmallFunctor140946fd0 {
    void** vtable;
    void* allocator;
};

// BSTSmallArrayHeapAllocator<0x30>: bit 31 of the capacity word marks the inline buffer.  src: modding community
struct SmallAllocator140946fd0 {
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        NiPoint3_140946fd0* heap;
        NiPoint3_140946fd0 local[4];
    };
};

void FUN_141b11be0(SmallAllocator140946fd0* allocator) throw();

// BSTSmallArray<NiPoint3_140946fd0, 4>: the GJK simplex.  src: reasoned layout
struct Simplex140946fd0 {
    SmallAllocator140946fd0 allocator;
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

    NiPoint3_140946fd0* Data() { return allocator.isLocal ? allocator.local : allocator.heap; }
    NiPoint3_140946fd0& Back() { return Data()[base.size - 1]; }

    void PushBack(const NiPoint3_140946fd0& point)
    {
        SmallFunctor140946fd0 functor;
        functor.vtable = DAT_142c5bf48;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, allocator.capacity, 12);
        functor.vtable = DAT_142c496c8;
        NiPoint3_140946fd0* slot = &Data()[index];
        if (slot)
        {
            slot->x = point.x;
            slot->y = point.y;
            slot->z = point.z;
        }
    }
};

struct ShapeA140946fd0;
struct ShapeB140946fd0;

extern const NiPoint3_140946fd0 DAT_1438487a0;
extern float DAT_142c49190;

__declspec(noalias) NiPoint3_140946fd0* FUN_140921aa0(NiPoint3_140946fd0* out, const ShapeA140946fd0* a, const ShapeB140946fd0* b, const NiPoint3_140946fd0* direction) throw();
bool FUN_1408cc180(Simplex140946fd0* simplex, NiPoint3_140946fd0* direction) throw();

// src: reasoned name (GJK intersection test: at most 20 support steps, the simplex in a 4-point small array)
bool GJKIntersect_140946fd0(const ShapeA140946fd0* a, const ShapeB140946fd0* b)
{
    Simplex140946fd0 simplex;
    simplex.Init();
    NiPoint3_140946fd0 support;
    simplex.PushBack(*FUN_140921aa0(&support, a, b, &DAT_1438487a0));
    NiPoint3_140946fd0 direction;
    {
        NiPoint3_140946fd0& last = simplex.Back();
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
        simplex.PushBack(*FUN_140921aa0(&support, a, b, &direction));
        NiPoint3_140946fd0& last = simplex.Back();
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
}   // namespace f4m_140946fd0
