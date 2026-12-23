// src/f4staging/f4blk_141a10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141a1b000
namespace f4m_141a1b000 {
struct ReadState_141a1b000
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint32_t size;   
};

uint32_t FUN_141a1ae60(ReadState_141a1b000* state, void* value, uint64_t length, uint64_t capacity);

uint32_t FUN_141a1b000(ReadState_141a1b000* state, uint64_t* output)
{
    uint32_t size = state->size;

    if (size == 4)
    {
        uint32_t value;
        uint32_t result = FUN_141a1ae60(state, &value, 4, 4);
        *output = value;
        return result;
    }
    else
    {
        uint64_t value;
        uint32_t result = FUN_141a1ae60(state, &value, size, size);
        *output = value;
        return result;
    }
}
}   // namespace f4m_141a1b000

// @f4 0x141a1b060
namespace f4m_141a1b060 {
void FUN_141a1ae60(void*, void*, int, int);

void FUN_141a1b060(void* apArg1, void* apArg2)
{
    FUN_141a1ae60(apArg1, apArg2, 4, 4);
}
}   // namespace f4m_141a1b060

// @f4 0x141a1b080
namespace f4m_141a1b080 {
void FUN_141a064d0(__int64, __int64, __int64, int);
__int64 FUN_141a06a10(__int64, __int64, __int64, __int64);
int FUN_141a1b000(__int64, __int64);
__int64 FUN_141a1b3a0(__int64, __int64, int);
int FUN_141a46500(__int64, __int64, __int64);

int FUN_141a1b080(__int64 obj, __int64 obj2)
{
    unsigned int value;
    __int64 value2;
    __int64 value3;
    unsigned int value4;
    unsigned int result;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 ptr;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    value = FUN_141a1b000(obj, (__int64)&value3);
    value2 = value3;
    value4 = value;
    if (value != 0) {
        if (value2 == 0) {
            result = (unsigned int)value2 + 1;
            *(__int64*)obj2 = 0;
            goto done2;
        }
    }
    value5 = *(__int64*)((char*)obj + 0x48);
    if ((unsigned __int64)value2 > (unsigned __int64)value5) {
        value6 = *(__int64*)((char*)obj + 0x40);
        if (value6 != 0) {
            FUN_141a064d0(*(__int64*)((char*)*(__int64*)((char*)obj + 8) + 0x10), value6, value5, 12);
        }
        value7 = *(__int64*)((char*)obj + 8);
        value8 = value2 + 16;
        *(__int64*)((char*)obj + 0x48) = value8;
        *(__int64*)((char*)obj + 0x40) = FUN_141a1b3a0(value7, value8, 12);
    }
    if (value4 != 0) {
        if ((unsigned int)FUN_141a46500(obj, *(__int64*)((char*)obj + 0x40), value2) != 0) {
            ptr = *(__int64*)((char*)obj + 8);
            value9 = *(__int64*)((char*)obj + 0x40);
            value10 = value2 + -1;
            value11 = *(__int64*)((char*)ptr + 0x10);
            value4 = 1;
            *(__int64*)obj2 = FUN_141a06a10(value11 + 424, ptr, value9, value10);
            goto done;
        }
        value4 = 0;
    }
    done:
    result = value4;
    done2:
    return result;
}
}   // namespace f4m_141a1b080

// @f4 0x141a1b160
namespace f4m_141a1b160 {
void FUN_141a1ae60(void*, void*, int, int);

void FUN_141a1b160(void* apArg1, void* apArg2)
{
    FUN_141a1ae60(apArg1, apArg2, 1, 1);
}
}   // namespace f4m_141a1b160

// @f4 0x141a1b180
namespace f4m_141a1b180 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
};

void FUN_141a1b200(Object*);
void FUN_141a1b250(Object*, const char*);

void* FUN_141a1b180(Object* apArg1)
{
    if (apArg1->m20 > 0)
    {
        return apArg1->m28;
    }
    FUN_141a1b200(apArg1);
    if (apArg1->m30 == 1)
    {
        FUN_141a1b250(apArg1, "unexpected end");
        return 0;
    }
    return apArg1->m28;
}
}   // namespace f4m_141a1b180

