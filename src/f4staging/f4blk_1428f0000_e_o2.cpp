// src/f4staging/f4blk_1428f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1428fe4b0
namespace f4m_1428fe4b0 {
struct PositionHolder
{
    uint32_t unk00;
    int position;   // 0x04
};

struct PositionScope
{
    uint64_t unk00;
    PositionHolder* holder;   // 0x08
    int savedPosition;        // 0x10
};

// Prepares an unused scope: no holder and no saved position.
PositionScope* FUN_1428fe4b0(PositionScope* scope)
{
    scope->holder = NULL;
    scope->savedPosition = -1;
    return scope;
}
}   // namespace f4m_1428fe4b0

// @f4 0x1428fe4d0
namespace f4m_1428fe4d0 {
// src: reasoned names (neither class is named by RTTI or strings). WriteBackListOwner1428fe4d0 is the
// constructor counterpart to WriteBackListOwner1428fea30 (destructor at 0x1428fea30) in the Umbra region:
// it initializes the owner pointer, count, load factor, and two 0x18-byte write-back entries at +0x18
// (element constructor 0x1428fe4b0, element destructor 0x1428fea10), then clears the first entry's link.

namespace FUN_1428fe4b0 {
struct Base
{
    void* unk00;          // +0x00
    void* entry;          // +0x08: target record whose dword at +0x04 is restored on destruction
    uint32_t savedValue;  // +0x10
    uint32_t unk14;       // +0x14
    Base();
};
} // namespace FUN_1428fe4b0

namespace FUN_1428fea10 {
struct Entry : public FUN_1428fe4b0::Base
{
    using FUN_1428fe4b0::Base::Base;
    ~Entry();
};
} // namespace FUN_1428fea10

typedef FUN_1428fea10::Entry WriteBackEntry1428fe4d0;
typedef void (*WriteBackEntryOp1428fe4d0)(WriteBackEntry1428fe4d0*);
extern void DAT_1428fe4b0(WriteBackEntry1428fe4d0*);
extern void DAT_1428fea10(WriteBackEntry1428fe4d0*);
extern void FUN_142937244(WriteBackEntry1428fe4d0*, size_t, int, WriteBackEntryOp1428fe4d0, WriteBackEntryOp1428fe4d0);

struct WriteBackListOwner1428fe4d0
{
    void* owner;                        // +0x00
    uint64_t count;                     // +0x08
    float loadFactor;                   // +0x10
    WriteBackEntry1428fe4d0 entries[2];  // +0x18

    WriteBackListOwner1428fe4d0(void* initialOwner);
    inline void ClearPendingEntry(WriteBackEntry1428fe4d0* entry);
};

// Q14: ClearPendingEntry is defined inline below the constructor so the front-end lays out the exception
// frame and unwind state for `entries` before the optimizer inlines and folds away the null branch,
// matching the original's EH state store, post-call nop, and omitted `this` home store.
WriteBackListOwner1428fe4d0::WriteBackListOwner1428fe4d0(void* initialOwner)
    : owner(initialOwner)
    , count(0)
    , loadFactor(1.0f)
{
    entries[0].unk00 = 0;
    ClearPendingEntry(0);
}

inline void WriteBackListOwner1428fe4d0::ClearPendingEntry(WriteBackEntry1428fe4d0* entry)
{
    if (entry)
        DAT_1428fea10(entry);
}
}   // namespace f4m_1428fe4d0

// @f4 0x1428fe6d0
namespace f4m_1428fe6d0 {
struct RenderStateBlock {
    RenderStateBlock& operator=(const RenderStateBlock&);
};

namespace Umbra
{
    template <typename T>
    inline T* alignPointer(T* pointer, uintptr_t alignment) // src: reasoned
    {
        if (!pointer)
            return nullptr;
        return reinterpret_cast<T*>((reinterpret_cast<uintptr_t>(pointer) + alignment - 1) & ~(alignment - 1));
    }

    struct QueryLimits // src: PDB 1.10.155
    {
        unsigned char pad_0000[0x40];
        int objectCount;
        unsigned char pad_0044[0x38];
        int clusterCount;
    };

