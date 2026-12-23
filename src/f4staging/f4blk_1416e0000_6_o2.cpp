// src/f4staging/f4blk_1416e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1416e6080
namespace f4m_1416e6080 {
struct HashEntry {
    uint16_t key;
    uint8_t pad02[6];
    void* value;
};

struct HashTable {
    void* FUN_1416e6080(uint16_t key, void* defaultValue) const;

    HashEntry* entries;
    uint32_t unk08;
    int32_t mask;
};

// Returns the value stored for key, or defaultValue.
void* HashTable::FUN_1416e6080(uint16_t key, void* defaultValue) const {
    if (mask > 0) {
        uint32_t index = ((key >> 4) * 0x9e3779b1) & mask;
        uint16_t current = entries[index].key;
        while (current != 0xffff) {
            if (current == key) {
                return entries[index].value;
            }
            index = (index + 1) & mask;
            current = entries[index].key;
        }
    }
    return defaultValue;
}
}   // namespace f4m_1416e6080

// @f4 0x1416e6110
namespace f4m_1416e6110 {
uint64_t FUN_1416e5da0(uint64_t, uint32_t);

uint64_t FUN_1416e6110(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_1416e5da0(arg1, static_cast<uint32_t>(static_cast<uint16_t>(arg3)));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)) <= static_cast<int32_t>(value2));
    return arg2;
}
}   // namespace f4m_1416e6110

// @f4 0x1416e6150
namespace f4m_1416e6150 {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[0xe];
};

struct Result
{
    Entry* entries;
    uint32_t unknown008;
    uint32_t unknown00c;
};

