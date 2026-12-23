// src/f4staging/f4blk_141a00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x141a0b300
namespace f4m_141a0b300 {
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;         // 0x00
    void* v;                // 0x08
};

struct HksTable
{
    char pad00[0x10];
    void* env0;             // 0x10
    char pad18[0x78 - 0x18];
    void* env1;             // 0x78
};

struct HksClosure
{
    char pad00[0x18];
    void* env;              // 0x18
};

// src: PC_PDB_2019 0x141a0b300
void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* ret)
{
    void* env = 0;
    int type = obj->t & 0xf;
    switch (type)
    {
    case 9:
        env = ((HksClosure*)obj->v)->env;
        break;
    case 10:
        env = ((HksClosure*)obj->v)->env;
        break;
    case 8:
        env = ((HksTable*)obj->v)->env1;
        break;
    case 7:
        env = ((HksTable*)obj->v)->env0;
        break;
    }
    if (env)
    {
        ret->v = env;
        ret->t = 5;
    }
    else
        ret->t = 0;
}

}
}   // namespace f4m_141a0b300

// @f4 0x141a0b360
namespace f4m_141a0b360 {
struct Node_141a0b360 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x50];
    uint64_t unk70;
    uint64_t unk78;
};

struct Context_141a0b360 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Event_141a0b360 {
    uint32_t type;
    uint8_t unk04[4];
    Node_141a0b360* node;
};

