// src/f4staging/f4blk_141a30000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <pshpack1.h>
#include <poppack.h>

// @f4 0x141a35040
namespace f4m_141a35040 {
// Note: Visitor virtual slots visit_children 10 and 21, target 78, pre 117 and post 156 have no PDB name; their types were inferred by elimination from the other 39-type sets. The code only calls slots 23, 62, 101 and 140, which carry PDB names.
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?visit_children@Visitor@hks@hkbInternal@@MEAAXPEAVStructInst@23@@Z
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
	struct ResumeData_Userdata;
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
	class Visitor;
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
namespace hkbInternal { struct lua_State; struct hksInstruction; }
namespace hkbInternal { namespace hks {
	struct ResumeData_Closure;
	struct ResumeData_CClosure;
	struct ResumeData_State;
	struct ResumeData_Table;
	struct WeakStack_Entry;
	struct cclosure;
	class GarbageCollector { public: struct ResumeStack; struct GreyStack; struct RemarkStack; struct WeakStack; };
	class CallStack { public: struct ActivationRecord; };
	struct HksClosure { struct MethodCache; };
	struct Method
	{
		struct DebugInfo;
		struct LocalInfo;
		template<class T> struct Array;
	};
	class Visitor
	{
	public:
		class Node;
		virtual void reset();
		virtual ~Visitor();
	protected:
		virtual void visit_children(lua_State *);
		virtual void visit_children(UpValue *);
		virtual void visit_children(InternString *);
		virtual void visit_children(HashTable *);
		virtual void visit_children(UserData *);
		virtual void visit_children(cclosure *);
		virtual void visit_children(HksClosure *);
		virtual void visit_children(Method *);
		virtual void visit_children(WeakStack_Entry *);
		virtual void visit_children(GarbageCollector::WeakStack &);
		virtual void visit_children(GarbageCollector::GreyStack &);
		virtual void visit_children(StructInst *);
		virtual void visit_children(HksGlobal *);
		virtual void visit_children(LuaPlus::LuaObject *);
		virtual void visit_children(MemoryManager &);
		virtual void visit_children(GarbageCollector &);
		virtual void visit_children(ApiStack &);
		virtual void visit_children(HksObject &);
		virtual void visit_children(StringTable &);
		virtual void visit_children(HksClosure::MethodCache &);
		virtual void visit_children(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void visit_children(Method::Array<HksObject> &);
		virtual void visit_children(Method::Array<Method *> &);
		virtual void visit_children(CallStack &);
		virtual void visit_children(CallStack::ActivationRecord &);
		virtual void visit_children(GarbageCollector::ResumeStack &);
		virtual void visit_children(ResumeData_Entry &);
		virtual void visit_children(ResumeData_State &);
		virtual void visit_children(ResumeData_CClosure &);
		virtual void visit_children(ResumeData_Closure &);
		virtual void visit_children(ResumeData_Table &);
		virtual void visit_children(ResumeData_Userdata &);
		virtual void visit_children(Method::DebugInfo *);
		virtual void visit_children(Method::Array<unsigned int> &);
		virtual void visit_children(Method::Array<InternString *> &);
		virtual void visit_children(Method::Array<Method::LocalInfo> &);
		virtual void visit_children(Method::LocalInfo &);
		virtual void visit_children(StructProto * &);
		virtual void visit_children(ProtoList &);
		virtual void target(LuaPlus::LuaObject *);
		virtual void target(StructProto * &);
		virtual void target(InternString *);
		virtual void target(HashTable *);
		virtual void target(StructInst *);
		virtual void target(UserData *);
		virtual void target(cclosure *);
		virtual void target(Method *);
		virtual void target(WeakStack_Entry *);
		virtual void target(lua_State *);
		virtual void target(GarbageCollector::WeakStack &);
		virtual void target(Method::LocalInfo &);
		virtual void target(HksGlobal *);
		virtual void target(UpValue *);
		virtual void target(Method::DebugInfo *);
		virtual void target(GarbageCollector &);
		virtual void target(ApiStack &);
		virtual void target(HksObject &);
		virtual void target(StringTable &);
		virtual void target(HksClosure::MethodCache &);
		virtual void target(Method::Array<Method *> &);
		virtual void target(CallStack::ActivationRecord &);
		virtual void target(Method::Array<HksObject> &);
		virtual void target(MemoryManager &);
		virtual void target(GarbageCollector::GreyStack &);
		virtual void target(CallStack &);
		virtual void target(ResumeData_Entry &);
		virtual void target(ResumeData_State &);
		virtual void target(GarbageCollector::ResumeStack &);
		virtual void target(ResumeData_Table &);
		virtual void target(ResumeData_CClosure &);
		virtual void target(ResumeData_Userdata &);
		virtual void target(HksClosure *);
		virtual void target(Method::Array<unsigned int> &);
		virtual void target(Method::Array<InternString *> &);
		virtual void target(Method::Array<Method::LocalInfo> &);
		virtual void target(ProtoList &);
		virtual void target(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void target(ResumeData_Closure &);
		virtual void pre(LuaPlus::LuaObject *);
		virtual void pre(StructProto * &);
		virtual void pre(InternString *);
		virtual void pre(HashTable *);
		virtual void pre(StructInst *);
		virtual void pre(UserData *);
		virtual void pre(cclosure *);
		virtual void pre(Method *);
		virtual void pre(WeakStack_Entry *);
		virtual void pre(lua_State *);
		virtual void pre(GarbageCollector::WeakStack &);
		virtual void pre(Method::LocalInfo &);
		virtual void pre(HksGlobal *);
		virtual void pre(UpValue *);
		virtual void pre(Method::DebugInfo *);
		virtual void pre(GarbageCollector &);
		virtual void pre(ApiStack &);
		virtual void pre(HksObject &);
		virtual void pre(StringTable &);
		virtual void pre(HksClosure::MethodCache &);
		virtual void pre(Method::Array<Method *> &);
		virtual void pre(CallStack::ActivationRecord &);
		virtual void pre(Method::Array<HksObject> &);
		virtual void pre(MemoryManager &);
		virtual void pre(GarbageCollector::GreyStack &);
		virtual void pre(CallStack &);
		virtual void pre(ResumeData_Entry &);
		virtual void pre(ResumeData_State &);
		virtual void pre(GarbageCollector::ResumeStack &);
		virtual void pre(ResumeData_Table &);
		virtual void pre(ResumeData_CClosure &);
		virtual void pre(ResumeData_Userdata &);
		virtual void pre(HksClosure *);
		virtual void pre(Method::Array<unsigned int> &);
		virtual void pre(Method::Array<InternString *> &);
		virtual void pre(Method::Array<Method::LocalInfo> &);
		virtual void pre(ProtoList &);
		virtual void pre(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void pre(ResumeData_Closure &);
		virtual void post(LuaPlus::LuaObject *);
		virtual void post(StructProto * &);
		virtual void post(InternString *);
		virtual void post(HashTable *);
		virtual void post(StructInst *);
		virtual void post(UserData *);
		virtual void post(cclosure *);
		virtual void post(Method *);
		virtual void post(WeakStack_Entry *);
		virtual void post(lua_State *);
		virtual void post(GarbageCollector::WeakStack &);
		virtual void post(Method::LocalInfo &);
		virtual void post(HksGlobal *);
		virtual void post(UpValue *);
		virtual void post(Method::DebugInfo *);
		virtual void post(GarbageCollector &);
		virtual void post(ApiStack &);
		virtual void post(HksObject &);
		virtual void post(StringTable &);
		virtual void post(HksClosure::MethodCache &);
		virtual void post(Method::Array<Method *> &);
		virtual void post(CallStack::ActivationRecord &);
		virtual void post(Method::Array<HksObject> &);
		virtual void post(MemoryManager &);
		virtual void post(GarbageCollector::GreyStack &);
		virtual void post(CallStack &);
		virtual void post(ResumeData_Entry &);
		virtual void post(ResumeData_State &);
		virtual void post(GarbageCollector::ResumeStack &);
		virtual void post(ResumeData_Table &);
		virtual void post(ResumeData_CClosure &);
		virtual void post(ResumeData_Userdata &);
		virtual void post(HksClosure *);
		virtual void post(Method::Array<unsigned int> &);
		virtual void post(Method::Array<InternString *> &);
		virtual void post(Method::Array<Method::LocalInfo> &);
		virtual void post(ProtoList &);
		virtual void post(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void post(ResumeData_Closure &);
		template<class T> void visit_item(T* obj);
	public:
		hkbInternal::hks::Visitor::Node* visited;
		hkbInternal::lua_State* m_state;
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
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal { namespace hks {
	enum StructSlotType {};
	class StructSlot
	{
	public:
		hkbInternal::hks::InternString* m_name;
		unsigned short m_protoIndex;
		unsigned char m_type;
		hkbInternal::hks::StructSlotType m_specialSlot;
		unsigned char m_slotIndex;
		unsigned char m_slotPosIndex;
	};
	class StructProto
	{
	public:
		unsigned __int64 m_slotsSize;
		int m_hasMeta;
		int m_hasBacking;
		int m_isForward;
		unsigned short m_protoIndex;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::hks::StructSlot m_slots[1];
	};
}}
namespace hkbInternal { namespace hks {
static inline HksObject getSlotValue(const StructInst* obj, const StructSlot& slot)
{
    unsigned __int64 pos = slot.m_slotPosIndex;
    unsigned __int64 lo = pos & 7;
    unsigned __int64 hi = pos & ~7ull;
    HksObject r;
    r.t = ((const unsigned char*)obj + lo)[0x10 + hi * 8] & 0xf;
    r.v.ptr = obj->m_slotStorage[pos].ptr;
    return r;
}
void Visitor::visit_children(StructInst* obj)
{
    const StructProto* proto = (const StructProto*)obj->m_slotStorage[1].ptr;
    for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i)
    {
        const StructSlot& slot = proto->m_slots[(unsigned char)i];
        if (slot.m_specialSlot == 0)
        {
            HksObject val = getSlotValue(obj, slot);
            if ((val.t & 0xf) != 0)
            {
                HksObject key;
                key.t = 4;
                key.v.str = slot.m_name;
                target(key); pre(key); visit_children(key); post(key);
                target(val); pre(val); visit_children(val); post(val);
            }
        }
    }
    if (proto->m_hasBacking)
    {
        HashTable* t = obj->m_slotStorage[3].table;
        if (t)
            visit_item(t);
    }
    if (proto->m_hasMeta)
    {
        void* m = obj->m_slotStorage[proto->m_slots[1].m_slotPosIndex].ptr;
        if (m)
        {
            if ((unsigned __int64)m & 1)
                visit_item((StructInst*)((unsigned __int64)m & ~1ull));
            else
                visit_item((HashTable*)m);
        }
    }
}
}}
}   // namespace f4m_141a35040

// @f4 0x141a351d0
namespace f4m_141a351d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Visitor;
struct HksGlobal;

struct Visitor
{
    void visit_children(HksGlobal* obj);
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void* vf22(void*);
    virtual void* vf23(void*);
    virtual void vf24();
    virtual void* vf25(void*);
    virtual void* vf26(void*);
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* vf41(void*);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void* vf61(void*);
    virtual void* vf62(void*);
    virtual void vf63();
    virtual void* vf64(void*);
    virtual void* vf65(void*);
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void* vf80(void*);
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void* vf100(void*);
    virtual void* vf101(void*);
    virtual void vf102();
    virtual void* vf103(void*);
    virtual void* vf104(void*);
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void* vf119(void*);
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void* vf139(void*);
    virtual void* vf140(void*);
    virtual void vf141();
    virtual void* vf142(void*);
    virtual void* vf143(void*);
};

struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x14f];
    unsigned char m1a8; // +0x1a8
    uint8_t pad1a9[0x1f];
    unsigned char m1c8; // +0x1c8
    uint8_t pad1c9[0xf];
    unsigned char m1d8; // +0x1d8
    uint8_t pad1d9[0x9];
    unsigned short m1e2; // +0x1e2
    uint8_t pad1e4[0x4];
    void* m1e8; // +0x1e8
    uint8_t pad1f0[0x8];
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    uint8_t pad208[0x380];
    void* m588; // +0x588
};

void* FUN_141a46b40(Visitor*, void*);
void* FUN_141a47140(Visitor*, void*);
void* FUN_141a473b0(Visitor*, void*);
void FUN_141a475d0(Visitor*, void*);

// src: PC_PDB_2019 0x141a351d0
void Visitor::visit_children(HksGlobal* obj)
{
    this->vf65(obj);
    this->vf104(obj);
    this->vf26(obj);
    this->vf143(obj);
    this->vf64(&obj->m58);
    this->vf103(&obj->m58);
    this->vf25(&obj->m58);
    this->vf142(&obj->m58);
    this->vf61(&obj->m1a8);
    this->vf100(&obj->m1a8);
    this->vf22(&obj->m1a8);
    this->vf139(&obj->m1a8);
    this->vf62(&obj->m1c8);
    this->vf101(&obj->m1c8);
    this->vf23(&obj->m1c8);
    this->vf140(&obj->m1c8);
    FUN_141a47140(this, obj->m1f8);
    FUN_141a473b0(this, obj->m200);
    FUN_141a46b40(this, obj->m1e8);
    if (obj->m1e2 > 0)
    {
        this->vf41(&obj->m1d8);
        this->vf80(&obj->m1d8);
        this->vf2(&obj->m1d8);
        this->vf119(&obj->m1d8);
    }
    FUN_141a475d0(this, obj->m588);
}
}   // namespace f4m_141a351d0

// @f4 0x141a353a0
namespace f4m_141a353a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};

void FUN_141a473b0(void*, void*);
void FUN_141a475d0(void*, void*);

void FUN_141a353a0(Object2* apArg1, Object* apArg2)
{
    FUN_141a473b0(apArg1, apArg2->m0);
    apArg1->vf62(&apArg2->m8);
    apArg1->vf101(&apArg2->m8);
    apArg1->vf23(&apArg2->m8);
    apArg1->vf140(&apArg2->m8);
    FUN_141a475d0(apArg1, apArg2->m18);
    FUN_141a475d0(apArg1, apArg2->m20);
}
}   // namespace f4m_141a353a0

// @f4 0x141a35430
namespace f4m_141a35430 {
namespace hkbInternal {
namespace hks {

class MemoryManager;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(MemoryManager& obj);
};

}
}

// The base visitor does not descend into the memory manager.
// src: PC_PDB_2019 0x141a35430
void hkbInternal::hks::Visitor::visit_children(MemoryManager& obj)
{
}
}   // namespace f4m_141a35430

