// src/f4staging/f4blk_141a30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>

// @f4 0x141a30090
namespace f4m_141a30090 {
namespace hkbInternal {

struct lua_State;
struct hksInstruction;
struct HksObject;

namespace hks {
struct HashTable;
struct Metatable;
struct ChunkHeader;
}

union HksValue
{
    hks::HashTable* table;
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

enum Metamethod
{
    M_MODE = 0x0,
    M_INDEX = 0x1,
};

struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PDB 1.10.155
struct HashTable : ChunkHeader
{
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;
};

inline HashTable* GetHashTable(HksObject object)
{
    return object.v.table;
}

inline unsigned int TypeOf(HksObject object)
{
    return object.t & 0xF;
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* meta, Metamethod m);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject metamethod,
                                        unsigned int counter);

extern HksObject DAT_145b0a498;

// src: PC_PDB_2019 0x141a30090
HksObject gettable_event_outofline_table(lua_State* s, HksObject table, const HksObject* key,
                                         const hksInstruction* PC, unsigned int counter)
{
    Metatable* meta = GetHashTable(table)->m_meta;
    if (meta == nullptr)
        return DAT_145b0a498;

    HksObject metamethod = HKS_METATABLE_GET(s, meta, M_INDEX);
    if (TypeOf(metamethod) == 0)
        return DAT_145b0a498;

    return gettable_event_outofline_tail(s, table, key, PC, metamethod, counter);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a30090

// @f4 0x141a30190
namespace f4m_141a30190 {
struct lua_State;
struct hksInstruction;

struct StructObj
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    StructObj* v;
};

extern HksObject DAT_145b0a498;

HksObject FUN_141a07250(const lua_State* s, void* mt, int mm);
HksObject FUN_141a30430(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline StructObj* as_struct(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject FUN_141a30190(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_struct(table)->metatable;
    if (!mt)
    {
        return DAT_145b0a498;
    }

    HksObject tm = FUN_141a07250(s, mt, 1);
    if (is_nil(tm))
    {
        return DAT_145b0a498;
    }

    return FUN_141a30430(s, table, key, PC, tm, counter);
}
}   // namespace f4m_141a30190

// @f4 0x141a30290
namespace f4m_141a30290 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                                const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key,
                                                 const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void FUN_141a32150(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a30290
HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key,
                                         const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        FUN_141a32150(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        FUN_141a32150(s, hks_obj_type(table));

    return gettable_event_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace f4m_141a30290

// @f4 0x141a30430
namespace f4m_141a30430 {

namespace hkbInternal {
struct lua_State;
struct hksInstruction { unsigned int code; };
int hksi_luaL_error(lua_State* state, const char* message, ...);

namespace hks {
class HashTable;
class StructInst;
}

enum HksObjectType {
    TNIL = 0,
    TTABLE = 5,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct HksObject {
    unsigned int t;
    union {
        hks::HashTable* table;
        hks::StructInst* instance;
    } v;
};

static inline HksObjectType getType(HksObject value) { return static_cast<HksObjectType>(value.t & 15); }
static inline hks::HashTable* getTable(HksObject value) { return value.v.table; }
static inline hks::StructInst* getStruct(HksObject value) { return value.v.instance; }

namespace hks {
class HashTable {
public:
    HksObject getValue(const HksObject* key) const;
};

class StructInst {
public:
    HksObject getValue(const HksObject* key) const;
};

class CallStack {
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* savedPC;
    const hksInstruction* returnPC;
    int callLevel;

    void growApiStack(lua_State* state, int count);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* stack;
};

struct HksGlobal;
struct ChunkHeader {
    ChunkHeader* next;
    unsigned int flags;
};
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject layout");
static_assert(offsetof(lua_State, m_apistack) == 72, "API stack offset");

namespace hks {
void vm_call_internal(lua_State* state, void* nargs, int nresults, const hksInstruction* pc);
HksObject gettable_event_outofline_table(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_struct(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_other(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);

static inline bool readTable(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getTable(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

static inline bool readStruct(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getStruct(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

// Q14: Keep the three fallback calls in separate arms of one expression.
static inline void resolveIndex(HksObject& out, lua_State* state, HksObject object, const HksObject* key,
                                const hksInstruction* pc, unsigned int depth)
{
    getType(object) == TTABLE
        ? (readTable(out, object, key)
            ? (void)0
            : (void)(out = gettable_event_outofline_table(state, object, key, pc, depth)))
        : getType(object) == TSTRUCT
            ? (readStruct(out, object, key)
                ? (void)0
                : (void)(out = gettable_event_outofline_struct(state, object, key, pc, depth)))
            : (void)(out = gettable_event_outofline_other(state, object, key, pc, depth));
}

// src: PC_PDB_2019 0x141a30430
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject h, unsigned int counter)
{
    if (getType(h) != TCFUNCTION && getType(h) != TIFUNCTION) {
        if (counter == 0)
            hksi_luaL_error(s, "loop in gettable");
        HksObject value;
        resolveIndex(value, s, h, key, PC, counter - 1);
        return value;
    }

    // Growing the API stack may invalidate the key pointer.
    const HksObject keyCopy = *key;
    if (s->m_apistack.top + 3 > s->m_apistack.allocTop)
        s->m_callStack.growApiStack(s, 3);
    HksObject* top = s->m_apistack.top;
    const HksObject methodCopy = h;

    // Q14: Copy the unaligned receiver as a whole before storing the function and key.
    __m128 receiver;
    memcpy(&receiver, &table, sizeof(receiver));
    memcpy(&top[1], &receiver, sizeof(receiver));
    top[0] = methodCopy;
    top[2] = keyCopy;
    s->m_apistack.top = top + 3;

    // The call takes two arguments, the receiver and the key, and produces one value.
    vm_call_internal(s, reinterpret_cast<void*>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a30430

// @f4 0x141a30680
namespace f4m_141a30680 {
struct lua_State;
struct hksInstruction;

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    Table* v;
};

extern HksObject DAT_145b0a498;

HksObject FUN_141a07250(const lua_State* s, void* mt, int mm);
HksObject FUN_141a30a50(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline Table* as_table(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject FUN_141a30680(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_table(table)->metatable;
    if (!mt)
    {
        return DAT_145b0a498;
    }

    HksObject tm = FUN_141a07250(s, mt, 1);
    if (is_nil(tm))
    {
        return DAT_145b0a498;
    }

    return FUN_141a30a50(s, table, key, PC, tm, counter);
}
}   // namespace f4m_141a30680

// @f4 0x141a30790
namespace f4m_141a30790 {
// src: PC_PDB_2019 0x141a30790
// hkbInternal::hks::gettable_event_string_outofline_struct (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): a
// field read on a struct instance that missed; looks up the struct's __index metamethod and hands over to the
// out-of-line tail, or yields nil when there is none.

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
    struct Metatable;

    // src: PC_PDB_2019 (hks::StructInst, reduced: its metatable)
    struct StructInst
    {
        char unk00[0x20];
        Metatable* m_meta;   // 20
    };

    // src: reasoned (Lua's metamethod order: index first after the none entry)
    enum Metamethod
    {
        HKS_METAMETHOD_INDEX = 1
    };
}

// src: PC_PDB_2019 (HksValue, reduced)
union HksValue
{
    void* ptr;
    hks::StructInst* str;
};

// src: PC_PDB_2019 (HksObject: type tag and value)
struct HksObject
{
    unsigned int t;   // 00
    HksValue v;       // 08
};

namespace hks {
    HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
    HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, HksObject tm, unsigned int counter);
    HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter);
}

extern HksObject DAT_145b0a498;   // the nil object

// The base type of an object (the low four bits of its tag).
inline unsigned int hksobj_type(HksObject o) { return o.t & 0xf; }
inline hks::StructInst* hksobj_struct(HksObject o) { return o.v.str; }

HksObject hks::gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt = hksobj_struct(table)->m_meta;
    if (!mt)
        return DAT_145b0a498;
    HksObject tm = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hksobj_type(tm) == 0)
        return DAT_145b0a498;
    return gettable_event_string_outofline_tail(s, table, key, PC, tm, counter);
}

}  // hkbInternal
}   // namespace f4m_141a30790

// @f4 0x141a308a0
namespace f4m_141a308a0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key,
                                                       const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key,
                                                        const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void FUN_141a32150(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a308a0 (the string-key form of gettable_event_outofline_other 0x141a30290)
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key,
                                                const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        FUN_141a32150(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        FUN_141a32150(s, hks_obj_type(table));

    return gettable_event_string_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace f4m_141a308a0

// @f4 0x141a30a50
namespace f4m_141a30a50 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
class HashTable;
class StructInst;
} // namespace hks
union HksValue {
  hks::HashTable *table;
  hks::StructInst *tstruct;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
class HashTable {
public:
  HksObject getByString(HksObject) const;
};
class StructInst {
public:
  HksObject getByString(HksObject) const;
};
struct CallStack {
  void *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  void growApiStack(lua_State *, int);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
HksObject gettable_event_string_outofline_table(lua_State *, HksObject, HksObject,
                                                const hksInstruction *, unsigned);
HksObject gettable_event_string_outofline_struct(lua_State *, HksObject, HksObject,
                                                 const hksInstruction *, unsigned);
HksObject gettable_event_string_outofline_other(lua_State *, HksObject, HksObject,
                                                const hksInstruction *, unsigned);
} // namespace hks
struct lua_State {
  char objectAndGlobal[24];
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
int hksi_luaL_error(lua_State *, const char *, ...);
namespace hks {
enum ObjectType { Table = 5, LuaFunction = 9, CFunction = 10, Structure = 12 };

inline HashTable *asTable(HksObject o) { return o.v.table; }
inline StructInst *asStruct(HksObject o) { return o.v.tstruct; }
inline unsigned typeOf(HksObject o) { return o.t & 15; }
__forceinline HksObject gettable_event_string(lua_State *s, HksObject table, HksObject key,
                                              const hksInstruction *PC, unsigned counter) {
  if (typeOf(table) == Table) {
    HksObject result = asTable(table)->getByString(key);
    if (result.t & 15)
      return result;
    return gettable_event_string_outofline_table(s, table, key, PC, counter);
  }
  if (typeOf(table) == Structure) {
    HksObject result = asStruct(table)->getByString(key);
    if (result.t & 15)
      return result;
    return gettable_event_string_outofline_struct(s, table, key, PC, counter);
  }
  return gettable_event_string_outofline_other(s, table, key, PC, counter);
}

static __forceinline void pushArgs(lua_State *s, const HksObject &h, HksObject table, HksObject key) {
  HksObject *top = s->m_apistack.top;
  HksObject method = h;
  top[0] = method;
  top[1] = table;
  top[2] = key;
  s->m_apistack.top = top + 3;
}

// src: PC_PDB_2019 0x141a30a50
HksObject gettable_event_string_outofline_tail(lua_State *s, HksObject table, HksObject key,
                                               const hksInstruction *PC, HksObject h, unsigned counter) {
  if (typeOf(h) == CFunction || typeOf(h) == LuaFunction) {
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 3);
    pushArgs(s, h, table, key);
    vm_call_internal(s, reinterpret_cast<void *>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
  }
  if (!counter)
    hksi_luaL_error(s, "loop in gettable");
  return gettable_event_string(s, h, key, PC, counter - 1);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a30a50

// @f4 0x141a30cc0
namespace f4m_141a30cc0 {
struct lua_State;
struct hksInstruction;

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    Table* v;
};

extern HksObject DAT_145b0a498;

HksObject FUN_141a07250(const lua_State* s, void* mt, int mm);
HksObject FUN_141a31060(lua_State* s, HksObject table, float key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline Table* as_table(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject FUN_141a30cc0(lua_State* s, HksObject table, float key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_table(table)->metatable;
    if (!mt)
    {
        return DAT_145b0a498;
    }

    HksObject tm = FUN_141a07250(s, mt, 1);
    if (is_nil(tm))
    {
        return DAT_145b0a498;
    }

    return FUN_141a31060(s, table, key, PC, tm, counter);
}
}   // namespace f4m_141a30cc0

// @f4 0x141a30dc0
namespace f4m_141a30dc0 {
namespace hkbInternal {

union HksValue
{
    void* p;
    float n;
    uint64_t raw;
};

struct HksObject
{
    uint32_t t;
    HksValue v;                 // 0x08
};

extern HksObject DAT_145b0a498;   // the nil object

struct lua_State;
struct hksInstruction
{
    unsigned int code;
};

namespace hks {

struct Metatable;
enum Metamethod { MM_INDEX = 1 };

struct ChunkHeader
{
    char header[0x10];
};

struct StructObject : ChunkHeader
{
    char pad10[0x10];
    Metatable* m_meta;          // 0x20
};

inline bool isNil(HksObject o) { return (o.t & 0xf) == 0; }

inline Metatable* getMeta(HksObject o) { return ((StructObject*)o.v.p)->m_meta; }

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                               const hksInstruction* PC, HksObject mm, unsigned int counter);

// src: PC_PDB_2019 0x141a30dc0
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject table, float key,
                                                 const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt = getMeta(table);
    if (!mt)
        return DAT_145b0a498;
    HksObject mm = HKS_METATABLE_GET(s, mt, MM_INDEX);
    if (isNil(mm))
        return DAT_145b0a498;
    return gettable_event_number_outofline_tail(s, table, key, PC, mm, counter);
}

}}
}   // namespace f4m_141a30dc0

// @f4 0x141a30ec0
namespace f4m_141a30ec0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                                       const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                        const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void FUN_141a32150(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a30ec0 (the number-key form of gettable_event_outofline_other 0x141a30290)
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        FUN_141a32150(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        FUN_141a32150(s, hks_obj_type(table));

    return gettable_event_number_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace f4m_141a30ec0
