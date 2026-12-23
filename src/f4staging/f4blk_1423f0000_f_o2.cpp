// src/f4staging/f4blk_1423f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x1423ff160
namespace f4m_1423ff160 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5(unsigned __int64, Object*, unsigned int);
};



unsigned __int64 FUN_1423ff160(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->p0->V5(auiArg1, apThis, (unsigned int)auiArg2);
	return auiArg1;
}
}   // namespace f4m_1423ff160

// @f4 0x1423ff1b0
namespace f4m_1423ff1b0 {
// src: PC_PDB_2019 0x1423ff1b0 (function name)
// src: PDB 1.10.155 (class and member names and layout of the stand-in type; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class, member PrimeSet)
        class PerlinGenerator
        {
        public:
            float InterpolatedNoise(float x, float y);

        private:
            struct NoisePrimeSet
            {
                unsigned primes[4];
            };
            NoisePrimeSet PrimeSet;

            // One lattice value from the integer hash of a grid point; the game inlines it into SmoothNoise.
            float Noise(int gx, int gy)
            {
                int h = gx + gy * PrimeSet.primes[0];
                h = (h << 13) ^ h;
                unsigned bits = (h * (h * h * PrimeSet.primes[1] + PrimeSet.primes[2]) + PrimeSet.primes[3]) & 0x7fffffff;
                return 1.0f - bits / 1073741824.0f;
            }

            // @f4-second-body 0x1423ff670
            // src: PC_PDB_2019 0x1423ff670 (kept copy; written after the Scaleform GFx 4.3 source)
            float SmoothNoise(int gx, int gy)
            {
                float cornerSum = (Noise(gx - 1, gy - 1) + Noise(gx + 1, gy - 1) + Noise(gx - 1, gy + 1) + Noise(gx + 1, gy + 1)) / 16;
                float sideSum = (Noise(gx - 1, gy) + Noise(gx + 1, gy) + Noise(gx, gy - 1) + Noise(gx, gy + 1)) / 8;
                float centerPart = Noise(gx, gy) / 4;
                return cornerSum + sideSum + centerPart;
            }

            // Cosine easing between two lattice values.
            float Blend(float lo, float hi, float t)
            {
                float angle = t * 3.1415927f;
                float weight = (1 - cos(angle)) * 0.5f;
                return lo * (1 - weight) + hi * weight;
            }
        };

        float PerlinGenerator::InterpolatedNoise(float x, float y)
        {
            int cellX = int(x);
            float fracX = x - cellX;

            int cellY = int(y);
            float fracY = y - cellY;

            float p00 = SmoothNoise(cellX, cellY);
            float p10 = SmoothNoise(cellX + 1, cellY);
            float p01 = SmoothNoise(cellX, cellY + 1);
            float p11 = SmoothNoise(cellX + 1, cellY + 1);

            float top = Blend(p00, p10, fracX);
            float bottom = Blend(p01, p11, fracX);

            return Blend(top, bottom, fracY);
        }
    }
}
}   // namespace f4m_1423ff1b0

// @f4 0x1423ff430
namespace f4m_1423ff430 {
// src: Scaleform SDK (ArrayData<T>::PushBack with ResizeNoConstruct inlined) for an 8-byte element of two 32-bit
// values: grows the size by one (reserving size + size/4 when over capacity, or shrinking to the new size when it
// falls under half the capacity, via FUN_1423ff4b0 = Reserve), then copy-constructs the value at the end.

namespace Scaleform {

struct Pair1423ff430
{
    Pair1423ff430(const Pair1423ff430& other)
    {
        uint32_t a = other.first;
        uint32_t b = other.second;
        first = a;
        second = b;
    }

