// src/f4staging/f4blk_141610000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <intrin.h>

// @f4 0x141613660
namespace f4m_141613660 {
class BSFixedString;
extern void FUN_141b41d40(BSFixedString*, const char*);
extern void FUN_141b10d00(BSTArrayBase*);

class BSFixedString {
    const char* data;
public:
    explicit BSFixedString(const char* name) { FUN_141b41d40(this, name); }
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3, class P4>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3, P4);
public:
    BSTArray() { FUN_141b10d00(this); }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    void Swap(BSScrapArray& other) {
        std::swap(this->size, other.size);
        std::swap(this->pScrapHeap, other.pScrapHeap);
        std::swap(this->pBuffer, other.pBuffer);
        std::swap(this->uiAllocSize, other.uiAllocSize);
    }
};

template<class K, class V> struct BSTTuple;
class NiPoint3;
class NiQuaternion;

namespace {
typedef BSScrapArray<BSTTuple<float, NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float, NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float, BSFixedString> > Events;

struct AnimBoundDataTemp {
    BSFixedString name;
    float duration;
    Translations translations;
    Rotations rotations;
    Events events;

    AnimBoundDataTemp(const char* clipName, float clipDuration, Translations& positions,
                      Rotations& orientations, Events& annotations)
        : name(clipName), duration(clipDuration) {
        translations.Swap(positions);
        rotations.Swap(orientations);
        events.Swap(annotations);
    }
};
}

template<> template<>
// src: PC_PDB_2019 0x141613660
void BSTArray<AnimBoundDataTemp, BSScrapArrayAllocator>::ConstructItems<
    const char*, float, Translations&, Rotations&, Events&>(
        unsigned aiStartIndex, unsigned aiCount, const char* aP0, float aP1,
        Translations& aP2, Rotations& aP3, Events& aP4)
{
    AnimBoundDataTemp* next = static_cast<AnimBoundDataTemp*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AnimBoundDataTemp(aP0, aP1, aP2, aP3, aP4);
}
}   // namespace f4m_141613660

// @f4 0x141613830
namespace f4m_141613830 {
struct RefCountedEntry
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t unk08;
    long refCount;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = refCount;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCount, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr
{
    RefCountedEntry* ptr;

    EntryPtr() : ptr(0) {}
    ~EntryPtr()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct QueryRange
{
    uint32_t begin;
    uint32_t end;
};

QueryRange* FUN_141b6efb0(QueryRange* range, uint32_t begin, uint32_t end);

struct QueryKey
{
    QueryRange range;
    uint32_t type;

    QueryKey()
    {
        range.begin = 0;
        range.end = 0;
        type = 0;
    }

    explicit QueryKey(uint32_t a_type)
    {
        FUN_141b6efb0(&range, 0, 0);
        type = a_type;
    }
};

struct QueryData;

struct Query;
Query* FUN_141b71700(Query* query);
void FUN_141b715e0(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { FUN_141b71700(this); }
    ~Query() { FUN_141b715e0(data); }
};


void FUN_141b71ed0(QueryData* data, QueryKey* filter);
bool FUN_141b71f60(QueryData* data, QueryKey* key, EntryPtr* entry);
void FUN_141610970(void* target, QueryKey* key, EntryPtr* entry);

uint32_t FUN_141613830(void* self, uint32_t type, void* target)
{
    QueryKey key;
    EntryPtr entry;
    Query query;
    uint32_t none = 1;
    QueryKey filter(type);
    FUN_141b71ed0(query.data, &filter);

    while (FUN_141b71f60(query.data, &key, &entry) && key.type == type) {
        FUN_141610970(target, &key, &entry);
        none = 0;
    }
    return none;
}
}   // namespace f4m_141613830
