// src/f4staging/f4blk_141db0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141dbf010
namespace f4m_141dbf010 {
class hkVector4f { public: __m128 m_quad; hkVector4f() {} hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {} };
class bhkCollisionQueryRequest {
public:
    hkVector4f From, To, Vec;
    unsigned __int64 CustomCollideLayers;
    const void* spShape;
    unsigned uiFilter, uiFlags, uiResultIdx;
    bhkCollisionQueryRequest(const hkVector4f&, const hkVector4f&, float, unsigned, unsigned char);
};
// src: PC_PDB_2019 0x141dbf010
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hkVector4f& start, const hkVector4f& end, float radius, unsigned filter, unsigned char resultCount)
    : From(start), To(end), CustomCollideLayers(0), spShape(0), uiFilter(filter), uiFlags(2), uiResultIdx(~0u)
{
    uiFlags &= ~0xff00u;
    uiFlags |= (unsigned(resultCount) | 0x100u) << 8;
    if (_mm_movemask_ps(_mm_cmpneq_ps(start.m_quad, end.m_quad)) & 7) {
        __m128 radii = _mm_set1_ps(radius);
        To.m_quad = _mm_shuffle_ps(To.m_quad, _mm_unpackhi_ps(To.m_quad, radii), 0xc4);
    } else {
        To.m_quad = _mm_set_ps(0, 0, 0, radius);
    }
}
}   // namespace f4m_141dbf010

// @f4 0x141dbf500
namespace f4m_141dbf500 {
struct Item_141dbf500 {
    char unused0[0x58];
    uint32_t active;
    char unused5c[4];
};

struct Array_141dbf500 {
    Item_141dbf500* data;
    uint32_t count;
};

// Answers whether any item of the array is active (+0x58).
bool FUN_141dbf500(const Array_141dbf500* array)
{
    bool found = false;
    if (array->count && array->data) {
        for (uint32_t i = 0; i < array->count && !found; ++i) {
            found = array->data[i].active != 0;
        }
    }
    return found;
}
}   // namespace f4m_141dbf500

// @f4 0x141dbf540
namespace f4m_141dbf540 {
struct CountedItem_141dbf540
{
    char pad00[0x58];
    uint32_t flag;              
    char pad5c[0x60 - 0x5c];
};

struct CountedArray_141dbf540
{
    CountedItem_141dbf540* items;
    uint32_t count;
};

int FUN_141dbf540(CountedArray_141dbf540* array)
{
    int result = 0;
    uint32_t count = array->count;
    if (count == 0)
        return result;
    CountedItem_141dbf540* item = array->items;
    if (item == 0)
        return result;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item->flag != 0)
            ++result;
        item = (CountedItem_141dbf540*)((char*)item + 0x60);
    }
    return result;
}
}   // namespace f4m_141dbf540

// @f4 0x141dbf580
namespace f4m_141dbf580 {
struct hknpCollisionResult
{
	char pad00[0x58];
	unsigned int uiHitBody;
	char pad5C[4];
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset();
	virtual void unk10();
	virtual void addHit(const hknpCollisionResult& arResult);
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
};

enum bhkCollisionQueryType {};

struct bhkCollisionQueryResult
{
	bool FillCollector(hknpAllHitsCollector& arHitCollector) const;

	const hknpCollisionResult* pCollisionResultA;
	unsigned int uiResultSize;
	bhkCollisionQueryType eQueryType;
};

// src: PC_PDB_2019 0x141dbf580
bool bhkCollisionQueryResult::FillCollector(hknpAllHitsCollector& arHitCollector) const
{
	bool bResult = false;
	if (pCollisionResultA)
	{
		unsigned int uiHits = 0;
		if (uiResultSize)
		{
			for (unsigned int i = 0; i < uiResultSize; ++i)
			{
				if (pCollisionResultA[i].uiHitBody != 0)
					++uiHits;
			}
		}
		for (unsigned int i = 0; i < uiHits; ++i)
			arHitCollector.addHit(pCollisionResultA[i]);
		bResult = true;
	}
	return bResult;
}
}   // namespace f4m_141dbf580