    uint32_t first;    // 00
    uint32_t second;   // 04
};

// src: Scaleform SDK (ArrayDataBase<T, Allocator, SizePolicy>)
struct PairArrayData1423ff430
{
    void Reserve(const void* pheapAddr, size_t newCapacity) { FUN_1423ff4b0(pheapAddr, newCapacity); }
    void FUN_1423ff4b0(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(size_t newSize)
    {
        if (newSize < Size) {
            if (newSize < (Capacity >> 1))
                Reserve(this, newSize);
        } else if (newSize > Capacity) {
            Reserve(this, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const Pair1423ff430& val);

    Pair1423ff430* Data;   // 00
    size_t Size;           // 08
    size_t Capacity;       // 10
};

void PairArrayData1423ff430::PushBack(const Pair1423ff430& val)
{
    size_t newSize = Size + 1;
    if (newSize < Size) {
        if (newSize < (Capacity >> 1))
            Reserve(this, newSize);
    } else if (newSize > Capacity) {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    ::new ((void*)(Data + Size - 1)) Pair1423ff430(val);
}

}   // Scaleform
}   // namespace f4m_1423ff430

// @f4 0x1423ff4b0
namespace f4m_1423ff4b0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Point
{
    T x, y;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423ff4b0
template <>
void ArrayDataBase<Scaleform::Render::Point<long>, AllocatorGH<Scaleform::Render::Point<long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::Point<long>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Point<long>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Point<long>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Point<long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Point<long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1423ff4b0

// @f4 0x1423ff550
namespace f4m_1423ff550 {
extern "C" void FUN_1423ff4b0(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1423ff550(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            FUN_1423ff4b0(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        FUN_1423ff4b0(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_1423ff550

// @f4 0x1423ff5d0
namespace f4m_1423ff5d0 {
extern "C" void FUN_1423ff4b0(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1423ff5d0(void* alloc, size_t newSize);
};
void GArr::FUN_1423ff5d0(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1423ff4b0(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1423ff4b0(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423ff5d0

// @f4 0x1423ff670
namespace f4m_1423ff670 {
// src: the integer lattice hash and the center, edge and corner weights of a 3x3 smoothing kernel.
struct LatticeNoise {
    uint32_t rowStride;
    uint32_t cubic, linear, bias;

    float Sample(uint32_t x, uint32_t y) const
    {
        uint32_t n = x + y * rowStride;
        n ^= n << 13;
        const uint32_t hash = (n * (n * n * cubic + linear) + bias) & 0x7fffffffu;
        return 1.0f - static_cast<float>(hash) / 1073741824.0f;
    }

    float SampleSmoothed(int32_t x, int32_t y) const;
};

float LatticeNoise::SampleSmoothed(int32_t gridX, int32_t gridY) const
{
    const uint32_t x = static_cast<uint32_t>(gridX);
    const uint32_t y = static_cast<uint32_t>(gridY);
    const float corners = (Sample(x - 1, y - 1) + Sample(x + 1, y - 1)
                         + Sample(x - 1, y + 1) + Sample(x + 1, y + 1)) / 16.0f;
    const float edges = (Sample(x - 1, y) + Sample(x + 1, y)
                       + Sample(x, y - 1) + Sample(x, y + 1)) / 8.0f;
    const float center = Sample(x, y) / 4.0f;
    return corners + edges + center;
}
}   // namespace f4m_1423ff670

// @f4 0x1423ffac0
namespace f4m_1423ffac0 {
struct Object;

struct Object
{
	char pad00[0x88];
	unsigned __int64 u88;
};

void FUN_14210ec90(unsigned __int64);
void FUN_1421d5bc0(Object*);

void FUN_1423ffac0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u88;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	FUN_1421d5bc0(apThis);
}
}   // namespace f4m_1423ffac0

// @f4 0x1423ffaf0
namespace f4m_1423ffaf0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423ffaf0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1423ffaf0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1423ffaf0

// @f4 0x1423ffb40
namespace f4m_1423ffb40 {
struct Target;

extern "C" {
void FUN_14210ec90(void* obj);
void FUN_1421d5bc0(Target* obj);
struct DispatchTable;
struct GlobalObject;
extern GlobalObject* DAT_146577eb0;
}

// The object whose lifetime this routine manages.
struct Target {
    char reserved[0x88];
    void* child;
};

// First word of the singleton is a dispatch table; slot 12 releases a target.
struct DispatchTable {
    void* reserved[12];
    void (*release)(void* self, Target* target);
};

struct GlobalObject {
    DispatchTable* table;
};

Target* FUN_1423ffb40(Target* self, int flags) {
    void* child = self->child;
    if (child)
        FUN_14210ec90(child);
    FUN_1421d5bc0(self);
    if (flags & 1) {
        GlobalObject* manager = DAT_146577eb0;
        manager->table->release(manager, self);
    }
    return self;
}
}   // namespace f4m_1423ffb40

// @f4 0x1423ffb90
namespace f4m_1423ffb90 {
struct Object;

struct Object
{
	char pad00[0x88];
	unsigned __int64 u88;
};

void FUN_142093280(unsigned __int64);
void FUN_1421d62c0(Object*, unsigned __int64, unsigned int);

void FUN_1423ffb90(Object* apThis)
{
	FUN_142093280(apThis->u88);
	FUN_1421d62c0(apThis, apThis->u88, 0);
}
}   // namespace f4m_1423ffb90

// @f4 0x1423ffbc0
namespace f4m_1423ffbc0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423ffbc0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142f0faa0[];
uint8_t* FUN_1423ffc60(uint8_t*, uint8_t*);

struct Vol1423ffbc0_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t FUN_1423ffbc0(uint8_t* a0, uint8_t* a1)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    ((Vol1423ffbc0_0_uint64_t*)(a0))->f = (uint64_t)DAT_142d274a0;
    *(uint32_t*)(a0 + 0x8) = 1;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142f0faa0;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x10))(a1);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            t2 = DAT_146577eb0;
            h8 = 2;
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x70))(t2, a0, 0x2080, (uint8_t*)&h8);
            t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x70);
            if ((r4 != (uint64_t)0)) {
                r6 = FUN_1423ffc60((uint8_t*)r4, a1);
                v0 = r6;
                v1 = r6;
            } else {
                v0 = 0;
                v1 = 0;
            }
            *(uint64_t*)(a0 + 0x10) = (uint64_t)v0;
            v2 = v0;
            v3 = v1;
        } else {
            v2 = 0;
            v3 = 0;
        }
        v4 = a1;
        v5 = v2;
        v6 = v3;
    } else {
        v4 = 0;
        v5 = 0;
        v6 = DAT_142f0faa0;
    }
    return (uint64_t)a0;
}
}   // namespace f4m_1423ffbc0

// @f4 0x1423ffc60
namespace f4m_1423ffc60 {
// The zlib stream state (Windows x64 layout: uLong is 32 bits).  src: zlib 1.2.7 (z_stream)
struct z_stream {
    const uint8_t* next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint8_t* next_out;
    uint32_t avail_out;
    uint32_t total_out;
    const char* msg;
    void* state;
    void* (*zalloc)(void* opaque, uint32_t items, uint32_t size);
    void (*zfree)(void* opaque, void* address);
    void* opaque;
    int32_t data_type;
    uint32_t adler;
    uint32_t reserved;
};

int32_t FUN_141b58820(z_stream* stream, const char* version, int32_t streamSize);

// The zlib version string the stream is checked against ("1.2.7").
extern const char DAT_142c57bb0[];

void* FUN_1424005a0(void* opaque, uint32_t items, uint32_t size);
void FUN_1424005c0(void* opaque, void* address);

// The stream compressed data is read from.
class SourceStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual uint32_t GetSize();
};

void FUN_14210ebf0(SourceStream* source);
void FUN_14210ec90(SourceStream* source);

// A counted pointer to a source stream.  src: modding community (BSTSmartPointer)
class SourcePointer {
public:
    SourcePointer() : object(0) {}
    SourcePointer& operator=(SourceStream* incoming) {
        if (incoming) {
            FUN_14210ebf0(incoming);
        }
        if (object) {
            FUN_14210ec90(object);
        }
        object = incoming;
        return *this;
    }
    SourceStream* operator->() const { return object; }

    SourceStream* object;
};

// The part of the inflated output not handed out yet.
struct PendingRange {
    uint32_t offset;
    uint32_t size;
};

// Inflates data read from a source stream.  src: reasoned name (wraps zlib inflate)
struct InflateReader {
    InflateReader(SourceStream* source);

    SourcePointer source;
    z_stream stream;
    uint32_t sourceSize;
    uint32_t sourceRead;
    bool finished;
    uint32_t failed;
    uint32_t pending;
    PendingRange range;
};

// Takes source (holding a reference) and starts inflating it.
InflateReader::InflateReader(SourceStream* newSource) {
    source = newSource;
    sourceSize = newSource->GetSize();
    sourceRead = 0;
    finished = false;
    failed = 0;
    z_stream* zs = &stream;
    zs->zalloc = FUN_1424005a0;
    zs->opaque = this;
    zs->next_in = 0;
    zs->avail_in = 0;
    zs->next_out = 0;
    zs->zfree = FUN_1424005c0;
    zs->avail_out = 0;
    zs->data_type = 0;
    zs->adler = 0;
    zs->reserved = 0;
    if (FUN_141b58820(zs, DAT_142c57bb0, sizeof(z_stream)) != 0) {
        failed = 1;
    } else {
        range.offset = 0;
        range.size = 0;
        pending = 0;
    }
}
}   // namespace f4m_1423ffc60

// @f4 0x1423ffd30
namespace f4m_1423ffd30 {
extern "C" void FUN_141b586a0(void* self);
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);

struct Vtbl_1423ffd30 {
    uint8_t unk_field_1[32];
    int (__fastcall* getSize)(void*);
    uint8_t unk_field_2[72];
    void (__fastcall* setRange)(void*, uint32_t, void*);
};

struct Vtbl2_1423ffd30 {
    uint8_t unk_field_3[96];
    void (__fastcall* release)(void*, void*);
};

struct Cls_1423ffd30 {
    void* vtbl;
    uint8_t unk08[8];
    void* owner;
};

extern "C" void* DAT_142f0faa0;
extern "C" void* DAT_146577eb0;

extern "C" void FUN_1423ffd30(Cls_1423ffd30* self)
{
    void* rdi = self->owner;
    self->vtbl = &DAT_142f0faa0;
    if (rdi != nullptr) {
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10) > 0) {
            void** obj = *reinterpret_cast<void***>(rdi);
            Vtbl_1423ffd30* vtbl = *reinterpret_cast<Vtbl_1423ffd30**>(obj);
            int sz = vtbl->getSize(obj);
            uint32_t count = static_cast<uint32_t>(sz) - *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            void** obj2 = *reinterpret_cast<void***>(rdi);
            Vtbl_1423ffd30* vtbl2 = *reinterpret_cast<Vtbl_1423ffd30**>(obj2);
            vtbl2->setRange(obj2, count, nullptr);
        }
        FUN_141b586a0(reinterpret_cast<uint8_t*>(self->owner) + 8);
        rdi = self->owner;
        if (rdi != nullptr) {
            void* inner = *reinterpret_cast<void**>(rdi);
            if (inner != nullptr) {
                FUN_14210ec90(inner);
            }
            void* mgr = DAT_146577eb0;
            Vtbl2_1423ffd30* vtbl3 = *reinterpret_cast<Vtbl2_1423ffd30**>(mgr);
            vtbl3->release(mgr, rdi);
        }
    }
    FUN_14210ead0(self);
}
}   // namespace f4m_1423ffd30

