// src/f4staging/f4blk_141a00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <stdint.h>

// @f4 0x141a040b0
namespace f4m_141a040b0 {
// Resumes a suspended coroutine and reports how it stopped.

namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    namespace hks
    {

        // src: reasoned name
        struct GlobalState
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            lua_State* mainThread;
        };

        void vm_resume(lua_State* s, void* userData, int argCount, const hksInstruction* instruction);
        int runProtected(lua_State* s, void (*func)(lua_State*, void*, int, const hksInstruction*), void* userData, int argCount);
    }

    struct lua_State
    {
        uint64_t unk000;
        uint64_t unk008;
        hks::GlobalState* global;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        int status;
        int errorCode;
    };

    int hksi_luaL_error(lua_State* s, const char* format, ...);
    void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);

    // src: PC_PDB_2019 0x141a040b0
    int hksi_lua_resume(lua_State* s, int argCount)
    {
        if (s->global->mainThread == s)
            return hksi_luaL_error(s, "You cannot resume the main state");

        if (s->status != 1 && s->status != 3)
        {
            hksi_lua_pushlstring(s, "cannot resume non-suspended coroutine", sizeof("cannot resume non-suspended coroutine") - 1);
            return -100;
        }

        if (hks::runProtected(s, hks::vm_resume, reinterpret_cast<void*>(static_cast<intptr_t>(argCount)), 0) != 0)
        {
            s->status = 4;
            s->errorCode = -100;
        }

        switch (s->status)
        {
        case 1:
        case 2:
            return 0;
        case 3:
            return -2;
        case 4:
            return s->errorCode;
        }
        return 0;
    }
}
}   // namespace f4m_141a040b0

// @f4 0x141a04170
namespace f4m_141a04170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* FUN_141a04170(Object* apArg1, void* apArg2, void* apArg3)
{
    Object2* value = apArg1->m10;
    apArg1->m10->m0 = apArg2;
    value->m8 = apArg3;
    return value;
}
}   // namespace f4m_141a04170

// @f4 0x141a04190
namespace f4m_141a04190 {
// src: PC_PDB_2019 0x141a04190

namespace hkbInternal
{
struct lua_State;

extern char const* DAT_14383b658[];

char const* hksi_lua_typename(lua_State* s, int tp)
{
    return DAT_14383b658[tp];
}
}
}   // namespace f4m_141a04190

// @f4 0x141a041b0
namespace f4m_141a041b0 {
namespace hkbInternal
{
    struct HksObject
    {
        uint64_t value;
        uint64_t type;
    };

    struct lua_State;

    struct HksGlobal
    {
        char pad00[0x200];
        lua_State* m_mainState;                 // 0x200
    };

    struct ApiStack
    {
        HksObject* m_top;                       // 0x48 in lua_State
        HksObject* m_base;                      // 0x50
        HksObject* m_alloc;
        HksObject* m_bottom;
    };

    struct lua_State
    {
        char pad00[0x10];
        HksGlobal* m_global;                    // 0x10
        char pad18[0x30];
        ApiStack m_apistack;                    // 0x48
        char pad68[0x30];
        int m_numberOfCCalls;                   // 0x98
        char pad9c[0x24];
        int m_status;                           // 0xc0
    };

    int hksi_luaL_error(lua_State* s, const char* fmt, ...);
    int hksi_lua_yield(lua_State* s, int nresults);
}

extern const char DAT_142dfcad0[];

// src: PC_PDB_2019 0x141a041b0
int hkbInternal::hksi_lua_yield(hkbInternal::lua_State* s, int nresults)
{
    using namespace hkbInternal;
    if (s->m_status != 2)
    {
        if (s->m_status == 3)
            return hksi_luaL_error(s, "attempt to yield a yielded coroutine");
        return hksi_luaL_error(s, "attempt to yield a paused coroutine");
    }
    if (s->m_numberOfCCalls > 1)
        return hksi_luaL_error(s, DAT_142dfcad0);
    if (s->m_global->m_mainState == s)
        return hksi_luaL_error(s, "You cannot yield the main state");
    for (int i = 0; i < nresults; i++)
        s->m_apistack.m_base[i] = s->m_apistack.m_top[i - nresults];
    s->m_apistack.m_top = s->m_apistack.m_base + nresults;
    s->m_status = 3;
    return -0x39355;
}
}   // namespace f4m_141a041b0