struct Payload_141a0b360 {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_141a0a4a0(void* lock, Node_141a0b360* node);

int FUN_141a0b360(Context_141a0b360* context, Event_141a0b360* event, Payload_141a0b360* payload)
{
    uint32_t type = event->type & 0xf;

    if (type == 9) {
        event->node->unk18 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            FUN_141a0a4a0(lock, event->node);
        return 1;
    }
    if (type == 8) {
        Node_141a0b360* node = event->node;
        node->unk70 = payload->unk00;
        node->unk78 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            FUN_141a0a4a0(lock, event->node);
        return 1;
    }
    if (type == 7) {
        Node_141a0b360* node = event->node;
        node->unk10 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            FUN_141a0a4a0(lock, node);
        return 1;
    }
    if (type == 0xa) {
        event->node->unk18 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            FUN_141a0a4a0(lock, event->node);
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a0b360

// @f4 0x141a0b410
namespace f4m_141a0b410 {
namespace hkbInternal
{

// src: reasoned names for the object tags and metatable pointer flag
enum HksType
{
    HKS_TNIL = 0,
    HKS_TTABLE = 5,
    HKS_TUSERDATA = 7,
    HKS_TSTRUCT = 12,
    HKS_TYPE_MASK = 15
};

const uint64_t kStructFlag = 1;

// src: reasoned names for the value representations
union HksValue
{
    void* pointer;
    uint64_t bits;
};

// src: PC_PDB_2019 0x141a0b410
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: reasoned names for extracting a type or value from an object
static inline int GetType(HksObject object)
{
    return static_cast<int>(object.t & HKS_TYPE_MASK);
}

static inline void* GetPointer(HksObject object)
{
    return object.v.pointer;
}

namespace hks
{

// src: PC_PDB_2019 0x141a0b410 for the base type
class ChunkHeader
{
    uint64_t unknown00;
    uint64_t unknown08;
};

// src: PC_PDB_2019 0x141a1baa0 for getByString
class HashTable : public ChunkHeader
{
public:
    HksObject getByString(HksObject key) const;
    uint64_t metatable; // src: reasoned name
};

// src: reasoned name for a userdata object's metatable
class UserData : public ChunkHeader
{
    uint64_t unknown10;

public:
    uint64_t metatable;
};

// src: reasoned name for a structure instance's metatable
class StructInst : public ChunkHeader
{
    uint64_t unknown10;
    uint64_t unknown18;

public:
    uint64_t metatable;
};

// src: reasoned names for the registry and its interned type names
struct HksGlobal
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    uint64_t unknown1c8;
    HashTable* metatableRegistry;
    uint64_t unknown1d8;
    uint64_t unknown1e0;
    uint64_t unknown1e8;
    uint64_t unknown1f0;
    uint64_t unknown1f8;
    uint64_t unknown200;
    uint64_t internedNameWords[43 * 2]; // Q14: Stored as pairs of words for the interned-name lookup.
};

}

// src: PC_PDB_2019 0x141a0b410
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

// src: reasoned name for converting an object to a tagged metatable pointer
static inline uint64_t ToMetatable(const HksObject& object)
{
    // Q14: Decode the metatable from the two words of an object.
    struct ObjectWords
    {
        uint64_t tag;
        uint64_t value;
    } words;
    memcpy(&words, &object, sizeof(words));
    unsigned int type = static_cast<unsigned int>(words.tag) & HKS_TYPE_MASK;
    uint64_t metatable = words.value;
    if (type == HKS_TNIL)
        metatable = 0;
    else if (type == HKS_TSTRUCT)
        metatable |= kStructFlag;
    return metatable;
}

// src: PC_PDB_2019 0x141a0b410
int hks_obj_getmetatable(lua_State* s, const HksObject* obj, HksObject* ret)
{
    const int firstTypeName = 27; // src: reasoned name for the type names' starting index
    int type = GetType(*obj);
    uint64_t metatable;

    switch (type)
    {
    case HKS_TTABLE:
        metatable = static_cast<hks::HashTable*>(GetPointer(*obj))->metatable;
        break;
    case HKS_TUSERDATA:
        metatable = static_cast<hks::UserData*>(GetPointer(*obj))->metatable;
        break;
    case HKS_TSTRUCT:
        metatable = static_cast<hks::StructInst*>(GetPointer(*obj))->metatable;
        break;
    default:
    {
        hks::HksGlobal* global = s->m_global;
        const ptrdiff_t nameIndex = static_cast<ptrdiff_t>(type) + firstTypeName;
        const int wordsPerName = 2; // src: size of an interned-name object in words
        HksObject key;
        memcpy(&key, &global->internedNameWords[wordsPerName * nameIndex], sizeof(key));
        metatable = ToMetatable(global->metatableRegistry->getByString(key));
        break;
    }
    }

    if (!metatable)
        return 0;

    if (metatable & kStructFlag)
    {
        ret->t = HKS_TSTRUCT;
        ret->v.bits = metatable & ~kStructFlag;
    }
    else
    {
        ret->t = HKS_TTABLE;
        ret->v.bits = metatable;
    }

    return 1;
}

}
}   // namespace f4m_141a0b410

// @f4 0x141a0b500
namespace f4m_141a0b500 {
void FUN_141a2fa40();

int FUN_141a0b500()
{
    FUN_141a2fa40();
    return 0;
}
}   // namespace f4m_141a0b500

// @f4 0x141a0b520
namespace f4m_141a0b520 {
namespace hkbInternal
{
struct lua_State;
struct hksInstruction;

// src: PC_PDB_2019 0x141a0b520
union HksValue
{
    void* ptr;
    uint64_t bits;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum HksObjectType { TNIL = 0, TTABLE = 5, TSTRUCT = 12 };

namespace hks
{
struct HashTable
{
    HksObject getValue(const HksObject* key) const;
};

class StructInst
{
public:
    HksObject getValue(const HksObject* key) const;
};

HksObject gettable_event_outofline_table(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
}

inline int ObjectType(HksObject obj) { return obj.t & 0xf; }
inline void* ObjectPointer(HksObject obj) { return obj.v.ptr; }

template <class Container>
inline bool tryGetValue(HksObject& value, HksObject table, const HksObject* key)
{
    const Container* container = static_cast<const Container*>(ObjectPointer(table));
    HksObject found = container->getValue(key);
    if (ObjectType(found) == TNIL)
        return false;
    value = found;
    return true;
}

// src: PC_PDB_2019 0x141a0b520
HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key)
{
    HksObject result;
    const HksObject lookup = table;
    HksObject found;
    return ObjectType(lookup) == TTABLE
        ? (tryGetValue<hks::HashTable>(found, lookup, key)
            ? (result = found)
            : (result = hks::gettable_event_outofline_table(s, lookup, key, 0, 32)))
        : ObjectType(lookup) == TSTRUCT
            ? (tryGetValue<hks::StructInst>(found, lookup, key)
                ? (result = found)
                : (result = hks::gettable_event_outofline_struct(s, lookup, key, 0, 32)))
            : (result = hks::gettable_event_outofline_other(s, lookup, key, 0, 32));
}
}
}   // namespace f4m_141a0b520

// @f4 0x141a0b680
namespace f4m_141a0b680 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}

struct hksInstruction;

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

// src: PC_PDB_2019 hkbInternal::HksObjectType (values as the code tests them: the low nibble of HksObject::t)
enum HksObjectType
{
    HKS_NIL = 0x0,
    HKS_TABLE = 0x5,
    HKS_STRUCT = 0xc
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::HashTable (fields as 0x141a1baa0 reads them)
struct HashTable
{
    unsigned int unk00[7];
    unsigned int m_mask;
    struct HashEntry
    {
        HksObject key;
        HksObject value;
    };
    HashEntry* m_entries;
    HksObject getByString(HksObject key) const;
};

extern const HksObject DAT_145b0a498;

// src: reasoned from 0x141a36e80 (hkbInternal::hks pointer hash: folded twice, then masked)
unsigned int FUN_141a36e80(unsigned long long mask, const void* pointer)
{
    unsigned long long h = (unsigned long long)pointer;
    h ^= h >> 3;
    h ^= h >> 5;
    return (unsigned int)(h & mask);
}

// The table lookup is carried in this file: the target compiles to the game's bytes only when the compiler can see the
// whole body of this call (hash included), because then it keeps the by-value arguments of the inlined helper in their
// parameter homes after the call. Reconstructed from the function's code; not compared.
// src: PC_PDB_2019 0x141a1baa0
// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    const HashEntry* entries = m_entries;
    if (entries == NULL)
        return DAT_145b0a498;
    const unsigned int mask = m_mask;
    const void* pointer = key.v.ptr;
    const unsigned int hash = FUN_141a36e80(mask, pointer);
    const unsigned int type = key.t & 0xf;
    const HashEntry* entry = entries + hash;
    while (entry != NULL)
    {
        HksObject entryKey;
        entryKey.t = entry->key.t;
        entryKey.v = entry->key.v;
        if ((entryKey.t & 0xf) == type)
        {
            bool same;
            switch (type)
            {
            case HKS_TABLE:
            case HKS_STRUCT:
                same = entryKey.v.ptr == pointer;
                break;
            case HKS_NIL:
                same = true;
                break;
            default:
                same = entryKey.v.native == key.v.native && entryKey.v.ptr == pointer;
                break;
            }
            if (same)
            {
                HksObject value;
                value.t = entry->value.t;
                value.v = entry->value.v;
                return value;
            }
        }
        // the link to the next entry of the bucket is kept in front of the entry array, one slot per entry
        const unsigned long long index = (unsigned long long)(entry - entries);
        const HashEntry* const* links = (const HashEntry* const*)entries;
        entry = *(links - index - 1);
    }
    return DAT_145b0a498;
}

// src: PC_PDB_2019 hkbInternal::hks::StructInst
struct StructInst
{
    // Q14: noalias on the struct lookup: only with it do the key and table copies of the inlined helper share one
    // slot each, as in the game
    __declspec(noalias) HksObject getByString(HksObject key) const;
};

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);

// src: reasoned (type tag tests on a copy of the object)
__forceinline bool hksIsTable(HksObject o)
{
    return (o.t & 0xf) == HKS_TABLE;
}

__forceinline bool hksIsStruct(HksObject o)
{
    return (o.t & 0xf) == HKS_STRUCT;
}

// Q14: the container pointer is taken from a copy of the object (the game loads the whole object for it)
__forceinline HashTable* hksTableOf(HksObject o)
{
    return o.v.table;
}

__forceinline StructInst* hksStructOf(HksObject o)
{
    return o.v.tstruct;
}

// src: PC_PDB_2019 0x141a50b40 hkbInternal::hks::gettable_event_string
__forceinline HksObject gettable_event_string(lua_State* s, HksObject table, HksObject key, const hksInstruction* pc, unsigned int count)
{
    if (hksIsTable(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksTableOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_table(s, table, key, pc, count);
    }
    if (hksIsStruct(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksStructOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_struct(s, table, key, pc, count);
    }
    return gettable_event_string_outofline_other(s, table, key, pc, count);
}
}

// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key)
{
    return hks::gettable_event_string(s, table, key, NULL, 0x20);
}
}
}   // namespace f4m_141a0b680