// @f4 0x1423ffdd0
namespace f4m_1423ffdd0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_1423ffd30(void* apThis);

void* FUN_1423ffdd0(void* apThis, unsigned int auiFlags)
{
	FUN_1423ffd30(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ffdd0

// @f4 0x1423ffe10
namespace f4m_1423ffe10 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1423ffe10 {
    void* ptr;
};

extern "C" Cls_1423ffe10* FUN_1423ffe10(Cls_1423ffe10* self, uint32_t flags)
{
    if (self->ptr != nullptr) {
        FUN_14210ec90(self->ptr);
    }
    if (flags & 1) {
        void* obj = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, self);
    }
    return self;
}
}   // namespace f4m_1423ffe10

// @f4 0x1423ffe50
namespace f4m_1423ffe50 {
struct Cls_1423ffe50;

struct Vtbl_1423ffe50 {
    uint8_t unk00[0x70];
    int32_t (__fastcall* fn70)(Cls_1423ffe50*, int32_t, int32_t);
};

struct Cls_1423ffe50 {
    Vtbl_1423ffe50* vtable;
    uint8_t unk08[8];
    void* ptr10;
};

struct Sub_1423ffe50 {
    uint8_t unk00[0x6c];
    int32_t field6c;
    int32_t field70;
};

extern "C" int32_t FUN_1423ffe50(Cls_1423ffe50* self)
{
    Sub_1423ffe50* sub = static_cast<Sub_1423ffe50*>(self->ptr10);
    if (sub == nullptr) {
        return 0;
    }
    if (sub->field6c != 0) {
        return 0;
    }
    int32_t saved = sub->field70;
    int32_t a = self->vtable->fn70(self, 0, 2);
    int32_t b = self->vtable->fn70(self, saved, 0);
    return a - saved;
}
}   // namespace f4m_1423ffe50

