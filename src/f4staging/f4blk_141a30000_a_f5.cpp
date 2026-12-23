// src/f4staging/f4blk_141a30000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a3a260
namespace f4m_141a3a260 {

extern const char DAT_142ce31d8[];
extern const char DAT_142c9d260[];
extern const char DAT_142c4bb83[];
extern const char DAT_142c50118[];
extern const char DAT_142dfb6bc[];
extern const char DAT_142c4c18c[];
extern const char DAT_142c4c16c[];
extern const char DAT_142c55330[];

namespace hkbInternal
{
	struct lua_State;

	struct hksInstruction
	{
		unsigned int code;
	};

	namespace hks
	{
		struct HashTable;
		struct HksClosure;
		struct Method;
		struct HkStack;
	}

	union HksValue
	{
		hks::HksClosure* closure;
		hks::HashTable* table;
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
			struct ActivationRecord;

			ActivationRecord* m_records;
			ActivationRecord* m_lastrecord;
			ActivationRecord* m_current;
			const hksInstruction* m_current_lua_pc;
			const hksInstruction* m_hook_return_addr;
			int m_hook_level;

			void growApiStack(lua_State* s, int extra);
		};

		struct ChunkHeader
		{
			uint64_t m_header0;
			uint64_t m_header8;
		};

		struct Method : public ChunkHeader
		{
			template <class T> struct Array
			{
				unsigned int size;
				T* data;
			};

			struct DebugInfo
			{
				unsigned int line_defined;
				unsigned int last_line_defined;
				Array<unsigned int> lineInfo;
			};

			unsigned short num_upvals;
			unsigned short m_numRegisters;
			unsigned char num_params;
			unsigned char m_flags;
			Array<const hksInstruction> instructions;
			Array<HksObject> constants;
			Array<Method*> children;
			DebugInfo* m_debug;
		};

		struct HksClosure : public ChunkHeader
		{
			Method* m_method;
		};

		struct HksOpcodeDesc
		{
			int unk00;
			int opMode;
			int flag;
			int modeB;
			int modeC;
			int unk14;
			const char* name;
			uint64_t unk20;
			uint64_t unk28;
		};
	}

	struct lua_State : public hks::ChunkHeader
	{
		uint64_t unk10;
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
		uint64_t unk68;
		uint64_t unk70;
		hks::HashTable* m_global;
	};

	void hksi_luaL_checktype(lua_State* s, int narg, int t);
	int hksi_luaL_error(lua_State* s, const char* fmt, ...);
	const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* def, unsigned __int64* len);
	void hksi_lua_createtable(lua_State* s, int narr, int nrec);
	void hks_obj_rawseti(lua_State* s, const HksObject* tbl, int key, const HksObject* value);
	void hksi_lua_call(lua_State* s, int nargs, int nresults);
	void hksi_hksL_checktable(lua_State* s, int narg);
	void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
	const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
	void hksi_lua_concat(lua_State* s, int n);
	void hksi_lua_setfield(lua_State* s, int idx, const char* k);
	void hksi_hks_pushnamedcclosure(lua_State* s, int (*func)(lua_State*), int n, const char* functionName, int treatClosureAsFuncForProf);

	// hkbInternal::hks_obj_topointer
	const void* FUN_141a51170(const HksObject* obj);

	namespace hks
	{
		HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
		void inspectPrintRK(lua_State* s, HkStack* m, unsigned int v, unsigned __int64* sc);
		int debug_inspect(lua_State* s);
	}
}

extern const char DAT_142df36e0[];
extern const char DAT_142db89f4[];

namespace hkbInternal
{
	namespace hks
	{
		struct InternString
		{
			uint64_t m_header0;
			uint64_t m_lengthbits;
			uint32_t m_hash;
			char m_data[4];
		};
	}

	const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
}

// Q14: stand-in body of the same-unit callee that prints one constant
void FUN_141a39f90(hkbInternal::lua_State* s, hkbInternal::HksObject k, unsigned __int64* sc)
{
	using namespace hkbInternal;
	unsigned int type = k.t & 0xf;
	if (type == 0)
	{
		hksi_lua_pushlstring(s, DAT_142df36e0, 3);
		++*sc;
	}
	else if (type == 3)
	{
		HksObject* top = s->m_apistack.top;
		top->v.native = k.v.native;
		top->t = 3;
		s->m_apistack.top = top + 1;
		if (top >= s->m_apistack.base)
			hks_obj_tolstring(s, top, 0);
		++*sc;
	}
	else if (type == 4)
	{
		hks::InternString* str = (hks::InternString*)k.v.ptr;
		if ((str->m_lengthbits & 0x3fffffffffffffffull) <= 8)
		{
			hksi_lua_pushfstring(s, "'%s'", str->m_data);
			++*sc;
		}
		else
		{
			hksi_lua_pushlstring(s, DAT_142db89f4, 1);
			++*sc;
			hksi_lua_pushlstring(s, ((hks::InternString*)k.v.ptr)->m_data, 8);
			++*sc;
			hksi_lua_pushlstring(s, "...'", 4);
			++*sc;
		}
	}
	else if (type == 1)
	{
		if (k.v.boolean)
			hksi_lua_pushlstring(s, "true", 4);
		else
			hksi_lua_pushlstring(s, "false", 5);
		++*sc;
	}
	else if (type == 2)
	{
		hksi_lua_pushfstring(s, "LightUserData: %x", k.v.ptr);
	}
}

