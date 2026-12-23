// src/f4staging/f4blk_141d20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include <new>
#include <emmintrin.h>

// @f4 0x141d2f000
namespace f4m_141d2f000 {
void FUN_141b10d00(void* apThis);

void** FUN_141d2f000(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141d2f000

// @f4 0x141d2f030
namespace f4m_141d2f030 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void FUN_141d30490(Object*, unsigned __int64, unsigned int);

Object* FUN_141d2f030(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_141d30490(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_141d2f030

// @f4 0x141d2f060
namespace f4m_141d2f060 {
uint64_t FUN_140c9ea80(uint64_t, uint64_t, uint32_t);

uint64_t FUN_141d2f060(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x88) = 0;
    FUN_140c9ea80(arg1, arg2, 0);
    return arg1;
}
}   // namespace f4m_141d2f060

// @f4 0x141d2f090
namespace f4m_141d2f090 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void FUN_141d30490(Object*, unsigned __int64, unsigned int);

Object* FUN_141d2f090(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_141d30490(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_141d2f090

// @f4 0x141d2f0c0
namespace f4m_141d2f0c0 {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
	unsigned int u88;
};

void FUN_140c9ea80(Object*, unsigned __int64, unsigned int);

Object* FUN_141d2f0c0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u80 = 0;
	apThis->u88 = 0;
	FUN_140c9ea80(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_141d2f0c0

// @f4 0x141d2f0f0
namespace f4m_141d2f0f0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141d2f0f0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141d2f0f0

// @f4 0x141d2f120
namespace f4m_141d2f120 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141d2f120(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141d2f120

// @f4 0x141d2f1e0
namespace f4m_141d2f1e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
};

extern void* DAT_142e19808[];
void FUN_141b965e0();

Object* FUN_141d2f1e0(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	FUN_141b965e0();
	apThis->u20 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142e19808;
	apThis->u18 = auiArg2;
	return apThis;
}
}   // namespace f4m_141d2f1e0

// @f4 0x141d2f2a0
namespace f4m_141d2f2a0 {
class BSTriShape;
class ScrapHeap;

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase();
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void* storage) const;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    unsigned int count;

    void FreeFrontPage(Page* page, Page* next)
    {
        if (page == tail) {
            write = 0;
            read = 0;
            tailLink = &head;
            tail = 0;
        } else {
            read = next->items;
        }
        this->Deallocate(page);
        head = next;
    }

public:
    ~BSTObjectArena();
};

// src: PC_PDB_2019 0x141d2f2a0
template <>
BSTObjectArena<BSTriShape*, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    while (count) {
        ++read;
        Page* page = head;
        Page** endLink = &page->next;
        if (read >= reinterpret_cast<BSTriShape**>(endLink))
            FreeFrontPage(page, *endLink);
        --count;
    }
    while (head) {
        Page* next = head->next;
        FreeFrontPage(head, next);
    }
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
    while (freePages) {
        Page* next = freePages->next;
        this->Deallocate(freePages);
        freePages = next;
    }
}
}   // namespace f4m_141d2f2a0

// @f4 0x141d2f3c0
namespace f4m_141d2f3c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141d2f3c0(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141d2f3c0

// @f4 0x141d2f3e0
namespace f4m_141d2f3e0 {
void FUN_141b10fc0(BSTArrayBase* base);

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { FUN_141b10fc0(this); }
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class NiParticlesData
{
public:
    struct SortData
    {
        ~SortData();

        float SortDir[4];
        BSScrapArray<unsigned short> usRenderOrderA;
        BSScrapArray<float> fDepthA;
    };
};

// src: PC_PDB_2019 0x141d2f3e0
NiParticlesData::SortData::~SortData()
{
}
}   // namespace f4m_141d2f3e0

// @f4 0x141d2f560
namespace f4m_141d2f560 {
void FUN_141d2f580(void* apThis);

void* FUN_141d2f560(void* apThis)
{
	FUN_141d2f580(apThis);
	return apThis;
}
}   // namespace f4m_141d2f560

// @f4 0x141d2f580
namespace f4m_141d2f580 {
extern "C" {
bool __fastcall FUN_140c9ea80(void* self, const char* str, size_t minSize);
}

struct BSStringT_141d2f580 {
    uint8_t kBuf[0x80];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_141d2f580& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141d2f580
BSStringT_141d2f580& BSStringT_141d2f580::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            FUN_140c9ea80(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            FUN_140c9ea80(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_141d2f580

// @f4 0x141d2f720
namespace f4m_141d2f720 {
// src: PDB 1.10.155

class BSTriShape;

extern "C" void* DAT_142c49db8[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_141d2f720 {
    void* vftable;
    BSScrapArrayAllocator* allocator;
    __forceinline LocalFunctor_141d2f720(BSScrapArrayAllocator* a) : vftable(DAT_142c49db8), allocator(a) {}
    __forceinline ~LocalFunctor_141d2f720() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_141d2f720(const T& item);
};

template <>
uint32_t BSTArray<BSTriShape*, BSScrapArrayAllocator>::Add_141d2f720(BSTriShape* const& item) {
    uint32_t idx;
    {
        LocalFunctor_141d2f720 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSTriShape*));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<BSTriShape**>(data) + idx) BSTriShape*(item);
    }
    return idx;
}
}   // namespace f4m_141d2f720

// @f4 0x141d2f790
namespace f4m_141d2f790 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* FUN_141d30400(TargetObject* object, SourceObject* source);

uint32_t FUN_141d2f790(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = FUN_141d30400(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_141d2f790

// @f4 0x141d2f7c0
namespace f4m_141d2f7c0 {
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()


class NiAVObject;

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int FUN_141d2f7c0()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::FUN_141d2f7c0();
}   // namespace f4m_141d2f7c0

// @f4 0x141d2fa40
namespace f4m_141d2fa40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141d2fa40(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141d2fa40

// @f4 0x141d2fab0
namespace f4m_141d2fab0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_141d2fab0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_141d2fab0

// @f4 0x141d2fc00
namespace f4m_141d2fc00 {
// FUN_141d2fc00: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_141d2fc00(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_141d2fc00(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141d2fc00

// @f4 0x141d2fec0
namespace f4m_141d2fec0 {
extern const __m128 DAT_142c49380;

inline __m128 cross3(__m128 lhs, __m128 rhs)
{
    __m128 lhsYZX = _mm_shuffle_ps(lhs, lhs, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsZXY = _mm_shuffle_ps(rhs, rhs, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 first = _mm_mul_ps(lhsYZX, rhsZXY);
    __m128 lhsZXY = _mm_shuffle_ps(lhsYZX, lhsYZX, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsYZX = _mm_shuffle_ps(rhsZXY, rhsZXY, _MM_SHUFFLE(3, 1, 0, 2));
    return _mm_and_ps(_mm_sub_ps(first, _mm_mul_ps(lhsZXY, rhsYZX)), DAT_142c49380);
}

inline __m128 dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

inline bool firstLaneSet(__m128 mask)
{
    return _mm_cvtsi128_si32(_mm_castps_si128(mask)) != 0;
}

inline __m128 either(__m128 a, __m128 b)
{
    return _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(a), _mm_castps_si128(b)));
}

// src: reasoned from the ray, triangle, barycentric coordinates and hit point
bool FUN_141d2fec0(const __m128& origin, const __m128& direction,
                          const __m128& v0, const __m128& v1, const __m128& v2,
                          bool cullBackFaces, __m128& hit, float& distance,
                          float& baryU, float& baryV)
{
    __m128 edge1 = _mm_sub_ps(v1, v0);
    __m128 edge2 = _mm_sub_ps(v2, v0);
    __m128 p = cross3(direction, edge2);
    __m128 det = dot3(edge1, p);
    __m128 zero = _mm_setzero_ps();
    __m128 u, v, t;
    if (_mm_cvtss_f32(det) >= 0.00001f) {
        __m128 s = _mm_sub_ps(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmplt_ps(u, zero), _mm_cmplt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmplt_ps(v, zero), _mm_cmpgt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmplt_ps(t, zero)))
            return false;
    } else if (!(_mm_cvtss_f32(det) > -0.00001f) && !cullBackFaces) {
        __m128 s = _mm_sub_ps(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmpgt_ps(u, zero), _mm_cmpgt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmpgt_ps(v, zero), _mm_cmplt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmpgt_ps(t, zero)))
            return false;
    } else {
        return false;
    }
    __m128 inverse = _mm_div_ps(_mm_set1_ps(1.0f), det);
    t = _mm_mul_ps(t, inverse);
    baryU = _mm_cvtss_f32(_mm_mul_ps(u, inverse));
    baryV = _mm_cvtss_f32(_mm_mul_ps(v, inverse));
    distance = _mm_cvtss_f32(t);
    hit = _mm_add_ps(_mm_mul_ps(direction, _mm_shuffle_ps(t, t, 0)), origin);
    return true;
}
}   // namespace f4m_141d2fec0
