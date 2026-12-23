// src/f4staging/f4blk_1417c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417c90b0
namespace f4m_1417c90b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1417c90b0(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1417c90b0

// @f4 0x1417c90c0
namespace f4m_1417c90c0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // Inserts every entry of other into this map.
    // src: PC_PDB_2019 0x1417c90c0
    void merge(const hkCachedHashMap& other)
    {
        const int hashMod = other.m_hashMod;
        for (int i = 0; i <= hashMod; ++i)
        {
            if (other.m_elem[i].hash != hkUlong(-1))
            {
                insert(other.m_elem[i].key, other.m_elem[i].value);
            }
        }
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::merge(const hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& other);
}   // namespace f4m_1417c90c0

// @f4 0x1417c9130
namespace f4m_1417c9130 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

void* FUN_1417c8ad0(void*, void*, void*);
Object* FUN_1417c90b0(void*, void*, void*);
void FUN_1417c91b0(void*, void*);

void* FUN_1417c9130(void* apArg1, Object2* apArg2, void* apArg3)
{
    __int64 tmp;
    void* result = FUN_1417c8ad0(apArg1, apArg3, apArg3);
    Object* result2 = FUN_1417c90b0(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        FUN_1417c91b0(apArg1, result);
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1417c9130

// @f4 0x1417c91b0
namespace f4m_1417c91b0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkContainerHeapAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417c91b0
    void remove(Iterator it)
    {
        hkUlong i = reinterpret_cast<hkUlong>(it);

        --m_numElems;
        m_elem[i].hash = hkUlong(-1);

        // find lowest free slot
        hkUlong lo = (i + m_hashMod) & m_hashMod;
        while (m_elem[lo].hash != hkUlong(-1))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUlong empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            hkUlong hash = m_elem[i].hash & m_hashMod;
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
            m_elem[empty].hash = m_elem[i].hash;
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].value = m_elem[i].value;
            m_elem[i].hash = hkUlong(-1);
            empty = i;
        }
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace f4m_1417c91b0

// @f4 0x1417c92d0
namespace f4m_1417c92d0 {
struct Table_1417c92d0
{
    char unk00[0xc];
    int count;           
};

void FUN_1417c9300(void* table, int capacity);

void FUN_1417c92d0(Table_1417c92d0* table, int requested)
{
    int needed = requested + requested;
    int capacity = 8;
    while (capacity < needed)
        capacity += capacity;

    if (capacity > table->count + 1)
        return FUN_1417c9300(table, capacity);
}
}   // namespace f4m_1417c92d0

// @f4 0x1417c9300
namespace f4m_1417c9300 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

protected:
    // Rehashes every entry into a fresh table of newcap slots.
    // src: PC_PDB_2019 0x1417c9300
    void resizeTable(int newcap)
    {
        int oldcap = m_hashMod + 1;
        Elem* oldelem = m_elem;
        m_elem = static_cast<Elem*>(Allocator::get(this).blockAlloc(newcap * static_cast<int>(sizeof(Elem))));
        FUN_1416550c0(m_elem, 0xff, newcap * static_cast<int>(sizeof(Elem)));
        m_numElems = 0;
        m_hashMod = newcap - 1;

        for (int i = 0; i < oldcap; ++i)
        {
            if (oldelem[i].hash != hkUlong(-1))
            {
                insert(oldelem[i].key, oldelem[i].value);
            }
        }

        Allocator::get(this).blockFree(oldelem, oldcap * static_cast<int>(sizeof(Elem)));
    }

public:

    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::resizeTable(int newcap);
}   // namespace f4m_1417c9300

// @f4 0x1417c93d0
namespace f4m_1417c93d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Dummy;

struct hkStringMapOperations
{
    uint8_t unknown000[0x8];
};

struct hkCachedHashMapElem
{
    uint8_t unknown000[0x10];
    uint64_t value;
};

struct hkCachedHashMap
{
    hkCachedHashMapElem* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;
};

void FUN_1417c93d0(hkCachedHashMap* object, Dummy* it, uint64_t val)
{
    uint64_t index = (uint64_t)(int)it;
    object->m_elem[index].value = val;
}
}   // namespace f4m_1417c93d0