// @f4 0x141a0b830
namespace f4m_141a0b830 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_settable@hkbInternal@@YAXPEAUlua_State@1@PEBUHksObject@1@11@Z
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
		void tableInsert(hkbInternal::lua_State * s, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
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
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		void insert(hkbInternal::lua_State * s, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal {
	void hks_obj_settable(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject const * key, hkbInternal::HksObject const * val);
}
namespace hkbInternal { namespace hks {
	void settable_event_outofline(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
// ref: Lua 5.1.5 lapi.c lua_settable / luaV_settable fast path (MIT), the base of Havok Script
namespace hkbInternal {
inline unsigned int objType(HksObject o) { return o.t & 0xf; }
inline hks::HashTable* objTable(HksObject o) { return o.v.table; }
inline hks::StructInst* objStruct(HksObject o) { return o.v.tstruct; }
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* value)
{
    if (objType(*tbl) == 5)
    {
        hks::HashTable* h = objTable(*tbl);
        if (!h->m_meta)
        {
            h->tableInsert(s, key, value);
            return;
        }
    }
    else if (objType(*tbl) == 12)
    {
        hks::StructInst* st = objStruct(*tbl);
        if (!st->m_slotStorage[2].ptr)
        {
            st->insert(s, key, value);
            return;
        }
    }
    hks::settable_event_outofline(s, *tbl, key, value, 0, 0x20);
}
}
}   // namespace f4m_141a0b830

// @f4 0x141a0b8c0
namespace f4m_141a0b8c0 {
namespace hkbInternal {
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

struct HksObject {
    unsigned int taggedType;
    union {
        hks::HashTable* table;
        hks::StructInst* structure;
    } value;
};

namespace hks {
struct HashTable {
    HksObject getValue(const HksObject* key) const;
};

struct StructInst {
    HksObject getValue(const HksObject* key) const;
};
}

// src: PC_PDB_2019 0x141a0b8c0
void hks_obj_rawget(lua_State*, const HksObject* object, const HksObject* key, HksObject* result)
{
    if ((object->taggedType & 0xf) == 5) {
        const HksObject value = object->value.table->getValue(key);
        memcpy(result, &value, sizeof(value));
    } else {
        const HksObject value = object->value.structure->getValue(key);
        memcpy(result, &value, sizeof(value));
    }
}

}
}   // namespace f4m_141a0b8c0

// @f4 0x141a0b910
namespace f4m_141a0b910 {
// src: PC_PDB_2019 0x141a0b910 (symbol map: hkbInternal::hks_obj_rawgeti(lua_State*, HksObject const*, int, HksObject*),
//      hkbInternal::hks::HashTable::getArrayValue(int) const, which returns an HksObject by value; the object the
//      value points to keeps a hash table at +0x28 when it is not a table itself; 0x145b0a498 is the shared nil value)

namespace hkbInternal {

struct lua_State;

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5
};

namespace hks {
class HashTable;
}

struct HksObject;

struct HksStructInst141a0b910
{
    inline HksObject getArrayValue(int index) const;

    uint8_t unk00[0x28];
    hks::HashTable* m_table;   // 28
};

// src: PC_PDB_2019
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        hks::HashTable* table;
        HksStructInst141a0b910* structInst;
    } v;
};

namespace hks {

class HashTable
{
public:
    HksObject getArrayValue(int index) const;
};

}  // namespace hks

extern const HksObject DAT_145b0a498;   // the shared nil value

// The array value of the struct's backing table, nil when it has none
inline HksObject HksStructInst141a0b910::getArrayValue(int index) const
{
    if (m_table) {
        return m_table->getArrayValue(index);
    }
    return DAT_145b0a498;
}

// src: PC_PDB_2019 0x141a0b910
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int key, HksObject* result)
{
    if ((t->t & 0xf) == TTABLE) {
        HksObject value = t->v.table->getArrayValue(key);   // Q14: named value: the game copies from the stack slot, not through the returned pointer
        *result = value;
    } else {
        *result = t->v.structInst->getArrayValue(key);
    }
}

}  // namespace hkbInternal
}   // namespace f4m_141a0b910

