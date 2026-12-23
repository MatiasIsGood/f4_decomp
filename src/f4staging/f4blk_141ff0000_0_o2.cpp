// src/f4staging/f4blk_141ff0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141ff0020
namespace f4m_141ff0020 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ff0020)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141ff0020 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141ff0020* self, int size);

void* FUN_141ff0020(int n, const char*) {
    StackAlloc_141ff0020* s = reinterpret_cast<StackAlloc_141ff0020*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141ff0020

// @f4 0x141ff0070
namespace f4m_141ff0070 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141ff0070)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141ff0070 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141ff0070* self, void* ptr, int size);

void FUN_141ff0070(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_141ff0070* s = reinterpret_cast<StackAlloc_141ff0070*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141ff0070

// @f4 0x141ff0120
namespace f4m_141ff0120 {
// src: PC_PDB_2019 0x141ff0120

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdVertexGeometry { struct EdgeIdDiscriminant {}; };
namespace hkndPlanarSimplificationImpl { struct EdgePolyPair { hkHandle<uint32_t, 4294967295U, hkcdVertexGeometry::EdgeIdDiscriminant> m_edgeId; uint32_t m_vPolyIdx; }; }
typedef bool (*CmpFn)(const hkndPlanarSimplificationImpl::EdgePolyPair&, const hkndPlanarSimplificationImpl::EdgePolyPair&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkndPlanarSimplificationImpl::EdgePolyPair, CmpFn>(hkndPlanarSimplificationImpl::EdgePolyPair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkndPlanarSimplificationImpl::EdgePolyPair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkndPlanarSimplificationImpl::EdgePolyPair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141ff0120

// @f4 0x141ff02d0
namespace f4m_141ff02d0 {
// src: PC_PDB_2019 0x141ff02d0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdVertexGeometry { struct VPolygonCollectionBase { struct VPolygonIdDiscriminant {}; }; };
namespace hkndPlanarSimplificationImpl { struct PolyMtlPair { uint32_t m_materialId; hkHandle<uint32_t, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> m_vPolyId; }; }
typedef bool (*CmpFn)(const hkndPlanarSimplificationImpl::PolyMtlPair&, const hkndPlanarSimplificationImpl::PolyMtlPair&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkndPlanarSimplificationImpl::PolyMtlPair, CmpFn>(hkndPlanarSimplificationImpl::PolyMtlPair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkndPlanarSimplificationImpl::PolyMtlPair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkndPlanarSimplificationImpl::PolyMtlPair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141ff02d0

// @f4 0x141ff0520
namespace f4m_141ff0520 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* FUN_141506f20(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_141ff0520 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_141ff0520 {
    uint32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint32_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_141ff0520(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141ff0520
hkLocalArray_141ff0520::hkLocalArray_141ff0520(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint32_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_141ff0520* lifo = static_cast<hkLifoAllocator_141ff0520*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint32_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint32_t*>(cur);
        } else {
            mem = static_cast<uint32_t*>(FUN_141506f20(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ff0520

// @f4 0x141ff05d0
namespace f4m_141ff05d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff05d0)

struct hkMemoryAllocator_141ff05d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ff05d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff05d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff05d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff05d0<Elem_141ff05d0>;
}   // namespace f4m_141ff05d0

// @f4 0x141ff0630
namespace f4m_141ff0630 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0630)

struct hkMemoryAllocator_141ff0630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ff0630 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff0630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff0630*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff0630<Elem_141ff0630>;
}   // namespace f4m_141ff0630

// @f4 0x141ff0770
namespace f4m_141ff0770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141ff0770(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ff0770

// @f4 0x141ff0870
namespace f4m_141ff0870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
    uint8_t pad71[0x2f];
    unsigned char ma0; // +0xa0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void* FUN_141f067c0(void*);
void* FUN_141f2b770(void*);
void* FUN_141ff0770(void*);

void FUN_141ff0870(Object* apArg1)
{
    FUN_141ff0770(&apArg1->ma0);
    FUN_141f2b770(&apArg1->m70);
    FUN_141f067c0(&apArg1->m40);
    int value4 = apArg1->m3c;
    apArg1->m38 = 0;
    if (value4 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m30, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    int value6 = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value6 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value6 & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    int value8 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value8 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace f4m_141ff0870

// @f4 0x141ff09e0
namespace f4m_141ff09e0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141ff09e0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ff09e0

// @f4 0x141ff0a40
namespace f4m_141ff0a40 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141ff0a40(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ff0a40

// @f4 0x141ff0aa0
namespace f4m_141ff0aa0 {
// src: PC_PDB_2019 0x141ff0aa0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0aa0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>;
}   // namespace f4m_141ff0aa0

// @f4 0x141ff0af0
namespace f4m_141ff0af0 {
// src: PC_PDB_2019 0x141ff0af0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct PolyMtlPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0af0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>;
}   // namespace f4m_141ff0af0

// @f4 0x141ff0b40
namespace f4m_141ff0b40 {
struct QwordArray_141ff0e30;

struct PtrArray_141ff0b40 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};
void FUN_1414d7200(void*,QwordArray_141ff0e30*,uint32_t);

void FUN_141ff0b40(PtrArray_141ff0b40* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, (QwordArray_141ff0e30*)array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141ff0b40

// @f4 0x141ff0ba0
namespace f4m_141ff0ba0 {
namespace hkcdVertexGeometry {
class VPolygonCollectionBase {
public:
    struct VPolygonIdDiscriminant;
};
}

class hkMemoryAllocator;

struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);
};

template <typename T, int N, typename D>
struct hkHandle;

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

template <>
// src: PC_PDB_2019 0x141ff0ba0
hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int newCapacity = n;
        if (n < capacity * 2) {
            newCapacity = capacity * 2;
        }
        return hkArrayUtil::_reserve(alloc, this, newCapacity, 4);
    }
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace f4m_141ff0ba0

// @f4 0x141ff0bf0
namespace f4m_141ff0bf0 {
struct HashSlot_141ff0bf0
{
    uint32_t value;
};

struct HashTable_141ff0bf0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141ff0bf0* slot, void* key, HashTable_141ff0bf0* table, int capacity, int mode);

HashSlot_141ff0bf0* FUN_141ff0bf0(HashTable_141ff0bf0* table, HashSlot_141ff0bf0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ff0bf0

// @f4 0x141ff0c40
namespace f4m_141ff0c40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ff0c40 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ff0c40
template <>
void hkArrayBase<Elem_141ff0c40>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ff0c40)));
    }
    m_size = n;
}
}   // namespace f4m_141ff0c40

// @f4 0x141ff0ca0
namespace f4m_141ff0ca0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ff0ca0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ff0ca0
template <>
void hkArrayBase<Elem_141ff0ca0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ff0ca0)));
    }
    m_size = n;
}
}   // namespace f4m_141ff0ca0

// @f4 0x141ff0d40
namespace f4m_141ff0d40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0d40)

