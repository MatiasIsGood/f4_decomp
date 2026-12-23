// src/f4staging/f4blk_1417e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417ec080
namespace f4m_1417ec080 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map operations go through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

// What a failed insert reports.
class HkResult
{
public:
    int Value;          // 0x00
};

extern MapGlobal DAT_14382a4d0;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    unsigned int FUN_1417ec0b0(MapGlobal& global, MapKey key, int value, HkResult& result);
};

// A map of one key type.
class Map : public MapBase
{
public:
    unsigned int FUN_1417ec080(MapKey key, int value, HkResult& result);
};

// src: PC_PDB_2019 0x1417ec080
unsigned int Map::FUN_1417ec080(MapKey key, int value, HkResult& result)
{
    return FUN_1417ec0b0(DAT_14382a4d0, key, value, result);
}
}   // namespace f4m_1417ec080

// @f4 0x1417ec0b0
namespace f4m_1417ec0b0 {
struct Container_1417ec0b0
{
    uint64_t unk00;        
    uint32_t countAndFlag; 
    uint32_t capacity;     
};

struct GrowContext_1417ec0b0
{
    uint64_t unk00;
};

struct GrowResult_1417ec0b0
{
    uint32_t status;       
};

struct ValuePair_1417ec0b0
{
    uint64_t unk00;
    uint64_t unk08;
};

GrowResult_1417ec0b0* FUN_1417eb0d0(Container_1417ec0b0* container, GrowContext_1417ec0b0* context, void* key, uint32_t newCapacity);
uint32_t FUN_1417eac70(Container_1417ec0b0* container, void* key, ValuePair_1417ec0b0 value, uint32_t arg4);

uint32_t FUN_1417ec0b0(Container_1417ec0b0* container, void* key, const ValuePair_1417ec0b0* value, uint32_t arg4, uint32_t* out)
{
    int32_t doubled = static_cast<int32_t>(container->countAndFlag & 0x7fffffff) * 2;
    int32_t capacity = static_cast<int32_t>(container->capacity);

    if (doubled > capacity)
    {
        GrowContext_1417ec0b0 context;
        uint32_t status = FUN_1417eb0d0(container, &context, key, capacity * 2 + 2)->status;
        *out = status;
        if (status != 0)
            return 0;
    }
    else
        *out = 0;

    return FUN_1417eac70(container, key, *value, arg4);
}
}   // namespace f4m_1417ec0b0

// @f4 0x1417ec7d0
namespace f4m_1417ec7d0 {
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59b0(uint64_t, uint64_t);
extern void FUN_1417c59e0(uint64_t, uint64_t);
extern void FUN_1417ecc80(uint64_t, uint64_t);

void FUN_1417ec7d0(int64_t argument1)
{
  int64_t value1;
  int value2;
  int64_t value3;

  FUN_1417c59e0((uint64_t)(argument1), (uint64_t)(0xcab00d1e));
  FUN_1417c59e0((uint64_t)(argument1), (uint64_t)(0xd011face));
  FUN_1417c5950((uint64_t)(argument1), (uint8_t)(2));
  FUN_1417c5950((uint64_t)(argument1), (uint8_t)(10));
  FUN_1417ecc80((uint64_t)(argument1), (uint64_t)("hk_2014.1.0-r1"));
  FUN_1417c59b0((uint64_t)(argument1), (uint64_t)(0x15));
  FUN_1417c59b0((uint64_t)(argument1), (uint64_t)(*(uint16_t *)(*(int64_t *)(argument1 + 0xb8) + 0x10)));
  value1 = *(int64_t *)(argument1 + 0xb8);
  value2 = 0;
  if (0 < *(int *)(value1 + 0x10)) {
    value3 = 0;
    do {
      FUN_1417c59b0((uint64_t)(argument1), (uint64_t)(*(uint16_t *)(*(int64_t *)(value1 + 8) + value3)));
      value1 = *(int64_t *)(argument1 + 0xb8);
      value2 = value2 + 1;
      value3 = value3 + 2;
    } while (value2 < *(int *)(value1 + 0x10));
  }
  return;
}
}   // namespace f4m_1417ec7d0

// @f4 0x1417ec890
namespace f4m_1417ec890 {
void FUN_1417c5950(void* writer, uint8_t byte);

void FUN_1417ec890(void* writer, int64_t value)
{
    uint64_t encoded;
    if (value == INT64_MIN) {
        FUN_1417c5950(writer, 0x81);
        encoded = 0x200000000000000ULL;
    } else if (value < 0) {
        encoded = (uint64_t)(-value);
        encoded = (encoded << 1) | 1;
    } else {
        encoded = (uint64_t)value << 1;
    }

    uint8_t byte = (uint8_t)encoded;
    encoded >>= 7;
    byte &= 0x7f;
    while (encoded != 0) {
        byte |= 0x80;
        FUN_1417c5950(writer, byte);
        byte = (uint8_t)encoded;
        encoded >>= 7;
        byte &= 0x7f;
    }
    FUN_1417c5950(writer, byte);
}
}   // namespace f4m_1417ec890