// @f4 0x141a042a0
namespace f4m_141a042a0 {
// src: PC_PDB_2019 0x141a042a0
//
// hksi_hks_pushnamedcclosure: pushes a C closure and gives it a name, with the
// profiler flag forwarded and no extra closure values.

namespace hkbInternal
{
struct lua_State;

void hksi_hks_pushcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName, int uiFlags,
                           int bTreatClosureAsFuncForProf);

void hksi_hks_pushnamedcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName,
                                int bTreatClosureAsFuncForProf)
{
	hksi_hks_pushcclosure(s, pfn, n, functionName, 0, bTreatClosureAsFuncForProf);
}
}
}   // namespace f4m_141a042a0

// @f4 0x141a042e0
namespace f4m_141a042e0 {
namespace hkbInternal {
namespace hks {
class BytecodeWriter;
}
}

hkbInternal::hks::BytecodeWriter* FUN_141a1d590(hkbInternal::hks::BytecodeWriter* writer);

namespace hkbInternal {

enum HksBytecodeStrippingLevel {
    HKS_STRIP_NONE = 0,
    HKS_STRIP_DEBUG = 1,
    HKS_STRIP_ALL = 2
};

enum HksObjectType {
    TANY = -2,
    TNONE = -1,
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

struct lua_State;

typedef int (*HksWriter)(lua_State*, const void*, unsigned __int64, void*);

namespace hks {

struct Method;
class BytecodeWriter;

class BytecodeWriter {
public:
    BytecodeWriter(lua_State* s, HksWriter writer, void* data, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* prev);
    int dumpFunction(const Method* method);

    lua_State* m_state;
    HksWriter m_writer;
    void* m_data;
    HksBytecodeStrippingLevel m_strippingLevel;
    int m_endianness;
    int m_status;
    int m_pad24;
    void* m_prototypes;
    int m_prototypeCount;
    int m_pad34;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_bytesWritten;
    unsigned __int64 unk48;
};

struct HksGlobal {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    BytecodeWriter* m_bytecodeWriter;
};

struct cclosure {
    unsigned __int64 m_flags;
    void* m_next;
    Method* m_method;
};

} // namespace hks

struct HksObject {
    unsigned int t;
    unsigned int m_pad04;
    hks::cclosure* cClosure;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    unsigned __int64 m_flags;
    void* m_nextChunk;
    hks::HksGlobal* m_global;
    unsigned __int64 m_callStack00;
    unsigned __int64 m_callStack08;
    unsigned __int64 m_callStack10;
    unsigned __int64 m_callStack18;
    unsigned __int64 m_callStack20;
    unsigned __int64 m_callStack28;
    hks::ApiStack m_apistack;
};

static __inline bool hksi_lua_isfunction_stack(lua_State* s, int index)
{
    const HksObject* o = s->m_apistack.top + index;
    return o >= s->m_apistack.base && ((o->t & 0xf) == TIFUNCTION || (o->t & 0xf) == TCFUNCTION);
}

static __inline bool hksi_lua_iscfunction_stack(lua_State* s, int index)
{
    const HksObject* o = s->m_apistack.top + index;
    return o >= s->m_apistack.base && (o->t & 0xf) == TCFUNCTION;
}

// src: PC_PDB_2019 0x141a042e0
int hksi_hks_dump(lua_State* s, int (*writer)(lua_State*, const void*, unsigned __int64, void*), void* data, HksBytecodeStrippingLevel strippingLevel)
{
    // Q14: initializing result = 1 before the branch keeps m_apistack.top in rax
    // across the function checks and reproduces the original register allocation.
    int result = 1;
    if (hksi_lua_isfunction_stack(s, -1) && !hksi_lua_iscfunction_stack(s, -1))
    {
        const hks::Method* method = s->m_apistack.top[-1].cClosure->m_method;
        hks::BytecodeWriter serializer(s, writer, data, strippingLevel, s->m_global->m_bytecodeWriter);
        s->m_global->m_bytecodeWriter = &serializer;
        result = serializer.dumpFunction(method);
        s->m_global->m_bytecodeWriter = FUN_141a1d590(&serializer);
    }
    return result;
}

} // namespace hkbInternal
}   // namespace f4m_141a042e0

// @f4 0x141a043c0
namespace f4m_141a043c0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_hks_dumpstats@hkbInternal@@YAXPEAUlua_State@1@@Z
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
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		unsigned int contiguousArraySize() const;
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
	void hksi_hks_dumpstats(hkbInternal::lua_State * s);
}
namespace hkbInternal {
	char const * hksi_hks_getname(hkbInternal::lua_State * s);
}
// ref: Lua 5.1.5 (MIT), the base of Havok Script
namespace hkbInternal {
extern char DAT_142dfc950[];
extern char DAT_142dfc978[];
extern char DAT_142dfc998[];
extern char DAT_142dfc9b8[];
extern char DAT_142dfc9e8[];
extern char DAT_142c55330[];
typedef void (*hksLogFn)(lua_State*, const char*, ...);
void hksi_hks_dumpstats(lua_State* s)
{
    hks::HksGlobal* g = s->m_global;
    hksLogFn log = (hksLogFn)g->m_logFunction;
    unsigned arraySize = g->m_registry.v.table->contiguousArraySize();
    unsigned globalSize = s->globals.v.table->m_mask + 1;
    unsigned stringSize = g->m_stringTable.m_mask + 1;
    unsigned scount = g->m_stringTable.m_count;
    unsigned __int64 hw = g->m_memory.m_highwatermark;
    log(s, DAT_142dfc950, hksi_hks_getname(g->m_root));
    log(s, DAT_142dfc978, arraySize);
    log(s, DAT_142dfc998, globalSize);
    log(s, DAT_142dfc9b8, stringSize, scount);
    log(s, DAT_142dfc9e8, hw >> 10);
    log(s, DAT_142c55330);
}
}
}   // namespace f4m_141a043c0

