// src/f4staging/f4blk_141a30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <utility>

// @f4 0x141a31060
namespace f4m_141a31060 {
namespace hkbInternal {

enum HksObjectType {
    HKS_TNIL = 0,
    HKS_TNUMBER = 3,
    HKS_TTABLE = 5,
    HKS_TIFUNCTION = 9,
    HKS_TCFUNCTION = 10,
    HKS_TSTRUCT = 12
};

struct hksInstruction {
    unsigned int code;
};

struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue {
    float number;
    void* ptr;
    hks::HashTable* table;
    hks::StructInst* structInst;
    unsigned __int64 raw;
};

struct HksObject {
    HksObject() {}
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HashTable {
    HksObject getByNumber(float key) const;
};

struct StructInst {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    HashTable* m_proxy;
};

struct CallStack {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void growApiStack(lua_State* s, int needed);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* PC);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject table, float key,
                                                 const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter);

HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                               const hksInstruction* PC, HksObject h, unsigned int counter);

} // namespace hks

struct lua_State {
    void* chunkHeader0;
    void* chunkHeader1;
    void* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

} // namespace hkbInternal

extern hkbInternal::HksObject DAT_145b0a498;

namespace hkbInternal {
namespace hks {

__forceinline HksObjectType getType(HksObject o) { return (HksObjectType)(o.t & 0xf); }
__forceinline bool isCFunction(HksObject o) { return getType(o) == HKS_TCFUNCTION; }
__forceinline bool isLuaFunction(HksObject o) { return getType(o) == HKS_TIFUNCTION; }
__forceinline bool isFunction(HksObject o) { return isCFunction(o) || isLuaFunction(o); }
__forceinline bool isTable(HksObject o) { return getType(o) == HKS_TTABLE; }
__forceinline bool isStruct(HksObject o) { return getType(o) == HKS_TSTRUCT; }
__forceinline bool isNil(const HksObject& o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline bool isNilVal(HksObject o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline HashTable* getTable(HksObject o) { return o.v.table; }
__forceinline StructInst* getStruct(HksObject o) { return o.v.structInst; }

__forceinline HksObject getStructByNumber(HksObject o, float key) {
    HashTable* proxy = getStruct(o)->m_proxy;
    if (proxy) {
        return proxy->getByNumber(key);
    }
    return DAT_145b0a498;
}

__forceinline HksObject gettable_event_number(lua_State* s, HksObject t, float key, const hksInstruction* PC, unsigned int counter) {
    HksObject out;
    if (isTable(t)) {
        HksObject res = getTable(t)->getByNumber(key);
        if (!isNil(res)) {
            out = res;
        } else {
            res = gettable_event_number_outofline_table(s, t, key, PC, counter);
            out = res;
        }
    } else if (isStruct(t)) {
        HksObject res = getStructByNumber(t, key);
        if (!isNilVal(res)) {
            out = res;
        } else {
            out = gettable_event_number_outofline_struct(s, t, key, PC, counter);
        }
    } else {
        out = gettable_event_number_outofline_other(s, t, key, PC, counter);
    }
    return out;
}

__forceinline void pushCall(lua_State* s, HksObject f, HksObject p1, HksObject p2) {
    HksObject* top = s->m_apistack.top;
    HksObject obj;
    obj = f;
    top[0] = obj;
    top[1] = p1;
    top[2] = p2;
    s->m_apistack.top = top + 3;
}

__forceinline HksObject makeNumber(float f) {
    HksObject o;
    o.t = HKS_TNUMBER;
    o.v.number = f;
    return o;
}

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a31060
hkbInternal::HksObject hkbInternal::hks::gettable_event_number_outofline_tail(
    hkbInternal::lua_State* s, hkbInternal::HksObject table, float key,
    const hkbInternal::hksInstruction* PC, hkbInternal::HksObject h, unsigned int counter)
{
    if (isFunction(h)) {
        if (s->m_apistack.top + 3 > s->m_apistack.alloc_top) {
            s->m_callStack.growApiStack(s, 3);
        }
        pushCall(s, h, table, makeNumber(key));
        vm_call_internal(s, reinterpret_cast<void*>(2), 1, PC);
        HksObject* curTop = s->m_apistack.top;
        HksObject result = curTop[-1];
        s->m_apistack.top = curTop - 1;
        return result;
    }

    if (counter == 0) {
        hksi_luaL_error(s, "loop in gettable");
    }
    HksObject r;
    r = gettable_event_number(s, h, key, PC, counter - 1);
    return r;
}
}   // namespace f4m_141a31060

// @f4 0x141a312e0
namespace f4m_141a312e0 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
class InternString;
class HashTable;
class StructInst;
struct UserData;
struct Metatable;
} // namespace hks
struct HksObject {
  unsigned t;
  union {
    hks::InternString *string;
    hks::HashTable *table;
    hks::StructInst *instance;
    hks::UserData *userData;
    hks::Metatable *meta;
    size_t bits;
  } v;
};
namespace hks {
enum Metamethod { NewIndex = 2 };
enum Type {
  Nil = 0,
  String = 4,
  Table = 5,
  Userdata = 7,
  LuaFunction = 9,
  CFunction = 10,
  Structure = 12
};
inline int typeOf(HksObject o) { return o.t & 15; }
class HashTable {
public:
  char objectHeader[16];
  Metatable *m_meta;
  HksObject getByString(HksObject key) const;
  HksObject getValue(const HksObject *) const;
  void tableInsert(lua_State *, const HksObject *, const HksObject *);
};
class StructInst {
public:
  char objectHeader[16];
  size_t m_slotStorage[2];
  Metatable *m_meta;
  Metatable *metatable() const { return m_meta; }
  HksObject getByString(HksObject key) const;
  HksObject getValue(const HksObject *) const;
  void insert(lua_State *, const HksObject *, const HksObject *);
};
struct UserData {
  char objectHeader[16];
  HashTable *m_env;
  Metatable *m_meta;
};
struct CallStack {
  void *m_records;
  void *m_lastrecord;
  void *m_current;
  const hksInstruction *m_current_lua_pc;
  const hksInstruction *m_hook_return_addr;
  int m_hook_level;
  void growApiStack(lua_State *, int);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
struct StaticStringCache {
  HksObject m_objects[41];
  HksObject &getStringObject(size_t index) { return m_objects[index]; }
};
struct HksGlobal {
  char memoryAndCollectors[456];
  HksObject m_registry;
  char protoListAndStates[48];
  StaticStringCache m_staticStringCache;
};
extern HksObject HKS_METATABLE_GET(const lua_State *, Metatable *, Metamethod);
extern void FUN_141a32150(lua_State *, int);
extern void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
} // namespace hks
struct lua_State {
  char objectHeader[16];
  hks::HksGlobal *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
extern int hksi_luaL_error(lua_State *, const char *, ...);
namespace hks {
inline HashTable *asTable(HksObject o) { return o.v.table; }
inline StructInst *asStruct(HksObject o) { return o.v.instance; }
inline UserData *asUserData(HksObject o) { return o.v.userData; }
inline Metatable *getMetatable(lua_State *s, const HksObject &o) {
  const int type = typeOf(o);
  switch (type) {
  case Table:
    return asTable(o)->m_meta;
  case Userdata:
    return asUserData(o)->m_meta;
  case Structure:
    return asStruct(o)->metatable();
  default: {
    HksGlobal *global = s->m_global;
    const size_t &index = size_t(type) + 27;
    HksObject &typeName = global->m_staticStringCache.getStringObject(index);
    HksObject mt;
    mt = global->m_registry.v.table->getByString(typeName);
    const unsigned tag = mt.t & 15;
    size_t address = mt.v.bits;
    if (tag == Nil)
      address = 0;
    else if (tag == Structure)
      address |= 1;
    return reinterpret_cast<Metatable *>(address);
  }
  }
}
// src: PC_PDB_2019 0x141a312e0
void settable_event_outofline(lua_State *s, HksObject table,
                              const HksObject *key, const HksObject *value,
                              const hksInstruction *PC, unsigned counter) {
  HksObject res;
  if (typeOf(table) == Table) {
    HashTable *h = asTable(table);
    {
      HksObject existing = h->getValue(key);
      if ((existing.t & 15) != Nil) {
        h->tableInsert(s, key, value);
        return;
      }
    }
    res = HKS_METATABLE_GET(s, h->m_meta, NewIndex);
    if (typeOf(res) == Nil) {
      h->tableInsert(s, key, value);
      return;
    }
  } else if (typeOf(table) == Structure) {
    StructInst *h = asStruct(table);
    {
      HksObject existing = h->getValue(key);
      if ((existing.t & 15) != Nil) {
        h->insert(s, key, value);
        return;
      }
    }
    res = HKS_METATABLE_GET(s, h->metatable(), NewIndex);
    if (typeOf(res) == Nil) {
      h->insert(s, key, value);
      return;
    }
  } else {
    HksObject tableObject = table;
    Metatable *mt = getMetatable(s, tableObject);
    if (!mt)
      FUN_141a32150(s, tableObject.t & 15);
    res = HKS_METATABLE_GET(s, mt, NewIndex);
    if (typeOf(res) == Nil)
      FUN_141a32150(s, tableObject.t & 15);
  }
  int methodType = typeOf(res);
  if (methodType == LuaFunction || methodType == CFunction) {
    HksObject keyObj = *key;
    HksObject saved = *value;
    if (s->m_apistack.top + 4 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 4);
    HksObject *top = s->m_apistack.top;
    HksObject args[4] = {res, table, keyObj, saved};
    top[0] = args[0];
    top[1] = args[1];
    top[2] = args[2];
    top[3] = args[3];
    s->m_apistack.top = top + 4;
    vm_call_internal(s, reinterpret_cast<void *>(3), 0, PC);
  } else {
    if (!counter)
      hksi_luaL_error(s, "loop in settable");
    if (methodType == Table && !asTable(res)->m_meta)
      asTable(res)->tableInsert(s, key, value);
    else if (methodType == Structure && !asStruct(res)->metatable())
      asStruct(res)->insert(s, key, value);
    else
      settable_event_outofline(s, res, key, value, PC, counter - 1);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a312e0

// @f4 0x141a31a70
namespace f4m_141a31a70 {
namespace hkbInternal {

enum HksObjectType {
    HKS_TNIL = 0,
    HKS_TNUMBER = 3,
    HKS_TTABLE = 5,
    HKS_TUSERDATA = 7,
    HKS_TIFUNCTION = 9,
    HKS_TCFUNCTION = 10,
    HKS_TSTRUCT = 12
};

struct hksInstruction {
    unsigned int code;
};

struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct Metatable;
struct UserData;
enum Metamethod { HKS_METAMETHOD_INDEX = 1, HKS_METAMETHOD_NEWINDEX = 2 };
}

union HksValue {
    float number;
    void* ptr;
    hks::HashTable* table;
    hks::StructInst* structInst;
    hks::UserData* userData;
    unsigned __int64 raw;
};

struct HksObject {
    HksObject() {}
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HashTable {
    void* unk00;
    void* unk08;
    Metatable* m_meta;   // 10

    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
    void insertNumber(lua_State* s, float key, const HksObject* value);
};

struct UserData {
    void* unk00;
    void* unk08;
    void* unk10;
    Metatable* m_meta;   // 18
};

struct StructInst {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Metatable* m_meta;   // 20
    HashTable* m_proxy;  // 28

    void insertNumber(lua_State* s, float key, const HksObject* value);
    HashTable* ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key);
};

struct CallStack {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void growApiStack(lua_State* s, int needed);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct HksGlobal {
    __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    __int64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    __int64 unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    __int64 unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    __int64 unk1c0, unk1c8;
    HashTable* m_registry;   // 1d0
    __int64 unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200;
    HksObject m_strings[0x30]; // 208
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* PC);
void settable_event_outofline_number(lua_State* s, HksObject table, float key, const HksObject* value,
                                     const hksInstruction* PC, unsigned int counter);

} // namespace hks

struct lua_State {
    void* chunkHeader0;
    void* chunkHeader1;
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

} // namespace hkbInternal

extern hkbInternal::HksObject DAT_145b0a498;
void FUN_141a32150(hkbInternal::lua_State* s, int type);

namespace hkbInternal {
namespace hks {

__forceinline HksObjectType getType(HksObject o) { return (HksObjectType)(o.t & 0xf); }
__forceinline bool isCFunction(HksObject o) { return getType(o) == HKS_TCFUNCTION; }
__forceinline bool isLuaFunction(HksObject o) { return getType(o) == HKS_TIFUNCTION; }
__forceinline bool isFunction(HksObject o) { return isCFunction(o) || isLuaFunction(o); }
__forceinline bool isTable(HksObject o) { return getType(o) == HKS_TTABLE; }
__forceinline bool isStruct(HksObject o) { return getType(o) == HKS_TSTRUCT; }
__forceinline bool isNil(const HksObject& o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline bool isNilVal(HksObject o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline HashTable* getTable(HksObject o) { return o.v.table; }
__forceinline StructInst* getStruct(HksObject o) { return o.v.structInst; }
__forceinline UserData* getUserData(HksObject o) { return o.v.userData; }

__forceinline HksObject getStructByNumber(StructInst* si, float key) {
    HashTable* proxy = si->m_proxy;
    if (proxy) {
        return proxy->getByNumber(key);
    }
    return DAT_145b0a498;
}

__forceinline HksObject getTypeString(HksGlobal* g, int type) { HksObject* names = g->m_strings; return names[type + 0x1b]; }

__forceinline Metatable* getMetatable(lua_State* s, const HksObject& o) {
    int type = getType(o);
    switch (type) {
    case HKS_TTABLE:
        return getTable(o)->m_meta;
    case HKS_TUSERDATA:
        return getUserData(o)->m_meta;
    case HKS_TSTRUCT:
        return getStruct(o)->m_meta;
    default: {
        HksGlobal* g = s->m_global;
        HksObject res;
        res = g->m_registry->getByString(getTypeString(g, type));
        Metatable* mt = (Metatable*)res.v.ptr;
        int rt = res.t & 0xf;
        if (rt == HKS_TNIL)
            mt = 0;
        else if (rt == HKS_TSTRUCT)
            mt = (Metatable*)((unsigned __int64)mt | 1);
        return mt;
    }
    }
}

__forceinline HksObject makeNumber(float f) {
    HksObject o;
    o.t = HKS_TNUMBER;
    o.v.number = f;
    return o;
}

// Writes the callee and its three arguments into four consecutive stack slots.
__forceinline void pushArgs(HksObject* top, HksObject f, HksObject p1, HksObject p2, HksObject p3) {
    top[0] = f;
    top[1] = p1;
    top[2] = p2;
    top[3] = p3;
}

// The value is copied before the stack may be reallocated; it can point into the stack.
__forceinline void callMeta(lua_State* s, HksObject f, const HksObject& p1, HksObject p2, HksObject p3, const hksInstruction* PC) {
    HksObject v;
    v = p3;
    if (s->m_apistack.top + 4 > s->m_apistack.alloc_top) {
        s->m_callStack.growApiStack(s, 4);
    }
    HksObject* top = s->m_apistack.top;
    pushArgs(top, f, p1, p2, v);
    s->m_apistack.top = top + 4;
    vm_call_internal(s, reinterpret_cast<void*>(3), 0, PC);
}

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a31a70
void hkbInternal::hks::settable_event_outofline_number(hkbInternal::lua_State* s, hkbInternal::HksObject table, float key,
                                                       const hkbInternal::HksObject* value,
                                                       const hkbInternal::hksInstruction* PC, unsigned int counter)
{
    HksObject h;
    if (isTable(table)) {
        HashTable* t = getTable(table);
        {
            HksObject res = t->getByNumber(key);
            if (!isNil(res)) {
                t->insertNumber(s, key, value);
                return;
            }
        }
        h = HKS_METATABLE_GET(s, t->m_meta, HKS_METAMETHOD_NEWINDEX);
        if (isNilVal(h)) {
            t->insertNumber(s, key, value);
            return;
        }
    } else if (isStruct(table)) {
        StructInst* si = getStruct(table);
        if (isNil(getStructByNumber(si, key))) {
            h = HKS_METATABLE_GET(s, si->m_meta, HKS_METAMETHOD_NEWINDEX);
            if (isNilVal(h)) {
                si->insertNumber(s, key, value);
                return;
            }
        } else {
            si->ensureBackTableForNumberInsert(s, 0, 0, key)->insertNumber(s, key, value);
            return;
        }
    } else {
        HksObject tableObject = table;
        Metatable* mt = getMetatable(s, tableObject);
        if (!mt)
            FUN_141a32150(s, getType(tableObject));
        h = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_NEWINDEX);
        if (isNilVal(h))
            FUN_141a32150(s, getType(tableObject));
    }

    int tt = getType(h);
    if (tt != HKS_TIFUNCTION && tt != HKS_TCFUNCTION) {
        if (counter == 0) {
            hksi_luaL_error(s, "loop in settable");
        }
        if (tt == HKS_TTABLE) {
            if (!getTable(h)->m_meta) {
                getTable(h)->insertNumber(s, key, value);
                return;
            }
        } else if (tt == HKS_TSTRUCT) {
            if (!getStruct(h)->m_meta) {
                getStruct(h)->ensureBackTableForNumberInsert(s, 0, 0, key)->insertNumber(s, key, value);
                return;
            }
        }
        settable_event_outofline_number(s, h, key, value, PC, counter - 1);
        return;
    }
    callMeta(s, h, table, makeNumber(key), *value, PC);
}
}   // namespace f4m_141a31a70

// @f4 0x141a31e90
namespace f4m_141a31e90 {
namespace hkbInternal
{
    typedef unsigned int hksInstruction;   // src: reasoned (SET_INSN_OPCODE takes and returns unsigned int)

    namespace hks
    {
        struct InternString;
        struct cclosure;
        struct HksClosure;
        struct UserData;
        struct HashTable;
        class StructInst;

        // src: PC_PDB_2019 hkbInternal::hks::StructSlotType (type of StructSlot::m_specialSlot; values not needed here)
        enum StructSlotType { };

        // src: PC_PDB_2019 0x141a4c450
        unsigned int SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode);
    }
    struct lua_State;

    // src: PC_PDB_2019 hkbInternal::HksValue
    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HksClosure* closure;
        hks::UserData* userData;
        hks::HashTable* table;
        hks::StructInst* tstruct;
        hks::InternString* str;
        lua_State* thread;
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    // src: PC_PDB_2019 hkbInternal::HksObject
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        // src: PC_PDB_2019 hkbInternal::hks::StructSlot
        class StructSlot
        {
        public:
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            StructSlotType m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        // src: PC_PDB_2019 hkbInternal::hks::StructProto
        class StructProto
        {
        public:
            // src: PC_PDB_2019 0x141a4edb0 (out-of-line copy; inline here)
            const StructSlot* findSlot(const InternString* name) const
            {
                for (unsigned __int64 i = 0; i < m_slotsSize; ++i)   // src: reasoned (slot index)
                {
                    if (m_slots[i].m_name == name)
                        return &m_slots[i];
                }
                return 0;
            }

            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };

        // src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
        struct GenericChunkHeader
        {
            unsigned __int64 m_flags;
        };

        // src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
        struct ChunkHeader : public GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        // src: PC_PDB_2019 hkbInternal::hks::StructInst
        class StructInst : public ChunkHeader
        {
        public:
            // src: reasoned (slot storage entry 1 holds the prototype, as StructInst::getByString reads it)
            StructProto* getProto() const { return (StructProto*)m_slotStorage[1].ptr; }

            HksValue m_slotStorage[2];
        };

        // src: reasoned (value of an object, read from a copy of it)
        static inline StructInst* getStruct(HksObject o) { return o.v.tstruct; }
        // src: reasoned (string value of an object, read from a copy of it)
        static inline InternString* getString(HksObject o) { return o.v.str; }

        // src: PC_PDB_2019 0x141a31e90
        // Rewrites a field read on a structure into the struct-slot form when the key names a slot,
        // keeping the original instruction (with its new opcode) in the third word.
        void specialize_getfield_for_struct(hksInstruction* pc, HksObject structure, HksObject key)
        {
            const StructProto* proto = getStruct(structure)->getProto();   // src: reasoned (prototype of the structure)
            unsigned short protoIndex = proto->m_protoIndex;                // src: reasoned (prototype index)
            const StructSlot* slot = proto->findSlot(getString(key));       // src: reasoned (slot named by the key)
            if (!slot)
            {
                *pc = SET_INSN_OPCODE(*pc, 0x58);
                return;
            }
            unsigned int pos = slot->m_slotPosIndex;           // src: reasoned (slot position); Q14: read before the operands, as the game orders it
            unsigned int a = (unsigned short)*pc & 0xff;       // src: reasoned (operand A); Q14: the game reads it as the low half before the whole word
            hksInstruction insn = *pc;                         // src: reasoned (original instruction)
            unsigned int c = (unsigned char)(insn >> 17);      // src: reasoned (operand C)
            pc[2] = insn;
            hksInstruction specialized = SET_INSN_OPCODE(insn, 0x58);   // src: reasoned (saved instruction with its new opcode); Q14: temporary stored after the first word
            pc[0] = (0x59u << 25) | ((unsigned int)protoIndex << 8) | c;
            pc[2] = specialized;
            pc[1] = (hksInstruction)((0x5aull << 25) | (((unsigned __int64)c << 17) & 0x3fe0000) | (((unsigned __int64)pos << 8) & 0x1ff00) | a);   // Q14: 64-bit operand shifts, as the game does them
        }
    }
}
}   // namespace f4m_141a31e90

// @f4 0x141a31fb0
namespace f4m_141a31fb0 {
unsigned FUN_141a31fb0(const unsigned* left, const unsigned* right)
{
    return *left - *right;
}
}   // namespace f4m_141a31fb0

// @f4 0x141a31fc0
namespace f4m_141a31fc0 {
// src: PC_PDB_2019 0x141a31fc0

namespace hkbInternal
{
namespace hks
{

// Six pointers a script state keeps together.
struct StateBlockA
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

struct StateBlockB
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct State
{
    void*        unk00;      // 0x00
    void*        unk08;      // 0x08
    void*        unk10;      // 0x10
    StateBlockA  m_blockA;   // 0x18
    StateBlockB  m_blockB;   // 0x48
    void*        unk68;      // 0x68
    void*        unk70;      // 0x70
    void*        unk78;      // 0x78
    void*        unk80;      // 0x80
    void*        unk88;      // 0x88
    void*        unk90;      // 0x90
    void*        unk98;      // 0x98
    void*        unka0;      // 0xa0
    void*        unka8;      // 0xa8
};

void swap_state_contents(State* a, State* b)
{
    std::swap(a->m_blockA, b->m_blockA);
    std::swap(a->m_blockB, b->m_blockB);
    std::swap(a->unk68, b->unk68);
    std::swap(a->unka8, b->unka8);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a31fc0
