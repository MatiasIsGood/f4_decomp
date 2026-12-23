// src/f4staging/f4blk_141a50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141a55010
namespace f4m_141a55010 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { namespace FunctionGenerationState { class TypeInfo { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a55010
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState::TypeInfo& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::increment();
    }
}
}   // namespace f4m_141a55010

// @f4 0x141a550d0
namespace f4m_141a550d0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { namespace FunctionGenerationState { class TypeInfo { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a550d0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState::TypeInfo& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::increment();
    }
}
}   // namespace f4m_141a550d0

// @f4 0x141a551b0
namespace f4m_141a551b0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class UpvalueDescription { public: uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a551b0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::UpvalueDescription& HksDynamicVector<hks::CodeGenerator::UpvalueDescription, 8, 2>::increment();
    }
}
}   // namespace f4m_141a551b0

// @f4 0x141a55410
namespace f4m_141a55410 {
namespace hkbInternal { namespace hks {

struct InternString
{
    unsigned __int64 m_unk00;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];

    // src: PC_PDB_2019 0x141a55410
    void init(unsigned __int64 length, unsigned int hash, char const* data);
};

}}

extern "C" void* memcpy(void* dest, const void* src, unsigned __int64 count);

// src: PC_PDB_2019 0x141a55410
void hkbInternal::hks::InternString::init(unsigned __int64 length, unsigned int hash, char const* data)
{
    m_hash = hash;
    m_lengthbits = length;
    memcpy(m_data, data, length);
    m_data[length] = 0;
}
}   // namespace f4m_141a55410

// @f4 0x141a55450
namespace f4m_141a55450 {
struct TreeNode_141a55450
{
    uint64_t key;                     
    TreeNode_141a55450* left;         
    TreeNode_141a55450* right;        
};

struct TreeRoot_141a55450
{
    uint64_t key;                     
    TreeNode_141a55450* left;         
    TreeNode_141a55450* right;        
};

void FUN_141a55450(TreeRoot_141a55450* root, TreeNode_141a55450* node)
{
    uint64_t nodeKey = node->key;
    TreeNode_141a55450* current = (TreeNode_141a55450*)root;

    for (;;)
    {
        uint64_t currentKey = current->key;
        if (nodeKey < currentKey)
        {
            TreeNode_141a55450* left = current->left;
            if (left == 0)
            {
                current->left = node;
                return;
            }
            current = left;
        }
        else if (nodeKey > currentKey)
        {
            TreeNode_141a55450* right = current->right;
            if (right == 0)
            {
                current->right = node;
                return;
            }
            current = right;
        }
        else
        {
            return;
        }
    }
}
}   // namespace f4m_141a55450

// @f4 0x141a55490
namespace f4m_141a55490 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct InternString;

struct StringTable
{
    InternString** data;
    uint8_t unknown008[4];
    uint32_t mask;
    uint8_t unknown010[8];
};

void FUN_141a55490(StringTable* object, InternString* datum, const uint32_t hash)
{
    uint32_t index = hash;
    while (object->data[index & object->mask] != 0)
        ++index;
    object->data[index & object->mask] = datum;
}
}   // namespace f4m_141a55490

// @f4 0x141a554d0
namespace f4m_141a554d0 {
namespace hkbInternal {

struct lua_State;
namespace hks { class InternString; class HashTable; class GenericChunkHeader; class StructSlot; }

union HksValue { hks::InternString* str; void* ptr; unsigned long long raw; };
struct HksObject { unsigned int t; HksValue v; };

namespace hks {

class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[6];
    unsigned char m_slotIndex;
    unsigned char pad12[6];
};

class StructProto {
public:
    unsigned long long m_numSlots;
    unsigned char pad[0x18];
    StructSlot m_slots[1];
};

class ChunkHeader { public: unsigned char pad[0x10]; };

class StructInst : public ChunkHeader {
public:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);