// @f4 0x141a0b9a0
namespace f4m_141a0b9a0 {
// src: PC_PDB_2019 0x141a0b9a0
// hkbInternal::hks_obj_rawset: writes value at key into a script table or a
// struct instance, dispatching on the container's type tag.

namespace hkbInternal {

struct lua_State;

enum HksType
{
    HKS_TTABLE = 5
};

enum { HKS_TMASK = 0xf };

union HksValue
{
    void* p;
    bool b;
    double n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void tableInsert(lua_State* s, HksObject const* key, HksObject const* value);
};

struct StructInst
{
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks

void hks_obj_rawset(lua_State* s, HksObject const* tbl, HksObject const* key, HksObject const* value)
{
    if ((tbl->t & HKS_TMASK) == HKS_TTABLE)
        ((hks::HashTable*)tbl->v.p)->tableInsert(s, key, value);
    else
        ((hks::StructInst*)tbl->v.p)->insert(s, key, value);
}

} // namespace hkbInternal
}   // namespace f4m_141a0b9a0

// @f4 0x141a0b9d0
namespace f4m_141a0b9d0 {
struct Arg_141a0b9d0 {
    uint32_t type;    
    uint32_t unk04;   
    void* object;     
};

void* FUN_141a4e940(void* object, void* first, uint32_t zero1, uint32_t zero2, uint32_t value);
void* FUN_141a1ba10(void* result, void* first, uint32_t value, void* fourth);

void* FUN_141a0b9d0(void* first, Arg_141a0b9d0* arg, uint32_t value, void* fourth)
{
    if ((arg->type & 0xf) == 5)
        return FUN_141a1ba10(arg->object, first, value, fourth);

    return FUN_141a1ba10(FUN_141a4e940(arg->object, first, 0, 0, value), first, value, fourth);
}
}   // namespace f4m_141a0b9d0

// @f4 0x141a0ba30
namespace f4m_141a0ba30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_141a0dbf0(void*, void*, void*);
void FUN_141a1bfa0(void*, void*);

void* FUN_141a0ba30(void* apArg1, Object* apArg2, Object3* apArg3, Object2* apArg4)
{
    StackObj20 tmp;
    if ((apArg2->m0 & 0xf) == 5)
    {
        FUN_141a1bfa0(apArg2->m8, &tmp);
    }
    else
    {
        FUN_141a0dbf0(apArg2->m8, &tmp, apArg3);
    }
    apArg4->m0 = tmp.m0;
    (&apArg4->m8)[0] = tmp.m8;
    if (((*(unsigned char*)&apArg4->m0) & 0xf) == 0)
    {
        apArg3->m0 = 0;
    }
    return tmp.m8;
}
}   // namespace f4m_141a0ba30

