// src/f4staging/f4blk_1412f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1412f8070
namespace f4m_1412f8070 {
namespace BSScript {
    class Object {
    public:
        uint64_t GetHandle() const;
    };

    class ErrorLogger;
}

extern "C" {
    uint32_t FUN_141b42170(const BSFixedString* str);
    bool FUN_142710cc0(const BSFixedString* typeName, BSScript::Object* object);
    void FUN_14270a120(void* message);
    void FUN_14270a140(void* message);
    void FUN_141b41ca0(BSFixedString* str);
    void FUN_141b41e60(BSFixedString* str);
    void FUN_14270a8f0(BSScript::ErrorLogger* logger, const void* message, uint32_t severity);
}

extern void* DAT_142d8eb78[];
extern const char DAT_142d8ea38[];

namespace BSScript {
    class ErrorLogger {
    public:
        template <class T>
        void LogCachedError(const T& aFunctor)
        {
            struct CachedMessage {
                void** pVtable;
                const T* pFunctor;
                BSFixedString sCachedText;

                CachedMessage(const T* apFunctor)
                {
                    FUN_14270a120(this);
                    pVtable = DAT_142d8eb78;
                    pFunctor = apFunctor;
                    FUN_141b41ca0(&sCachedText);
                }

                ~CachedMessage()
                {
                    FUN_141b41e60(&sCachedText);
                    FUN_14270a140(this);
                }
            } message(&aFunctor);

            FUN_14270a8f0(this, &message, 0);
        }
    };
}

struct LoggerHolder {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0; virtual void vf19() = 0; virtual void vf1a() = 0; virtual void vf1b() = 0;
    virtual void vf1c() = 0; virtual void vf1d() = 0; virtual void vf1e() = 0; virtual void vf1f() = 0;
    virtual void vf20() = 0; virtual void vf21() = 0; virtual void vf22() = 0; virtual void vf23() = 0;
    virtual void vf24() = 0; virtual void vf25() = 0; virtual void vf26() = 0; virtual void vf27() = 0;
    virtual void vf28() = 0; virtual void vf29() = 0; virtual void vf2a() = 0; virtual void vf2b() = 0;
    virtual void vf2c() = 0; virtual void vf2d() = 0; virtual void vf2e() = 0; virtual void vf2f() = 0;
    virtual void vf30() = 0; virtual void vf31() = 0;
    virtual BSScript::ErrorLogger* GetErrorLogger() = 0;
};

struct ScatterEntry {
    BSScript::Object* pObject;
    ScatterEntry* pNext;
};

struct LambdaContext {
    void* pArg00;
    void* pArg08;
    uint64_t hHandle;
    const BSFixedString* pTypeName;
    LoggerHolder* pLoggerHolder;
};

struct ConstShimFunctor {
    const LambdaContext* pContext;
};

struct ScatterIterator {
    ScatterEntry* pCur;
    ScatterEntry* pEnd;

    ScatterIterator() : pCur(0), pEnd(0) {}

    void Start(ScatterEntry* first, ScatterEntry* last)
    {
        pCur = first;
        pEnd = last;
        while (pCur < pEnd ? pCur->pNext == 0 : false)
            ++pCur;
    }

    void Advance()
    {
        do {
            ++pCur;
        } while (pCur < pEnd && !pCur->pNext);
    }
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* pTable;

    void FUN_1412f8070(const ConstShimFunctor& aFunctor) const;
};

void ScatterTable::FUN_1412f8070(const ConstShimFunctor& aFunctor) const
{
    ScatterIterator it;
    if (pTable)
        it.Start(pTable, pTable + uiCapacity);

    ScatterEntry* endPtr = pTable ? pTable + uiCapacity : 0;
    for (; it.pCur != endPtr; it.Advance())
    {
        BSScript::Object* pObject = it.pCur->pObject;
        const LambdaContext* pCtx = aFunctor.pContext;
        if (pObject && pObject->GetHandle() == pCtx->hHandle)
        {
            if (FUN_141b42170(pCtx->pTypeName) == 0 || FUN_142710cc0(pCtx->pTypeName, it.pCur->pObject))
            {
                void* pArg00 = pCtx->pArg00;
                const char* pEventName = DAT_142d8ea38;
                void* pArg08 = pCtx->pArg08;
                const ScatterEntry* pEntry = it.pCur;
                LoggerHolder* pHolder = pCtx->pLoggerHolder;
                pHolder->GetErrorLogger()->LogCachedError(
                    [pArg00, pEventName, pArg08, pEntry, pHolder]() {});
            }
        }
    }
}
}   // namespace f4m_1412f8070

