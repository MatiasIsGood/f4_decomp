// src/f4staging/f4blk_141a00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <string.h>

// @f4 0x141a07080
namespace f4m_141a07080 {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes {};
class MemoryManager;
class StringTable;
}
}
namespace hkbInternal {
namespace hks {
class MemoryManager {
public:
    void * allocateNoHeader(unsigned __int64, hkbInternal::hks::AllocTypes);
    void release(void *, unsigned __int64, hkbInternal::hks::AllocTypes);
};
class StringTable {
private:
    void grow(hkbInternal::lua_State * s);
};
}
}

// src: PC_PDB_2019 0x141a07080
void hkbInternal::hks::StringTable::grow(hkbInternal::lua_State * s)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)s;
    uint64_t v1;
    int64_t *v2;
    uint64_t *v3;
    int64_t v4;
    int64_t v5;
    int64_t v6;
    uint8_t *v7;
    uint32_t v8;
    uint64_t _Var9;
    int64_t *v10;
    uint64_t v11;
    uint32_t v12;

    v2 = *(int64_t **)self;
    v12 = *(int *)(self + 0xc) + 1;
    _Var9 = (uint64_t)(v12 * 2) << 3;
    v7 = ((uint8_t *)(((hkbInternal::hks::MemoryManager *)(*(uint8_t **)(a1 + 0x10)))->allocateNoHeader(_Var9, (hkbInternal::hks::AllocTypes)(0x1d))));
    *(uint8_t **)self = v7;
    memset(v7,0,_Var9);
    *(uint32_t *)(self + 0xc) = v12 * 2 - 1;
    for (v8 = 0; v8 < *(uint32_t *)(*(int64_t *)(a1 + 0x10) + 0x18c); v8 = v8 + 1) {
        v3 = (uint64_t *)v2[(uint64_t)v8];
        if ((v3 != (uint64_t *)0x0) && ((v3[1] & 0x8000000000000000) == 0)) {
            *v3 = *v3 | 1;
        }
    }
    *(uint32_t *)(*(int64_t *)(a1 + 0x10) + 0x18c) = 0;
    if (v12 != 0) {
        v10 = v2;
        v11 = (uint64_t)v12;
        do {
            v4 = *v10;
            if (v4 != 0) {
                v8 = *(uint32_t *)(v4 + 0x10);
                v1 = *(uint32_t *)(self + 0xc);
                v5 = *(int64_t *)self;
                v6 = *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8);
                while (v6 != 0) {
                    v8 = v8 + 1;
                    v6 = *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8);
                }
                *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8) = v4;
            }
            v10 = v10 + 1;
            v11 = v11 - 1;
        } while (v11 != 0);
    }
    ((hkbInternal::hks::MemoryManager *)(*(uint8_t **)(a1 + 0x10)))->release((void *)((uint8_t *)(v2)), (uint64_t)v12 << 3, (hkbInternal::hks::AllocTypes)(0x1d));
    return;
}
}   // namespace f4m_141a07080

// @f4 0x141a071b0
namespace f4m_141a071b0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

class InternString
{
public:
    char pad0[8];
    uint64_t lengthAndHash;     // 0x08
    char pad10[0x38 - 0x10];
};

class StringTable
{
public:
    InternString* const_intern_inplace(lua_State* s, InternString* str, uint64_t len);
    char pad[0x10];
};

}

struct HksGlobal { char pad[0x1a8]; hks::StringTable m_stringTable; };

struct lua_State
{
    char pad0[0x10];
    HksGlobal* m_global;     // 0x10
};

struct HksObject
{
    int type;
    union { void* p; } v;
};

}

extern hkbInternal::hks::InternString DAT_14383b860[41];

namespace hkbInternal { namespace hks {

class StaticStringCache
{
public:
    void initialize(lua_State* s);
    HksObject m_objects[41];
};

// src: PC_PDB_2019 0x141a071b0
void StaticStringCache::initialize(lua_State* s)
{
    for (int i = 0; i < 41; ++i)
    {
        InternString* str = &DAT_14383b860[i];
        InternString* interned = s->m_global->m_stringTable.const_intern_inplace(s, str, str->lengthAndHash & 0x3fffffffffffffffULL);
        m_objects[i].type = 4;
        m_objects[i].v.p = interned;
    }
}

}}
}   // namespace f4m_141a071b0

