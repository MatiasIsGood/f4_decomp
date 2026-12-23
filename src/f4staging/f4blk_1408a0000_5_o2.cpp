// src/f4staging/f4blk_1408a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1408a5030
namespace f4m_1408a5030 {
struct Cls_1408a5030 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Elem_1408a5030 {
    void* vtable;
    uint8_t unk08[0x24];
    uint32_t flags2c;
};

extern "C" int FUN_1408a5030(Cls_1408a5030* self)
{
    int32_t i = static_cast<int32_t>(self->count) - 1;
    if (i >= 0) {
        do {
            Elem_1408a5030* elem = static_cast<Elem_1408a5030*>(self->data[i]);
            uint8_t v = static_cast<uint8_t>(elem->flags2c >> 1);
            v = static_cast<uint8_t>(~v);
            if ((v & 1) != 0) {
                void** vt = static_cast<void**>(elem->vtable);
                typedef void (*Fn)(Elem_1408a5030*);
                Fn fn = reinterpret_cast<Fn>(vt[5]);
                fn(elem);
            }
            --i;
        } while (i >= 0);
    }
    return 1;
}
}   // namespace f4m_1408a5030

// @f4 0x1408a5080
namespace f4m_1408a5080 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* endOfChain;

    ScatterEntry* Find(ScatterEntry* entries, uint32_t hash, const uint64_t& key) const
    {
        ScatterEntry* result = 0;
        if (entries)
        {
            ScatterEntry* entry = entries + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != endOfChain);
            }
        }
        return result;
    }

    bool FUN_1408a5080(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint64_t& value) const;
};