// @f4 0x1417ec920
namespace f4m_1417ec920 {
// src: PC_PDB_2019 0x1417ec920

class hkDataClassImpl;
class hkDataObjectImpl;

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkOArchive {
public:
    void* m_vftable;                    // 00
    hkUint32 m_memSizeAndExternalCount; // 08
    int m_count;                        // 0c
    hkStreamWriter* m_writer;           // 10
    unsigned char m_byteSwap;           // 18
    unsigned char m_unused[7];          // 19
};

struct hkStringMapOperations {};

class hkCachedHashMap {
public:
    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;                // 00
    int m_numElems;              // 08
    int m_hashMod;               // 0c
    hkStringMapOperations m_ops; // 10
};

template <typename V>
struct hkStringMap {
    hkCachedHashMap m_map;
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }

protected:
    union {
        hkUint32 m_memSizeAndExternalCount;
        struct {
            hkUint16 m_externalCount;
            hkUint16 m_memSize;
        };
    };
    int m_count;
};

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl() {}
    virtual const void* getWorld();
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass();
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    inline hkDataObject_Handle getHandle() const {
        hkDataObject_Handle nullHandle;
        nullHandle.p0 = 0;
        nullHandle.p1 = 0;
        return m_impl != 0 ? m_impl->getHandle() : nullHandle;
    }
};

namespace {
class Writer {
public:
    struct HandleOps {};

    struct ObjectDetails {
        hkDataObject_Handle handle; // 00
        int bitfieldStartIndex;     // 10
        int objectRememberTag;      // 14
    };

    class ListenerCache {
    public:
        void* m_listener;                                                  // 00
        hkMap<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;      // 08
        hkArray<hkDataObject*, hkContainerTempAllocator> m_cachedObjects;  // 18
    };

    hkOArchive m_oa;                                                     // 00
    hkStringMap<int> m_writtenStrings;                                   // 20
    hkStringMap<int> m_doneClasses;                                      // 38
    int m_currentRememberTag;                                            // 50
    hkMap<hkDataObject_Handle, int, HandleOps> m_detailIndexFromObject;  // 58
    hkArray<unsigned char, hkContainerTempAllocator> m_bitfieldBuf;      // 68
    hkArray<ObjectDetails, hkContainerTempAllocator> m_details;          // 78
    ListenerCache m_listenerCache;                                       // 88
    void* m_log;                                                         // b0
    const void* m_options;                                               // b8

    void writeObjectReal(const hkDataObject& obj);
};
}

void FUN_1417c5950(hkOArchive* archive, hkUchar value);
int FUN_1417c8e30(hkCachedHashMap* map, const char* key, __int64 defaultValue);
void FUN_1417e9be0(Writer* writer, const hkDataObject* obj, const Writer::ObjectDetails* details);
int FUN_1417eaac0(hkMap<hkDataObject_Handle, int, Writer::HandleOps>* map, hkDataObject_Handle key, int defaultValue);
void FUN_1417ec890(Writer* writer, __int64 value);

// src: PC_PDB_2019 0x1417ec920
void Writer::writeObjectReal(const hkDataObject& obj) {
    hkDataObject resolvedObj;
    int index;
    if (m_listenerCache.m_listener != 0 && obj.m_impl != 0 &&
        (index = FUN_1417eaac0(&m_listenerCache.m_indexFromHandle, obj.getHandle(), -1)) != -1) {
        resolvedObj.m_impl = m_listenerCache.m_cachedObjects[index]->m_impl;
    } else {
        resolvedObj.m_impl = obj.m_impl;
    }

    if (resolvedObj.m_impl != 0) {
        resolvedObj.m_impl->addExternalReference();
    }

    int classIndex = 0;

    const ObjectDetails* details = &m_details[FUN_1417eaac0(&m_detailIndexFromObject, resolvedObj.getHandle(), -1)];

    FUN_1417c5950(&m_oa, 8);

    const hkDataClassImpl* dataClass = resolvedObj.m_impl->getClass();
    if (dataClass != 0) {
        classIndex = FUN_1417c8e30(&m_doneClasses.m_map, dataClass->getName(), -1);
    }

    FUN_1417ec890(this, classIndex);
    FUN_1417e9be0(this, &obj, details);

    resolvedObj.m_impl->removeExternalReference();
}
}   // namespace f4m_1417ec920

