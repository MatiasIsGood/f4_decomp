// src/f4staging/f4blk_141a30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include <string.h>

// @f4 0x141a33220
namespace f4m_141a33220 {
namespace hkbInternal
{
	struct HksObject { uint64_t t; uint64_t v; };

	struct lua_State
	{
		uint8_t unk00[0x48];
		HksObject* m_top;       // 48
		struct Global { uint8_t unk00[0x10]; HksObject m_registry; }* m_global;  // 50
	};

	void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* res);

	namespace hks
	{
		class Serializer
		{
		public:
			void unpersistReference();
		private:
			void read(void* dst, size_t size);
			template <class T> T read()
			{
				T value;
				size_t newPos = m_pos + sizeof(T);
				if (newPos <= m_size) {
					size_t pos = m_pos;
					m_pos = newPos;
					value = *reinterpret_cast<const T*>(m_buffer + pos);
				} else {
					read(&value, sizeof(T));
				}
				return value;
			}

			lua_State* m_state;     // 00
			uint8_t unk08[0x28];
			const char* m_buffer;   // 30
			size_t m_size;          // 38
			size_t m_pos;           // 40
		};

		// src: PC_PDB_2019 0x141a33220
		void Serializer::unpersistReference()
		{
			int ref = static_cast<int>(read<int64_t>());
			lua_State* s = m_state;
			HksObject* top = s->m_top;
			hks_obj_rawgeti(s, &s->m_global->m_registry, ref, top);
			s->m_top = top + 1;
		}
	}
}
}   // namespace f4m_141a33220

