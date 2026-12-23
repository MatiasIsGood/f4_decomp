// src/f4staging/f4blk_140150000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x14015d1b0
namespace f4m_14015d1b0 {
// src: PC_PDB_2019 0x14015d1b0

class TESForm
{
public:
    char cPad0[0x1a];
    unsigned char ucFormType;
    char cPad1[0x68 - 0x1b];
};

class TESLeveledList
{
public:
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);
};

TESLeveledList* TESLeveledList::GetFormAsLeveledList(TESForm* apForm)
{
    if (apForm != 0)
    {
        const unsigned int uiFormType = apForm->ucFormType;

        switch (uiFormType)
        {
        case 0x2e:
            return (TESLeveledList*)((char*)apForm + 0x68);

        case 0x38:
            return (TESLeveledList*)((char*)apForm + 0x68);

        case 0x55:
            return (TESLeveledList*)((char*)apForm + 0x68);
        }
    }
    else
    {
        return 0;
    }

    return 0;
}
}   // namespace f4m_14015d1b0

// @f4 0x14015d490
namespace f4m_14015d490 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_140d09aa0(void* self, void* item, uint32_t a);

struct Src_14015d490 {
    uint8_t unk00[0x20];
    void** items;
    uint8_t count;
};

struct Dst_14015d490 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Item_14015d490 {
    uint8_t unk00[0x10];
    uint16_t u10;
    uint16_t u12;
};

extern "C" void FUN_14015d490(Src_14015d490* src, Dst_14015d490* dst)
{
    if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(dst) + 0x1b) & 0x80000000U) == 0) {
        return;
    }

    uint8_t first = src->count;
    uint32_t idx = dst->size + 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = first;
    dst->size = idx;

    uint32_t i = 0;
    if (src->count > 0) {
        do {
            void** items = src->items;
            Item_14015d490* item = reinterpret_cast<Item_14015d490*>(items[i]);
            FUN_140d09aa0(dst, *reinterpret_cast<void**>(item), 0);

            items = src->items;
            item = reinterpret_cast<Item_14015d490*>(items[i]);
            uint32_t idx2 = dst->size + 2;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint16_t v12 = item->u12;
            if (idx2 > dst->capacity) {
                FUN_140d0a110(dst, idx2);
            }
            *reinterpret_cast<uint16_t*>(dst->data + dst->size) = v12;
            dst->size = idx2;

            items = src->items;
            item = reinterpret_cast<Item_14015d490*>(items[i]);
            uint32_t idx3 = dst->size + 2;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint16_t v10 = item->u10;
            if (idx3 > dst->capacity) {
                FUN_140d0a110(dst, idx3);
            }
            *reinterpret_cast<uint16_t*>(dst->data + dst->size) = v10;
            dst->size = idx3;

            ++i;
        } while (i < src->count);
    }
}
}   // namespace f4m_14015d490

// @f4 0x14015d5a0
namespace f4m_14015d5a0 {
struct SavedForm;

struct SavedFormReference
{
    uint32_t formId;
    uint32_t referenceKind;
    void* owningPlugin;
    SavedForm* resolvedForm;
    uint32_t flags;
    uint32_t resolutionState;
    uint8_t resolutionFlags;
};

struct ImportStream
{
    void* operations;
    const uint8_t* data;
    uint64_t chunkPosition;
    uint64_t chunkSize;
    uint32_t bufferSize;
    uint32_t cursor;
    SavedFormReference owner;
};

struct FormImportTable
{
    void* operations;
    void* owner;
    void* entries;
    void* index;
    void* allocator;
    uint8_t entryCount;
};

void FUN_14015d1e0(FormImportTable* table);
void FUN_140d06e20(ImportStream* stream, void* output, uint32_t size, uint32_t outputSize);
void FUN_140d06bc0(ImportStream* stream, uint32_t* formId);
SavedForm* FUN_140152c90(uint32_t formId);
SavedForm* FUN_140d06430(SavedFormReference* reference);
void FUN_14015d3d0(FormImportTable* table, SavedForm* owner, uint16_t firstIndex,
                  uint16_t secondIndex, SavedForm* form);

void FUN_14015d5a0(FormImportTable* table, ImportStream* stream)
{
    if (stream->owner.flags & 0x80000000u)
    {
        if (table->entryCount > 0)
            FUN_14015d1e0(table);

        uint8_t remaining = 0;
        FUN_140d06e20(stream, &remaining, sizeof(remaining), sizeof(remaining));
        while (remaining != 0)
        {
            --remaining;
            uint16_t secondIndex = 0;
            uint16_t firstIndex = 0;
            uint32_t formId = 0;
            FUN_140d06bc0(stream, &formId);

            SavedForm* form = FUN_140152c90(formId);
            FUN_140d06e20(stream, &firstIndex, sizeof(firstIndex), sizeof(firstIndex));
            FUN_140d06e20(stream, &secondIndex, sizeof(secondIndex), sizeof(secondIndex));
            if (form)
                FUN_14015d3d0(table, FUN_140d06430(&stream->owner), firstIndex, secondIndex, form);
        }
    }
}
}   // namespace f4m_14015d5a0

// @f4 0x14015d6b0
namespace f4m_14015d6b0 {
struct FUN_14015d6b0_Item
{
    uint8_t  unk00[0x44];
    uint32_t flags; // 0x44
};

// Reasoned: handles the item only when its top flag bit is set.
struct FUN_14015d6b0_Owner
{
    void FUN_14015d1e0(FUN_14015d6b0_Item* item);
    void FUN_14015d6b0(FUN_14015d6b0_Item* item);
};

void FUN_14015d6b0_Owner::FUN_14015d6b0(FUN_14015d6b0_Item* item)
{
    if (item->flags & 0x80000000)
        FUN_14015d1e0(item);
}
}   // namespace f4m_14015d6b0

