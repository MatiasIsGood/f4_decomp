// src/f4staging/f4blk_141a10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a1d050
namespace f4m_141a1d050 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a1b3a0(uint64_t, uint64_t, uint64_t);

void FUN_141a1d050(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  uint32_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;

  value1 = *(uint32_t *)(argument1 + 0x30);
  value2 = *(uint64_t *)(argument1 + 0x28);
  value3 = FUN_141a1b3a0((uint64_t)(argument2), (uint64_t)((uint64_t)argument3 << 4), (uint64_t)(2));
  *(uint64_t *)(argument1 + 0x28) = value3;
  *(uint32_t *)(argument1 + 0x30) = argument3;
  memset((void *)(value3), (int)(0), (size_t)((uint64_t)argument3 << 4));
  value4 = (uint64_t)value1 << 4;
  memcpy((void *)(*(uint64_t *)(argument1 + 0x28)), (const void *)(value2), (size_t)(value4));
  if (value1 != 0) {
    FUN_141a064d0((uint64_t)(*(uint64_t *)(argument2 + 0x10)), (uint64_t)(value2), (uint64_t)(value4), (uint64_t)(2));
  }
  return;
}
}   // namespace f4m_141a1d050

// @f4 0x141a1d100
namespace f4m_141a1d100 {
namespace hkbInternal {

union HksValue141a1d100 {
    void* ptr;
    float number;
    uint64_t raw;
};

struct HksObject141a1d100 {
    unsigned int t;
    HksValue141a1d100 v;
};

namespace hks {

struct Metatable141a1d100;
struct Node141a1d100;

struct HashTable141a1d100 {
    uint8_t pad00[16];
    Metatable141a1d100* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node141a1d100* m_hashPart;
    HksObject141a1d100* m_arrayPart;
    unsigned int m_arraySize;
    uint8_t pad34[4];
    Node141a1d100* m_freeNode;
    Node141a1d100* m_lastNode;

    HksObject141a1d100 FUN_141a1d250(Node141a1d100* node, HksObject141a1d100* key) const;
    HksObject141a1d100 FUN_141a1d100(HksObject141a1d100* key) const;
};

}
}

// src: PC_PDB_2019 0x141a1d100
hkbInternal::HksObject141a1d100 hkbInternal::hks::HashTable141a1d100::FUN_141a1d100(hkbInternal::HksObject141a1d100* key) const
{
    unsigned int index;
    if ((key->t & 0xF) == 0)
        index = 0;
    else
        index = (unsigned int)(int)key->v.number;

    unsigned int size = m_arraySize;
    unsigned __int64 wideIndex = index;
    if (wideIndex == index && index < size)
    {
        const HksObject141a1d100* p = m_arrayPart + wideIndex;
        do
        {
            __m128 entry = _mm_loadu_ps((const float*)p);
            if ((_mm_cvtsi128_si32(_mm_castps_si128(entry)) & 0xf) != 0)
                break;
            ++index;
            ++p;
        } while (index < size);
    }

    if (index == size)
        return FUN_141a1d250(m_lastNode, key);

    key->t = 3;
    key->v.number = (float)(int64_t)(index + 1);
    return m_arrayPart[index];
}
}   // namespace f4m_141a1d100

// @f4 0x141a1d1b0
namespace f4m_141a1d1b0 {
extern uint64_t DAT_145b0a498;
extern uint64_t DAT_145b0a4a0;

struct Node_141a1d1b0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
};

struct Container_141a1d1b0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t unk18;              
    uint32_t count;              
    Node_141a1d1b0* nodes;       
};

struct Result_141a1d1b0 {
    uint64_t value0;             
    uint64_t value1;             
};

Node_141a1d1b0* FUN_141a1c3f0(Container_141a1d1b0* container, void* key);
void FUN_141a1d250(Container_141a1d1b0* container, Result_141a1d1b0* result, void* item, void* key);