// @f4 0x1417ecb80
namespace f4m_1417ecb80 {
struct Entry { char pad[20]; int id; };          // 24-byte entries
struct Ref {
    virtual void Release(int);
    unsigned short uses;                          // +0x08
    short pad;
    int refs;                                     // +0x0c
};
struct Table {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Lookup(Ref** out, Entry* e);     // +0x58
};
struct Inner { virtual void v0(); virtual Table* GetTable(); };
struct Source { virtual void v0(); virtual void v1(); virtual Inner* GetInner(); };
struct Owner { char pad[120]; Entry* entries; int count; };   // +0x78, +0x80

void FUN_1417c5950(Owner*, unsigned char);
__int64 FUN_1417eb9d0(Owner*, Table*, Source**, int);
void FUN_1417ec7d0(Owner*);
void FUN_1417ec920(Owner*, Ref**);

int* FUN_1417ecb80(Owner* self, int* result, Source** src)
{
    Table* table = (*src)->GetInner()->GetTable();
    FUN_1417ec7d0(self);
    FUN_1417eb9d0(self, table, src, 0);
    for (int i = 1; i < self->count; ++i) {
        Entry* e = &self->entries[i];
        if (e->id != -1) {
            Ref* ref;
            table->Lookup(&ref, e);
            FUN_1417ec920(self, &ref);
            Ref* r = ref;
            if (r) {
                --r->uses;
                if (--r->refs == 0)
                    r->Release(1);
            }
        }
    }
    FUN_1417c5950(self, 14);
    *result = 0;
    return result;
}
}   // namespace f4m_1417ecb80

// @f4 0x1417ecc80
namespace f4m_1417ecc80 {
// src: PC_PDB_2019 0x1417ecc80 (declaration types; members are read and written at byte offsets)

int32_t FUN_1416549e0(uint8_t*);
int32_t FUN_1417c5ea0(uint8_t*, uint8_t*, int32_t);
uint64_t FUN_1417c8e30(uint8_t*, uint64_t, uint64_t);
void FUN_1417c5950(uint64_t, uint8_t);
void FUN_1417c8ee0(uint8_t*, uint64_t, uint64_t);
void FUN_1417ec890(uint64_t, int64_t);

void FUN_1417ecc80(uint64_t a0, uint64_t a1, uint64_t a2)
{
    uint64_t r0;
    int32_t r1;
    if ((a1 != (uint64_t)0)) {
        r0 = FUN_1417c8e30((uint8_t*)(a0 + (uint64_t)0x20), a1, (a2 | 0xffffffffffffffffull));
        if (((uint32_t)r0 == 0xffffffffu)) {
            r1 = FUN_1416549e0((uint8_t*)a1);
            FUN_1417ec890(a0, (int64_t)r1);
            FUN_1417c5ea0((uint8_t*)a0, (uint8_t*)a1, (int32_t)r1);
            FUN_1417c8ee0((uint8_t*)(a0 + (uint64_t)0x20), a1, (uint64_t)(int64_t)(int32_t)(*(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) + 1));
            return;
        } else {
            FUN_1417ec890(a0, (int64_t)(int32_t)((0 - (uint32_t)r0)));
            return;
        }
    } else {
        FUN_1417c5950(a0, (uint8_t)0x3);
        return;
    }
}
}   // namespace f4m_1417ecc80

// @f4 0x1417ecd30
namespace f4m_1417ecd30 {
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
};

struct RememberedObject {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

class Writer;

extern int FUN_1417eaac0(const void* apMap, hkDataObject_Handle aKey, int aDefault);
extern void FUN_1417e9be0(Writer* apSelf, const hkDataObject& arObj, const RememberedObject& arRemembered);

class Writer {
public:
    uint8_t pad00[0x58];
    uint8_t m_objectMap[0x20];
    RememberedObject* m_rememberedObjects;