// @f4 0x141a35440
namespace f4m_141a35440 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_141a473b0(uint64_t, uint64_t);

void FUN_141a35440(int64_t *argument1,int64_t argument2)
{
  FUN_141a473b0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x48)));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1b0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2e8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x78)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x420)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x228)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x360)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xf8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x498)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x220)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x358)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xf0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x490)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
  return;
}
}   // namespace f4m_141a35440

// @f4 0x141a355e0
namespace f4m_141a355e0 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_141a355e0(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = argument2[3];
  if (value1 != *argument2) {
    do {
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(value1));
      value1 = value1 + 0x10;
    } while (value1 != *argument2);
  }
  return;
}
}   // namespace f4m_141a355e0

// @f4 0x141a35660
namespace f4m_141a35660 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?visit_children@Visitor@hks@hkbInternal@@MEAAXAEAUHksObject@3@@Z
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
	class Visitor;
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
	class Visitor
	{
	public:
		class Node;
		virtual ~Visitor();
	protected:
		virtual void visit_children(hkbInternal::HksObject & obj);
		template<class T> void visit_item(T* obj);
	public:
		hkbInternal::hks::Visitor::Node* visited;
		hkbInternal::lua_State* m_state;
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
	struct cclosure : public hkbInternal::hks::ChunkHeader
	{
		void* m_function;
		hkbInternal::hks::HashTable* m_env;
		short m_numUpvalues;
		short m_flags;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::HksObject m_upvalues[1];
	};
}}
namespace hkbInternal { namespace hks {
	struct HksClosure : public hkbInternal::hks::ChunkHeader
	{
		struct MethodCache;
		struct MethodCache
		{
			const hkbInternal::HksObject* consts;
			const hkbInternal::hksInstruction* inst;
			unsigned short m_numRegisters;
			unsigned char m_flags;
			unsigned char num_params;
		};
		hkbInternal::hks::Method* m_method;
		hkbInternal::hks::HashTable* m_env;
		unsigned char m_mayHaveUpvalues;
		hkbInternal::hks::HksClosure::MethodCache m_cache;
		hkbInternal::hks::UpValue* m_upvalues[1];
	};
}}
namespace hkbInternal { namespace hks {
	struct UserData : public hkbInternal::hks::ChunkHeader
	{
		hkbInternal::hks::HashTable* m_env;
		hkbInternal::hks::Metatable* m_meta;
		char m_data[8];
	};
}}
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
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal { namespace hks {
void Visitor::visit_children(HksObject& obj)
{
    switch ((int)obj.t & 0xf)
    {
    case 4:
        visit_item(obj.v.str);
        break;
    case 5:
        visit_item(obj.v.table);
        break;
    case 12:
        visit_item(obj.v.tstruct);
        break;
    case 7:
        visit_item(obj.v.userData);
        break;
    case 8:
        visit_item(obj.v.thread);
        break;
    case 9:
        visit_item(obj.v.closure);
        break;
    case 10:
        visit_item(obj.v.cClosure);
        break;
    default:
        break;
    }
}
}}
}   // namespace f4m_141a35660