// @f4 0x141a044c0
namespace f4m_141a044c0 {
int FUN_141a1e4f0(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName);

int FUN_141a044c0(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName)
{
    return FUN_141a1e4f0(pState, pOptions, pReader, pReaderData, pChunkName ? pChunkName : "?");
}
}   // namespace f4m_141a044c0

// @f4 0x141a044f0
namespace f4m_141a044f0 {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
class HksStateSettings;
struct lua_State;
namespace hks {
enum AllocTypes {};
struct HashTable;
class MemoryManager;
class StaticStringCache;
class StringTable;
}
}
namespace hkbInternal { int hksi_lua_gc(hkbInternal::lua_State *, int, int); }
namespace hkbInternal { void hksi_hks_setname(hkbInternal::lua_State *, char const *); }
namespace hkbInternal { namespace hks { void * getMemoryNoHeader(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes); }}
namespace hkbInternal { hkbInternal::lua_State * hksi_hks_newstate(hkbInternal::HksStateSettings const & settings); }
namespace hkbInternal {
namespace hks {
struct HashTable {
public:
    static hkbInternal::hks::HashTable * Create(hkbInternal::lua_State *, unsigned int, unsigned int);
};
class MemoryManager {
public:
    hkbInternal::lua_State * allocateMainState();
};
class StaticStringCache {
public:
    void initialize(hkbInternal::lua_State *);
};
class StringTable {
public:
    void init(hkbInternal::lua_State *, unsigned int);
};
}
}

extern uint8_t DAT_141a43190;

void FUN_141a05fd0(uint8_t *, vfunc_t *, uint8_t *);

void FUN_141a0a680(uint8_t *, uint8_t *, int, int, vfunc_t *, int);

uint8_t FUN_141a42f70(uint8_t *, uint8_t *);

struct Callbacks40 {
    uint64_t entries[5];
};