void FUN_1416e6150(Result* result, Entry* entries, uint32_t byteCount)
{
    int32_t count = byteCount >> 4;
    result->entries = entries;
    result->unknown008 = 0x80000000;
    uint64_t remaining = count;
    result->unknown00c = count - 1;
    if (count > 0)
    {
        uint64_t index = 0;
        do
        {
            result->entries[index].unknown000 = 0xffff;
            ++index;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_1416e6150

// @f4 0x1416e61a0
namespace f4m_1416e61a0 {
// Reference: FNV hkarrayutil.cpp open-addressed map insertion; target ushort keys and 64-bit values.
struct Allocator;
struct Entry {unsigned short key,field2;unsigned int field4;unsigned __int64 value;};
struct Map {Entry* entries;int countFlags,mask;void FUN_1416e6550(int*,Allocator&,int);int FUN_1416e61a0(Allocator&,unsigned short,unsigned __int64);};
int Map::FUN_1416e61a0(Allocator& allocator,unsigned short key,unsigned __int64 value){int count=countFlags&0x7fffffff;if(count+count>mask){int result;FUN_1416e6550(&result,allocator,mask+mask+2);}unsigned int i;int newKey=1;for(i=((unsigned int)(key>>4)*0x9e3779b1)&mask;entries[i].key!=0xffff;i=(i+1)&mask){if(entries[i].key==key){newKey=0;break;}}countFlags+=newKey;entries[i].key=key;entries[i].value=value;return newKey;}
}   // namespace f4m_1416e61a0

// @f4 0x1416e6270
namespace f4m_1416e6270 {
// src: Havok (hkBool: a bool stored in a char)
class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hkMapOperations<K>: keys of all ones are empty slots)
template <typename KEY>
struct hkMapOperations
{
    static unsigned hash(KEY key, unsigned mod) { return (unsigned(key) >> 4) * 2654435761U & mod; }
    static void invalidate(KEY& key) { key = KEY(-1); }
    static int isValid(KEY key) { return key != KEY(-1); }
    static int equal(KEY key0, KEY key1) { return key0 == key1; }
};

// src: Havok (hkMapBase<KEY, VAL, OPS>, open-addressing hash map)
template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool isOk() const;

    Pair* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

template <typename KEY, typename VAL, typename OPS>
// Walks the table: counts the used slots and checks every key can be found again from its hash slot.
hkBool hkMapBase<KEY, VAL, OPS>::isOk() const
{
    int count = 0;
    int i;
    for (i = 0; i <= m_hashMod; ++i)
        count += OPS::isValid(m_elem[i].key);

    for (i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
        {
            unsigned j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                j = (j + 1) & m_hashMod;
        }
    }
    return true;
}

// src: PC_PDB_2019 (hknpBodyManager::PropertyBuffer)
class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

// src: PC_PDB_2019 0x1416e6270
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::isOk() const;
}   // namespace f4m_1416e6270

// @f4 0x1416e6360
namespace f4m_1416e6360 {
// The container this function works on: an open-addressed table whose buckets are 16 bytes
// (a 16-bit key at +0, where 0xffff marks an empty bucket, and a payload at +8), with an
// entry count at +8 and the bucket mask at +0xC. Both helpers reach for those fields, and
// this function compares the lookup's result against the mask. Modelling: nothing in the
// executable names this type, the pack carries no class, and only the fields used here are
// declared.
struct KeyTable
{
    void* entries;
    int count;
    int mask;
};

// Finds the bucket holding a key. The helper widens its answer to 64 bits on the path where
// the key is absent, which is why the bucket is carried around at that width here, and it
// answers with one past the last bucket index when there is no such key.
unsigned long long FUN_1416e5da0(KeyTable* table, unsigned short key);

// Takes the entry in the given bucket out of the table, closing the gap behind it. The
// caller hands the bucket over at the full width of the lookup's answer; inside, only the
// low 32 bits are used as an index.
void FUN_1416e63c0(KeyTable* table, unsigned long long bucket);

// Removes a key from the table and reports through the caller's word whether the key was
// missing: 0 once the entry has been taken out, 1 when there was nothing to remove. The
// caller's word is also what comes back.
//
// src: FUN_1416e6360 - nothing in the executable names it: no symbol at this address, no
// string or fourcc loaded here, no vtable pointing at it, and its only caller is unnamed too.
unsigned int* FUN_1416e6360(KeyTable* table, unsigned int* report, unsigned short key)
{
    unsigned long long bucket = FUN_1416e5da0(table, key);
    if ((int)bucket <= table->mask)
    {
        FUN_1416e63c0(table, bucket);
        *report = 0;
        return report;
    }

    *report = 1;
    return report;
}
}   // namespace f4m_1416e6360

// @f4 0x1416e63c0
namespace f4m_1416e63c0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1416e63c0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::remove(Dummy* it);
}   // namespace f4m_1416e63c0

// @f4 0x1416e64b0
namespace f4m_1416e64b0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1416e64b0(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 4);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1416e64b0

// @f4 0x1416e6520
namespace f4m_1416e6520 {
void* FUN_1416e6550(void* a1, int* out, void* a2, int cap);

void* FUN_1416e6520(void* a1, void* a2, int a3)
{
    int n = a3 * 2;
    int cap = 8;
    while (cap < n)
        cap *= 2;
    int out;
    return FUN_1416e6550(a1, &out, a2, cap);
}
}   // namespace f4m_1416e6520

// @f4 0x1416e6550
namespace f4m_1416e6550 {
// src: PC_PDB_2019 0x1416e6550 hkMapBase<u16,PropertyBuffer*,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
struct hkPair { uint16_t key; uint64_t value; };
struct hkMapU16 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void FUN_1416e61a0(hkMapU16* self, hkAllocObj* alloc, uint16_t key, uint64_t value);
hkResult* FUN_1416e6550(hkMapU16* self, hkResult* ret, hkAllocObj* alloc, int newcap)
{
  int flags = self->m_numElems;
  int hashMod = self->m_hashMod;
  hkPair* oldElem = self->m_elem;
  int cap = newcap > 8 ? newcap : 8;
  int numElems = flags & 0x80000000;
  int oldcap = hashMod + 1;
  hkPair* e = (hkPair*)alloc->vt->bufAlloc(alloc, cap * 16);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int i = 0; i < cap; i++) self->m_elem[i].key = 0xffff;
  self->m_numElems = 0;
  self->m_hashMod = cap - 1;
  for (int i = 0; i < oldcap; i++) {
    if (oldElem[i].key != 0xffff) FUN_1416e61a0(self, alloc, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) alloc->vt->bufFree(alloc, oldElem, oldcap * 16);
  ret->res = 0;
  return ret;
}
}   // namespace f4m_1416e6550

// @f4 0x1416e66b0
namespace f4m_1416e66b0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1416e66b0(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1416e66b0

// @f4 0x1416e6710
namespace f4m_1416e6710 {
struct Elem_1416e6710 {
    void* ptr;
};

struct hkArray_1416e6710 {
    Elem_1416e6710* data;        // 0x00
    int32_t size;                // 0x08
    uint32_t capacityAndFlags;   // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7140(uint32_t* result, void* info, hkArray_1416e6710* self, int newCapacity, int elemSize);
void FUN_1414b0180(Elem_1416e6710* self, const Elem_1416e6710* other) throw();
void FUN_1414b01c0(Elem_1416e6710* self) throw();

void FUN_1416e6710(hkArray_1416e6710* self, int newSize, const Elem_1416e6710* fill)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int newCapacity = newSize < grown ? grown : newSize;
        uint32_t result;
        FUN_1414d7140(&result, &DAT_14382a4d0, self, newCapacity, 8);
    }
    int last = self->size - newSize - 1;
    Elem_1416e6710* tail = self->data + newSize;
    for (int i = last; i >= 0; --i)
        FUN_1414b01c0(&tail[i]);
    int oldSize = self->size;
    int count = newSize - oldSize;
    Elem_1416e6710* e = self->data + oldSize;
    if (count > 0) {
        uint64_t n = (uint32_t)count;
        do {
            if (e)
                FUN_1414b0180(e, fill);
            ++e;
            --n;
        } while (n != 0);
    }
    self->size = newSize;
}
}   // namespace f4m_1416e6710

// @f4 0x1416e67e0
namespace f4m_1416e67e0 {
class hkMemoryAllocator;
struct hknpBodyManager { struct PropertyBuffer; };

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int tryInsert(hkMemoryAllocator& alloc, K key, V val, hkResult& res);
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K> struct hkMapOperations {};

// src: PC_PDB_2019 0x1416e67e0
template <>
unsigned int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::tryInsert(hkMemoryAllocator& alloc, unsigned short key, hknpBodyManager::PropertyBuffer* val, hkResult& res)
{
    if ((int)((m_numElems & 0x7fffffff) * 2) > (int)m_hashMod)
    {
        res = resizeTable(alloc, m_hashMod * 2 + 2);
        if (res.m_enum != 0)
            return 0;
    }
    else
        res.m_enum = 0;
    return insert(alloc, key, val);
}
}   // namespace f4m_1416e67e0

// @f4 0x1416e6880
namespace f4m_1416e6880 {
class NiAVObject;
class BShkNonTransformController {
public:
    class ConstructionInfo {
    public:
        const hkStringPtr& rName;
        NiAVObject* pRoot;
        unsigned int uiSource;
        char cTypeA[32];
        char cParamA[32];
        char cTargetA[64];
        void ParseName();
    protected:
        static bool SetString(char* dest, const char* src, unsigned int len, unsigned int size);
    };
};

// src: PC_PDB_2019 0x1416e6880
void BShkNonTransformController::ConstructionInfo::ParseName()
{
    const hkStringPtr& input = rName;
    char* targetText = cTargetA;
    char* parameterText = cParamA;
    char* typeText = cTypeA;
    cTargetA[0] = 0;
    cParamA[0] = 0;
    cTypeA[0] = 0;
    const char* text = input;
    const char* first = 0;
    const char* second = 0;
    const char* cursor = text;
    for (;;) {
        char ch = *cursor;
        if (!ch) return;
        if (ch == ':') { first = cursor; break; }
        ++cursor;
    }
    const char* targetStart = first + 1;
    cursor = first + 1;
    for (; *cursor; ++cursor) {
        if (*cursor == ':') { second = cursor; break; }
    }
    if (first && SetString(typeText, text, (unsigned int)(first - text), 32))
    {
        if (second)
        {
            SetString(targetText, targetStart, (unsigned int)(second - targetStart), 64);
            SetString(parameterText, second + 1, 31, 32);
        }
        else
        {
            SetString(targetText, targetStart, 63, 64);
        }
    }
}
}   // namespace f4m_1416e6880

// @f4 0x1416e6990
namespace f4m_1416e6990 {
bool FUN_141b13cf0(const char* text, size_t* start, size_t* end);

// Copies a string into a local buffer, trims it and copies the trimmed text out when it fits.
bool FUN_1416e6990(char* dest, const char* source, uint32_t sourceLength, uint32_t destSize)
{
    dest[0] = 0;

    bool result = sourceLength < 0x7f;
    if (result)
    {
        char buffer[0x80];
        size_t copyLength = sourceLength;
        strncpy_s(buffer, copyLength + 1, source, copyLength);
        buffer[copyLength] = 0;

        size_t start;
        size_t end;
        result = FUN_141b13cf0(buffer, &start, &end);
        if (result)
        {
            size_t length = end - start + 1;
            result = length < destSize - 1;
            if (result)
            {
                strncpy_s(dest, length + 1, buffer + start, length);
                dest[length] = 0;
            }
        }
    }
    return result;
}
}   // namespace f4m_1416e6990

// @f4 0x1416e6a60
namespace f4m_1416e6a60 {
struct ConstructionInfo
{
    void* m0;
    void* m8;
    int m10;
    char name[128];
};

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual Object2* vf1();
};

struct Object2
{
    virtual void* vf0(uint32_t);
    virtual bool vf1(ConstructionInfo*);
};

void* FUN_140667840() throw();
void FUN_1416e6880(ConstructionInfo*) throw();
Object* FUN_1416e6e30(void*, void*) throw();
void* FUN_141b41d40(BSFixedString*, const char*) throw();
void FUN_141b41e60(BSFixedString*) throw();

Object2* FUN_1416e6a60(void* apArg1, int apArg2, void* apArg3)
{
    ConstructionInfo tmp;
    tmp.m0 = apArg1;
    FUN_1416e6880(&tmp);
    tmp.m10 = apArg2;
    tmp.m8 = apArg3;
    BSFixedString tmp3;
    void* result2 = FUN_141b41d40(&tmp3, tmp.name);
    Object2* value6 = 0;
    void* result3 = FUN_140667840();
    Object* result4 = FUN_1416e6e30(result3, result2);
    if (result4 != 0)
    {
        value6 = result4->vf1();
    }
    FUN_141b41e60(&tmp3);
    if (value6 != 0)
    {
        if (!value6->vf1(&tmp))
        {
            value6->vf0(1);
            value6 = 0;
        }
    }
    return value6;
}
}   // namespace f4m_1416e6a60