    void writeStructReal(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417ecd30
void Writer::writeStructReal(const hkDataObject& obj) {
    int idx = FUN_1417eaac0(&m_objectMap, obj.getHandle(), -1);
    FUN_1417e9be0(this, obj, m_rememberedObjects[idx]);
}
}   // namespace f4m_1417ecd30

// @f4 0x1417ecdb0
namespace f4m_1417ecdb0 {
void FUN_1417eceb0(__int64, __int64, __int64);
void FUN_1417ed050(__int64);
void FUN_1417ed300(__int64, __int64, __int64);

struct RefObject {
    virtual void s0(int);
    uint16_t sizeAndFlags;
    uint16_t other;
    volatile int32_t refs;
};

__int64 FUN_1417ecdb0(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1054;
    __int64 v1068;
    __int64 v_l328[39];

    v1002 = a2;
    v1003 = a1;
    v1004 = (__int64)v_l328;
    v1005 = v1002;
    v1006 = a3;
    FUN_1417eceb0(v1004, v1005, v1006);
    v1020 = (__int64)(&lframe);
    v1021 = (__int64)((char*)&lframe + 8);
    v1022 = (__int64)v_l328;
    *(__int64*)((char*)&lframe) = 0;
    FUN_1417ed300(v1022, v1021, v1020);
    v1036 = *(__int64*)((char*)&lframe);
    if (*(int*)((char*)&lframe + 8) != 0) {
        *(__int64*)(v1003) = 0;
        if (v1036 == 0) goto L;
        v1037 = 65535;
        *(unsigned short*)(v1036 + 8) += (unsigned short)v1037;
        if (--(*(int*)(v1036 + 12)) != 0) goto L;
    } else {
        *(__int64*)(v1003) = v1036;
        if (v1036 == 0) goto L;
        int c = ((RefObject*)v1036)->refs;
        ((RefObject*)v1036)->refs = c;
        if (c != 0) goto L;
    }
    v1039 = *(__int64*)(v1036);
    v1040 = 1;
    ((RefObject*)(v1036))->s0((int)v1040);
L:
    v1054 = (__int64)v_l328;
    FUN_1417ed050(v1054);
    v1068 = v1003;
    return v1068;
}
}   // namespace f4m_1417ecdb0

// @f4 0x1417ece50
namespace f4m_1417ece50 {
extern void FUN_1417eceb0(uint64_t, uint64_t, uint64_t);
extern void FUN_1417ed050(uint64_t);
extern void FUN_1417ed640(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1417ece50(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer148 [320];

  FUN_1417eceb0((uint64_t)(buffer148), (uint64_t)(argument3), (uint64_t)(0));
  FUN_1417ed640((uint64_t)(buffer148), (uint64_t)(argument2), (uint64_t)(argument4));
  FUN_1417ed050((uint64_t)(buffer148));
  return argument2;
}
}   // namespace f4m_1417ece50

// @f4 0x1417eceb0
namespace f4m_1417eceb0 {
class hkStreamReader;
class hkDataWorld;

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142dc9d04[];
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

void FUN_1414d7200(void* allocator, void* array, int elementSize);
int FUN_1416549e0(const char* text);
struct hkStringMapOperations
{
};
void FUN_1417c88c0(void* map, hkStringMapOperations operations);

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};
const char* FUN_1417ed900(void* reader, const hkSubString* text);
void FUN_141941f30(void* parser, hkStreamReader* reader);

class hkXmlStreamParser
{
public:
    explicit hkXmlStreamParser(hkStreamReader* reader)
    {
        FUN_141941f30(this, reader);
    }

private:
    char m_parserStorage[0xb8];
};

struct ReaderArray
{
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;

    ReaderArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}

    void pushBack(const void* value)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            FUN_1414d7200(&DAT_14382a4d0, this, 8);
        }
        m_data[m_size++] = value;
    }
};

struct ReaderStringMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;

    ReaderStringMap()
    {
        FUN_1417c88c0(this, hkStringMapOperations());
    }
};

namespace
{
    class Reader
    {
    public:
        Reader(hkStreamReader* sr, hkDataWorld* cont);

    private:
        hkXmlStreamParser m_parser;
        hkDataWorld* m_dataWorld;
        ReaderArray m_scopeStack;
        ReaderArray m_parseStack;
        int m_depth;
        ReaderStringMap m_nameMap;
        ReaderArray m_values;
        ReaderStringMap m_dataMap;
        ReaderArray m_stringStack;
        const char* m_currentString;
    };

    // src: PC_PDB_2019 0x1417eceb0
    Reader::Reader(hkStreamReader* sr, hkDataWorld* cont)
        : m_parser(sr),
          m_dataWorld(cont),
          m_scopeStack(),
          m_parseStack(),
          m_depth(0),
          m_nameMap(),
          m_values(),
          m_dataMap(),
          m_stringStack()
    {
        m_scopeStack.pushBack(nullptr);
        m_parseStack.pushBack(DAT_142c4bb83);
        m_parseStack.pushBack(nullptr);
        m_depth = 2;

        hkSubString text;
        const char* start = DAT_142dc9d04;
        text.m_start = start;
        text.m_end = start + FUN_1416549e0(start);
        m_currentString = FUN_1417ed900(this, &text);
    }
}
}   // namespace f4m_1417eceb0
