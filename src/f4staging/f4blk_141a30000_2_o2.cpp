// src/f4staging/f4blk_141a30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141a320b0
namespace f4m_141a320b0 {
void FUN_141a320b0(int64_t argument1)
{
  int64_t value1;
  int64_t *value2;

  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x200);
  for (value2 = *(int64_t **)(*(int64_t *)(argument1 + 0x10) + 0x588); value2 != (int64_t *)0x0;
      value2 = (int64_t *)value2[3]) {
    if (*value2 == argument1) {
      *value2 = value1;
    }
  }
  return;
}
}   // namespace f4m_141a320b0

// @f4 0x141a320e0
namespace f4m_141a320e0 {
struct Node_141a320e0
{
    uint64_t flags;                  
    uint8_t unk08[0x30];             
    uint32_t count;                  
    uint32_t unk3c;                  
    Node_141a320e0** items;          
};

void FUN_141a320e0(void* owner, Node_141a320e0* node)
{
    node->flags |= 1;
    for (uint32_t i = 0; i < node->count; ++i)
    {
        node->items[i]->flags |= 1;
        FUN_141a320e0(owner, node->items[i]);
    }
}
}   // namespace f4m_141a320e0

// @f4 0x141a32150
namespace f4m_141a32150 {
extern uint64_t FUN_141a04190(void);
extern void FUN_141a0f9f0(uint64_t, uint64_t, uint64_t);

void FUN_141a32150(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a04190();
  FUN_141a0f9f0((uint64_t)(argument1), (uint64_t)("attempt to index a %s value"), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a32150

// @f4 0x141a32180
namespace f4m_141a32180 {
namespace hkbInternal {

namespace hks {
struct GlobalTable;
}

struct lua_State;
struct HksObject {
    uint64_t type;
    void* value;
};

struct lua_State {
    char reserved[0x10];
    hks::GlobalTable* global;        // +0x10
};

namespace hks {

struct Metatable;

enum Metamethod {
    MM_ADD,
    MM_SUB,
    MM_MUL,
    MM_DIV,
    MM_MOD,
    MM_POW,
    MM_CONCAT,
    MM_EQ,
    MM_LT,
    MM_LE,
    MM_INDEX,
    MM_NEWINDEX,
    MM_CALL
};

struct HashTable {
    HksObject getByString(HksObject key) const;   // 0x141a1baa0
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod event);   // 0x141a07250

HksObject getBinaryHandler(lua_State* s, HksObject op, Metamethod event);

struct GlobalTable {
    char reserved[0x1d0];
    HashTable* strings;              // +0x1d0
    char gap[0x30];
    HksObject typeMetatables[16];    // +0x208
};

struct TableValue {
    char reserved[0x10];
    Metatable* metatable;            // +0x10
};

struct UserDataValue {
    char reserved[0x18];
    Metatable* metatable;            // +0x18
};

struct StructValue {
    char reserved[0x20];
    Metatable* metatable;            // +0x20
};

}   // namespace hks
}   // namespace hkbInternal

template<typename Holder_141a32180>
static inline hkbInternal::hks::Metatable* metaFrom_141a32180(hkbInternal::HksObject value)
{
    const __m128 raw = _mm_load_ps(reinterpret_cast<const float*>(&value));
    return reinterpret_cast<Holder_141a32180*>(reinterpret_cast<void*>(
        _mm_cvtsi128_si64(_mm_srli_si128(_mm_castps_si128(raw), 8))))->metatable;
}
template<int Slot_141a32180>
static inline hkbInternal::hks::Metatable* metaSlot_141a32180(hkbInternal::HksObject value)
{
    const __m128 raw = _mm_loadu_ps(reinterpret_cast<const float*>(&value));
    return reinterpret_cast<hkbInternal::hks::Metatable*>(reinterpret_cast<void*>(
        _mm_cvtsi128_si64(_mm_srli_si128(_mm_castps_si128(raw), 8))));
}
extern unsigned __int64 DAT_145b0a498;
extern void* DAT_145b0a4a0;

// src: PC_PDB_2019 0x141a32180
hkbInternal::HksObject hkbInternal::hks::getBinaryHandler(lua_State* s, HksObject op, Metamethod event)
{
    HksObject result;
    Metatable* mt;

    const __m128 raw = _mm_loadu_ps(reinterpret_cast<const float*>(&op));
    const __m128i bits = _mm_castps_si128(raw);
    const int type = _mm_cvtsi128_si32(bits) & 0xf;
    switch (type) {
    case 5:
        mt = metaFrom_141a32180<hkbInternal::hks::TableValue>(op);
        break;
    case 7:
        mt = metaFrom_141a32180<hkbInternal::hks::UserDataValue>(op);
        break;
    case 0xc:
        mt = metaFrom_141a32180<hkbInternal::hks::StructValue>(op);
        break;
    default: {
        GlobalTable* global = s->global;
        HksObject* metatables = global->typeMetatables;
        HksObject found;
        HksObject key = metatables[type + 27];
        found = global->strings->getByString(key);
        void* pointer = found.value;
        if ((static_cast<uint32_t>(found.type) & 0xf) == 0) {
            pointer = 0;
        } else if ((static_cast<uint32_t>(found.type) & 0xf) == 0xc) {
            pointer = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(pointer) | 1);
        }
        mt = reinterpret_cast<Metatable*>(pointer);
        break;
    }
    }

    if (!mt) {
        result.type = DAT_145b0a498;
        result.value = DAT_145b0a4a0;
    } else {
        result = HKS_METATABLE_GET(s, mt, event);
    }
    return result;
}
}   // namespace f4m_141a32180

// @f4 0x141a32290
namespace f4m_141a32290 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a32290
void identifyLeaders(int numInstructions, const uint32_t* instructions, uint32_t* iProperties)
{
    for (int i = 0; i < numInstructions; ++i)
        iProperties[i] = 0;

    for (int index = 0, pc = 0; index < numInstructions; ++pc, ++index) // Q14: Keep a separate 32-bit bytecode index.
    {
        const uint8_t opcode = static_cast<uint8_t>(instructions[index] >> 25); // Q14: Keep the opcode mask in the dispatch.
        switch (opcode & 0x7f)
        {
        case 13:
            if (((instructions[index] >> 8) & 0xff) != 0)
            {
                iProperties[index + 1] = 1;
                iProperties[index + 2] = 1;
            }
            break;
        case 1: case 4: case 5: case 14:
        case 56: case 57: case 58: case 59: case 61:
            iProperties[index + 1] = 1;
            iProperties[index + 2] = 1;
            break;
        case 28: case 62: case 63:
        {
            iProperties[index + 1] = 1;
            const int& current = pc; // Q14: Keep the program counter from widening.
            const int encodedOffset = (instructions[index] >> 8) & 0x1ffff;
            iProperties[static_cast<int64_t>(encodedOffset) + current - 0xfffe] = 1;
            break;
        }
        }
    }
}

}
}
}   // namespace f4m_141a32290