// @f4 0x141a35700
namespace f4m_141a35700 {
struct InternString
{
    uint64_t dummy;
};

struct StringTable
{
    InternString** m_data;
    uint32_t m_count;
    uint32_t m_mask;
};

void FUN_141a4ca10(int64_t a1, uint64_t a2);
uint64_t FUN_141a4d000(uint64_t* a1, uint64_t a2);

struct Node
{
    const void* obj;
    Node* left;
    Node* right;
};

struct Visitor
{
    void** vtbl;
    Node* visited;

    void FUN_141a35700(StringTable& obj) const;
};

void Visitor::FUN_141a35700(StringTable& obj) const
{
    for (uint32_t i = 0; i < obj.m_mask + 1; ++i)
    {
        if (obj.m_data[obj.m_mask & i] != 0)
        {
            InternString* s = obj.m_data[obj.m_mask & i];
            ((void (*)(const Visitor*, const void*))vtbl[0x268 / 8])(this, s);
            if (s != 0)
            {
                Node* node = visited;
                if (node != 0)
                {
                    const void* val = node->obj;
                    char found;
                    if (s < val && node->left != 0)
                    {
                        found = (char)FUN_141a4d000((uint64_t*)node->left, (uint64_t)s);
                    }
                    else if (s > val && node->right != 0)
                    {
                        found = (char)FUN_141a4d000((uint64_t*)node->right, (uint64_t)s);
                    }
                    else
                    {
                        found = (s == val);
                    }
                    if (found != 0)
                    {
                        continue;
                    }
                }
                FUN_141a4ca10((int64_t)this, (uint64_t)s);
                ((void (*)(const Visitor*, const void*))vtbl[0x3a0 / 8])(this, s);
                ((void (*)(const Visitor*, const void*))vtbl[0x130 / 8])(this, s);
                ((void (*)(const Visitor*, const void*))vtbl[0x4d8 / 8])(this, s);
            }
        }
    }
}
}   // namespace f4m_141a35700

