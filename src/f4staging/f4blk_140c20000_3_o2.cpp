// src/f4staging/f4blk_140c20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140c23190
namespace f4m_140c23190 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140aa5880(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140c23190(BSTEventSink* sink);
};

void BSTEventSource::FUN_140c23190(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140aa5880(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c23190

// @f4 0x140c233f0
namespace f4m_140c233f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c233f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c233f0

// @f4 0x140c23440
namespace f4m_140c23440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c23440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c23440

// @f4 0x140c23640
namespace f4m_140c23640 {
// Reasoned: one of two objects by index (0: 0x200, 1: 0x1f8), else NULL.
struct FUN_140c23640_Object
{
    void* FUN_140c23640(int32_t index) const;

    uint8_t unk000[0x1f8];
    void*   second; // 0x1f8
    void*   first;  // 0x200
};

void* FUN_140c23640_Object::FUN_140c23640(int32_t index) const
{
    void* result = NULL;
    switch (index)
    {
    case 0: result = first; break;
    case 1: result = second; break;
    }
    return result;
}
}   // namespace f4m_140c23640

// @f4 0x140c23670
namespace f4m_140c23670 {
struct Object;

struct Object
{
	char pad00[0x208];
	unsigned __int64 u208;
	unsigned __int64 u210;
};



unsigned __int64 FUN_140c23670(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 uResult = 0;
	switch (auiArg1)
	{
	case 0:
		uResult = apThis->u210;
		break;
	case 1:
		uResult = apThis->u208;
		break;
	}
	return uResult;
}
}   // namespace f4m_140c23670

// @f4 0x140c236a0
namespace f4m_140c236a0 {
// Reasoned: one of two objects by index (0: 0x220, 1: 0x218), else NULL.
struct FUN_140c236a0_Object
{
    void* FUN_140c236a0(int32_t index) const;

    uint8_t unk000[0x218];
    void*   second; // 0x218
    void*   first;  // 0x220
};

void* FUN_140c236a0_Object::FUN_140c236a0(int32_t index) const
{
    void* result = NULL;
    switch (index)
    {
    case 0: result = first; break;
    case 1: result = second; break;
    }
    return result;
}
}   // namespace f4m_140c236a0

// @f4 0x140c236d0
namespace f4m_140c236d0 {
struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct IdMap {
    uint8_t unk00[1];
};

struct Result {
    uint32_t value;
};

struct TableOwner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t unk128;
    uint32_t capacity;
    uint64_t unk130;
    HashEntry* sentinel;
    uint64_t unk140;
    HashEntry* entries;

    Result* FUN_140c236d0(Result* out, uint32_t key);
};

extern uint32_t DAT_1438cce04;
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

Result* TableOwner::FUN_140c236d0(Result* out, uint32_t key)
{
    out->value = DAT_1438cce04;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry* found = 0;
    if (entries) {
        HashEntry* e = entries + ((uint64_t)(capacity - 1) & hash);
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    HashEntry* t = 0;
    if (found)
        t = found;
    {
        bool ok = t != 0;
        if (ok)
            out->value = t->value;
    }
    return out;
}
}   // namespace f4m_140c236d0

// @f4 0x140c23780
namespace f4m_140c23780 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS DAT_145a69670;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetCurrWorldspaceName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23780
const char* PipboyMapData::GetCurrWorldspaceName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)DAT_145a69670.data, 0);
    rObject.Members.GetAt(uiHash, DAT_145a69670, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace f4m_140c23780

// @f4 0x140c23850
namespace f4m_140c23850 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS DAT_145a69678;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetCurrCellName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23850
const char* PipboyMapData::GetCurrCellName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)DAT_145a69678.data, 0);
    rObject.Members.GetAt(uiHash, DAT_145a69678, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace f4m_140c23850

// @f4 0x140c23920
namespace f4m_140c23920 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS DAT_145a69680;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetWorldMapTextureName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23920
const char* PipboyMapData::GetWorldMapTextureName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)DAT_145a69680.data, 0);
    rObject.Members.GetAt(uiHash, DAT_145a69680, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace f4m_140c23920

// @f4 0x140c23ff0
namespace f4m_140c23ff0 {
// Empties the map data: clears its four hash tables and two arrays, calls the shared reset and zeroes the
// remaining pointers.

// A hash table whose slots chain through "next"; a slot with no next link is empty.
template <class Entry>
struct HashTable
{
    uint32_t unk00;      // 00
    uint32_t capacity;   // 04
    uint32_t freeCount;  // 08
    uint32_t goodCount;  // 0C
    Entry* sentinel;     // 10
    uint64_t unk18;      // 18
    Entry* entries;      // 20
};

struct MarkerEntry;
struct SmallEntry;

void FUN_140c09fb0(MarkerEntry* entry, uint64_t* value);
void FUN_14037ce50(SmallEntry* entry, uint32_t* value);
void FUN_140c09fd0(uint32_t* key, uint64_t* value);

// A table entry keyed by a 32-bit value.
struct MarkerEntry
{
    void Destroy() { FUN_140c09fb0(this, &value); }

    uint32_t key;        // 00
    uint64_t value;      // 08
    MarkerEntry* next;   // 10
};

// A table entry with a small value.
struct SmallEntry
{
    void Destroy() { FUN_14037ce50(this, &value); }

    uint32_t key;        // 00
    uint32_t value;      // 04
    SmallEntry* next;    // 08
};

// A table entry whose key is passed by copy when it is destroyed.
struct KeyedEntry
{
    void Destroy()
    {
        uint32_t keyCopy = key;
        FUN_140c09fd0(&keyCopy, &value);
    }

    uint32_t key;        // 00
    uint64_t value;      // 08
    KeyedEntry* next;    // 10
};

void FUN_140c31460(void* owner);
void FUN_140af92d0();

// An array of records.
struct RecordArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10

    // Frees the records.
    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

struct MapData
{
    uint8_t unk000[0xE8];                // 000
    void* unkE8;                         // 0E8
    uint64_t unkF0;                      // 0F0
    HashTable<MarkerEntry> markers;      // 0F8
    uint64_t unk120;                     // 120
    HashTable<SmallEntry> unk128;        // 128
    RecordArray unk150;                  // 150
    RecordArray unk168;                  // 168
    uint64_t unk180;                     // 180
    HashTable<KeyedEntry> unk188;        // 188
    uint64_t unk1B0;                     // 1B0
    HashTable<KeyedEntry> unk1B8;        // 1B8
    uint8_t unk1E0[0x1F8 - 0x1E0];       // 1E0
    void* unk1F8[8];                     // 1F8
};

void FUN_140c23ff0(MapData* data)
{
    FUN_140c31460(data->unkE8);
    {
        HashTable<MarkerEntry>* table = &data->markers;
        if (table->entries) {
            MarkerEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    {
        HashTable<SmallEntry>* table = &data->unk128;
        if (table->entries) {
            SmallEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    data->unk150.Clear();
    data->unk168.Clear();
    {
        HashTable<KeyedEntry>* table = &data->unk188;
        if (table->entries) {
            KeyedEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    {
        HashTable<KeyedEntry>* table = &data->unk1B8;
        if (table->entries) {
            KeyedEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    FUN_140af92d0();
    for (int i = 0; i < 8; ++i)
        data->unk1F8[i] = 0;
}
}   // namespace f4m_140c23ff0