bool ScatterTable::FUN_1408a5080(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint64_t& value) const
{
    const ScatterEntry* entry = Find(entries, hash, key);
    const bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1408a5080

// @f4 0x1408a51d0
namespace f4m_1408a51d0 {
// The key being looked up.  src: reasoned name
struct LookupKey
{
    uint64_t m_uField00;  // 0x00
    uint32_t m_uField08;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint64_t m_uField10;  // 0x10
};

// One element of the array.  src: reasoned name
struct Element
{
    uint64_t m_uField00;  // 0x00
    uint32_t m_uField08;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint64_t m_uField10;  // 0x10
};

// The object owning the array.  src: reasoned name
struct ElementOwner
{
    uint32_t m_uFlags;      // 0x00
    uint32_t m_uPad04;      // 0x04
    union
    {
        Element* m_pData;       // 0x08 when allocated
        Element m_aInline[2];   // 0x08 when inline
    };
    uint32_t m_uCount;      // 0x38
};

// src: reasoned name — looks the key up in the array.
bool FUN_1408a51d0(ElementOwner* self, LookupKey* key)
{
    uint32_t count = self->m_uCount;
    int32_t found = -1;

    for (uint32_t i = 0; i < count; ++i)
    {
        if (found != -1)
            break;

        Element* elements = (self->m_uFlags & 0x80000000)
                                ? self->m_aInline
                                : self->m_pData;
        Element* element = &elements[i];

        if (element->m_uField00 == key->m_uField00 &&
            element->m_uField08 == key->m_uField08 &&
            element->m_uField10 == key->m_uField10)
        {
            found = (int32_t)i;
        }
    }

    return found != -1;
}
}   // namespace f4m_1408a51d0

// @f4 0x1408a5250
namespace f4m_1408a5250 {
struct ConditionKey {
    void* form;
    uint32_t index;
    uint32_t pad0c;
    void* target;
};

struct ConditionKeyArray {
    __forceinline const ConditionKey* Data() const {
        return (capacityFlags & 0x80000000) ? reinterpret_cast<const ConditionKey*>(&storage) : storage.heap;
    }

    bool FUN_1408a5250(const ConditionKey& key) const;

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        ConditionKey* heap;
        uint8_t local[0x30];
    } storage;
    uint32_t size;
};

// Returns whether the array contains key.
bool ConditionKeyArray::FUN_1408a5250(const ConditionKey& key) const {
    uint32_t count = size;
    int32_t index = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (index != -1) {
            break;
        }
        const ConditionKey& entry = Data()[i];
        if (entry.form == key.form && entry.index == key.index && entry.target == key.target) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1408a5250

// @f4 0x1408a5690
namespace f4m_1408a5690 {
struct TableKey { uint64_t value; };
struct TableValue { void* object; };

struct TableEntry
{
    TableKey key;
    TableValue value;
    TableEntry* next;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

struct ScatterTable
{
    uint32_t capacityLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    TableEntry* chainEnd;
    MemoryManager* allocator;
    TableEntry* entries;

    void FUN_1408a5690(void (*dispose)(TableKey&, TableValue&), bool releaseStorage);
};

void ScatterTable::FUN_1408a5690(void (*dispose)(TableKey&, TableValue&), bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                dispose(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    nextFree = capacity;
}
}   // namespace f4m_1408a5690

// @f4 0x1408a5750
namespace f4m_1408a5750 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1408a5750(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1408a5750

// @f4 0x1408a5810
namespace f4m_1408a5810 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1408a5810(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1408a5810

// @f4 0x1408a58d0
namespace f4m_1408a58d0 {
struct MemoryManager;
struct ArrayStorageMode
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[6];
    };

    void* Data()
    {
        if (capacityAndFlags & 0x80000000u)
            return inlineData;
        return heapData;
    }
};

struct ArrayElementState
{
    uint32_t count;
};

struct BucketValue
{
    ArrayStorageMode storage;
    ArrayElementState elements;
};

struct Bucket
{
    uint64_t key;
    BucketValue* value;
    Bucket* next;
};

struct BucketTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    void FUN_1408a58d0(void*, bool releaseBuckets);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);
void FUN_141b11be0(ArrayStorageMode*);
void FUN_141b10fc0(ArrayElementState*);

inline void FreeTableMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

inline void DestroyBucketValue(BucketValue* value)
{
    if (value->storage.Data())
    {
        FUN_141b11be0(&value->storage);
        value->elements.count = 0;
    }
    FUN_141b10fc0(&value->elements);
}

void BucketTable::FUN_1408a58d0(void*, bool releaseBuckets)
{
    Bucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; ++bucket)
        {
            --remaining;
            if (bucket->next)
            {
                BucketValue* value = bucket->value;
                if (value)
                {
                    DestroyBucketValue(value);
                    FreeTableMemory(value);
                }
                bucket->next = 0;
            }
        }
        if (releaseBuckets)
        {
            FreeTableMemory(buckets);
            capacity = 0;
            buckets = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeHint = capacity;
}
}   // namespace f4m_1408a58d0

// @f4 0x1408a59f0
namespace f4m_1408a59f0 {
class ResultSource;
class ResultValue;

ResultValue* FUN_14108b190(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void FUN_1408a59f0(ResultSource* source, ResultValue** out)
{
    *out = FUN_14108b190(source);
}
}   // namespace f4m_1408a59f0

// @f4 0x1408a5a10
namespace f4m_1408a5a10 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408a5a10(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408a5a10

// @f4 0x1408a5a50
namespace f4m_1408a5a50 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408a5a50(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408a5a50

// @f4 0x1408a5a90
namespace f4m_1408a5a90 {
class ResultSource;
class ResultValue;

ResultValue* FUN_14108b190(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void FUN_1408a5a90(ResultSource* source, ResultValue** out)
{
    *out = FUN_14108b190(source);
}
}   // namespace f4m_1408a5a90

// @f4 0x1408a5ab0
namespace f4m_1408a5ab0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408a5ab0(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408a5ab0

// @f4 0x1408a5af0
namespace f4m_1408a5af0 {
class ResultSource;
class ResultValue;

ResultValue* FUN_14108b190(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void FUN_1408a5af0(ResultSource* source, ResultValue** out)
{
    *out = FUN_14108b190(source);
}
}   // namespace f4m_1408a5af0