// @f4 0x141a35810
namespace f4m_141a35810 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject)
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

}
}

// The base visitor does not descend into arrays.
// src: PC_PDB_2019 0x141a35810
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::Method::Array<hkbInternal::HksObject>& obj)
{
}
}   // namespace f4m_141a35810

// @f4 0x141a35820
namespace f4m_141a35820 {
namespace hkbInternal {

struct hksInstruction;

namespace hks {

struct Method {
    template <class T>
    struct Array;
};

struct Visitor {
    virtual void visit_children(Method::Array<const hkbInternal::hksInstruction>& obj);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35820
void hkbInternal::hks::Visitor::visit_children(
    hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction>&)
{
}
}   // namespace f4m_141a35820

// @f4 0x141a35830
namespace f4m_141a35830 {
// src: PC_PDB_2019 0x141a35830
// hkbInternal::hks::Visitor::visit_children, virtual function slot 19.
// The default implementation visits nothing.

namespace hkbInternal {

struct HksObject;

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

void Visitor::visit_children(Method::Array<hkbInternal::HksObject>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a35830

// @f4 0x141a35840
namespace f4m_141a35840 {
typedef uint64_t code_t(...);

void FUN_141a4ca10(int64_t a1, uint64_t a2);
uint64_t FUN_141a4d000(uint64_t *a1, uint64_t a2);

void FUN_141a35840(int64_t *a1, uint32_t *a2)
{
    uint64_t u1;
    uint64_t *pu2;
    uint64_t u3;
    char c4;
    uint32_t u6;

    u6 = 0;
    if (*a2 <= u6)
    {
        return;
    }
    do
    {
        u1 = *(uint64_t *)(*(int64_t *)(a2 + 2) + (uint64_t)u6 * 8);
        (**(code_t **)(*a1 + 0x238))(a1, u1);
        if (u1 != 0)
        {
            pu2 = (uint64_t *)a1[1];
            if (pu2 != (uint64_t *)0x0)
            {
                u3 = *pu2;
                if ((u1 < u3) && (pu2[1] != 0))
                {
                    c4 = (char)(FUN_141a4d000((uint64_t *)(pu2[1]), u1));
                }
                else if ((u1 > u3) && (pu2[2] != 0))
                {
                    c4 = (char)(FUN_141a4d000((uint64_t *)(pu2[2]), u1));
                }
                else
                {
                    c4 = u1 == u3;
                }
                if (c4 != '\0')
                {
                    goto LAB_141a35cda;
                }
            }
            FUN_141a4ca10((int64_t)(a1), u1);
            (**(code_t **)(*a1 + 0x370))(a1, u1);
            (**(code_t **)(*a1 + 0x108))(a1, u1);
            (**(code_t **)(*a1 + 0x4a8))(a1, u1);
        }
LAB_141a35cda:
        ++u6;
    } while (u6 < *a2);
}
}   // namespace f4m_141a35840

// @f4 0x141a35930
namespace f4m_141a35930 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_141a35930(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 < argument2[2]) {
    do {
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x1b8)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x2f0)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x80)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x428)))((uint64_t)(argument1), (uint64_t)(value1));
      value1 = value1 + 0x18;
    } while (value1 < argument2[2]);
  }
  return;
}
}   // namespace f4m_141a35930

