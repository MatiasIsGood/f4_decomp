// src/f4staging/f4blk_141610000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <float.h>
#include <stdint.h>

// @f4 0x1416127b0
namespace f4m_1416127b0 {
extern "C" {
uint32_t FUN_141612d80(void* array, void* functor, uint32_t begin, uint32_t end);
void FUN_141612ed0(void* array, void* functor, uint32_t begin, uint32_t end);
}

struct SortArray {
    void* vtable;
    void* data;
    uint32_t num;
    uint32_t max;
    uint32_t size;
    unsigned char reserved[0x34];
};

struct SortOwner {
    unsigned char prefix[0x50];
    SortArray array;
};

uint32_t FUN_1416127b0(void* context, SortOwner* owner)
{
    (void)context;
    SortArray* array = &owner->array;
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            char functor;
            uint32_t pivot = FUN_141612d80(array, &functor, 0, last);
            if (pivot != 0)
                FUN_141612ed0(array, &functor, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_141612ed0(array, &functor, pivot + 1, last);
        }
    }
    return 1;
}
}   // namespace f4m_1416127b0

// @f4 0x141612880
namespace f4m_141612880 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141612880(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141612880

// @f4 0x141612910
namespace f4m_141612910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141612910(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141612910

// @f4 0x141612960
namespace f4m_141612960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141612960(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141612960

// @f4 0x1416129c0
namespace f4m_1416129c0 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

extern "C" void FUN_141b0f450(void* initState, unsigned int* fence);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, unsigned int flags, bool clear);
extern "C" unsigned short FUN_141c94510(float value);

struct NiPoint3Data {
    float x;
    float y;
    float z;
    NiPoint3Data& operator=(const NiPoint3Data& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct AnimTupleData {
    float time;
    NiPoint3Data point;
};

struct AnimArrayData {
    char reserved0[8];
    AnimTupleData* pBuffer;
    char reserved1[8];
    unsigned int iSize;
};

struct InterpolatorData {
    uintptr_t InterpolatorDataA;
    unsigned int uiSize;
};

// BSTInterpolatorData<NiPoint3> constructor  // src: PDB 1.10.155
InterpolatorData* FUN_1416129c0(InterpolatorData* thisPtr, const AnimArrayData* arDataA, bool abZeroBased)
{
    unsigned int i = 0;
    thisPtr->InterpolatorDataA = 0;
    unsigned int count = arDataA->iSize;
    thisPtr->uiSize = count;
    if (count == 0)
        return thisPtr;

    size_t allocSize = (size_t)count * 14;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    char* buffer = (char*)FUN_141b0efd0(&DAT_1438cc980, allocSize, 0, false);
    thisPtr->InterpolatorDataA = (uintptr_t)buffer;

    uintptr_t base = (uintptr_t)buffer & ~(uintptr_t)1;
    NiPoint3Data* points = (NiPoint3Data*)base;
    uint16_t* halfTimes = (uint16_t*)(base + (size_t)thisPtr->uiSize * 12);

    for (; i < thisPtr->uiSize; ++i) {
        halfTimes[i] = FUN_141c94510(arDataA->pBuffer[i].time);
        points[i] = arDataA->pBuffer[i].point;
    }

    if (abZeroBased) {
        if ((*(unsigned char*)&thisPtr->InterpolatorDataA & 1) == 0) {
            ++thisPtr->InterpolatorDataA;
            return thisPtr;
        }
        return thisPtr;
    }
    return thisPtr;
}
}   // namespace f4m_1416129c0

// @f4 0x141612ae0
namespace f4m_141612ae0 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_141b0f450(char*, unsigned int*);
    unsigned short FUN_141c94510(float);
}

class NiQuaternion
{
public:
    float x, y, z, w;
};

template <class T, class A>
struct BSTTuple
{
    T fTime;
    A value;
};

class BSScrapArrayAllocator
{
public:
    char pad0[8];
    void* data;      // +0x08 -> element array
    char pad1[8];
};  // 0x18

// BSTArray<T, Alloc> is deliberately left undefined in BSTArray.h; define it
// here with the PDB layout: BSScrapArrayAllocator at +0, BSTArrayBase at +0x18.
template <class T, class Alloc>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

template <class T>
class BSTInterpolatorData
{
public:
    char* InterpolatorDataA;   // +0x00
    unsigned int uiSize;       // +0x08
    template <class Alloc>
    BSTInterpolatorData(BSTArray<BSTTuple<float,T>, Alloc> const& arDataA, bool abZeroBased);
};

// src: PC_PDB_2019 0x141612ae0
template <class T> template <class Alloc>
BSTInterpolatorData<T>::BSTInterpolatorData(BSTArray<BSTTuple<float,T>, Alloc> const& arDataA, bool abZeroBased)
{
    unsigned int i = 0;
    InterpolatorDataA = 0;
    unsigned int n = arDataA.size;
    uiSize = n;
    if (n == 0)
        return;

    size_t bytes = (size_t)n * 18;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    unsigned __int64 raw = (unsigned __int64)((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);

    unsigned int count = uiSize;
    unsigned __int64 base = raw & ~1ull;
    InterpolatorDataA = (char*)raw;
    unsigned __int64 times = base + (unsigned __int64)count * 16;
    if (count != 0)
    {
        for (i = 0; i < uiSize; ++i)
        {
            ((unsigned short*)times)[i] = FUN_141c94510(((BSTTuple<float,T> const*)arDataA.data)[i].fTime);
            ((T*)base)[i] = ((BSTTuple<float,T> const*)arDataA.data)[i].value;
        }
    }
    if (abZeroBased)
    {
        if ((*(unsigned char*)&InterpolatorDataA & 1) == 0)
            ++*(unsigned __int64*)&InterpolatorDataA;
    }
}

template BSTInterpolatorData<NiQuaternion>::BSTInterpolatorData(BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator> const&, bool);
}   // namespace f4m_141612ae0

// @f4 0x141612c00
namespace f4m_141612c00 {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* m_pData;  // 0x00
};

// The element stored in the array.  src: reasoned name
struct NamedValue
{
    NamedValue(float value, const BSFixedString& name) : m_fValue(value), m_kName(name) {}

    float m_fValue;           // 0x00
    BSFixedString m_kName;    // 0x08
};

// The scrap-backed allocator embedded in the array.  src: reasoned name
struct ScrapAllocator
{
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array itself: allocator followed by the element count.  src: reasoned name
struct NamedValueArray
{
    ScrapAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// The stack functor used for one insertion.  src: reasoned name
struct ScrapFunctor
{
    void* m_pVtable;               // 0x00
    ScrapAllocator* m_pAllocator;  // 0x08
};

extern "C" char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern "C" char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vtable

// src: reasoned name — appends a named value to the array.
uint32_t FUN_141612c00(NamedValueArray* self, float value, const BSFixedString* name)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;

    ScrapFunctor functor;
    functor.m_pAllocator = &self->m_kAllocator;
    functor.m_pVtable = DAT_142c49db8;

    float stored = value;
    uint32_t index = self->m_kBase.AddUninitialized(
        *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, sizeof(NamedValue));

    functor.m_pVtable = DAT_142c496c8;

    if (index != 0xffffffffu)
    {
        NamedValue* element = (NamedValue*)((char*)self->m_kAllocator.m_pData + index * sizeof(NamedValue));
        if (element)
            new (element) NamedValue(stored, *name);
    }

    return index;
}
}   // namespace f4m_141612c00

// @f4 0x141612c90
namespace f4m_141612c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* FUN_141613660(void*, int, int, void*, float, void*, void*, void*);
int FUN_141b10d80(void*, void*, int, int);

int FUN_141612c90(Object* apArg1, void* apArg2, float apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    StackObj40 tmp;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    int result = FUN_141b10d80(&apArg1->m18, &tmp, value, 0x70);
    if (result != -1)
    {
        FUN_141613660(apArg1, result, 1, apArg2, apArg3, apArg4, apArg5, apArg6);
    }
    return result;
}
}   // namespace f4m_141612c90

// @f4 0x141612d40
namespace f4m_141612d40 {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(Anonymous_namespace_AnimBoundDataTempArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
    }
}
}   // namespace f4m_141612d40