    unsigned char pad10[8];
    StructProto* m_proto;
    unsigned char m_slotStorage[0x100];
};

class HashTable {
public:
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

class GarbageCollector {
public:
    unsigned char pad[0x60];
    int m_state;
    void writeBarrier(const GenericChunkHeader* header, const HksObject* value);
};

namespace StructUtil {
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}

struct lua_State {
    unsigned char pad[0x10];
    hks::GarbageCollector* m_global;
};

namespace hks {

extern const char DAT_142df6b30[];
extern "C" HashTable* FUN_141a4eb60(StructInst* self, lua_State* s, unsigned a, unsigned b, InternString* key);
extern "C" HashTable* FUN_141a4e9f0(StructInst* self, lua_State* s, unsigned a, unsigned b, const HksObject* key);
extern "C" void FUN_141a1b810(HashTable* table, lua_State* s, InternString* key, const HksObject* value);
extern "C" void FUN_141a1d310(HashTable* table, lua_State* s, const HksObject* key, const HksObject* value);
extern "C" void FUN_141a0e390(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
extern "C" void FUN_141a0a4a0(GarbageCollector* gc, const GenericChunkHeader* header, const HksObject* value);

class ObjHeader { public: unsigned char pad[0x14]; unsigned short m_protoIndex; };
class ObjRef { public: unsigned char pad[0x18]; ObjHeader* m_header; };

// src: PC_PDB_2019 0x141a554d0
void StructInst::insert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 4) {
        StructProto* proto = m_proto;
        InternString* str = key->v.str;
        const StructSlot* slot = 0;
        for (unsigned long long i = 0; i < proto->m_numSlots; ++i) {
            if (proto->m_slots[i].m_name == str) {
                slot = &proto->m_slots[i];
                break;
            }
        }
        if (!slot) {
            HashTable* table = FUN_141a4eb60(this, s, 0, 1, str);
            FUN_141a1b810(table, s, str, value);
            return;
        }
        unsigned int valueType = value->t & 0xf;
        if (valueType != 0 && slot->m_type != 0) {
            if (valueType != slot->m_type
                || (slot->m_type == 12 && ((ObjRef*)value->v.ptr)->m_header->m_protoIndex != slot->m_protoIndex))
                FUN_141a0e390(s, slot, value, DAT_142df6b30);
        }
        unsigned int idx = slot->m_slotIndex;
        unsigned char* typeBase = (unsigned char*)this + (idx & 7);
        typeBase[(idx & ~7ull) * 8 + 0x10] = (unsigned char)(value->t & 0xf);
        *(void**)((unsigned char*)this + 0x10 + (unsigned long long)slot->m_slotIndex * 8) = value->v.ptr;
        GarbageCollector* gc = (GarbageCollector*)((unsigned char*)s->m_global + 0x58);
        if (gc->m_state == 1)
            FUN_141a0a4a0(gc, (const GenericChunkHeader*)this, value);
    } else {
        HashTable* table = FUN_141a4e9f0(this, s, 0, 1, key);
        FUN_141a1d310(table, s, key, value);
    }
}

}
}
}   // namespace f4m_141a554d0

// @f4 0x141a55640
namespace f4m_141a55640 {
void* FUN_141a4eab0(void* self, void* a, uint32_t b, uint32_t c, float d);
void FUN_141a1b960(void* result, void* a, float b, void* c);

void FUN_141a55640(void* self, void* a, float b, void* c)
{
    void* result = FUN_141a4eab0(self, a, 0, 0, b);
    FUN_141a1b960(result, a, b, c);
}
}   // namespace f4m_141a55640

// @f4 0x141a55690
namespace f4m_141a55690 {
namespace hkbInternal
{
struct lua_State;
struct HksObject;
namespace hks
{
class GenericChunkHeader;
class InternString;
class StructSlot;
struct HashTable;
class GarbageCollector;
namespace StructUtil {}
class StructInst;
}
}

namespace hkbInternal
{
namespace hks
{
struct HksGlobal;
}
struct HksObject
{
    uint32_t t;
    uint8_t pad04[4];
    uint64_t v;
};
struct lua_State
{
    uint8_t pad[0x10];
    hks::HksGlobal* m_global;
};
}

namespace hkbInternal
{
namespace hks
{
struct HashTable
{
    uint64_t count;
    uint8_t pad08[0x18];
    struct Entry
    {
        InternString* key;
        uint8_t pad[0x10];
    } entries[1];

    void insertString(lua_State* s, InternString* key, HksObject const* value);
};

class StructSlot
{
public:
    void* key;
    uint16_t typeCode;
    uint8_t type;
    uint8_t pad0b[6];
    uint8_t slotIndex;
};

struct TypeInfo
{
    uint8_t pad[0x14];
    uint16_t code;
};

class GarbageCollector
{
public:
    uint8_t pad[0x60];
    uint32_t flag;

    void writeBarrier(GenericChunkHeader const* source, HksObject const* value);
};

struct HksGlobal
{
    uint8_t pad[0x58];
    GarbageCollector collector;
};

namespace StructUtil
{
void throwTypeError(lua_State* s, StructSlot const* slot, HksObject const* value, char const* message, ...);
}

class StructInst
{
public:
    uint8_t pad[0x10];
    uint64_t slots[1];

