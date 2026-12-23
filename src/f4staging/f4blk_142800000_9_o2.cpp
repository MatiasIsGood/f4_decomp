// src/f4staging/f4blk_142800000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstring>
#include "BSTArray.h"

// @f4 0x142809130
namespace f4m_142809130 {
class BSImagespaceShaderVatsTargetDebug;

void FUN_142809130(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142809130

// @f4 0x142809140
namespace f4m_142809140 {
class BSImagespaceShaderVatsTargetDebug;

bool FUN_142809140(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace f4m_142809140

// @f4 0x142809150
namespace f4m_142809150 {
uint32_t FUN_142809150(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xa8);
}
}   // namespace f4m_142809150

// @f4 0x142809160
namespace f4m_142809160 {
class NiAVObject
{
public:
    virtual void Dtor();
    virtual void DeleteThis();

    long m_uiRefCount; // 0x8
};

struct AlwaysMatchFunctor
{
    uint8_t unused;
};

extern unsigned char DAT_1438c7890;
extern unsigned char DAT_1438c78a8[];
extern void* DAT_1438c78c8;
extern unsigned char DAT_14672228a;
extern BSSpinLock DAT_1467222a0;

void FUN_141b107a0(uint32_t* crc, uint32_t data, uint32_t seed);
void FUN_141ae6ed0(void* table);
bool FUN_14280ba10(void* table, void* pTable, uint32_t hash, uint32_t* key, NiAVObject** value, NiAVObject** prev);
bool FUN_14280aec0(void* table, void* pTable, uint32_t hash, uint32_t* key, AlwaysMatchFunctor* functor);
void FUN_142809630(uint32_t id);

namespace BSPreCulledObjects
{
    // src: PC_PDB_2019 0x142809160
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* ap3D)
    {
        uint32_t id = auiID;

        if (DAT_1438c7890)
        {
            DAT_1467222a0.Lock();

            if (ap3D)
            {
                NiAVObject* spprev = 0;
                NiAVObject* aValue = ap3D;
                {
                    long incCount = _InterlockedIncrement(&ap3D->m_uiRefCount);
                    (void)incCount;

                    uint32_t auiHashValue;
                    FUN_141b107a0(&auiHashValue, auiID, 0);
                    id = auiHashValue;
                    while (!FUN_14280ba10(DAT_1438c78a8, DAT_1438c78c8, id, &auiID, &aValue, &spprev))
                    {
                        FUN_141ae6ed0(DAT_1438c78a8);
                    }

                    long decCount = _InterlockedDecrement(&ap3D->m_uiRefCount);
                    if (decCount == 0)
                    {
                        ap3D->DeleteThis();
                    }
                }

                uint8_t highByte = static_cast<uint8_t>(auiID >> 24);
                if (highByte != 0xFD)
                {
                    uint8_t current = DAT_14672228a;
                    if (highByte > current)
                    {
                        current = highByte;
                    }
                    DAT_14672228a = current;
                }

                if (spprev)
                {
                    long prevCount = _InterlockedDecrement(&spprev->m_uiRefCount);
                    if (prevCount == 0)
                    {
                        spprev->DeleteThis();
                    }
                }
            }
            else
            {
                uint32_t auiHashValue;
                FUN_141b107a0(&auiHashValue, id, 0);
                AlwaysMatchFunctor arFunctor;
                FUN_14280aec0(DAT_1438c78a8, DAT_1438c78c8, auiHashValue, &auiID, &arFunctor);
                FUN_142809630(id);
            }

            DAT_1467222a0.Unlock();
        }
    }
}
}   // namespace f4m_142809160

// @f4 0x142809310
namespace f4m_142809310 {
// 16-byte value stored in the table (copied as two qwords by the insert).
struct Value_142809310
{
    void* object;
    void* extra;
};

extern bool DAT_1438c7890;          // table initialized
extern BSSpinLock DAT_1467222f0;    // table lock
extern char DAT_1438c78d8;          // scatter table
extern void* DAT_1438c78f8;         // scatter table entries

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed) throw();  // hash
// Tries to insert (key, value); false means the table must grow first. The last argument is not used by it.
bool FUN_14280b6d0(void* table, void* entries, uint32_t hash, const uint32_t* key,
                   const Value_142809310* value, bool* inserted) throw();
void FUN_14280d2d0(void* table) throw();                              // grow

// Holds the spin lock for its scope.
struct BSAutoLock_142809310
{
    explicit BSAutoLock_142809310(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_142809310() throw()
    {
        uint32_t expected = lock->lockCount;
        uint32_t count = expected - 1;
        if (count == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    BSSpinLock* lock;
};

void FUN_142809310(uint32_t id, const Value_142809310* value)
{
    uint32_t key = id;
    if (DAT_1438c7890) {
        BSAutoLock_142809310 guard(&DAT_1467222f0);
        if (value->object) {
            uint32_t hashValue;
            FUN_141b107a0(&hashValue, key, 0);
            uint32_t hash = hashValue;
            bool inserted;
            bool done = FUN_14280b6d0(&DAT_1438c78d8, DAT_1438c78f8, hash, &id, value, &inserted);
            while (!done) {
                FUN_14280d2d0(&DAT_1438c78d8);
                done = FUN_14280b6d0(&DAT_1438c78d8, DAT_1438c78f8, hash, &id, value, &inserted);
            }
        }
    }
}
}   // namespace f4m_142809310

// @f4 0x142809410
namespace f4m_142809410 {
struct VisibilityCallback {
  void (*function)(void *, bool);
  void *context;
  VisibilityCallback &operator=(const VisibilityCallback &rhs) {
    if (&rhs != this) {
      function = rhs.function;
      context = rhs.context;
    }
    return *this;
  }
};
struct CallbackEntry {
  unsigned key;
  VisibilityCallback value;
  CallbackEntry *next;
};
struct NoOpPreviousValueFunctor {};
extern void FUN_141b107a0(unsigned &crc, unsigned key, unsigned initial);
inline unsigned HashID(const unsigned &key) {
  unsigned crc;
  FUN_141b107a0(crc, key, 0);
  return crc;
}
struct CallbackTable {
  unsigned metadata;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIndex;
  CallbackEntry *sentinel;
  void *allocator;
  CallbackEntry *entries;

  bool FUN_14280b6d0(CallbackEntry *, unsigned, const unsigned &,
                     const VisibilityCallback &, NoOpPreviousValueFunctor &);
  void FUN_14280d2d0();
  CallbackEntry *Find(const unsigned &key) const {
    unsigned hash = HashID(key);
    CallbackEntry *found = 0;
    if (entries) {
      CallbackEntry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool Get(const unsigned &key, VisibilityCallback &value) const {
    CallbackEntry *entry = Find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
  void Set(const unsigned &key, const VisibilityCallback &value,
           unsigned hash) {
    NoOpPreviousValueFunctor previous;
    while (!FUN_14280b6d0(entries, hash, key, value, previous))
      FUN_14280d2d0();
  }
};
extern bool DAT_1438c7890;
extern BSSpinLock DAT_1467222f0;
extern CallbackTable DAT_1438c78d8;

namespace BSPreCulledObjects {
// src: PC_PDB_2019 0x142809410
void ChangeVisibilityCallBackID(unsigned auiOldID, unsigned auiNewID) {
  unsigned storedID = auiNewID;
  if (DAT_1438c7890) {
    DAT_1467222f0.Lock();
    VisibilityCallback callback;
    if (DAT_1438c78d8.Get(auiOldID, callback)) {
      {
        unsigned hash = HashID(auiOldID);
        if (DAT_1438c78d8.entries) {
          CallbackEntry *entry =
              DAT_1438c78d8.entries + (hash & (DAT_1438c78d8.capacity - 1));
          if (entry->next) {
            CallbackEntry *prev = 0;
            do {
              if (entry->key == auiOldID) {
                CallbackEntry *next = entry->next;
                if (next == DAT_1438c78d8.sentinel) {
                  if (prev)
                    prev->next = DAT_1438c78d8.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                  next->next = 0;
                }
                ++DAT_1438c78d8.freeCount;
                break;
              }
              prev = entry;
              entry = entry->next;
            } while (entry != DAT_1438c78d8.sentinel);
          }
        }
      }
      DAT_1438c78d8.Set(auiNewID, callback, HashID(storedID));
    }
    DAT_1467222f0.Unlock();
  }
}
} // namespace BSPreCulledObjects
}   // namespace f4m_142809410

// @f4 0x142809630
namespace f4m_142809630 {
struct RendererValue {
    void* descriptor;
    void* resource;
};
struct ScatterEntry {
    unsigned key;
    RendererValue value;
    ScatterEntry* next;
};

extern unsigned DAT_1467222f0;
extern unsigned DAT_1467222f4;
extern unsigned DAT_1438c78dc, DAT_1438c78e0;
extern ScatterEntry* DAT_1438c78e8;
extern ScatterEntry* DAT_1438c78f8;

void FUN_1400244d0(void*, const char*) throw();
void FUN_141b107a0(unsigned*, unsigned, unsigned) throw();

void FUN_142809630(unsigned key)
{
    FUN_1400244d0(&DAT_1467222f0, 0);
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    ScatterEntry* storage = DAT_1438c78f8;
    if (storage) {
        ScatterEntry* entry = storage + ((DAT_1438c78dc - 1) & hash);
        if (entry->next) {
            ScatterEntry* previous = 0;
            do {
                if (entry->key == key) {
                    ScatterEntry* following = entry->next;
                    if (following == DAT_1438c78e8) {
                        if (previous)
                            previous->next = DAT_1438c78e8;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                    }
                    ++DAT_1438c78e0;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != DAT_1438c78e8);
        }
    }
    unsigned expected = DAT_1467222f4;
    unsigned count = expected - 1;
    if (count == 0) {
        DAT_1467222f0 = count;
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_1467222f4), count, expected);
    } else {
        _InterlockedDecrement(reinterpret_cast<long*>(&DAT_1467222f4));
    }
}
}   // namespace f4m_142809630

// @f4 0x142809820
namespace f4m_142809820 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

struct Entry142809820 {
    void* key;
    uint8_t unk8[0x10];
    Entry142809820* next;
};

extern BSSpinLock DAT_1467222f0;
extern uint32_t DAT_1438c790c;
extern uint32_t DAT_1438c7910;
extern Entry142809820* DAT_1438c7918;
extern Entry142809820* DAT_1438c7928;

extern void FUN_141b10830(uint32_t* out, void* key, uint32_t seed);

void FUN_142809820(void* key) {
    DAT_1467222f0.Lock();
    uint32_t h;
    FUN_141b10830(&h, key, 0);
    Entry142809820* table = DAT_1438c7928;
    if (table) {
        Entry142809820* e = &table[h & (DAT_1438c790c - 1)];
        if (e->next) {
            Entry142809820* sent = DAT_1438c7918;
            Entry142809820* prev = 0;
            do {
                if (e->key == key) {
                    Entry142809820* nxt = e->next;
                    if (nxt == sent) {
                        if (prev) {
                            prev->next = sent;
                        }
                        e->next = 0;
                    } else {
                        e->next = 0;
                        memcpy_s(e, 0x20, nxt, 0x20);
                        nxt->next = 0;
                    }
                    ++DAT_1438c7910;
                    break;
                }
                prev = e;
                e = e->next;
            } while (e != sent);
        }
    }
    DAT_1467222f0.Unlock();
}
}   // namespace f4m_142809820

// @f4 0x142809910
namespace f4m_142809910 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142809910;
struct Object2_142809910;
struct Object3_142809910;
struct Object4_142809910;

struct Object_142809910
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2_142809910
{
    void* m0; // +0x0
};

struct Object3_142809910
{
    void* m0; // +0x0
};

struct Object4_142809910
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_146722280;
extern void* DAT_146722290;
extern void* DAT_146722298;
Object_142809910* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b13830(Object_142809910*);

namespace BSPreCulledObjects
{
// src: PC_PDB_2019 0x142809910
void BeginFrame()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_142809910* result2 = (Object_142809910*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0));
    if (result2 != 0)
    {
        FUN_141b13830(result2);
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        Object2_142809910* sub = (Object2_142809910*)&result2->m8;
        sub->m0 = 0;
        result2->m10 = sub;
        result2->m30 = 0;
        result2->m38 = 0;
        DAT_146722290 = result2;
    }
    else
    {
        DAT_146722290 = 0;
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_142809910* result5 = (Object_142809910*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0));
    if (result5 != 0)
    {
        FUN_141b13830(result5);
        result5->m18 = 0;
        result5->m10 = &result5->m8;
        result5->m20 = 0;
        result5->m28 = 0;
        Object3_142809910* sub2 = (Object3_142809910*)&result5->m8;
        sub2->m0 = 0;
        result5->m30 = 0;
        result5->m38 = 0;
        DAT_146722298 = result5;
    }
    else
    {
        DAT_146722298 = 0;
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_142809910* result8 = (Object_142809910*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0));
    if (result8 != 0)
    {
        FUN_141b13830(result8);
        result8->m18 = 0;
        result8->m10 = &result8->m8;
        result8->m20 = 0;
        result8->m28 = 0;
        Object4_142809910* sub3 = (Object4_142809910*)&result8->m8;
        sub3->m0 = 0;
        result8->m30 = 0;
        result8->m38 = 0;
        DAT_146722280 = result8;
        return;
    }
    DAT_146722280 = 0;
}
}
}   // namespace f4m_142809910

// @f4 0x142809a90
namespace f4m_142809a90 {
void FUN_142809b10(int);

void FUN_142809a90()
{
    FUN_142809b10(0);
}
}   // namespace f4m_142809a90

// @f4 0x142809aa0
namespace f4m_142809aa0 {
extern void* DAT_142c4a948;
extern uint8_t DAT_1438c7890;
extern uint32_t* DAT_1467222a8;
extern uint32_t DAT_1467222b0;
extern uint8_t DAT_1467222b8;
extern uint32_t __fastcall FUN_141b10d80(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor_142809aa0 {
    void* m_o0;
    void* m_o8;
};

void __fastcall FUN_142809aa0(uint32_t val) {
    if (DAT_1438c7890 != 0) {
        Functor_142809aa0 functor;
        functor.m_o0 = &DAT_142c4a948;
        functor.m_o8 = &DAT_1467222a8;
        uint32_t idx = FUN_141b10d80(&DAT_1467222b8, &functor, DAT_1467222b0, 4);
        if (idx != 0xFFFFFFFF) {
            uint32_t* pDst = DAT_1467222a8 + idx;
            if (pDst) {
                *pDst = val;
            }
        }
    }
}
}   // namespace f4m_142809aa0

// @f4 0x142809b10
namespace f4m_142809b10 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_146722280;
extern uint64_t DAT_146722290;
extern uint64_t DAT_146722298;
extern uint64_t DAT_1467222a8;
extern uint32_t DAT_1467222b8;
extern uint64_t DAT_1467222c0;
extern uint32_t DAT_1467222d0;
extern uint64_t DAT_1467222d8;
extern uint32_t DAT_1467222e8;
void FUN_141b111f0(uint64_t);
void FUN_14280c2a0(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_142809b10(char argument1)

{
  int64_t value1;
  
  if (DAT_1467222a8 != 0) {
    if (argument1 != '\0') {
      FUN_141b111f0((uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1467222a8)));
    }
    DAT_1467222b8 = 0;
  }
  value1 = DAT_146722290;
  if (DAT_146722290 != 0) {
    FUN_14280c2a0((uint64_t)(DAT_146722290));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  DAT_146722290 = 0;
  if (DAT_1467222c0 != 0) {
    if (argument1 != '\0') {
      FUN_141b111f0((uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1467222c0)));
    }
    DAT_1467222d0 = 0;
  }
  value1 = DAT_146722298;
  if (DAT_146722298 != 0) {
    FUN_14280c2a0((uint64_t)(DAT_146722298));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  DAT_146722298 = 0;
  if (DAT_1467222d8 != 0) {
    if (argument1 != '\0') {
      FUN_141b111f0((uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1467222d8)));
    }
    DAT_1467222e8 = 0;
  }
  value1 = DAT_146722280;
  if (DAT_146722280 != 0) {
    FUN_14280c2a0((uint64_t)(DAT_146722280));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  DAT_146722280 = 0;
  return;
}
}   // namespace f4m_142809b10

// @f4 0x142809c80
namespace f4m_142809c80 {
extern char DAT_1467222a8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142809c80() const;
};

const void* BGSProcedureRangeExecState::FUN_142809c80() const
{
    return &DAT_1467222a8;
}
}   // namespace f4m_142809c80

// @f4 0x142809c90
namespace f4m_142809c90 {
// A global singleton pointer.
extern void* DAT_146722290;

// Returns the singleton stored at DAT_146722290.
void* FUN_142809c90()
{
    return DAT_146722290;
}
}   // namespace f4m_142809c90

// @f4 0x142809ca0
namespace f4m_142809ca0 {
extern char DAT_1467222c0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142809ca0() const;
};

const void* BGSProcedureRangeExecState::FUN_142809ca0() const
{
    return &DAT_1467222c0;
}
}   // namespace f4m_142809ca0

// @f4 0x142809cb0
namespace f4m_142809cb0 {
extern void* DAT_146722298;

void* FUN_142809cb0()
{
    return DAT_146722298;
}
}   // namespace f4m_142809cb0

// @f4 0x142809cc0
namespace f4m_142809cc0 {
extern char DAT_1467222d8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142809cc0() const;
};

const void* BGSProcedureRangeExecState::FUN_142809cc0() const
{
    return &DAT_1467222d8;
}
}   // namespace f4m_142809cc0