// @f4 0x141a1b1d0
namespace f4m_141a1b1d0 {
// src: PC_PDB_2019 0x141a1b1d0
// hkbInternal::hks::BytecodeReader::Reader::readAlignmentBytes

extern "C" int FUN_141a46500(void* self, char* data, unsigned __int64 size);

namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    public:
        void readAlignmentBytes();

    private:
        unsigned char m_state[0x50];    // 0x00
        unsigned __int64 m_offset;      // 0x50
    };
};

} } // namespace hkbInternal::hks

void hkbInternal::hks::BytecodeReader::Reader::readAlignmentBytes()
{
    char buffer[4];
    FUN_141a46500(this, buffer, ((m_offset + 3) & ~static_cast<unsigned __int64>(3)) - m_offset);
}
}   // namespace f4m_141a1b1d0

// @f4 0x141a1b200
namespace f4m_141a1b200 {
struct Loader_141a1b200
{
    uint64_t unk00;
    void* context;                  
    void* (*load)(void* context, void* arg, void** out);  
    void* arg;                      
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void FUN_141a1b200(Loader_141a1b200* loader)
{
    void* out;
    void* result = loader->load(loader->context, loader->arg, &out);
    if (result != 0 && out != 0)
    {
        loader->unk20 = (uint64_t)out;
        loader->unk28 = (uint64_t)result;
    }
    else
    {
        loader->unk30 = 1;
    }
}
}   // namespace f4m_141a1b200

// @f4 0x141a1b250
namespace f4m_141a1b250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_141a1a6a0(void*);

void FUN_141a1b250(Object* apArg1)
{
    FUN_141a1a6a0(apArg1->m0);
}
}   // namespace f4m_141a1b250

// @f4 0x141a1b260
namespace f4m_141a1b260 {
struct Holder_141a1b260
{
    void* unk00;          
    void* unk08;          
    void* unk10;          
    uint32_t unk18;       
    uint32_t unk1c;       
    void* unk20;          
    uint8_t unk28;        
};

typedef void* (*Callback_141a1b260)(void* a, void* b, void* out);

Holder_141a1b260* FUN_141a1b260(Holder_141a1b260* self, void* a, void* b, void* c)
{
    self->unk08 = b;
    self->unk00 = a;
    self->unk10 = c;
    self->unk18 = 1;
    Callback_141a1b260 callback = (Callback_141a1b260)b;
    self->unk20 = callback(a, c, &self->unk28);
    return self;
}
}   // namespace f4m_141a1b260

// @f4 0x141a1b2b0
namespace f4m_141a1b2b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
struct lua_State;
namespace hks {
class LookaheadReader
{
public:
    lua_State* const m_state;
    const char* (* const m_reader)(lua_State*, void*, unsigned __int64*);
    void* const m_userData;
    int m_read;
    const char* m_lastReadData;
    unsigned __int64 m_lastReadSize;
};
}
}

const char* FUN_141a1b2b0(hkbInternal::lua_State* s, void* userData, unsigned __int64* size)
{
    hkbInternal::hks::LookaheadReader* reader = static_cast<hkbInternal::hks::LookaheadReader*>(userData);
    if (reader->m_read == 0)
    {
        reader->m_lastReadData = reader->m_reader(reader->m_state, reader->m_userData, &reader->m_lastReadSize);
    }
    *size = reader->m_lastReadSize;
    const char* data = reader->m_lastReadData;
    reader->m_read = 0;
    return data;
}
}   // namespace f4m_141a1b2b0

// @f4 0x141a1b300
namespace f4m_141a1b300 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
};


int FUN_141a1b300(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if (apArg1->m28 > 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a1b300

// @f4 0x141a1b320
namespace f4m_141a1b320 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};


int FUN_141a1b320(Object* apArg1)
{
    return apArg1->m20->m0;
}
}   // namespace f4m_141a1b320

// @f4 0x141a1b330
namespace f4m_141a1b330 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct HksObject
{
    void* t; // type tag (unsigned int) and padding
    void* v;
};

namespace hks {
struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m_collector; // GarbageCollector
    uint8_t pad59[0x2ff];
    HksObject staticStringEntry; // an entry of m_staticStringCache
};

struct ApiStack
{
    HksObject* top;
};
}

