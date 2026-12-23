// src/f4staging/f4blk_141a70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a7d020
namespace f4m_141a7d020 {
struct Entry_141a7d020 { uint64_t key; int priority; };

int FUN_141a7d020(const Entry_141a7d020* left, const Entry_141a7d020* right)
{
    return left->key < right->key || (left->key == right->key && left->priority > right->priority);
}
}   // namespace f4m_141a7d020

// @f4 0x141a7d150
namespace f4m_141a7d150 {
// src: PDB 1.10.155

struct Alloc_141a7d150 { uint64_t a; uint64_t b; uint64_t c; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive_141a7d150(
    Alloc_141a7d150* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Alloc_141a7d150&, const Alloc_141a7d150&))
{
    int i, j;
    __declspec(align(16)) Alloc_141a7d150 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Alloc_141a7d150& a = pArr[i];
                Alloc_141a7d150& b = pArr[j];
                __declspec(align(16)) Alloc_141a7d150 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141a7d150(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141a7d150

// @f4 0x141a7d400
namespace f4m_141a7d400 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141a7d400(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a7d400

// @f4 0x141a7d4c0
namespace f4m_141a7d4c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t FUN_141a7d4c0(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_141a7d4c0

// @f4 0x141a7d500
namespace f4m_141a7d500 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkMemorySnapshot { struct Allocation { uint64_t a[3]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_141a7d500(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkMemorySnapshot::Allocation>::_append_141a7d500(hkMemoryAllocator& alloc, const hkMemorySnapshot::Allocation* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkMemorySnapshot::Allocation* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkMemorySnapshot::Allocation(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_141a7d500

// @f4 0x141a7d5b0
namespace f4m_141a7d5b0 {
// src: PC_PDB_2019 0x141a7d5b0

struct hkMemoryAllocator_141a7d5b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a7d5b0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141a7d5b0(hkArrayBase_141a7d5b0* self, hkMemoryAllocator_141a7d5b0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141a7d5b0

// @f4 0x141a7d600
namespace f4m_141a7d600 {
// src: PC_PDB_2019 0x141a7d600

struct hkMemoryAllocator_141a7d600 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a7d600 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141a7d600(hkArrayBase_141a7d600* self, hkMemoryAllocator_141a7d600* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141a7d600

// @f4 0x141a7d650
namespace f4m_141a7d650 {
// src: PC_PDB_2019 0x141a7d650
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

namespace hkMemorySnapshot
{
	struct Allocation
	{
		char m_pad[24];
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

// src: PC_PDB_2019 0x141a7d650
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkMemorySnapshot::Allocation>;
}   // namespace f4m_141a7d650

// @f4 0x141a7d6a0
namespace f4m_141a7d6a0 {
struct EntryArray_141a7d8b0;

struct Object_141a7d6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

struct EntryArray_141a7d6a0
{
    Object_141a7d6a0* data;
    int32_t size;
    uint32_t flags;
};
void FUN_1414d7200(void*,EntryArray_141a7d8b0*,int32_t);

Object_141a7d6a0* FUN_141a7d6a0(EntryArray_141a7d6a0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (EntryArray_141a7d8b0*)array, 0x30);

    Object_141a7d6a0* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk2c = 0x80000000;
        entry->unk20 = 0;
        entry->unk28 = 0;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141a7d6a0

// @f4 0x141a7d710
namespace f4m_141a7d710 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

void* FUN_1414d7200(void*, Object*, int);

void FUN_141a7d710(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141a7d710

// @f4 0x141a7d780
namespace f4m_141a7d780 {
struct HashSlot_141a770d0;
struct HashTable_141a770d0;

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
void FUN_1414d7140(HashSlot_141a770d0*,void*,HashTable_141a770d0*,int,int);

HashSlot* FUN_141a7d780(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141a770d0*)slot, key, (HashTable_141a770d0*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a7d780

// @f4 0x141a7d8b0
namespace f4m_141a7d8b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// the container heap allocator instance
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

class hkMemorySnapshot
{
public:
    struct Allocation
    {
        const void* m_start;
        int m_size;
        int m_sourceId;
        int m_traceId;
        signed char m_status;
    };
};

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(void*, void*, int);

// src: PC_PDB_2019 0x141a7d8b0
template <>
void hkArray<hkMemorySnapshot::Allocation, hkContainerHeapAllocator>::pushBack(const hkMemorySnapshot::Allocation& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, this, sizeof(hkMemorySnapshot::Allocation));
    }
    if (&m_data[m_size] != 0)
    {
        hkMemorySnapshot::Allocation* slot = &m_data[m_size];
        *slot = e;
    }
    ++m_size;
}
}   // namespace f4m_141a7d8b0

// @f4 0x141a7d920
namespace f4m_141a7d920 {
// src: PC_PDB_2019 0x141a7d920

struct ListNode_141a7d920 {
    ListNode_141a7d920* next;
};

ListNode_141a7d920* target_141a7d920(ListNode_141a7d920* list) {
    if (!list) {
        return nullptr;
    }
    int insize = 1;
    for (;;) {
        ListNode_141a7d920* p = list;
        int nmerges = 0;
        list = nullptr;
        ListNode_141a7d920** tail = &list;
        while (p) {
            ++nmerges;
            ListNode_141a7d920* q = p;
            int psize = 0;
            while (psize < insize && q) {
                q = q->next;
                ++psize;
            }
            int qsize = insize;
            while (psize > 0 && qsize > 0 && q) {
                ListNode_141a7d920* e;
                if (p <= q) {
                    e = p;
                    p = p->next;
                    --psize;
                } else {
                    e = q;
                    q = q->next;
                    --qsize;
                }
                *tail = e;
                tail = &e->next;
            }
            while (psize > 0) {
                *tail = p;
                tail = &p->next;
                p = p->next;
                --psize;
            }
            while (qsize > 0 && q) {
                *tail = q;
                tail = &q->next;
                q = q->next;
                --qsize;
            }
            p = q;
        }
        *tail = nullptr;
        if (nmerges <= 1) {
            return list;
        }
        insize *= 2;
    }
}
}   // namespace f4m_141a7d920

// @f4 0x141a7dd80
namespace f4m_141a7dd80 {
// src: PC_PDB_2019 0x141a7dd80
void get4x4RowMajor(const hkMatrix4d* self, hkFloat32* __restrict values)
{
    hkVector4d row0, row1, row2, row3;
    self->getRows(row0, row1, row2, row3);
    row0.store<4>(values + 0);
    row1.store<4>(values + 4);
    row2.store<4>(values + 8);
    row3.store<4>(values + 12);
}
}   // namespace f4m_141a7dd80

// @f4 0x141a7de50
namespace f4m_141a7de50 {
// src: PC_PDB_2019 0x141a7de50
void get4x4RowMajor(const hkMatrix4d* self, hkDouble64* __restrict values)
{
    hkVector4d row0, row1, row2, row3;
    self->getRows(row0, row1, row2, row3);
    row0.store<4>(values + 0);
    row1.store<4>(values + 4);
    row2.store<4>(values + 8);
    row3.store<4>(values + 12);
}
}   // namespace f4m_141a7de50

// @f4 0x141a7df10
namespace f4m_141a7df10 {
// src: PC_PDB_2019 0x141a7df10
void set4x4RowMajor(hkMatrix4d* self, const hkFloat32* values)
{
    hkVector4d r0, r1, r2, r3;
    r0.load<4>(values);
    r1.load<4>(values + 4);
    r2.load<4>(values + 8);
    r3.load<4>(values + 12);
    __m128d xy = r1.m_quad.xy;
    r1.m_quad.xy = _mm_unpackhi_pd(r0.m_quad.xy, r1.m_quad.xy);
    r0.m_quad.xy = _mm_unpacklo_pd(r0.m_quad.xy, xy);
    __m128d zw = r3.m_quad.zw;
    r3.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.zw, r3.m_quad.zw);
    r2.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.zw, zw);
    xy = r0.m_quad.zw;
    zw = r1.m_quad.zw;
    r0.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.xy, r3.m_quad.xy);
    r1.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.xy, r3.m_quad.xy);
    r2.m_quad.xy = _mm_unpacklo_pd(xy, zw);
    r3.m_quad.xy = _mm_unpackhi_pd(xy, zw);
    self->setCols(r0, r1, r2, r3);
}
}   // namespace f4m_141a7df10

// @f4 0x141a7dfe0
namespace f4m_141a7dfe0 {
// src: PC_PDB_2019 0x141a7dfe0
void set4x4RowMajor(hkMatrix4d* self, const hkDouble64* values)
{
    hkVector4d r0, r1, r2, r3;
    r0.load<4>(values);
    r1.load<4>(values + 4);
    r2.load<4>(values + 8);
    r3.load<4>(values + 12);
    __m128d xy = r1.m_quad.xy;
    r1.m_quad.xy = _mm_unpackhi_pd(r0.m_quad.xy, r1.m_quad.xy);
    r0.m_quad.xy = _mm_unpacklo_pd(r0.m_quad.xy, xy);
    __m128d zw = r3.m_quad.zw;
    r3.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.zw, r3.m_quad.zw);
    r2.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.zw, zw);
    xy = r0.m_quad.zw;
    zw = r1.m_quad.zw;
    r0.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.xy, r3.m_quad.xy);
    r1.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.xy, r3.m_quad.xy);
    r2.m_quad.xy = _mm_unpacklo_pd(xy, zw);
    r3.m_quad.xy = _mm_unpackhi_pd(xy, zw);
    self->setCols(r0, r1, r2, r3);
}
}   // namespace f4m_141a7dfe0
