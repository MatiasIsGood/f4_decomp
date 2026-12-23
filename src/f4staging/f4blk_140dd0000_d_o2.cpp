// src/f4staging/f4blk_140dd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x140ddd0b0
namespace f4m_140ddd0b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41148[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf730(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_1425385a0();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddd0b0(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf730(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41148;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_1425385a0();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddd0b0

// @f4 0x140ddd1e0
namespace f4m_140ddd1e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d411c0[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf850(void*, Object*);
void* FUN_140df1a70(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int DAT_145ac67fc;
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddd1e0(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf850(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d411c0;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (DAT_145ac67fc == 0)
                  BSCRC32::GenerateCRC(DAT_145ac67fc, "MovementMessageNewPathImmediate", BSCRC32::kForceCaseNone, 0);
              int result2 = DAT_145ac67fc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddd1e0

// @f4 0x140ddd330
namespace f4m_140ddd330 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41070[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf990(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_142535840();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddd330(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf990(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41070;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_142535840();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddd330

// @f4 0x140ddd460
namespace f4m_140ddd460 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41190[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddfab0(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_142535e20();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddd460(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddfab0(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41190;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_142535e20();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddd460

// @f4 0x140ddd680
namespace f4m_140ddd680 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140deb4c0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140ddd680(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140deb4c0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140ddd680

// @f4 0x140ddd7f0
namespace f4m_140ddd7f0 {
struct FixedStr_140ddd7f0 {
    const void* pData;
};

extern "C" void FUN_141b41d70(FixedStr_140ddd7f0* dst, const FixedStr_140ddd7f0* src);

struct RefObj_140ddd7f0 {
    virtual ~RefObj_140ddd7f0();
    volatile long refCount;
};

struct SmartPtr_140ddd7f0 {
    RefObj_140ddd7f0* ptr;

    __forceinline void InitFrom(const SmartPtr_140ddd7f0& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_140ddd7f0& o) {
        RefObj_140ddd7f0* old = ptr;
        RefObj_140ddd7f0* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_140ddd7f0;
struct ScatterTable_140ddd7f0;

extern "C" void FUN_140dea210(ScatterEntry_140ddd7f0* dst, ScatterEntry_140ddd7f0* next, const FixedStr_140ddd7f0* key, const SmartPtr_140ddd7f0* value);
extern ScatterEntry_140ddd7f0* FUN_140deb520(ScatterTable_140ddd7f0* table, ScatterEntry_140ddd7f0* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140ddd7f0 {
    FixedStr_140ddd7f0 key;
    SmartPtr_140ddd7f0 value;
    ScatterEntry_140ddd7f0* next;

    __forceinline ScatterEntry_140ddd7f0(ScatterEntry_140ddd7f0* nextEntry, const FixedStr_140ddd7f0& newKey, const SmartPtr_140ddd7f0& newValue) {
        FUN_141b41d70(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140ddd7f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ddd7f0* sentinel;

    bool SetAt(ScatterEntry_140ddd7f0* entries, uint32_t hash, const FixedStr_140ddd7f0* key, const SmartPtr_140ddd7f0* value);
};

// src: PC_PDB_2019 0x140ddd7f0
bool ScatterTable_140ddd7f0::SetAt(ScatterEntry_140ddd7f0* entries, uint32_t hash, const FixedStr_140ddd7f0* key, const SmartPtr_140ddd7f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ddd7f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ddd7f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ddd7f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ddd7f0* freeEntry = FUN_140deb520(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140ddd7f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140dea210(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ddd7f0), entry, sizeof(ScatterEntry_140ddd7f0));
                        home->next = freeEntry;
                        FUN_140dea210(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ddd7f0

// @f4 0x140ddd9a0
namespace f4m_140ddd9a0 {
extern "C" {
void FUN_141b107a0(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char FUN_140ddd680(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_140df1a70(void* self);
}

struct EntryOwner_140ddd9a0
{
    char pad_0[0x198];
    void* entryList_198;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_140ddd9a0(EntryOwner_140ddd9a0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b107a0(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = FUN_140ddd680(self, self->entryList_198, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_140df1a70(self);
        result = FUN_140ddd680(self, self->entryList_198, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_140ddd9a0

// @f4 0x140ddda40
namespace f4m_140ddda40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140df1b20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ddd7f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ddda40(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ddd7f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140df1b20(table);
    }
}
}   // namespace f4m_140ddda40

// @f4 0x140dddb00
namespace f4m_140dddb00 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140dcd720(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140dddb00(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140dcd720(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140dddb00(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dddb00

// @f4 0x140dddbd0
namespace f4m_140dddbd0 {
struct NiRTTI;
class NiNode;

// What the walk looks for; FUN_141da6c00 is applied to every object of this kind.
class WalkedKind {
public:
    void FUN_141da6c00();
};

// The run-time type record of the kind.
extern const NiRTTI DAT_146544208;

// A scene object.  src: Gamebryo naming
class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();

    // The object as the type the record stands for, or null.
    void* FUN_141b97a10(const NiRTTI* type);
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

    T* object;
};

// A scene node: an object with children.  src: Gamebryo naming
class NiNode : public NiAVObject {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject* GetAt(uint32_t index) const { return children[index]; }

    NiPointer<NiAVObject>* children;
    uint16_t childCapacity;
    uint16_t childCount;
};

// Applies FUN_141da6c00 to an object when it is of the walked kind.
struct ApplyToKind {
    uint32_t operator()(NiAVObject* object) const
    {
        WalkedKind* kind = static_cast<WalkedKind*>(object->FUN_141b97a10(&DAT_146544208));
        if (kind) {
            kind->FUN_141da6c00();
        }
        return 0;
    }
};

// Walks an object and everything below it, showing each to the functor; stops going through a node's children
// once a subtree answers 1.
uint32_t FUN_140dddbd0(NiAVObject* object, ApplyToKind& functor)
{
    uint32_t result = 0;
    if (object) {
        result = functor(object);
        NiNode* node = object->IsNode();
        if (node) {
            uint32_t count = node->childCount;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = FUN_140dddbd0(node->GetAt(i), functor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140dddbd0

// @f4 0x140dddca0
namespace f4m_140dddca0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140dcaea0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140dddca0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140dcaea0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140dddca0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dddca0

// @f4 0x140dddd70
namespace f4m_140dddd70 {
extern uint8_t DAT_146544208;
void* FUN_141b97a10(void* obj, void* rtti);
void FUN_141da6c30(void* casted, void* target);

struct Obj;

struct NiPointer {
    Obj* ptr;
    operator Obj*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node* v4();
};

int FUN_140dddd70(Obj* obj, void** arg)
{
    int result = 0;
    if (obj) {
        void* casted = FUN_141b97a10(obj, &DAT_146544208);
        if (casted) {
            FUN_141da6c30(casted, *arg);
        }
        Node* node = obj->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = FUN_140dddd70(node->children.data[i], arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_140dddd70

// @f4 0x140ddde30
namespace f4m_140ddde30 {
struct Node_140ddde30;
struct Leaf_140ddde30;

class Object_140ddde30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140ddde30* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_140ddde30* unk40();
};

struct Node_140ddde30 {
    uint8_t unk00[0x128];
    Object_140ddde30** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern uint8_t DAT_146723118;

void FUN_141b97a60(Leaf_140ddde30* leaf, uint8_t* data);

int FUN_140ddde30(Object_140ddde30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140ddde30* leaf = object->unk40()) {
            FUN_141b97a60(leaf, &DAT_146723118);
        } else if (Node_140ddde30* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140ddde30* child = node->children[i];
                result = FUN_140ddde30(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140ddde30

// @f4 0x140dddf00
namespace f4m_140dddf00 {
struct Node_140dddf00;
struct Leaf_140dddf00;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140dddf00 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140dddf00* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140dddf00* AsLeaf();
};

struct Node_140dddf00 {
    uint8_t unk00[0x128];
    Object_140dddf00** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140dca8b0(void* visitor, Leaf_140dddf00* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140dddf00(Object_140dddf00* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140dddf00* leaf = object->AsLeaf()) {
            result = FUN_140dca8b0(visitor, leaf);
        } else if (Node_140dddf00* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140dddf00* child = node->children[i];
                result = FUN_140dddf00(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140dddf00

// @f4 0x140dddfc0
namespace f4m_140dddfc0 {
class NiNode;
class CollisionTraversalState;

class CFilter {
public:
    uint32_t value;
};

class bhkNPCollisionObject {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void* GetBody();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void SetFilterInfo(uint32_t filterInfo);

    CFilter GetCollisionFilterInfo() const;
};

class NiAVObject {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual NiNode* IsNode();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    bhkNPCollisionObject* collisionObject;
};

struct CollisionNodeChildren {
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t extent;
};

class NiNode : public NiAVObject {
public:
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CollisionNodeChildren children;
};

// src: reasoned name from setting collision filter bit 14 on the scene object and its descendants.
uint32_t SetSceneCollisionFilterBit14(NiAVObject* object, CollisionTraversalState* traversal)
{
    uint32_t index = 0;
    uint32_t result = 0;
    if (object) {
        bhkNPCollisionObject* collision = object->collisionObject;
        if (collision) {
            if (collision->GetBody()) {
                CFilter filterInfo = collision->GetCollisionFilterInfo();
                filterInfo.value |= (1u << 14);
                collision->SetFilterInfo(filterInfo.value);
            }
        }

        NiNode* node = object->IsNode();
        if (node) {
            const uint32_t count = node->children.extent;
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = node->children.entries[index];
                    result = SetSceneCollisionFilterBit14(child, traversal);
                    ++index;
                } while (index < count);
            }
        }
    }
    return result;
}
}   // namespace f4m_140dddfc0
