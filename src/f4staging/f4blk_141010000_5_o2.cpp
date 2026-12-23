// src/f4staging/f4blk_141010000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1410153f0
namespace f4m_1410153f0 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int FUN_1410153f0(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1410153f0

// @f4 0x141015440
namespace f4m_141015440 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int FUN_141015440(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_141015440

// @f4 0x141015650
namespace f4m_141015650 {
// src: PC_PDB_2019 0x141015650

struct CoverData_141015650 {
    uint32_t unk00;
    uint32_t flags;
};

struct CoverEntry_141015650 {
    uint8_t cover;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    float weight;
};

struct SearchData_141015650 {
    uint32_t flags;
    uint32_t unk04;
    union {
        CoverEntry_141015650* entries;
        CoverEntry_141015650 inlineEntries[0x40];
    };
    uint32_t count;
    uint8_t unk20c;
    uint8_t unk20d;
    uint8_t unk20e;
    uint8_t unk20f;
    uint8_t minCover;
    uint8_t maxCover;
};

struct CoverRange_141015650 {
    uint8_t min;
    uint8_t max;
};

extern "C" uint8_t FUN_141009ac0(const CoverData_141015650* data, uint32_t coverType);
extern "C" void FUN_1410144b0(void* context, uint16_t firstIndex, uint16_t lastIndex, uint32_t coverType,
                   uint8_t minCover, uint8_t maxCover);

void FUN_141015650(const CoverData_141015650* coverData,
                   SearchData_141015650* search,
                   uint32_t coverType,
                   uint16_t startIndex,
                   const CoverRange_141015650* range,
                   const float* threshold,
                   void* context)
{
    uint8_t coverHeight = FUN_141009ac0(coverData, coverType);
    if (coverHeight >= 0xffu)
        return;

    uint32_t flags = coverData->flags;
    uint16_t index = 0;
    uint8_t mode = static_cast<uint8_t>(flags >> 11);
    unsigned int valid = 1u;
    if ((mode & 1) != 0) {
        valid = (unsigned int)((int)coverType >= 6);
    } else if ((flags & 5) == 0) {
        if ((int)coverType < 3) return;
    }
    if (valid == 0) return;

    if (search->minCover > range->max || search->maxCover < range->min)
        return;

    uint16_t first = 0xffffu;
    float total = 0.0f;
    uint8_t lowest = 0xffu;
    uint8_t highest = 0u;

    for (; index < search->count + 1u; ++index)
    {
        if (index >= search->count)
            goto flush;

        uint8_t cover = ((search->flags >> 31) ? search->inlineEntries : search->entries)[index].cover;
        if (cover == 0 || cover < range->min || cover > range->max)
            goto flush;

        first = first < index ? first : index;
        lowest = lowest < cover ? lowest : cover;
        highest = highest > cover ? highest : cover;
        total += ((search->flags >> 31) ? search->inlineEntries : search->entries)[index].weight;
        goto next;

    flush:
        if (first != 0xffffu) {
            if (total >= *threshold) {
                FUN_1410144b0(context, startIndex + first,
                              startIndex + static_cast<uint16_t>(index - 1),
                              coverType, lowest, highest);
            }
            first = 0xffffu;
            lowest = 0xffu;
            highest = 0u;
            total = 0.0f;
        }
    next: ;
    }
}
}   // namespace f4m_141015650

// @f4 0x141015810
namespace f4m_141015810 {
// src: PC_PDB_2019 0x141015810

struct CombatCoverSearchData_141015810 {
    uint8_t unk00;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t flags;
};

struct Entry_141015810 {
    uint8_t type;
    uint8_t unk01[3];
    float weight;
};

struct CoverTable_141015810 {
    uint32_t flags;
    uint8_t unk04[4];
    Entry_141015810* entries;
    uint8_t unk010[0x1f8];
    uint32_t count;
    uint8_t unk20c[4];
    uint8_t minType;
    uint8_t maxType;
};

extern "C" uint8_t FUN_141009ac0(CombatCoverSearchData_141015810* data, int coverType);
extern "C" void FUN_1410144b0(void* output, uint16_t first, uint16_t last, int coverType,
                   uint8_t minType, uint8_t maxType);

static inline Entry_141015810* GetEntries_141015810(Entry_141015810** slot, uint32_t inlineFlag)
{
    if (inlineFlag)
        return reinterpret_cast<Entry_141015810*>(slot);
    return *slot;
}

void FUN_141015810(CombatCoverSearchData_141015810* data, CoverTable_141015810* table,
                   int coverType, uint16_t baseIndex, const uint8_t* wantedType,
                   const float* threshold, void* output)
{
    int type = coverType;

    if (FUN_141009ac0(data, coverType) >= 0xff)
        return;

    uint32_t searchFlags = data->flags;
    uint16_t i = 0;

    uint8_t mode = static_cast<uint8_t>(searchFlags >> 11);
    unsigned int ok = 1u;
    if ((mode & 1) != 0) {
        ok = (unsigned int)(type >= 6);
    } else if ((searchFlags & 5) == 0) {
        if (type < 3) return;
    }
    if (ok == 0) return;

    if (table->minType > *wantedType || table->maxType < *wantedType)
        return;

    uint16_t bestIndex = 0xffff;
    uint8_t minType = 0xff;
    uint8_t maxType = 0;
    float total = 0.0f;

    for (; i < table->count + 1; ++i) {
        if (i < table->count) {
            Entry_141015810** slot = &table->entries;
            uint32_t inlineFlag = table->flags >> 31;
            uint8_t cover = GetEntries_141015810(slot, inlineFlag)[i].type;
            if (cover != 0 && cover == *wantedType) {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                minType = (minType < cover) ? minType : cover;
                maxType = (maxType > cover) ? maxType : cover;
                total += GetEntries_141015810(slot, inlineFlag)[i].weight;
                continue;
            }
        }
        if (bestIndex != 0xffff) {
            if (total >= *threshold)
                FUN_1410144b0(output, baseIndex + bestIndex,
                              baseIndex + static_cast<uint16_t>(i - 1),
                              type, minType, maxType);
            bestIndex = 0xffff;
            minType = 0xff;
            maxType = 0;
            total = 0.0f;
        }
    }
}
}   // namespace f4m_141015810

// @f4 0x1410159c0
namespace f4m_1410159c0 {
// src: PC_PDB_2019 0x1410159c0

struct CoverSearchData_1410159c0 {
    uint32_t unk00;                  
    uint32_t flags;                  
};

struct Entry_1410159c0 {
    uint8_t quality;                 
    uint8_t unk01[3];                
    float weight;                    
};

struct CoverList_1410159c0 {
    uint32_t flags;                  
    Entry_1410159c0* entries;        
    uint8_t unk010[0x1f8];           
    uint32_t count;                  
    uint8_t unk20c[5];               
    uint8_t qualityLimit;            
};

extern "C" uint8_t FUN_141009ac0(CoverSearchData_1410159c0* search, int coverType);
extern "C" void FUN_1410144b0(void* output, uint16_t first, uint16_t last, int coverType,
                   uint8_t minQuality, uint8_t maxQuality);

static inline Entry_1410159c0* GetEntries_1410159c0(Entry_1410159c0** slot, uint32_t inlineFlag)
{
    if (inlineFlag)
        return reinterpret_cast<Entry_1410159c0*>(slot);
    return *slot;
}

void FUN_1410159c0(CoverSearchData_1410159c0* search, CoverList_1410159c0* list,
                   int coverType, uint16_t start, const uint8_t* minRequired,
                   const float* minScore, void* output)
{
    int type = coverType;

    if (FUN_141009ac0(search, coverType) >= 0xff)
        return;

    uint32_t searchFlags = search->flags;
    uint16_t i = 0;

    uint8_t mode = static_cast<uint8_t>(searchFlags >> 11);
    unsigned int ok = 1u;
    if ((mode & 1) != 0) {
        ok = (unsigned int)(type >= 6);
    } else if ((searchFlags & 5) == 0) {
        if (type < 3) return;
    }
    if (ok == 0) return;

    if (list->qualityLimit < *minRequired)
        return;

    uint16_t bestIndex = 0xffff;
    uint8_t minQuality = 0xff;
    uint8_t maxQuality = 0;
    float total = 0.0f;

    for (; i < list->count + 1; ++i) {
        if (i < list->count) {
            Entry_1410159c0** slot = &list->entries;
            uint32_t inlineFlag = list->flags >> 31;
            uint8_t quality = GetEntries_1410159c0(slot, inlineFlag)[i].quality;
            if (quality != 0 && quality >= *minRequired) {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                minQuality = (minQuality < quality) ? minQuality : quality;
                maxQuality = (maxQuality > quality) ? maxQuality : quality;
                total += GetEntries_1410159c0(slot, inlineFlag)[i].weight;
                continue;
            }
        }
        if (bestIndex != 0xffff) {
            if (total >= *minScore)
                FUN_1410144b0(output, start + bestIndex,
                              start + static_cast<uint16_t>(i - 1),
                              type, minQuality, maxQuality);
            bestIndex = 0xffff;
            minQuality = 0xff;
            maxQuality = 0;
            total = 0.0f;
        }
    }
}
}   // namespace f4m_1410159c0

// @f4 0x141015b60
namespace f4m_141015b60 {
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

// _lambda_162f7a337473832d7ea180cc388fd9e6_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest162f7a337473832d7ea180cc388fd9e6 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_162f7a337473832d7ea180cc388fd9e6_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141015b60(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141015b60<ShapeTest162f7a337473832d7ea180cc388fd9e6>(ShapeTest162f7a337473832d7ea180cc388fd9e6& functor)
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
}   // namespace f4m_141015b60

// @f4 0x141015c80
namespace f4m_141015c80 {
int FUN_141013e10(void* visitor, void** item);

// An object holding an array of pointers after its first field.
struct ItemList {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Visits every item in turn; stops at the first visit that does not return 1 and returns its result.
int FUN_141015c80(ItemList* list, void* visitor)
{
    void** it = 0;
    if (list->base.size)
        it = (void**)list->allocator.data;
    void** end = 0;
    if (list->base.size)
        end = (void**)list->allocator.data + list->base.size;
    int result = 1;
    for (; it != end; ++it) {
        result = FUN_141013e10(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141015c80

// @f4 0x141015cf0
namespace f4m_141015cf0 {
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
    BSContainer::ForEachResult FUN_141015cf0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141015cf0<ShapeTestd6403082ec5ce8cffc88897a6d88ebe1>(ShapeTestd6403082ec5ce8cffc88897a6d88ebe1& functor)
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
}   // namespace f4m_141015cf0

// @f4 0x141015dc0
namespace f4m_141015dc0 {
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

// _lambda_e9b7368c9227668896fd37172e22682a_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTeste9b7368c9227668896fd37172e22682a {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_e9b7368c9227668896fd37172e22682a_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141015dc0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141015dc0<ShapeTeste9b7368c9227668896fd37172e22682a>(ShapeTeste9b7368c9227668896fd37172e22682a& functor)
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
}   // namespace f4m_141015dc0

// @f4 0x141015e90
namespace f4m_141015e90 {
// FUN_141015e90: splits the list into runs separated by entries carrying the excluded flags,
// handing each run [start, end) to the visitor; stops when the visitor asks to.

struct RunEntry
{
    unsigned int unk00;
    unsigned int flags;
};

extern unsigned int DAT_1438a55e8;

struct RunVisitor;

unsigned int FUN_1410139d0(RunVisitor* a_visitor, unsigned short a_start, unsigned short a_end);

struct RunList
{
    unsigned int FUN_141015e90(RunVisitor* a_visitor);
    unsigned short FUN_1424aec40();
    RunEntry* FUN_1424aec50(unsigned short a_index);
};

unsigned int RunList::FUN_141015e90(RunVisitor* a_visitor)
{
    unsigned int result = 1;
    unsigned short start = 0;
    for (unsigned short i = start; i < FUN_1424aec40() && result == 1; ++i) {
        if (!(FUN_1424aec50(i)->flags & DAT_1438a55e8)) {
            result = FUN_1410139d0(a_visitor, start, i);
            start = i + 1;
        }
    }
    return result;
}
}   // namespace f4m_141015e90

// @f4 0x141015f50
namespace f4m_141015f50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();


    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatCoverLocation : public NiRefObject
{
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arRHS)
    {
        if (m_pObject != arRHS.m_pObject) {
            T* pOld = m_pObject;
            T* pObject = arRHS.m_pObject;
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;               // 00
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arData) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141015f50
template <>
bool CombatBlackboard::Get<NiPointer<CombatCoverLocation> >(const CombatBlackboardKey<NiPointer<CombatCoverLocation> >& arKey,
                                                          NiPointer<CombatCoverLocation>& arData) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0xffffffff;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        arData = *(NiPointer<CombatCoverLocation>*)Stack.GetData(uiOffset);
    const bool bresult = !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace f4m_141015f50