// @f4 0x1423ffeb0
namespace f4m_1423ffeb0 {
// Always false (a trivial override).
bool FUN_1423ffeb0()
{
    return false;
}
}   // namespace f4m_1423ffeb0

// @f4 0x1423ffec0
namespace f4m_1423ffec0 {
extern "C" int FUN_141b586a0(void* self);
extern "C" void FUN_14210ec90(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1423ffec0 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Inner_1423ffec0 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" bool FUN_1423ffec0(Cls_1423ffec0* self)
{
    void* rdi = self->unk10;
    if (rdi == nullptr) {
        return false;
    }
    if (reinterpret_cast<Inner_1423ffec0*>(rdi)->unk10 > 0) {
        void** vtbl = *reinterpret_cast<void***>(*reinterpret_cast<void**>(rdi));
        int eax = reinterpret_cast<int(*)(void*)>(vtbl[4])(*reinterpret_cast<void**>(rdi));
        void* obj = *reinterpret_cast<void**>(rdi);
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        uint32_t edx = static_cast<uint32_t>(eax - reinterpret_cast<Inner_1423ffec0*>(rdi)->unk10);
        reinterpret_cast<void(*)(void*, uint32_t, uint32_t)>(vtbl2[0xe])(obj, edx, 0);
    }
    int esi = FUN_141b586a0(reinterpret_cast<uint8_t*>(self->unk10) + 8);
    void* obj2 = *reinterpret_cast<void**>(self->unk10);
    void** vtbl3 = *reinterpret_cast<void***>(obj2);
    reinterpret_cast<void(*)(void*)>(vtbl3[0x13])(obj2);
    void* rdi2 = self->unk10;
    if (rdi2 != nullptr) {
        void* inner = *reinterpret_cast<void**>(rdi2);
        if (inner != nullptr) {
            FUN_14210ec90(inner);
        }
        void* mgr = DAT_146577eb0;
        void** vtbl4 = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(mgr, rdi2);
    }
    self->unk10 = nullptr;
    return esi == 0;
}
}   // namespace f4m_1423ffec0

// @f4 0x1423fff70
namespace f4m_1423fff70 {
// Returns zero.
int FUN_1423fff70() { return 0; }
}   // namespace f4m_1423fff70

// @f4 0x1423fff80
namespace f4m_1423fff80 {
// Always true (a trivial override).
bool FUN_1423fff80()
{
    return true;
}
}   // namespace f4m_1423fff80

// @f4 0x1423fff90
namespace f4m_1423fff90 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_1423fff90(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x6c) : 0; }
}   // namespace f4m_1423fff90