// @f4 0x141a07250
namespace f4m_141a07250 {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class Metatable;
        class StructInst;
        struct HashTable;

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 0
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, StructInst* mt, Metamethod m);
        HksObject HKS_METATABLE_GET(const lua_State* s, HashTable* mt, Metamethod m);

        // Looks metamethod m up in a metatable, which is a struct prototype (tagged with bit 0) or a table.
        // src: PC_PDB_2019 0x141a07250
        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m)
        {
            if (reinterpret_cast<size_t>(mt) & 1)
            {
                return HKS_METATABLE_GET(s, reinterpret_cast<StructInst*>(reinterpret_cast<size_t>(mt) & ~size_t(1)), m);
            }
            return HKS_METATABLE_GET(s, reinterpret_cast<HashTable*>(mt), m);
        }
    }
}
}   // namespace f4m_141a07250

// @f4 0x141a072a0
namespace f4m_141a072a0 {
// src: PC_PDB_2019 0x141a072a0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct HashTable { HksObject getByString(HksObject key) const; };
struct HksGlobal { char pad[0x208]; HksObject m_metaNames[1]; };
}
struct ChunkHeader { char pad[0x10]; };
struct lua_State : ChunkHeader { hks::HksGlobal* m_global; };
namespace hks {
HksObject FUN_141a072a0(const lua_State* s, HashTable* mt, int m)
{
  HksObject* names = s->m_global->m_metaNames;
  return mt->getByString(names[m]);
}
}
}
}   // namespace f4m_141a072a0

// @f4 0x141a07300
namespace f4m_141a07300 {
namespace hkbInternal
{
    struct HksObject;
}

extern const hkbInternal::HksObject DAT_145b0a498;

namespace hkbInternal
{
    struct HksObject;
    union HksValue;
    struct lua_State;

    namespace hks
    {
        class InternString;
        class StructInst;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct HksClosure;

        enum Metamethod
        {
            M_MODE = 0,
            M_INDEX = 1,
            M_NEWINDEX = 2,
            M_ADD = 3,
            M_SUB = 4,
            M_MUL = 5,
            M_DIV = 6,
            M_MOD = 7,
            M_POW = 8,
            M_CONCAT = 9,
            M_LEN = 10,
            M_UNM = 11,
            M_LE = 12,
            M_EQ = 13,
            M_LT = 14,
            M_GC = 15,
            M_CALL = 0x10,
            M_VIZ = 0x11,
            M_SELF = 0x12,
            N_METAMETHODS = 0x13
        };

        class ChunkHeader
        {
        public:
            uint64_t m_flags;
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
                for (size_t i = 0; i < m_slotsSize; ++i)
                {
                    if (m_slots[i].m_name == name)
                        return &m_slots[i];
                }
                return 0;
            }

            size_t m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };
    }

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

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        struct HashTable
        {
            HksObject getByString(HksObject name) const;
        };

        class StructInst : public ChunkHeader
        {
        public:
            const StructProto* getProto() const
            {
                return static_cast<const StructProto*>(m_slotStorage[1].ptr);
            }

            HashTable* getBackTable() const
            {
                return m_slotStorage[3].table;
            }

            unsigned int getValueTypePosOffset(size_t index) const
            {
                // Q14: mask the low three bits of the register index to address
                // the block's tag byte directly.
                return reinterpret_cast<const unsigned char*>(&m_slotStorage[index & ~static_cast<size_t>(7)])[index & 7] & 0xf;
            }

            HksObject getPosOffset(size_t index) const
            {
                HksObject result;
                result.t = getValueTypePosOffset(index);
                result.v = m_slotStorage[index];
                return result;
            }

            HksObject getByString(const StructProto* proto, HksObject key) const
            {
                // Q14: copy getPosOffset through a local result to match the
                // stack-slot transfer before writing the hidden return slot.
                HksObject result;
                const StructSlot* slot = proto->findSlot(key.v.str);
                if (slot)
                {
                    result = getPosOffset(slot->m_slotPosIndex);
                    return result;
                }
                HashTable* backTable = getBackTable();
                if (backTable)
                    return backTable->getByString(key);
                return DAT_145b0a498;
            }

            HksValue m_slotStorage[2];
        };

        class StaticStringCache
        {
        public:
            HksObject getRegister(int index) const
            {
                return m_objects[index];
            }

            HksObject m_objects[41];
        };