// @f4 0x141612ed0
namespace f4m_141612ed0 {
struct SortArray_141612ed0
{
    char pad00[0x18];
    uint32_t size;              // 0x18
};

uint32_t FUN_141612d80(SortArray_141612ed0* array, void* compare, uint32_t low, uint32_t high);

// Quicksort of [low, high]: partitions with FUN_141612d80, recurses on the left part and loops on the right.
void FUN_141612ed0(SortArray_141612ed0* array, void* compare, uint32_t low, uint32_t high)
{
    while (low < high)
    {
        uint32_t pivot = FUN_141612d80(array, compare, low, high);
        if (pivot)
            FUN_141612ed0(array, compare, low, pivot - 1);
        if (pivot >= array->size - 1)
            break;
        low = pivot + 1;
    }
}
}   // namespace f4m_141612ed0

// @f4 0x141612f60
namespace f4m_141612f60 {
struct Point3 {
    float x, y, z;
    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    void scale(float n) {
        x *= n;
        y *= n;
        z *= n;
    }
    Point3 operator*(float n) const {
        Point3 result = {x * n, y * n, z * n};
        return result;
    }
    void add(const Point3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
extern float FUN_141c94520(unsigned short value);
extern const Point3 DAT_145c08da0;
struct PointTrack {
    uintptr_t taggedPoints;
    unsigned count;
    bool startsAtZero() const { return (taggedPoints & 1) != 0; }
    bool valid() const { return count > static_cast<unsigned>(!startsAtZero()); }
    const Point3 *points() const {
        return reinterpret_cast<const Point3 *>(taggedPoints & ~uintptr_t(1));
    }
    const unsigned short *times() const {
        return reinterpret_cast<const unsigned short *>(points() + count);
    }
    float lastTime() const { return count ? FUN_141c94520(times()[count - 1]) : 0.0f; }
    float timeAt(unsigned i) const { return count ? FUN_141c94520(times()[i]) : 0.0f; }
    const Point3 &point(unsigned i) const { return valid() ? points()[i] : DAT_145c08da0; }
};
struct PointInterpolator {
    void operator()(Point3 &result, const Point3 &left, const Point3 &right, float t) const {
        result = left;
        result.scale(1.0f - t);
        result.add(right * t);
    }
};
void FUN_141612f60(const PointTrack *track, float time, Point3 &out,
                   const PointInterpolator &interpolate) {
    if (!track->valid())
        return;
    const unsigned short *times = track->times();
    bool zeroStart = track->startsAtZero();
    float low = !zeroStart ? track->timeAt(0) : 0.0f;
    float high = track->lastTime();
    time = time > high ? high : (time >= low ? time : low);
    bool found = false;
    unsigned index = 0;
    float end = 0;
    while (!found) {
        if (index >= track->count)
            break;
        end = FUN_141c94520(times[index]);
        found = end >= time;
        ++index;
    }
    if (found) {
        if (--index == 0 && !zeroStart) {
            out = track->point(0);
        } else {
            float fraction = 1.0f;
            float start = index ? FUN_141c94520(times[index - 1]) : 0.0f;
            float interval = end - start;
            if (interval > FLT_EPSILON)
                fraction = (time - start) / interval;
            const Point3 *points = track->points();
            interpolate(out, index == 0 ? DAT_145c08da0 : points[index - 1], points[index],
                        fraction);
        }
    } else {
        out = track->point(track->count - 1);
    }
}
}   // namespace f4m_141612f60