// @f4 0x142809cd0
namespace f4m_142809cd0 {
extern void* DAT_146722280;

void* FUN_142809cd0()
{
    return DAT_146722280;
}
}   // namespace f4m_142809cd0

// @f4 0x142809ce0
namespace f4m_142809ce0 {
extern unsigned char DAT_1438c790c[];
extern unsigned char DAT_1438c7918[];
extern unsigned char DAT_1438c7928[];
extern unsigned char DAT_1438c7968[];
extern unsigned char DAT_1438c7988[];
extern unsigned char DAT_1467222f0[];
extern unsigned char DAT_1467222f4[];
void FUN_1400244d0(__int64, int);
void FUN_141b10830(__int64, __int64, int);
unsigned char FUN_1427b31e0(__int64, __int64, int, __int64, __int64, __int64);
void FUN_1427b5ba0(__int64);

void FUN_142809ce0(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    unsigned int v1004;
    __int64 v1018;
    unsigned int v1019;
    __int64 v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    int v_lh2;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    __int64 v1044;
    unsigned int v1058;
    int v_lh3;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1064;
    unsigned char v1069;
    __int64 v1078;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned char v1102;
    unsigned int v1111;
    unsigned int v1112;
    char v_lh1;
    __int64 t31;
    int v_w_rax;
    __int64 t35;
    int t37;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)DAT_1467222f0);
    v1004 = (unsigned int)((unsigned int)0);
    FUN_1400244d0((__int64)(v1003), (int)((int)(v1004)));
    v1018 = (__int64)((__int64)&v_lh2);
    v1019 = (unsigned int)((unsigned int)0);
    v1020 = (__int64)(v1002);
    FUN_141b10830((__int64)(v1018), (__int64)(v1020), (int)((int)(v1019)));
    v1034 = (__int64)((__int64)(*(__int64*)DAT_1438c7928));
    if (v1034 != (__int64)0) {
        v1035 = (unsigned int)((int)(*(int*)DAT_1438c790c));
        v1036 = (unsigned int)(v_lh2);
        v1037 = (unsigned int)(v1035 - (unsigned int)1);
        v1038 = (__int64)(v1037 & v1036);
        v1039 = (__int64)(v1038 << (unsigned char)5);
        v1040 = (__int64)(v1039 + v1034);
        if (v1040 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1040) + 24) != (__int64)0) {
                v1041 = (__int64)((__int64)(*(__int64*)DAT_1438c7918));
                L142809d50:;
                if ((__int64)*(__int64*)((char*)(v1040)) != v1002) {
                    v1040 = (__int64)(*(__int64*)((char*)(v1040) + 24));
                    if (v1040 == (__int64)0) goto L142809df2;
                    if (v1040 != v1041) goto L142809d50;
                    goto L142809df2;
                }
                v1042 = (__int64)((__int64)&v_lh3);
                v1043 = (unsigned int)((unsigned int)0);
                v1044 = (__int64)(v1002);
                FUN_141b10830((__int64)(v1042), (__int64)(v1044), (int)((int)(v1043)));
                v1058 = (unsigned int)(v_lh3);
                v1059 = (__int64)((__int64)(*(__int64*)DAT_1438c7988));
                v1060 = (__int64)((__int64)&v_lh1);
                v1061 = (__int64)((__int64)&a0);
                v1062 = (__int64)((__int64)DAT_1438c7968);
                v1063 = (__int64)((__int64)&a0);
                v1064 = (unsigned int)(v1058);
                v1069 = (unsigned char)FUN_1427b31e0((__int64)(v1062), (__int64)(v1059), (int)((int)(v1064)), (__int64)(v1061), (__int64)(v1063), (__int64)(v1060));
                if (v1069 == (unsigned char)0) {
                    do {
                        v1078 = (__int64)((__int64)DAT_1438c7968);
                        FUN_1427b5ba0((__int64)(v1078));
                        v1092 = (__int64)((__int64)(*(__int64*)DAT_1438c7988));
                        v1093 = (__int64)((__int64)&v_lh1);
                        v1094 = (__int64)((__int64)&a0);
                        v1095 = (__int64)((__int64)&a0);
                        v1096 = (__int64)((__int64)DAT_1438c7968);
                        v1097 = (unsigned int)(v1058);
                        v1102 = (unsigned char)FUN_1427b31e0((__int64)(v1096), (__int64)(v1092), (int)((int)(v1097)), (__int64)(v1095), (__int64)(v1094), (__int64)(v1093));
                    } while (v1102 == (unsigned char)0);
                }
            }
        }
    }
    L142809df2:;
    v1111 = (unsigned int)((int)(*(int*)DAT_1467222f4));
    v1112 = (unsigned int)(v1111 + (unsigned int)(-1));
    if (v1112 == (unsigned int)0) {
        *(int*)DAT_1467222f0 = (int)(v1112);
        _mm_mfence();
        t31 = (__int64)((__int64)DAT_1467222f4);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t31), (long)((int)(v1112)), (long)((int)(v1111)));
        (int)((int)(v1111)); return;
    }
    t35 = (__int64)((__int64)DAT_1467222f4);
    t37 = (int)_InterlockedDecrement((long*)(t35));
    (int)((int)(v1111));
}
}   // namespace f4m_142809ce0