        struct HksGlobal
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
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            uint64_t unkC8;
            uint64_t unkD0;
            uint64_t unkD8;
            uint64_t unkE0;
            uint64_t unkE8;
            uint64_t unkF0;
            uint64_t unkF8;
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
            uint64_t unk200;
            StaticStringCache m_staticStringCache;
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, StructInst* mt, Metamethod m);
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    // src: PC_PDB_2019 0x141a07300
    HksObject hks::HKS_METATABLE_GET(const lua_State* s, hks::StructInst* mt, hks::Metamethod m)
    {
        // Q14: bind key and proto to locals before calling getByString so
        // proto->m_slotsSize schedules before the key stack copy while keeping
        // the original register allocation.
        HksObject key = s->m_global->m_staticStringCache.getRegister(m);
        const hks::StructProto* proto = mt->getProto();
        return mt->getByString(proto, key);
    }
}
}   // namespace f4m_141a07300

// @f4 0x141a07420
namespace f4m_141a07420 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?grow@CallStack@hks@hkbInternal@@AEAAXPEAUlua_State@3@@Z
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
namespace hkbInternal { namespace hks {
	enum AllocTypes {};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		struct ActivationRecord
		{
			hkbInternal::HksObject* m_base;
			const hkbInternal::hksInstruction* m_returnAddress;
			short m_tailCallDepth;
			short m_numVarargs;
			int m_numExpectedReturns;
		};
	private:
		void grow(hkbInternal::lua_State * s);
	public:
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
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
		void release(void * unused, unsigned __int64 size, hkbInternal::hks::AllocTypes AllocType);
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
	void * getMemoryNoHeader(hkbInternal::lua_State * s, unsigned __int64 size, hkbInternal::hks::AllocTypes allocType);
}}
// ref: Lua 5.1.5 ldo.c luaD_growstack (MIT), the base of Havok Script
void hkbInternal::hks::CallStack::grow(hkbInternal::lua_State * s)
{
    int used = (int)(m_current - m_records) + 1;
    unsigned __int64 oldBytes = m_records == 0 ? 0 : (unsigned __int64)(m_lastrecord - m_records) * sizeof(ActivationRecord);
    int newCount = used * 2;
    m_lastrecord = m_records;
    ActivationRecord* recs = (ActivationRecord*)hkbInternal::hks::getMemoryNoHeader(s, (unsigned __int64)newCount * sizeof(ActivationRecord), (hkbInternal::hks::AllocTypes)16);
    ActivationRecord* old = m_records;
    memcpy(recs, old, (__int64)used * sizeof(ActivationRecord));
    m_records = recs;
    m_lastrecord = recs + newCount;
    m_current = recs + (used - 1);
    s->m_global->m_memory.release(old, oldBytes, (hkbInternal::hks::AllocTypes)16);
}
}   // namespace f4m_141a07420

// @f4 0x141a07540
namespace f4m_141a07540 {
namespace hkbInternal {

struct lua_State;

union HksValue
{
    void* ptr;
    float number;
};

struct HksObject
{
    unsigned int t;         // 0x00
    HksValue v;             // 0x08
};

namespace hks {

struct HksClosure;

struct HksGlobal
{
    char pad00[0x348];
    HksObject argCountKey;  // 0x348
};

struct HashTable
{
    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void arrayInserts(lua_State* s, unsigned int start, unsigned int count, HksObject* values);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;   // 0x10
};

namespace hks {

struct ActivationRecord
{
    char pad00[0x12];
    short numArgs;              // 0x12
};

class CallStack
{
public:
    void createArgTable(lua_State* s, HksClosure* closure, HksObject* destination, HksObject* args);

    ActivationRecord* m_records;        // 0x00
    ActivationRecord* m_lastrecord;     // 0x08
    ActivationRecord* m_current;        // 0x10
};

// src: PC_PDB_2019 0x141a07540
void CallStack::createArgTable(lua_State* s, HksClosure* closure, HksObject* destination, HksObject* args)
{
    int n = m_current->numArgs;
    HashTable* table = HashTable::Create(s, n, 1);
    destination->t = 5;
    destination->v.ptr = table;
    HksObject count;
    count.t = 3;
    count.v.number = (float)n;
    table->tableInsert(s, &s->m_global->argCountKey, &count);
    table->arrayInserts(s, 1, n, args);
}

}
}
}   // namespace f4m_141a07540

// @f4 0x141a075f0
namespace f4m_141a075f0 {
// src: PC_PDB_2019 0x141a075f0
struct lua_State;
struct ActivationRecord { char pad[0x18]; };
struct CallStack {
  ActivationRecord* m_records;
  ActivationRecord* m_lastrecord;
  ActivationRecord* m_current;
  const void* m_current_lua_pc;
  const void* m_x20;
  int m_y28;
};
void* FUN_141a1b3a0(lua_State* L, unsigned long long size, int type);
void FUN_141a075f0(CallStack* self, lua_State* callingState)
{
  void* mem = FUN_141a1b3a0(callingState, 0xc0, 16);
  self->m_y28 = -2;
  self->m_records = (ActivationRecord*)mem;
  self->m_lastrecord = self->m_records + 8;
  self->m_current = self->m_records - 1;
}
}   // namespace f4m_141a075f0

// @f4 0x141a07640
namespace f4m_141a07640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x320];
    unsigned char m320; // +0x320
};