// @f4 0x141a0ba90
namespace f4m_141a0ba90 {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    namespace hks
    {
        struct HashTable
        {
            unsigned int contiguousArraySize() const;
        };

        struct InternString
        {
            size_t m_flags;
            int m_length;
        };

        struct UserData
        {
            size_t m_sizeBits;   // chunk header: size in bits 10 and up, header included
        };

        struct StructInst
        {
            char pad0[0x28];
            HashTable* m_hashTable;
        };
    }

    struct HksObject
    {
        unsigned int t;
        union
        {
            float number;
            hks::InternString* str;
            hks::HashTable* table;
            hks::UserData* userData;
            hks::StructInst* structInst;
        } v;
    };

    struct lua_State;

    int hkss_stringPrint(char* buffer, size_t size, const char* format, ...);

    // src: PC_PDB_2019 0x141a0ba90
    // The length operator without metamethods: string length, array part of a table or struct, userdata size, and
    // for numbers the length of their printed form.
    unsigned __int64 hks_obj_objlen(lua_State* s, const HksObject* obj)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
            {
                char buffer[256];
                return hkss_stringPrint(buffer, 256, "%0.8g", obj->v.number);
            }
        case 4:
            return obj->v.str->m_length;
        case 5:
            return obj->v.table->contiguousArraySize();
        case 7:
            return (obj->v.userData->m_sizeBits >> 10) - 0x20;
        case 12:
            {
                hks::HashTable* table = obj->v.structInst->m_hashTable;
                return table ? table->contiguousArraySize() : 0;
            }
        default:
            return 0;
        }
    }
}
}   // namespace f4m_141a0ba90

