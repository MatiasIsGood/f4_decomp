// src/f4staging/f4blk_1426e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1426e7070
namespace f4m_1426e7070 {
class BSStorage;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSScript {
class BoundScript;
struct IHandleReaderWriter;

class ObjectBindPolicy {
    friend class ObjBindPolicyInternal;
protected:
    static bool WriteBoundInfo(BSStorage&, const IHandleReaderWriter&, const BoundScript*);
};

class ObjBindPolicyInternal : public ObjectBindPolicy {
public:
    class WriteAttachmentFunctor {
    public:
        BSContainer::ForEachResult operator()(const BoundScript* script) const {
            WriteBoundInfo(rStorage, HandleReaderWriter, script);
            return BSContainer::kContinue;
        }

        BSStorage& rStorage;
        const IHandleReaderWriter& HandleReaderWriter;
    };
};
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSScrapArrayAllocator {
protected:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* current = nullptr) : current(current) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }

    private:
        T* current;
    };

    iterator begin() {
        if (!size) {
            return iterator();
        }
        return iterator(static_cast<T*>(this->data));
    }

    iterator end() {
        if (!size) {
            return iterator();
        }
        return iterator(static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;
typedef BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor WriteAttachmentFunctor;

// src: PC_PDB_2019 0x1426e7070
template <>
template <>
BSContainer::ForEachResult BSTArray<BoundScriptPtr, BSScrapArrayAllocator>::ForEach<WriteAttachmentFunctor>(
    WriteAttachmentFunctor& functor) {
    for (const BoundScriptPtr& script : *this) {
        if (functor(script.get()) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1426e7070

// @f4 0x1426e70d0
namespace f4m_1426e70d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};

namespace ObjBindPolicyInternal {
// Works out the saved size of properties.  src: modding community (Buffout 4 PDB, name)
class CalculatePropertySizeFunctor {
public:
    // BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor::CalculatePropertySize  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_1426e62d0(BSFixedString& name, BoundScript::SimpleValue& value);
};
}
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_478989bab2b954b9c5ffc12034a88c04_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1426e70d0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_478989bab2b954b9c5ffc12034a88c04_: adds up the size of each property (its type has no name in C++).
struct AddPropertySizes {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSScript::BoundScript::SimpleValue& value)
    {
        total += calculator.FUN_1426e62d0(name, value);
        return BSContainer::kContinue;
    }

    uint32_t& total;
    BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor& calculator;
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::FUN_1426e70d0<AddPropertySizes>(AddPropertySizes& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1426e70d0

// @f4 0x1426e7180
namespace f4m_1426e7180 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace BSScript {
// Reads and writes object handles.  src: RTTI
class IHandleReaderWriter;

// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};

// How script objects are bound to game objects.  src: RTTI
class ObjectBindPolicy {
public:
    // BSScript::ObjectBindPolicy::WritePropertyValue  // src: modding community (Buffout 4 PDB)
    static bool FUN_1426e5b90(BSStorage& storage, IHandleReaderWriter& handles, BSFixedString& name, BoundScript::SimpleValue& value);
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e352e1dbce757d21dde233875143b6f8_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1426e7180(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e352e1dbce757d21dde233875143b6f8_: writes each property until one fails (its type has no name in C++).
struct WriteProperties {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSScript::BoundScript::SimpleValue& value)
    {
        ok = ok && BSScript::ObjectBindPolicy::FUN_1426e5b90(storage, handles, name, value);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
    BSScript::IHandleReaderWriter& handles;
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::FUN_1426e7180<WriteProperties>(WriteProperties& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1426e7180

// @f4 0x1426e7510
namespace f4m_1426e7510 {
struct Entry_1426e7510
{
    char data[0x20];
    char& first() { return data[0]; }
};

struct Table_1426e7510
{
    char pad00[0x10];
    uint32_t sizeBits;          // 0x10: entry count in the upper bits
    uint32_t pad14;
    Entry_1426e7510 entries[1]; // 0x18
};

uint32_t FUN_1426e62d0(uint32_t* accumulator, void* first, void* second);

int FUN_1426e7510(Table_1426e7510* table, uint32_t* total)
{
    uint32_t count = table->sizeBits >> 3;
    for (uint32_t i = 0; i < count; ++i)
        *total += FUN_1426e62d0(total, &table->entries[i].data[0], &table->entries[i].data[8]);
    return 1;
}
}   // namespace f4m_1426e7510

// @f4 0x1426e7570
namespace f4m_1426e7570 {
// src: PC_PDB_2019 0x1426e7570

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class BSStorage
    {
    };

    class IHandleReaderWriter
    {
    };

    class BoundScript
    {
    public:
        struct SimpleValue
        {
            uint64_t unk00;  // 0x00
            uint64_t unk08;  // 0x08
            uint64_t unk10;  // 0x10
        };

        struct Property
        {
            BSFixedString Name;    // 0x00
            SimpleValue Value;     // 0x08
        };

        uint64_t unk00;       // 0x00
        BSFixedString sType;  // 0x08
        uint32_t eDiffType : 3;        // 0x10
        uint32_t uiPropertyCount : 29; // 0x10

        template <class Functor>
        BSContainer::ForEachResult ForEachProperty(Functor& arFunc) const;
    };

    namespace ObjBindPolicyInternal
    {
        class WritePropertyFunctor;
    }
}

bool FUN_1426e5b90(BSScript::BSStorage& arStorage, const BSScript::IHandleReaderWriter& arReaderWriter,
                   const BSFixedString& arName, const BSScript::BoundScript::SimpleValue& arValue);

namespace BSScript
{
    namespace ObjBindPolicyInternal
    {
        class WritePropertyFunctor
        {
        public:
            BSContainer::ForEachResult operator()(const BoundScript::Property& arProperty)
            {
                bSuccess = bSuccess && FUN_1426e5b90(rStorage, HandleReaderWriter, arProperty.Name, arProperty.Value);
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }

            BSStorage& rStorage;                           // 0x00
            const IHandleReaderWriter& HandleReaderWriter;  // 0x08
            bool bSuccess;                                 // 0x10
        };
    }
}

template <class Functor>
BSContainer::ForEachResult BSScript::BoundScript::ForEachProperty(Functor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const uint32_t uiCount = uiPropertyCount;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = arFunc(((const Property*)((const char*)this + 0x18))[i]);
    }
    return eResult;
}

template BSContainer::ForEachResult BSScript::BoundScript::ForEachProperty<BSScript::ObjBindPolicyInternal::WritePropertyFunctor>(
    BSScript::ObjBindPolicyInternal::WritePropertyFunctor& arFunc) const;
}   // namespace f4m_1426e7570

// @f4 0x1426e7600
namespace f4m_1426e7600 {
struct ScatterValue1426e7600 {
    void* first;
    void* second;
};

void FUN_1426e9520(ScatterValue1426e7600& out, const ScatterValue1426e7600* value);

struct ScatterEntry1426e7600 {
    uint64_t key;
    ScatterValue1426e7600 value;
    ScatterEntry1426e7600* next;
};

struct ScatterTable1426e7600 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry1426e7600* sentinel;

    bool GetImpl(ScatterEntry1426e7600* entries, uint32_t hash, const uint64_t& key, ScatterValue1426e7600& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable1426e7600::GetImpl(ScatterEntry1426e7600* entries, uint32_t hash, const uint64_t& key,
                                    ScatterValue1426e7600& out)
{
    ScatterEntry1426e7600* result = 0;
    if (entries) {
        ScatterEntry1426e7600* e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        FUN_1426e9520(out, &result->value);
    return found;
}
}   // namespace f4m_1426e7600

// @f4 0x1426e7670
namespace f4m_1426e7670 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_1412dcc10(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1426e7670(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_1412dcc10(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1426e7670

// @f4 0x1426e76e0
namespace f4m_1426e76e0 {
struct MemoryManager;
struct TableAllocator;
struct EntryValue;

struct FixedString
{
    const char* text;
};

struct EntryValue
{
    long referenceCount;
    FixedString name;
};

struct TableEntry
{
    FixedString key;
    EntryValue* value;
    TableEntry* chainLink;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b14580(TableAllocator* allocator, TableEntry* entries);
void FUN_141b41e60(FixedString* text);
void FUN_1426ff320(EntryValue* value);

struct EntryTable
{
    typedef void (*EntryCallback)(const FixedString* key, EntryValue** value);

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearch;
    TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* entries;

    void FUN_1426e76e0(EntryCallback callback, bool releaseStorage);
};

void EntryTable::FUN_1426e76e0(EntryCallback callback, bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->chainLink)
                {
                    callback(&entry->key, &entry->value);
                    EntryValue* value = entry->value;
                    entry->chainLink = 0;
                    if (value && _InterlockedDecrement(&value->referenceCount) == 0)
                    {
                        FUN_1426ff320(value);
                        FUN_141b41e60(&value->name);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, value, false);
                    }
                    FUN_141b41e60(&entry->key);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            FUN_141b14580(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeSearch = capacity;
}
}   // namespace f4m_1426e76e0

// @f4 0x1426e77e0
namespace f4m_1426e77e0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct ValueHandle_1426e77e0
{
    void* unk00;
};

void FUN_140cf8360(ValueHandle_1426e77e0* value);

struct MapEntry_1426e77e0
{
    BSFixedString key;              // 0x00
    ValueHandle_1426e77e0 value;    // 0x08
    uint64_t unk10;
    MapEntry_1426e77e0* next;       // 0x18
};

// src: reasoned name
struct HashMap_1426e77e0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1426e77e0* buckets;    // 0x20
};

typedef void (*EntryCallback_1426e77e0)(MapEntry_1426e77e0* entry, ValueHandle_1426e77e0* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1426e77e0(HashMap_1426e77e0* map, EntryCallback_1426e77e0 callback, bool freeBuckets)
{
    MapEntry_1426e77e0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    FUN_140cf8360(&entry->value);
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1426e77e0

// @f4 0x1426e78a0
namespace f4m_1426e78a0 {
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;

void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b41e60(void*) throw();
void FUN_1426ea030(void*);
void FUN_1426ff320(void*);

struct BoundScript { volatile long refCount; };

struct SharedArray
{
    int type;
    uint8_t pad4[0x4];
    BoundScript* script;
};

struct EntryView
{
    uint8_t pad0[0x8];
    uint8_t* occupied;
};

struct ClearAttachedScriptsFunctor {};

static inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, memory, false);
}

static inline void ReleaseScript(BoundScript* script)
{
    if (script != 0 && _InterlockedDecrement(&script->refCount) == 0)
    {
        FUN_1426ff320(script);
        FUN_141b41e60((uint8_t*)script + 8);
        FreeMemory(script);
    }
}

struct BSTScatterTableBase
{
    uint8_t pad0[0x4];
    unsigned int m4;
    unsigned int m8;
    unsigned int mc;
    uint8_t pad10[0x10];
    uint8_t* pTable;

    void FUN_1426e78a0(ClearAttachedScriptsFunctor& aFunctor, bool abFreeMemory);
};

void BSTScatterTableBase::FUN_1426e78a0(ClearAttachedScriptsFunctor& aFunctor, bool abFreeMemory)
{
    uint8_t* nullPtr = 0;
    uint8_t* entry = pTable;
    if (entry != nullPtr)
    {
        unsigned int remaining = m4;
        if (remaining != 0)
        {
            entry += 0x10;
            do
            {
                --remaining;
                if ((&((EntryView*)entry)->occupied)[0] != nullPtr)
                {
                    SharedArray array;
                    int type = *(int*)((uint8_t*)entry - 8);
                    (&array.type)[0] = type;
                    if (type == 1)
                    {
                        (&array.script)[0] = *(BoundScript**)entry;
                        if ((&array.script)[0] != 0)
                            _InterlockedIncrement(&(&array.script)[0]->refCount);
                    }
                    else
                    {
                        (&array.script)[0] = *(BoundScript**)entry;
                    }
                    FUN_1426ea030(&array);
                    if ((&array.type)[0] == 1)
                        ReleaseScript((&array.script)[0]);
                    auto t1 = (EntryView*)entry;
                    (&(t1)->occupied)[0] = nullPtr;
                    if (*(int*)((uint8_t*)entry - 8) == 1)
                        ReleaseScript(*(BoundScript**)entry);
                }
                entry += 0x20;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            FreeMemory(pTable);
            m4 = 0;
            pTable = nullPtr;
        }
    }
    else
    {
        m4 = 0;
    }
    m8 = m4;
    mc = m4;
}
}   // namespace f4m_1426e78a0

// @f4 0x1426e7bb0
namespace f4m_1426e7bb0 {
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct ErrorReporter;
struct ErrorReporterDispatch
{
    void (*precedingMethods[61])();
    void (*Log)(ErrorReporter* reporter, CachedMessage* message, uint32_t severity);
};

struct ErrorReporter
{
    const ErrorReporterDispatch* dispatch;
};

extern const void* DAT_142d8dce0[];

void FUN_14270a120(CachedMessage* message);
void FUN_14270a140(CachedMessage* message);
void FUN_141b41ca0(StringReference* string);
void FUN_141b41e60(StringReference* string);

void FUN_1426e7bb0(ErrorReporter* reporter, const char* text, uint32_t severity)
{
    CachedMessage message;
    FUN_14270a120(&message);
    message.text = text;
    message.dispatch = DAT_142d8dce0;
    FUN_141b41ca0(&message.cachedText);
    reporter->dispatch->Log(reporter, &message, severity);
    FUN_141b41e60(&message.cachedText);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426e7bb0

// @f4 0x1426e7c30
namespace f4m_1426e7c30 {
struct FixedStr_1426e7c30 {
    void* pData;
};

struct RefObj_1426e7c30 {
    volatile long refCount;
};

struct SmartPtr_1426e7c30 {
    RefObj_1426e7c30* ptr;
    __forceinline SmartPtr_1426e7c30(const SmartPtr_1426e7c30& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void FUN_141b41d70(FixedStr_1426e7c30* dst, const FixedStr_1426e7c30* src);
void FUN_1412dcc10(SmartPtr_1426e7c30* dst, const SmartPtr_1426e7c30* src);
}

struct ScatterEntry_1426e7c30;
extern "C" void FUN_1426ea220(ScatterEntry_1426e7c30* dst, ScatterEntry_1426e7c30* next, const FixedStr_1426e7c30* key, const SmartPtr_1426e7c30* value);

struct ScatterEntry_1426e7c30 {
    FixedStr_1426e7c30 key;
    SmartPtr_1426e7c30 value;
    ScatterEntry_1426e7c30* next;

    __forceinline ScatterEntry_1426e7c30(ScatterEntry_1426e7c30* nextEntry, const FixedStr_1426e7c30& newKey, const SmartPtr_1426e7c30& newValue)
        : value(newValue) {
        FUN_141b41d70(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_1426e7c30 {
    void* pData;
    __forceinline FixedStrWrap_1426e7c30(const FixedStrWrap_1426e7c30& o) {
        FUN_141b41d70((FixedStr_1426e7c30*)this, (const FixedStr_1426e7c30*)&o);
    }
};

struct ScatterEntryB_1426e7c30 {
    FixedStrWrap_1426e7c30 key;
    SmartPtr_1426e7c30 value;
    ScatterEntryB_1426e7c30* next;

    __forceinline ScatterEntryB_1426e7c30(ScatterEntryB_1426e7c30* nextEntry, const FixedStrWrap_1426e7c30& newKey, const SmartPtr_1426e7c30& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1426e7c30;
extern ScatterEntryB_1426e7c30* FUN_1426ea640(ScatterTable_1426e7c30* table, ScatterEntryB_1426e7c30* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1426e7c30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_1426e7c30* sentinel;
    bool SetAt(ScatterEntryB_1426e7c30* entries, uint32_t hash, const FixedStrWrap_1426e7c30* key, const SmartPtr_1426e7c30* value);
};

// src: PC_PDB_2019 0x1426e7c30
bool ScatterTable_1426e7c30::SetAt(ScatterEntryB_1426e7c30* entries, uint32_t hash, const FixedStrWrap_1426e7c30* key, const SmartPtr_1426e7c30* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_1426e7c30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_1426e7c30(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_1426e7c30* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_1412dcc10(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_1426e7c30* freeEntry = FUN_1426ea640(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_1426e7c30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1426ea220((ScatterEntry_1426e7c30*)freeEntry, (ScatterEntry_1426e7c30*)entry->next, (const FixedStr_1426e7c30*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_1426e7c30), entry, sizeof(ScatterEntryB_1426e7c30));
                        home->next = freeEntry;
                        FUN_1426ea220((ScatterEntry_1426e7c30*)entry, (ScatterEntry_1426e7c30*)sentinel, (const FixedStr_1426e7c30*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e7c30

// @f4 0x1426e7f30
namespace f4m_1426e7f30 {
struct FixedStr_1426e7f30 { void* pData; };
struct ValObj_1426e7f30 {
    uint64_t unk00[3];
};

extern "C" {
void FUN_141b41d70(FixedStr_1426e7f30* dst, const FixedStr_1426e7f30* src);
void FUN_1426fd360(ValObj_1426e7f30* dst, const ValObj_1426e7f30* src);
void FUN_1426fd5f0(ValObj_1426e7f30* dst, const ValObj_1426e7f30* src);
}

struct ScatterEntry_1426e7f30;
extern "C" void FUN_1426ea2d0(ScatterEntry_1426e7f30* dst, ScatterEntry_1426e7f30* next, const FixedStr_1426e7f30* key, const ValObj_1426e7f30* value);

struct ScatterEntry_1426e7f30 {
    FixedStr_1426e7f30 key;
    ValObj_1426e7f30 value;
    ScatterEntry_1426e7f30* next;
    __forceinline ScatterEntry_1426e7f30(ScatterEntry_1426e7f30* nextEntry, const FixedStr_1426e7f30& newKey, const ValObj_1426e7f30& newValue) {
        FUN_141b41d70(&key, &newKey);
        FUN_1426fd360(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1426e7f30;
extern ScatterEntry_1426e7f30* FUN_1426ea6f0(ScatterTable_1426e7f30* table, ScatterEntry_1426e7f30* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1426e7f30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e7f30* sentinel;
    bool SetAt(ScatterEntry_1426e7f30* entries, uint32_t hash, const FixedStr_1426e7f30* key, const ValObj_1426e7f30* value);
};

// src: PC_PDB_2019 0x1426e7f30
bool ScatterTable_1426e7f30::SetAt(ScatterEntry_1426e7f30* entries, uint32_t hash, const FixedStr_1426e7f30* key, const ValObj_1426e7f30* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1426e7f30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1426e7f30(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1426e7f30* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_1426fd5f0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1426e7f30* freeEntry = FUN_1426ea6f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1426e7f30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1426ea2d0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1426e7f30), entry, sizeof(ScatterEntry_1426e7f30));
                        home->next = freeEntry;
                        FUN_1426ea2d0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e7f30