    struct QueryData // src: PDB 1.10.155
    {
        QueryLimits* limits;
    };

    class StackAlloc // src: reasoned
    {
    public:
        void* allocate(unsigned __int64 size, const char* tag);
        unsigned char pad_0000[0x28];
    };

    struct QueryContext // src: PDB 1.10.155
    {
        QueryData* queryData;
        StackAlloc allocator;
        StackAlloc& stackAllocator() { return allocator; }
        int queryStatus;
        unsigned int error;
    };

    // RenderStateBlock names the assignment operator for the transform state.
    struct Transformer : public RenderStateBlock
    {
        unsigned char pad_0000[0x590];
        void* linkedState;
        uint8_t active;
        unsigned char pad_0599[3];
        unsigned int linkedCount;
        unsigned char storage[1];
    };

    struct ExcludedIndices // src: reasoned
    {
        int* items;
    };

    struct VisibilityArray // src: reasoned
    {
        void* items;
        int count;
        int reservedCount;
    };

    struct Visibility // src: PDB 1.10.155
    {
        VisibilityArray* firstArray;
        VisibilityArray* secondArray;
        Transformer* storedTransformer;
        ExcludedIndices* excludedIndices;
        Transformer* linkedTransformer;
        void* optionalMask;
        uint32_t* visibilityMask;
        void* portalMask;
    };

    struct MaskWordCount
    {
        int value;
    };

    struct MaskSize // src: reasoned count and flags pair
    {
        MaskSize(unsigned int count = 0) : count(count), flags(0) {}
        unsigned int count;
        unsigned int flags;
        MaskSize(const MaskSize& o) : count(o.count), flags(o.flags) {}
    };

    struct MaskInfo // src: reasoned pointer and size layout
    {
        MaskInfo() : data(nullptr) { size.count = 0; size.flags = 0; }
        MaskInfo(void* data, const MaskSize& size) : data(data), size(size) {}
        void* data;
        MaskSize size;
    };

    struct AllocatedBits // src: reasoned
    {
        int wordCount;
        uint32_t* words() { return reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + 0x10); }
    };

    struct VisibilityResult
    {
        QueryContext* queryContext;
        VisibilityArray* firstArray;
        VisibilityArray* secondArray;
        uint32_t* visibilityBits;
        uint32_t* visibilityMask;
        uint32_t* portalBits;
        Transformer* transformer;
        void* linkedState;
        unsigned int linkedCount;
        MaskInfo optionalMaskInfo;
        MaskInfo portalMaskInfo;
        void* extraData;

        VisibilityResult(QueryContext& queryContext, Visibility& visibility,
            Transformer& transformer, bool includeTransform, ...);
    };
}


int FUN_1428aec60(Umbra::ExcludedIndices* userList, bool includeReserved);

