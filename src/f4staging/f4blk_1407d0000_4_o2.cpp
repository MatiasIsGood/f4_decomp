// src/f4staging/f4blk_1407d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x1407d4080
namespace f4m_1407d4080 {
extern float DAT_143749f70;
extern unsigned char DAT_143749fc8[];
extern unsigned char DAT_143749fd0[];

uint8_t FUN_141ac8150(void*);
void FUN_141ac8a60(void*, uint32_t);
uint16_t FUN_141aedee0(float);

void FUN_1407d4080()
{
    if (FUN_141ac8150(DAT_143749fc8) != 0) {
        FUN_141ac8a60(DAT_143749fc8, FUN_141aedee0(DAT_143749f70));
    }
    if (FUN_141ac8150(DAT_143749fd0) != 0) {
        FUN_141ac8a60(DAT_143749fd0, FUN_141aedee0(DAT_143749f70));
    }
}
}   // namespace f4m_1407d4080

// @f4 0x1407d41f0
namespace f4m_1407d41f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d41f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d41f0

// @f4 0x1407d4270
namespace f4m_1407d4270 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d4270(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d4270

// @f4 0x1407d4300
namespace f4m_1407d4300 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407d4300(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407d4300

// @f4 0x1407d4320
namespace f4m_1407d4320 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407d4320(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407d4320

// @f4 0x1407d43b0
namespace f4m_1407d43b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407d43b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407d43b0

// @f4 0x1407d4400
namespace f4m_1407d4400 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407d4400(ManagedObject* const& object)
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
}   // namespace f4m_1407d4400

// @f4 0x1407d4480
namespace f4m_1407d4480 {
struct SamplePoint {
    float x, y, z;
    float squaredDistance(const SamplePoint& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
    void add(const SamplePoint& other) {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct SampleArray;
struct SampleIterator {
    SampleIterator(SampleArray& points, bool atEnd);
    SamplePoint* point;
    SampleIterator(const SampleIterator& other) : point(other.point) {}
    ~SampleIterator() {}
    bool operator!=(const SampleIterator& other) const { return point != other.point; }
};

struct SampleArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union { SamplePoint* heap; SamplePoint stored[9]; };
    BSTArrayBase count;
    SamplePoint* data() { return local ? stored : heap; }
    SampleIterator FUN_1407d6150(SampleIterator);  // Erase by moving the last point into the gap.
};

inline SampleIterator::SampleIterator(SampleArray& points, bool atEnd) {
    point = points.count.size == 0 ? 0 : points.data() + (atEnd ? points.count.size : 0);
}

enum VisitAction { Stop, Continue };

struct SampleStats {
    const SamplePoint& origin;
    float& maxDistance;
    SamplePoint*& farthest;
    SamplePoint& sum;
    const float& cutoff;
    VisitAction operator()(SamplePoint& point, bool& remove) const {
        const float distance = origin.squaredDistance(point);
        if (distance > maxDistance) {
            maxDistance = distance;
            farthest = &point;
        }
        sum.add(point);
        remove = distance > cutoff;
        return Continue;
    }
};

void FUN_1407d4480(SampleArray& points, SampleStats& visitor, bool unordered) {
    VisitAction action = Continue;
    SampleIterator it(points, false);
    while (it != SampleIterator(points, true) && action == Continue) {
        bool remove;
        action = visitor(*it.point, remove);
        if (remove) {
            if (unordered) {
                it = points.FUN_1407d6150(it);
            } else {
                unsigned index = static_cast<unsigned>(it.point - (points.local ? points.stored : points.heap));
                if (points.count.size == 1) {
                    if ((points.local ? points.stored : points.heap)) points.count.size = 0;
                } else {
                    unsigned remaining = points.count.size - index - 1;
                    points.count.MoveItems((points.local ? points.stored : points.heap), index, index + 1, remaining, sizeof(SamplePoint));
                    --points.count.size;
                }
                it.point = !points.count.size ? 0 : (points.local ? points.stored : points.heap) + index;
            }
        } else {
            ++it.point;
        }
    }
}
}   // namespace f4m_1407d4480

// @f4 0x1407d4850
namespace f4m_1407d4850 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

bool FUN_1407d4850(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const uint64_t lookupKey = key;
            HashEntry* previous = nullptr;
            do
            {
                if (entry->key == lookupKey)
                {
                    removed = true;
                    HashEntry* next = entry->next;
                    HashEntry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = nullptr;
                    }
                    else
                    {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(HashEntry), next, sizeof(HashEntry));
                        next->next = nullptr;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            }
            while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_1407d4850

// @f4 0x1407d4950
namespace f4m_1407d4950 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1407d4950
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_1407d4950

// @f4 0x1407d4a50
namespace f4m_1407d4a50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

class BSSoundHandle
{
public:
    bool Release(bool release);

    uint8_t unknown000[0x8];
};

struct SoundIDReleaseFunc
{
};

extern "C" void FUN_141ac8110(BSSoundHandle* handle);

class BSTArray
{
public:
    BSContainer::ForEachResult FUN_1407d4a50(SoundIDReleaseFunc& functor);

    BSSoundHandle* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::FUN_1407d4a50(SoundIDReleaseFunc& functor)
{
    BSSoundHandle* current = count == 0 ? 0 : entries;
    BSSoundHandle* end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        FUN_141ac8110(current);
        current->Release(true);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1407d4a50

// @f4 0x1407d4ab0
namespace f4m_1407d4ab0 {
enum ENUM_FORM_ID : int;

class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t uiUnknown1F;   // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public BSISoundCategory
{
public:
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint8_t ucCategoryFlags;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Mute(bool abMute, unsigned short ausFadeTime);
    void Unmute(bool abUnmute, unsigned short ausFadeTime);

    uint64_t uiHandle;
};

namespace {
struct UnderwaterCategoryManipulator
{
    void operator()(TESForm* apForm)
    {
        BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(apForm);
        if (pCategory && !pCategory->IsDeleted() && (pCategory->ucCategoryFlags & 1))
        {
            BSSoundCategoryHandle kHandle(pCategory);
            if (bMute)
                kHandle.Mute(true, 100);
            else
                kHandle.Unmute(true, 100);
        }
    }

    bool bMute;
};
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407d4ab0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, UnderwaterCategoryManipulator&);
}   // namespace f4m_1407d4ab0

// @f4 0x1407d4b50
namespace f4m_1407d4b50 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1407d4b50(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1407d4b50(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1407d4b50

// @f4 0x1407d4bc0
namespace f4m_1407d4bc0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in for the collection class (Q5 flagged until include/ has the class).
struct StoreItem {
    uint64_t unk00;     // +0x00
    uint64_t unk08;     // +0x08
    void* field10;      // +0x10
};

class CollectionStore {
public:
    uint32_t unk00;             // +0x00
    BSTArrayBase m_items;       // +0x04
    uint32_t unk08;             // +0x08
    uint32_t unk0c;             // +0x0C
    uint64_t unk10;             // +0x10
    uint64_t unk18;             // +0x18
    StoreItem* data;            // +0x20

    void FUN_1407d4bc0(void (*release)(StoreItem*, void*), bool freeData);
};

void CollectionStore::FUN_1407d4bc0(void (*release)(StoreItem*, void*), bool freeData)
{
    StoreItem* items = data;
    if (items) {
        uint32_t count = m_items.size;
        while (count != 0) {
            count--;
            if (items->field10) {
                release(items, &items->unk08);
                items->field10 = NULL;
            }
            items++;
        }
        if (freeData) {
            StoreItem* block = data;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            m_items.size = 0;
            data = NULL;
        }
    } else {
        m_items.size = 0;
    }
    unk08 = m_items.size;
    unk0c = m_items.size;
}
}   // namespace f4m_1407d4bc0

// @f4 0x1407d4c80
namespace f4m_1407d4c80 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1407d4c80
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1407d4c80* next;       // 0x10
};

// src: reasoned name
struct HashMap_1407d4c80
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1407d4c80* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_1407d4c80;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1407d54e0(EntryOwner_1407d4c80* owner, void* key, uint64_t value);
void FUN_141b0f450(uint64_t* global, int* flag);
struct OwnedObject;
void FUN_141b0f2e0(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void FUN_1407d4c80(HashMap_1407d4c80* map, EntryOwner_1407d4c80* owner, bool freeBuckets)
{
    MapEntry_1407d4c80* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1407d54e0(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1407d4c80

// @f4 0x1407d4d40
namespace f4m_1407d4d40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1407d5bb0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1407d4d40(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1407d4d40(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1407d5bb0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407d4d40

// @f4 0x1407d4eb0
namespace f4m_1407d4eb0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1407d4d40(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_1407d5eb0(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_1407d4eb0(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1407d4d40(table, table->entries, hash, key, arg1, arg2)) {
        FUN_1407d5eb0(table);
    }
}
}   // namespace f4m_1407d4eb0

// @f4 0x1407d4f40
namespace f4m_1407d4f40 {
void FUN_1407d5ca0(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_1407d4f40(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_1407d5ca0(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1407d4f40

// @f4 0x1407d4f90
namespace f4m_1407d4f90 {
extern "C" {
    void FUN_141b10d00(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* FUN_1407d4f90(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x78);
    return self;
}
}   // namespace f4m_1407d4f90
