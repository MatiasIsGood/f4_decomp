// src/f4staging/f4blk_140030000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1400311f0
namespace f4m_1400311f0 {
extern void FUN_140031bd0(void*, uint32_t);
extern void FUN_140032600(void*);
struct S { char pad[0x38]; char* arr; char pad2[8]; uint32_t count; };
void FUN_1400311f0(S* self, uint32_t idx, uint32_t arg)
{
    char* base = (char*)self;
    if (idx >= *(uint32_t*)(base + 0x48)) return;
    char* p = *(char**)(base + 0x38) + ((uint64_t)idx << 9);
    FUN_140031bd0(p, arg);
    char* q = *(char**)(base + 0x38) + ((uint64_t)idx << 9);
    FUN_140032600(q);
}
}   // namespace f4m_1400311f0

// @f4 0x140031240
namespace f4m_140031240 {
struct Object;
struct Blob1;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	HashTable0 k8;
	unsigned __int64 u38;
	char pad40[0x8];
	unsigned int u48;
};
#pragma pack(pop)

unsigned int FUN_1400324d0(Blob1*, unsigned __int64);

unsigned int FUN_140031240(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned int hv0;
	bool r0 = Get(apThis->k8, (unsigned int)auiArg1, hv0);
	if (r0)
	{
	if (hv0 < apThis->u48)
	{
	unsigned int r1 = FUN_1400324d0((Blob1*)((char*)apThis->u38 + ((unsigned __int64)(hv0) << 9)), auiArg2);
	return (unsigned int)r1;
	}
	}
	return 0;
}
}   // namespace f4m_140031240

// @f4 0x140031300
namespace f4m_140031300 {
// The 8-byte identifier of a subgraph record.
void FUN_1414a5bd0(void* identifier);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b41ca0(void* text);

// The header of a small array whose first element-sized slots live inside it.  src: reasoned
struct SmallArrayHeader {
    uint32_t capacityAndFlags;
    union {
        uint8_t inlineBytes[8];
        void* external;
    } buffer;
    BSTArrayBase base;
};

// One subgraph record: an identifier, three inline small arrays, a role, a graph
// name and the ordering fields.  src: reasoned
struct SubGraphRecord {
    uint64_t identifier;
    SmallArrayHeader actorKeywords;
    SmallArrayHeader targetKeywords;
    SmallArrayHeader animationPaths;
    uint32_t role;
    void* graphName;
    uint32_t rank;
    uint32_t order;
    uint16_t raceIndex;
    bool first;
};

// Builds an empty subgraph record.
SubGraphRecord* FUN_140031300(SubGraphRecord* record)
{
    FUN_1414a5bd0(&record->identifier);

    record->actorKeywords.capacityAndFlags = 0x80000000u;
    FUN_141b10d00(&record->actorKeywords.base);

    record->targetKeywords.capacityAndFlags = 0x80000000u;
    FUN_141b10d00(&record->targetKeywords.base);

    record->animationPaths.capacityAndFlags = 0x80000000u;
    FUN_141b10d00(&record->animationPaths.base);

    // 5 is the "no role" value of the role enumeration.
    record->role = 5;
    FUN_141b41ca0(&record->graphName);

    record->rank = 0;
    record->order = 0;
    record->raceIndex = 0xffff;
    record->first = false;
    return record;
}
}   // namespace f4m_140031300

// @f4 0x140031370
namespace f4m_140031370 {
void FUN_140034860(void* dst, const void* src);
void FUN_14002cec0(void* dst, const void* src);
void FUN_141b41d70(void* dst, const void* src);

struct SubObjA {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    SubObjA& operator=(const SubObjA& rhs) {
        FUN_140034860(this, &rhs);
        return *this;
    }
};

struct SubObjB {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    SubObjB& operator=(const SubObjB& rhs) {
        FUN_14002cec0(this, &rhs);
        return *this;
    }
};

struct SubObjC {  // src: reasoned
    uint64_t unk00;