// @f4 0x141a359b0
namespace f4m_141a359b0 {
namespace hkbInternal {
namespace hks {

struct CallStack {
    struct ActivationRecord {
        // src: PC_PDB_2019 0x141a359b0
    };
};

class Visitor {
public:
    virtual void visit_children(CallStack::ActivationRecord&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a359b0
void hkbInternal::hks::Visitor::visit_children(CallStack::ActivationRecord&) {}
}   // namespace f4m_141a359b0

// @f4 0x141a359c0
namespace f4m_141a359c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_141a359c0(int64_t *argument1,int64_t *argument2)
{
  int value1;
  int64_t value2;

  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      value2 = (int64_t)value1 * 0x20 + *argument2;
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x1a8)))((uint64_t)(argument1), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x2e0)))((uint64_t)(argument1), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x70)))((uint64_t)(argument1), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x418)))((uint64_t)(argument1), (uint64_t)(value2));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141a359c0

// @f4 0x141a35a50
namespace f4m_141a35a50 {
void FUN_141a46f60(void* self);
void FUN_141a46fb0(void* self);
void FUN_141a47000(void* self);
void FUN_141a47050(void* self);
void FUN_141a470a0(void* self);

void FUN_141a35a50(void* self, int* mode)
{
    switch (*mode)
    {
    case 5:  FUN_141a47050(self); break;
    case 7:  FUN_141a470a0(self); break;
    case 8:  FUN_141a47000(self); break;
    case 9:  FUN_141a46fb0(self); break;
    case 10: FUN_141a46f60(self); break;
    }
}
}   // namespace f4m_141a35a50