struct Object2
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
};

Object* FUN_141a1b3a0(void*, uint32_t, int);
void FUN_142936d38(Object*, unsigned int, int);

void FUN_141a07640(void* apArg1, void* __restrict apArg2, Object2* apArg3)
{
    Object* result;
    result = (Object*)(FUN_141a1b3a0(apArg2, 0x370, 0xf));
    FUN_142936d38(result, 0, 0x370);
    apArg3->m50 = result;
    apArg3->m48 = result;
    apArg3->m58 = &result->m320;
    apArg3->m60 = result;
}
}   // namespace f4m_141a07640

// @f4 0x141a076a0
namespace f4m_141a076a0 {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_API_STACK = 0x0F
};

extern "C" void* FUN_141a1b3a0(lua_State* s, size_t size, AllocTypes type);
extern "C" void FUN_141a064d0(void* self, void* ptr, size_t size, AllocTypes type);
extern "C" void* FUN_142936d44(void* dst, const void* src, size_t size);
extern "C" void* FUN_142936d38(void* dst, int value, size_t size);

struct HksGlobal {
    uint8_t pad00[0x10];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    union { HksObject* alloc_top; HksObject* volatile vol_alloc_top; };
    HksObject* bottom;
};

struct UpValue {
    uint8_t pad00[0x20];
    HksObject* m_value;
    UpValue* m_next;
};

class CallStack {
public:
    struct ActivationRecord {
        HksObject* m_base;
        uint64_t field08;
        uint64_t field10;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;

    void growApiStack(lua_State* s, int extra);
};

}

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
};

namespace hks {

// src: PC_PDB_2019 0x141a076a0
void CallStack::growApiStack(lua_State* s, int extra) {
    int newCount = static_cast<int>((s->m_apistack.alloc_top - s->m_apistack.bottom) * 2 + 5) + extra;
    size_t newBytes = static_cast<size_t>(static_cast<int64_t>(newCount)) * sizeof(HksObject);
    HksObject* newStack = static_cast<HksObject*>(FUN_141a1b3a0(s, newBytes, ALLOC_API_STACK));

    if (s->m_apistack.top + extra <= s->m_apistack.alloc_top) {
        FUN_141a064d0(s->m_global, newStack, newBytes, ALLOC_API_STACK);
        return;
    }

    HksObject* oldBottom = s->m_apistack.bottom;
    int baseOffset = static_cast<int>(s->m_apistack.base - oldBottom);
    int topOffset = static_cast<int>(s->m_apistack.top - oldBottom);
    unsigned int oldBytes = (oldBottom == NULL)
        ? 0
        : static_cast<unsigned int>((static_cast<int>(s->m_apistack.vol_alloc_top - oldBottom) + 5) * sizeof(HksObject));

    FUN_142936d44(newStack, oldBottom, oldBytes);
    FUN_142936d38(reinterpret_cast<char*>(newStack) + oldBytes, 0, newBytes - oldBytes);

    for (ptrdiff_t i = static_cast<int>(m_current - m_records); i > -1; --i) {
        m_records[i].m_base = newStack + (m_records[i].m_base - oldBottom);
    }

    for (UpValue* uv = s->pending; uv != NULL; uv = uv->m_next) {
        uv->m_value = newStack + static_cast<int>(uv->m_value - oldBottom);
    }

    s->m_apistack.bottom = newStack;
    s->m_apistack.alloc_top = newStack + (static_cast<int64_t>(newCount) - 5);
    s->m_apistack.base = newStack + baseOffset;
    s->m_apistack.top = newStack + topOffset;
    FUN_141a064d0(s->m_global, oldBottom, oldBytes, ALLOC_API_STACK);
}

}
}
}   // namespace f4m_141a076a0