// @f4 0x141dbf620
namespace f4m_141dbf620 {
// src: PC_PDB_2019 0x141dbf620

struct hknpCollisionResult
{
    unsigned char   m_data[0x58];
    unsigned int    m_flags;
    unsigned char   m_tail[4];
};

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual int getNumHits() const;
    virtual void addHit(const hknpCollisionResult& arHit);
};

struct bhkCollisionQueryResult
{
    const hknpCollisionResult*  pCollisionResultA;
    unsigned int                uiResultSize;
    unsigned int                eQueryType;

    bool FillCollector(hknpClosestHitCollector& arHitCollector) const;
};

bool bhkCollisionQueryResult::FillCollector(hknpClosestHitCollector& arHitCollector) const
{
    if (pCollisionResultA)
    {
        unsigned int uiHits = 0;
        const hknpCollisionResult* pResult = pCollisionResultA;
        size_t i = uiResultSize;
        if (uiResultSize)
        {
            do
            {
                if (pResult->m_flags)
                    ++uiHits;
                ++pResult;
            } while (--i);
        }

        if (uiHits)
            arHitCollector.addHit(*pCollisionResultA);

        return true;
    }
    return false;
}
}   // namespace f4m_141dbf620

// @f4 0x141dbf680
namespace f4m_141dbf680 {
// src: PC_PDB_2019 0x141dbf680
class hkMemoryAllocator {};

struct hknpCollisionFilter {
    void* vtable;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessScope {
    hknpThreadSafetyCheck* pCheck;
    explicit ReadAccessScope(hknpThreadSafetyCheck& check) : pCheck(&check) { pCheck->acquireReadAccess(); }
    ~ReadAccessScope() { pCheck->releaseReadAccess(); }
};

struct hknpWorld {
    uint64_t reserved0[0x5e8 / 8];
    hknpCollisionFilter* m_collisionFilter;
};

struct hknpBSWorld {
    uint64_t reserved0[0x150 / 8];
    hknpWorld* m_world;
    uint64_t reserved1[(0x690 - 0x158) / 8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct bhkWorld {
    uint64_t reserved0[0x60 / 8];
    hknpBSWorld* spWorldNP;
};

struct hknpQueryFilterData {
    uint32_t m_filterInfo;
    uint32_t m_extra;
    uint64_t m_rest;
};

struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct bhkCollisionQueryRequest {
    uint64_t reserved0[6];
    uint64_t CustomCollideLayers;
};

struct hknpBSCustomCollisionFilter {
    volatile void* vtable;
    volatile uint32_t m_filterInfo;
    volatile uint32_t reserved0;
    volatile unsigned char m_queryType;
    volatile unsigned char reserved1[7];
    volatile uint64_t m_collideLayers;
    volatile uint32_t m_customFilterInfo;
    volatile unsigned char m_flag;
    volatile unsigned char reserved2[3];
};

template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacity;
    T* m_localMemory;
    int m_initialCapacity;
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

extern "C" {
extern char DAT_142c4cf58[];
extern hkMemoryAllocator DAT_14382a4d0;
extern uint32_t DAT_142e3ec9c;
}

void FUN_141dbf680(hknpCollisionQuery& arCollisionQuery,
                   const bhkCollisionQueryRequest& arQueryRequest,
                   const bhkWorld& arWorld,
                   hkLocalArray<hknpBSCustomCollisionFilter>& arCustomCollisionFilterA)
{
    if (arQueryRequest.CustomCollideLayers == 0)
    {
        hknpBSWorld* pWorldNP = arWorld.spWorldNP;
        hknpCollisionFilter* pFilter;
        {
            ReadAccessScope scope(pWorldNP->m_threadSafetyCheck);
            pFilter = pWorldNP->m_world->m_collisionFilter;
        }
        arCollisionQuery.m_filter = pFilter;
        return;
    }

    if (arCustomCollisionFilterA.m_size == (arCustomCollisionFilterA.m_capacity & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, &arCustomCollisionFilterA,
                                  sizeof(hknpBSCustomCollisionFilter));

    hknpBSCustomCollisionFilter* pDefault =
        &arCustomCollisionFilterA.m_data[arCustomCollisionFilterA.m_size];
    if (pDefault)
    {
        pDefault->m_filterInfo = 0xffff0001;
        pDefault->m_queryType = 4;
        pDefault->vtable = DAT_142c4cf58;
        pDefault->m_collideLayers = 0;
        pDefault->m_customFilterInfo = 0;
        pDefault->m_flag = 0;
    }

    hknpBSCustomCollisionFilter* pFilter =
        &arCustomCollisionFilterA.m_data[arCustomCollisionFilterA.m_size];
    arCustomCollisionFilterA.m_size = arCustomCollisionFilterA.m_size + 1;
    const uint64_t layers = arQueryRequest.CustomCollideLayers;
    pFilter->m_customFilterInfo = 0;
    pFilter->m_collideLayers = layers;
    pFilter->m_queryType = 4;
    pFilter->m_flag = 0;
    pFilter->m_customFilterInfo = arCollisionQuery.m_filterData.m_extra;
    uint32_t newExtra = DAT_142e3ec9c;
    arCollisionQuery.m_filter = reinterpret_cast<hknpCollisionFilter*>(pFilter);
    arCollisionQuery.m_filterData.m_extra = newExtra;
}
}   // namespace f4m_141dbf680

// @f4 0x141dbf9e0
namespace f4m_141dbf9e0 {
// Stand-in for hknpBSCustomCollisionFilter: a vtable pointer followed by the
// remaining fields of the 40-byte object.
struct CollisionFilter {
    virtual ~CollisionFilter() {}

    unsigned char data[32];
};

void FUN_141dbf9e0(CollisionFilter* t, int n) {
    for (int i = n - 1; i >= 0; --i) {
        (t[i].~CollisionFilter)();
    }
}
}   // namespace f4m_141dbf9e0

// @f4 0x141dbfa60
namespace f4m_141dbfa60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hknpShape;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpShape** hkAllocateStack<hknpShape*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpShape*>(numElements);
}
}   // namespace f4m_141dbfa60

// @f4 0x141dbfab0
namespace f4m_141dbfab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct ScratchHeap_141dbfab0
{
    char pad00[0x10];
    int limit;              // 0x10
    char* cursor;           // 0x18
    char* end;              // 0x20
};

void* FUN_141506f20(ScratchHeap_141dbfab0* heap, int size);

void* FUN_141dbfab0(int count)
{
    ScratchHeap_141dbfab0* heap = (ScratchHeap_141dbfab0*)TlsGetValue(DAT_145b02960);
    int bytes = (count * 0x38 + 0x7f) & ~0x7f;
    char* mem = heap->cursor;
    char* newCursor = mem + bytes;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        heap->cursor = newCursor;
        return mem;
    }
    return FUN_141506f20(heap, bytes);
}
}   // namespace f4m_141dbfab0