// @f4 0x141a35a90
namespace f4m_141a35a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void FUN_141a473b0(void*, void*);
void FUN_141a478b0(void*, void*);

void FUN_141a35a90(void* apArg1, Object* apArg2)
{
    FUN_141a473b0(apArg1, apArg2->m8);
    FUN_141a478b0(apArg1, apArg2->m18);
}
}   // namespace f4m_141a35a90

// @f4 0x141a35ad0
namespace f4m_141a35ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_141a46b40(void*, void*);

void FUN_141a35ad0(void* apArg1, Object* apArg2)
{
    FUN_141a46b40(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35ad0

// @f4 0x141a35ae0
namespace f4m_141a35ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_141a46bf0(void*, void*);

void FUN_141a35ae0(void* apArg1, Object* apArg2)
{
    FUN_141a46bf0(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35ae0

// @f4 0x141a35af0
namespace f4m_141a35af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_141a47300(void*, void*);

void FUN_141a35af0(void* apArg1, Object* apArg2)
{
    FUN_141a47300(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35af0

// @f4 0x141a35b00
namespace f4m_141a35b00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_141a47140(void*, void*);

void FUN_141a35b00(void* apArg1, Object* apArg2)
{
    FUN_141a47140(apArg1, apArg2->m8);
}
}   // namespace f4m_141a35b00

// @f4 0x141a35b10
namespace f4m_141a35b10 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_141a47520(uint64_t, uint64_t);

void FUN_141a35b10(int64_t *argument1,int64_t argument2)
{
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x170)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2a8)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x38)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x3e0)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x168)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2a0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x3d8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  FUN_141a47520((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x28)));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x160)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x298)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x28)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x3d0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
  return;
}
}   // namespace f4m_141a35b10