Result_141a1d1b0* FUN_141a1d1b0(Container_141a1d1b0* container, Result_141a1d1b0* result, void* key)
{
    Node_141a1d1b0* found = FUN_141a1c3f0(container, key);
    if (found)
    {
        uint32_t count = container->count;
        Node_141a1d1b0* nodes = container->nodes;
        int64_t index = found - nodes;
        uint32_t nextCount = count + 1;
        int64_t total = index + nextCount;
        void** slot = (void**)((char*)nodes - total * 8);
        void* item = slot[-1];
        FUN_141a1d250(container, result, item, key);
    }
    else
    {
        result->value0 = DAT_145b0a498;
        result->value1 = DAT_145b0a4a0;
    }
    return result;
}
}   // namespace f4m_141a1d1b0

// @f4 0x141a1d250
namespace f4m_141a1d250 {
// src: PC_PDB_2019 0x141a1d250
// Real name: hkbInternal::hks::HashTable::searchTableForNext

namespace hkbInternal {
    struct HksObject {
        union {
            struct {
                int m_type;
                int m_subtype;
                float m_number;
            };
            uint64_t m_raw[2];
        };
    };

    namespace hks {
        struct ChunkHeader { char pad0[16]; };
        class Metatable;

        class HashTable : public ChunkHeader {
        public:
            Metatable* m_meta;
            unsigned int m_version;
            unsigned int m_mask;
            class Node;
            Node* m_hashPart;
            HksObject* m_arrayPart;
            unsigned int m_arraySize;
            Node* m_freeNode;
            Node* m_lastNode;

            class Node {
            public:
                HksObject m_key;
                HksObject m_value;
            };

        protected:
            HksObject searchTableForNext(Node* startNode, HksObject* key) const;
        };
    }
}

extern "C" hkbInternal::HksObject DAT_145b0a498;

namespace hkbInternal {
    namespace hks {

        HksObject HashTable::searchTableForNext(Node* startNode, HksObject* key) const
        {
            Node* hashPart = m_hashPart;
            if (!hashPart || !startNode) goto nil;
            Node* node = startNode;
            while (node) {
                __m128i vx; memcpy(&vx, &node->m_value, 16);
                unsigned int ty = (unsigned int)_mm_cvtsi128_si32(vx);
                if ((ty & 0xf) != 0) {
                    _mm_storeu_ps((float*)key, _mm_loadu_ps((float const*)&node->m_key));
                    return node->m_value;
                }
                ptrdiff_t index = node - hashPart;
                unsigned int maskPlusOne = m_mask + 1;
                node = *(Node**)((char*)hashPart - (index + maskPlusOne) * sizeof(Node*) - sizeof(Node*));
            }
        nil:
            return DAT_145b0a498;
        }
    }
}
}   // namespace f4m_141a1d250

// @f4 0x141a1d2d0
namespace f4m_141a1d2d0 {
struct Header_141a1d2d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;      
};

void* FUN_141a1d2d0(const Header_141a1d2d0* header, char* base)
{
    uint32_t index = header->count + 1;
    return base + (uint64_t)(index * 3) * 8;
}
}   // namespace f4m_141a1d2d0