// @f4 0x141dbfb00
namespace f4m_141dbfb00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hknpRayCastQuery {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpRayCastQuery* hkAllocateStack<hknpRayCastQuery>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpRayCastQuery>(numElements);
}
}   // namespace f4m_141dbfb00

// @f4 0x141dbfb50
namespace f4m_141dbfb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

// The per-thread scrap heap: the size threshold, the bump pointer and the
// end of the current block.  src: reasoned name (ScrapHeap)
struct ScrapHeap
{
    uint8_t m_auGap00[0x10];  // 0x00
    int32_t m_iThreshold;     // 0x10
    uint8_t m_auGap14[4];     // 0x14
    char* m_pBump;            // 0x18
    char* m_pEnd;             // 0x20
};

extern "C" void* FUN_141506f20(ScrapHeap* heap, int32_t size);

// Allocates a run of 128-byte units from the thread's scrap heap; asks the
// heap to grow when the run is too large or does not fit.  src: reasoned name
void* ScrapHeap_Allocate(int32_t aCount)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);

    int32_t size = (aCount * 128 + 0x7f) & ~0x7f;

    char* pOld = heap->m_pBump;
    char* pNew = pOld + size;
    if (size > heap->m_iThreshold || pNew > heap->m_pEnd)
        return FUN_141506f20(heap, size);

    heap->m_pBump = pNew;
    return pOld;
}
}   // namespace f4m_141dbfb50