// @f4 0x141a332a0
#pragma push_macro("hksi_lua_pop")
namespace f4m_141a332a0 {
namespace hkbInternal {
struct lua_State;
struct HksObject {
  unsigned t;
  union {
    void *pointer;
    size_t integer;
  } v;
};
namespace hks {
class GenericChunkHeader {
public:
  size_t mark, gcLink;
};
class UpValue : public GenericChunkHeader {
public:
  HksObject m_storage;
  HksObject *loc;
  UpValue *m_next;
};
struct UserData {
  char header[32];
  char m_data[8];
};
struct HksClosure : public GenericChunkHeader {
  char closureData[0x28];
  UpValue *m_upvalues[1];
};
struct GarbageCollector {
  char collectionSettings[0x60];
  int m_phase;
  void writeBarrier(const GenericChunkHeader *, const HksObject *);
};
struct GlobalState {
  char memory[0x58];
  GarbageCollector collector;
};
} // namespace hks
struct lua_State : public hks::GenericChunkHeader {
  hks::GlobalState *m_global;
  char callStack[0x30];
  HksObject *top, *base, *allocTop, *bottom;
  hks::UpValue *pending;
};
extern void hksi_luaL_checkstack(lua_State *, int, const char *);
extern int hksi_luaL_error(lua_State *, const char *, ...);
inline void hksi_lua_settop(lua_State *L, int idx) {
  if (idx >= 0) {
    while (L->top < L->base + idx) {
      L->top->t = 0;
      ++L->top;
    }
    L->top = L->base + idx;
  } else {
    L->top += idx + 1;
  }
}
#define hksi_lua_pop(L, n) hksi_lua_settop((L), -(n) - 1)
inline void *hksi_lua_touserdata(lua_State *L, int idx) {
  HksObject *o = L->top + idx;
  if (o >= L->base) {
    if ((o->t & 15) == 7)
      return static_cast<hks::UserData *>(o->v.pointer)->m_data;
    if ((o->t & 15) == 2)
      return o->v.pointer;
  }
  return 0;
}
namespace hks {
enum AllocTypes {};
extern void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class Serializer {
  lua_State *m_state;
  void *m_reader;
  void *m_writer;
  void *m_readerData;
  void *m_writerData;
  size_t m_reference;
  char *m_buffer;
  size_t m_bufferSize, m_bufferPos;
  void read(void *, size_t);
  void createUnpersistReference();
  void unpersistNext();
  void unpersistReference();
  UpValue *unpersistUpValue(HksClosure *, int, lua_State *);
  int readTag() {
    if (m_bufferPos + sizeof(int) <= m_bufferSize) {
      size_t pos = m_bufferPos;
      m_bufferPos += sizeof(int);
      return *reinterpret_cast<int *>(m_buffer + pos);
    }
    int tag;
    read(&tag, sizeof(tag));
    return tag;
  }
};
// src: PC_PDB_2019 0x141a332a0
UpValue *Serializer::unpersistUpValue(HksClosure *cl, int upvalueIndex,
                                      lua_State *L) {
  hksi_luaL_checkstack(m_state, 4, 0);
  const int tag = readTag();
  UpValue *up = 0;
  switch (tag) {
  case 18: {
    up = static_cast<UpValue *>(
        getMemoryNoSweep(m_state, sizeof(UpValue), static_cast<AllocTypes>(18)));
    up->m_storage.t = 0;
    up->loc = &up->m_storage;
    up->m_next = 0;
    if (m_state->m_global->collector.m_phase == 1)
      up->mark |= 1;
    if (cl)
      cl->m_upvalues[upvalueIndex] = up;
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
    }
    lua_State *state = m_state;
    HksObject *slot = state->top;
    slot->v.pointer = up;
    slot->t = 2;
    state->top = slot + 1;
    createUnpersistReference();
    --m_state->top;
    unpersistNext();
    HksObject value = m_state->top[-1];
    --m_state->top;
    up->m_storage = value;
    GarbageCollector &gc = m_state->m_global->collector;
    if (gc.m_phase == 1)
      gc.writeBarrier(up, &up->m_storage);
    break;
  }
  case 14: {
    unpersistReference();
    up = static_cast<UpValue *>(hksi_lua_touserdata(m_state, -1));
    hksi_lua_pop(m_state, 1);
    if (cl) {
      cl->m_upvalues[upvalueIndex] = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(cl, up->loc);
    }
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(L, up->loc);
    }
    break;
  }
  default:
    hksi_luaL_error(m_state, "Error parsing file - unexpected tag - %d", tag);
    break;
  }
  return up;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a332a0
#pragma pop_macro("hksi_lua_pop")

// @f4 0x141a334c0
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace f4m_141a334c0 {
namespace hkbInternal
{
struct hksInstruction;

struct HksClosure;

union HksValue
{
    void* pUnknown00; // meaning unknown
    HksClosure* closure; // meaning guessed
    int iUnknown00; // boolean value, meaning guessed
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
class GenericChunkHeader
{
    uintptr_t uiUnknown00; // meaning unknown
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksGlobal
{
    char cUnknown000[0x1c8]; // meaning unknown
    HksObject registry; // meaning guessed
};
class CallStack
{
    struct ActivationRecord;
    ActivationRecord* pUnknown00; // meaning unknown
    ActivationRecord* pUnknown08; // meaning unknown
    ActivationRecord* pUnknown10; // meaning unknown
    const hksInstruction* pUnknown18; // meaning unknown
    const hksInstruction* pUnknown20; // meaning unknown
    int iUnknown28; // meaning unknown
};
struct ApiStack
{
    HksObject* pUnknown00; // top, meaning guessed
    HksObject* pUnknown08; // base, meaning guessed
    HksObject* pUnknown10; // allocated end, meaning guessed
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    void* pUnknown60; // meaning unknown
    void* pUnknown68; // meaning unknown
    HksObject globals; // meaning guessed
    HksObject environment; // scratch for the environment pseudo-index, meaning guessed
};

struct HksClosure : hks::ChunkHeader
{
    void* pUnknown10; // meaning unknown
    void* pUnknown18; // environment table, meaning guessed
    void* pUnknown20; // meaning unknown
    void* pUnknown28; // meaning unknown
    HksObject upvalues[1]; // meaning guessed
};

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

void hksi_luaL_checkstack(lua_State*, int, const char*);
HksObject hks_obj_gettable(lua_State*, HksObject, const HksObject*);
int hksi_luaL_getmetafield(lua_State*, int, const char*);
const char* hksi_lua_typename(lua_State*, int);
int hksi_luaL_error(lua_State*, const char*, ...);
void hksi_lua_call(lua_State*, int, int);

extern "C" const char DAT_142df8e80[];

// @f4-second-body 0x141a540c0
inline int hksi_lua_type(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return -1;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return -1;
        }
        else
            return -1;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    int type = 6;
    int tag = o->t & 15;
    if ((unsigned)(tag - 9) > 1)
        type = tag;
    return type;
}

// @f4-second-body 0x141a51a30
inline int hksi_lua_isboolean(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    return (unsigned char)(o->t & 15) == 1;
}

// @f4-second-body 0x141a51c10
inline int hksi_lua_isfunction(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    if ((unsigned)((o->t & 15) - 9) > 1)
        return 0;
    return 1;
}

// @f4-second-body 0x141a53a50
inline int hksi_lua_toboolean(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    unsigned tag = o->t & 15;
    if (tag == 0)
        return 0;
    if (tag == 1 && o->v.iUnknown00 == 0)
        return 0;
    return 1;
}

// @f4-second-body 0x141a52cf0
inline void hksi_lua_pushvalue(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
            o = s->m_apistack.pUnknown08 + index - 1;
        else
            o = s->m_apistack.pUnknown00 + index;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    HksObject* top = s->m_apistack.pUnknown00;
    *top = *o;
    s->m_apistack.pUnknown00 = top + 1;
}

// @f4-second-body 0x141a518c0
inline void hksi_lua_gettable(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
            o = s->m_apistack.pUnknown08 + index - 1;
        else
            o = s->m_apistack.pUnknown00 + index;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    s->m_apistack.pUnknown00[-1] = hks_obj_gettable(s, *o, s->m_apistack.pUnknown00 - 1);
}

// @f4-second-body 0x141a51e00
inline int hksi_lua_isnil(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    if (o->t & 15)
        return 0;
    return 1;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.pUnknown00 -= count;
}

namespace hks
{
typedef unsigned __int64 function(lua_State*, void*, void*, unsigned __int64);

class Serializer
{
    void persistTop();

    lua_State* m_state;
    function* m_reader;
    function* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistBoolean();
    void persistLightUserData();
    void persistNumber();
    void persistString();
    void persistTable();
    void persistFunction();
    void persistUserdata();
    void persistThread();
    void persistReference(unsigned __int64);
    unsigned __int64 getReference() const;
    void createPersistReference();
};

// src: PC_PDB_2019 0x141a334c0
void Serializer::persistTop()
{
    hksi_luaL_checkstack(m_state, 4, nullptr);
    unsigned __int64 reference = getReference();
    if (reference)
    {
        persistReference(reference);
        return;
    }

    hksi_lua_pushvalue(m_state, -1);
    hksi_lua_gettable(m_state, 1);
    if (hksi_lua_isnil(m_state, -1))
    {
        hksi_lua_pop(m_state, 1);
    }
    else
    {
        int tag = 15;
        write(&tag, 4);
        persistTop();
        hksi_lua_pop(m_state, 1);
        return;
    }

    if (hksi_luaL_getmetafield(m_state, -1, "__persist"))
    {
        int isBoolean = hksi_lua_isboolean(m_state, -1);
        if (isBoolean && !hksi_lua_toboolean(m_state, -1))
        {
            lua_State* state = m_state;
            hksi_luaL_error(state, DAT_142df8e80, hksi_lua_typename(state, hksi_lua_type(state, -2)));
        }
        if (hksi_lua_isfunction(m_state, -1))
        {
            hksi_lua_pushvalue(m_state, -2);
            hksi_lua_call(m_state, 1, 1);
            int tag = 16;
            write(&tag, 4);
            persistTop();
            hksi_lua_pop(m_state, 1);
            tag = 17;
            write(&tag, 4);
            return;
        }
        if (!isBoolean)
        {
            lua_State* state = m_state;
            hksi_luaL_error(state, "Unexpected type (%s) for __persist value.",
                hksi_lua_typename(state, hksi_lua_type(state, -1)));
        }
        hksi_lua_pop(m_state, 1);
    }

    int type = hksi_lua_type(m_state, -1);
    write(&type, 4);

    switch (type)
    {
    case 0:
        return;
    case 1:
        persistBoolean();
        break;
    case 2:
        persistLightUserData();
        break;
    case 3:
        persistNumber();
        break;
    case 4:
        createPersistReference();
        persistString();
        break;
    case 5:
        createPersistReference();
        persistTable();
        break;
    case 6:
        persistFunction();
        break;
    case 7:
        createPersistReference();
        persistUserdata();
        break;
    case 8:
        createPersistReference();
        persistThread();
        break;
    }
}

}
}
}   // namespace f4m_141a334c0
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")

// @f4 0x141a33880
namespace f4m_141a33880 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct HksObject
{
    unsigned int taggedType;
    union
    {
        int boolean;
        void* pointer;
    } value;
};

class Serializer
{
    lua_State* state;
    void persistBoolean();
    void write(const void* data, size_t size);
};

inline int topAsBoolean(const lua_State* state)
{
    const unsigned char* lua = reinterpret_cast<const unsigned char*>(state);
    const HksObject* value = *reinterpret_cast<const HksObject* const*>(lua + 0x48) - 1;
    if (value < *reinterpret_cast<const HksObject* const*>(lua + 0x50))
        return 0;

    const unsigned int type = value->taggedType & 0xf;
    if (type == 0 || (type == 1 && value->value.boolean == 0))
        return 0;
    return 1;
}

// src: local symbol registry
void Serializer::persistBoolean()
{
    const int boolean = topAsBoolean(state);
    write(&boolean, sizeof(boolean));
}
}
}
}   // namespace f4m_141a33880