// @f4 0x141a07880
namespace f4m_141a07880 {
extern void FUN_141a07d90(uint64_t, uint64_t);

void FUN_141a07880(int64_t *argument1,uint64_t argument2,int argument3,uint64_t argument4)
{
  FUN_141a07d90((uint64_t)(argument2), (uint64_t)(argument4));
  argument1[2] = *argument1 + (int64_t)argument3 * 0x18;
  return;
}
}   // namespace f4m_141a07880

// @f4 0x141a078c0
namespace f4m_141a078c0 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct HksClosure;
}
struct HksObject {
  unsigned t;
  union {
    hks::HksClosure *closure;
    size_t bits;
  } v;
};

namespace hks {
struct HksClosure {
  char gcHeader[16];
  void *m_method, *m_env;
  unsigned char m_mayHaveUpvalues;
  enum MethodFlags { Vararg = 2, NeedsArgTable = 4 };
  struct MethodCache {
    unsigned char consts[8], inst[8];
    // The cache starts at an odd offset in the closure.
    unsigned char m_numRegisters[2], m_flags, num_params;
    unsigned short registers() const {
      unsigned short count;
      memcpy(&count, m_numRegisters, sizeof(count));
      return count;
    }
  } m_cache;
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
class CallStack {
  struct ActivationRecord {
    HksObject *m_base;
    const hksInstruction *m_returnAddress;
    short m_tailCallDepth, m_numVarargs;
    int m_numExpectedReturns;
  };
  ActivationRecord *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  __forceinline HksObject *adjustLuaParams(lua_State *, HksClosure *,
                                           HksObject *, HksObject *);
  void createArgTable(lua_State *, HksClosure *, HksObject *, HksObject *);

public:
  void growApiStack(lua_State *, int);
  void functionTailCall(lua_State *s, HksObject *function, HksObject *arg_end);
};
}
struct lua_State {
  char gcHeader[16];
  void *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
namespace ktl {
template <class T> void krotate(T *, int, int);
}
namespace hks {
__forceinline HksObject *CallStack::adjustLuaParams(lua_State *s,
                                                    HksClosure *closure,
                                                    HksObject *args,
                                                    HksObject *top) {
  int numParams = closure->m_cache.num_params;
  int registers = closure->m_cache.registers();
  ptrdiff_t size = top - args;
  HksObject *required = top + registers + 1;
  if (required > s->m_apistack.alloc_top) {
    ptrdiff_t argsOffset = args - s->m_apistack.bottom;
    ptrdiff_t topOffset = top - s->m_apistack.bottom;
    growApiStack(s, int(required - s->m_apistack.top));
    args = s->m_apistack.bottom + argsOffset;
    top = s->m_apistack.bottom + topOffset;
  }
  HksObject *base = args + 1;
  if (closure->m_cache.m_flags & HksClosure::Vararg) {
    int extra = int(top - numParams - base);
    extra = extra > 0 ? extra : 0;
    if (extra) {
      m_current->m_numVarargs = short(extra);
      ktl::krotate(args, int(size), extra);
      base += extra;
    }
    if (closure->m_cache.m_flags & HksClosure::NeedsArgTable)
      createArgTable(s, closure, base + numParams, args);
    else
      base[numParams].t = 0;
  }
  s->m_apistack.base = base;
  HksObject *last = base + numParams;
  for (; top < last; ++top)
    top->t = 0;
  s->m_apistack.top = base + registers;
  return base;
}
// src: PC_PDB_2019 0x141a078c0
void CallStack::functionTailCall(lua_State *s, HksObject *function,
                                 HksObject *arg_end) {
  ActivationRecord *record = m_current;
  HksClosure *closure = function->v.closure;
  HksObject *base = s->m_apistack.base - record->m_numVarargs;
  ++record->m_tailCallDepth;
  record->m_numVarargs = 0;
  HksObject *args = base - 1;
  HksObject *top = base - 1;
  while (function != arg_end) {
    *top = *function;
    ++function;
    ++top;
  }
  s->m_apistack.base = base;
  adjustLuaParams(s, closure, args, top);
}
}
}
}   // namespace f4m_141a078c0