// src: PC_PDB_2019 0x141a044f0
hkbInternal::lua_State * hkbInternal::hksi_hks_newstate(hkbInternal::HksStateSettings const & settings)
{
    uint8_t * a1 = (uint8_t *)&settings;
    uint8_t *self;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;

    self = (uint8_t *)(*(uint64_t (**)(uint64_t, uint64_t, uint64_t, uint64_t))(a1 + 8))(*(uint64_t *)(a1 + 0x10),0,0,0x5a8);
    memset(self,0,0x5a8);
    *(uint32_t *)(self + 0x590) = *(uint32_t *)(a1 + 0x70);
    *(uint64_t *)(self + 0x598) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x580) = *(uint64_t *)(a1 + 0x18);
    *(Callbacks40 *)(self + 0x558) = *(Callbacks40 *)(a1 + 0x40);
    *(uint32_t *)(self + 0x1c0) = *(uint32_t *)(a1 + 0x80);
    *(uint32_t *)(self + 0x5a0) = *(uint32_t *)(a1 + 0x84);
    FUN_141a05fd0(self,*(vfunc_t **)(a1 + 8), *(uint8_t **)(a1 + 0x10));
    v1 = ((uint8_t *)(((hkbInternal::hks::MemoryManager *)(self))->allocateMainState()));
    memset(v1 + 0x10,0,0xd8);
    *(uint8_t **)(self + 0x200) = v1;
    *(uint8_t **)(v1 + 0x10) = self;
    *(uint32_t *)(v1 + 0xc0) = 2;
    *(uint32_t *)(self + 0x1c4) = 1;
    FUN_141a0a680((uint8_t *)(self + 0x58),v1,*(int *)a1,*(int *)(a1 + 4), (vfunc_t *)&DAT_141a43190,*(int *)(a1 + 0x88));
    FUN_141a42f70(v1,v1);
    ((hkbInternal::hks::StringTable *)((uint8_t *)(self + 0x1a8)))->init((hkbInternal::lua_State *)(v1), *(uint32_t *)(a1 + 0x38));
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, *(uint32_t *)(a1 + 0x30))));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1d0) = v2;
    *(uint32_t *)(*(int64_t *)(v1 + 0x10) + 0x1c8) = 5;
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, 0x10)));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1e8) = v2;
    v3 = ((uint8_t *)(hkbInternal::hks::getMemoryNoHeader((hkbInternal::lua_State *)(v1), 0x80, (hkbInternal::hks::AllocTypes)(0x13))));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1d8) = v3;
    *(uint16_t *)(*(int64_t *)(v1 + 0x10) + 0x1e0) = 0;
    *(uint16_t *)(*(int64_t *)(v1 + 0x10) + 0x1e2) = 0x10;
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, *(uint32_t *)(a1 + 0x34))));
    *(uint8_t **)(v1 + 0x78) = v2;
    *(uint32_t *)(v1 + 0x70) = 5;
    ((hkbInternal::hks::StaticStringCache *)((uint8_t *)(self + 0x208)))->initialize((hkbInternal::lua_State *)(v1));
    hkbInternal::hksi_hks_setname((hkbInternal::lua_State *)(v1), (char const *)(*(char **)(a1 + 0x28)));
    *(uint64_t *)(*(int64_t *)(v1 + 0x10) + 0x178) = *(uint64_t *)(a1 + 0x78);
    hkbInternal::hksi_lua_gc((hkbInternal::lua_State *)(v1), 1, 1);
    return (hkbInternal::lua_State *)(v1);
}
}   // namespace f4m_141a044f0

// @f4 0x141a04730
namespace f4m_141a04730 {
namespace hkbInternal {

struct HksObj_141a04730 {
    uint32_t t;
    void* v;
};

struct HksGC_141a04730 {
    uint8_t pad00[0x60];
    uint32_t mode;
};

struct HksGlobal_141a04730 {
    uint8_t pad00[0x58];
    HksGC_141a04730 gc;
    uint8_t padbc[0xec];
    uint8_t stringTable[1];
};

struct lua_State_141a04730 {
    uint8_t pad00[0x10];
    HksGlobal_141a04730* m_global;
    uint8_t pad18[0x90];
    void* name;
};

extern "C" {
void* __fastcall FUN_141a06740(void* st, lua_State_141a04730* s, const char* str, size_t len, uint32_t hash);
void __fastcall FUN_141a0a4a0(HksGC_141a04730* gc, lua_State_141a04730* s, const HksObj_141a04730* obj);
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

// Interns a Lua state name string, assigns it, and notifies the GC write barrier if active.
// src: PC_PDB_2019 0x141a04730
void hksi_hks_setname(lua_State_141a04730* s, const char* name) {
    size_t len = strlen(name);
    HksGlobal_141a04730* g = s->m_global;
    void* istr = FUN_141a06740(g->stringTable, s, name, len, stringHash_inline(name, len));
    s->name = istr;
    HksGC_141a04730* gc = &s->m_global->gc;
    HksObj_141a04730 obj;
    obj.t = 4;
    obj.v = istr;
    if (gc->mode == 1) {
        FUN_141a0a4a0(gc, s, &obj);
    }
}

} // namespace hkbInternal
}   // namespace f4m_141a04730

// @f4 0x141a049f0
namespace f4m_141a049f0 {
namespace hkbInternal
{
	struct InternString
	{
		uint8_t unk00[0x14];
		char m_data[1];  // 14
	};