// Q14: stand-in body of the same-unit callee hkbInternal::hks::inspectPrintKBx
void FUN_141a3a140(hkbInternal::lua_State* s, hkbInternal::hks::Method* m, unsigned int v, unsigned __int64* sc)
{
	hkbInternal::hksi_lua_pushfstring(s, ", K(%d)#", v);
	++*sc;
	FUN_141a39f90(s, m->constants.data[v], sc);
}

namespace hkbInternal { namespace hks {
	struct HkStack : public ChunkHeader
	{
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
		uint64_t unk28;
		HksObject* constants;
	};

	// Q14: stand-in body of the same-unit callee
	void inspectPrintRK(lua_State* s, HkStack* m, unsigned int v, unsigned __int64* sc)
	{
		hksi_lua_pushlstring(s, ", ", 2);
		++*sc;
		if (v >= 0x100)
		{
			hksi_lua_pushfstring(s, "K(%d)#", v & 0xff);
			++*sc;
			FUN_141a39f90(s, m->constants[v & 0xff], sc);
		}
		else
		{
			hksi_lua_pushfstring(s, "R(%d)", v);
			++*sc;
		}
	}
}}

extern const hkbInternal::hks::HksOpcodeDesc DAT_14383c160[];

namespace hkbInternal { namespace hks {

	// Q14: instruction field accessors of the script VM; each field is read as a 16-bit value
	static inline unsigned short getOpcode(const hksInstruction* pc) { return (unsigned short)((pc->code >> 25) & 0x7f); }
	static inline unsigned short getArgA(const hksInstruction* pc) { return (unsigned short)(pc->code & 0xff); }
	static inline unsigned short getArgB(const hksInstruction* pc) { return (unsigned short)((pc->code >> 17) & 0xff); }
	static inline unsigned short getArgB9(const hksInstruction* pc) { return (unsigned short)((pc->code >> 17) & 0x1ff); }
	static inline unsigned short getArgC(const hksInstruction* pc) { return (unsigned short)((pc->code >> 8) & 0xff); }
	static inline unsigned short getArgC9(const hksInstruction* pc) { return (unsigned short)((pc->code >> 8) & 0x1ff); }
	static inline unsigned int getArgBx(const hksInstruction* pc) { return (pc->code >> 8) & 0x1ffff; }

	// Q14: stand-ins for the interpreter's inline stack helpers
	static inline void pushnil(lua_State* s)
	{
		HksObject* top = s->m_apistack.top;
		top->t = 0;
		s->m_apistack.top = top + 1;
	}

	static inline void pushstring(lua_State* s, const char* str)
	{
		if (str == 0)
			pushnil(s);
		else
			hksi_lua_pushlstring(s, str, strlen(str));
	}

	static inline void pushnumber(lua_State* s, unsigned int n)
	{
		HksObject* top = s->m_apistack.top;
		top->t = 3;
		top->v.number = (float)n;
		s->m_apistack.top = top + 1;
	}

	static inline void pushobject(lua_State* s, const HksObject& o)
	{
		HksObject* top = s->m_apistack.top;
		*top = o;
		s->m_apistack.top = top + 1;
	}

	static inline void rawseti(lua_State* s, int n)
	{
		HksObject* top = s->m_apistack.top;
		hks_obj_rawseti(s, top - 2, n, top - 1);
		--s->m_apistack.top;
	}

