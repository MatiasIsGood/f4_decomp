// src/f4staging/f4blk_140850000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140859010
namespace f4m_140859010 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140859010
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<unsigned int, bool> SearchValue;
typedef BSTTuple<float, SearchValue> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, SearchValue>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, SearchValue>&, bool&);


}   // namespace f4m_140859010

// @f4 0x1408590d0
namespace f4m_1408590d0 {
void FUN_141b10930(void*);
void FUN_1408593d0(void*, void*);
void FUN_141b10bf0(void*);

void FUN_1408590d0(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_1408593d0((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_1408590d0

// @f4 0x140859110
namespace f4m_140859110 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_d6403082ec5ce8cffc88897a6d88ebe1_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestd6403082ec5ce8cffc88897a6d88ebe1 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_d6403082ec5ce8cffc88897a6d88ebe1_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_140859110(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_140859110<ShapeTestd6403082ec5ce8cffc88897a6d88ebe1>(ShapeTestd6403082ec5ce8cffc88897a6d88ebe1& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140859110

// @f4 0x1408591e0
namespace f4m_1408591e0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_d7f309108005e42297cc784045c26c59_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTestd7f309108005e42297cc784045c26c59 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_d7f309108005e42297cc784045c26c59_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1408591e0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1408591e0<ShapeTestd7f309108005e42297cc784045c26c59>(ShapeTestd7f309108005e42297cc784045c26c59& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1408591e0

// @f4 0x1408592b0
namespace f4m_1408592b0 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint32_t key, int seed);
    bool FUN_14085b270(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void FUN_14087a730(void* tbl);
}

struct Entry_1408592b0 {
    uint32_t key;
    uint32_t val;
    Entry_1408592b0* next;
};

struct Table_1408592b0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1408592b0* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_14085b270(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_14087a730(this);
            } while (!FUN_14085b270(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_1408592b0 {
    uint64_t pad0;
    Table_1408592b0 tbl;
};

struct DstWrap_1408592b0 {
    Outer_1408592b0* inner;
};


struct SrcTable_1408592b0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1408592b0* entries;

    // src: reasoned name
    void ScatterTable_CopyTo_1408592b0(DstWrap_1408592b0* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable_1408592b0::ScatterTable_CopyTo_1408592b0(DstWrap_1408592b0* dst)
{
    Entry_1408592b0* cur = NULL;
    Entry_1408592b0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1408592b0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1408592b0

// @f4 0x1408593d0
namespace f4m_1408593d0 {
// FUN_1408593d0: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (FUN_140851440), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t FUN_140851440(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void FUN_1408593d0(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::FUN_1408593d0(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.FUN_140851440(it.entry->key, it.entry->value);
}
}   // namespace f4m_1408593d0

// @f4 0x1408594a0
namespace f4m_1408594a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1408594a0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1408594a0

// @f4 0x1408595d0
namespace f4m_1408595d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int DAT_145a59514;
extern unsigned int DAT_145a59518;

class CombatPathBuilderStandard {
public:
    static unsigned int GetClassType() {
        if (!(DAT_145a59518 & 1)) {
            DAT_145a59518 |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::kPreserveCase, 0);
            return DAT_145a59514 = crc;
        }
        return DAT_145a59514;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType_1408595d0(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> FindTargetRequest;

// src: PC_PDB_2019 0x1408595d0
template <>
unsigned int GetBuilderType_1408595d0<const FindTargetRequest>(const FindTargetRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderStandard::GetClassType();
    return CombatPathBuilderStandard::GetClassType();
}
}
}   // namespace f4m_1408595d0

// @f4 0x140859630
namespace f4m_140859630 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int DAT_145a5951c;
extern unsigned int DAT_145a59520;

class CombatPathBuilderOpen {
public:
    static unsigned int GetClassType() {
        if (!(DAT_145a59520 & 1)) {
            DAT_145a59520 |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderOpen", BSCRC32::kPreserveCase, 0);
            return DAT_145a5951c = crc;
        }
        return DAT_145a5951c;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType_140859630(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> DistractRequest;

// src: PC_PDB_2019 0x140859630
template <>
unsigned int GetBuilderType_140859630<const DistractRequest>(const DistractRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderOpen::GetClassType();
    return CombatPathBuilderOpen::GetClassType();
}
}
}   // namespace f4m_140859630

// @f4 0x140859690
namespace f4m_140859690 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59518;

void FUN_141b10470(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t FUN_140859690()
{
    if ((DAT_145a59518 & 1) == 0)
    {
        DAT_145a59518 |= 1;
        uint32_t pathBuilderId;
        FUN_141b10470(&pathBuilderId, "CombatPathBuilderStandard", 0, 0);
        DAT_145a59514 = pathBuilderId;
    }
    return DAT_145a59514;
}
}   // namespace f4m_140859690

// @f4 0x1408596e0
namespace f4m_1408596e0 {
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

void FUN_141b10470(uint32_t* marker, const char* name, uint32_t flags, uint32_t color);

uint32_t FUN_1408596e0()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        uint32_t marker;
        FUN_141b10470(&marker, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = marker;
        return marker;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1408596e0

// @f4 0x1408597b0
namespace f4m_1408597b0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59540;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5953c;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatPathingGoalPolicyBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void FUN_1408597b0(CombatPathingGoalPolicyBase* policy)
{
    uint32_t id;
    if (!(DAT_145a59540 & 1)) {
        DAT_145a59540 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicyCharge", 0, 0);
        DAT_145a5953c = id;
    }
    policy->SetTypeId(DAT_145a5953c);
}
}   // namespace f4m_1408597b0

// @f4 0x140859820
namespace f4m_140859820 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59558;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a59554;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatPathingGoalPolicyBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void FUN_140859820(CombatPathingGoalPolicyBase* policy)
{
    uint32_t id;
    if (!(DAT_145a59558 & 1)) {
        DAT_145a59558 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicyWithdraw", 0, 0);
        DAT_145a59554 = id;
    }
    policy->SetTypeId(DAT_145a59554);
}
}   // namespace f4m_140859820

// @f4 0x140859be0
namespace f4m_140859be0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* FUN_140879730();

extern "C" uint32_t FUN_140859be0()
{
    UnkStruct_140879730* ptr = FUN_140879730();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_140859be0

// @f4 0x140859c00
namespace f4m_140859c00 {
struct RecordLayout
{
    const void* dispatch;
    const void* recordType;
    const void* fieldLayout;
    uint32_t payloadBytes;
};

RecordLayout* FUN_140879730();

uint32_t FUN_140859c00()
{
    const uint32_t payload = FUN_140879730()->payloadBytes;
    const uint32_t alignedPayload = (payload + 3u) & ~3u;
    return alignedPayload + 0x70;
}
}   // namespace f4m_140859c00

// @f4 0x140859dc0
namespace f4m_140859dc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x54];
    Object4* m58;
    Object5* m60;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x58];
    void* m58;
};

struct Object6
{
    void* m0;
    void* m8;
};

struct Object7
{
    uint8_t pad0[0x48];
    void* m48;
};

extern "C" Object7* FUN_140855f20(void*, void*);
extern "C" unsigned char FUN_1408705a0(void*, void*, void*);
extern "C" void FUN_14087d640(void*, void*, void*);

int FUN_140859dc0(Object* aiKey, void* afCost, float arHelper, Object6* arpRetNode, Object2* apArg5)
{
    int value7;
    if ((FUN_1408705a0(&aiKey->m50, &afCost, apArg5)) != 0)
    {
        if (arHelper >= apArg5->m0->m0)
        {
            value7 = 2;
        }
        else
        {
            Object3* value3 = apArg5->m0;
            if (value3->m58 != 0)
            {
                value3->m58->m0 = value3->m60;
            }
            if (value3->m60 != 0)
            {
                value3->m60->m58 = value3->m58;
            }
            value3->m58 = 0;
            value3->m60 = 0;
            apArg5->m0->m0 = arHelper;
            value7 = 1;
        }
    }
    else
    {
        Object7* value4 = FUN_140855f20(arpRetNode->m0, arpRetNode->m8);
        (&apArg5->m0)[0] = (Object3*)value4;
        value4->m48 = afCost;
        apArg5->m0->m0 = arHelper;
        FUN_14087d640(&aiKey->m50, &afCost, apArg5);
        value7 = 0;
    }
    return value7;
}
}   // namespace f4m_140859dc0

// @f4 0x140859e90
namespace f4m_140859e90 {
// src: PC_PDB_2019 0x140859e90

struct SearchNode;
struct NodeMap;
bool FUN_1408705a0(NodeMap*,const uint64_t&,SearchNode*&);
extern "C" void* FUN_14087aef0(void* allocator);
bool FUN_14087d640(NodeMap*,const uint64_t&,SearchNode* const&);

union NodeCost { NodeCost() : raw(0) {}
    void* raw;
    float value;
};

struct SearchNode {
    SearchNode() : parentLink(0), mapKey(0), queueLink(0), prevLink(0), next(0) {}
    NodeCost key;               // 0x00
    uint8_t gap0[0x20];        // 0x08 .. 0x27
    void* parentLink;             // 0x28
    uint8_t gap1[0x18];        // 0x30 .. 0x47
    uint64_t mapKey;             // 0x48
    void* queueLink;             // 0x50
    SearchNode** prevLink;       // 0x58
    SearchNode* next;            // 0x60
};

struct NodeMap { unsigned char data[1]; };

struct SearchState {
    uint8_t gap[0x50];
    NodeMap list;
};

int FUN_140859e90(SearchState* owner, uint64_t value, float key, void** allocator, SearchNode*& result)
{
    int status;
    NodeMap* list = &owner->list;

    if (FUN_1408705a0(list, value, result))
    {
        SearchNode* node = result;
        if (key >= node->key.value)
            status = 2;
        else {

        if (node->prevLink)
            *node->prevLink = node->next;
        if (node->next)
            node->next->prevLink = node->prevLink;
        node->prevLink = 0;
        node->next = 0;
        result->key.value = key;
        status = 1;
        }
    } else {

    result = new (FUN_14087aef0(*allocator)) SearchNode;
    result->mapKey = value;
    result->key.value = key;
    FUN_14087d640(list, value, result);
    status=0;
    }
    return status;
}
}   // namespace f4m_140859e90

// @f4 0x140859f80
namespace f4m_140859f80 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
extern bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                          uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// CombatNavmeshSearchNode  // src: PDB 1.10.155
struct CombatNavmeshSearchNode {
    void* pNavMesh;        // 0x00
    uint16_t usTriangle;   // 0x08
    uint8_t reserved0[6];  // 0x0a
    float x;               // 0x10
    float y;               // 0x14
    float z;               // 0x18
    uint8_t reserved1[4];  // 0x1c
    float fDistance;       // 0x20
    uint16_t usUserData;   // 0x24
    uint8_t ucGoalIndex;   // 0x26
    uint8_t Flags;         // 0x27
};

// BSFastNavmeshEdgeHandle  // src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle {
    void* pNavMesh;        // 0x00
    uint16_t usTriangle;   // 0x08
    uint8_t reserved0[6];  // 0x0a
    uint32_t iEdgeIndex;   // 0x10
    uint8_t reserved1[4];  // 0x14
};

// AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>  // src: PDB 1.10.155
struct AStarNode {
    uint8_t reserved0[8];                  // 0x00
    CombatNavmeshSearchNode NodeData;      // 0x08
    BSFastNavmeshEdgeHandle ParentLink;    // 0x30
    uint8_t reserved1[8];                  // 0x48
    AStarNode* pParentAStarNode;           // 0x50
};

// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SearchNodeArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EdgeHandleArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The by-value allocator callback stored on the stack.  // src: PDB 1.10.155
struct AllocatorFunctorStorage {
    const unsigned char* vftable;
    void* allocator;
};

// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
extern void FUN_140868d40(SearchNodeArray* array, const CombatNavmeshSearchNode* value);
// Reverse<CombatNavmeshSearchNode,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern void FUN_14085adb0(SearchNodeArray* array);
// Reverse<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern void FUN_14078ba70(EdgeHandleArray* array);

// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::GetPathToNode<BSTArrayHeapAllocator>  // src: PDB 1.10.155
void FUN_140859f80(void* apThis, const AStarNode* apFinalNode,
                   SearchNodeArray* arReturnArray, EdgeHandleArray* arReturnLinkArray)
{
    if (apFinalNode != nullptr)
    {
        const AStarNode* node = apFinalNode;

        if (arReturnArray->allocator.data != nullptr)
            arReturnArray->base.size = 0;
        if (arReturnLinkArray->allocator.data != nullptr)
            arReturnLinkArray->base.size = 0;

        uint32_t iSize = arReturnArray->base.size;
        uint32_t iAllocSize = arReturnArray->allocator.capacity;
        const unsigned char* allocatorVtable = DAT_142c4a948;

        if (iSize + 32 > iAllocSize)
        {
            AllocatorFunctorStorage arFunctor;
            arFunctor.vftable = allocatorVtable;
            arFunctor.allocator = arReturnArray;
            FUN_141b10f40(&arReturnArray->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          iAllocSize, iSize + 32, 0x28);
        }

        uint32_t linkSize = arReturnLinkArray->base.size;
        uint32_t linkAllocSize = arReturnLinkArray->allocator.capacity;
        if (linkSize + 32 > linkAllocSize)
        {
            AllocatorFunctorStorage arFunctor;
            arFunctor.vftable = allocatorVtable;
            arFunctor.allocator = arReturnLinkArray;
            FUN_141b10f40(&arReturnLinkArray->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          linkAllocSize, linkSize + 32, 0x18);
        }

        AStarNode* const* parent = &node->pParentAStarNode;
        if (*parent != nullptr)
        {
            const unsigned char* baseVtable = DAT_142c496c8;
            do
            {
                AllocatorFunctorStorage nodeFunctor;
                nodeFunctor.vftable = allocatorVtable;
                nodeFunctor.allocator = arReturnArray;
                uint32_t index = arReturnArray->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&nodeFunctor),
                    arReturnArray->allocator.capacity, 0x28);
                nodeFunctor.vftable = baseVtable;
                if (index != 0xFFFFFFFFu)
                {
                    CombatNavmeshSearchNode* element =
                        reinterpret_cast<CombatNavmeshSearchNode*>(arReturnArray->allocator.data) + index;
                    if (element != nullptr)
                    {
                        element->pNavMesh = node->NodeData.pNavMesh;
                        element->usTriangle = node->NodeData.usTriangle;
                        element->x = node->NodeData.x;
                        element->y = node->NodeData.y;
                        element->z = node->NodeData.z;
                        element->fDistance = node->NodeData.fDistance;
                        element->usUserData = node->NodeData.usUserData;
                        element->ucGoalIndex = node->NodeData.ucGoalIndex;
                        element->Flags = node->NodeData.Flags;
                    }
                }

                AllocatorFunctorStorage linkFunctor;
                linkFunctor.vftable = allocatorVtable;
                linkFunctor.allocator = arReturnLinkArray;
                uint32_t linkIndex = arReturnLinkArray->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&linkFunctor),
                    arReturnLinkArray->allocator.capacity, 0x18);
                linkFunctor.vftable = baseVtable;
                if (linkIndex != 0xFFFFFFFFu)
                {
                    BSFastNavmeshEdgeHandle* link =
                        reinterpret_cast<BSFastNavmeshEdgeHandle*>(arReturnLinkArray->allocator.data) + linkIndex;
                    if (link != nullptr)
                    {
                        link->pNavMesh = node->ParentLink.pNavMesh;
                        link->usTriangle = node->ParentLink.usTriangle;
                        link->iEdgeIndex = node->ParentLink.iEdgeIndex;
                    }
                }

                node = *parent;
                parent = &node->pParentAStarNode;
            } while (*parent != nullptr);
        }

        FUN_140868d40(arReturnArray, &node->NodeData);
        FUN_14085adb0(arReturnArray);
        FUN_14078ba70(arReturnLinkArray);
    }
}
}   // namespace f4m_140859f80