// @f4 0x141a323b0
namespace f4m_141a323b0 {
// addr: 0x141a323b0
// src: reasoned from the disassembly with address-suffixed stand-in types

struct Comparable_141a323b0
{
    virtual uint64_t unk00();
    virtual uint64_t unk08();
    virtual uint64_t unk10();
    virtual uint64_t unk18();
    virtual uint64_t getKey();
};

struct RefWrapper_141a323b0
{
    Comparable_141a323b0* object;
};

uint32_t FUN_141a323b0(RefWrapper_141a323b0* a, RefWrapper_141a323b0* b)
{
    Comparable_141a323b0* objA = b ? a->object : a->object;
    uint64_t keyB = b->object->getKey();
    return (uint32_t)(keyB - objA->getKey());
}
}   // namespace f4m_141a323b0

// @f4 0x141a323f0
namespace f4m_141a323f0 {
// src: PC_PDB_2019 0x141a323f0
// Reads the requested number of bytes into the destination, refilling the
// read buffer through the stream when it runs out.

typedef unsigned __int64 UPInt;

extern "C" void* __cdecl memcpy(void* apDestination, const void* apSource, size_t auiSize);

namespace hkbInternal
{
namespace hks
{
    class Serializer
    {
    public:
        void read(void* destination, UPInt numBytes);
    private:
        void renewReadBuffer(void);
    public:
    private:
        char m_pad0[0x30];
        const char* m_buffer;      // 0x30
        UPInt m_bufferSize;        // 0x38
        UPInt m_bufferPos;         // 0x40
    };
}
}

void hkbInternal::hks::Serializer::read(void* destination, UPInt numBytes)
{
    UPInt uiPos = m_bufferPos;
    if (uiPos + numBytes <= m_bufferSize)
    {
        m_bufferPos = uiPos + numBytes;
        ::memcpy(destination, m_buffer + uiPos, numBytes);
        return;
    }

    UPInt uiDone = 0;
    do
    {
        if (m_bufferPos == m_bufferSize)
            renewReadBuffer();

        UPInt uiAvailable = m_bufferSize - m_bufferPos;
        if (numBytes < uiAvailable)
            uiAvailable = numBytes;

        uiDone += uiAvailable;
        ::memcpy(destination, m_buffer + m_bufferPos, uiDone);
        m_bufferPos += uiDone;
        destination = (char*)destination + uiDone;
    } while (uiDone < numBytes);
}
}   // namespace f4m_141a323f0