// @f4 0x14015da90
namespace f4m_14015da90 {
// Visitor step: forms of type 4 are passed to the captured target; always continues.
// src: reasoned name unknown; kept as the placeholder.

struct Form14015da90 {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

void FUN_14015b370(void* target, Form14015da90* form);

struct Visitor14015da90 {
    void* target;

    uint32_t FUN_14015da90(Form14015da90* form);
};

uint32_t Visitor14015da90::FUN_14015da90(Form14015da90* form)
{
    if (form && form->formType == 4)
        FUN_14015b370(target, form);
    return 1;
}
}   // namespace f4m_14015da90

// @f4 0x14015dac0
namespace f4m_14015dac0 {
extern float DAT_1436d7900;
extern float DAT_1436d7918;
extern float DAT_1436d7930;
extern float DAT_1436d7948;
extern float DAT_1436d7960;
extern float DAT_1436d7978;
extern float DAT_1436d7990;
extern float DAT_1436d79a8;
extern float DAT_1436d79c0;
extern int32_t DAT_1436d79d8;

class BGSKeyword;
extern BGSKeyword* DAT_1458d41d0;

namespace BSRandom {
    float Float0To1();
    unsigned int UnsignedInt(unsigned int aMax);
}

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond)
        : first(aFirst), second(aSecond)
    {}

    T1 first;
    T2 second;
};

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pAllocator;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(this->pData); }
    const T* Data() const { return static_cast<const T*>(this->pData); }

    uint32_t Find(const BGSKeyword* aKeyword) const
    {
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (aKeyword == Data()[i].first) {
                found = i;
            }
        }
        return found;
    }

    template <class A1, class A2>
    uint32_t Add(const A1& a1, const A2& a2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (&Data()[index]) T(a1, a2);
        }
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int>> KeywordChanceA;
};

// src: PC_PDB_2019 0x14015dac0
namespace {
void RunEpicAdjustment(unsigned short aPlayerLevel, int& arTargetLevel, INSTANCE_FILTER& arOutInstanceFilter)
{
    float playerLevel = static_cast<float>(aPlayerLevel);
    float targetLevel = static_cast<float>(arTargetLevel);

    float minLevel = DAT_1436d7918 * playerLevel + DAT_1436d7900 + DAT_1436d7930 + DAT_1436d7948 * targetLevel;
    float maxLevel = DAT_1436d7978 * playerLevel + DAT_1436d7960 + DAT_1436d7990 + DAT_1436d79a8 * targetLevel;
    float curve = DAT_1436d79c0;
    float roll = powf(BSRandom::Float0To1(), curve);
    arTargetLevel = static_cast<int>(minLevel + roll * (maxLevel - minLevel));

    if (DAT_1458d41d0 && static_cast<int>(BSRandom::UnsignedInt(100)) < DAT_1436d79d8) {
        BGSKeyword* keyword = DAT_1458d41d0;
        if (arOutInstanceFilter.KeywordChanceA.Find(keyword) == 0xFFFFFFFF) {
            arOutInstanceFilter.KeywordChanceA.Add(keyword, 100u);
        }
    }
}
}
}   // namespace f4m_14015dac0

// @f4 0x14015dc60
namespace f4m_14015dc60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14015dc60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14015dc60

// @f4 0x14015dce0
namespace f4m_14015dce0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14015dce0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14015dce0

// @f4 0x14015dd70
namespace f4m_14015dd70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14015dd70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14015dd70

// @f4 0x14015ddc0
namespace f4m_14015ddc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14015ddc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14015ddc0

// @f4 0x14015de40
namespace f4m_14015de40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14015de40(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14015de40

// @f4 0x14015de60
namespace f4m_14015de60 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14015de60(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14015de60

// @f4 0x14015deb0
namespace f4m_14015deb0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_14015deb0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_14015deb0(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_14015deb0::FUN_14015deb0(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_14015deb0

// @f4 0x14015df30
namespace f4m_14015df30 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14015df30: hash a 64-bit value with the supplied seed.
uint32_t FUN_14015df30(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14015df30

// @f4 0x14015df50
namespace f4m_14015df50 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_14015df50(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_14015df50

// @f4 0x14015df70
namespace f4m_14015df70 {
class ScrapHeap;
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x14015df70
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTTuple<BGSKeyword*, unsigned> KeywordItem;
typedef BSTArray<KeywordItem, BSScrapArrayAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, ArrayEqualFunctor<KeywordItem, KeywordItem>, BSScrapArrayAllocator, BSScrapArrayAllocator>(
    const KeywordArray&, const KeywordArray&, const ArrayEqualFunctor<KeywordItem, KeywordItem>&);
}   // namespace f4m_14015df70

// @f4 0x14015dfe0
namespace f4m_14015dfe0 {
struct Element_14015dfe0
{
    uint64_t first;             // 0x00
    uint32_t second;            // 0x08
    uint32_t pad;

    bool operator==(const Element_14015dfe0& other) const
    {
        return first == other.first && second == other.second;
    }
};

struct Array_14015dfe0
{
    char pad[8];
    Element_14015dfe0* data;    // 0x08
    char pad2[0x18 - 0x10];
    uint32_t size;              // 0x18

    bool FUN_14015dfe0(const Array_14015dfe0* other) const;
};

bool Array_14015dfe0::FUN_14015dfe0(const Array_14015dfe0* other) const
{
    bool equal = false;
    if (other->size == size)
    {
        equal = true;
        for (uint32_t i = 0; i < size && equal; ++i)
            equal = data[i] == other->data[i];
    }
    return equal;
}
}   // namespace f4m_14015dfe0
