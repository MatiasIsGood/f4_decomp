// src/f4staging/f4blk_1402a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x1402a1170
namespace f4m_1402a1170 {
// src: reasoned
struct ScrapHeap_1402a1170;

void FUN_141b14580(ScrapHeap_1402a1170* heap, void* memory);  // frees a scrap-heap block  src: reasoned

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArenaScrapAlignAlloc<16>)
struct BSTObjectArenaScrapAlignAlloc_1402a1170 {
    ScrapHeap_1402a1170* pHeap;  // src: reasoned

    void Free(void* memory) { FUN_141b14580(pHeap, memory); }
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>)
struct BSTObjectArena_1402a1170 : BSTObjectArenaScrapAlignAlloc_1402a1170 {
    // src: PC_PDB_2019 0x1402a1170 (BSTObjectArena::Page)
    struct Page {
        unsigned int Data[32];  // src: reasoned
        Page* pNext;            // src: reasoned
    };

    Page* pHead;          // src: PC_PDB_2019 0x1402a1170
    Page** ppTail;        // src: PC_PDB_2019 0x1402a1170
    Page* pCurr;          // src: PC_PDB_2019 0x1402a1170
    Page* pAvail;         // src: PC_PDB_2019 0x1402a1170
    char* pCurrAddPos;    // src: PC_PDB_2019 0x1402a1170
    char* pCurrHeadPos;   // src: PC_PDB_2019 0x1402a1170
    unsigned int Size;    // src: PC_PDB_2019 0x1402a1170