// @f4 0x141a324a0
namespace f4m_141a324a0 {
namespace hkbInternal { namespace hks { class Serializer { public: const char* nextCharacter(); }; }}

const char* FUN_141a324a0(void*, hkbInternal::hks::Serializer* input, size_t* length)
{
    *length = 1;
    return input->nextCharacter();
}
}   // namespace f4m_141a324a0

// @f4 0x141a324c0
namespace f4m_141a324c0 {
// src: PC_PDB_2019 0x141a324c0
namespace hkbInternal { namespace hks {
class Serializer {
public:
    void* m_state; void* m_reader; void* m_writer; void* m_readerData; void* m_writerData;
    unsigned long long m_reference;
    const char* m_buffer;
    unsigned long long m_bufferSize;
    unsigned long long m_bufferPos;
    const char* nextCharacter();
private:
    void renewReadBuffer();
};
const char* Serializer::nextCharacter() {
    if (m_bufferPos == m_bufferSize) renewReadBuffer();
    return m_buffer + m_bufferPos++;
}
}}
}   // namespace f4m_141a324c0

// @f4 0x141a32500
namespace f4m_141a32500 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void FUN_141a0f9f0(uint64_t, uint64_t);

void FUN_141a32500(uint64_t *argument1)
{
  int64_t value1;

  value1 = ((Callback3R)(argument1[1]))((uint64_t)(*argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1 + 7));
  argument1[8] = 0;
  argument1[6] = value1;
  if (value1 == 0) {
    FUN_141a0f9f0((uint64_t)(*argument1), (uint64_t)("Error reading from buffer"));
    return;
  }
  return;
}
}   // namespace f4m_141a32500

// @f4 0x141a32550
namespace f4m_141a32550 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a0f9f0(uint64_t, uint64_t);

void FUN_141a32550(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  int value1;

  value1 = (int32_t)(((Callback4R)(argument1[2]))((uint64_t)(*argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1[4])));
  if (value1 == 0) {
    return;
  }
  FUN_141a0f9f0((uint64_t)(*argument1), (uint64_t)("Error writing to file"));
  return;
}
}   // namespace f4m_141a32550