// @f4 0x141a1d2f0
namespace f4m_141a1d2f0 {
// src: PC_PDB_2019 0x141a1d2f0

namespace hkbInternal
{
namespace hks
{

// One entry of the hash part: 24 bytes of key and value that the count steps
// over when the table is converted to its allocation block.
class Node
{
public:
    unsigned char m_keyValue[24];
};

class HashTable
{
public:
    static void* hashNodesToAllocation(Node* nodes, unsigned int nodesSize);
};

void* HashTable::hashNodesToAllocation(Node* nodes, unsigned int nodesSize)
{
    return (uintptr_t*)nodes - nodesSize * 3;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1d2f0

// @f4 0x141a1d3c0
namespace f4m_141a1d3c0 {
// src: PC_PDB_2019 0x141a1d3c0
namespace hkbInternal {
struct lua_State;
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
class ChunkHeader { public: char pad[0x10]; };
class GenericChunkHeader { public: char pad[0x10]; };
struct GarbageCollector {
  char pad[0x60]; int m_state;
  void writeBarrier(const GenericChunkHeader* h, const HksObject* v);
};
struct HksGlobal { char pad[0x58]; GarbageCollector m_gc; };
}
struct lua_State : public hks::ChunkHeader { hks::HksGlobal* m_global; };
namespace hks {
class HashTable : public ChunkHeader { public:
  char pad2[0x18]; HksObject* m_arrayPart;
  void setArraySize(lua_State* s, unsigned int n);
  void insertValueIntoArrayPart(lua_State* s, int luaArrayIndex, const HksObject* value);
};
void HashTable::insertValueIntoArrayPart(lua_State* s, int luaArrayIndex, const HksObject* value)
{
  unsigned int n = luaArrayIndex;
  setArraySize(s, n);
  HksObject* slot = &m_arrayPart[n - 1];
  *slot = *value;
  GarbageCollector* gc = &s->m_global->m_gc;
  if (gc->m_state == 1)
    gc->writeBarrier((const GenericChunkHeader*)this, value);
}
}
}
}   // namespace f4m_141a1d3c0

// @f4 0x141a1d440
namespace f4m_141a1d440 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

struct HksObject
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
};

struct HashTable
{
    uint8_t unknown000[0x28];
    HksObject* array;
    uint32_t count;
    HksObject FUN_141a1d440(int index);
};

}
}

hkbInternal::hks::HksObject hkbInternal::hks::HashTable::FUN_141a1d440(int index)
{
    uint32_t slot = (uint32_t)--index;
    if (slot < count)
    {
        return array[slot];
    }
    else
    {
        HksObject empty;
        empty.unknown000 = 0;
        return empty;
    }
}
}   // namespace f4m_141a1d440

// @f4 0x141a1d4a0
namespace f4m_141a1d4a0 {
namespace hkbInternal
{
namespace hks
{
struct lua_State;
struct HashTable;
struct HksGlobal_a1d4a0
{
    char pad[0x5a0];
    int swapMode;
};
struct LuaStateData
{
    char pad[0x10];
    HksGlobal_a1d4a0* m_global;
};
}

enum HksBytecodeStrippingLevel
{
    HKS_BYTECODE_STRIPPING_NONE = 0
};

namespace hks
{
extern "C" HashTable* FUN_141a1b560(lua_State* state, unsigned int a, unsigned int b);

class BytecodeWriter
{
 public:
    BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious);

 private:
    lua_State* m_state;
    int (*m_writer)(lua_State*, void const*, unsigned __int64, void*);
    void* m_writerData;
    int m_stripLevel;
    int m_swapEndian;
    int m_status;
    char pad28[4];
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    char pad34[4];
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d4a0
BytecodeWriter::BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious)
{
    m_state = state;
    m_writer = writer;
    m_stripLevel = strippingLevel;
    m_writerData = writerData;
    m_swapEndian = 0;
    m_status = 0;
    m_seenPrototypes = 0;
    m_gcPrev = gcPrevious;
    m_offset = 0;
    m_prototypesTable = FUN_141a1b560(state, 0, 0);
    if (reinterpret_cast<LuaStateData*>(m_state)->m_global->swapMode == 1)
        m_swapEndian = 1;
}
}
}
}   // namespace f4m_141a1d4a0

// @f4 0x141a1d510
namespace f4m_141a1d510 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

void FUN_141a0c770(void*, void*, void*, int);
void FUN_141a0f9f0(void*, const char*);
void FUN_141a1dba0(void*, void*);
void FUN_141a1de80(void*, void*, int);

int FUN_141a1d510(Object* apArg1, Object2* apArg2)
{
    FUN_141a1dba0(apArg1, apArg2);
    FUN_141a1de80(apArg1, apArg2, 0);
    if (apArg1->m30 != 0)
    {
        if (apArg2->m10 > 0)
        {
            FUN_141a0f9f0(apArg1->m0, "Attempt to dump a function that uses structures, and references upvalues outside its scope is not supported.");
        }
    }
    FUN_141a0c770(apArg1->m0, apArg1->m28, apArg1, apArg1->m30);
    return apArg1->m20;
}
}   // namespace f4m_141a1d510

