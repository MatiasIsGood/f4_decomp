// src/f4staging/f4blk_140050000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <stdint.h>

// @f4 0x140055000
namespace f4m_140055000 {
class BGSSoundTagComponent {
public:
    BGSSoundTagComponent();
    virtual ~BGSSoundTagComponent();
};

// src: RTTI for BGSSoundTagComponent; initializes its component interface.
BGSSoundTagComponent::BGSSoundTagComponent()
{}
}   // namespace f4m_140055000

// @f4 0x140055020
namespace f4m_140055020 {
class BaseFormComponent
{
public:
    BaseFormComponent() {}
    virtual void unknown000();
};

class BGSSoundTagComponent
{
public:
    BGSSoundTagComponent() {}
    virtual void unknown000();
};

void FUN_140055440(void* object);

void FUN_140055020(BGSSoundTagComponent* object)
{
    object->BGSSoundTagComponent::BGSSoundTagComponent();
    FUN_140055440(object);
    ((BaseFormComponent*)object)->BaseFormComponent::BaseFormComponent();
}
}   // namespace f4m_140055020

// @f4 0x140055050
namespace f4m_140055050 {
struct FUN_140055050_Source;
struct FUN_140055050_Handle;
struct FUN_140055050_Argument;

FUN_140055050_Handle* FUN_140055080(FUN_140055050_Source* source);
void* FUN_1402debf0(FUN_140055050_Handle* handle, FUN_140055050_Argument* argument);

// Resolves the source to its handle and forwards the argument to it; null when there is no handle.
void* FUN_140055050(FUN_140055050_Source* source, FUN_140055050_Argument* argument)
{
    FUN_140055050_Handle* handle = FUN_140055080(source);
    if (handle) {
        return FUN_1402debf0(handle, argument);
    }
    return 0;
}
}   // namespace f4m_140055050

// @f4 0x140055080
namespace f4m_140055080 {
// Hash map at 0x1436ce460: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char g_1436ce464[]; // unsigned int capacity (power of two)
extern unsigned char g_1436ce470[]; // Entry* end-of-chain sentinel
extern unsigned char g_1436ce480[]; // Entry* bucket array
// Spin lock at 0x1458cf0c8: owner +0x00, recursion count +0x04.
extern unsigned char g_1458cf0c8[]; // int owner
extern unsigned char g_1458cf0cc[]; // int lock count
void FUN_1400244d0(void* lock, int spinCount);
void FUN_141b10830(int* outHash, __int64 key, int seed);

struct Entry {
    __int64 key;   // +0x00
    __int64 value; // +0x08
    Entry* next;   // +0x10
};
struct It { Entry* e; Entry* end; };

inline It Find(__int64 key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)g_1436ce480;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)g_1436ce464 - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)g_1436ce470;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

__int64 FUN_140055080(__int64 form)
{
    __int64 key = form; // Q14: copying the parameter frees its home slot for the hash local
    int hash;
    __int64 result = 0;

    FUN_1400244d0(g_1458cf0c8, 0);
    FUN_141b10830(&hash, key, 0);
    It it = Find(key, hash);
    if (it.e) result = it.e->value;

    // Release the lock.
    int count = *(int*)g_1458cf0cc;
    if (count - 1 == 0) {
        *(int*)g_1458cf0c8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)g_1458cf0cc, 0, count);
    } else {
        _InterlockedDecrement((long*)g_1458cf0cc);
    }
    return result;
}
}   // namespace f4m_140055080

// @f4 0x140055160
namespace f4m_140055160 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140055160
{
    explicit BSAutoLock_140055160(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140055160() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_140055160
{
    void* key;
    void* value;
    Entry_140055160* next;
};

struct Table_140055160
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry_140055160* sentinel;
    uint64_t pad18;
    Entry_140055160* entries;
};

extern BSSpinLock DAT_1458cf0c8;
extern Table_140055160 DAT_1436ce460;
extern uint32_t DAT_1436ce464;
extern uint32_t DAT_1436ce468;
extern Entry_140055160* DAT_1436ce470;
extern Entry_140055160* DAT_1436ce480;

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed) throw();
bool FUN_140055f20(Table_140055160* table, Entry_140055160* entries, uint32_t hash, void* const* key, void* const* value, uint8_t* inserted) throw();
void FUN_140056870(Table_140055160* table) throw();