struct lua_State
{
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad18[0x30];
    hks::ApiStack m_apistack;
};
}

void FUN_141a05240(void*, unsigned int, void*);
void FUN_141a0a3f0(void*);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a1b330
int OutOfMemoryError(lua_State* s, unsigned __int64 request)
{
    FUN_141a0a3f0(&s->m_global->m_collector);
    HksObject* top = s->m_apistack.top;
    HksGlobal* global = s->m_global;
    s->m_apistack.top->t = s->m_global->staticStringEntry.t;
    top->v = global->staticStringEntry.v;
    s->m_apistack.top = top + 1;
    FUN_141a05240(s, 0xffffff38, global);
    return 0;
}
}
}
}   // namespace f4m_141a1b330

// @f4 0x141a1b390
namespace f4m_141a1b390 {
void FUN_141a455b0();

void FUN_141a1b390(void)
{
    FUN_141a455b0();
    return;
}
}   // namespace f4m_141a1b390

// @f4 0x141a1b3a0
namespace f4m_141a1b3a0 {
void FUN_141a45660();

void FUN_141a1b3a0(void)
{
    FUN_141a45660();
    return;
}
}   // namespace f4m_141a1b3a0

// @f4 0x141a1b3b0
namespace f4m_141a1b3b0 {
void FUN_141a457b0();

void FUN_141a1b3b0(void)
{
    FUN_141a457b0();
    return;
}
}   // namespace f4m_141a1b3b0

// @f4 0x141a1b3c0
namespace f4m_141a1b3c0 {
void FUN_141a45710();

void FUN_141a1b3c0(void)
{
    FUN_141a45710();
    return;
}
}   // namespace f4m_141a1b3c0

// @f4 0x141a1b3d0
namespace f4m_141a1b3d0 {
__int64 FUN_141a060b0(__int64, __int64, int);
__int64 FUN_141a06180(__int64, __int64, int);
void FUN_141a064d0(__int64, __int64, __int64, int);
__int64 FUN_141a0a410(__int64, __int64, int);
void FUN_141a0a570(__int64, __int64, int);
void FUN_141a1b330(__int64, __int64);
void FUN_142936d38(__int64, int, __int64);

void FUN_141a1b3d0(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int index;
    __int64 value9;
    unsigned int value10;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    __int64 value14;
    __int64 value15;
    value4 = *(__int64*)((char*)obj + 0x10);
    value5 = value + value2 + value3;
    value6 = value4 + 88;
    value7 = value5;
    FUN_141a0a410(value6, obj, 3);
    value8 = 0;
    again:
    index = (unsigned int)value8;
    again2:
    value9 = FUN_141a060b0(value4, value, 0);
    *(__int64*)obj2 = value9;
    value10 = (unsigned int)(unsigned char)(value9 != 0) & 1;
    if (value2 != 0) {
        value11 = FUN_141a06180(value4, value2, 1);
        *(__int64*)((char*)obj2 + 8) = value11;
        value10 &= (unsigned char)(value11 != 0);
    }
    if (value3 != 0) {
        value12 = FUN_141a06180(value4, value3, 2);
        *(__int64*)((char*)obj2 + 0x10) = value12;
        value10 &= (unsigned char)(value12 != 0);
    }
    if (value10 == 0) {
        value13 = *(__int64*)obj2;
        if (value13 != 0) {
            FUN_142936d38(value13 + 16, 0, value + -16);
            *(__int64*)*(__int64*)obj2 &= (__int64)-2;
            value8 = 0;
            *(__int64*)obj2 = value8;
        } else {
            value8 = 0;
        }
        value14 = *(__int64*)((char*)obj2 + 8);
        if (value14 != 0) {
            FUN_141a064d0(*(__int64*)((char*)obj + 0x10), value14, value2, 1);
            *(__int64*)((char*)obj2 + 8) = value8;
        }
        value15 = *(__int64*)((char*)obj2 + 0x10);
        if (value15 != 0) {
            FUN_141a064d0(*(__int64*)((char*)obj + 0x10), value15, value3, 2);
            *(__int64*)((char*)obj2 + 0x10) = value8;
        }
        FUN_141a0a570(*(__int64*)((char*)obj + 0x10) + 88, obj, 2);
        ++index;
        if ((int)index < 3) goto again2;
        FUN_141a1b330(obj, value7);
        goto again;
    }
}
}   // namespace f4m_141a1b3d0