// @f4 0x141a35c00
namespace f4m_141a35c00 {
// src: PC_PDB_2019 0x141a35c00
// hkbInternal::hks::Visitor::visit_children, virtual function slot 7.
// The default implementation visits nothing.

namespace hkbInternal {

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<unsigned int>& obj);
};

void Visitor::visit_children(Method::Array<unsigned int>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a35c00

// @f4 0x141a35c10
namespace f4m_141a35c10 {
typedef uint64_t code_t(...);

void FUN_141a4ca10(int64_t a1, uint64_t a2);
uint64_t FUN_141a4d000(uint64_t *a1, uint64_t a2);

void FUN_141a35c10(int64_t *a1, uint32_t *a2)
{
    uint64_t u1;
    uint64_t *pu2;
    uint64_t u3;
    char c4;
    uint32_t u6;

    u6 = 0;
    if (*a2 <= u6)
    {
        return;
    }
    do
    {
        u1 = *(uint64_t *)(*(int64_t *)(a2 + 2) + (uint64_t)u6 * 8);
        (**(code_t **)(*a1 + 0x268))(a1, u1);
        if (u1 != 0)
        {
            pu2 = (uint64_t *)a1[1];
            if (pu2 != (uint64_t *)0x0)
            {
                u3 = *pu2;
                if ((u1 < u3) && (pu2[1] != 0))
                {
                    c4 = (char)(FUN_141a4d000((uint64_t *)(pu2[1]), u1));
                }
                else if ((u1 > u3) && (pu2[2] != 0))
                {
                    c4 = (char)(FUN_141a4d000((uint64_t *)(pu2[2]), u1));
                }
                else
                {
                    c4 = u1 == u3;
                }
                if (c4 != '\0')
                {
                    goto LAB_141a35cda;
                }
            }
            FUN_141a4ca10((int64_t)(a1), u1);
            (**(code_t **)(*a1 + 0x3a0))(a1, u1);
            (**(code_t **)(*a1 + 0x130))(a1, u1);
            (**(code_t **)(*a1 + 0x4d8))(a1, u1);
        }
LAB_141a35cda:
        ++u6;
    } while (u6 < *a2);
}
}   // namespace f4m_141a35c10

// @f4 0x141a35d00
namespace f4m_141a35d00 {
struct ItemList_141a35d00 {
    uint32_t count;
    uint32_t unk04;
    void* items;
};

struct Processor_141a35d00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158(void* item);
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290(void* item);
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8(void* item);
};

void FUN_141a35d00(Processor_141a35d00* processor, ItemList_141a35d00* list)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        void* item = (uint8_t*)list->items + ((uint64_t)i << 4);
        processor->unk158(item);
        processor->unk290(item);
        processor->unk20(item);
        processor->unk3c8(item);
    }
}
}   // namespace f4m_141a35d00

// @f4 0x141a35d90
namespace f4m_141a35d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_141a47520(void*, void*);

void FUN_141a35d90(void* apArg1, Object* apArg2)
{
    FUN_141a47520(apArg1, apArg2->m0);
}
}   // namespace f4m_141a35d90