    SubObjC& operator=(const SubObjC& rhs) {
        FUN_141b41d70(this, &rhs);
        return *this;
    }
};

struct CopyTarget {  // src: reasoned
    uint64_t unk00;
    SubObjA sub08;
    SubObjA sub20;
    SubObjB sub38;
    uint32_t unk50;
    SubObjC sub58;
    uint32_t unk60;
    uint32_t unk64;
    uint16_t unk68;
    uint8_t unk6a;

    CopyTarget& FUN_140031370(const CopyTarget& rhs);  // src: reasoned
};

CopyTarget& CopyTarget::FUN_140031370(const CopyTarget& rhs) {
    unk00 = rhs.unk00;
    sub08 = rhs.sub08;
    sub20 = rhs.sub20;
    sub38 = rhs.sub38;
    unk50 = rhs.unk50;
    sub58 = rhs.sub58;
    unk60 = rhs.unk60;
    unk64 = rhs.unk64;
    unk68 = rhs.unk68;
    unk6a = rhs.unk6a;
    return *this;
}
}   // namespace f4m_140031370

// @f4 0x1400313f0
namespace f4m_1400313f0 {
struct SubgraphIdentifier
{
    uint64_t val;
    SubgraphIdentifier();
};

struct BSTSmallArrayKW
{
    uint8_t data[0x18];
    BSTSmallArrayKW(const void*);
};

struct BSTSmallArrayFS
{
    uint8_t data[0x18];
    BSTSmallArrayFS(const void*);
};

struct BSFixedString
{
    void* data;
    BSFixedString(const void*);
    const char* QString() const;
};

struct Object2
{
    int m0;
};

int FUN_1400328a0(void*);
void* FUN_140032ba0(void*, const void*);
void* FUN_140032cc0(void*, const void*);
void* FUN_1414a5bd0(void*);
bool FUN_1414afeb0(const char*, const void*, void*);
void* FUN_141b41d70(void*, const void*);
const char* FUN_141b41fe0(const void*);

inline SubgraphIdentifier::SubgraphIdentifier() { FUN_1414a5bd0(this); }
inline BSTSmallArrayKW::BSTSmallArrayKW(const void* a) { FUN_140032ba0(this, a); }
inline BSTSmallArrayFS::BSTSmallArrayFS(const void* a) { FUN_140032cc0(this, a); }
inline BSFixedString::BSFixedString(const void* a) { FUN_141b41d70(this, a); }
inline const char* BSFixedString::QString() const { return FUN_141b41fe0(this); }

struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArrayKW ActorKeywordA;
    BSTSmallArrayKW TargetKeywordA;
    BSTSmallArrayFS AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;

    SubGraphData(const Object2& areRole, const void* arActorKeywordA, const void* arTargetKeywordA, const void* arGraphName, const void* arAnimationPathA);
};

SubGraphData::SubGraphData(const Object2& areRole, const void* arActorKeywordA, const void* arTargetKeywordA, const void* arGraphName, const void* arAnimationPathA)
    : Identifier()
    , ActorKeywordA(arActorKeywordA)
    , TargetKeywordA(arTargetKeywordA)
    , AnimationPathA(arAnimationPathA)
    , eRole(areRole.m0)
    , GraphName(arGraphName)
    , uiRank(0)
    , uiOrder(0)
    , bFirst(false)
{
    FUN_1414afeb0(GraphName.QString(), arAnimationPathA, &Identifier);
    uiRank = FUN_1400328a0(&ActorKeywordA);
}
}   // namespace f4m_1400313f0

// @f4 0x1400314b0
#pragma push_macro("BGSKeyword_1400314b0")
#pragma push_macro("BSFixedString_1400314b0")
#pragma push_macro("BSTArray_1400314b0")
#pragma push_macro("BSTSmallArrayHeapAllocator_1400314b0")
#pragma push_macro("Role_1400314b0")
#pragma push_macro("SubGraphData_1400314b0")
#pragma push_macro("SubgraphIdentifier_1400314b0")
namespace f4m_1400314b0 {
// addr: 0x1400314b0
// src: public symbols, PC_PDB_2019 0x1400314b0 (SubGraphData::operator=)

#define BGSKeyword_1400314b0 BGSKeyword
#define BSFixedString_1400314b0 BSFixedString
#define BSTSmallArrayHeapAllocator_1400314b0 BSTSmallArrayHeapAllocator
#define BSTArray_1400314b0 BSTArray
#define SubgraphIdentifier_1400314b0 SubgraphIdentifier
#define SubGraphData_1400314b0 SubGraphData
#define Role_1400314b0 Role

class BGSKeyword_1400314b0;

class BSFixedString_1400314b0 {
public:
    BSFixedString_1400314b0& operator=(const BSFixedString_1400314b0& arOther);
    ~BSFixedString_1400314b0();