// @f4 0x141a1b560
namespace f4m_141a1b560 {
// src: PC_PDB_2019 0x141a1b560

extern "C" const unsigned char DAT_142df50b0[];

namespace hkbInternal {

struct HksObject {
    uint64_t m_raw[2];
};

namespace hks {
struct ChunkHeader {
    uint64_t m_header[2];
};
struct HksGlobal {
    char m_pad[0x1c4];
    unsigned int m_tableVersion;
};
struct Metatable;
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

class HashTable : ChunkHeader {
public:
    class Node {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    static uint64_t getHashPartBytes(unsigned int hashSize);

protected:
    Node* hashPartAllocationToNodes(void* allocation) const;
};

void getTableMemory(lua_State* s, uint64_t tableBytes, uint64_t hashPartBytes,
                    uint64_t arrayPartBytes, void** allocations);

HashTable* HashTable::Create(lua_State* s, unsigned int arraySize, unsigned int hashSize)
{
    unsigned int nodeCount;
    if (hashSize != 0) {
        unsigned int v = hashSize - 1;
        unsigned int lg = 0;
        while (v >= 0x100) {
            v >>= 8;
            lg += 8;
        }
        nodeCount = 1u << (DAT_142df50b0[v] + lg);
    } else {
        nodeCount = 0;
    }

    uint64_t hashPartBytes = getHashPartBytes(nodeCount);
    unsigned int arrayPartBytes = arraySize << 4;

    void* allocations[3] = { 0 };
    getTableMemory(s, 0x48, hashPartBytes, arrayPartBytes, allocations);

    HashTable* __restrict t = (HashTable*)allocations[0];
    memset(&t->m_meta, 0, 0x38);

    s->m_global->m_tableVersion += 2;
    t->m_version = s->m_global->m_tableVersion << 4;
    t->m_mask = nodeCount - 1;

    void* hashAllocation = allocations[1];
    if (hashAllocation) {
        memset(hashAllocation, 0, (size_t)hashPartBytes);
        t->m_hashPart = t->hashPartAllocationToNodes(hashAllocation);
        t->m_freeNode = t->m_hashPart + (t->m_mask + 1);
    } else {
        t->m_hashPart = 0;
        t->m_freeNode = 0;
    }

    HksObject* arrayPart = (HksObject*)allocations[2];
    t->m_lastNode = 0;
    t->m_arrayPart = arrayPart;
    if (arrayPart && arrayPartBytes)
        memset(arrayPart, 0, arrayPartBytes);

    t->m_arraySize = arraySize;
    return t;
}

}
}
}   // namespace f4m_141a1b560

// @f4 0x141a1b6f0
namespace f4m_141a1b6f0 {
namespace hkbInternal {

struct HksValue {
    unsigned __int64 m_bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class GenericChunkHeader { public:
    unsigned __int64 m_reserved[2];
};

struct ChunkHeader : GenericChunkHeader {
};

struct GarbageCollector {
    unsigned __int64 m_reserved[12];
    unsigned int m_phase;