// @f4 0x141a0bb60
namespace f4m_141a0bb60 {
struct Inner_141a0bb60
{
    char pad00[0x60];
    int unk60;
};

struct Outer_141a0bb60
{
    char pad00[0x10];
    char* unk10;
};

void FUN_141a0a4a0(void* arg);

void FUN_141a0bb60(Outer_141a0bb60* outer)
{
    Inner_141a0bb60* inner = (Inner_141a0bb60*)(outer->unk10 + 0x58);
    if (inner->unk60 == 1)
        FUN_141a0a4a0(inner);
}
}   // namespace f4m_141a0bb60

// @f4 0x141a0bb80
namespace f4m_141a0bb80 {
// src: PC_PDB_2019 0x141a0bb80

namespace hkbInternal
{
enum HksObjectType
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

namespace hks
{
class InternString;
class StructInst;
class StructProto;
class StructSlot;
class HksGlobal;
struct UpValue;
struct CallSite;

class ChunkHeader
{
public:
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    const StructSlot* findSlot(InternString* name) const
    {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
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
} // namespace hks

union HksValue
{
    void* ptr;
    unsigned int native;
    int boolean;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const
    {
        return static_cast<const StructProto*>(m_slotStorage[1].ptr);
    }

    unsigned int getSlotType(unsigned __int64 position) const
    {
        return reinterpret_cast<const unsigned char*>(&m_slotStorage[position & ~7ull])[position & 7] & 0xf;
    }

    HksValue m_slotStorage[2];
};

struct CallStack
{
    void* m_records;
    void* m_lastrecord;
    void* m_current;
    unsigned int m_current_lua_pc;
    void* m_current_c_closure;
    void* m_current_lua_closure;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

inline void pushObject(lua_State* s, const HksObject& obj)
{
    // Q14: keep the redundant s->m_apistack.top read before updating top so
    // the register allocator assigns proto to r11 and s to rbx.
    HksObject* top = s->m_apistack.top;
    *s->m_apistack.top = obj;
    s->m_apistack.top = top + 1;
}

inline void pushNil(lua_State* s)
{
    // Q14: keep the redundant s->m_apistack.top read before updating top so
    // the register allocator assigns proto to r11 and s to rbx.
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top->t = TNIL;
    s->m_apistack.top = top + 1;
}

inline HksObject slotValue(const hks::StructInst* instance, const hks::StructSlot* slot)
{
    // Q14: read slot->m_slotPosIndex directly in both expressions so the slot
    // value stays in rdx instead of r8.
    HksObject value;
    value.t = instance->getSlotType(slot->m_slotPosIndex);
    value.v = instance->m_slotStorage[slot->m_slotPosIndex];
    return value;
}

// src: PC_PDB_2019 0x141a0bb80
void hks_obj_rawgetslot_outofline(lua_State* s, const hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->getProto()->findSlot(iname);
    if (!slot)
    {
        pushNil(s);
        return;
    }
    pushObject(s, slotValue(st, slot));
}
} // namespace hkbInternal
}   // namespace f4m_141a0bb80

// @f4 0x141a0bc30
namespace f4m_141a0bc30 {
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
class StructInst;
class StructProto;
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader {
public:
    ChunkHeader* m_next;
};
}
union HksValue {
    hks::StructInst* structure;
    hks::StructProto* proto;
    unsigned char tags[8];
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (size_t i = 0; i < m_slotsSize; ++i) {
            if (m_slots[i].m_name == name)
                return &m_slots[i];
        }
        return 0;
    }
};
class StructInst : public ChunkHeader {
public:
    // The allocation appends slot groups after the two header slots.
    HksValue m_slotStorage[2];
    StructProto* proto() const { return m_slotStorage[1].proto; }
    void set(const StructSlot* slot, const HksObject* value) {
        const unsigned int pos = slot->m_slotPosIndex;
        m_slotStorage[pos & ~size_t(7)].tags[pos % 8] = value->t & 15;
        m_slotStorage[slot->m_slotPosIndex] = value->v;
    }
};
class GarbageCollector {
public:
    unsigned char collectorData[0x60];
    int m_phase;
    void writeBarrier(const GenericChunkHeader*, const HksObject*);
};
struct HksGlobal {
    unsigned char memoryManager[0x58];
    GarbageCollector m_collector;
};
namespace StructUtil {
void throwTypeError(lua_State*, const StructSlot*, const HksObject*, const char*, ...);
}
}
struct lua_State {
    hks::ChunkHeader m_header;
    hks::HksGlobal* m_global;
    unsigned char callStack[0x30];
    struct ApiStack { HksObject* top; HksObject* base; HksObject* allocTop; HksObject* bottom; } m_apistack;
};
extern const char DAT_142dfab70[47]; // Error text for assignment to a missing slot.
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hksi_lua_error(lua_State*);

// src: PC_PDB_2019 0x141a0bc30
void hks_obj_rawsetslot_outofline(lua_State* s, hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->proto()->findSlot(iname);
    if (!slot) {
        hksi_lua_pushlstring(s, DAT_142dfab70, sizeof(DAT_142dfab70) - 1);
        hksi_lua_error(s);
        return;
    }

    const HksObject* top = s->m_apistack.top;
    const HksObject* value = top - 1;
    unsigned int type = top[-1].t & 15;
    if (type && slot->m_type &&
        (type != slot->m_type ||
         (slot->m_type == 12 && value->v.structure->proto()->m_protoIndex != slot->m_protoIndex))) {
        hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    st->set(slot, value);
    hks::GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_phase == 1)
        gc.writeBarrier(st, value);
}
}
}   // namespace f4m_141a0bc30