void FUN_140055160(void* key, void* value)
{
    void* newValue = value;
    BSAutoLock_140055160 guard(&DAT_1458cf0c8);
    if (newValue)
    {
        void* k = key;
        uint32_t hashValue;
        FUN_141b10830(&hashValue, key, 0);
        uint32_t hash = hashValue;
        uint8_t inserted;
        while (!FUN_140055f20(&DAT_1436ce460, DAT_1436ce480, hash, &k, &value, &inserted))
            FUN_140056870(&DAT_1436ce460);
    }
    else
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140055160* entries = DAT_1436ce480;
        if (entries)
        {
            Entry_140055160* e = &entries[hash & (DAT_1436ce464 - 1)];
            if (e->next)
            {
                Entry_140055160* sentinel = DAT_1436ce470;
                Entry_140055160* prev = 0;
                do
                {
                    if (e->key == key)
                    {
                        Entry_140055160* next = e->next;
                        if (next == sentinel)
                        {
                            if (prev)
                                prev->next = sentinel;
                            e->next = 0;
                        }
                        else
                        {
                            e->next = 0;
                            memcpy_s(e, sizeof(*e), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++DAT_1436ce468;
                        return;
                    }
                    prev = e;
                    e = e->next;
                } while (e != sentinel);
            }
        }
    }
}
}   // namespace f4m_140055160

// @f4 0x1400552f0
namespace f4m_1400552f0 {
// src: PC_PDB_2019
class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiSize);
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSSoundTagSet;
class BGSSoundTagComponent;

// src: PC_PDB_2019 (BSTScatterTableEntry<const BGSSoundTagComponent*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>)
struct SoundTagSetEntry
{
    const BGSSoundTagComponent* key;    // 00
    BGSSoundTagSet* value;              // 08
    SoundTagSetEntry* next;             // 10
};

// src: PC_PDB_2019 (BSTScatterTableKernel::NoOpPreviousValueFunctor)
struct NoOpPreviousValueFunctor
{
};

// src: PC_PDB_2019 (the BSTScatterTableKernel of the component's tag-set map; layout from the code)
struct SoundTagSetTable
{
    // SetAt<NoOpPreviousValueFunctor>: false when the table has to grow first
    bool FUN_140055f20(SoundTagSetEntry* apEntries, uint32_t auiHash, const BGSSoundTagComponent* const& arKey,
                       BGSSoundTagSet* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_140056870();                                     // Rehash

    static uint32_t CalcHash(const BGSSoundTagComponent* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    // BSTHashMap::SetAt, inlined.  src: reasoned name
    void SetAt(const BGSSoundTagComponent* const& arKey, BGSSoundTagSet* const& arValue)
    {
        const uint32_t hash = CalcHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_140055f20(m_entries, hash, arKey, arValue, functor))
            FUN_140056870();
    }

    uint8_t pad00[0x20];
    SoundTagSetEntry* m_entries;        // 20
};

extern SoundTagSetTable DAT_1436ce460;  // the component -> tag set map
extern BSSpinLock DAT_1458cf0c8;        // its lock

// src: PC_PDB_2019
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class BGSSoundTagComponent : public BaseFormComponent
{
public:
    void Load(TESFile* apFile);
};

// src: PC_PDB_2019 0x1400552f0
void BGSSoundTagComponent::Load(TESFile* apFile)
{
    if (apFile) {
        uint32_t uitempint = 0;
        apFile->GetChunkData(&uitempint, sizeof(uitempint));
        BGSSoundTagSet* psoundTags = (BGSSoundTagSet*)(uintptr_t)uitempint;
        if (psoundTags) {
            DAT_1458cf0c8.Lock();
            DAT_1436ce460.SetAt(this, psoundTags);
            DAT_1458cf0c8.Unlock();
        }
    }
}
}   // namespace f4m_1400552f0

// @f4 0x140055420
namespace f4m_140055420 {
class BGSSoundTagComponent;

unsigned int FUN_140055420(const BGSSoundTagComponent*)
{
    return 0x43544143u;
}
}   // namespace f4m_140055420

// @f4 0x140055430
namespace f4m_140055430 {
// Does nothing (an empty override or callback).
void FUN_140055430()
{
}
}   // namespace f4m_140055430