// @f4 0x141a32590
namespace f4m_141a32590 {
namespace hkbInternal {
namespace hks {
struct cclosure;
class HashTable;
} // namespace hks
union HksValue {
  hks::cclosure *cClosure;
  hks::HashTable *table;
  void *ptr;
  float number;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
struct HksGlobal {
  char collectorAndCompilerState[456];
  HksObject m_registry;
};
struct cclosure {
  char chunkHeader[16];
  void *m_function;
  HashTable *m_env;
  short m_numUpvalues, m_flags;
  const void *m_name;
  HksObject m_upvalues[1];
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
struct lua_State {
  char chunkHeader[16];
  hks::HksGlobal *m_global;
  char m_callStack[48];
  hks::ApiStack m_apistack;
  void *pending;
  HksObject globals, m_cEnv;
};
void hksi_luaL_checkstack(lua_State *, int, const char *);
int hksi_luaL_error(lua_State *, const char *, ...);
void hksi_lua_call(lua_State *, int, int);
HksObject hks_obj_gettable(lua_State *, HksObject table, const HksObject *key);

// @f4-second-body 0x141a518c0
void hksi_lua_gettable(lua_State *s, int index) {
  const int registryIndex = -10000, environmentIndex = -10001,
            globalsIndex = -10002;
  const HksObject *table;
  if (index > registryIndex) {
    table =
        index > 0 ? s->m_apistack.base + index - 1 : s->m_apistack.top + index;
  } else if (index == registryIndex) {
    table = &s->m_global->m_registry;
  } else if (index == globalsIndex) {
    table = &s->globals;
  } else {
    if (index == environmentIndex) {
      s->m_cEnv.v.table = s->m_apistack.base[-1].v.cClosure->m_env;
      s->m_cEnv.t = 5;
      table = &s->m_cEnv;
    } else {
      table = &s->m_apistack.base[-1]
                   .v.cClosure->m_upvalues[globalsIndex - 1 - index];
    }
  }
  s->m_apistack.top[-1] = hks_obj_gettable(s, *table, s->m_apistack.top - 1);
}

namespace hks {
class Serializer {
  lua_State *m_state;
  void *m_reader, *m_writer, *m_readerData, *m_writerData;
  size_t m_reference;
  const char *m_buffer;
  size_t m_bufferSize, m_bufferPos;
  void read(void *, size_t);
  int readInt();
  void unpersistNext();
  void unpersistReference();
  void unpersistNil();
  void unpersistBoolean();
  void unpersistLightUserData();
  void unpersistNumber();
  void unpersistString();
  void unpersistTable();
  void unpersistFunction();
  void unpersistUserdata();
  void unpersistThread();
};

// src: PC_PDB_2019 0x141a32590
void Serializer::unpersistNext() {
  int tag;
  size_t pos = m_bufferPos;
  if (pos + sizeof(tag) <= m_bufferSize) {
    m_bufferPos = pos + sizeof(tag);
    memcpy(&tag, m_buffer + pos, sizeof(tag));
  } else {
    int value;
    read(&value, sizeof(value));
    tag = value;
  }
  hksi_luaL_checkstack(m_state, 5, 0);
  switch (tag) {
  case 14:
    return unpersistReference();
  case 15:
    unpersistNext();
    hksi_lua_gettable(m_state, 1);
    return;
  case 16:
    unpersistNext();
    readInt();
    return hksi_lua_call(m_state, 0, 1);
  case 0:
    return unpersistNil();
  case 1:
    return unpersistBoolean();
  case 2:
    return unpersistLightUserData();
  case 3:
    return unpersistNumber();
  case 4:
    return unpersistString();
  case 5:
    return unpersistTable();
  case 6:
    return unpersistFunction();
  case 7:
    return unpersistUserdata();
  case 8:
    return unpersistThread();
  default:
    hksi_luaL_error(m_state, "Error parsing file");
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a32590

// @f4 0x141a32790
namespace f4m_141a32790 {
void FUN_141a32790(int64_t *argument1)
{
  int64_t value1;
  uint32_t *value2;

  value1 = *argument1;
  value2 = *(uint32_t **)(value1 + 0x48);
  *value2 = 0;
  *(uint32_t **)(value1 + 0x48) = value2 + 4;
  return;
}
}   // namespace f4m_141a32790

// @f4 0x141a327b0
namespace f4m_141a327b0 {
// src: PC_PDB_2019 0x141a327b0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* top; };
namespace hks {
class Serializer {
public:
  lua_State* m_state;
  char pad[0x28];
  char* m_base;
  unsigned long long m_end;
  unsigned long long m_pos;
  void unpersistBoolean();
private:
  void read(void* p, unsigned long long n);
};
void Serializer::unpersistBoolean()
{
  int v;
  unsigned long long pos = m_pos;
  if (pos + 4 <= m_end) {
    m_pos = pos + 4;
    v = *(int*)(m_base + pos);
  } else {
    int tmp;
    read(&tmp, 4);
    v = tmp;
  }
  lua_State* L = m_state;
  HksObject* t = L->top;
  *(int*)&t->v = (v != 0);
  t->t = 1;
  L->top = t + 1;
}
}
}
}   // namespace f4m_141a327b0

// @f4 0x141a32820
namespace f4m_141a32820 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void FUN_141a323f0(void*, void*, int);

void* FUN_141a32820(Object* apArg1)
{
    void* tmp;
    FUN_141a323f0(apArg1, &tmp, 8);
    Object2* value = apArg1->m0;
    Object3* value2 = apArg1->m0->m48;
    apArg1->m0->m48->m8 = tmp;
    value2->m0 = 2;
    value->m48 = (Object3*)&value2->m10;
    return &value2->m10;
}
}   // namespace f4m_141a32820

// @f4 0x141a32870
namespace f4m_141a32870 {
// src: PC_PDB_2019 0x141a32870
namespace hkbInternal {
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
namespace hks {
class Serializer {
public:
    lua_State* m_state;
    char pad[0x40];
private:
    void read(void* buf, unsigned long long size);
public:
    void unpersistNumber();
};
void Serializer::unpersistNumber() {
    float v;
    read(&v, 4);
    lua_State* L = m_state;
    float n = v;
    TValue* t = L->top;
    t->type = 3;
    t->n = n;
    L->top = t + 1;
}
}}
}   // namespace f4m_141a32870

// @f4 0x141a328c0
namespace f4m_141a328c0 {
namespace hkbInternal {
struct lua_State;
struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};
void luaL_addsize(luaL_Buffer* B, size_t n);
void hksi_luaL_buffinit(lua_State* L, luaL_Buffer* B);
char* hksi_luaL_prepbuffer(luaL_Buffer* B);
void hksi_luaL_pushresult(luaL_Buffer* B);

namespace hks {
class Serializer {
private:
    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void unpersistString();
    void createUnpersistReference();
    void read(void* dst, unsigned __int64 n);
    unsigned __int64 readSize()
    {
        unsigned __int64 v;
        unsigned __int64 pos = m_bufferPos;
        unsigned __int64 end = pos + sizeof(v);
        if (end <= m_bufferSize) {
            m_bufferPos = end;
            v = *(const unsigned __int64*)(m_buffer + pos);
        } else {
            read(&v, sizeof(v));
        }
        return v;
    }
};

// src: PC_PDB_2019 0x141a328c0
void Serializer::unpersistString()
{
    luaL_Buffer buffer;
    unsigned __int64 len = readSize();
    hksi_luaL_buffinit(m_state, &buffer);
    for (unsigned __int64 i = 0; i < len; i += 512) {
        char* dst = hksi_luaL_prepbuffer(&buffer);
        unsigned __int64 n = len - i;
        if (n > 512)
            n = 512;
        read(dst, n);
        luaL_addsize(&buffer, n);
    }
    hksi_luaL_pushresult(&buffer);
    createUnpersistReference();
}
}
}
}   // namespace f4m_141a328c0

// @f4 0x141a329a0
namespace f4m_141a329a0 {
namespace hkbInternal {

struct lua_State;
struct HksObject;

void __cdecl hksi_lua_createtable(lua_State* state, int narr, int nrec);
int __cdecl hks_obj_setmetatable(lua_State* state, const HksObject* object, const HksObject* table);
void __cdecl hks_obj_rawset(lua_State* state, const HksObject* table, const HksObject* key, const HksObject* value);

struct HksObject {
    unsigned int m_tag;
    unsigned char m_padding[12];
};

struct lua_State {
    unsigned char m_padding[0x48];
    uint64_t m_top;
    uint64_t m_stack;
};

namespace hks {

// The script serializer reads a persisted table and restores its entries onto the Lua stack.
class Serializer {
public:
    void unpersistTable();  // src: PC_PDB_2019 0x141a329a0

private:
    uint64_t readKsSize() {
        const uint64_t pos = m_bufferPos;
        const uint64_t end = pos + sizeof(uint64_t);
        if (end <= m_bufferSize) {
            m_bufferPos = end;
            return *reinterpret_cast<const uint64_t*>(m_buffer + pos);
        } else {
            uint64_t value;
            read(&value, sizeof(value));
            return value;
        }
    }