// @f4 0x141dbfba0
namespace f4m_141dbfba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkRotationf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkRotationf* hkAllocateStack<hkRotationf>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkRotationf>(numElements);
}
}   // namespace f4m_141dbfba0

// @f4 0x141dbfbf0
namespace f4m_141dbfbf0 {
// TLS index of the per-thread scratch arena.  src: shared symbol map (DAT_145b02960).
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Grows the thread-local arena when a request does not fit.  src: callee address.
void* FUN_141506f20(void* arena, int bytes);

// Per-thread scratch arena header.
struct ThreadScratchArena {
    uint64_t unk00;    // +0x00
    uint64_t unk08;    // +0x08
    int limit;         // +0x10  largest request served directly from the arena
    int unk14;         // +0x14
    char* cur;         // +0x18  next free address
    char* end;         // +0x20  end of the arena
};

// Allocates a scratch block from the caller's thread-local arena.  src: reasoned name.
void* FUN_141dbfbf0(int count)
{
    ThreadScratchArena* arena = (ThreadScratchArena*)TlsGetValue(DAT_145b02960);
    int bytes = count * 64;
    bytes += 0x7f;
    bytes &= ~0x7f;
    char* old = arena->cur;
    char* next = old + bytes;
    if (bytes > arena->limit || (uintptr_t)next > (uintptr_t)arena->end)
        return FUN_141506f20(arena, bytes);
    arena->cur = next;
    return old;
}
}   // namespace f4m_141dbfbf0

// @f4 0x141dbfc40
namespace f4m_141dbfc40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpBSCustomCollisionFilter* hkAllocateStack<hknpBSCustomCollisionFilter>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpBSCustomCollisionFilter>(numElements);
}
}   // namespace f4m_141dbfc40

// @f4 0x141dbfc90
namespace f4m_141dbfc90 {
extern "C" DWORD DAT_145b02960;

class hknpShape;

class hkLifoAllocator
{
public:
    void blockFree(void* p, int numBytes)
    {
        int aligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_current && m_first != p)
        {
            m_current = (char*)p;
        }
        else
        {
            slowBlockFree(p, aligned);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
    char* m_first;
};

// src: PC_PDB_2019 0x141dbfc90
template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
    int numBytes = (int(n * sizeof(T)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    allocator->blockFree(ptr, numBytes);
}

template void hkDeallocateStack<hknpShape const*>(hknpShape const**, int);
}   // namespace f4m_141dbfc90

// @f4 0x141dbfd00
namespace f4m_141dbfd00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hknpClosestPointsQuery {
    uint8_t data[56];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpClosestPointsQuery>(hknpClosestPointsQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpClosestPointsQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfd00

// @f4 0x141dbfd70
namespace f4m_141dbfd70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hknpRayCastQuery {
    uint8_t data[96];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpRayCastQuery>(hknpRayCastQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpRayCastQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfd70

// @f4 0x141dbfde0
namespace f4m_141dbfde0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hknpShapeCastQuery {
    uint8_t data[128];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpShapeCastQuery>(hknpShapeCastQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpShapeCastQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfde0

// @f4 0x141dbfe50
namespace f4m_141dbfe50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hkRotationf {
    uint8_t data[48];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkRotationf>(hkRotationf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkRotationf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfe50

// @f4 0x141dbfec0
namespace f4m_141dbfec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hkTransformf {
    uint8_t data[64];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkTransformf>(hkTransformf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkTransformf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfec0

// @f4 0x141dbff30
namespace f4m_141dbff30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960; // hkMemoryRouter thread-local index

// The per-thread stack allocator, the first member of hkMemoryRouter.
struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void FUN_141507190(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: reasoned name (frees a stack block of 40-byte elements, rounded to 128 bytes, from the thread's LIFO allocator)
void hkDeallocateStack40(void* p, int numElements)
{
    int numBytes = (numElements * 40 + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(DAT_145b02960));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && static_cast<char*>(p) + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != p) {
        lifo->m_cur = p;
    } else {
        FUN_141507190(lifo, p, alignedBytes);
    }
}
}   // namespace f4m_141dbff30