    void* m_pData;
};

// Inline storage for a small array: N bytes of element storage, or a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator_1400314b0 {
public:
    uint32_t m_uiCapacity;   // bit 31 set: the elements live in m_inline
    uint32_t m_uiUnused;
    union {
        void* m_pHeap;
        uint8_t m_inline[N];
    };
};

template <class T, class Allocator>
class BSTArray_1400314b0 : public Allocator {
public:
    uint32_t m_uiSize;

    T* data /* array pointer */ () {
        return (this->m_uiCapacity >> 31) ? reinterpret_cast<T*>(this->m_inline) : reinterpret_cast<T*>(this->m_pHeap);
    }

    void clear /* remove elements */ () {
        if (data()) {
            T* pData = data();
            for (uint32_t i = m_uiSize; i; --i) {
                pData->~T();
                ++pData;
            }
            m_uiSize = 0;
        }
    }

    BSTArray_1400314b0& operator=(const BSTArray_1400314b0& arOther) {
        clear();
        arOther.AppendTo(*this);
        return *this;
    }

    template <class U, class V>
    bool AppendTo(BSTArray_1400314b0<U, V>& arDest) const;
};

struct SubgraphIdentifier_1400314b0 {
    uint32_t m_uiCRC;
    uint32_t m_uiIndex;
};

struct SubGraphData_1400314b0 {
    enum Role_1400314b0 {
        kRole_None
    };

    SubgraphIdentifier_1400314b0 Identifier;                                                 // 0x00
    BSTArray_1400314b0<BGSKeyword_1400314b0 const*, BSTSmallArrayHeapAllocator_1400314b0<8> > ActorKeywordA;    // 0x08
    BSTArray_1400314b0<BGSKeyword_1400314b0 const*, BSTSmallArrayHeapAllocator_1400314b0<8> > TargetKeywordA;   // 0x20
    BSTArray_1400314b0<BSFixedString_1400314b0, BSTSmallArrayHeapAllocator_1400314b0<8> > AnimationPathA;       // 0x38
    Role_1400314b0 eRole;                                                                   // 0x50
    uint32_t m_uiUnused54;                                                                  // 0x54
    BSFixedString_1400314b0 GraphName;                                                      // 0x58
    uint32_t uiRank;                                                                          // 0x60
    uint32_t uiOrder;                                                                         // 0x64
    uint16_t OwnedRaceIndex;                                                                  // 0x68
    bool bFirst;                                                                              // 0x6a

    SubGraphData_1400314b0& FUN_1400314b0(const SubGraphData_1400314b0& arCopyData);
};

static void clearStrings /* string array cleanup */ (BSTArray_1400314b0<BSFixedString_1400314b0, BSTSmallArrayHeapAllocator_1400314b0<8> >& a) {
    if (a.data()) {
        uint32_t n = a.m_uiSize;
        BSFixedString_1400314b0* pData = a.data();
        for (uint32_t i = 0; i < n; ++i) {
            pData[i].~BSFixedString_1400314b0();
        }
        a.m_uiSize = 0;
    }
}

SubGraphData_1400314b0& SubGraphData_1400314b0::FUN_1400314b0(const SubGraphData_1400314b0& arCopyData)
{
    Identifier = arCopyData.Identifier;

    ActorKeywordA.clear();
    arCopyData.ActorKeywordA.AppendTo(ActorKeywordA);

    TargetKeywordA.clear();
    arCopyData.TargetKeywordA.AppendTo(TargetKeywordA);

    clearStrings(AnimationPathA);
    arCopyData.AnimationPathA.AppendTo(AnimationPathA);

    eRole = arCopyData.eRole;
    GraphName = arCopyData.GraphName;
    uiRank = arCopyData.uiRank;
    uiOrder = arCopyData.uiOrder;
    bFirst = arCopyData.bFirst;
    return *this;
}
}   // namespace f4m_1400314b0
#pragma pop_macro("BGSKeyword_1400314b0")
#pragma pop_macro("BSFixedString_1400314b0")
#pragma pop_macro("BSTArray_1400314b0")
#pragma pop_macro("BSTSmallArrayHeapAllocator_1400314b0")
#pragma pop_macro("Role_1400314b0")
#pragma pop_macro("SubGraphData_1400314b0")
#pragma pop_macro("SubgraphIdentifier_1400314b0")