static_assert(offsetof(Umbra::VisibilityResult,visibilityBits)==0x18, "visibility bits");
static_assert(offsetof(Umbra::VisibilityResult,portalBits)==0x28, "portal bits");
static_assert(offsetof(Umbra::VisibilityResult,extraData)==0x68, "last field");
static_assert(offsetof(Umbra::VisibilityResult,optionalMaskInfo)==0x48, "optional mask");
static_assert(offsetof(Umbra::VisibilityResult,portalMaskInfo)==0x58, "portal mask");
// src: reasoned from object and cluster visibility masks and stored transform state
Umbra::VisibilityResult::VisibilityResult(Umbra::QueryContext& queryContext,
    Umbra::Visibility& visibility, Umbra::Transformer& transformer,
    bool includeTransform, ...)
    : queryContext(&queryContext)
{

    const Umbra::Visibility* alignedVisibility = Umbra::alignPointer(&visibility, 8);
    this->firstArray = Umbra::alignPointer(alignedVisibility->firstArray, 8);
    this->secondArray = Umbra::alignPointer(alignedVisibility->secondArray, 8);

    this->visibilityBits = nullptr;
    this->visibilityMask = nullptr;
    this->portalBits = nullptr;
    this->transformer = nullptr;
    this->linkedState = nullptr;
    this->linkedCount = 0;
    this->extraData = nullptr;

    if (alignedVisibility->linkedTransformer != nullptr
        && alignedVisibility->linkedTransformer == alignedVisibility->storedTransformer)
    {
        queryContext.error = 3;
        return;
    }

    if (alignedVisibility->visibilityMask)
    {
        this->visibilityMask = alignedVisibility->visibilityMask;
        Umbra::MaskWordCount maskWords = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
        memset((this->visibilityMask), 0, __int64(maskWords.value) * 4);
    }

    if (this->firstArray != nullptr || this->visibilityMask != nullptr)
    {
        // Q14: Keep the allocation length separate from the count in the array prefix.
        Umbra::MaskWordCount wordCount = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
        const int numItems = this->queryContext->queryData->limits->objectCount;
        Umbra::AllocatedBits* allocated = static_cast<Umbra::AllocatedBits*>(
            this->queryContext->stackAllocator().allocate(
                4LL * ((numItems + 31) >> 5) + 16, nullptr));
        allocated->wordCount = wordCount.value;
        this->visibilityBits = allocated->words();

        Umbra::ExcludedIndices* excluded = alignedVisibility->excludedIndices;
        if (excluded != nullptr)
        {
            excluded = reinterpret_cast<Umbra::ExcludedIndices*>(
                (reinterpret_cast<uintptr_t>(excluded) + 7) & ~uintptr_t(7));
            Umbra::MaskWordCount excludedWords = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
            memset((this->visibilityBits), 255, __int64(excludedWords.value) * 4);
            int index = 0;
            if (FUN_1428aec60(excluded, true) > 0)
            {
                do
                {
                    const long long excludedIndex = excluded->items[index];
                    ++index;
                    uint32_t* bits = this->visibilityBits;
                    const long long word = excludedIndex >> 5;
                    const unsigned int mask = ~(1u << (static_cast<int>(excludedIndex) & 31));
                    bits[word] &= mask;
                    bits[word] &= mask;
                }
                while (index < FUN_1428aec60(excluded, true));
            }
        }
        else
        {
            Umbra::MaskWordCount clearedWords = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
            memset((this->visibilityBits), 0, __int64(clearedWords.value) * 4);
        }

        if (this->firstArray != nullptr)
        {
            this->firstArray->reservedCount = 0;
        }

        if (alignedVisibility->optionalMask)
        {
            this->optionalMaskInfo = Umbra::MaskInfo(alignedVisibility->optionalMask,
                Umbra::MaskSize(this->queryContext->queryData->limits->objectCount));
        }

        if (alignedVisibility->portalMask)
        {
            this->portalMaskInfo = Umbra::MaskInfo(alignedVisibility->portalMask,
                Umbra::MaskSize(this->firstArray->count));
        }
    }

    if (this->secondArray != nullptr)
    {
        // Q14: Keep the allocation length separate from the count in the array prefix.
        Umbra::MaskWordCount portalWordCount = { (this->queryContext->queryData->limits->clusterCount + 31) >> 5 };
        const int numItems = this->queryContext->queryData->limits->clusterCount;
        Umbra::AllocatedBits* allocated = static_cast<Umbra::AllocatedBits*>(
            this->queryContext->stackAllocator().allocate(
                4LL * ((numItems + 31) >> 5) + 16, nullptr));
        allocated->wordCount = portalWordCount.value;
        this->portalBits = allocated->words();
        Umbra::MaskWordCount portalWords = { (this->queryContext->queryData->limits->clusterCount + 31) >> 5 };
        memset((this->portalBits), 0, __int64(portalWords.value) * 4);
        this->secondArray->reservedCount = 0;
    }

    if (alignedVisibility->storedTransformer != nullptr)
    {
        Umbra::Transformer* aligned = reinterpret_cast<Umbra::Transformer*>(
            (reinterpret_cast<uintptr_t>(alignedVisibility->storedTransformer) + 15) & ~uintptr_t(15));
        this->transformer = aligned;
        void* linkedTarget = includeTransform ? aligned->storage : nullptr;
        aligned->active = 1;
        static_cast<RenderStateBlock&>(*aligned) = transformer;
        aligned->linkedState = linkedTarget;
        aligned->linkedCount = 0;
    }

    if (alignedVisibility->linkedTransformer != nullptr)
    {
        Umbra::Transformer* linked = reinterpret_cast<Umbra::Transformer*>(
            (reinterpret_cast<uintptr_t>(alignedVisibility->linkedTransformer) + 15) & ~uintptr_t(15));
        if (linked->active)
        {
            this->linkedState = linked->linkedState;
            this->linkedCount = linked->linkedCount;
        }
    }
}
}   // namespace f4m_1428fe6d0