// @f4 0x141a07a90
namespace f4m_141a07a90 {
uint64_t FUN_141a07a90(int64_t *argument1,int64_t argument2,int argument3)
{
  if (argument3 == (int)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18)) {
    return *(uint64_t *)(argument2 + 0x50);
  }
  return *(uint64_t *)(*argument1 + ((int64_t)argument3 + 1) * 0x18);
}
}   // namespace f4m_141a07a90

// @f4 0x141a07ae0
namespace f4m_141a07ae0 {
extern uint64_t FUN_141a07a90(uint64_t, uint64_t, uint32_t);

int64_t FUN_141a07ae0(int64_t *argument1,int64_t argument2,int argument3)
{
  int64_t value1;

  if (argument3 == (int)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18)) {
    return *(int64_t *)(argument2 + 0x48);
  }
  value1 = FUN_141a07a90((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(argument3 + 1));
  return value1 + ((int64_t)*(short *)(*argument1 + 0x12 + (int64_t)argument3 * 0x18) + 1) * -0x10;
}
}   // namespace f4m_141a07ae0

// @f4 0x141a07b60
namespace f4m_141a07b60 {
namespace hkbInternal { namespace hks {

struct lua_State;   // src: PDB 1.10.155
struct HksObject;   // src: PDB 1.10.155

extern "C" HksObject* FUN_141a07a90(void* self, lua_State* state, int level);

// CallStack::getFunction  // src: PDB 1.10.155
HksObject* getFunction(void* self, lua_State* state, int level)
{
    return (HksObject*)((char*)FUN_141a07a90(self, state, level) - 16);
}

} }
}   // namespace f4m_141a07b60

// @f4 0x141a07b80
namespace f4m_141a07b80 {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* FUN_141a07b60();

bool FUN_141a07b80()
{
    return ((FUN_141a07b60()->m0 & 0xf) == 9);
}
}   // namespace f4m_141a07b80

// @f4 0x141a07ba0
namespace f4m_141a07ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

Object* FUN_141a07b60();

void* FUN_141a07ba0()
{
    return FUN_141a07b60()->m8;
}
}   // namespace f4m_141a07ba0

// @f4 0x141a07bc0
namespace f4m_141a07bc0 {
struct Object_141a07bc0
{
    uint64_t unk00;
    uint64_t unk08;
    int16_t value;      
};

struct Container_141a07bc0
{
    Object_141a07bc0* entries;   
};

int FUN_141a07bc0(Container_141a07bc0* self, int index)
{
    return self->entries[index].value;
}
}   // namespace f4m_141a07bc0

// @f4 0x141a07be0
namespace f4m_141a07be0 {
extern uint64_t FUN_141a07b80(uint64_t, uint64_t, uint32_t);
extern uint64_t FUN_141a07ba0(uint64_t, uint64_t, uint32_t);

int64_t FUN_141a07be0(int64_t *argument1,int64_t argument2,int argument3)
{
  int64_t value1;
  char value2;
  int64_t value3;

  value2 = (char)FUN_141a07b80((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(argument3));
  if ((value2 != '\0') && (argument3 != -1)) {
    if (argument3 == (int)argument1[5]) {
      return argument1[4];
    }
    if (argument3 == (int)((argument1[2] - *argument1) / 0x18)) {
      return argument1[3];
    }
    value1 = *(int64_t *)(*argument1 + 0x20 + (int64_t)argument3 * 0x18);
    if (value1 != 0) {
      value3 = FUN_141a07ba0((uint64_t)(argument2 + 0x18), (uint64_t)(argument2), (uint32_t)(argument3));
      if (value1 == *(int64_t *)(*(int64_t *)(value3 + 0x10) + 0x20)) {
        return value1;
      }
      return value1 + -4;
    }
  }
  return 0;
}
}   // namespace f4m_141a07be0

// @f4 0x141a07cd0
namespace f4m_141a07cd0 {
struct Container_141a07cd0
{
    void* begin;  
    void* unk08;  
    void* end;    
};

bool FUN_141a07b80(Container_141a07cd0* container, void* item, uint32_t index);

bool FUN_141a07cd0(Container_141a07cd0* container, void* item)
{
    int64_t count = ((char*)container->end - (char*)container->begin) / 24;
    int index = (int)count;
    if (index >= 0)
    {
        do
        {
            if (FUN_141a07b80(container, item, (uint32_t)index))
                return true;
            --index;
        } while (index >= 0);
    }
    return false;
}
}   // namespace f4m_141a07cd0

// @f4 0x141a07d50
namespace f4m_141a07d50 {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            GenericChunkHeader* m_next;
            size_t m_flags;
        };