// @f4 0x1416e6b30
namespace f4m_1416e6b30 {
struct Context_1416e6b30
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    char name[4];
};

struct BSFixedString_1416e6b30
{
    const char* data;
};

struct Handler_1416e6b30
{
    virtual void release(int flags) = 0;
    virtual bool accepts(Context_1416e6b30* context) = 0;
};

struct Resolver_1416e6b30
{
    virtual void unk00() = 0;
    virtual Handler_1416e6b30* resolve() = 0;
};

BSFixedString_1416e6b30* FUN_141b41d40(BSFixedString_1416e6b30* string, const char* text);
void FUN_141b41e60(BSFixedString_1416e6b30* string);
void* FUN_140667840();
Resolver_1416e6b30* FUN_1416e6e30(void* manager, BSFixedString_1416e6b30* name);

Handler_1416e6b30* FUN_1416e6b30(Context_1416e6b30* context)
{
    BSFixedString_1416e6b30 name;
    BSFixedString_1416e6b30* namePtr = FUN_141b41d40(&name, context->name);
    Handler_1416e6b30* handler = 0;
    Resolver_1416e6b30* resolver = FUN_1416e6e30(FUN_140667840(), namePtr);
    if (resolver != 0)
        handler = resolver->resolve();
    FUN_141b41e60(&name);
    if (handler != 0)
    {
        if (!handler->accepts(context))
        {
            void** vtable = *(void***)handler;
            ((void(*)(Handler_1416e6b30*, int))vtable[0])(handler, 1);
            handler = 0;
        }
    }
    return handler;
}
}   // namespace f4m_1416e6b30