// @f4 0x1400315d0
namespace f4m_1400315d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void* owner;
};

struct InlinePointerArray {
    uint32_t flags;
    union {
        void* inlineItem;
        void** heapItems;
    };
    uint32_t size;
};

bool FUN_00000000(const void* self, const InlinePointerArray* other)
{
    const BSTArrayHeapAllocator* allocator =
        static_cast<const BSTArrayHeapAllocator*>(
            static_cast<const void*>(static_cast<const char*>(self) + sizeof(void*)));
    const BSTArrayBase* base = reinterpret_cast<const BSTArrayBase*>(allocator + 1);
    const uint32_t otherSize = other->size;
    const uint32_t size = base->size;
    bool found = size >= otherSize;

    for (uint32_t i = 0; i < otherSize; ++i) {
        if (!found)
            break;

        void* const* items = (other->flags & 0x80000000u)
            ? &other->inlineItem
            : other->heapItems;
        uint32_t index = UINT32_MAX;
        for (uint32_t j = 0; j < size && index == UINT32_MAX; ++j) {
            if (static_cast<void* const*>(allocator->data)[j] == items[i])
                index = j;
        }

        found = index != UINT32_MAX;
    }

    return found;
}
}   // namespace f4m_1400315d0

// @f4 0x140031680
namespace f4m_140031680 {
struct MatchCandidate {
    virtual void Slot0() = 0;
    virtual bool Matches(const void* item, uint32_t flags) = 0;
};

struct MatchCollection {
    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

struct MatchInput {
    uint32_t flags;
    union {
        const void* inlineItems[1];
        const void* const* heapItems;
    };
    uint32_t size;
};

bool FUN_0(const MatchCollection* self, const MatchInput* input)
{
    bool matched = true;
    for (uint32_t i = 0; i < input->size && matched; ++i) {
        const void* const* items = (input->flags & 0x80000000u)
            ? input->inlineItems
            : input->heapItems;
        const void* item = items[i];

        matched = false;
        for (uint32_t j = 0; j < self->entries.size && !matched && item; ++j) {
            MatchCandidate* candidate =
                static_cast<MatchCandidate* const*>(self->allocator.data)[j];
            matched = candidate && candidate->Matches(item, 0);
        }
    }
    return matched;
}
}   // namespace f4m_140031680

// @f4 0x140031750
namespace f4m_140031750 {
// src: RTTI
struct BSTArrayBase {
    // src: RTTI
    struct IAllocatorFunctor {
        virtual bool Allocate(uint32_t count, uint32_t elemSize) = 0;
    };

    uint32_t size;
};

// src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[N];
    };

    // src: reasoned
    uint32_t* GetData() {
        return (capacity & 0x80000000)
            ? reinterpret_cast<uint32_t*>(local)
            : static_cast<uint32_t*>(heap);
    }
};

// src: RTTI
template <typename Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
    Allocator* allocator;

    // src: reasoned
    explicit BSTArrayAllocatorFunctor(Allocator* alloc) : allocator(alloc) {}

    // src: reasoned
    virtual bool Allocate(uint32_t count, uint32_t elemSize) {
        return false;
    }
};

// src: reasoned
struct ArrayAlloc16 {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
};

// src: reasoned
extern ArrayAlloc16* FUN_141b10fd0(ArrayAlloc16* self);
// src: reasoned
extern BSTArrayBase* FUN_141b10d00(BSTArrayBase* self);
// src: reasoned
extern uint32_t FUN_141b10d80(BSTArrayBase* base,
                              BSTArrayBase::IAllocatorFunctor* functor,
                              uint32_t capacity,
                              uint32_t elemSize);