// @f4 0x1412f81f0
namespace f4m_1412f81f0 {
namespace BSScript {
class Object;
class IVMSaveLoadInterface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual uint64_t GetObjectID(const Object*);
};
}

namespace BSStorageDefs {
enum ErrorCode { Success, InsufficientSpace };
}

struct WriteBuffer {
    size_t capacity;
    unsigned char* start;
    unsigned char* cursor;

    size_t Used() const { return cursor - start; }
    size_t Available() const { return capacity - Used(); }
};

class BSStorage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);
    uintptr_t unknown08;
    WriteBuffer* buffer;
    bool buffered;

    BSStorageDefs::ErrorCode Flush() {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Used()) {
            buffered = false;
            error = Write(buffer->Used(), buffer->start);
            buffered = true;
            buffer->cursor = buffer->start;
        }
        return error;
    }

    BSStorageDefs::ErrorCode Reserve(size_t size) {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Available() < size) {
            error = Flush();
            if (error == BSStorageDefs::Success && buffer->Available() < size)
                error = BSStorageDefs::InsufficientSpace;
        }
        return error;
    }

    BSStorageDefs::ErrorCode WriteID(const uint64_t& id) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = Reserve(sizeof(id));
            if (error == BSStorageDefs::Success) {
                WriteBuffer& destination = *buffer;
                memcpy(destination.cursor, &id, sizeof(id));
                destination.cursor += sizeof(id);
            }
        } else {
            error = Write(sizeof(id), reinterpret_cast<const unsigned char*>(&id));
        }
        return error;
    }
};

struct SaveObject {
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& ids;
};

template<class T> class BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> class BSTScatterTableDefaultHashPolicy;
template<class T> class BSTScatterTableHeapAllocator;
template<class K, class V> class BSTSetKeyValuePolicy;
template<class K, class V, template<class,class> class Policy>
struct BSTScatterTableEntry {
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, template<class,class> class Policy, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,Policy> Entry; };

template<class K, template<class> class Hash, template<class> class Alloc> class BSTSetTraits;
template<class Traits> struct BSTSetBase {
    template<class F> struct SetForEachConstShimFunctor { const F& callback; };
};

template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    uintptr_t unknown18;
    Entry* pTable;
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> ObjectEntry;
typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>, BSTScatterTableHeapAllocator<ObjectEntry>, 8> TableTraits;
typedef BSTSetTraits<ObjectPtr, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> SetTraits;
typedef BSTSetBase<SetTraits>::SetForEachConstShimFunctor<SaveObject> SaveFunctor;