    HashTable* ensureBackTableForStringInsert(lua_State* s, uint32_t a, uint32_t b, InternString* key);
    void insertString(lua_State* s, InternString* key, HksObject const* value);
};
}
}

// src: PC_PDB_2019 0x141a55690
void hkbInternal::hks::StructInst::insertString(hkbInternal::lua_State* s, hkbInternal::hks::InternString* key, hkbInternal::HksObject const* value)
{
    HashTable* table = *(HashTable**)((uint8_t*)this + 0x18);
    uint64_t count = table->count;
    uint64_t index = 0;

    if (count)
    {
        do
        {
            if (table->entries[index].key == key)
                goto found;
            ++index;
        } while (index < count);
    }

notfound:
    {
        HashTable* back = ensureBackTableForStringInsert(s, 0, 1, key);
        back->insertString(s, key, value);
        return;
    }

found:
    StructSlot* slot = (StructSlot*)&table->entries[index];
    if (!slot)
        goto notfound;

    uint32_t valueType = *(uint32_t*)value & 0xf;
    if (valueType)
    {
        uint8_t slotType = slot->type;
        if (slotType)
        {
            if (valueType != slotType)
            {
                err:
                StructUtil::throwTypeError(s, slot, value, "Type check failed:");
                goto after;
            }
            if (slotType == 0xc)
            {
                uint64_t data = *(uint64_t*)((uint8_t*)value + 8);
                TypeInfo* info = *(TypeInfo**)((uint8_t*)data + 0x18);
                if (info->code != slot->typeCode)
                    goto err;
            }
        }
    }
after:

    uint32_t slotIndex = slot->slotIndex;
    uint64_t low = slotIndex & 7;
    uint64_t high = slotIndex & 0xfffffffffffffff8ULL;
    *(uint8_t*)((uint8_t*)this + 0x10 + high * 8 + low) = (uint8_t)(value->t & 0xf);
    *(uint64_t*)((uint8_t*)this + 0x10 + (uint64_t)slot->slotIndex * 8) = value->v;

    GarbageCollector* collector = (GarbageCollector*)((uint8_t*)s->m_global + 0x58);
    if (collector->flag == 1)
        collector->writeBarrier((GenericChunkHeader const*)this, value);
}
}   // namespace f4m_141a55690