// @f4 0x1417c93e0
namespace f4m_1417c93e0 {
struct Object_1417c93e0
{
    void* ptr;      
    int32_t a;      
    int32_t b;      
};

void FUN_1417c93e0(Object_1417c93e0* left, Object_1417c93e0* right)
{
    void* leftPtr = left->ptr;
    int64_t leftA = left->a;
    int64_t leftB = left->b;

    left->ptr = right->ptr;
    left->a = right->a;
    left->b = right->b;

    right->ptr = leftPtr;
    right->a = (int32_t)leftA;
    right->b = (int32_t)leftB;
}
}   // namespace f4m_1417c93e0

// @f4 0x1417c9410
namespace f4m_1417c9410 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


extern unsigned char DAT_142dc7970[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* FUN_1417c9410(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc7970;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m10 = apArg2;
    return apArg1;
}
}   // namespace f4m_1417c9410

// @f4 0x1417c9510
namespace f4m_1417c9510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int DAT_145b02960;
extern unsigned char DAT_142dc7970[];
void* FUN_1419357e0(void*, void*, int, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_1417c9510(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc7970;
    apArg1->m10 = 0;
    Object2* result = (Object2*)TlsGetValue(DAT_145b02960);
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_1419357e0(result2, apArg2, apArg3, 0 + 2);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_1417c9510

// @f4 0x1417c95e0
namespace f4m_1417c95e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc7970[];
void* FUN_1418e2fe0(void*, void*, int, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_1417c95e0(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc7970;
    apArg1->m10 = 0;
    Object2* result = (Object2*)TlsGetValue(DAT_145b02960);
    void* result2 = result->m58->vf1(0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_1418e2fe0(result2, apArg2, 2, 0);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_1417c95e0

// @f4 0x1417c96a0
namespace f4m_1417c96a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc7970[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_1417c96a0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc7970;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1417c96a0

// @f4 0x1417c9720
namespace f4m_1417c9720 {
struct Result_1417c9720 {
    uint8_t value;
};

struct Provider_1417c9720 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result_1417c9720* unk20(Result_1417c9720* out);
};

struct Holder_1417c9720 {
    uint64_t unk00;
    uint64_t unk08;
    Provider_1417c9720* provider;
};

Result_1417c9720* FUN_1417c9720(Holder_1417c9720* holder, Result_1417c9720* out) {
    Provider_1417c9720* provider = holder->provider;
    if (provider != 0) {
        provider->unk20(out);
    } else {
        out->value = 0;
    }
    return out;
}
}   // namespace f4m_1417c9720

// @f4 0x1417c9760
namespace f4m_1417c9760 {
class hkBool {
public:
    unsigned char m_value;
};

class hkStreamReader {
public:
    virtual ~hkStreamReader() {}
    virtual void reservedFirst() {}
    virtual void reservedSecond() {}
    virtual void reservedThird() {}
    virtual void reservedFourth() {}
    virtual void reservedFifth() {}
    virtual int skip(int n) { return n; }
    virtual int peek(void* buf, int n) { return n; }
};

namespace hkString {
int strNcmp(const char* a, const char* b, int n);
}

void eatWhiteSpace(hkStreamReader& reader);

class hkIstream {
    char m_base[16];

public:
    hkStreamReader* m_streamReader;
    hkIstream& operator>>(hkBool& b);
};

hkIstream& hkIstream::operator>>(hkBool& b)  // src: PC_PDB_2019 0x1417c9760
{
    eatWhiteSpace(*m_streamReader);
    char buf[6];
    int len = m_streamReader->peek(buf, 6);

    if (len >= 4 && hkString::strNcmp(buf, "true", 4) == 0) {
        char c = buf[4];
        if (len == 4 || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            b.m_value = 1;
            m_streamReader->skip(4);
            return *this;
        }
    }

    if (len >= 5 && hkString::strNcmp(buf, "false", 4) == 0) {
        char c = buf[5];
        if (len == 5 || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            b.m_value = 0;
            m_streamReader->skip(5);
            return *this;
        }
    }

    if (len == 0) m_streamReader->skip(len + 1);
    b.m_value = 0;
    return *this;
}
}   // namespace f4m_1417c9760

// @f4 0x1417c9870
namespace f4m_1417c9870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int);
};


void* FUN_1417c9870(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf5(apArg2, 1);
    return apArg1;
}
}   // namespace f4m_1417c9870

// @f4 0x1417c98a0
namespace f4m_1417c98a0 {
extern uint64_t FUN_1417c9ef0(uint64_t, uint64_t);

int64_t FUN_1417c98a0(int64_t argument1,short *argument2)
{
  short value1;
  char buffer8 [8];

  value1 = (short)FUN_1417c9ef0((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}
}   // namespace f4m_1417c98a0

// @f4 0x1417c98e0
namespace f4m_1417c98e0 {
extern uint64_t FUN_1417c9ef0(uint64_t, uint64_t);

int64_t FUN_1417c98e0(int64_t argument1,short *argument2)
{
  short value1;
  char buffer8 [8];

  value1 = (short)FUN_1417c9ef0((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}
}   // namespace f4m_1417c98e0

// @f4 0x1417c9920
namespace f4m_1417c9920 {
struct Context_1417c9920 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

struct ResultSlot_1417c9920 {
    uint8_t flag;
};

int FUN_1417c9ef0(void* inner, ResultSlot_1417c9920* out);

Context_1417c9920* FUN_1417c9920(Context_1417c9920* context, int* result)
{
    ResultSlot_1417c9920 slot;
    int value = FUN_1417c9ef0(context->inner, &slot);
    if (slot.flag != 0)
        value = -value;
    *result = value;
    return context;
}
}   // namespace f4m_1417c9920

// @f4 0x1417c9960
namespace f4m_1417c9960 {
struct ResultSlot_1417c9920;

struct Context_1417c9960 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

struct ResultSlot_1417c9960 {
    uint8_t flag;
};
int FUN_1417c9ef0(void*,ResultSlot_1417c9920*);

Context_1417c9960* FUN_1417c9960(Context_1417c9960* context, int* result)
{
    ResultSlot_1417c9960 slot;
    int value = FUN_1417c9ef0(context->inner, (ResultSlot_1417c9920*)&slot);
    if (slot.flag != 0)
        value = -value;
    *result = value;
    return context;
}
}   // namespace f4m_1417c9960

// @f4 0x1417c99a0
namespace f4m_1417c99a0 {
struct Holder_1417c99a0 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

float FUN_1417ca070(void* inner);

Holder_1417c99a0* FUN_1417c99a0(Holder_1417c99a0* self, float* out)
{
    *out = FUN_1417ca070(self->inner);
    return self;
}
}   // namespace f4m_1417c99a0

// @f4 0x1417c99e0
namespace f4m_1417c99e0 {
struct DataHolder_1417c99e0 {
    void* unk00;
    void* unk08;
    void* source;
};

float FUN_1417ca070(void* source);

DataHolder_1417c99e0* FUN_1417c99e0(DataHolder_1417c99e0* holder, double* out)
{
    float value = FUN_1417ca070(holder->source);
    *out = (double)value;
    return holder;
}
}   // namespace f4m_1417c99e0

// @f4 0x1417c9a20
namespace f4m_1417c9a20 {
struct ResultHolder_1417c9a20
{
    uint8_t flag;
};

struct SourceObject_1417c9a20
{
    uint64_t unk00;
    uint64_t unk08;
    void* provider;
};

int64_t FUN_1417c9ef0(void* provider, ResultHolder_1417c9a20* result);

SourceObject_1417c9a20* FUN_1417c9a20(SourceObject_1417c9a20* source, int64_t* output)
{
    ResultHolder_1417c9a20 result;
    int64_t value = FUN_1417c9ef0(source->provider, &result);
    if (result.flag != 0)
        value = -value;
    *output = value;
    return source;
}
}   // namespace f4m_1417c9a20

// @f4 0x1417c9a60
namespace f4m_1417c9a60 {
extern uint64_t FUN_1417c9ef0(uint64_t, uint64_t);

int64_t FUN_1417c9a60(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  char buffer8 [8];

  value1 = FUN_1417c9ef0((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}
}   // namespace f4m_1417c9a60

// @f4 0x1417c9ca0
namespace f4m_1417c9ca0 {
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int n);
};

void eatWhiteSpace(hkStreamReader& reader);

class hkIstream : public hkReferencedObject
{
public:
    int getline(char* str, int maxsize, char delim = '\n');

protected:
    hkRefPtr<hkStreamReader> m_streamReader;
};

// Reads up to the delimiter; returns chars read, or -1 if maxsize was reached first.
// src: PC_PDB_2019 0x1417c9ca0
int hkIstream::getline(char* str, int maxsize, char delim)
{
    eatWhiteSpace(*m_streamReader);
    int nbytes = m_streamReader->peek(str, maxsize);
    for (int i = 0; i < nbytes; ++i)
    {
        if (str[i] == delim)
        {
            str[i] = 0;
            m_streamReader->skip(i + 1);
            return i;
        }
    }
    if (nbytes > 0 && nbytes < maxsize)
    {
        // end of file before the delimiter
        m_streamReader->skip(nbytes);
        str[nbytes] = 0;
        return nbytes;
    }
    if (nbytes == 0 && maxsize > 0)
    {
        m_streamReader->skip(1);
    }
    m_streamReader->skip(nbytes);
    if (maxsize)
    {
        str[0] = 0;
    }
    return -1;
}
}   // namespace f4m_1417c9ca0

// @f4 0x1417c9d90
namespace f4m_1417c9d90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_1417c9d90(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_1417c9d90

// @f4 0x1417c9db0
namespace f4m_1417c9db0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkStreamReader : public hkReferencedObject
{
};

class hkIstream : public hkReferencedObject
{
public:
    void setStreamReader(hkStreamReader* newReader);


    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: PC_PDB_2019 0x1417c9db0
void hkIstream::setStreamReader(hkStreamReader* newReader)
{
    m_streamReader = newReader;
}
}   // namespace f4m_1417c9db0

// @f4 0x1417c9e40
namespace f4m_1417c9e40 {
// src: PC_PDB_2019 0x1417c9e40

class hkStreamReader
{
public:
    // The engine's virtual order is fixed ABI: skip is slot 6 (vtable + 0x30) and peek is
    // slot 7 (vtable + 0x38). The stream header is not part of the shared include set.
    virtual ~hkStreamReader();
    virtual void m_vtableSlot01();
    virtual void m_vtableSlot02();
    virtual void m_vtableSlot03();
    virtual bool isOk() const;
    virtual int read(void* buf, int nbytes);
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int nbytes);
};

inline bool isWhiteSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void eatWhiteSpace(hkStreamReader& reader)
{
    char buf[0x40];
    int n;
    while ((n = reader.peek(buf, 0x40)) != 0)
    {
        int numSkipped = 0;
        int i = 0;
        while (i < n)
        {
            if (!isWhiteSpace(buf[i]))
            {
                reader.skip(numSkipped);
                return;
            }
            ++i;
            ++numSkipped;
        }
        reader.skip(n);
    }
}
}   // namespace f4m_1417c9e40

// @f4 0x1417c9ef0
namespace f4m_1417c9ef0 {
class hkBool;
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buffer, int size) = 0;
    virtual int skip(int size);
    virtual int peek(void* buffer, int size);
};

void eatWhiteSpace(hkStreamReader& reader);

// src: PC_PDB_2019 0x1417c9ef0
uint64_t readInteger64(hkStreamReader& reader, bool& negOut)
{
    eatWhiteSpace(reader);
    negOut = false;

    char storage[256]; // Lookahead buffer for the numeric token.
    uint64_t result = 0;
    int index = 0;
    int length = reader.peek(storage, sizeof(storage) - 1);
    if (length != 0) {
        if (storage[0] == '+') {
            index = 1;
        } else if (storage[0] == '-') {
            negOut = true;
            index = 1;
        }

        unsigned base;
        if (index + 3 < length && storage[index] == '0' &&
            (storage[index + 1] == 'X' || storage[index + 1] == 'x') &&
            ((storage[index + 2] >= '0' && storage[index + 2] <= '9') ||
             (storage[index + 2] >= 'A' && storage[index + 2] <= 'F') ||
             (storage[index + 2] >= 'a' && storage[index + 2] <= 'f'))) {
            base = 16;
            index += 2;
        } else if (index + 2 < length && storage[index] == '0' &&
                   storage[index + 1] >= '0' && storage[index + 1] <= '9') {
            base = 8;
            ++index;
        } else {
            base = 10;
        }

        for (; index < length; ++index) {
            char c = storage[index];
            unsigned digit = -1;
            if (c >= '0' && c <= '9')
                digit = c - '0';
            else if (c > 'A' && c <= 'F')
                digit = c - 'A' + 10;
            else if (c > 'a' && c <= 'f')
                digit = c - 'a' + 10;
            if (digit >= base)
                break;
            result = result * base + digit;
        }
        reader.skip(index);
        return result;
    }
    reader.skip(1);
    return 0;
}
}   // namespace f4m_1417c9ef0