// src: reasoned
struct SubArrayPair {
    ArrayAlloc16 alloc;
    BSTArrayBase base;

    // src: reasoned
    void Init() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

// src: reasoned
struct TargetSlotEntry {
    SubArrayPair primary;
    SubArrayPair secondary;

    // src: reasoned
    void Init() {
        primary.Init();
        secondary.Init();
    }
};

// src: reasoned
struct SmallUint32Array {
    BSTSmallArrayHeapAllocator<8> alloc;
    BSTArrayBase base;

    // src: reasoned
    void Init() {
        alloc.capacity = 0x80000000;
        FUN_141b10d00(&base);
    }

    // src: reasoned
    void PushBack(uint32_t value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(&alloc);
        uint32_t idx = FUN_141b10d80(
            &base, &functor, alloc.capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (idx != static_cast<uint32_t>(-1)) {
            uint32_t* slot = &alloc.GetData()[idx];
            if (slot) {
                *slot = value;
            }
        }
    }
};

// src: reasoned
class TargetContainer {
public:
    TargetSlotEntry slots[10];
    SmallUint32Array ids;
    bool initialized;

    // src: reasoned
    TargetContainer* FUN_140031750(uint32_t initialId);
};

// src: reasoned
TargetContainer* TargetContainer::FUN_140031750(uint32_t initialId) {
    TargetSlotEntry* slot = slots;
    for (int32_t remaining = 9; remaining >= 0; --remaining, ++slot) {
        slot->Init();
    }
    ids.Init();
    initialized = false;
    ids.PushBack(initialId);
    return this;
}
}   // namespace f4m_140031750

// @f4 0x140031900
namespace f4m_140031900 {
class BGSKeyword : public TESForm {};
extern void FUN_1401547a0(TESForm* self, unsigned short ausFlags, bool abBool);

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    struct Iterator {
        const T* ptr;
        explicit Iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& rhs) const { return ptr != rhs.ptr; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return Iterator(empty() ? 0 : static_cast<const T*>(data)); }
    Iterator end() const { return Iterator(empty() ? 0 : static_cast<const T*>(data) + size); }
};

typedef BSScrapArray<const BGSKeyword*> KeywordScrapArray;
typedef BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> > SmallKeywordArray;
struct BSTObjectArenaScrapAlloc;
template<class T, class Alloc, int N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPaths;

namespace BGSAnimationSubGraphDataSingleton {
    enum Role { ROLE_2 = 2 };
}
using BGSAnimationSubGraphDataSingleton::Role;

struct SubGraphData {
    uint64_t Identifier;
    SmallKeywordArray ActorKeywordA;
    SmallKeywordArray TargetKeywordA;
    BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> > AnimationPathA;
    Role eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    SubGraphData* buffer() { return static_cast<SubGraphData*>(data); }
    SubGraphData& operator[](unsigned int index) { return buffer()[index]; }
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

template<class T, class A, class B>
bool CompareArraysIgnoreOrder(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray);

extern unsigned int FUN_140032e70(BSTArray<SubGraphData, BSTArrayHeapAllocator>* self, const Role& role,
    const KeywordScrapArray& actor, const KeywordScrapArray& target, const BSFixedString& graph, const AnimationPaths& paths);

class RaceSubGraphData {
public:
    bool AddData(unsigned int aAddingRaceFormIDC, const Role& areRole,
        const KeywordScrapArray& arActorKeywordA, const KeywordScrapArray& arTargetKeywordA,
        bool abFirst, const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA);
    unsigned short GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC);
    SubGraphDataArray SubGraphDataArrayA[10];
};

// src: PC_PDB_2019 0x140031900
bool RaceSubGraphData::AddData(unsigned int aAddingRaceFormIDC, const Role& areRole,
    const KeywordScrapArray& arActorKeywordA, const KeywordScrapArray& arTargetKeywordA,
    bool abFirst, const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA)
{
    bool bAdd = true;
    if (areRole == BGSAnimationSubGraphDataSingleton::ROLE_2 && arTargetKeywordA.empty()) {
        bAdd = false;
    }
    SubGraphDataArray& rArray = SubGraphDataArrayA[(areRole * 2) | static_cast<unsigned int>(abFirst)];
    unsigned int i = 0;
    if (bAdd) {
        const unsigned int uiCount = rArray.size;
        for (; bAdd && i < uiCount; ++i) {
            SubGraphData* data = rArray.buffer();
            if (CompareArraysIgnoreOrder(arActorKeywordA, data[i].ActorKeywordA) &&
                CompareArraysIgnoreOrder(arTargetKeywordA, data[i].TargetKeywordA)) {
                bAdd = false;
            }
        }
        if (bAdd) {
            unsigned int uiIndex = FUN_140032e70(&rArray, areRole, arActorKeywordA, arTargetKeywordA, arGraphName, arAnimationPathA);
            rArray[uiIndex].uiOrder = uiIndex;
            rArray[uiIndex].OwnedRaceIndex = GetOrCreateAddingRaceIndex(aAddingRaceFormIDC);
            rArray[uiIndex].bFirst = abFirst;
            for (const BGSKeyword* keyword : arActorKeywordA) {
                FUN_1401547a0(const_cast<BGSKeyword*>(keyword), 1, true);
            }
        }
    }
    return bAdd;
}
}   // namespace f4m_140031900