// @f4 0x1416e6bd0
namespace f4m_1416e6bd0 {
class BSFixedString;
class BSUtilities;
class BShkNonTransformController;
class NiAVObject;
class BSUtilities {
public:
    static NiAVObject * GetObjectByName(NiAVObject *, BSFixedString const &, bool, bool);
};
class BShkNonTransformController {
public:
    virtual bool FindTarget(char const * apName, NiAVObject * apRoot);
};

uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);

inline uint32_t decref_16(uint8_t * v1, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v3);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
    }
    return count;
}

// src: PC_PDB_2019 0x1416e6bd0
bool BShkNonTransformController::FindTarget(char const * apName, NiAVObject * apRoot)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)apName;
    uint8_t * a2 = (uint8_t *)apRoot;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t home_10;

    if ((a1 != (char *)0x0) && (*a1 != '\0')) {
        v2 = (uint8_t *)FUN_141b41d40((uint8_t *)(&home_10),a1);
        v3 = ((uint8_t *)(BSUtilities::GetObjectByName((NiAVObject *)(a2), *(BSFixedString const *)(v2), true, true)));
        v1 = *(uint8_t **)(self + 0x10);
        if (v1 != v3) {
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 8));
            }
            *(uint8_t **)(self + 0x10) = v3;
            if (v1 != (uint8_t *)0x0) {
                v3 = v1 + 8;
                decref_16(v1, v3);
            }
        }
        FUN_141b41e60((uint8_t *)(&home_10));
    }
    return *(int64_t *)(self + 0x10) != 0;
}
}   // namespace f4m_1416e6bd0