    void writeBarrier(GenericChunkHeader const* parent, HksObject const* child);
};

struct HksGlobal {
    unsigned __int64 m_reserved[11];
    GarbageCollector m_gc;
};

struct HashTable;

} // namespace hks

struct lua_State {
    hks::ChunkHeader m_chunkHeader;
    hks::HksGlobal* m_global;
    unsigned __int64 m_reserved[25];
};

int hksi_luaL_error(lua_State* s, char const* message, ...);

namespace hks {

struct HashTable : ChunkHeader {
    class Node { public:
        HksObject m_key;
        HksObject m_value;
    };

    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_reserved;
    Node* m_freeNode;
    Node* m_lastNode;

protected:
    Node* findKeyPosition(HksObject const* key) const;
    Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

private:
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks
} // namespace hkbInternal

inline bool isNilValue(hkbInternal::HksObject o) { return (o.t & 0xfu) == 0; }

// src: PC_PDB_2019 0x141a1b6f0
void hkbInternal::hks::HashTable::insert(hkbInternal::lua_State* s,
                                         hkbInternal::HksObject const* key,
                                         hkbInternal::HksObject const* value)
{
    if ((key->t & 0xfu) == 0) {
        hkbInternal::hksi_luaL_error(s, "table index is nil");
    }

    Node* node = findKeyPosition(key);
    if (node) {
        if (isNilValue(node->m_value)) {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
        }
        HksObject const newValue = *value;
        node->m_value = newValue;
        unsigned int const v = m_version;
        m_version = (((v << 2) ^ v) & 0xffffffc0u) << 25 | ((v >> 1) & 0x7ffffff0u);
    } else {
        int newArrayIndex;
        node = insertNewKey(s, key, value, newArrayIndex);
        if (!node) {
            m_arrayPart[(unsigned int)newArrayIndex] = *value;
        } else {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
            HksObject const newValue = *value;
            node->m_value = newValue;
        }
    }
}
}   // namespace f4m_141a1b6f0

// @f4 0x141a1b810
namespace f4m_141a1b810 {
// The script engine's interned-string hash table.

namespace hkbInternal
{
    union HksValue
    {
        void* p;
        __int64 i;
        double n;
    };

    struct HksObject
    {
        unsigned int t;  // 0x00 value type
        HksValue v;      // 0x08 value
    };

    enum HksObjectType
    {
        HKS_OBJECT_STRING = 4
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            void* m_memBlock;  // 0x00
        };

        struct ChunkHeader : GenericChunkHeader
        {
            void* m_allocator;  // 0x08
        };

        class Metatable;

        class InternString : public GenericChunkHeader
        {
        public:
            unsigned __int64 m_lengthbits;  // 0x08
            unsigned int m_hash;            // 0x10
            char m_data[30];                // 0x14
        };

        class GarbageCollector
        {
        public:
            void writeBarrier(GenericChunkHeader const* chunk, HksObject const* obj);
            unsigned char m_unused[0x60];
            int m_state;  // 0x60
        };

        struct HksGlobal
        {
            unsigned char m_unused[0x58];
            GarbageCollector m_gc;  // 0x58
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 0x10
    };

    namespace hks
    {
        class HashTable : public ChunkHeader
        {
        public:
            class Node
            {
            public:
                Node* m_next;           // 0x00
                InternString* m_key;    // 0x08
                HksObject m_value;      // 0x10
            };

            void insertString(lua_State* s, InternString* key, HksObject const* value);

            // True while the slot holds no value yet.
            static bool isEmptyObject(HksObject obj)
            {
                return (obj.t & 0x0F) == 0;
            }

            // Tells the collector about a reference the table now holds.
            static void writeBarrierFor(lua_State* s, HashTable* table, HksObject const* obj)
            {
                GarbageCollector& gc = s->m_global->m_gc;
                if (gc.m_state == 1)
                    gc.writeBarrier(table, obj);
            }

        protected:
            Node* findKeyStringPosition(InternString* const key) const;
            Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

        public:
            Metatable* m_meta;         // 0x10
            unsigned int m_version;    // 0x18
            unsigned int m_mask;       // 0x1C
            Node* m_hashPart;          // 0x20
            HksObject* m_arrayPart;    // 0x28
            unsigned int m_arraySize;  // 0x30
            Node* m_freeNode;          // 0x38
            Node* m_lastNode;          // 0x40
        };