struct hkMemoryAllocator_141ff0d40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ff0d40 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff0d40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff0d40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff0d40<Elem_141ff0d40>;
}   // namespace f4m_141ff0d40

// @f4 0x141ff0da0
namespace f4m_141ff0da0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0da0)

struct hkMemoryAllocator_141ff0da0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ff0da0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff0da0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff0da0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff0da0<Elem_141ff0da0>;
}   // namespace f4m_141ff0da0

// @f4 0x141ff0e10
namespace f4m_141ff0e10 {
bool FUN_141ff0e10(const unsigned* left, const unsigned* right)
{
    return (*left & ~(1u << 28)) < (*right & ~(1u << 28));
}
}   // namespace f4m_141ff0e10

// @f4 0x141ff0e30
namespace f4m_141ff0e30 {
struct QwordArray_141ff0e30 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_141ff0e30* array, uint32_t itemSize);

uint64_t* FUN_141ff0e30(QwordArray_141ff0e30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141ff0e30

// @f4 0x141ff0e80
namespace f4m_141ff0e80 {
struct QwordArray_141ff0e30;

struct QwordArray_141ff0e80 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_141ff0e30*,uint32_t);

uint64_t* FUN_141ff0e80(QwordArray_141ff0e80* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141ff0e80

// @f4 0x141ff0f50
namespace f4m_141ff0f50 {
struct Entry_141ff0f50 { unsigned key, index; };

bool FUN_141ff0f50(const Entry_141ff0f50* left, const Entry_141ff0f50* right)
{
    return left->key < right->key || (left->key == right->key && left->index < right->index);
}
}   // namespace f4m_141ff0f50

// @f4 0x141ff0f70
namespace f4m_141ff0f70 {
struct Entry_141ff0f70 { unsigned char unknown[4]; unsigned key; };

bool FUN_141ff0f70(const Entry_141ff0f70* left, const Entry_141ff0f70* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141ff0f70

// @f4 0x141ff0f90
namespace f4m_141ff0f90 {
struct QwordArray_141ff0e30;

struct EntryArray_141ff0f90 {
    uint64_t* items;          
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_141ff0e30*,uint32_t);

void FUN_141ff0f90(EntryArray_141ff0f90* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141ff0f90

// @f4 0x141ff0ff0
namespace f4m_141ff0ff0 {
struct HashSlot_141ff0bf0;
struct HashTable_141ff0bf0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141ff0bf0*,void*,HashTable_141ff0bf0*,int,int);

HashSlot* FUN_141ff0ff0(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ff0bf0*)slot, &DAT_14382a4d0, (HashTable_141ff0bf0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ff0ff0