// @f4 0x142809e30
namespace f4m_142809e30 {
extern uint8_t DAT_1438c7890;
extern uint8_t DAT_146722288;
extern uint8_t DAT_146722289;

bool FUN_142809e30()
{
    if (DAT_146722288 != 0) {
        if (DAT_1438c7890 != 0) {
            if (DAT_146722289 == 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_142809e30

// @f4 0x142809e60
namespace f4m_142809e60 {
extern uint8_t DAT_146722288;

uint32_t FUN_142809e60()
{
    return DAT_146722288;
}
}   // namespace f4m_142809e60

// @f4 0x142809e70
namespace f4m_142809e70 {
extern bool DAT_146722288;
extern bool DAT_1438c7890;
extern bool DAT_146722289;
void FUN_14280aab0();

void FUN_142809e70(bool enabled)
{
    DAT_146722288 = enabled;
    if (!enabled || !DAT_1438c7890 || DAT_146722289)
    {
        FUN_14280aab0();
    }
}
}   // namespace f4m_142809e70

// @f4 0x142809ea0
namespace f4m_142809ea0 {
extern uint8_t DAT_146722289;

uint32_t FUN_142809ea0()
{
    return DAT_146722289;
}
}   // namespace f4m_142809ea0

// @f4 0x142809eb0
namespace f4m_142809eb0 {
extern uint8_t DAT_146722288;
extern uint8_t DAT_146722289;
extern uint8_t DAT_1438c7890;

void FUN_14280aab0(void);

void FUN_142809eb0(uint8_t enable, uint8_t forceUpdate)
{
    bool wasEnabled = DAT_146722288 != 0;
    DAT_146722289 = enable;
    if (wasEnabled && DAT_1438c7890 != 0) {
        if (enable == 0) {
            return;
        }
    }
    if (forceUpdate != 0) {
        FUN_14280aab0();
    }
}
}   // namespace f4m_142809eb0

// @f4 0x142809ee0
namespace f4m_142809ee0 {
struct NiBound {
  float x, y, z, radius;
};
struct NiAVObject {
  char sceneState[0xb0];
  NiBound worldBound;
  char properties[0x48];
  union {
    unsigned __int64 flags;
    unsigned char flagBytes[8];
  };
  bool visible() const { return ((flags >> 40) & 1) == 0; }
};
class BSCullingGroup;
void FUN_14280a690(unsigned);
void FUN_14280a7e0();
extern NiAVObject *FUN_14280a5e0(unsigned);
extern void FUN_141cccc30(BSCullingGroup *, NiAVObject *, const NiBound &,
                          unsigned);
extern unsigned char DAT_14672228a;
extern BSSpinLock DAT_1467222a0;

struct CullEntry {
  NiAVObject *object;
  unsigned flags;
};
struct CullPage {
  CullEntry entries[512];
  CullPage *next;
  CullEntry *end() { return entries + 512; }
};
struct CullIterator {
  CullEntry *entry;
  CullPage *page;
  CullIterator(const CullIterator &it) : entry(it.entry), page(it.page) {}
  CullIterator(CullEntry *e, CullPage *p) : entry(e), page(p) {}
  void advance() {
    if (++entry >= page->end()) {
      page = page->next;
      if (page)
        entry = page->entries;
    }
  }
};
struct CullQueue {
  void *heap;
  CullPage *head, **link, *tail, *spare;
  CullEntry *back, *front;
  CullIterator end() const {
    CullEntry *e = back;
    if (tail && e >= tail->end() && tail->next)
      e = tail->next->entries;
    return CullIterator(e, 0);
  }
  CullIterator begin() const {
    return front == back ? end() : CullIterator(head ? front : 0, head);
  }
};
extern CullQueue *DAT_146722290;
struct IDIterator {
  unsigned *ptr;
  IDIterator(unsigned *p) : ptr(p) {}
  unsigned &operator*() const { return *ptr; }
  IDIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const IDIterator &other) const { return ptr != other.ptr; }
};
struct IDRange {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  IDIterator begin() const {
    return empty() ? 0 : static_cast<unsigned *>(storage.data);
  }
  IDIterator end() const {
    unsigned *p = 0;
    if (!empty())
      p = static_cast<unsigned *>(storage.data) + count.size;
    return p;
  }
};
extern IDRange DAT_1467222a8;
namespace BSPreCulledObjects {
// src: PC_PDB_2019 0x142809ee0
void AddToCullingGroup(BSCullingGroup &arCullingGroup,
                       BSCullingGroup &arNonShadowCullingGroup) {
  DAT_1467222a0.Lock();
  const IDRange &ids = DAT_1467222a8;
  for (auto &&it = ids.begin(), &&end = ids.end(); it != end; ++it) {
    unsigned id = *it;
    unsigned group = id >> 24;
    if (!group || group == 0xfd) {
      NiAVObject *object = FUN_14280a5e0(id);
      if (object && !(object->flagBytes[0] & 1)) {
        if (object->visible())
          FUN_141cccc30(&arCullingGroup, object, object->worldBound, 0);
        else
          FUN_141cccc30(&arNonShadowCullingGroup, object, object->worldBound,
                        0);
        FUN_14280a690(id);
      }
    } else {
      for (unsigned i = 1; i <= DAT_14672228a; ++i) {
        if (i != 0xfd) {
          id = (id & 0xffffff) | (i << 24);
          NiAVObject *object = FUN_14280a5e0(id);
          if (object && !(object->flagBytes[0] & 1)) {
            if (object->visible())
              FUN_141cccc30(&arCullingGroup, object, object->worldBound, 0);
            else
              FUN_141cccc30(&arNonShadowCullingGroup, object,
                            object->worldBound, 0);
            FUN_14280a690(id);
          }
        }
      }
    }
  }
  DAT_1467222a0.Unlock();
  CullQueue *queue = DAT_146722290;
  if (queue) {
    CullIterator cursor = queue->begin(), stop = queue->end();
    for (; cursor.entry != stop.entry; cursor.advance()) {
      CullEntry &item = *cursor.entry;
      if (item.object->visible())
        FUN_141cccc30(&arCullingGroup, item.object, item.object->worldBound,
                      item.flags);
      else
        FUN_141cccc30(&arNonShadowCullingGroup, item.object,
                      item.object->worldBound, item.flags);
    }
  }
  FUN_14280a7e0();
}
} // namespace BSPreCulledObjects
}   // namespace f4m_142809ee0