	struct lua_State
	{
		uint8_t unk00[0xA8];
		InternString* m_name;  // A8
	};

	const char* hksi_hks_getname(lua_State* s);

	// src: PC_PDB_2019 0x141a049f0
	const char* hksi_hks_getname(lua_State* s)
	{
		return s->m_name->m_data;
	}
}
}   // namespace f4m_141a049f0

// @f4 0x141a04a10
namespace f4m_141a04a10 {
namespace hkbInternal {
struct lua_State;
namespace hks {
class HeapVisualizer {
public:
    HeapVisualizer(lua_State* s, const char* filename);
    virtual ~HeapVisualizer();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}
void hksi_hks_graphheap(lua_State* s, const char* filename);
}

// src: PC_PDB_2019 0x141a04a10
void hkbInternal::hksi_hks_graphheap(lua_State* s, const char* filename) {
    hks::HeapVisualizer visualizer(s, filename);
}
}   // namespace f4m_141a04a10

// @f4 0x141a04a40
namespace f4m_141a04a40 {
struct MemoryAllocationsByType_141a04a40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();

    void* unk08_field;          
    void* owner;                
    void* buckets[0x17];        
    void* buckets2[0x17];       
};

extern void* DAT_142dfa5e8;
extern void* DAT_142df8fb8;

void FUN_141a347f0(MemoryAllocationsByType_141a04a40* self, void* owner);
void FUN_141a36760(MemoryAllocationsByType_141a04a40* self, void* owner, void* visitor);
void FUN_141a34760(MemoryAllocationsByType_141a04a40* self);

void FUN_141a04a40(void* owner, void* visitor)
{
    MemoryAllocationsByType_141a04a40 state;
    *(void**)&state = &DAT_142dfa5e8;
    state.unk08_field = 0;
    state.owner = owner;

    for (int i = 0; i < 0x17; ++i)
    {
        state.buckets[i] = 0;
        state.buckets2[i] = 0;
    }

    FUN_141a347f0(&state, owner);
    FUN_141a36760(&state, owner, visitor);
    *(void**)&state = &DAT_142df8fb8;
    FUN_141a34760(&state);
}
}   // namespace f4m_141a04a40

// @f4 0x141a04ad0
namespace f4m_141a04ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_141a04ad0(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace f4m_141a04ad0

// @f4 0x141a04ae0
namespace f4m_141a04ae0 {
struct Record_141a04ae0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned int unkd0;
    int value;
};
int FUN_141a04ae0(const Record_141a04ae0* record)
{
    return record->value;
}
}   // namespace f4m_141a04ae0

// @f4 0x141a04af0
namespace f4m_141a04af0 {
struct Record_141a04af0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    int value;
};
int FUN_141a04af0(const Record_141a04af0* record)
{
    return record->value;
}
}   // namespace f4m_141a04af0

// @f4 0x141a04b00
namespace f4m_141a04b00 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
};


int FUN_141a04b00(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    apArg1->md4 = apArg4;
    apArg1->me0 = 0;
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->md8 = 0;
            apArg1->mc8 = apArg2;
            apArg1->md0 = apArg3;
            return 1;
        }
    }
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return 1;
}
}   // namespace f4m_141a04b00

// @f4 0x141a04b50
namespace f4m_141a04b50 {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct CallStackStub {
    uint8_t unk00[0x30];
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x18];
    CallStackStub m_callStack;
    ApiStackStub m_apistack;
    uint8_t unk68[0xe8 - 0x68];
};

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int ishksfunc;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int callstack_level;
    int is_tail_call;
};

void FUN_141a05f20(char* dst, size_t size, const char* src);
int FUN_141a2f280(lua_State* s, uint64_t value, lua_Debug* ar, const char* what);
int FUN_141a2f460(lua_State* s, uint64_t value, lua_Debug* ar, const char* what);

namespace hks {
struct lua_State;
struct HksObject;
HksObject* getFunction(void* callStack, lua_State* s, int level);
}

extern "C" {
extern const char DAT_142c4bb83[];
extern const char DAT_142df8a70[];
extern const char DAT_142df8a78[];
extern const char DAT_142df8a88[];
}