// @f4 0x141a338d0
namespace f4m_141a338d0 {
struct ScriptValue_141a338d0 {
    uint32_t type;      
    uint32_t unk04;     
    void* payload;      
};

struct ScriptStack_141a338d0 {
    uint8_t unk00[0x48];    
    void* stackTop;         
    void* stackBase;        
};

struct ScriptContext_141a338d0 {
    ScriptStack_141a338d0* stack;   
};

void FUN_141a32550(ScriptContext_141a338d0* context, void** value, uint32_t size);

void FUN_141a338d0(ScriptContext_141a338d0* context)
{
    ScriptStack_141a338d0* stack = context->stack;
    ScriptValue_141a338d0* value = (ScriptValue_141a338d0*)((uint8_t*)stack->stackTop - 0x10);
    void* result;

    if ((uint8_t*)value >= (uint8_t*)stack->stackBase) {
        uint32_t type = value->type & 0xf;
        if (type == 7)
            result = (uint8_t*)value->payload + 0x20;
        else if (type == 2)
            result = value->payload;
        else
            result = 0;
    } else {
        result = 0;
    }

    void* local = result;
    FUN_141a32550(context, &local, 8);
}
}   // namespace f4m_141a338d0

// @f4 0x141a33930
namespace f4m_141a33930 {
struct ScriptContext_141a338d0;

struct Inner_141a33930
{
    uint64_t unk00;   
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
};

struct Outer_141a33930
{
    Inner_141a33930* inner;   
};

float FUN_141a0ace0(Inner_141a33930* inner, uint64_t value);
void FUN_141a32550(ScriptContext_141a338d0*,void**,uint32_t);

void FUN_141a33930(Outer_141a33930* outer)
{
    Inner_141a33930* inner = outer->inner;
    uint64_t adjusted = inner->unk48 - 0x10;
    float value;
    if (adjusted < inner->unk50)
        value = 0.0f;
    else
        value = FUN_141a0ace0(inner, adjusted);
    FUN_141a32550((ScriptContext_141a338d0*)outer, (void**)&value, 4);
}
}   // namespace f4m_141a33930

