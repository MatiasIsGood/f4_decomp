// src/f4staging/f4blk_141290000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x14129a140
namespace f4m_14129a140 {
extern const float DAT_142c89518;
extern float DAT_1438083c0;

struct NiPoint3_14129a140
{
    float x;
    float y;
    float z;
};

struct Source_14129a140
{
    char pad00[0x1b8];
    volatile float offset;
};

struct Inner_14129a140
{
    char pad00[0x1b0];
    void* camera;
};

struct Holder_14129a140
{
    Inner_14129a140* inner;
};

void FUN_141bad940(void* camera, const NiPoint3_14129a140* point, float* outX, float* outY, float tolerance);

struct LoadingProbe
{
    NiPoint3_14129a140* position;
    Source_14129a140* source;
    Holder_14129a140* holder;

    int FUN_14129a140(float a2);
};

int LoadingProbe::FUN_14129a140(float a2)
{
    float offset = a2 + source->offset;
    float extentY = position->y;
    float extentX = offset + position->x;
    float extentZ = position->z;

    NiPoint3_14129a140 extentTest;
    extentTest.y = extentY;
    extentTest.x = extentX;
    extentTest.z = extentZ;

    float screenX = 0.0f;
    float screenY = 0.0f;

    FUN_141bad940(holder->inner->camera, &extentTest, &screenX, &screenY, DAT_142c89518);

    if (!(screenX >= DAT_1438083c0))
        return -1;
    return screenX > DAT_1438083c0;
}
}   // namespace f4m_14129a140

// @f4 0x14129a3a0
namespace f4m_14129a3a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129a3a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a3a0

// @f4 0x14129a420
namespace f4m_14129a420 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129a420(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a420

// @f4 0x14129a4a0
namespace f4m_14129a4a0 {
extern void* DAT_1458d0800;
extern void FUN_14010d0b0(void*, void*, int);

bool FUN_14129a4a0(int* p1, void** p2)
{
    void* v = *p2;
    if (v) {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, v, *p1);
    }
    return false;
}
}   // namespace f4m_14129a4a0

// @f4 0x14129a520
namespace f4m_14129a520 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129a520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a520

// @f4 0x14129a5a0
namespace f4m_14129a5a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129a5a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a5a0

// @f4 0x14129a630
namespace f4m_14129a630 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14129a630(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14129a630

// @f4 0x14129a650
namespace f4m_14129a650 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14129a650(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14129a650

// @f4 0x14129a680
namespace f4m_14129a680 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14129a680 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14129a680 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14129a680* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14129a680* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14129a680(void* context, Entry14129a680** item)
{
    EntryManager14129a680* manager = DAT_1458cd0a0;
    Entry14129a680* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14129a680

// @f4 0x14129a6d0
namespace f4m_14129a6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14129a6d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14129a6d0

// @f4 0x14129a730
namespace f4m_14129a730 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14129a730(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14129a730

// @f4 0x14129a750
namespace f4m_14129a750 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_14129a750(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_14129a750

// @f4 0x14129a780
namespace f4m_14129a780 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14129a780(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14129a780

// @f4 0x14129a7a0
namespace f4m_14129a7a0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_14129a7a0(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_14129a7a0

// @f4 0x14129a7f0
namespace f4m_14129a7f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14129a7f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14129a7f0

// @f4 0x14129a840
namespace f4m_14129a840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14129a840(ManagedObject* const& object)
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
}   // namespace f4m_14129a840

// @f4 0x14129a8a0
namespace f4m_14129a8a0 {
class ScrapHeap;
class TESLoadScreen;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESLoadScreen* ItemPtr;
extern bool FUN_1404dff60(TESLoadScreen const *self);
namespace {
class LoadScreenSortFunc {
public:
    int operator()(const ItemPtr& item, const ItemPtr& pivot) const {
        if (FUN_1404dff60(item) && !FUN_1404dff60(pivot))
            return 1;
        if (!FUN_1404dff60(item) && FUN_1404dff60(pivot))
            return -1;
        return 0;
    }
};
}

template <>
// src: PC_PDB_2019 0x14129a8a0
unsigned ArrayPartitionRecursive<ItemPtr, LoadScreenSortFunc, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, const LoadScreenSortFunc& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_14129a8a0

// @f4 0x14129a9d0
namespace f4m_14129a9d0 {
class TESLoadScreen;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESLoadScreen* ItemPtr;
extern bool FUN_1404dff60(TESLoadScreen const *self);
namespace {
class LoadScreenSortFunc {
public:
    int operator()(const ItemPtr& item, const ItemPtr& pivot) const {
        if (FUN_1404dff60(item) && !FUN_1404dff60(pivot))
            return 1;
        if (!FUN_1404dff60(item) && FUN_1404dff60(pivot))
            return -1;
        return 0;
    }
};
}

template <>
// src: PC_PDB_2019 0x14129a9d0
unsigned ArrayPartitionRecursive<ItemPtr, LoadScreenSortFunc, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const LoadScreenSortFunc& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_14129a9d0

// @f4 0x14129ab00
namespace f4m_14129ab00 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_14129a8a0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_14129ab00(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_14129a8a0(sorter, data, low, high);
            if (pivot != 0)
                FUN_14129ab00(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14129ab00

// @f4 0x14129ab90
namespace f4m_14129ab90 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14129a9d0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_14129ab90(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14129a9d0(range, items, low, high);
        if (split != 0) {
            FUN_14129ab90(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_14129ab90