// @f4 0x141a557c0
namespace f4m_141a557c0 {
namespace hks {

struct lua_State_141a557c0;

extern "C" {
void* __fastcall FUN_141a06740(void* st, lua_State_141a557c0* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

struct StringTable_141a557c0 {
    void* intern(lua_State_141a557c0* s, const char* str, size_t len);
};

// Hashes a string and interns it in this string table.
// src: PC_PDB_2019 0x141a557c0
void* StringTable_141a557c0::intern(lua_State_141a557c0* s, const char* str, size_t len) {
    return FUN_141a06740(this, s, str, len, stringHash_inline(str, len));
}

} // namespace hks
}   // namespace f4m_141a557c0

// @f4 0x141a55a10
namespace f4m_141a55a10 {
namespace hkbInternal {
namespace hks {
class InternString;
struct lua_State;
class StringTable {};
struct GlobalState {
  char sharedState[0x1a8];
  StringTable strings;
};
extern InternString *FUN_141a06740(StringTable *, lua_State *, const char *,
                                   size_t, unsigned);
struct lua_State {
  char threadState[16];
  GlobalState *global;
};
inline void mix(unsigned &a, unsigned &b, unsigned &c, const unsigned char *p) {
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  a += w[0];
  b += w[1];
  c += w[2];
  a -= c;
  a ^= _rotl(c, 4);
  c += b;
  b -= a;
  b ^= _rotl(a, 6);
  a += c;
  c -= b;
  c ^= _rotl(b, 8);
  b += a;
  a -= c;
  a ^= _rotl(c, 16);
  c += b;
  b -= a;
  b ^= _rotr(a, 13);
  a += c;
  c -= b;
  c ^= _rotl(b, 4);
  b += a;
}
__forceinline unsigned hashString(const char *s, size_t length) {
  const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
  unsigned a, b, c;
  a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
  size_t remaining = length < 31 ? length : 31;
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  switch (remaining) {
  case 12:
    c += w[2];
    b += w[1];
    a += w[0];
    break;
  case 11:
    c += unsigned(p[10]) << 8;
  case 10:
    c += unsigned(p[9]) << 16;
  case 9:
    c += unsigned(p[8]) << 24;
  case 8:
    b += w[1];
    a += w[0];
    break;
  case 7:
    b += unsigned(p[6]) << 8;
  case 6:
    b += unsigned(p[5]) << 16;
  case 5:
    b += unsigned(p[4]) << 24;
  case 4:
    a += w[0];
    break;
  case 3:
    a += unsigned(p[2]) << 8;
  case 2:
    a += unsigned(p[1]) << 16;
  case 1:
    a += unsigned(p[0]) << 24;
    break;
  case 0:
    return c;
  }
  c ^= b;
  c -= _rotl(b, 14);
  a ^= c;
  a -= _rotl(c, 11);
  b ^= a;
  b -= _rotr(a, 7);
  c ^= b;
  c -= _rotl(b, 16);
  a ^= c;
  a -= _rotl(c, 4);
  b ^= a;
  b -= _rotl(a, 14);
  c ^= b;
  c -= _rotr(b, 8);
  return c;
}
// src: PC_PDB_2019 0x141a55a10
InternString *intern_string(lua_State *s, const char *ss, size_t len) {
  StringTable *table = &s->global->strings;
  return FUN_141a06740(table, s, ss, len, hashString(ss, len));
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a55a10

// @f4 0x141a55df0
namespace f4m_141a55df0 {
// src: PC_PDB_2019 0x141a55df0

// The runtime's ldexp, imported.
extern "C" __declspec(dllimport) double __cdecl ldexp(double m, int e);

float ldexp(float m, int e)
{
    return (float)ldexp((double)m, e);
}
}   // namespace f4m_141a55df0

// @f4 0x141a55f20
namespace f4m_141a55f20 {
// A Lua state: the call stack at +0x18, the API stack bounds at +0x48 and +0x58.
struct LuaState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* m_callStack;  // 18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    char* m_apistack;  // 48
    void* unk50;
    char* m_apistack_end;  // 58
};

extern "C" void FUN_141a076a0(void* stack, LuaState* s, int extra);

// Reserves slots on the Lua API stack when the requested top is past its end.
int FUN_141a55f20(LuaState* s, int extra)
{
    if (extra <= 0) return 1;
    long long count = extra;
    if (s->m_apistack + (count << 4) > s->m_apistack_end)
        FUN_141a076a0(&s->m_callStack, s, extra);
    return 1;
}
}   // namespace f4m_141a55f20

// @f4 0x141a55f80
namespace f4m_141a55f80 {
void FUN_141a51610();

void FUN_141a55f80(void)
{
    FUN_141a51610();
    return;
}
}   // namespace f4m_141a55f80

// @f4 0x141a55f90
namespace f4m_141a55f90 {
void FUN_141a51740();

void FUN_141a55f90(void)
{
    FUN_141a51740();
    return;
}
}   // namespace f4m_141a55f90

// @f4 0x141a55fa0
namespace f4m_141a55fa0 {
void FUN_141a517d0();

void FUN_141a55fa0(void)
{
    FUN_141a517d0();
    return;
}
}   // namespace f4m_141a55fa0

// @f4 0x141a55fb0
namespace f4m_141a55fb0 {
void FUN_141a518c0();

void FUN_141a55fb0(void)
{
    FUN_141a518c0();
    return;
}
}   // namespace f4m_141a55fb0

// @f4 0x141a55fc0
namespace f4m_141a55fc0 {
struct UnkObject_141a55fc0 {
    uint8_t unk00[0x48];   
    int64_t unk48;         
    int64_t unk50;         
};

int64_t FUN_141a55fc0(UnkObject_141a55fc0* obj)
{
    return (obj->unk48 - obj->unk50) >> 4;
}
}   // namespace f4m_141a55fc0

// @f4 0x141a55fd0
namespace f4m_141a55fd0 {
void FUN_141a519b0();

void FUN_141a55fd0(void)
{
    FUN_141a519b0();
    return;
}
}   // namespace f4m_141a55fd0

// @f4 0x141a55fe0
namespace f4m_141a55fe0 {
void FUN_141a51a30();

void FUN_141a55fe0(void)
{
    FUN_141a51a30();
    return;
}
}   // namespace f4m_141a55fe0

// @f4 0x141a55ff0
namespace f4m_141a55ff0 {
void FUN_141a51b20();

void FUN_141a55ff0(void)
{
    FUN_141a51b20();
    return;
}
}   // namespace f4m_141a55ff0