// src: PC_PDB_2019 0x1412f81f0
template<> template<>
void BSTScatterTableBase<TableTraits>::ForEachImpl(const SaveFunctor& aFunctor) const
{
    Entry* current = 0;
    Entry* limit = 0;
    if (pTable) {
        current = pTable;
        limit = pTable + capacity;
        while (current < limit ? !current->next : false)
            ++current;
    }
    Entry* end = pTable ? pTable + capacity : 0;
    enum Visit { Stop, Continue };
    Visit visit = Continue;
    while (current != end && visit == Continue) {
        const SaveObject& save = aFunctor.callback;
        BSStorageDefs::ErrorCode error = save.storage.WriteID(save.ids.GetObjectID(current->value.ptr));
        visit = error == BSStorageDefs::Success ? Continue : Stop;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_1412f81f0

// @f4 0x1412f8370
namespace f4m_1412f8370 {
void FUN_1412f5340(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412f8370(uint64_t p0, char* p1)
{
    uint64_t l30;
    l30 = p0;
    FUN_1412f5340((p1 + 0x8), &l30);
}
}   // namespace f4m_1412f8370

// @f4 0x1412f8390
namespace f4m_1412f8390 {
extern "C" {
    void FUN_1412f6590(void* param_rcx, void* param_rdx);
}

void FUN_1412f8390(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    FUN_1412f6590(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f8390

// @f4 0x1412f83b0
namespace f4m_1412f83b0 {
extern "C" {
    void FUN_1412f5f50(void* param_rcx, void* param_rdx);
}

void FUN_1412f83b0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    FUN_1412f5f50(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f83b0

// @f4 0x1412f83d0
namespace f4m_1412f83d0 {
extern "C" {
    void FUN_1412f5ba0(void* param_rcx, void* param_rdx);
}

void FUN_1412f83d0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    FUN_1412f5ba0(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f83d0

// @f4 0x1412f83f0
namespace f4m_1412f83f0 {
struct RegistryValue
{
    long references;
};

void FUN_1413013b0(RegistryValue* value, uint32_t destroyFlags);

struct RegistryValuePtr
{
    RegistryValue* value;

    void Assign(RegistryValue* replacement)
    {
        RegistryValue* previous = value;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            value = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                FUN_1413013b0(previous, true);
        }
    }
};

struct RegistryEntry
{
    const void* key;
    RegistryValuePtr value;
    RegistryEntry* next;
};

struct Registry
{
    uint32_t freeCount;
    uint32_t capacity;
    RegistryEntry* entries;
    RegistryEntry* chainEnd;

    RegistryEntry* Find(RegistryEntry* buckets, uint32_t hash, const void* const& key)
    {
        RegistryEntry* result = 0;
        if (buckets)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            RegistryEntry* entry = buckets + index;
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
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }

    bool FUN_1412f83f0(RegistryEntry* buckets, uint32_t hash, const void* const& key, RegistryValuePtr& output);
};

bool Registry::FUN_1412f83f0(RegistryEntry* buckets, uint32_t hash, const void* const& key, RegistryValuePtr& output)
{
    RegistryEntry* entry = Find(buckets, hash, key);
    const bool found = entry != 0;
    if (found)
        output.Assign(entry->value.value);
    return found;
}
}   // namespace f4m_1412f83f0

// @f4 0x1412f8490
namespace f4m_1412f8490 {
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

void FUN_1412ffea0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1412f8490(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        FUN_1412ffea0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1412f8490

// @f4 0x1412f8500
namespace f4m_1412f8500 {
struct RefCounted
{
    long refCount;
};

void FUN_1413014b0(RefCounted* object, int flags);

struct HashEntry
{
    uint64_t key;
    RefCounted* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;

    bool FUN_1412f8500(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result);
};

bool HashTable::FUN_1412f8500(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool ok = found != 0;
    if (ok) {
        RefCounted* newValue = found->value;
        RefCounted* oldValue = *result;
        if (newValue != oldValue) {
            if (newValue)
                _InterlockedIncrement(&newValue->refCount);
            *result = newValue;
            if (oldValue && _InterlockedDecrement(&oldValue->refCount) == 0)
                FUN_1413014b0(oldValue, 1);
        }
    }
    return ok;
}
}   // namespace f4m_1412f8500

// @f4 0x1412f85a0
namespace f4m_1412f85a0 {
struct MapValue;

// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    uint64_t key;
    MapValue* value;  // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header: bucket count and the end-of-chain sentinel.
struct MapHeader
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad[8];
    MapEntry* sentinel;  // 0x10
};

void FUN_141300020(MapValue** destination, MapValue** source);

// Walks the chain for hash looking for key; returns the entry or null.
inline MapEntry* FindEntry(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key)
{
    MapEntry* result = 0;
    if (entries)
    {
        MapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

// Looks key up and assigns its value to the out pointer when present.
bool FUN_1412f85a0(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue** value)
{
    MapEntry* entry = FindEntry(map, entries, hash, key);
    bool found = entry != 0;
    if (found)
        FUN_141300020(value, &entry->value);
    return found;
}
}   // namespace f4m_1412f85a0

// @f4 0x1412f8610
namespace f4m_1412f8610 {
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

void FUN_141300120(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1412f8610(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        FUN_141300120(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1412f8610
