// src/f4staging/f4blk_140f40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x140f41070
namespace f4m_140f41070 {
class BSPathingSolution;

class BSTSmartPointerPathingSolution
{
public:
    BSPathingSolution* pPtr;
};

void FUN_14000d7d0(BSTSmartPointerPathingSolution* self, const BSTSmartPointerPathingSolution* other);

struct PointerTuple_140f41070
{
    BSPathingSolution* first;
    BSTSmartPointerPathingSolution second;
};

class PathingMap_140f41070
{
public:
    bool GetAt(BSPathingSolution* const& arpPtr1, BSTSmartPointerPathingSolution& aspPtr2) const;

    void* heap;                         // 0x00
    PointerTuple_140f41070* data;       // 0x08
    uint32_t capacity;                  // 0x10
    uint32_t pad14;
    uint32_t size;                      // 0x18
};

bool PathingMap_140f41070::GetAt(BSPathingSolution* const& arpPtr1, BSTSmartPointerPathingSolution& aspPtr2) const
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (found != 0xffffffff)
            break;
        if (arpPtr1 == data[i].first)
            found = i;
    }
    bool result = found != 0xffffffff;
    if (result)
        FUN_14000d7d0(&aspPtr2, &data[found].second);
    return result;
}
}   // namespace f4m_140f41070

// @f4 0x140f410e0
namespace f4m_140f410e0 {
struct RefCounted
{
    virtual ~RefCounted();
    virtual void ReservedReferenceOperation();
    virtual uint32_t AddReference();
    virtual uint32_t RemoveReference();
};

struct Reference
{
    RefCounted* object;

    void Assign(RefCounted* replacement)
    {
        RefCounted* previous = object;
        if (replacement != previous)
        {
            if (replacement)
                replacement->AddReference();
            object = replacement;
            if (previous && !previous->RemoveReference())
                delete previous;
        }
    }
};

struct Entry
{
    const void* key;
    Reference value;
};

struct EntryArray
{
    void* allocator;
    Entry* entries;
    size_t capacity;
    uint32_t count;

    bool Find(const void* const& key, uint32_t& index) const
    {
        const uint32_t length = count;
        index = static_cast<uint32_t>(-1);
        uint32_t current = 0;
        if (length)
        {
            do
            {
                if (index != static_cast<uint32_t>(-1))
                    break;
                if (key == entries[current].key)
                    index = current;
                ++current;
            } while (current < length);
        }
        return index != static_cast<uint32_t>(-1);
    }
};

bool FUN_140f410e0(const EntryArray* array, const void* const& key, Reference& result)
{
    uint32_t index;
    const bool found = array->Find(key, index);
    if (found)
        result.Assign(array->entries[index].value.object);
    return found;
}
}   // namespace f4m_140f410e0

// @f4 0x140f411b0
namespace f4m_140f411b0 {
// One entry of the hash map: key, value, chain link.
struct Entry140f411b0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140f411b0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140f411b0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140f411b0* sentinel;   // 10 (end of chain)