    void read(void* dst, uint64_t size);
    void unpersistNext();
    void createUnpersistReference();

    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    uint64_t m_reference;
    const char* m_buffer;
    uint64_t m_bufferSize;
    uint64_t m_bufferPos;
};

void Serializer::unpersistTable()
{
    uint64_t arraySize = readKsSize();
    uint64_t recordSize = readKsSize();
    hksi_lua_createtable(m_state, (int)recordSize, (int)arraySize);

    createUnpersistReference();
    unpersistNext();

    lua_State* state = m_state;
    uint64_t top = state->m_top;
    if (top - 0x20 >= state->m_stack) {
        hks_obj_setmetatable(state,
                             reinterpret_cast<const HksObject*>(top - 0x20),
                             reinterpret_cast<const HksObject*>(top - 0x10));
        state->m_top -= 0x10;
    }

    for (;;) {
        unpersistNext();
        lua_State* cur = m_state;
        uint64_t curTop = cur->m_top;
        HksObject* key = reinterpret_cast<HksObject*>(curTop - 0x10);
        if (reinterpret_cast<uint64_t>(key) >= cur->m_stack && (key->m_tag & 0xf) == 0) {
            cur->m_top -= 0x10;
            break;
        }
        unpersistNext();
        lua_State* cur2 = m_state;
        uint64_t t2 = cur2->m_top;
        hks_obj_rawset(cur2,
                       reinterpret_cast<const HksObject*>(t2 - 0x30),
                       reinterpret_cast<const HksObject*>(t2 - 0x20),
                       reinterpret_cast<const HksObject*>(t2 - 0x10));
        cur2->m_top -= 0x20;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a329a0

// @f4 0x141a32ab0
namespace f4m_141a32ab0 {
namespace hkbInternal
{
    struct lua_State;
    struct HksCompilerSettings;
    struct HksGlobal;

    namespace hks
    {
        class Serializer
        {
        public:
            lua_State* m_state;
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;

            unsigned int readUInt()
            {
                unsigned __int64 pos = m_bufferPos;
                unsigned __int64 nextPos = pos + 4;
                if (nextPos <= m_bufferSize)
                {
                    m_bufferPos = nextPos;
                    return *(const unsigned int*)(m_buffer + pos);
                }
                unsigned int value;
                read(&value, 4);
                return value;
            }

            void unpersistReference();
            void createUnpersistReference();
            void unpersistMethod();

        private:
            void read(void* data, unsigned __int64 size);
        };
    }

    struct HksCompilerSettings
    {
        int m_emitStructCode;
        const char** m_stripNames;
        int m_emitGlobalMemoization;
        int _m_isHksGlobalMemoTestingMode;
        int m_bytecodeSharingFormat;
        int m_enableIntLiterals;
        int (*m_debugMap)(const char*, int);
    };

    struct lua_State
    {
        char pad00[0x10];
        HksGlobal* m_global;
    };

    struct HksGlobal
    {
        char pad000[0x1c0];
        int m_bytecodeSharingMode;
        char pad1c4[0x394];
        HksCompilerSettings m_compilerSettings;
    };

    int hksi_hks_load(
        lua_State* state,
        const HksCompilerSettings& settings,
        const char* (*reader)(lua_State*, void*, unsigned __int64*),
        void* readerData,
        const char* chunkName);

    int hksi_luaL_error(lua_State* state, const char* format, ...);
}

extern "C" const char* FUN_141a324a0(hkbInternal::lua_State* state, void* data, unsigned __int64* size);

// src: PC_PDB_2019 0x141a32ab0
void hkbInternal::hks::Serializer::unpersistMethod()
{
    unsigned int methodType = readUInt();

    if (methodType == 14)
    {
        unpersistReference();
    }
    else
    {
        HksCompilerSettings compilerSettings = m_state->m_global->m_compilerSettings;
        if (m_state->m_global->m_bytecodeSharingMode != 0)
            compilerSettings.m_bytecodeSharingFormat = 2;

        if (hksi_hks_load(m_state, compilerSettings, FUN_141a324a0, this, "HksReload") != 0)
            hksi_luaL_error(m_state, "Error reloading function");

        createUnpersistReference();
    }
}
}   // namespace f4m_141a32ab0

// @f4 0x141a32bb0
namespace f4m_141a32bb0 {
namespace hkbInternal
{
    namespace hks
    {
        struct HksClosure;
    }

    // src: PC_PDB_2019 (hkbInternal::HksObject: type tag + value)
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct hks::HksClosure* closure;
        } v;
    };

    namespace hks
    {
        struct HashTable;
        struct HksClosure;
        class UpValue;

        // src: PC_PDB_2019 (hks::Method, reduced)
        struct Method;

        // The function prototype object on the stack (reduced: its method)
        struct MethodHolder
        {
            char pad00[0x10];
            Method* m_method;    // 10
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };
    }

    struct lua_State
    {
        char pad00[0x48];
        hks::ApiStack m_apistack;   // 48
        char pad58[0x18];
        HksObject globals;          // 70
    };

    int hks_obj_setfenv(lua_State* s, const HksObject* obj, const HksObject* env);

    namespace hks
    {
        HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* env);

        // src: PC_PDB_2019 (hkbInternal::hks::Serializer)
        class Serializer
        {
        public:
            void unpersistFunction();

        private:
            void unpersistMethod();
            void unpersistNext();
            void createUnpersistReference();
            UpValue* unpersistUpValue(HksClosure* closure, int index, lua_State* thread);
            void read(void* buffer, unsigned __int64 size);

            template <class T>
            T readValue()
            {
                T value;
                unsigned __int64 pos = m_bufferPos;
                if (pos + sizeof(T) <= m_bufferSize)
                {
                    m_bufferPos = pos + sizeof(T);
                    value = *(const T*)(m_buffer + pos);
                }
                else
                {
                    read(&value, sizeof(T));
                }
                return value;
            }

            lua_State* m_state;                 // 00
            void* m_reader;                     // 08
            void* m_writer;                     // 10
            void* m_readerData;                 // 18
            void* m_writerData;                 // 20
            unsigned __int64 m_reference;       // 28
            const char* m_buffer;               // 30
            unsigned __int64 m_bufferSize;      // 38
            unsigned __int64 m_bufferPos;       // 40
        };

        // src: PC_PDB_2019 0x141a32bb0
        void Serializer::unpersistFunction()
        {
            unpersistMethod();
            HksClosure* closure = createHksClosure(m_state,
                ((MethodHolder*)m_state->m_apistack.top[-1].v.ptr)->m_method, (HashTable*)m_state->globals.v.ptr);
            {
                lua_State* s = m_state;
                HksObject obj;
                obj.t = 9;
                obj.v.closure = closure;
                HksObject* top = s->m_apistack.top;
                *top = obj;
                s->m_apistack.top = top + 1;
            }
            {
                lua_State* s = m_state;
                HksObject* top = s->m_apistack.top;
                HksObject* p = top - 2;
                p[0] = p[1];
                p[1] = p[2];
                s->m_apistack.top = top - 1;
            }
            createUnpersistReference();
            unpersistNext();
            {
                lua_State* s = m_state;
                const HksObject* o = s->m_apistack.top - 1;
                if (o >= s->m_apistack.base && (o->t & 0xf) == 0)
                {
                    m_state->m_apistack.top -= 1;
                    lua_State* s2 = m_state;
                    HksObject* top = s2->m_apistack.top;
                    *top = s2->globals;
                    s2->m_apistack.top = top + 1;
                }
            }
            {
                lua_State* s = m_state;
                HksObject* top = s->m_apistack.top;
                if (top - 2 >= s->m_apistack.base)
                    hks_obj_setfenv(s, top - 2, top - 1);
                s->m_apistack.top -= 1;
            }
            HksClosure* func = m_state->m_apistack.top[-1].v.closure;
            int nups = readValue<int>();
            for (int i = 0; i < nups; i++)
                unpersistUpValue(func, i, 0);
        }
    }
}
}   // namespace f4m_141a32bb0

// @f4 0x141a32d30
namespace f4m_141a32d30 {
namespace hkbInternal {

struct HksObject { uint64_t type; uint64_t value; };

struct lua_State
{
    char pad[0x48];
    HksObject* top;             // 0x48
    HksObject* stack;           // 0x50
};

void* hksi_lua_newuserdata(lua_State* L, uint64_t size);
int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* metatable);

namespace hks {

class Serializer
{
public:
    void unpersistUserdata();

private:
    void read(void* dest, uint64_t size);
    void unpersistNext();
    void createUnpersistReference();