// @f4 0x1428fea10
namespace f4m_1428fea10 {
struct PositionHolder
{
    uint32_t unk00;
    int position;   // 0x04
};

struct PositionScope
{
    uint64_t unk00;
    PositionHolder* holder;   // 0x08
    int savedPosition;        // 0x10
};

// Ends a scope: puts the saved position back into its holder.
void FUN_1428fea10(PositionScope* scope)
{
    if (scope->holder)
        scope->holder->position = scope->savedPosition;
}
}   // namespace f4m_1428fea10

// @f4 0x1428fea30
namespace f4m_1428fea30 {
// src: reasoned names: neither class is named by RTTI or by a string, so both are stand-ins. The owner holds a
// two-entry array (0x18 bytes each) whose element destructor at 0x1428fea10 undoes a registered write-back. That
// destructor has no name of its own, so its stand-in type carries the function's placeholder name: the eh vector
// destructor iterator is handed the element's destructor and so binds to that address.
struct WriteBack_FUN_1428fea10
{
    void* unk00;                 // +0x00
    void* entry;                 // +0x08: the record whose value at +0x04 is restored
    uint32_t savedValue;         // +0x10
    uint32_t unk14;
    ~WriteBack_FUN_1428fea10();  // 0x1428fea10: if (entry) entry->[0x04] = savedValue
};

// A list entry taken out and held for the scope: destroyed when the scope ends, if one was taken.
struct HeldEntry1428fea30
{
    WriteBack_FUN_1428fea10* entry;
    inline ~HeldEntry1428fea30();
};

// Owner of the two-entry write-back list.
struct WriteBackListOwner1428fea30
{
    void* unk00;
    void* unk08;
    void* unk10;
    WriteBack_FUN_1428fea10 entries[2];   // +0x18
    ~WriteBackListOwner1428fea30();
};

// Destroys the list through the eh vector destructor iterator (two elements of 0x18 bytes).
// Q14: the scope object is what leaves the compiled destructor its exception frame (the state variable and an
// unwind entry for the list) while no other code remains: the scope object's destructor is defined below, so the
// frame is laid out first and its call then folds away, as in the original.
WriteBackListOwner1428fea30::~WriteBackListOwner1428fea30()
{
    HeldEntry1428fea30 held;
    held.entry = 0;
}

HeldEntry1428fea30::~HeldEntry1428fea30()
{
    if (entry)
        entry->~WriteBack_FUN_1428fea10();
}
}   // namespace f4m_1428fea30

// @f4 0x1428fea60
namespace f4m_1428fea60 {
// src: Umbra stack buffer reset; reconstructed from disassembly.

namespace Umbra {
class StackAlloc {
public:
    void deallocate(void* ptr);
};
}

struct UmbraAlloc {
    char pad0[8];
    Umbra::StackAlloc m_stack;
    char pad1[0x28];
    int m_flags;
};

struct UmbraBuffer {
    char pad0[8];
    int m_size;
    int m_capacity;
};

struct VisibilityState {
    UmbraAlloc* m_alloc;
    UmbraBuffer* m_earlier0;
    UmbraBuffer* m_earlier1;
    void* m_buf0;
    void* m_pad20;
    void* m_buf1;
    void* m_buf2;
    char pad38[0x30];
    void* m_scratch;
};

void FUN_1428fea60(VisibilityState* state)
{
    if (state->m_scratch) {
        memcpy(state->m_scratch, state->m_buf2, 0x5a0);
        if (state->m_buf2) {
            state->m_alloc->m_stack.deallocate(state->m_buf2);
        }
    }
    if (state->m_buf1) {
        state->m_alloc->m_stack.deallocate((char*)state->m_buf1 - 0x10);
    }
    if (state->m_buf0) {
        state->m_alloc->m_stack.deallocate((char*)state->m_buf0 - 0x10);
    }
    if (state->m_earlier0 && state->m_earlier0->m_capacity > state->m_earlier0->m_size) {
        state->m_alloc->m_flags = 2;
    }
    if (state->m_earlier1 && state->m_earlier1->m_capacity > state->m_earlier1->m_size) {
        state->m_alloc->m_flags = 2;
    }
}
}   // namespace f4m_1428fea60