// @f4 0x141a33980
namespace f4m_141a33980 {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad04;
    void* value;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObject* top;
    HksObject* base;
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned __int64* len);

namespace hks {

class Serializer {
public:
    void persistString();

private:
    void write(const void* data, unsigned __int64 size);

    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a33980
void Serializer::persistString() {
    unsigned __int64 length;
    const char* string;
    HksObject* top = m_state->top - 1;
    if (top < m_state->base) {
        string = 0;
    } else {
        string = hks_obj_tolstring(m_state, top, &length);
    }
    write(&length, sizeof(length));
    write(string, length);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a33980

// @f4 0x141a339f0
namespace f4m_141a339f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?persistTable@Serializer@hks@hkbInternal@@AEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class Serializer;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Serializer
	{
	public:
	private:
		void persistTable();
		void write(void const * source, unsigned __int64 numBytes);
		void persistTop();
	public:
		hkbInternal::lua_State* m_state;
		void* m_reader;
		void* m_writer;
		void* m_readerData;
		void* m_writerData;
		unsigned __int64 m_reference;
		const char* m_buffer;
		unsigned __int64 m_bufferSize;
		unsigned __int64 m_bufferPos;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal {
	int hks_obj_getmetatable(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj, hkbInternal::HksObject * ret);
}
namespace hkbInternal {
	void hks_obj_next(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject * key, hkbInternal::HksObject * retval);
}
inline int hksApiNext(hkbInternal::lua_State* s)
{
    hkbInternal::HksObject* p = s->m_apistack.top;
    hkbInternal::hks_obj_next(s, p - 2, p - 1, p);
    s->m_apistack.top = p + 1;
    if ((p[-1].t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}
void hkbInternal::hks::Serializer::persistTable()
{
    using namespace hkbInternal;
    hks::HashTable* tbl = m_state->m_apistack.top[-1].v.table;
    unsigned __int64 hashSize = tbl->m_mask + 1;
    unsigned __int64 arraySize = tbl->m_arraySize;
    write(&hashSize, 8);
    write(&arraySize, 8);
    lua_State* t = m_state;
    HksObject* top = t->m_apistack.top;
    if (top - 1 >= t->m_apistack.base && hks_obj_getmetatable(t, top - 1, top))
    {
        t->m_apistack.top = top + 1;
    }
    else
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    persistTop();
    m_state->m_apistack.top -= 1;
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    while (hksApiNext(m_state))
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        *q = q[-2];
        u->m_apistack.top = q + 1;
        persistTop();
        m_state->m_apistack.top -= 1;
        persistTop();
        m_state->m_apistack.top -= 1;
    }
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    persistTop();
    m_state->m_apistack.top -= 1;
}
}   // namespace f4m_141a339f0

// @f4 0x141a33b60
namespace f4m_141a33b60 {
struct LuaFunction_141a33b60 {
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
};

struct StackSlot_141a33b60 {
    uint32_t type;                 
    uint32_t unk04;                
    void* value;                   
};

struct State_141a33b60 {
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
    void* unk18;                   
    void* unk20;                   
    void* unk28;                   
    void* unk30;                   
    void* unk38;                   
    void* unk40;                   
    StackSlot_141a33b60* stackTop; 
};

struct Context_141a33b60 {
    State_141a33b60* state;        
    void* unk08;                   
    void* unk10;                   
    void* unk18;                   
    void* unk20;                   
};

extern const char DAT_142df8da8[];

void* FUN_141a34330(Context_141a33b60* context, LuaFunction_141a33b60* function,
                    StackSlot_141a33b60* slot, State_141a33b60* state);
void FUN_141a342e0(Context_141a33b60* context, void* result);
void FUN_141a343d0(Context_141a33b60* context);
void FUN_141a32550(Context_141a33b60* context, uint32_t* code, int count);
int FUN_141a038c0(State_141a33b60* state, void* first, void* second);
void FUN_141a0f9f0(State_141a33b60* state, const char* message);

void FUN_141a33b60(Context_141a33b60* context)
{
    State_141a33b60* state = context->state;
    StackSlot_141a33b60* slot = state->stackTop;
    LuaFunction_141a33b60* function = static_cast<LuaFunction_141a33b60*>(slot[-1].value);
    void* payload = function->unk10;
    slot->type = 2;
    slot->value = payload;
    state->stackTop = slot + 1;

    void* result = FUN_141a34330(context, function, slot, state);
    if (result != 0) {
        context->state->stackTop -= 1;
        FUN_141a342e0(context, result);
    } else {
        FUN_141a343d0(context);
        uint32_t code;
        uint32_t* codePtr = &code;
        context->state->stackTop -= 1;
        code = 0x11;
        FUN_141a32550(context, codePtr, 4);
        if (FUN_141a038c0(context->state, context->unk10, context->unk20) != 0)
            FUN_141a0f9f0(context->state, DAT_142df8da8);
    }
}
}   // namespace f4m_141a33b60

// @f4 0x141a33c10
namespace f4m_141a33c10 {
// hkbInternal::hks::Serializer::persistFunction
// src: PC_PDB_2019 0x141a33c10

namespace hkbInternal {

struct lua_State;
struct HksObject;
struct HksProto;
struct HksClosure;

int hksi_luaL_error(lua_State* state, const char* message, ...);
void hks_obj_getfenv(lua_State* state, const HksObject* object, HksObject* result);
int hks_obj_equal(lua_State* state, const HksObject* left, const HksObject* right);

namespace hks {

class UpValue;

class Serializer {
public:
    void persistFunction();

private:
    void persistMethod();
    void createPersistReference();
    void persistTop();
    void write(const void* data, unsigned long long size);
    void persistUpValue(UpValue* upvalue);

    lua_State* state;   // +0x00
};

}   // namespace hks
}   // namespace hkbInternal

extern "C" const char DAT_142df8dd0[];

namespace hkbInternal {

struct HksProto {
    unsigned char pad00[0x10];
    unsigned short numUpvalues;   // +0x10
};

struct HksClosure {
    unsigned char pad00[0x10];
    HksProto* proto;              // +0x10
    unsigned char pad18[0x20];
    hks::UpValue* upvalues[1];    // +0x38
};

struct HksObject {
    unsigned int type;            // +0x00
    unsigned int pad04;           // +0x04
    union {
        void* pointer;
        HksClosure* function;
    } value;                      // +0x08
};

struct lua_State {
    unsigned char pad00[0x48];
    HksObject* top;               // +0x48
    HksObject* base;              // +0x50
    unsigned char pad58[0x18];
    HksObject global;             // +0x70
};

inline bool hksi_lua_iscfunction(lua_State* state)
{
    const HksObject* object = state->top - 1;
    return object >= state->base && (object->type & 0xf) == 0xa;
}

inline int hksi_lua_equal_global(lua_State* L)
{
    const HksObject* object = L->top - 1;
    if (object < L->base)
        return 0;
    return hks_obj_equal(L, object, &L->global);
}

inline void hksi_lua_pushnil(lua_State* L)
{
    HksObject* top = L->top;
    top->type = 0;
    L->top = top + 1;
}

namespace hks {

void Serializer::persistFunction()
{
    if (hksi_lua_iscfunction(state)) {
        HksClosure* closure = state->top[-1].value.function;
        hksi_luaL_error(state, DAT_142df8dd0, closure->proto);
    }

    persistMethod();
    createPersistReference();

    {
        lua_State* L = state;
        HksObject* top = L->top;
        if (top - 1 < L->base)
            top->type = 0;
        else
            hks_obj_getfenv(L, top - 1, top);
        L->top = top + 1;
    }

    if (hksi_lua_equal_global(state)) {
        state->top--;
        hksi_lua_pushnil(state);
    }

    persistTop();

    state->top--;
    HksClosure* closure = state->top[-1].value.function;
    int count = closure->proto->numUpvalues;
    write(&count, 4);
    for (int i = 0; i < count; ++i)
        persistUpValue(closure->upvalues[i]);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace f4m_141a33c10

// @f4 0x141a33d50
namespace f4m_141a33d50 {
namespace hkbInternal {

// src: PC_PDB_2019 hkbInternal::UserData (a full userdata: header, then the payload)
struct UserData {
    uint64_t header[4];
    uint8_t data[1];
};

// src: PC_PDB_2019 hkbInternal::HksObject (one 16-byte script stack slot: type tag, value)
struct HksObject {
    uint32_t t;
    uint32_t pad04;
    void* v;
};

// src: PC_PDB_2019 hkbInternal::lua_State (script state: the API stack top/base are what the serializer walks)
struct lua_State {
    uint64_t pad00[9];
    HksObject* top;
    HksObject* base;
};

uint64_t hks_obj_objlen(lua_State* state, const HksObject* obj);
int hks_obj_getmetatable(lua_State* state, const HksObject* obj, HksObject* out);

// Length of the object on top of the API stack (0 when the stack is empty).
static inline uint64_t hks_objlen_top(lua_State* state) {
    const HksObject* o = state->top - 1;
    if (o < state->base) {
        return 0;
    }
    return hks_obj_objlen(state, o);
}

// Payload of the object on top of the API stack: a full userdata yields its payload (after the
// 0x20-byte header), a light userdata its pointer, anything else or an empty stack yields null.
// Q14: the empty stack leaves through its own return, the type arms through the one local.
static inline void* hks_touserdata_top(lua_State* state) {
    const HksObject* o = state->top - 1;
    if (o < state->base) {
        return 0;
    }
    uint32_t type = o->t & 0xf;
    void* data;
    if (type == 7) {
        data = static_cast<UserData*>(o->v)->data;
    } else if (type == 2) {
        data = o->v;
    } else {
        data = 0;
    }
    return data;
}

// Pushes the metatable of the object on top of the API stack; 1 when there was one, else 0.
static inline int hks_getmetatable_top(lua_State* state) {
    HksObject* top = state->top;
    const HksObject* o = top - 1;
    if (o >= state->base && hks_obj_getmetatable(state, o, top)) {
        state->top = top + 1;
        return 1;
    }
    return 0;
}

static inline void hks_pushnil(lua_State* state) {
    HksObject* slot = state->top;
    slot->t = 0;
    state->top = slot + 1;
}

namespace hks {

// src: PC_PDB_2019 hkbInternal::hks::Serializer
class Serializer {
private:
    void write(const void* data, uint64_t size);
    void persistTop();
    void persistUserdata();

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

// src: PC_PDB_2019 0x141a33d50
void Serializer::persistUserdata() {
    uint64_t size = hks_objlen_top(m_state);
    void* data = hks_touserdata_top(m_state);
    write(&size, sizeof(size));
    write(data, size);
    // Q14: the metatable is asked for with the state loaded before the call, the nil is pushed
    // with the state read again after it.
    if (!hks_getmetatable_top(m_state)) {
        hks_pushnil(m_state);
    }
    persistTop();
    m_state->top--;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a33d50

// @f4 0x141a33e40
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace f4m_141a33e40 {
namespace hkbInternal
{
struct lua_State;
namespace hks
{
struct HksClosure;
class UpValue;
}
enum HksError
{
    HKS_NO_ERROR = 0,
    LUA_ERRSYNTAX = -4,
    LUA_ERRFILE = -5,
    LUA_ERRRUN = -100,
    LUA_ERRMEM = -200,
    LUA_ERRERR = -300,
    HKS_THROWING_ERROR = -500,
    HKS_GC_YIELD = 1,
};
struct hksInstruction
{
    unsigned int uiUnknown00;
};
union HksValue
{
    void* ptr;
    lua_State* thread;
    hks::HksClosure* closure;
};
struct HksObject
{
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State*, const char*, ...);
const char* hksi_hks_getname(lua_State*);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);

namespace hks
{
class InternString;
struct HashTable;
struct Method
{
    unsigned char unknown000[0x18];
    template <class T>
    struct Array
    {
        unsigned __int64 unknown000;
        T* m_data;
    };
    Array<const hksInstruction> instructions;
    unsigned char unknown028[0x20];
    void* m_debug;
};
class GenericChunkHeader
{
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksClosure : public ChunkHeader
{
public:
    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    unsigned char unknown021[0x17];
    UpValue* m_upvalues[1];
};
class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};
struct HksGlobal
{
public:
    unsigned char unknown000[0x1c8];
    HksObject m_registry;
    unsigned char unknown1d8[0x5a8 - 0x1d8];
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
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;

    int getLevel() const { return static_cast<int>(m_current - m_records); }
    HksClosure* FUN_141a07ba0(lua_State*, int) const; // hkbInternal::hks::CallStack::getLuaFunction
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;

    // Q14: model a counted pop using a local cursor. This updates the top once
    // and leaves the popped slots intact. Direct subtraction in the item loop
    // gives the same stack value but selects RAX instead of RCX twice.
    void pop(int count)
    {
        HksObject* cursor = top;
        for (int n = 0; n < count; ++n)
            --cursor;
        top = cursor;
    }
};
struct CallSite;

class Serializer
{
    lua_State* m_state;
    const char* (*m_reader)(lua_State*, void*, unsigned __int64*);
    int (*m_writer)(lua_State*, const void*, unsigned __int64, void*);
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistTop();
    void persistUpValue(UpValue*);
    void persistThread();
};
}

struct lua_State : hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4,
    };
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    Status m_status;
    HksError m_error;
    unsigned char unknown0c8[0x20];
};

// @f4-second-body 0x141a56400
inline void lua_pushstring(lua_State* s, const char* str)
{
    if (str == 0)
    {
        HksObject* slot = s->m_apistack.top;
        slot->t = 0;
        s->m_apistack.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, str, strlen(str));
}

// @f4-second-body 0x141a51320
inline void hksi_hks_obj_push(lua_State* s, const HksObject* value)
{
    HksObject* slot = s->m_apistack.top;
    *slot = *value;
    s->m_apistack.top = slot + 1;
}

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

// @f4-second-body 0x141a53f30
inline lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* env = s->m_apistack.base[-1].v.closure->m_env;
        o = &s->m_cEnv;
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
    }
    else
    {
        const int upvalueIndex = LUA_GLOBALSINDEX - index - 1;
        hks::HksClosure* closure = s->m_apistack.base[-1].v.closure;
        o = reinterpret_cast<HksObject*>(closure) + upvalueIndex + 3;
    }
    lua_State* r;
    if ((o->t & 15) == 8)
        r = o->v.thread;
    else
        r = 0;
    return r;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.top -= count;
}

// @f4-second-body 0x141a56110
inline void lua_pushlightuserdata(lua_State* s, void* p)
{
    HksObject* slot = s->m_apistack.top;
    slot->v.ptr = p;
    slot->t = 2;
    s->m_apistack.top = slot + 1;
}

// src: PC_PDB_2019 0x141a33e40
void hks::Serializer::persistThread()
{
    lua_State* s = m_state;
    lua_State* thread = hksi_lua_tothread(s, -1);
    if (thread == s)
        hksi_luaL_error(s, "Cannot save the current state");
    if (thread->m_status == lua_State::RUNNING)
        hksi_luaL_error(m_state, "Cannot save a running state");

    lua_pushstring(m_state, hksi_hks_getname(thread));
    persistTop();
    hksi_lua_pop(m_state, 1);

    write(&thread->m_status, 4);
    write(&thread->m_error, 4);
    write(&thread->m_numberOfCCalls, 4);

    const unsigned __int64 numStackItems = thread->m_apistack.top - thread->m_apistack.bottom;
    write(&numStackItems, 8);
    for (unsigned __int64 i = 0; i < numStackItems; ++i)
    {
        hksi_hks_obj_push(m_state, &thread->m_apistack.bottom[i]);
        persistTop();
        m_state->m_apistack.pop(1);
    }

    const int top = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    write(&top, 4);

    const int callstackSize = thread->m_callStack.getLevel() + 1;
    write(&callstackSize, 4);
    for (int i = 0; i <= thread->m_callStack.getLevel(); ++i)
    {
        CallStack::ActivationRecord* record = &thread->m_callStack.m_records[i];
        const hksInstruction* returnAddress = record->m_returnAddress;
        int offset;
        int base;
        if (returnAddress)
        {
            offset = static_cast<int>(returnAddress - thread->m_callStack.FUN_141a07ba0(thread, i - 1)->m_method->instructions.m_data);
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom); // Q14: keep the base calculation in both branches to preserve the instruction order.
        }
        else
        {
            offset = -1;
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom);
        }
        int baseCopy = base; // Q14: write a copy so the computed base need not be address-taken.
        write(&baseCopy, 4);
        write(&offset, 4);
        write(&record->m_tailCallDepth, 2);
        write(&record->m_numVarargs, 2);
        write(&record->m_numExpectedReturns, 4);
    }

    const int fence = 0x11;
    write(&fence, 4);

    int numUpValues = 0;
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
        ++numUpValues;
    write(&numUpValues, 4);
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
    {
        persistUpValue(uv);
        lua_pushlightuserdata(m_state, reinterpret_cast<void*>(uv->loc - thread->m_apistack.bottom));
        persistTop();
        hksi_lua_pop(m_state, 1);
    }
    write(&fence, 4);
}
}
}   // namespace f4m_141a33e40
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")