// @f4 0x1416e6c50
namespace f4m_1416e6c50 {
struct Resource;
struct ResourceKey;

struct ResourceEntry
{
    const ResourceKey* key;
    Resource* resource;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ResourceEntry* chainEnd;

    bool FUN_1416e6c50(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, Resource*& result);
};

bool ResourceTable::FUN_1416e6c50(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, Resource*& result)
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t bucket = size_t(capacity - 1) & size_t(hash);
        ResourceEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }

    bool present = found != 0;
    if (present)
        result = found->resource;
    return present;
}
}   // namespace f4m_1416e6c50

// @f4 0x1416e6ce0
namespace f4m_1416e6ce0 {
class BSFixedString;
class FactoryManager_1416e6ce0;

class FactoryCreator_1416e6ce0
{
public:
    virtual ~FactoryCreator_1416e6ce0();
    virtual void* Create();
};

FactoryManager_1416e6ce0* FUN_140667840();
FactoryCreator_1416e6ce0* FUN_1416e6e30(FactoryManager_1416e6ce0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1416e6ce0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1416e6ce0* creator = FUN_1416e6e30(FUN_140667840(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1416e6ce0

// @f4 0x1416e6d30
namespace f4m_1416e6d30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1416e6d30(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1416e6d30(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416e6d30

// @f4 0x1416e6d90
namespace f4m_1416e6d90 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416e6d90 { uint64_t key; void* value; Entry_1416e6d90* next; };

struct Table_1416e6d90 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416e6d90* sentinel;
    uint8_t pad18[0x300];
    Entry_1416e6d90* entries;

    __forceinline Entry_1416e6d90* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1416e6d90* result = 0;
        if (entries) {
            Entry_1416e6d90* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1416e6d90(Table_1416e6d90* table, const uint64_t& key, void*& value)
{
    Entry_1416e6d90* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1416e6d90

// @f4 0x1416e6e30
namespace f4m_1416e6e30 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416e6e30 { uint64_t key; void* value; Entry_1416e6e30* next; };

struct Table_1416e6e30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416e6e30* sentinel;
    uint8_t pad18[0x300];
    Entry_1416e6e30* entries;

    __forceinline Entry_1416e6e30* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1416e6e30* result = 0;
        if (entries) {
            Entry_1416e6e30* e = &entries[hash & (capacity - 1)];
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

struct Owner_1416e6e30 {
    uint8_t pad0[0x8];
    Table_1416e6e30 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1416e6e30(Owner_1416e6e30* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1416e6e30* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1416e6e30

// @f4 0x1416e6ee0
namespace f4m_1416e6ee0 {
struct FloatValueTable {
    uint8_t pad00[0x62];
    int16_t count;
    int16_t valuesOffset;
};

struct FloatValueContext {
    const FloatValueTable* table;
};

struct FloatController {
    uint8_t pad00[0x8];
    uint32_t valueIndex;
};

float FUN_1416e6ee0(const FloatController* controller, const FloatValueContext* context) {
    const FloatValueTable* table = context->table;
    if (controller->valueIndex < static_cast<uint32_t>(table->count)) {
        const float* values = reinterpret_cast<const float*>(
            reinterpret_cast<const char*>(table) + table->valuesOffset);
        return values[controller->valueIndex];
    }
    return 0.0f;
}
}   // namespace f4m_1416e6ee0

// @f4 0x1416e6f10
namespace f4m_1416e6f10 {
// src: reasoned; a 16-byte element
struct Element_1416e6f10 {
    void* unk[2];
};

struct Array_1416e6f10 {
    Element_1416e6f10* elements;  // 00
};

// src: reasoned; address of element i + 1 (the first element is a header). Name unknown.
Element_1416e6f10* FUN_1416e6f10(const Array_1416e6f10* array, int i)
{
    return array->elements + i + 1;
}
}   // namespace f4m_1416e6f10

// @f4 0x1416e6f20
namespace f4m_1416e6f20 {
// src: reasoned; a 16-byte directory entry whose +4 field is a byte offset from the block start
struct Entry_1416e6f20 {
    int unk00;       // 00
    short offset;    // 04
    short unk06;     // 06
    void* unk08;     // 08
};

// src: reasoned layout: a 16-byte header, then the entries
struct Block_1416e6f20 {
    void* unk00;                   // 00
    void* unk08;                   // 08
    Entry_1416e6f20 entries[1];    // 10
};

struct Handle_1416e6f20 {
    Block_1416e6f20* block;  // 00
};

// src: reasoned; the address entry i points at inside the block. Name unknown.
char* FUN_1416e6f20(const Handle_1416e6f20* handle, int i)
{
    Block_1416e6f20* block = handle->block;
    return (char*)block + block->entries[i].offset;
}
}   // namespace f4m_1416e6f20

// @f4 0x1416e6f40
namespace f4m_1416e6f40 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1416e6f40(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1416e6f40

// @f4 0x1416e6f70
namespace f4m_1416e6f70 {
class hkReferencedObject {
public:
    hkReferencedObject() throw() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
    virtual ~hkReferencedObject();

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hkSignal {
    hkSignal() throw() : slots(0) {}
    void* slots;
};

struct hkFreeListArray {
    hkFreeListArray() throw() : elements(0), numElements(0), firstFree(0x80000000), lastFree(-1) {}
    void* elements;
    int numElements;
    uint32_t firstFree;
    int lastFree;
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    hknpMotionPropertiesLibrary(int initialCapacity) throw();
    virtual ~hknpMotionPropertiesLibrary();

    hkSignal m_entryAddedSignal;
    hkSignal m_entryModifiedSignal;
    hkSignal m_entryRemovedSignal;
    hkFreeListArray m_entries;
};

// src: PC_PDB_2019 0x1416e6f70
hknpMotionPropertiesLibrary::hknpMotionPropertiesLibrary(int initialCapacity) throw()
{
}
}   // namespace f4m_1416e6f70

// @f4 0x1416e6fb0
namespace f4m_1416e6fb0 {
// src: RTTI (??_7hknpMotionPropertiesLibrary@@6B@ at 0x142dc1398) — default
// constructor of the motion-properties library.

extern "C" char DAT_142dc1398[];  // ??_7hknpMotionPropertiesLibrary@@6B@

struct hknpMotionPropertiesLibrary
{
    void* m_pVtable;         // 0x00
    uint8_t m_auGap08[0x08]; // 0x08
    void* m_p10;             // 0x10
    void* m_p18;             // 0x18
    void* m_p20;             // 0x20

    hknpMotionPropertiesLibrary();
};

hknpMotionPropertiesLibrary::hknpMotionPropertiesLibrary()
{
    m_pVtable = DAT_142dc1398;
    m_p10 = 0;
    m_p18 = 0;
    m_p20 = 0;
}
}   // namespace f4m_1416e6fb0

// @f4 0x1416e6fe0
namespace f4m_1416e6fe0 {
extern const __m128 DAT_142db9ea0;
extern const __m128 DAT_142db9eb0;

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld {
public:
    const hkVector4f& getGravity() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    const hkSimdFloat32& getCollisionTolerance() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_collisionTolerance;
    }

private:
    unsigned char m_worldState[0x3c0];
    hkSimdFloat32 m_collisionTolerance;
    unsigned char m_simulationState[0x1e0];
    hkVector4f m_gravity;
    unsigned char m_worldExtensions[0xd0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : hkHandle<hkUint16, 65535, hknpMotionPropertiesIdBaseDiscriminant> {
    enum Preset { PRESET_DYNAMIC = 1, PRESET_COUNT = 5 };
};

class __declspec(align(16)) hknpMotionProperties {
public:
    hknpMotionProperties() : m_flags(0) {}
    void setPreset(hknpMotionPropertiesId::Preset preset, hkReal gravity, hkReal collisionTolerance);

    hkUint32 m_flags;
    unsigned char m_parameters[0x3c];
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    void initialize(const hknpWorld* world);
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& entry);

private:
    unsigned char m_entrySignals[0x18];
    hkArray<hknpMotionProperties> m_entries;
};

// src: PC_PDB_2019 0x1416e6fe0
void hknpMotionPropertiesLibrary::initialize(const hknpWorld* world)
{
    m_entries.clear();
    const hkSimdFloat32 square = world->getGravity().lengthSquared<3>();
    // Refine the reciprocal square root and scale it back to the length.
    const hkSimdFloat32 estimate = hkSimdFloat32::convert(_mm_rsqrt_ps(square.m_real));
    const hkSimdFloat32 three = hkSimdFloat32::convert(DAT_142db9ea0);
    const hkSimdFloat32 half = hkSimdFloat32::convert(DAT_142db9eb0);
    const hkVector4fComparison nonpositive = square.lessEqualZero();
    const hkSimdFloat32 correction = three - (estimate * square) * estimate;
    hkSimdFloat32 magnitude = correction * (estimate * half) * square;
    magnitude.zeroIfTrue(nonpositive);
    const hkReal gravity = magnitude.getReal();
    const hkReal tolerance = world->getCollisionTolerance().getReal();
    for (int index = 0; index < hknpMotionPropertiesId::PRESET_COUNT; ++index) {
        hknpMotionProperties properties;
        properties.setPreset(hknpMotionPropertiesId::PRESET_DYNAMIC, 9.81f, 1.0f);
        properties.setPreset(static_cast<hknpMotionPropertiesId::Preset>(index), gravity, tolerance);
        properties.m_flags = 1;
        addEntry(properties);
    }
}
}   // namespace f4m_1416e6fe0