// @f4 0x140031a80
namespace f4m_140031a80 {
template <size_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Data.cBuffer) : Data.pHeap;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->GetBuffer())[auiIndex];
    }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    // Removes one item at auiIndex; auiSize is the array's element count
    void Remove(uint32_t auiIndex, uint32_t auiSize)
    {
        const uint32_t uiRemaining = auiSize - auiIndex - 1;
        const uint32_t uiMoveCount = uiRemaining < 1u ? uiRemaining : 1u;
        DestructItems(auiIndex, 1);
        MoveItems(data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        --size;
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

template <class T, size_t Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> > {};

class BGSKeyword;

template <class T, class U>
struct ArrayEqualFunctor {};

template <class T, class F, class Allocator1, class Allocator2>
bool CompareArraysIgnoreOrder(const BSTArray<T, Allocator1>& arFirst,
                              const BSTArray<T, Allocator2>& arSecond, const F& arEqual);

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : uint32_t;
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;
};

struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

class RaceSubGraphData {
public:
    void RemoveData(uint32_t aAddingRaceFormIDC, const SubGraphData& arData);

private:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<uint32_t, 2> OwnedRaceA;
    uint8_t ucUseCount;
};

// src: PC_PDB_2019 0x140031a80
void RaceSubGraphData::RemoveData(uint32_t aAddingRaceFormIDC, const SubGraphData& arData)
{
    const uint32_t uiInvalid = uint32_t(-1);
    SubGraphDataArray& rArray = SubGraphDataArrayA[uint32_t(arData.eRole) * 2 | uint32_t(arData.bFirst)];
    uint32_t uiEntry = 0;
    uint32_t uiRaceIndex = uiInvalid;
    const uint32_t uiRaceCount = OwnedRaceA.size;
    for (uint32_t i = 0; i < uiRaceCount; ++i) {
        if (uiRaceIndex != uiInvalid)
            break;
        if (OwnedRaceA[i] == aAddingRaceFormIDC)
            uiRaceIndex = i;
    }
    uint32_t uiDataIndex = uiInvalid;
    if (uiRaceIndex < OwnedRaceA.size) {
        const uint32_t uiDataCount = rArray.size;
        const ArrayEqualFunctor<const BGSKeyword*, const BGSKeyword*> Equal;
        // Q14: the loop condition goes through a lambda: written in the for statement itself it compiles to another loop
        auto Searching = [&]() -> bool { return uiEntry < uiDataCount && uiDataIndex == uiInvalid; };
        for (; Searching(); ++uiEntry) {
            const SubGraphData& rEntry = rArray[uiEntry];
            // Q14: the entry is indexed again in the first two tests instead of going through rEntry: that is the code the original has
            if (rArray[uiEntry].OwnedRaceIndex == uiRaceIndex &&
                CompareArraysIgnoreOrder(arData.ActorKeywordA, rArray[uiEntry].ActorKeywordA, Equal) &&
                CompareArraysIgnoreOrder(arData.TargetKeywordA, rEntry.TargetKeywordA, Equal)) {
                uiDataIndex = uiEntry;
            }
        }
        if (uiDataIndex != uiInvalid)
            rArray.Remove(uiDataIndex, uiDataCount);
    }
}
}   // namespace f4m_140031a80