    lua_State* m_state;         // 0x00
    void* m_reader;             // 0x08
    void* m_writer;             // 0x10
    void* m_readerData;         // 0x18
    void* m_writerData;         // 0x20
    uint64_t m_reference;       // 0x28
    const char* m_buffer;       // 0x30
    uint64_t m_bufferSize;      // 0x38
    uint64_t m_bufferPos;       // 0x40
};

// src: PC_PDB_2019 0x141a32d30
void Serializer::unpersistUserdata()
{
    uint64_t size;
    if (m_bufferPos + sizeof(size) <= m_bufferSize)
    {
        uint64_t pos = m_bufferPos;
        m_bufferPos += sizeof(size);
        size = *(const uint64_t*)(m_buffer + pos);
    }
    else
    {
        uint64_t tmp;
        read(&tmp, sizeof(tmp));
        size = tmp;
    }
    void* data = hksi_lua_newuserdata(m_state, size);
    createUnpersistReference();
    read(data, size);
    unpersistNext();
    lua_State* L = m_state;
    HksObject* top = L->top;
    if (top - 2 >= L->stack)
    {
        hks_obj_setmetatable(L, top - 2, top - 1);
        L->top -= 1;
    }
}

}
}
}   // namespace f4m_141a32d30

// @f4 0x141a32de0
namespace f4m_141a32de0 {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    lua_State* hksi_lua_newthread(lua_State* s);
    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* len);
    void hksi_hks_setname(lua_State* s, const char* name);
    void hksi_luaL_checkstack(lua_State* s, int size, const char* msg);