// @f4 0x141a1d580
namespace f4m_141a1d580 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_141a1d580(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_141a1d580

// @f4 0x141a1d590
namespace f4m_141a1d590 {
struct Obj_141a1d590
{
    char pad[56];
    void* f;
    void* FUN_141a1d590();
};

void* Obj_141a1d590::FUN_141a1d590()
{
    return f;
}
}   // namespace f4m_141a1d590

// @f4 0x141a1d5a0
namespace f4m_141a1d5a0 {
extern void FUN_141a1db60(uint64_t, uint64_t, uint64_t);

void FUN_141a1d5a0(uint64_t argument1,uint8_t argument2)
{

  FUN_141a1db60((uint64_t)(argument1), (uint64_t)(&argument2), (uint64_t)(1));
  return;
}
}   // namespace f4m_141a1d5a0

// @f4 0x141a1d5d0
namespace f4m_141a1d5d0 {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpInt(int x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d5d0
void BytecodeWriter::dumpInt(int x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace f4m_141a1d5d0

// @f4 0x141a1d620
namespace f4m_141a1d620 {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpUint64(unsigned __int64 x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d620
void BytecodeWriter::dumpUint64(unsigned __int64 x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace f4m_141a1d620

// @f4 0x141a1d670
namespace f4m_141a1d670 {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpNumber(float x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d670
void BytecodeWriter::dumpNumber(float x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace f4m_141a1d670

// @f4 0x141a1d6c0
namespace f4m_141a1d6c0 {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    char m_pad[0x1c];
    int m_swapEndian;
    void FUN_141a1d6c0(unsigned __int64 x);
protected:
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

void BytecodeWriter::FUN_141a1d6c0(unsigned __int64 x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace f4m_141a1d6c0

// @f4 0x141a1d710
namespace f4m_141a1d710 {
// src: PC_PDB_2019 0x141a1d710
struct InternString { char hdr[8]; unsigned long long m_lengthbits; unsigned int m_hash; char m_data[30];
  unsigned long long GetLength() const { return m_lengthbits & 0x3fffffffffffffffULL; } };
struct BytecodeWriter { char pad[72]; };
void FUN_141a1d6c0(BytecodeWriter* w, unsigned long long size);
void FUN_141a1db60(BytecodeWriter* w, const void* data, unsigned long long size);
void FUN_141a1d710(BytecodeWriter* self, InternString* s)
{
  const char* data = s ? s->m_data : 0;
  if (!data) {
    FUN_141a1d6c0(self, 0);
    return;
  }
  unsigned long long size = s->GetLength() + 1;
  FUN_141a1d6c0(self, size);
  FUN_141a1db60(self, data, size);
}
}   // namespace f4m_141a1d710

// @f4 0x141a1d780
namespace f4m_141a1d780 {
extern void FUN_141a1d6c0(uint64_t, uint64_t);
extern void FUN_141a45290(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a1d780(int64_t *argument1,int64_t argument2)
{
  if (*(int *)(*(int64_t *)(*argument1 + 0x10) + 0x1c0) == 0) {
    FUN_141a45290((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x20)), (uint64_t)(*(uint32_t *)(argument2 + 0x18)), (uint64_t)(1));
    return;
  }
  FUN_141a1d6c0((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(argument2 + 0x18)));
  FUN_141a1d6c0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x20)));
  return;
}
}   // namespace f4m_141a1d780

// @f4 0x141a1d7f0
namespace f4m_141a1d7f0 {
namespace hkbInternal
{
namespace hks
{

class InternString;
class lua_State;
class Method;

// One constant of a script method: a four-byte type tag followed by the value.
struct HksConstant
{
    uint32_t m_type;
    uint32_t m_pad04;
    union
    {
        unsigned __int64 m_size;
        double m_double;
        InternString* m_pString;
        unsigned char uchByte;
        float flNumber;
        int iNumber;
    } m_value;
};

class Method
{
public:
    struct ConstantArray
    {
        uint32_t uiSize;
        uint32_t uiCapacity;
        HksConstant* pData;
    };

    unsigned char m_header[16];
    unsigned short num_upvals;
    unsigned short m_numRegisters;
    unsigned char num_params;
    unsigned char m_flags;
    unsigned char m_pad1[2];
    unsigned char m_instructions[16];
    ConstantArray constants;

    uint32_t GetNumConstants() const { return constants.uiSize; }
};

class BytecodeWriter
{
protected:
    void dumpChar(char c);
    void dumpInt(int i);
    void dumpNumber(float f);
    void dumpSize(unsigned __int64 n);
    void dumpString(InternString* pString);

public:
    void dumpConstants(Method const* fun);

    hkbInternal::hks::lua_State* m_state;
    void* m_writer;
    void* m_writerData;
    const int m_stripLevel;
    int m_swapEndian;
    int m_status;
    void* m_reserved;
    void* m_prototypesTable;
    int m_seenPrototypes;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d7f0
void BytecodeWriter::dumpConstants(Method const* fun)
{
    uint32_t size = fun->constants.uiSize;
    HksConstant const* constant = fun->constants.pData;
    dumpInt((int)size);
    for (uint32_t i = 0; i < size; ++i, ++constant) {
        int type = constant->m_type & 0xf;
        switch (type) {
        case 0:
            dumpChar(0);
            break;
        case 1:
            dumpChar(1);
            dumpChar(constant->m_value.uchByte);
            break;
        case 2:
            dumpChar(2);
            dumpSize(constant->m_value.m_size);
            break;
        case 3:
            dumpChar(3);
            dumpNumber(constant->m_value.flNumber);
            break;
        case 4:
            dumpChar(4);
            dumpString(constant->m_value.m_pString);
            break;
        default:
            dumpChar(0);
            break;
        }
    }
}

}
}
}   // namespace f4m_141a1d7f0

// @f4 0x141a1d8c0
namespace f4m_141a1d8c0 {
struct Object_141a1d8c0 {
    uint8_t unk00[0x38];
    uint32_t count;
    uint32_t unk3c;
    void** items;
};

void FUN_141a1d5d0(void* self, uint32_t count);
void FUN_141a1de80(void* self, void* item, void* arg);

void FUN_141a1d8c0(void* self, Object_141a1d8c0* entry, void* arg)
{
    FUN_141a1d5d0(self, entry->count);
    for (uint32_t i = 0; i < entry->count; ++i)
        FUN_141a1de80(self, entry->items[i], arg);
}
}   // namespace f4m_141a1d8c0

// @f4 0x141a1d930
namespace f4m_141a1d930 {
// src: PC_PDB_2019 0x141a1d930 hkbInternal::hks::BytecodeWriter::dumpDebug (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
struct InternString { char hdr[8]; unsigned long long m_lengthbits; unsigned int m_hash; char m_data[30]; };
struct BytecodeWriter {
  void* m_state;
  void* m_writer;
  void* m_writerData;
  const int m_stripLevel;
  int m_swapEndian;
  int m_status;
  void* m_prototypesTable;
  int m_seenPrototypes;
  BytecodeWriter* m_gcPrev;
  unsigned long long m_offset;
};
struct LocVar {  // src: reasoned
  InternString* name;
  int startpc;
  int endpc;
};
struct DebugInfo {  // src: reasoned
  int lineDefined;
  int lastLineDefined;
  unsigned int sizeLineInfo;
  int* lineInfo;
  unsigned int sizeUpvals;
  InternString** upvals;
  InternString* source;
  InternString* name;
  unsigned int sizeLocVars;
  LocVar* locVars;
};
struct Method {
  char hdr[16];
  unsigned short num_upvals;
  unsigned short m_numRegisters;
  unsigned char num_params;
  unsigned char m_flags;
  char instructions[16];
  char constants[16];
  char children[16];
  DebugInfo* m_debug;
};
void FUN_141a1d5d0(BytecodeWriter* self, int v);
void FUN_141a1d710(BytecodeWriter* self, InternString* s);

void FUN_141a1d930(BytecodeWriter* self, const Method* fun, const InternString* sourceName)
{
  if (!fun->m_debug || self->m_stripLevel == 2) {
    FUN_141a1d5d0(self, 0);
    return;
  }
  if (self->m_stripLevel == 1) {
    FUN_141a1d5d0(self, 1);
    FUN_141a1d5d0(self, 0);
    FUN_141a1d5d0(self, 0);
    FUN_141a1d5d0(self, 0);
    FUN_141a1d5d0(self, fun->m_debug->lineDefined);
    FUN_141a1d5d0(self, fun->m_debug->lastLineDefined);
    FUN_141a1d710(self, sourceName ? 0 : fun->m_debug->source);
    FUN_141a1d710(self, fun->m_debug->name);
  } else {
    FUN_141a1d5d0(self, 1);
    unsigned int sizeLineInfo = fun->m_debug->sizeLineInfo;
    FUN_141a1d5d0(self, sizeLineInfo);
    unsigned int sizeLocVars = fun->m_debug->sizeLocVars;
    FUN_141a1d5d0(self, sizeLocVars);
    unsigned int sizeUpvals = fun->m_debug->sizeUpvals;
    FUN_141a1d5d0(self, sizeUpvals);
    FUN_141a1d5d0(self, fun->m_debug->lineDefined);
    FUN_141a1d5d0(self, fun->m_debug->lastLineDefined);
    FUN_141a1d710(self, sourceName ? 0 : fun->m_debug->source);
    FUN_141a1d710(self, fun->m_debug->name);
    for (unsigned int i = 0; i < sizeLineInfo; i++)
      FUN_141a1d5d0(self, fun->m_debug->lineInfo[i]);
    for (unsigned int i = 0; i < sizeLocVars; i++) {
      FUN_141a1d710(self, fun->m_debug->locVars[i].name);
      FUN_141a1d5d0(self, fun->m_debug->locVars[i].startpc);
      FUN_141a1d5d0(self, fun->m_debug->locVars[i].endpc);
    }
    for (unsigned int i = 0; i < sizeUpvals; i++)
      FUN_141a1d710(self, fun->m_debug->upvals[i]);
  }
}
}   // namespace f4m_141a1d930

// @f4 0x141a1db60
namespace f4m_141a1db60 {
// addr: 0x141a1db60
// src: reasoned layout

struct State_141a1db60 {
    void* unk00;
    void* callback;
    void* unk10;
    uint8_t pad18[0x08];
    uint32_t status;
    uint8_t pad24[0x1C];
    uint64_t total;
};

void FUN_141a1db60(State_141a1db60* state, void* a2, int64_t a3)
{
    if (state->status == 0)
    {
        int64_t result = ((int64_t (*)(void*, void*, int64_t, void*))state->callback)(state->unk00, a2, a3, state->unk10);
        state->total += a3;
        state->status = (uint32_t)result;
    }
}
}   // namespace f4m_141a1db60

// @f4 0x141a1de80
namespace f4m_141a1de80 {
namespace hkbInternal
{
namespace hks
{
struct Method;
struct InternString;
struct DebugInfo;

class BytecodeWriter
{
public:
    void dumpMethod(Method const* fun, InternString const* sourceName);
};
}
}

namespace hkbInternal
{
namespace hks
{
struct Method
{
    uint8_t pad0[0x10];
    uint16_t num_upvals;
    uint16_t m_numRegisters;
    uint8_t num_params;
    uint8_t m_flags;
    uint8_t pad16[6];
    uint8_t pad24[0x28];
    DebugInfo* m_debug;
};

struct InternString;
}
}

void FUN_141a1df60(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void FUN_141a1d5d0(hkbInternal::hks::BytecodeWriter* writer, uint16_t value);
void FUN_141a1d5a0(hkbInternal::hks::BytecodeWriter* writer, unsigned char value);
void FUN_141a1d780(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void FUN_141a1d7f0(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void FUN_141a1d930(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);
void FUN_141a1d8c0(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);

// src: PC_PDB_2019 0x141a1de80
void hkbInternal::hks::BytecodeWriter::dumpMethod(hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName)
{
    FUN_141a1df60(this, fun);
    FUN_141a1d5d0(this, fun->num_upvals);
    FUN_141a1d5d0(this, fun->num_params);
    FUN_141a1d5a0(this, (unsigned char)(fun->m_flags & 0xe7));
    FUN_141a1d5d0(this, fun->m_numRegisters);
    FUN_141a1d780(this, fun);
    FUN_141a1d7f0(this, fun);
    FUN_141a1d930(this, fun, sourceName);
    InternString const* childName = (InternString const*)fun->m_debug;
    if (childName != 0)
        childName = *(InternString const**)((uint8_t*)childName + 0x28);
    FUN_141a1d8c0(this, fun, childName);
}
}   // namespace f4m_141a1de80

// @f4 0x141a1df30
namespace f4m_141a1df30 {
extern void FUN_141a1db60(uint64_t, uint64_t, uint64_t);

void FUN_141a1df30(int64_t argument1)
{
  FUN_141a1db60((uint64_t)(argument1), (uint64_t)("_______"), (uint64_t)((*(int64_t *)(argument1 + 0x40) + 3U & 0xfffffffffffffffc) -
                *(int64_t *)(argument1 + 0x40)));
  return;
}
}   // namespace f4m_141a1df30

// @f4 0x141a1df60
namespace f4m_141a1df60 {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		union
		{
			void* ptr;
			int boolean;
			__int64 i64;
		} v;
	};

	struct hksInstruction
	{
		union
		{
			unsigned int code;
			struct
			{
				unsigned int args : 25;
				unsigned int op : 7;
			};
		};
	};

	namespace hks
	{
		struct HashTable
		{
			void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
		};

		template <class T>
		struct Array
		{
			unsigned int size;
			T* data;
		};

		struct Method
		{
			char header[0x18];
			Array<hksInstruction> code;
		};

		class BytecodeWriter
		{
		public:
			void updateReferencedPrototypes(const Method* fun);

			lua_State* m_state;
			void* m_writer;
			void* m_writerData;
			int m_stripLevel;
			int m_swapEndian;
			int m_status;
			HashTable* m_prototypesTable;
			int m_seenPrototypes;
		};

		inline int getReferencedPrototype(const hksInstruction* pc)
		{
			unsigned int i = pc->code;
			size_t op = static_cast<unsigned char>(pc->code >> 25) & 0x7f;
			if (op == 0x4b)
				i = pc[1].code;
			else if (op == 0x50)
				i = pc[1].code;
			else if (op == 0x51)
			{
				if ((i & 0x1e00000) != 0x1800000)
					return -1;
				i = pc[1].code;
			}
			else if (op != 0x53 && op != 0x59)
				return -1;
			return (i >> 8) & 0x1ffff;
		}

		// src: PC_PDB_2019 0x141a1df60
		void BytecodeWriter::updateReferencedPrototypes(const Method* fun)
		{
			for (const hksInstruction* pc = fun->code.data; pc < fun->code.data + fun->code.size; ++pc)
			{
				int iProto = getReferencedPrototype(pc);
				if (iProto != -1)
				{
					HksObject key;
					key.t = 2;
					key.v.i64 = iProto;
					HksObject value;
					value.v.boolean = 1;
					value.t = 1;
					m_prototypesTable->tableInsert(m_state, &key, &value);
					m_seenPrototypes = 1;
				}
			}
		}
	}
}
}   // namespace f4m_141a1df60