// @f4 0x1428fec50
namespace f4m_1428fec50 {
// The lane bit of each of the four lanes of a block row.
extern const __m128i DAT_1430a0e50;

// A four-lane vector.
struct Vector4
{
    __m128 m_kValue;
    Vector4() {}
    Vector4(__m128 v) : m_kValue(v) {}
};

// A four-lane integer vector.
struct Vector4i
{
    __m128i m_kValue;
    Vector4i() {}
    Vector4i(__m128i v) : m_kValue(v) {}
};

// One span of four row vectors of the depth buffer.
struct BlockSpanRows
{
    const Vector4* m_pRows;  // 0x00

    Vector4 FUN_1428fec50(const Vector4& arThreshold, const Vector4i& arMask) const;
};

// The lanes of the four rows that lie below the threshold and whose lane bit the mask holds:
// for each row r, the lanes where ((laneBits << 4r) & mask) == 0 keep (rows[r] < threshold), the others are 0.
Vector4 BlockSpanRows::FUN_1428fec50(const Vector4& arThreshold, const Vector4i& arMask) const
{
    const __m128i kMask = arMask.m_kValue;
    const Vector4 kThr = arThreshold;
    const __m128i kLaneBits = DAT_1430a0e50;
    const __m128i kZero = _mm_setzero_si128();
    Vector4 kResult;

    kResult.m_kValue = _mm_or_ps(
        _mm_or_ps(
            _mm_or_ps(
                _mm_andnot_ps(
                    _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 4), kMask), kZero)),
                    _mm_cmplt_ps(m_pRows[1].m_kValue, kThr.m_kValue)),
                _mm_andnot_ps(
                    _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 0), kMask), kZero)),
                    _mm_cmplt_ps(m_pRows[0].m_kValue, kThr.m_kValue))),
            _mm_andnot_ps(
                _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 8), kMask), kZero)),
                _mm_cmplt_ps(m_pRows[2].m_kValue, kThr.m_kValue))),
        _mm_andnot_ps(
            _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 12), kMask), kZero)),
            _mm_cmplt_ps(m_pRows[3].m_kValue, kThr.m_kValue)));

    return kResult;
}
}   // namespace f4m_1428fec50

// @f4 0x1428fed00
namespace f4m_1428fed00 {
struct UmbraBool4
{
    __m128 m_mask;
};

struct UmbraBlockSpan
{
    const float *m_depth;              // +0x00
    UmbraBool4 FUN_1428fed00(const __m128& depth, const __m128i& masks) const;
};

extern const __m128i DAT_1430a0e50;

// src: PC_PDB_2019 0x1428fed00
UmbraBool4 UmbraBlockSpan::FUN_1428fed00(const __m128& depth, const __m128i& masks) const
{
    const __m128i m = masks;
    const __m128 d = depth;
    const __m128i bitmask = _mm_load_si128(&DAT_1430a0e50);
    const __m128i z = _mm_setzero_si128();
    __m128 r1 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x4));
    r1 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 4), m), z)), r1);
    __m128 r0 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x0));
    r0 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 0), m), z)), r0);
    r0 = _mm_or_ps(r0, r1);
    __m128 r3 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0xC));
    __m128 r2 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x8));
    r2 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 8), m), z)), r2);
    r3 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 12), m), z)), r3);
    r0 = _mm_or_ps(r0, r2);
    r0 = _mm_or_ps(r0, r3);
    UmbraBool4 result;
    result.m_mask = r0;
    return result;
}
}   // namespace f4m_1428fed00
