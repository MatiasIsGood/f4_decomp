// src/f4staging/f4blk_141a00000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a0b080
namespace f4m_141a0b080 {
namespace hkbInternal {

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}  // namespace hks

union HksValue {
	float number;
	hks::cclosure* cClosure;
	hks::HksClosure* closure;
	hks::UserData* userData;
	hks::HashTable* table;
	hks::StructInst* tstruct;
	hks::InternString* str;
	lua_State* thread;
	void* ptr;
	unsigned int native;
	int boolean;
};

struct HksObject {
	unsigned int t;
	HksValue v;
};

// Relational operators the script runtime resolves through metamethods.
enum HksRelOp {
	M_LT = 0xE  // src: reasoned, "<"
};

HksObject* FUN_141a2fef0(HksObject* result, lua_State* s, const HksObject* a, const HksObject* b, int op,
						 const char* name);
HksObject FUN_141a2fcd0(lua_State* s, const HksObject* func, const HksObject* a, const HksObject* b);
int FUN_141a2d980(const char* a, const char* b);
int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

extern const unsigned char DAT_142c4c178[];

// src: PC_PDB_2019 0x141a0b080
// Orders two script values: numbers and strings directly, everything else
// through the relational handler the value's metatable supplies.
int hkbInternal::hks_obj_lessthan(hkbInternal::lua_State* s, const hkbInternal::HksObject* a,
								  const hkbInternal::HksObject* b)
{
	using namespace hkbInternal;

	unsigned int type = a->t & 0xF;
	if (type != (b->t & 0xF) || type == 0)
		return 0;

	switch (type) {
	case 3:
		return a->v.number < b->v.number;
	case 4:
		return FUN_141a2d980((const char*)a->v.str, (const char*)b->v.str) < 0;
	}

	HksObject relHandler;
	__declspec(align(16)) HksObject func;
	memcpy(&func, FUN_141a2fef0(&relHandler, s, a, b, M_LT, (const char*)DAT_142c4c178), sizeof(func));
	HksObject value = FUN_141a2fcd0(s, &func, a, b);
	return (value.t & 0xF) != 0 && ((value.t & 0xF) != 1 || value.v.native != 0);
}
}   // namespace f4m_141a0b080

// @f4 0x141a0b1b0
namespace f4m_141a0b1b0 {
namespace hkbInternal
{
struct lua_State;

union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TNUMBER = 3,
    TYPE_MASK = 15
};

namespace hks
{
enum Metamethod { MM_EQ = 13 };
HksObject getcomphandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod method);
HksObject call_meta_two(lua_State* s, HksObject handler, const HksObject* a, const HksObject* b);
}

// Inferred name for the by-value nil test.
static inline bool isNil(HksObject obj)
{
    return (obj.t & TYPE_MASK) == TNIL;
}

// src: PC_PDB_2019 0x141a0b1b0
int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int equal = 0;
    unsigned int type = a->t & TYPE_MASK;
    if (type == (b->t & TYPE_MASK))
    {
        switch (type)
        {
        case TNIL:
            equal = 1;
            break;
        case TBOOLEAN:
            equal = a->v.b == b->v.b;
            break;
        case TNUMBER:
            equal = a->v.n == b->v.n;
            break;
        default:
            equal = a->v.ptr == b->v.ptr;
        }
    }
    if (equal)
        return 1;

    const HksObject handler = hks::getcomphandler(s, a, b, hks::MM_EQ);
    if (isNil(handler))
        return 0;

    HksObject result = hks::call_meta_two(s, handler, a, b);
    unsigned int resultType = result.t & TYPE_MASK;
    return resultType != TNIL && (resultType != TBOOLEAN || result.v.b);
}
}
}   // namespace f4m_141a0b1b0

// @f4 0x141a0b2a0
namespace f4m_141a0b2a0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_rawequal@hkbInternal@@YAHPEAUlua_State@1@PEBUHksObject@1@1@Z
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
namespace hkbInternal {
	int hks_obj_rawequal(hkbInternal::lua_State * s, hkbInternal::HksObject const * a, hkbInternal::HksObject const * b);
}
// ref: Lua 5.1.5 lapi.c lua_rawequal / luaO_rawequalObj (MIT), the base of Havok Script
namespace hkbInternal {
int hks_obj_rawequal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int result;
    unsigned int ta = a->t & 0xf;
    if (ta != (b->t & 0xf))
        result = 0;
    else
    {
        switch (ta)
        {
        case 0:
            result = 1;
            break;
        case 1:
            result = a->v.boolean == b->v.boolean;
            break;
        case 3:
            if (a->v.number == b->v.number)
                result = 1;
            else
                result = 0;
            break;
        default:
            result = a->v.ptr == b->v.ptr;
            break;
        }
    }
    return result;
}
}
}   // namespace f4m_141a0b2a0