    namespace hks
    {
        enum
        {
            TLIGHTUSERDATA = 2,
            TUSERDATA = 7,
            TYPE_MASK = 0xf
        };

        struct Method
        {
            uint8_t pad00[0x20];
            const hksInstruction* m_code;
        };

        struct HksClosure
        {
            uint8_t pad00[0x10];
            Method* m_method;
        };

        class UpValue
        {
        public:
            uint8_t pad00[0x20];
            HksObject* m_storage;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        class CallStack
        {
        public:
            struct ActivationRecord
            {
                HksObject* m_base;
                const hksInstruction* m_returnAddress;
                short m_tailCallDepth;
                short m_numVarargs;
                int m_numExpectedReturns;
            };

            void growApiStack(lua_State* s, int newSize);
            HksClosure* FUN_141a07ba0(lua_State* s, int level);

            ActivationRecord* push(lua_State* s)
            {
                ActivationRecord* record = m_current + 1;
                if (record == m_lastrecord)
                {
                    grow(s);
                    record = m_current + 1;
                }
                m_current = record;
                return record;
            }

        private:
            void grow(lua_State* s);

            ActivationRecord* m_records;
            ActivationRecord* m_lastrecord;
            ActivationRecord* m_current;
            const hksInstruction* m_current_lua_pc;
            const hksInstruction* m_hook_return_addr;
            int m_hook_level;
        };
    }