    Entry140f411b0* FUN_140f411b0(Entry140f411b0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140f411b0* ScatterTable140f411b0::FUN_140f411b0(Entry140f411b0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140f411b0* result = NULL;
    if (entries != NULL)
    {
        Entry140f411b0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140f411b0

// @f4 0x140f41210
namespace f4m_140f41210 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140f41210(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140f41210

// @f4 0x140f412b0
namespace f4m_140f412b0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_140f412b0 { uint32_t key; void* value; ScatterEntry_140f412b0* next; };

struct ScatterTable_140f412b0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140f412b0* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_140f412b0* entries;

    __forceinline ScatterEntry_140f412b0* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_140f412b0* result = 0;
        if (entries) {
            ScatterEntry_140f412b0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140f412b0 {
    uint8_t pad0[0x8];
    ScatterTable_140f412b0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f412b0(Owner_140f412b0* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_140f412b0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f412b0

// @f4 0x140f41390
namespace f4m_140f41390 {
// Does nothing (an empty override or callback).
void FUN_140f41390()
{
}
}   // namespace f4m_140f41390

// @f4 0x140f413a0
namespace f4m_140f413a0 {
// src: PC_PDB_2019 0x140f413a0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingSolution>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingSolution;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14379a4b4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14379a4b4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingSolution>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145ad3c18;
extern uint32_t DAT_145ad4248;
extern FactoryInstance DAT_145ad3c20;
void FUN_142be57e0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad3c18;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad3c18, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145ad3c18;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad4248 & 1))
    {
        DAT_145ad4248 |= 1;
        new (&DAT_145ad3c20) FactoryInstance;
        atexit(FUN_142be57e0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad3c18 = 2;
    }
    return DAT_145ad3c20;
}
}   // namespace f4m_140f413a0

// @f4 0x140f414f0
namespace f4m_140f414f0 {
struct BSStream_140f414f0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_140f414f0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_140f414f0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_140f414f0* stream) {
        ((void (*)(PathingObj_140f414f0*, BSStream_140f414f0*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_140f414f0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_140f414f0 {
    void (**vtbl)(void);
    __forceinline PathingObj_140f414f0* Create() {
        return ((PathingObj_140f414f0* (*)(Creator_140f414f0*))vtbl[1])(this);
    }
};

struct FactoryEntry_140f414f0 {
    uint32_t key;
    uint32_t unk04;
    Creator_140f414f0* creator;
    FactoryEntry_140f414f0* next;
};

struct FactoryManager_140f414f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_140f414f0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_140f414f0* entries;

    __forceinline FactoryEntry_140f414f0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_140f414f0* found = 0;
        if (entries != 0) {
            FactoryEntry_140f414f0* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_140f414f0 {
    PathingObj_140f414f0* ptr;

    __forceinline void Assign(PathingObj_140f414f0* p) {
        PathingObj_140f414f0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_140f414f0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_140f414f0& FUN_14028a410();
void FUN_141b107a0(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x140f414f0
bool Read_140f414f0(BSStream_140f414f0* stream, SmartPtr_140f414f0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_140f414f0* created = 0;
        FactoryManager_140f414f0& mgr = FUN_14028a410();
        uint32_t crc;
        FUN_141b107a0(crc, typeId, 0);
        FactoryEntry_140f414f0* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_140f414f0

// @f4 0x140f41610
#pragma push_macro("DAT_1438cc980")
#pragma push_macro("DAT_1438cce00")
namespace f4m_140f41610 {
struct Stream_140f41610 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t& type);
};

struct Solution_140f41610 {
    long refCount; 
};

struct Creator_140f41610 {
    virtual void unk00();
    virtual Solution_140f41610* unk08();
};

struct Entry_140f41610 {
    uint32_t type; 
    uint32_t unk04; 
    Creator_140f41610* creator; 
    Entry_140f41610* next; 
};

struct Manager_140f41610 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t bucketCount; 
    uint64_t unk10; 
    Entry_140f41610* chainEnd; 
    uint8_t unk20[0x600]; 
    Entry_140f41610* entries; 
};

struct SmartPointer_140f41610 {
    Solution_140f41610* object; 
};

extern unsigned char DAT_1438cc970[];
extern unsigned char DAT_1438ccdf0[];
#define DAT_1438cc980 (*(uint64_t*)&DAT_1438cc970[0x10])
#define DAT_1438cce00 (*(int*)&DAT_1438ccdf0[0x10])

extern "C" {
Manager_140f41610& FUN_140f413a0();
void FUN_141b107a0(uint32_t&, uint32_t, uint32_t);
void FUN_140020560(SmartPointer_140f41610*, Solution_140f41610*);
void FUN_14249c580(Solution_140f41610*, Stream_140f41610*);
void FUN_14249c4f0(Solution_140f41610*);
void FUN_141b0f450(uint64_t*, int*);
void FUN_141b0f2e0(uint64_t*, Solution_140f41610*, int);
}
void FUN_141b107a0(uint32_t& crc, uint32_t type, uint32_t seed);
void FUN_140020560(SmartPointer_140f41610* pointer, Solution_140f41610* value);
void FUN_14249c580(Solution_140f41610* solution, Stream_140f41610* stream);
void FUN_14249c4f0(Solution_140f41610* solution);
void FUN_141b0f450(uint64_t* allocator, int* state);
void FUN_141b0f2e0(uint64_t* allocator, Solution_140f41610* object, int flags);

// src: PC_PDB_2019 0x140f41610
bool FUN_140f41610(Stream_140f41610* arStream, SmartPointer_140f41610* aspRetObject)
{
    uint32_t type;
    arStream->unk20(type);

    if (type != 0)
    {
        Solution_140f41610* found = nullptr;
        Manager_140f41610* manager = &FUN_140f413a0();
        uint32_t crc;
        FUN_141b107a0(crc, type, 0);

        if (manager->entries != nullptr)
        {
            uint32_t index = (manager->bucketCount - 1) & crc;
            Entry_140f41610* entry = &manager->entries[index];
            if (entry != nullptr && entry->next != nullptr)
            {
                Entry_140f41610* matched = nullptr;
                Entry_140f41610* current = entry;
                while (true)
                {
                    if (current->type == type)
                    {
                        matched = current;
                        break;
                    }
                    current = current->next;
                    if (current == nullptr)
                        break;
                    if (current != manager->chainEnd)
                        continue;
                    break;
                }
                Entry_140f41610* pm = matched;
                if (pm != nullptr && pm->creator != nullptr)
                    found = pm->creator->unk08();
            }
        }

        FUN_140020560(aspRetObject, found);
        FUN_14249c580(aspRetObject->object, arStream);
        return true;
    }

    if (aspRetObject->object != nullptr)
    {
        Solution_140f41610* previous = aspRetObject->object;
        (&aspRetObject->object)[0] = nullptr;
        if (previous != nullptr)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
            {
                FUN_14249c4f0(previous);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
            }
        }
    }

    return true;
}
}   // namespace f4m_140f41610
#pragma pop_macro("DAT_1438cc980")
#pragma pop_macro("DAT_1438cce00")

// @f4 0x140f41b40
namespace f4m_140f41b40 {
extern "C" void FUN_140f40360(void* self, void* key, void* value);

// A reference-counted object.  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self, int flags);  // 0x00
    long m_uRefCount;                           // 0x08
};

// A pointer that keeps its object alive.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;

    RefPtr(const RefPtr& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uRefCount);
    }

    RefPtr& operator=(const RefPtr& rhs)
    {
        RefObject* p = rhs.m_pObject;
        RefObject* old = m_pObject;
        if (p == old)
            return *this;
        if (p)
            _InterlockedIncrement(&p->m_uRefCount);
        m_pObject = p;
        if (old && _InterlockedDecrement(&old->m_uRefCount) == 0)
        {
            void (**vt)(void*, int) = old->m_pVtable;
            vt[0](old, 1);
        }
        return *this;
    }
};

// One key/value entry.  src: reasoned name
struct Element
{
    RefObject* m_pKey;  // 0x00
    RefPtr m_pValue;    // 0x08
};

// src: reasoned name — a keyed array.
struct Map
{
    uint8_t m_auGap00[8];
    Element* m_pData;      // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint8_t m_auGap14[4];
    uint32_t m_uSize;      // 0x18
};

// src: reasoned name — sets the value for a key, appending when absent.
void FUN_140f41b40(Map* self, RefObject** key, RefPtr* value)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->m_uSize && found == (uint32_t)-1; ++i)
    {
        if (*key == self->m_pData[i].m_pKey)
            found = i;
    }

    if (found != (uint32_t)-1)
    {
        self->m_pData[found].m_pValue = *value;
    }
    else
    {
        RefPtr temp = *value;
        FUN_140f40360(self, *key, &temp);
    }
}
}   // namespace f4m_140f41b40

// @f4 0x140f41bf0
namespace f4m_140f41bf0 {
struct RefObject_140f41bf0 {
    long refCount;
};

struct Entry_140f41bf0 {
    uint64_t key;
    RefObject_140f41bf0* value;
};

struct Container_140f41bf0 {
    uint64_t unk00;
    Entry_140f41bf0* entries;
    uint64_t unk10;
    uint32_t count;
};

extern "C" void FUN_14000d7d0(RefObject_140f41bf0** slot, RefObject_140f41bf0** value);
extern "C" void FUN_140f40430(Container_140f41bf0* container, uint64_t key, RefObject_140f41bf0** value);

// src: PC_PDB_2019 0x140f41bf0
void FUN_140f41bf0(Container_140f41bf0* container, uint64_t* key, RefObject_140f41bf0** value)
{
    uint32_t count = container->count;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    while (index < count) {
        if (found != UINT32_MAX)
            break;
        uint64_t currentKey = container->entries[index].key;
        if (*key == currentKey)
            found = index;
        ++index;
    }
    if (found == UINT32_MAX) {
        RefObject_140f41bf0* object = *value;
        if (object)
            _InterlockedIncrement(&object->refCount);
        FUN_140f40430(container, *key, &object);
        return;
    }
    return FUN_14000d7d0(&container->entries[found].value, value);
}
}   // namespace f4m_140f41bf0

// @f4 0x140f41c80
namespace f4m_140f41c80 {
struct RefCountedValue
{
    virtual ~RefCountedValue() throw();
    virtual void Dispose() throw();
    virtual void AddRef() throw();
    virtual uint32_t Release() throw();
};

struct ValuePointer
{
    RefCountedValue* object;

    ValuePointer(const ValuePointer& other) throw() : object(other.object)
    {
        if (object)
            object->AddRef();
    }

    ~ValuePointer() throw();

    void Assign(RefCountedValue* replacement) throw()
    {
        RefCountedValue* previous = object;
        if (replacement != previous)
        {
            if (replacement)
                replacement->AddRef();
            object = replacement;
            if (previous && previous->Release() == 0)
                delete previous;
        }
    }
};

struct Entry
{
    const void* key;
    ValuePointer value;
};

struct ValueTable
{
    void* scratchHeap;
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const void* const& key) const
    {
        uint32_t position = UINT32_MAX;
        const uint32_t length = count;
        for (uint32_t index = 0; index < length; ++index)
        {
            if (position != UINT32_MAX)
                break;
            if (key == entries[index].key)
                position = index;
        }
        return position;
    }

    uint32_t FUN_140f40550(const void* key, ValuePointer value);
    void FUN_140f41c80(const void* const& key, const ValuePointer& value);
};

void ValueTable::FUN_140f41c80(const void* const& key, const ValuePointer& value)
{
    const uint32_t position = Find(key);
    if (position != UINT32_MAX)
        entries[position].value.Assign(value.object);
    else
        FUN_140f40550(key, value);
}
}   // namespace f4m_140f41c80

// @f4 0x140f41d60
namespace f4m_140f41d60 {
// FUN_140f41d60: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool FUN_140f41d60(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}
}   // namespace f4m_140f41d60

// @f4 0x140f41dc0
namespace f4m_140f41dc0 {
struct Obj_140f41dc0;

struct Stream_140f41dc0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Write(uint32_t value);
    bool FUN_140f41dc0(Obj_140f41dc0** pp);
};

uint32_t FUN_14249c860(Obj_140f41dc0* o);
void FUN_14249c6f0(Obj_140f41dc0* o, Stream_140f41dc0* s);

bool Stream_140f41dc0::FUN_140f41dc0(Obj_140f41dc0** pp)
{
    if (*pp)
    {
        uint32_t id = FUN_14249c860(*pp);
        Write(id);
        FUN_14249c6f0(*pp, this);
    }
    else
    {
        Write(0);
    }
    return true;
}
}   // namespace f4m_140f41dc0