// src: PC_PDB_2019 0x141a04b50
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
{
    HksObject func;
    if (*what == '>') {
        if (static_cast<int>(s->m_apistack.top - s->m_apistack.base) < 1) {
            return 0;
        }
        HksObject* top = s->m_apistack.top - 1;
        func = *top;
        what++;
        s->m_apistack.top = top;
        ar->is_tail_call = 0;
        ar->callstack_level = -1;
    } else {
        if (ar->is_tail_call != 0) {
            ar->what = DAT_142df8a70;
            ar->source = DAT_142df8a78;
            FUN_141a05f20(ar->short_src, 512, DAT_142df8a88);
            ar->namewhat = DAT_142c4bb83;
            ar->name = DAT_142c4bb83;
            int pushLines = 0;
            int pushFunc = 0;
            for (; *what; what++) {
                if (*what == 'f') {
                    pushFunc = 1;
                } else if (*what == 'L') {
                    pushLines = 1;
                }
            }
            if (pushFunc) {
                HksObject* top = s->m_apistack.top;
                HksObject* next = top + 1;
                *(uint32_t*)top = 0;
                s->m_apistack.top = next;
            }
            if (pushLines) {
                HksObject* top = s->m_apistack.top;
                HksObject* next = top + 1;
                *(uint32_t*)top = 0;
                s->m_apistack.top = next;
            }
            return 1;
        }
        func = *reinterpret_cast<HksObject*>(hks::getFunction(&s->m_callStack, reinterpret_cast<hks::lua_State*>(s), ar->callstack_level));
    }

    switch (static_cast<uint32_t>(func.t) & 0xf) {
    case 9:
        return FUN_141a2f460(s, func.v, ar, what);
    case 10:
        return FUN_141a2f280(s, func.v, ar, what);
    }
    return 0;
}

}
}   // namespace f4m_141a04b50

// @f4 0x141a04ce0
namespace f4m_141a04ce0 {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        struct HksGlobal;

        struct ChunkHeader
        {
            ChunkHeader* m_next;
            size_t m_flags;
        };

        class CallStack
        {
        public:
            HksObject* getBase(lua_State* s, int level) const;

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    struct lua_Debug
    {
        int event;
        const char* name;
        const char* namewhat;
        const char* what;
        const char* source;
        int currentline;
        int nups;
        int nparams;
        int ishksfunc;
        int linedefined;
        int lastlinedefined;
        char short_src[512];
        int callstack_level;
        int is_tail_call;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    // getlocal (file-static in hks, so it has no symbol)
    const char* FUN_141a2ecb0(lua_State* s, lua_Debug* ar, int n);

    // Pushes local n of the activation described by ar; returns its name (null if there is none).
    // src: PC_PDB_2019 0x141a04ce0
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        const char* name = FUN_141a2ecb0(s, ar, n);
        if (name)
        {
            hks_pushobject(s, *(s->m_callStack.getBase(s, ar->callstack_level) + (n - 1)));
        }
        return name;
    }
}
}   // namespace f4m_141a04ce0

// @f4 0x141a04d70
namespace f4m_141a04d70 {
// src: PC_PDB_2019 0x141a04d70
namespace hkbInternal {

struct lua_State;

struct lua_Debug {
	int event;
	const char* name;
	const char* namewhat;
	const char* what;
	const char* source;
	int currentline;
	int nups;
	int nparams;
	int ishksfunc;
	int linedefined;
	int lastlinedefined;
	char short_src[512];
	int callstack_level;
	int is_tail_call;
};

namespace hks {
struct CallStack {
	__int64 m_begin;
	__int64 m_pad;
	__int64 m_end;
	int getTailCallDepth(int) const;
};
}

struct lua_State {
	char pad0[16];
	void* m_global;
	hks::CallStack m_callStack;
	char pad1[0x100];
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar)
{
	ar->currentline = -1;
	ar->linedefined = -1;
	ar->lastlinedefined = -1;
	ar->namewhat = "";
	ar->name = 0;
	ar->what = 0;
	ar->source = 0;
	ar->nups = 0;
	ar->nparams = 0;
	ar->short_src[0] = 0;
	ar->callstack_level = -1;
	ar->is_tail_call = -1;

	if (level < 0)
		return 0;

	int n = (int)((s->m_callStack.m_end - s->m_callStack.m_begin) / 24);

	for (int i = n; i >= 0; --i) {
		int d = s->m_callStack.getTailCallDepth(i) + 1;
		if (level < d) {
			ar->callstack_level = i;
			ar->is_tail_call = (level > 0);
			return 1;
		}
		level -= d;
	}
	return 0;
}

}
}   // namespace f4m_141a04d70