// @f4 0x141a35da0
namespace f4m_141a35da0 {
namespace hkbInternal {
namespace hks {

class InternString;
struct lua_State;

struct StructSlot {
    InternString* m_object;
    unsigned __int64 m_pad[2];
};

class StructProto {
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

class Visitor {
public:
    struct Node {
        void* m_value;
        Node* m_left;
        Node* m_right;
        bool contains(const void* key);
    };

    static bool containsNode(const Node* node, const void* key) {
        if (reinterpret_cast<uintptr_t>(key) < reinterpret_cast<uintptr_t>(node->m_value) && node->m_left)
            return node->m_left->contains(key);
        if (reinterpret_cast<uintptr_t>(key) > reinterpret_cast<uintptr_t>(node->m_value) && node->m_right)
            return node->m_right->contains(key);
        return key == node->m_value;
    }

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void slot38(const void* key) = 0;  // 0x130
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void slot77(const void* key) = 0;  // 0x268
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void vf81() = 0;
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void slot116(const void* key) = 0; // 0x3a0
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual void vf128() = 0;
    virtual void vf129() = 0;
    virtual void vf130() = 0;
    virtual void vf131() = 0;
    virtual void vf132() = 0;
    virtual void vf133() = 0;
    virtual void vf134() = 0;
    virtual void vf135() = 0;
    virtual void vf136() = 0;
    virtual void vf137() = 0;
    virtual void vf138() = 0;
    virtual void vf139() = 0;
    virtual void vf140() = 0;
    virtual void vf141() = 0;
    virtual void vf142() = 0;
    virtual void vf143() = 0;
    virtual void vf144() = 0;
    virtual void vf145() = 0;
    virtual void vf146() = 0;
    virtual void vf147() = 0;
    virtual void vf148() = 0;
    virtual void vf149() = 0;
    virtual void vf150() = 0;
    virtual void vf151() = 0;
    virtual void vf152() = 0;
    virtual void vf153() = 0;
    virtual void vf154() = 0;
    virtual void slot155(const void* key) = 0; // 0x4d8

protected:
    virtual void visit_children(StructProto*& obj);

    template <class T>
    void visit_item(T* item) {
        slot77(item);
        if (!item) return;
        if (visited && containsNode(visited, item)) return;
        addToVisitedList(item);
        slot116(item);
        slot38(item);
        slot155(item);
    }

    void addToVisitedList(const void* key);
    Node* visited;      // +8
    lua_State* m_state; // +16
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35da0
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::StructProto*& obj) {
    visit_item(obj->m_name);
    for (unsigned __int64 i = 0; i < obj->m_slotsSize; ++i) {
        visit_item(obj->m_slots[(unsigned char)i].m_object);
    }
}
}   // namespace f4m_141a35da0

// @f4 0x141a35eb0
namespace f4m_141a35eb0 {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct lua_State;

struct ProtoList {
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

class Visitor {
public:
    struct Node {
        void* m_value;
        Node* m_left;
        Node* m_right;
        bool contains(const void* key);
    };

    static bool containsNode(const Node* node, const void* key) {
        if (reinterpret_cast<uintptr_t>(key) < reinterpret_cast<uintptr_t>(node->m_value) && node->m_left)
            return node->m_left->contains(key);
        if (reinterpret_cast<uintptr_t>(key) > reinterpret_cast<uintptr_t>(node->m_value) && node->m_right)
            return node->m_right->contains(key);
        return key == node->m_value;
    }

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void slot3(void** item) = 0;  // 0x18
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void slot42(void** item) = 0;  // 0x150
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void vf77() = 0;
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void slot81(void** item) = 0;  // 0x288
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void slot120(void** item) = 0;  // 0x3c0

protected:
    virtual void visit_children(ProtoList& obj);

    void visit_item(void** pitem) {
        slot42(pitem);
        void* item = *pitem;
        if (!item) return;
        if (visited && containsNode(visited, item)) return;
        addToVisitedList(item);
        slot81(pitem);
        slot3(pitem);
        slot120(pitem);
    }

    void addToVisitedList(const void* key);
    Node* visited;      // +8
    lua_State* m_state; // +16
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35eb0
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::ProtoList& obj) {
    for (uint64_t i = 0; i < obj.m_protoSize; ++i) {
        void* item = obj.m_protoList[i];
        visit_item(&item);
    }
}
}   // namespace f4m_141a35eb0