    void FUN_1402a1170(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<...>::ClearFront(abFreeMemory))
void BSTObjectArena_1402a1170::FUN_1402a1170(bool abFreeMemory) {
    pCurrHeadPos += sizeof(unsigned int);
    Page* page = pHead;
    if (pCurrHeadPos >= (char*)&page->pNext) {
        Page* next = page->pNext;
        if (page == pCurr) {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory) {
            Free(page);
        } else {
            page->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace f4m_1402a1170

// @f4 0x1402a1200
namespace f4m_1402a1200 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1402a1200;
void FUN_1402a1b00(SmartPointerQueue_1402a1200* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1402a1200
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_1402a1200(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1402a1200::FUN_1402a1200(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		FUN_1402a1b00(this, a_flag);
	--m_count;
}
}   // namespace f4m_1402a1200

// @f4 0x1402a1260
namespace f4m_1402a1260 {
struct ScrapHeap;
struct WorkBlock;

struct WorkRecord
{
    std::aligned_storage<0x347170, 8>::type recordState;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    void FUN_1402a1260(bool releaseBlock);
};

void FUN_1402a03f0(WorkRecord* record);
void FUN_1402a1b80(WorkRecordPool* pool, bool releaseBlock);

void WorkRecordPool::FUN_1402a1260(bool releaseBlock)
{
    FUN_1402a03f0(firstRecord);
    WorkRecord* firstBlockRecord = reinterpret_cast<WorkRecord*>(firstBlock);
    ++firstRecord;
    if (firstRecord >= firstBlockRecord + 1)
        FUN_1402a1b80(this, releaseBlock);
    --recordCount;
}
}   // namespace f4m_1402a1260

// @f4 0x1402a12b0
namespace f4m_1402a12b0 {
struct FloatRecordCache
{
    void* allocator;
    void* allocation;
    uint32_t capacity;
    uint32_t count;
    size_t allocatedBytes;
    float* values;

    void FUN_1402a12b0();
};

void FloatRecordCache::FUN_1402a12b0()
{
    // Reset the cached values while retaining the first two fields of each record.
    for (uint32_t index = 0; index < count; ++index)
    {
        const size_t valuesPerRecord = 10;
        const size_t start = static_cast<size_t>(index) * valuesPerRecord;
        values[start + 2] = FLT_MAX;
        values[start + 3] = FLT_MAX;
        values[start + 4] = FLT_MAX;
        values[start + 5] = FLT_MAX;
        values[start + 6] = FLT_MAX;
        values[start + 7] = FLT_MAX;
        values[start + 8] = FLT_MAX;
        values[start + 9] = FLT_MAX;
    }
}
}   // namespace f4m_1402a12b0

// @f4 0x1402a1340
namespace f4m_1402a1340 {
struct __declspec(align(16)) V4a_1402a1340 { float x, y, z, w; };
bool FUN_1402a1340(V4a_1402a1340* a, V4a_1402a1340* b, float eps)
{
    __m128 av = _mm_load_ps(&a->x);
    __m128 z = _mm_setzero_ps();
    __m128 d = _mm_sub_ps(av, _mm_load_ps(&b->x));
    __m128 ad = _mm_max_ps(_mm_sub_ps(z, d), d);
    __m128 e = _mm_set1_ps(eps);
    __m128 c = _mm_cmple_ps(ad, e);
    return (_mm_movemask_ps(c) & 7) == 7;
}
}   // namespace f4m_1402a1340

// @f4 0x1402a1370
namespace f4m_1402a1370 {
struct S_1402a1370 { char pad0[0x1000]; char* buf; char pad1008[2]; uint16_t size; };
void FUN_1402a1370(S_1402a1370* self, size_t off, char* dst, size_t dstSize)
{
    uint64_t avail = (uint64_t)self->size - off;
    uint64_t n = avail < dstSize ? avail : dstSize;
    char* src = self->buf + off;
    if (dst + dstSize > src && self->buf + n > dst)
        memmove_s(src, n, dst, dstSize);
    else
        memcpy_s(src, n, dst, dstSize);
}
}   // namespace f4m_1402a1370

// @f4 0x1402a13c0
namespace f4m_1402a13c0 {
void FUN_141b14580(void*);

void FUN_1402a13c0(void* apArg1)
{
    FUN_141b14580(*(void**)apArg1);
}
}   // namespace f4m_1402a13c0

// @f4 0x1402a13d0
namespace f4m_1402a13d0 {
// An object whose method hands back an empty pointer through an out parameter.
struct Object1402a13d0 {
    void FUN_1402a13d0(void** out);
};

// Clears the caller's pointer: this object has nothing to return.
void Object1402a13d0::FUN_1402a13d0(void** out)
{
    *out = nullptr;
}
}   // namespace f4m_1402a13d0

// @f4 0x1402a13e0
namespace f4m_1402a13e0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

extern void FUN_141b114b0(BSScrapArrayAllocator*);
extern void FUN_141b10fc0(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

namespace BSDismember {
    struct ConnectedTRI {
        const void* triangle;
        BSTArray<unsigned, BSScrapArrayAllocator> connections;
        bool visited;
    };
}

template<>
// src: PC_PDB_2019 0x1402a13e0
void BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSDismember::ConnectedTRI* next = static_cast<BSDismember::ConnectedTRI*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ConnectedTRI();
}
}   // namespace f4m_1402a13e0

// @f4 0x1402a1640
namespace f4m_1402a1640 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x137];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_1402a1640(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (apArg1->m0 != 0)
    {
        if (apArg1->m8 >= 0)
        {
            return (uint8_t*)&apArg1->m0->m148->m90 + ((__int64)apArg1->m8 * 160);
        }
        return &apArg1->m0->m10;
    }
    return DAT_1458d4170;
}
}   // namespace f4m_1402a1640

// @f4 0x1402a1780
namespace f4m_1402a1780 {
struct RecS_1402a1780 { uint16_t first; char rest[0x206]; };
struct S_1402a1780 {
    char pad0[0x32000];
    uint64_t q[0x400];
    char pad34000[0x3000];
    uint16_t a[0x1800];
    char pad3a000[0x206];
    RecS_1402a1780 b[0x1800];
};
void FUN_1402a1780(S_1402a1780* self)
{
    for (int i = 0; i < 0x1800; ++i) {
        self->a[i] = 0xffff;
        self->b[i].first = 0;
    }
    uint64_t* p = self->q;
    for (int i = 0; i < 0x80; ++i) {
        p[0] = 0; p[1] = 0; p[2] = 0;
        p += 8;
        p[-5] = 0; p[-4] = 0; p[-3] = 0; p[-2] = 0; p[-1] = 0;
    }
}
}   // namespace f4m_1402a1780

// @f4 0x1402a1800
namespace f4m_1402a1800 {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool FUN_1402a1800(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1402a1800

// @f4 0x1402a1810
namespace f4m_1402a1810 {
struct Object_1402a1810
{
    bool FUN_1402a1810() const;

    uint8_t unk00[0x114];
    bool flag : 1; // 0x114, bit 0
};

// Whether flag bit 0 is set.
bool Object_1402a1810::FUN_1402a1810() const
{
    return flag;
}
}   // namespace f4m_1402a1810

// @f4 0x1402a1820
namespace f4m_1402a1820 {
struct __declspec(align(16)) V4a_1402a1820 { float x, y, z, w; };
struct __declspec(align(16)) M3_1402a1820 { V4a_1402a1820 c0, c1, c2; };
__m128 FUN_1402a1820(M3_1402a1820* m, V4a_1402a1820* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    return r;
}
}   // namespace f4m_1402a1820

// @f4 0x1402a1850
namespace f4m_1402a1850 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402a1850(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402a1850

// @f4 0x1402a1860
namespace f4m_1402a1860 {
void* FUN_1402a1860(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402a1860

// @f4 0x1402a1870
namespace f4m_1402a1870 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402a1870(Obj* self) { return (Obj*)((char*)self + 0x347170); }
}   // namespace f4m_1402a1870

// @f4 0x1402a1880
namespace f4m_1402a1880 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402a1880(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402a1880

// @f4 0x1402a1890
namespace f4m_1402a1890 {
void* FUN_1402a1890(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402a1890

// @f4 0x1402a18a0
namespace f4m_1402a18a0 {
__m128 FUN_1402a18a0(const __m128* left, const __m128* right)
{
    __m128 first = *left;
    return _mm_shuffle_ps(first, *right, _MM_SHUFFLE(1, 0, 1, 0));
}
}   // namespace f4m_1402a18a0

// @f4 0x1402a18b0
namespace f4m_1402a18b0 {
extern __m128 DAT_142c6a6d0;
struct __declspec(align(16)) V4a_1402a18b0 { float x, y, z, w; };
__m128 FUN_1402a18b0(V4a_1402a18b0* a, V4a_1402a18b0* b)
{
    __m128 vb0 = _mm_load_ps(&b->x);
    __m128 va0 = _mm_load_ps(&a->x);
    __m128 vb = _mm_shuffle_ps(vb0, vb0, 0xe0);
    __m128 va = _mm_shuffle_ps(va0, va0, 0xe0);
    __m128 m = DAT_142c6a6d0;
    __m128 r = _mm_or_ps(_mm_and_ps(vb, m), _mm_andnot_ps(m, va));
    return r;
}
}   // namespace f4m_1402a18b0

// @f4 0x1402a18e0
namespace f4m_1402a18e0 {
struct Object_1402a18e0
{
    uint8_t unk00[0x40];
    uint64_t value; // 0x40
};

// Returns the 64-bit field at offset 0x40.
uint64_t FUN_1402a18e0(const Object_1402a18e0* object)
{
    return object->value;
}
}   // namespace f4m_1402a18e0

// @f4 0x1402a18f0
namespace f4m_1402a18f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a18f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402a18f0(Owner_1402a18f0* p) { return p->value; }
}   // namespace f4m_1402a18f0

// @f4 0x1402a1900
namespace f4m_1402a1900 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a1900 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_1402a1900(Owner_1402a1900* p) { return p->value; }
}   // namespace f4m_1402a1900

// @f4 0x1402a1910
namespace f4m_1402a1910 {
class NiAVObject {
public:
    bool FUN_1402a1910();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1402a1910()
{
    return flags == 0;
}
}   // namespace f4m_1402a1910

// @f4 0x1402a1920
namespace f4m_1402a1920 {
class NiAVObject {
public:
    bool FUN_1402a1920();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1402a1920()
{
    return flags == 0;
}
}   // namespace f4m_1402a1920

// @f4 0x1402a1930
namespace f4m_1402a1930 {
class NiAVObject {
public:
    bool FUN_1402a1930();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1402a1930()
{
    return flags == 0;
}
}   // namespace f4m_1402a1930

// @f4 0x1402a1940
namespace f4m_1402a1940 {
// Reasoned: entry i of the 16-bit table at 0x347130.
struct FUN_1402a1940_Object
{
    uint16_t FUN_1402a1940(uint32_t index) const;

    uint8_t   unk000000[0x347130];
    uint16_t* table; // 0x347130
};

uint16_t FUN_1402a1940_Object::FUN_1402a1940(uint32_t index) const
{
    return table[index];
}
}   // namespace f4m_1402a1940

// @f4 0x1402a1950
namespace f4m_1402a1950 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt100A(const uint16_t* fields) {
    return fields[2053];
}
}   // namespace f4m_1402a1950

// @f4 0x1402a1960
namespace f4m_1402a1960 {
// Returns the object itself.
void* FUN_1402a1960(void* self) { return self; }
}   // namespace f4m_1402a1960

// @f4 0x1402a1970
namespace f4m_1402a1970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402a1970(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402a1970

// @f4 0x1402a1980
namespace f4m_1402a1980 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_1402a1980() const;
};

// The 1-bit field at bit 21.
uint32_t Flags::FUN_1402a1980() const
{
    return (bits >> 21) & 1;
}
}   // namespace f4m_1402a1980

// @f4 0x1402a1990
namespace f4m_1402a1990 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a1990 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1402a1990(Owner_1402a1990* p) { return p->value; }
}   // namespace f4m_1402a1990

// @f4 0x1402a19a0
namespace f4m_1402a19a0 {
struct Obj {
    char m_pad[0x180];
    int m_value;
};

int FUN_1402a19a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a19a0

// @f4 0x1402a19b0
namespace f4m_1402a19b0 {
struct Obj {
    char m_pad_0x0[0x347110];
    void* m_value;
};

void* FUN_1402a19b0(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a19b0

// @f4 0x1402a19c0
namespace f4m_1402a19c0 {
struct O_1402a19c0 { char pad0[0x60]; uint8_t flag; };
struct S_1402a19c0 { char pad0[0x10]; O_1402a19c0* o; };
uint32_t FUN_1402a19c0(S_1402a19c0* self)
{
    return self->o ? self->o->flag : 0;
}
}   // namespace f4m_1402a19c0

// @f4 0x1402a19d0
namespace f4m_1402a19d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_1402a19d0(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1402a19d0

// @f4 0x1402a19e0
namespace f4m_1402a19e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a19e0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1402a19e0(Owner_1402a19e0* p) { return p->value; }
}   // namespace f4m_1402a19e0

// @f4 0x1402a19f0
namespace f4m_1402a19f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a19f0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1402a19f0(Owner_1402a19f0* p) { return p->value; }
}   // namespace f4m_1402a19f0

// @f4 0x1402a1a00
namespace f4m_1402a1a00 {
unsigned int FUN_1402a1a00(void* self)
{
    return *(unsigned int*)((char*)self + 0x347150);
}
}   // namespace f4m_1402a1a00

// @f4 0x1402a1a10
namespace f4m_1402a1a10 {
extern char DAT_142c4bb83;
struct S_1402a1a10 { char pad0[0x1000]; void* p; };
void* FUN_1402a1a10(S_1402a1a10* self)
{
    return self->p ? self->p : (void*)&DAT_142c4bb83;
}
}   // namespace f4m_1402a1a10

// @f4 0x1402a1a30
namespace f4m_1402a1a30 {
// src: reasoned - true when the pointer the argument points at is not null.
bool FUN_1402a1a30(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace f4m_1402a1a30

// @f4 0x1402a1a40
namespace f4m_1402a1a40 {
struct Obj {
    char m_pad_0x0[0x347148];
    void* m_value;
};

void* FUN_1402a1a40(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a1a40

// @f4 0x1402a1a50
namespace f4m_1402a1a50 {
struct Obj {
    char m_pad_0x0[0x347128];
    void* m_value;
};

void* FUN_1402a1a50(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a1a50

// @f4 0x1402a1a60
namespace f4m_1402a1a60 {
struct RObj_1402a1a60 { void (**vt)(RObj_1402a1a60*); long ref; };
void FUN_1402a1a60(void* self, RObj_1402a1a60* o)
{
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace f4m_1402a1a60

// @f4 0x1402a1a80
namespace f4m_1402a1a80 {
struct Pool;
struct Block
{
    Block*& Next()
    {
        const size_t nextOffset = 0x80;
        return *reinterpret_cast<Block**>(reinterpret_cast<unsigned char*>(this) + nextOffset);
    }
};

struct BlockQueue
{
    Pool* pool;
    Block* head;
    Block** insertionLink;
    Block* last;
    Block* recycled;
    Block* readBlock;
    Block* nextReadBlock;
};

void FUN_141b14580(Pool* pool, Block* block);

void FUN_1402a1a80(BlockQueue* queue, bool release)
{
    Block*& head = queue->head;
    Block* removed = head;
    Block* next = removed->Next();
    if (removed == queue->last)
    {
        queue->insertionLink = &head;
        queue->readBlock = 0;
        queue->nextReadBlock = 0;
        queue->last = 0;
    }
    else
        queue->nextReadBlock = next;

    if (release)
    {
        FUN_141b14580(queue->pool, removed);
        head = next;
    }
    else
    {
        removed->Next() = queue->recycled;
        std::swap(head, next);
        queue->recycled = next;
    }
}
}   // namespace f4m_1402a1a80

// @f4 0x1402a1b00
namespace f4m_1402a1b00 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for NiPointer<BSSubIndexTriShape> (8 bytes, read from the page size).  src: reasoned
struct NiPointerBSSubIndexTriShapeItem {
    uint8_t bytes[0x8];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<NiPointerBSSubIndexTriShapeItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1402a1b00

// @f4 0x1402a1b80
namespace f4m_1402a1b80 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSDismember::DismembermentData (3436912 bytes, read from the page size).  src: reasoned
struct BSDismember_DismembermentDataItem {
    uint8_t bytes[0x347170];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSDismember_DismembermentDataItem, BSTObjectArenaScrapAlignAlloc<16>, 1>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1402a1b80

// @f4 0x1402a1c00
namespace f4m_1402a1c00 {
extern "C" void* FUN_141b13f70(void* allocator, uint32_t size, uint32_t alignment);

struct FUN_1402a1c00_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* FUN_1402a1c00(FUN_1402a1c00_Struct* self)
{
    uint64_t* node = reinterpret_cast<uint64_t*>(self->unk18);
    if (node == nullptr || self->unk28 == reinterpret_cast<uint64_t>(node) + 0x100)
    {
        uint64_t* next = reinterpret_cast<uint64_t*>(self->unk20);
        if (next != nullptr)
        {
            self->unk20 = next[0x100 / 8];
        }
        else
        {
            next = reinterpret_cast<uint64_t*>(FUN_141b13f70(reinterpret_cast<void*>(self->unk00), 0x108, 0x10));
        }
        if (next != nullptr)
        {
            uint64_t* link = next + 0x100 / 8;
            *link = 0;
            *reinterpret_cast<uint64_t**>(self->unk10) = next;
            self->unk10 = reinterpret_cast<uint64_t>(link);
        }
        self->unk18 = reinterpret_cast<uint64_t>(next);
        self->unk28 = reinterpret_cast<uint64_t>(next);
        if (self->unk30 == 0)
        {
            self->unk30 = reinterpret_cast<uint64_t>(next);
        }
    }
    uint64_t* result = reinterpret_cast<uint64_t*>(self->unk28);
    ++self->unk38;
    self->unk28 = reinterpret_cast<uint64_t>(result + 1);
    return result;
}
}   // namespace f4m_1402a1c00

// @f4 0x1402a1c90
namespace f4m_1402a1c90 {
struct ScrapHeap;
void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, size_t alignment);

struct WorkRecord
{
    uint8_t storage[0x347170];
};

struct WorkBlock
{
    WorkRecord record;
    WorkBlock* next;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    WorkRecord* FUN_1402a1c90();
};

WorkRecord* WorkRecordPool::FUN_1402a1c90()
{
    if (!currentBlock || nextRecord == &currentBlock->record + 1)
    {
        WorkBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<WorkBlock*>(FUN_141b13f70(heap, sizeof(WorkBlock), 16));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        currentBlock = block;
        nextRecord = reinterpret_cast<WorkRecord*>(block);
        if (!firstRecord)
            firstRecord = nextRecord;
    }

    WorkRecord* result = nextRecord;
    ++recordCount;
    nextRecord = reinterpret_cast<WorkRecord*>(reinterpret_cast<uintptr_t>(result) + sizeof(WorkRecord));
    return result;
}
}   // namespace f4m_1402a1c90

// @f4 0x1402a1d30
namespace f4m_1402a1d30 {
class BSString
{
public:
	int Format(char* apFormat, char* apArgs);
};

int FUN_1402a1d30(BSString* apThis, char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	return apThis->Format(apFormat, kArgs);
}
}   // namespace f4m_1402a1d30

// @f4 0x1402a1d60
namespace f4m_1402a1d60 {
struct _1402a1d60_StaticString {
    char buf[0x1000];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_1402a1d60(const char* src, size_t maxLen);
};


bool _1402a1d60_StaticString::Set_1402a1d60(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x1000;
        if (maxLen > 0x1000) {
            maxLen = 0x1000;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_1402a1d60

// @f4 0x1402a1fc0
namespace f4m_1402a1fc0 {
// A string with 0x1000 bytes of inline storage followed by the active data pointer, its length and its
// capacity.  src: reasoned name
class BSString {
public:
    char inlineBuffer[0x1000];
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSString()
        : data(NULL)
        , length(0)
        , capacity(0)
    {
    }

    __forceinline bool Set(const char* src, size_t count = 0)
    {
        size_t len = src ? strlen(src) : 0;
        size_t needed = (count ? count : len) + 1;
        if (needed > capacity) {
            data = inlineBuffer;
            capacity = 0x1000;
            if (needed > 0x1000)
                needed = 0x1000;
        }
        if (needed <= len)
            len = needed - 1;
        if (!data)
            return len != 0;
        if (!src) {
            if (needed)
                *data = 0;
            length = 0;
        } else {
            uint16_t newLength;
            if (capacity >= 1) {
                size_t n = capacity < len ? capacity : len;
                if (src + len > data && data + n > src)
                    memmove_s(data, n, src, len);
                else
                    memcpy_s(data, n, src, len);
                data[len] = 0;
                newLength = (uint16_t)(len <= 0xFFFF ? len : 0xFFFF);
            } else {
                newLength = 0;
            }
            length = newLength;
        }
        return len != 0;
    }

    int Format(char* format, va_list args);
};

// Formats into a scratch buffer, then hands the text to the inline string.
int BSString::Format(char* format, va_list args)
{
    char buffer[0x1000];
    if (strlen(format) > 0x1000)
        format[0xFFF] = 0;
    int result = vsprintf_s(buffer, 0x1000, format, args);
    Set(buffer);
    return result;
}
}   // namespace f4m_1402a1fc0