	// src: PC_PDB_2019 0x141a3a260
	int debug_inspect(lua_State* s)
	{
		hksi_luaL_checktype(s, 1, 6);
		if (s->m_apistack.base >= s->m_apistack.top || (s->m_apistack.base->t & 0xf) != 9)
			hksi_luaL_error(s, "Lua closure expected.");
		if (s->m_apistack.top + 50 > s->m_apistack.alloc_top)
			s->m_callStack.growApiStack(s, 50);
		HksClosure* cl = s->m_apistack.base >= s->m_apistack.top ? 0 : (HksClosure*)FUN_141a51170(s->m_apistack.base);
		Method* m = cl->m_method;
		const char* opts = hksi_luaL_optlstring(s, 2, DAT_142ce31d8, 0);
		{
			HksObject* t = s->m_apistack.top;
			HksObject* newtop = s->m_apistack.base + 2;
			while (t < newtop)
			{
				t->t = 0;
				++t;
			}
			s->m_apistack.top = newtop;
		}
		hksi_lua_createtable(s, 0, 0);
		for (int optIndex = 0; opts[optIndex]; ++optIndex)
		{
			switch (opts[optIndex])
			{
			case 'r':
			{
				HksObject funcObj;
				funcObj.v.closure = createHksClosure(s, m, s->m_global);
				funcObj.t = 9;
				pushobject(s, funcObj);
				hksi_lua_setfield(s, 3, DAT_142c9d260);
				break;
			}
			case 'l':
				if (m->m_debug)
				{
					hksi_lua_createtable(s, m->m_debug->lineInfo.size, 0);
					for (unsigned __int64 i = 0; i < m->m_debug->lineInfo.size; ++i)
					{
						pushnumber(s, m->m_debug->lineInfo.data[i]);
						rawseti(s, (int)i + 1);
					}
				}
				else
				{
					hksi_lua_createtable(s, 0, 0);
				}
				hksi_lua_setfield(s, 3, "lineinfo");
				break;
			case 'c':
				hksi_lua_createtable(s, 0, 0);
				for (unsigned __int64 i = 0; i < m->children.size; ++i)
				{
					hksi_hks_pushnamedcclosure(s, debug_inspect, 0, "debug_inspect", 0);
					HksObject funcObj;
					funcObj.v.closure = createHksClosure(s, m->children.data[i], s->m_global);
					funcObj.t = 9;
					pushobject(s, funcObj);
					pushobject(s, s->m_apistack.base[1]);
					hksi_lua_call(s, 2, 1);
					hksi_hksL_checktable(s, -1);
					rawseti(s, (int)i);
				}
				hksi_lua_setfield(s, 3, "children");
				break;
			case 'b':
			case 'd':
			{
				if (opts[optIndex] == 'b')
					hksi_lua_createtable(s, 0, 0);
				else
					hksi_lua_pushlstring(s, DAT_142c4bb83, 0);
				for (const hksInstruction* pc = m->instructions.data; (unsigned __int64)(pc - m->instructions.data) < m->instructions.size; ++pc)
				{
					size_t op = getOpcode(pc);
					const HksOpcodeDesc* info = &DAT_14383c160[op];
					if (info->opMode == 0 && (info->modeB == 2 || info->modeB == 4))
						pushstring(s, DAT_14383c160[op & ~1].name);
					else
						pushstring(s, info->name);
					hksi_lua_pushlstring(s, DAT_142c50118, 1);
					unsigned __int64 sc = 2;
					if (info->flag)
					{
						hksi_lua_pushlstring(s, DAT_142dfb6bc, 2);
						sc = 3;
					}
					hksi_lua_pushfstring(s, DAT_142c4c18c, getArgA(pc));
					++sc;
					if (info->flag)
					{
						hksi_lua_pushlstring(s, DAT_142c4c16c, 1);
						++sc;
					}
					if (info->opMode == 0)
					{
						if (info->modeB == 1)
						{
							hksi_lua_pushfstring(s, ", %d", getArgB(pc));
							++sc;
						}
						else if (info->modeB == 2)
						{
							hksi_lua_pushfstring(s, ", %d", getArgB9(pc));
							++sc;
						}
						else if (info->modeB == 3)
						{
							hksi_lua_pushfstring(s, ", R(%d)", getArgB(pc));
							++sc;
						}
						else if (info->modeB == 4)
							inspectPrintRK(s, (HkStack*)m, getArgB9(pc), &sc);
						else if (info->modeB == 5)
							inspectPrintRK(s, (HkStack*)m, ((pc->code & 0x1fe0000) | (1u << 25)) >> 17, &sc);

						if (info->modeC == 1)
						{
							hksi_lua_pushfstring(s, ", %d", getArgC(pc));
							++sc;
						}
						else if (info->modeC == 2)
						{
							hksi_lua_pushfstring(s, ", %d", getArgC9(pc));
							++sc;
						}
						else if (info->modeC == 3)
						{
							hksi_lua_pushfstring(s, ", R(%d)", getArgC(pc));
							++sc;
						}
						else if (info->modeC == 4)
							inspectPrintRK(s, (HkStack*)m, getArgC9(pc), &sc);
						else if (info->modeC == 5)
							inspectPrintRK(s, (HkStack*)m, (getArgC(pc)) | (1u << 8), &sc);
					}
					else if (info->opMode == 1)
					{
						if (info->modeB == 5)
							FUN_141a3a140(s, m, getArgBx(pc), &sc);
						else if (info->modeB != 0)
						{
							hksi_lua_pushfstring(s, ", %d", getArgBx(pc));
							++sc;
						}
					}
					else if (info->modeB != 0)
					{
						hksi_lua_pushfstring(s, ", %d", (getArgBx(pc)) - 0xffff);
						++sc;
					}
					if (opts[optIndex] == 'd')
					{
						hksi_lua_pushlstring(s, DAT_142c55330, 1);
						++sc;
					}
					hksi_lua_concat(s, (int)sc);
					if (opts[optIndex] == 'b')
						rawseti(s, (int)(pc - m->instructions.data) + 1);
					else
						hksi_lua_concat(s, 2);
				}
				if (opts[optIndex] == 'b')
					hksi_lua_setfield(s, 3, "bytecode");
				else
					hksi_lua_setfield(s, 3, "disassembly");
				break;
			}
			}
		}
		return 1;
	}
}}
}   // namespace f4m_141a3a260