// @f4 0x140055440
namespace f4m_140055440 {
// A chained hash-table node: the object that is registered is stored as the
// key of a 24-byte slot in the bucket array.  src: reasoned name
struct SoundTagSlot
{
    void*          key;   // +0x00
    void*          value; // +0x08
    SoundTagSlot*  next;  // +0x10
};

extern "C" {
    void FUN_1400244d0(void* lock, uint32_t flags);
    void FUN_141b10830(uint32_t* outHash, void* object, uint32_t flags);
}

extern SoundTagSlot* DAT_1436ce480;
extern uint32_t      DAT_1436ce464;
extern uint32_t      DAT_1436ce468;
extern SoundTagSlot* DAT_1436ce470;
extern long DAT_1458cf0c8;
extern long DAT_1458cf0cc;

// The component this virtual method belongs to.  src: RTTI
struct BGSSoundTagComponent
{
    void FUN_140055440();
};

// Slot 3: unregister the tag object from the global hash table, then release
// the lock that guards it.
void BGSSoundTagComponent::FUN_140055440()
{
    void* self = this;
    FUN_1400244d0(&DAT_1458cf0c8, 0);

    uint32_t hash;
    FUN_141b10830(&hash, self, 0);

    SoundTagSlot* table = DAT_1436ce480;
    if (table)
    {
        uint32_t index = (DAT_1436ce464 - 1) & hash;
        SoundTagSlot* slot = &table[index];
        if (slot->next)
        {
            SoundTagSlot* previous = NULL;
            SoundTagSlot* const end = DAT_1436ce470;
        search:
            if (slot->key == self)
                goto found;
            previous = slot;
            slot = slot->next;
            if (slot != end)
                goto search;
            goto released;
        found:
            SoundTagSlot* following = slot->next;
            if (following == end)
            {
                if (previous)
                    previous->next = end;
                slot->next = NULL;
            }
            else
            {
                slot->next = NULL;
                memcpy_s(slot, sizeof(SoundTagSlot), following, sizeof(SoundTagSlot));
                following->next = NULL;
            }
            ++DAT_1436ce468;
        }
    }

released:
    uint32_t count = (uint32_t)DAT_1458cf0cc;
    if (count - 1 == 0)
    {
        DAT_1458cf0c8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458cf0cc, 0, (long)count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458cf0cc);
    }
}
}   // namespace f4m_140055440

// @f4 0x140055530
namespace f4m_140055530 {
class BGSSoundTagSet : public TESForm {};
class BGSSoundTagComponent { public: virtual void InitComponent(TESForm* owner); };
struct TESFile;
extern "C" void* FUN_142936c62(void*, long, const void*, const void*, int);
struct Entry {
    const BGSSoundTagComponent* key;
    BGSSoundTagSet* tags;
    Entry* next;
};
struct NoOpPreviousValue {};
struct SoundTagTable;
extern SoundTagTable DAT_1436ce460;
extern uint32_t DAT_1436ce464, DAT_1436ce468;
extern Entry* DAT_1436ce470;
extern Entry* DAT_1436ce480;
extern BSSpinLock DAT_1458cf0c8;

extern "C" void FUN_141b10830(uint32_t&, uintptr_t, uint32_t);
extern "C" TESFile* FUN_140153690(TESForm*, int);
extern "C" void FUN_1401549f0(uint32_t&, TESFile*);
extern "C" TESForm* FUN_140152c90(uint32_t);
extern "C" bool FUN_140055f20(SoundTagTable*, Entry*, uint32_t, const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, NoOpPreviousValue&);
extern "C" void FUN_140056870(SoundTagTable*);

static inline uint32_t Hash(const BGSSoundTagComponent* key) {
    uint32_t hash;
    FUN_141b10830(hash, reinterpret_cast<uintptr_t>(key), 0);
    return hash;
}
static inline Entry* Bucket(uint32_t hash) {
    return DAT_1436ce480 ? &DAT_1436ce480[hash & (DAT_1436ce464 - 1)] : 0;
}
static inline bool Find(const BGSSoundTagComponent* key, BGSSoundTagSet*& tags) {
    uint32_t hash = Hash(key);
    Entry* found = 0;
    Entry* entry = Bucket(hash);
    if (entry && entry->next) {
        do {
            if (entry->key == key) { found = entry; break; }
            entry = entry->next;
        } while (entry && entry != DAT_1436ce470);
    }
    bool success = found != 0;
    if (success) tags = found->tags;
    return success;
}
static inline void Set(const BGSSoundTagComponent* key, BGSSoundTagSet* const& tags) {
    NoOpPreviousValue previous;
    uint32_t hash = Hash(key);
    while (!FUN_140055f20(&DAT_1436ce460, DAT_1436ce480, hash, key, tags, previous))
        FUN_140056870(&DAT_1436ce460);
}
// src: PC_PDB_2019 0x140055530
void BGSSoundTagComponent::InitComponent(TESForm* owner) {
    BSAutoLock<BSSpinLock> lock(DAT_1458cf0c8);
    BGSSoundTagSet* tags;
    if (owner && Find(this, tags)) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tags));
        if (formID) {
            FUN_1401549f0(formID, FUN_140153690(owner, -1));
            tags = static_cast<BGSSoundTagSet*>(FUN_142936c62(FUN_140152c90(formID), 0, &typeid(TESForm), &typeid(BGSSoundTagSet), 0));
            if (!tags) {
                uint32_t hash = Hash(this);
                if (!DAT_1436ce480) return;
                Entry* entry = &DAT_1436ce480[hash & (DAT_1436ce464 - 1)];
                if (!entry->next) return;
                Entry* previous = 0;
                do {
                    if (entry->key == this) {
                        Entry* next = entry->next;
                        if (next == DAT_1436ce470) {
                            if (previous) previous->next = DAT_1436ce470;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++DAT_1436ce468;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_1436ce470);
                return;
            }
        }
        Set(this, tags);
    }
}
}   // namespace f4m_140055530