// @f4 0x141a0bd80
namespace f4m_141a0bd80 {
// src: PC_PDB_2019 0x141a0bd80
// hkbInternal::hks_obj_rawget_array (Havok Script runtime)
namespace hkbInternal {

struct lua_State;

struct HksObject {
    unsigned long long t;
    void* ptr;
};

namespace hks {

struct HashTable {
    HksObject getValueFromArrayPart(int index);
    HksObject getArrayValue(int index) const;

    unsigned long long unk00;
};

}

struct HksUserData {
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hks::HashTable* metatable;
};

extern unsigned long long DAT_145b0a498;
extern unsigned long long DAT_145b0a4a0;

HksObject hks_obj_rawget_array(lua_State* s, const HksObject* objectToGet, int arrayIndex)
{
    if ((static_cast<unsigned int>(objectToGet->t) & 0xf) == 5)
        return static_cast<hks::HashTable*>(objectToGet->ptr)->getValueFromArrayPart(arrayIndex);
    hks::HashTable* table = static_cast<HksUserData*>(objectToGet->ptr)->metatable;
    HksObject value;
    if (table) {
        HksObject found = table->getArrayValue(arrayIndex);
        void*& hi = value.ptr;
        unsigned long long& lo = value.t;
        hi = found.ptr;
        lo = found.t;
    } else {
        void*& hi = value.ptr;
        unsigned long long& lo = value.t;
        hi = reinterpret_cast<void*>(DAT_145b0a4a0);
        lo = DAT_145b0a498;
    }
    return value;
}

}
}   // namespace f4m_141a0bd80

// @f4 0x141a0be20
namespace f4m_141a0be20 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_141a1ba10(void*, void*, int, void*);
void FUN_141a1d3c0(void*, void*, int, void*);
void* FUN_141a4e940(void*, void*, int, int, int);

void FUN_141a0be20(void* apArg1, Object* apArg2, int apArg3, void* apArg4)
{
    if ((apArg2->m0 & 0xf) == 5)
    {
        FUN_141a1d3c0(apArg2->m8, apArg1, apArg3, apArg4);
        return;
    }
    void* result = FUN_141a4e940(apArg2->m8, apArg1, 0, 0, apArg3);
    FUN_141a1ba10(result, apArg1, apArg3, apArg4);
}
}   // namespace f4m_141a0be20