        // src: PC_PDB_2019 0x141a1b810
        void HashTable::insertString(lua_State* s, InternString* key, HksObject const* value)
        {
            int newArrayIndex;
            HksObject objKey;

            Node* node = findKeyStringPosition(key);
            if (node != 0)
            {
                if (isEmptyObject(node->m_value))
                {
                    HksObject keyObj;
                    keyObj.v.p = key;
                    keyObj.t = HKS_OBJECT_STRING;
                    writeBarrierFor(s, this, &keyObj);
                }
            }
            else
            {
                objKey.v.p = key;
                objKey.t = HKS_OBJECT_STRING;
                node = insertNewKey(s, &objKey, value, newArrayIndex);
                writeBarrierFor(s, this, &objKey);

                HksObject objValue = *value;
                node->m_value = objValue;
                writeBarrierFor(s, this, value);
                return;
            }

            HksObject objValue = *value;
            node->m_value = objValue;
            writeBarrierFor(s, this, value);

            unsigned int version = m_version;
            m_version = ((((version << 2) ^ version) & 0xFFFFFFC0u) << 25) | ((version >> 1) & 0x7FFFFFF0u);
        }
    }
}
}   // namespace f4m_141a1b810

// @f4 0x141a1ba10
namespace f4m_141a1ba10 {
struct Object_141a1ba10 {
    uint64_t first;               
    uint64_t second;              
};

struct State_141a1ba10 {
    uint8_t unk00[0x28];          
    Object_141a1ba10* entries;     
    uint32_t count;               
};

struct Message_141a1ba10 {
    uint32_t kind;                
    uint32_t unk04;               
    float value;                  
    uint32_t unk0c;               
};

struct SubObject_141a1ba10 {
    uint8_t unk00[0x60];          
    uint32_t flag;                
};

struct Parent_141a1ba10 {
    uint8_t unk00[0x58];          
    SubObject_141a1ba10 sub;      
};

struct Context_141a1ba10 {
    uint8_t unk00[0x10];          
    Parent_141a1ba10* parent;     
};

void FUN_141a1b6f0(State_141a1ba10* state, Context_141a1ba10* context, Message_141a1ba10* message);
void FUN_141a0a4a0(SubObject_141a1ba10* sub, State_141a1ba10* state, Object_141a1ba10* value);

void FUN_141a1ba10(State_141a1ba10* state, Context_141a1ba10* context, int indexPlusOne, Object_141a1ba10* value)
{
    uint32_t index = (uint32_t)(indexPlusOne - 1);

    if (index < state->count)
    {
        state->entries[index] = *value;
    }
    else
    {
        Message_141a1ba10 message;
        message.kind = 3;
        message.value = (float)indexPlusOne;
        FUN_141a1b6f0(state, context, &message);
    }

    SubObject_141a1ba10* sub = &context->parent->sub;
    if (sub->flag == 1)
        FUN_141a0a4a0(sub, state, value);
}
}   // namespace f4m_141a1ba10

// @f4 0x141a1bc60
namespace f4m_141a1bc60 {
struct HksObject {
    union {
        uint64_t m0;
        uint32_t m0lo;
    };
    uint64_t m8;
};

struct Node {
    uint8_t pad0[0x10];
    uint64_t m10;
    uint64_t m18;
};

struct HashTable;

extern uint64_t DAT_145b0a498;
extern uint64_t DAT_145b0a4a0;

void FUN_141a1baa0(HashTable* apThis, HksObject* result, HksObject value);
void FUN_141a1bb70(HashTable* apThis, HksObject* result, float value);
Node* FUN_141a1c3f0(HashTable* apThis, HksObject const* key);

HksObject* FUN_141a1bc60(HashTable* apThis, HksObject* result, HksObject const* key) {
    uint32_t type = key->m0lo & 0xf;
    if (type == 4) {
        FUN_141a1baa0(apThis, result, *key);
        return result;
    }
    if (type == 3) {
        FUN_141a1bb70(apThis, result, *(float*)&key->m8);
        return result;
    }
    Node* node = FUN_141a1c3f0(apThis, key);
    if (node != 0) {
        result->m0 = node->m10;
        result->m8 = node->m18;
        return result;
    }
    result->m0 = DAT_145b0a498;
    result->m8 = DAT_145b0a4a0;
    return result;
}
}   // namespace f4m_141a1bc60

// @f4 0x141a1bd00
namespace f4m_141a1bd00 {
// src: PC_PDB_2019 0x141a1bd00
namespace hkbInternal {

struct HksObject
{
    unsigned __int64 t;
    void* v;
};

namespace hks {

class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

struct ChunkHeader : public GenericChunkHeader
{
    void* m_next;
};

class GarbageCollector
{
public:
    void writeBarrier(const GenericChunkHeader* object, const HksObject* value);
    char pad[0x60];
    int m_gcState; // +0x60
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector; // +0x58
};

}

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global; // +0x10
};

namespace hks {

struct HashTable : public ChunkHeader
{
    char pad10[0x18];
    HksObject* m_array;         // +0x28
    unsigned int m_arraySize;   // +0x30
    void setArraySize(lua_State* s, unsigned int size);
    void arrayInserts(lua_State* s, unsigned int from, unsigned int to, HksObject* src);
};

void HashTable::arrayInserts(lua_State* s, unsigned int from, unsigned int to, HksObject* src)
{
    if (m_arraySize < to)
        setArraySize(s, to + 1);
    for (unsigned int i = 0; i < to - from + 1; ++i, ++src)
    {
        m_array[from - 1 + i] = *src;
        GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_gcState == 1)
            gc.writeBarrier(this, src);
    }
}

}}
}   // namespace f4m_141a1bd00

// @f4 0x141a1bdb0
namespace f4m_141a1bdb0 {
struct HksObject {
    __m128 v;
};

struct Node {
    uint8_t pad[0x10];
    HksObject val;
};

struct HashTable {
    uint8_t pad0[0x1c];
    unsigned int m_mask;
    uint8_t pad20[0x8];
    HksObject* m_arrayPart;
    unsigned int m_arraySize;