// @f4 0x1400557b0
namespace f4m_1400557b0 {
// Does nothing (an empty override or callback).
void FUN_1400557b0()
{
}
}   // namespace f4m_1400557b0

// @f4 0x1400557c0
namespace f4m_1400557c0 {
class TESForm;
class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent(TESForm *);
  virtual void CopyComponent(BaseFormComponent *);
  virtual void CopyComponent(BaseFormComponent *, TESForm *);
};
class BGSSoundTagComponent : public BaseFormComponent {
public:
  virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
};
class BGSSoundTagSet;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct SoundTagMap {
  struct Entry {
    const BGSSoundTagComponent *key;
    BGSSoundTagSet *value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BGSSoundTagComponent *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSSoundTagComponent *key, BGSSoundTagSet *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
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
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
extern BSSpinLock DAT_1458cf0c8;
extern SoundTagMap DAT_1436ce460;
extern bool FUN_140055da0(SoundTagMap *, SoundTagMap::Entry *, unsigned,
                          const BGSSoundTagComponent *const &,
                          BGSSoundTagSet *const &, BGSSoundTagSet *&);
extern void FUN_140056870(SoundTagMap *);

// src: PC_PDB_2019 0x1400557c0
void BGSSoundTagComponent::CopyComponent(BaseFormComponent *apCopyFC,
                                         TESForm *apOwner) {
  if (!apCopyFC || apCopyFC->GetFormComponentType() != 'CTAC')
    return;
  DAT_1458cf0c8.Lock();
  BGSSoundTagSet *pcopyTags;
  if (DAT_1436ce460.Get(static_cast<BGSSoundTagComponent *>(apCopyFC),
                        pcopyTags)) {
    BGSSoundTagSet *pmyOldTags;
    const BGSSoundTagComponent *key = this;
    unsigned hash = SoundTagMap::Hash(key);
    while (!FUN_140055da0(&DAT_1436ce460, DAT_1436ce460.entries, hash, key,
                          pcopyTags, pmyOldTags))
      FUN_140056870(&DAT_1436ce460);
  } else {
    unsigned hash = SoundTagMap::Hash(this);
    if (DAT_1436ce460.entries) {
      SoundTagMap::Entry *cursor =
          DAT_1436ce460.entries + (hash & (DAT_1436ce460.capacity - 1));
      if (cursor->next) {
        SoundTagMap::Entry *previous = 0;
        do {
          if (cursor->key == this) {
            SoundTagMap::Entry *next = cursor->next;
            if (next == DAT_1436ce460.sentinel) {
              if (previous)
                previous->next = DAT_1436ce460.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++DAT_1436ce460.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != DAT_1436ce460.sentinel);
      }
    }
  }
  DAT_1458cf0c8.Unlock();
}
}   // namespace f4m_1400557c0

// @f4 0x1400559f0
namespace f4m_1400559f0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1400559f0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1400559f0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1400559f0

// @f4 0x140055a10
namespace f4m_140055a10 {
void FUN_141b10830(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_140055a10(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace f4m_140055a10

// @f4 0x140055a30
namespace f4m_140055a30 {
struct ScatterTableEntry140055a30
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140055a30* next;
};

struct ScatterTable140055a30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140055a30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140055a30(ScatterTable140055a30* table, ScatterTableEntry140055a30* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140055a30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140055a30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140055a30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140055a30

// @f4 0x140055b10
namespace f4m_140055b10 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140055b10(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140055b10

// @f4 0x140055be0
namespace f4m_140055be0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_140055be0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140055be0

// @f4 0x140055c60
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED")
namespace f4m_140055c60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED
#define F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED
class BGSSoundTagSet : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140055c60(FormReference<BGSSoundTagSet>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSSoundTagSet*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140055c60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED")

// @f4 0x140055ce0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140055ce0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140055ce0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140055ce0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140055f20
namespace f4m_140055f20 {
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

extern "C" ScatterTableEntry* FUN_140056720(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140055f20(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140055f20(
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
                ScatterTableEntry* freeEntry = FUN_140056720(this, entries);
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
}   // namespace f4m_140055f20