// @f4 0x140031bd0
namespace f4m_140031bd0 {
// src: PC_PDB_2019 0x140031bd0
template <class T, unsigned int InlineCount>
class BSTSmallArray
{
public:
    T* GetData()
    {
        return usesInlineStorage ? storage.inlineData : storage.heapData;
    }

    unsigned int Find(const T& value)
    {
        unsigned int result = static_cast<unsigned int>(-1);
        for (unsigned int index = 0; index < size && result == static_cast<unsigned int>(-1); ++index)
        {
            if ((usesInlineStorage ? storage.inlineData : storage.heapData)[index] == value)
                result = index;
        }
        return result;
    }

    unsigned int capacity : 31;
    unsigned int usesInlineStorage : 1;
    union
    {
        T inlineData[InlineCount];
        T* heapData;
    } storage;
    unsigned int size;
};

// src: PC_PDB_2019 0x140031bd0
struct SubGraphData
{
    uint64_t identifier;
    BSTSmallArray<const void*, 1> actorKeywords;
    BSTSmallArray<const void*, 1> targetKeywords;
    BSTSmallArray<const char*, 1> animationPaths;
    unsigned int role;
    const char* graphName;
    unsigned int rank;
    unsigned int order;
    uint16_t ownedRaceIndex;
    bool first;
};

// src: PC_PDB_2019 0x140031bd0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned name for the array's element iterator
    class Iterator
    {
    public:
        Iterator(T* item) : item(item) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T* operator->() const { return item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* GetData() { return static_cast<T*>(this->data); }

    void RemoveFast(Iterator& item)
    {
        unsigned int index = static_cast<unsigned int>(item.item - GetData());
        unsigned int remaining = this->size - index - 1;
        unsigned int moved = remaining < 1 ? remaining : 1;
        DestructItems(index, 1);
        this->MoveItems(GetData(), index, this->size - moved, moved, sizeof(T));
        --this->size;
        item.item = !this->size ? nullptr : GetData() + index;
    }

private:
    // src: PC_PDB_2019 0x140035ce0
    void DestructItems(unsigned int index, unsigned int count);
};

// src: PC_PDB_2019 0x140031bd0
class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator>
{
    BSTArray<unsigned int, BSTArrayHeapAllocator> orderedIndices; // src: reasoned name for secondary storage
};

// src: PC_PDB_2019 0x140031bd0
class RaceSubGraphData
{
public:
    void RemoveDataForRace(unsigned int aAddingRaceFormToRemoveIDC);

private:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    unsigned char ucUseCount;
};

// src: PC_PDB_2019 0x140031bd0
void RaceSubGraphData::RemoveDataForRace(unsigned int aAddingRaceFormToRemoveIDC)
{
    unsigned int raceIndex = OwnedRaceA.Find(aAddingRaceFormToRemoveIDC);
    if (raceIndex == static_cast<unsigned int>(-1))
        return;

    for (SubGraphDataArray* array = SubGraphDataArrayA; array != SubGraphDataArrayA + 10; ++array)
    {
        typedef BSTArray<SubGraphData, BSTArrayHeapAllocator>::Iterator Iterator;
        struct EndIterator
        {
            EndIterator(SubGraphDataArray* array, unsigned int count) : array(array), count(count) {}
            ~EndIterator() {}

            SubGraphData* GetPointer() const { return !count ? nullptr : array->GetData() + count; }

            SubGraphDataArray* array;
            unsigned int count;
        };
        Iterator item(!array->size ? nullptr : array->GetData());
        for (;;)
        {
            unsigned int size = array->size;
            const bool hasItem = item.item != (&item ? EndIterator(array, size).GetPointer() : nullptr);
            if (!hasItem)
                break;
            if (item->ownedRaceIndex == raceIndex)
                array->RemoveFast(item);
            else
                ++item;
        }
    }
}
}   // namespace f4m_140031bd0