// @f4 0x141a04e70
namespace f4m_141a04e70 {
// src: PC_PDB_2019 0x141a04e70

struct TValue {
    int tt;
    int pad;
    uint64_t value;
};

struct TString {
    uint8_t unk00[0x14];
    char str[1];         // +0x14
};

struct UpVal {
    uint64_t unk00[4];
    TValue* v;           // +0x20
};

struct UpValNames {
    uint64_t unk00[3];
    int count;           // +0x18
    int pad1c;
    TString** names;     // +0x20
};

struct Proto {
    uint64_t unk00[2];
    uint16_t nups;       // +0x10
    uint16_t unk12[3];
    uint64_t unk18[6];
    UpValNames* upvalues; // +0x48
};

struct CClosure {
    uint64_t unk00[3];
    uint64_t env;        // +0x18
    int16_t nupvalues;   // +0x20
    int16_t unk22[3];
    uint64_t unk28;
    TValue upvalue[1];   // +0x30
};

struct LClosure {
    uint64_t unk00[2];
    Proto* p;            // +0x10
    uint64_t unk18[4];
    UpVal* upvals[1];    // +0x38
};

struct global_State {
    uint64_t unk00[57];
    TValue l_registry;   // +0x1c8
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    uint64_t unk18[6];
    TValue* top;         // +0x48
    TValue* base;        // +0x50
    uint64_t unk58[3];
    TValue l_gt;         // +0x70
    TValue env;          // +0x80
};

const char* FUN_141a04e70(lua_State* L, int funcindex, int n) {
    TValue* o;
    if (funcindex > -10000) {
        if (funcindex > 0) {
            o = L->base + funcindex - 1;
        } else {
            o = L->top + funcindex;
        }
    } else if (funcindex == -10000) {
        o = &L->l_G->l_registry;
    } else if (funcindex == -10002) {
        o = &L->l_gt;
    } else if (funcindex == -10001) {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value);
        uint64_t env = func->env;
        o = &L->env;
        o->tt = 5;
        L->env.value = env;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value);
        o = &func->upvalue[(-10002 - funcindex) - 1];
    }

    int t = o->tt & 0xf;
    if (t == 10) {
        CClosure* c = reinterpret_cast<CClosure*>(o->value);
        if (n <= 0 || n > c->nupvalues) {
            return 0;
        }
        TValue* top = L->top;
        *top = c->upvalue[n - 1];
        L->top = top + 1;
        return "";
    }
    if (t == 9) {
        LClosure* lcl = reinterpret_cast<LClosure*>(o->value);
        Proto* p = lcl->p;
        if (n <= 0 || n > p->nups) {
            return 0;
        }
        TValue* top = L->top;
        *top = *lcl->upvals[n - 1]->v;
        L->top = top + 1;
        if (p->upvalues && p->upvalues->count) {
            return p->upvalues->names[n - 1]->str;
        }
        return "(*stripped)";
    }
    return 0;
}
}   // namespace f4m_141a04e70

// @f4 0x141a04fd0
namespace f4m_141a04fd0 {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;         // 0x00
    union
    {
        void* ptr;
        double n;
    } v;                    // 0x08
};

struct lua_State;
struct lua_Debug
{
    char pad00[0x240];
    int callstack_level;    // 0x240
};

namespace hks {

struct ChunkHeader { char pad[16]; };

struct ApiStack
{
    HksObject* m_top;       // 0x00
    HksObject* m_base;      // 0x08
    char pad10[0x20 - 0x10];
};

struct CallStack
{
    HksObject* getBase(lua_State* s, int level) const;
    char pad[0x30];
};

}

struct lua_State : public hks::ChunkHeader
{
    char pad10[8];
    hks::CallStack m_callStack;     // 0x18
    hks::ApiStack m_apistack;       // 0x48
};

const char* FUN_141a2ecb0(lua_State* s, lua_Debug* ar, int n);

// src: PC_PDB_2019 0x141a04fd0
const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n)
{
    HksObject* top = s->m_apistack.m_top;
    if ((int)(top - s->m_apistack.m_base) < 1)
        return 0;
    const char* name = FUN_141a2ecb0(s, ar, n);
    if (name)
    {
        HksObject value = *(top - 1);
        s->m_apistack.m_top = top - 1;
        HksObject* base = s->m_callStack.getBase(s, ar->callstack_level);
        base[n - 1] = value;
    }
    return name;
}

}
}   // namespace f4m_141a04fd0