// @f4 0x1423fffa0
namespace f4m_1423fffa0 {
class FUN_1423fffa0_Object
{
public:
    virtual void  Unk00();
    virtual void* Get(); // 0x08
};

// Reasoned: Get of the object behind the handle at 0x10, or NULL.
struct FUN_1423fffa0_Owner
{
    void* FUN_1423fffa0();

    uint8_t                 unk00[0x10];
    FUN_1423fffa0_Object** handle; // 0x10
};

void* FUN_1423fffa0_Owner::FUN_1423fffa0()
{
    if (handle)
        return (*handle)->Get();
    return NULL;
}
}   // namespace f4m_1423fffa0

// @f4 0x1423fffc0
namespace f4m_1423fffc0 {
struct Cls_1423fffc0;

struct Vtbl_1423fffc0 {
    uint8_t unk00[0x70];
    int (__fastcall* fn70)(Cls_1423fffc0*, int, int);
};

struct Cls_1423fffc0 {
    Vtbl_1423fffc0* vtable;
    uint8_t unk08[8];
    void* ptr10;
};

struct Sub_1423fffc0 {
    uint8_t unk00[0x6c];
    int f6c;
    int f70;
};

extern "C" int FUN_1423fffc0(Cls_1423fffc0* self)
{
    Sub_1423fffc0* sub = static_cast<Sub_1423fffc0*>(self->ptr10);
    if (sub == nullptr) {
        return 0;
    }
    if (sub->f6c != 0) {
        return 0;
    }
    int saved = sub->f70;
    int result = self->vtable->fn70(self, 0, 2);
    self->vtable->fn70(self, saved, 0);
    return result;
}
}   // namespace f4m_1423fffc0