// @f4 0x141a0bea0
namespace f4m_141a0bea0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    namespace hks
    {
        class HashTable
        {
        public:
            unsigned int contiguousArraySize() const;
        };
    }

    struct lua_State;

    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[0x4];
        void* object;
    };

    struct ArrayData
    {
        uint8_t unknown000[0x28];
        hks::HashTable* table;
        uint32_t length;
    };

    unsigned __int64 FUN_141a0bea0(lua_State* state, const HksObject* object);
}

unsigned __int64 hkbInternal::FUN_141a0bea0(hkbInternal::lua_State* state, const hkbInternal::HksObject* object)
{
    uint32_t kind = object->type & 0xf;
    if (kind == 5)
    {
        const ArrayData* data = (const ArrayData*)object->object;
        return data->length;
    }
    if (kind == 0xc)
    {
        const ArrayData* data = (const ArrayData*)object->object;
        hks::HashTable* table = data->table;
        return table != NULL ? table->contiguousArraySize() : 0;
    }
    return 0;
}
}   // namespace f4m_141a0bea0

// @f4 0x141a0bf00
namespace f4m_141a0bf00 {
namespace hkbInternal {
struct lua_State { };
struct HksObject { uint32_t type; uint32_t unk04; void* field08; };
int hks_obj_markUsedForReffing(lua_State* s, const HksObject* tableObject);
}
extern "C" int FUN_141a1c2a0(void* obj, hkbInternal::lua_State* s);

// src: PC_PDB_2019 0x141a0bf00
int hkbInternal::hks_obj_markUsedForReffing(lua_State* s, const HksObject* tableObject)
{
    if ((tableObject->type & 0xf) == 5) goto case5;
    void* table = tableObject->field08;
    void* target = *(void**)((char*)table + 0x28);
    return FUN_141a1c2a0(target, s);
case5:
    return FUN_141a1c2a0(tableObject->field08, s);
}
}   // namespace f4m_141a0bf00

// @f4 0x141a0bf30
namespace f4m_141a0bf30 {
namespace hkbInternal {

struct HksObject
{
    unsigned __int64 value;
    unsigned __int64 type;
};

struct lua_State;

namespace hks {

struct HashTable;
struct InternString;

enum AllocTypes { ALLOC_CCLOSURE = 3 };

void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes type);
HashTable* GetCurrentCallingEvironment(lua_State* s);

struct ChunkHeader
{
    char pad[16];
};

}

struct lua_State : hks::ChunkHeader
{
    void* m_global;                 // 0x10
    char m_callStack[0x30];         // 0x18
    HksObject* top;                 // 0x48
};

namespace hks {

struct cclosure : ChunkHeader
{
    int (*m_function)(lua_State*);  // 0x10
    HashTable* m_env;               // 0x18
    short m_numUpvalues;            // 0x20
    short m_flags;                  // 0x22
    InternString* m_name;           // 0x28
    HksObject m_upvalues[1];        // 0x30

    static cclosure* Create(lua_State* s, int (*function)(lua_State*), int num_upvalues, int internal, int profilerTreatClosureAsFunc);
};

// src: PC_PDB_2019 0x141a0bf30
cclosure* cclosure::Create(lua_State* s, int (*function)(lua_State*), int num_upvalues, int internal, int profilerTreatClosureAsFunc)
{
    cclosure* c = (cclosure*)getMemoryNoSweep(s, ((__int64)num_upvalues + 3) * sizeof(HksObject), ALLOC_CCLOSURE);
    c->m_function = function;
    c->m_env = GetCurrentCallingEvironment(s);
    c->m_numUpvalues = (short)num_upvalues;
    c->m_flags = 0;
    if (internal)
        c->m_flags = 1;
    if (profilerTreatClosureAsFunc)
        c->m_flags |= 4;
    HksObject* src = s->top - (__int64)num_upvalues;
    for (int i = 0; i < num_upvalues; ++i)
        c->m_upvalues[i] = src[i];
    c->m_name = 0;
    return c;
}

}
}
}   // namespace f4m_141a0bf30