        struct HksGcWeights
        {
            int m_weight0;
            int m_weight1;
            int m_weight2;
            int m_weight3;
            int m_weight4;
            int m_weight5;
            int m_weight6;
            int m_weight7;
            int m_weight8;
            int m_weight9;
            int m_weight10;
            int m_weight11;
        };

        class MemoryManager;

        class GarbageCollector
        {
        public:
            enum Phase
            {
                PHASE_MARK = 1
            };

            void writeBarrier(const GenericChunkHeader* chunk, const HksObject* value);

            int m_target;
            int m_stepsLeft;
            int m_stepLimit;
            HksGcWeights m_costs;
            int m_unit;
            void* m_jumpPoint;
            lua_State* m_mainState;
            lua_State* m_finalizerState;
            MemoryManager* m_memory;
            int m_phase;
        };

        struct HksGlobal
        {
            void* unk00;
            void* unk08;
            void* unk10;
            void* unk18;
            void* unk20;
            void* unk28;
            void* unk30;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            GarbageCollector m_collector;
        };

        class UpValue : public GenericChunkHeader
        {
        public:
            void close(lua_State* s);

            HksObject m_storage;
            HksObject* loc;
            UpValue* m_next;
        };
    }

    struct lua_State : public hks::GenericChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    // Closes the upvalue: copies the value it points at into its own storage and points at that.
    // src: PC_PDB_2019 0x141a07d50
    void hks::UpValue::close(lua_State* s)
    {
        m_storage = *loc;
        loc = &m_storage;
        GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_phase == GarbageCollector::PHASE_MARK)
        {
            gc.writeBarrier(this, &m_storage);
        }
    }
}
}   // namespace f4m_141a07d50

// @f4 0x141a07d90
namespace f4m_141a07d90 {
struct Node_141a07d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t key;                
    Node_141a07d90* next;        
};

struct Object_141a07d90
{
    uint8_t unk00[0x68];
    Node_141a07d90* head;        
};

void FUN_141a07d50(Node_141a07d90* node, Object_141a07d90* tree);

void FUN_141a07d90(Object_141a07d90* tree, uint64_t key)
{
    Node_141a07d90* node = tree->head;
    Node_141a07d90* prev = node;
    while (node != 0)
    {
        if (node->key >= key)
        {
            FUN_141a07d50(node, tree);
            Node_141a07d90* head = tree->head;
            if (node == head)
            {
                prev = head->next;
                tree->head = prev;
            }
            else
            {
                prev->next = node->next;
            }
        }
        else
        {
            prev = node;
        }
        node = node->next;
    }
}
}   // namespace f4m_141a07d90

// @f4 0x141a07e10
namespace f4m_141a07e10 {
// hkbInternal::hks::UserData::Create  [0x141a07e10, 87 B]


struct lua_State;
struct hkEnvironment;

struct HashTable;

void* FUN_141a1b3b0(lua_State* aplState, unsigned long long auiValue, int aiType);

namespace hkbInternal
{
	namespace hks
	{
		HashTable* FUN_141a2ddc0(lua_State* aplState);

		class UserData
		{
		public:
			void* m_pUnk000;        // +0x00
			UserData* m_pNext;      // +0x08
			HashTable* m_pEnv;  // +0x10
			void* m_pUnk018;        // +0x18

			static UserData* Create(lua_State* aplState, unsigned long long auiValue);
		};
	}
}

namespace hkbInternal
{
	namespace hks
	{
		UserData* UserData::Create(lua_State* aplState, unsigned long long auiValue)
		{
			UserData* pData = (UserData*)FUN_141a1b3b0(aplState, auiValue + 0x20, 0x1b);
			pData->m_pUnk018 = 0;
			pData->m_pEnv = FUN_141a2ddc0(aplState);
			UserData** ppHead = (UserData**)(*(char**)((char*)aplState + 0x10) + 0x1f8);
			pData->m_pNext = *ppHead;
			*ppHead = pData;
			return pData;
		}
	}
}
}   // namespace f4m_141a07e10