    unsigned int FUN_141a1bdb0() const;
};

const Node* FUN_141a1c540(const HashTable* self, int key);

static inline bool isNil(const HksObject* obj)
{
    __m128 v = _mm_loadu_ps((const float*)obj);
    int t = _mm_cvtsi128_si32(_mm_castps_si128(v));
    return (t & 0xf) == 0;
}

unsigned int HashTable::FUN_141a1bdb0() const
{
    if (m_arraySize != 0 && isNil(&m_arrayPart[m_arraySize - 1])) {
        unsigned int upper = m_arraySize;
        unsigned int lower = 0;
        while (upper - lower > 1) {
            unsigned int mid = (lower + upper) >> 1;
            if (isNil(&m_arrayPart[mid - 1])) {
                upper = mid;
            } else {
                lower = mid;
            }
        }
        return lower;
    }

    unsigned int arraySize = m_arraySize;
    if (m_mask + 1 < 1) {
        return arraySize;
    }

    unsigned int lower = arraySize;
    unsigned int upper = arraySize + 1;
    const Node* node = FUN_141a1c540(this, (int)upper);
    while (node != 0 && !isNil(&node->val)) {
        lower = upper;
        upper += upper;
        if (upper > 0x7fffffff) {
            unsigned int i = 1;
            if (i <= arraySize) {
                HksObject* arrayPart = m_arrayPart;
                do {
                    if (isNil(&arrayPart[i - 1])) {
                        return i - 1;
                    }
                    ++i;
                } while (i <= arraySize);
            }
            while (FUN_141a1c540(this, (int)i) != 0) {
                ++i;
            }
            return i - 1;
        }
        node = FUN_141a1c540(this, (int)upper);
    }

    while (upper - lower > 1) {
        unsigned int mid = (upper + lower) >> 1;
        const Node* mnode = FUN_141a1c540(this, (int)mid);
        if (mnode != 0 && !isNil(&mnode->val)) {
            lower = mid;
        } else {
            upper = mid;
        }
    }
    return lower;
}
}   // namespace f4m_141a1bdb0

// @f4 0x141a1bf50
namespace f4m_141a1bf50 {
namespace hkbInternal {
struct lua_State;

namespace hks {
struct HashTable;

struct GarbageCollector {
    uint8_t pad00[0x60];
    int m_phase;

    void tableRehashBarrier(HashTable* table);
};

struct HksGlobal {
    uint8_t pad00[0x58];
    GarbageCollector m_collector;
};

struct HashTable {
    uint8_t pad00[0x1c];
    unsigned int m_mask;
    uint8_t pad20[0x10];
    unsigned int m_arraySize;

    void setArraySize(hkbInternal::lua_State* s, unsigned int arraySize);

protected:
    void resize(hkbInternal::lua_State* s, unsigned int arraySize, unsigned int hashSize);
};
} // namespace hks

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
};
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a1bf50
void hkbInternal::hks::HashTable::setArraySize(hkbInternal::lua_State* s, unsigned int arraySize) {
    if (arraySize > m_arraySize) {
        resize(s, arraySize, m_mask + 1);
        hks::GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_phase == 1) {
            gc.tableRehashBarrier(this);
        }
    }
}
}   // namespace f4m_141a1bf50