    struct lua_State
    {
        uint8_t pad00[0x10];
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
        uint8_t pad68[0x98 - 0x68];
        int m_field98;
        uint8_t pad9c[0xc0 - 0x9c];
        int m_fieldc0;
        int m_fieldc4;
    };

    namespace hks
    {
        // The data of the userdata on top of the stack, or null.
        inline void* ToUserData(lua_State* s)
        {
            HksObject* object = s->m_apistack.top - 1;
            if (object < s->m_apistack.base)
                return 0;
            unsigned int type = object->t & TYPE_MASK;
            if (type == TUSERDATA)
                return static_cast<char*>(object->v) + 0x20;
            if (type == TLIGHTUSERDATA)
                return object->v;
            return 0;
        }

        class Serializer
        {
        public:
            void unpersistThread();

        private:
            void createUnpersistReference();
            void unpersistNext();
            UpValue* unpersistUpValue(HksClosure* closure, int index, lua_State* thread);
            void read(void* buffer, size_t size);

            template <class T>
            T readValue()
            {
                size_t position = m_bufferPos;
                size_t next = position + sizeof(T);
                if (next <= m_bufferSize)
                {
                    m_bufferPos = next;
                    return *reinterpret_cast<const T*>(m_buffer + position);
                }
                T value;
                read(&value, sizeof(T));
                return value;
            }

            template <class T>
            void skip()
            {
                size_t next = m_bufferPos + sizeof(T);
                if (next <= m_bufferSize)
                {
                    m_bufferPos = next;
                    return;
                }
                T value;
                read(&value, sizeof(T));
            }

            lua_State* m_state;
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            size_t m_reference;
            const char* m_buffer;
            size_t m_bufferSize;
            size_t m_bufferPos;
        };
    }
}

// src: PC_PDB_2019 0x141a32de0
// Restores a coroutine: its name, status, stack values, call frames and open upvalues.
void hkbInternal::hks::Serializer::unpersistThread()
{
    lua_State* thread = hksi_lua_newthread(m_state);
    createUnpersistReference();

    unpersistNext();
    HksObject* name = m_state->m_apistack.top - 1;
    hksi_hks_setname(thread, name < m_state->m_apistack.base ? 0 : hks_obj_tolstring(m_state, name, 0));
    --m_state->m_apistack.top;

    read(&thread->m_fieldc0, sizeof(int));
    read(&thread->m_fieldc4, sizeof(int));
    read(&thread->m_field98, sizeof(int));

    // The stack values, moved over to the thread.
    size_t numValues = readValue<size_t>();
    hksi_luaL_checkstack(m_state, static_cast<int>(numValues), 0);
    for (size_t i = 0; i < numValues; ++i)
        unpersistNext();
    int count = static_cast<int>(numValues);
    if (count > 0 && thread->m_apistack.top + count > thread->m_apistack.alloc_top)
        thread->m_callStack.growApiStack(thread, count);
    lua_State* from = m_state;
    if (from != thread)
    {
        HksObject* source = from->m_apistack.top - count;
        HksObject* destination = thread->m_apistack.top;
        for (__int64 i = count; i; --i)
            *destination++ = *source++;
        thread->m_apistack.top += count;
        from->m_apistack.top -= count;
    }
    thread->m_apistack.base = thread->m_apistack.top - readValue<int>();

    // The call frames.
    int numRecords = readValue<int>();
    for (int i = 0; i < numRecords; ++i)
    {
        CallStack::ActivationRecord* record = thread->m_callStack.push(thread);
        int baseIndex = readValue<int>();
        int pcIndex = readValue<int>();
        read(&record->m_tailCallDepth, sizeof(short));
        read(&record->m_numVarargs, sizeof(short));
        read(&record->m_numExpectedReturns, sizeof(int));
        record->m_base = thread->m_apistack.bottom + baseIndex;
        if (pcIndex == -1)
            record->m_returnAddress = 0;
        else
            record->m_returnAddress =
                thread->m_callStack.FUN_141a07ba0(thread, i - 1)->m_method->m_code + pcIndex;
    }
    skip<int>();

    // The open upvalues.
    int numUpValues = readValue<int>();
    for (int i = 0; i < numUpValues; ++i)
    {
        UpValue* upValue = unpersistUpValue(0, 0, thread);
        unpersistNext();
        size_t offset = reinterpret_cast<size_t>(ToUserData(m_state));
        upValue->m_storage = thread->m_apistack.bottom + offset;
        --m_state->m_apistack.top;
    }
    skip<int>();
}
}   // namespace f4m_141a32de0