// @f4 0x141a07e70
namespace f4m_141a07e70 {
extern void FUN_141a07d90(uint64_t, uint64_t);
extern void FUN_141a320b0(uint64_t);

void FUN_141a07e70(int64_t argument1)
{
  uint8_t *value1;
  int value2;
  uint8_t *value3;

  value3 = (uint8_t *)(*(int64_t *)(argument1 + 0x48) + 0xb0);
  for (value1 = *(uint8_t **)value3; value1 != (uint8_t *)0x0; value1 = *(uint8_t **)(value1 + 0xb0)) {
    if ((*value1 & 1) == 0) {
      FUN_141a07d90((uint64_t)(value1), (uint64_t)(*(uint64_t *)(value1 + 0x60)));
      FUN_141a320b0((uint64_t)(value1));
      *(uint64_t *)value3 = *(uint64_t *)(value1 + 0xb0);
      value2 = *(int *)(argument1 + 0x18);
    }
    else {
      value2 = *(int *)(argument1 + 0x2c);
      value3 = value1 + 0xb0;
    }
    *(int *)(argument1 + 4) = *(int *)(argument1 + 4) - value2;
  }
  return;
}
}   // namespace f4m_141a07e70

// @f4 0x141a07ef0
namespace f4m_141a07ef0 {
// src: PC_PDB_2019 0x141a07ef0
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct HashTable;
        struct MemoryManager;
        struct cclosure;
    }

    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HashTable* table;
        void* ptr;
        unsigned int native;
        float number;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        struct cclosure
        {
            unsigned int m_flags;
        };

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

        struct WeakStack_Entry
        {
            int m_weakness;
            HashTable* m_table;
        };

        struct GarbageCollector
        {
            struct ResumeStack
            {
                void* m_storage;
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
                HashTable** m_storage;
                unsigned __int64 m_numAllocated;
                unsigned __int64 m_numEntries;
            };

            struct WeakStack
            {
                WeakStack_Entry* m_storage;
                int m_numEntries;
                unsigned int m_numAllocated;
            };

            int m_target;
            int m_stepsLeft;
            int m_stepLimit;
            HksGcWeights m_costs;
            int m_unit;
            void* m_jumpPoint;
            hkbInternal::lua_State* m_mainState;
            hkbInternal::lua_State* m_finalizerState;
            MemoryManager* m_memory;
            int m_phase;
            ResumeStack m_resumeStack;
            GreyStack m_greyStack;
            RemarkStack m_remarkStack;
            WeakStack m_weakStack;

            void Resume();   // keeps the layout visible; not defined here

        private:
            void cleanWeakTables();
        };

        hkbInternal::HksObject* FUN_141a1bfa0(HashTable* table, hkbInternal::HksObject* value, hkbInternal::HksObject* key);
        void FUN_141a1d310(HashTable* table, hkbInternal::lua_State* state, const hkbInternal::HksObject* key, const hkbInternal::HksObject* value);
    }
}

extern hkbInternal::HksObject DAT_145b0a498;

// src: reasoned
static inline bool isNilObject(hkbInternal::HksObject object)
{
    return (object.t & 0xF) == 0;
}


// src: PC_PDB_2019 0x141a07ef0
void hkbInternal::hks::GarbageCollector::cleanWeakTables()
{
    hkbInternal::HksObject key;
    hkbInternal::HksObject nilValue = DAT_145b0a498;

    for (int i = 0; i < m_weakStack.m_numEntries; ++i)
    {
        WeakStack_Entry& weakTable = m_weakStack.m_storage[i];
        HashTable* table = weakTable.m_table;
        int weakness = weakTable.m_weakness;

        key = DAT_145b0a498;

        hkbInternal::HksObject value;
        hkbInternal::HksObject entry = *FUN_141a1bfa0(table, &value, &key);
        while (!isNilObject(entry))
        {
            unsigned int type = key.t & 0xF;
            if (((type - 5) & 0xFFFFFFF8) == 0 && type != 11 && (weakness & 2) != 0 && (key.v.cClosure->m_flags & 1) == 0)
            {
                FUN_141a1d310(table, m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }

            type = entry.t & 0xF;
            if (((type - 5) & 0xFFFFFFF8) == 0 && type != 11 && (weakness & 1) != 0 && (entry.v.cClosure->m_flags & 1) == 0)
            {
                FUN_141a1d310(table, m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }

            hkbInternal::HksObject next;
            entry = *FUN_141a1bfa0(table, &next, &key);
        }

        m_stepsLeft -= m_costs.m_traverseWeakTable;
    }

    m_weakStack.m_numEntries = 0;
}
}   // namespace f4m_141a07ef0
