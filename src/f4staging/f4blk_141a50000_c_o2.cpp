// src/f4staging/f4blk_141a50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <setjmp.h>
#include <intrin.h>

// @f4 0x141a5c000
namespace f4m_141a5c000 {
struct Obj_141a5c000
{
    void FUN_141a5c000();
};

void Obj_141a5c000::FUN_141a5c000()
{
}
}   // namespace f4m_141a5c000

// @f4 0x141a5c010
namespace f4m_141a5c010 {
struct BlockState_141a5c010 {
    int m_breakList;              // 00
    int m_hasUpvals;              // 04
    int m_isBreakable;            // 08
    unsigned short m_numActVars;  // 0c
};

struct Node_141a5c010 {
    BlockState_141a5c010 m_items[16];  // 000
    BlockState_141a5c010* m_begin;     // 100
    Node_141a5c010* m_next;            // 108
    Node_141a5c010* m_prev;            // 110
};

struct Iterator_141a5c010 {
    void* m_container;                // 00
    Node_141a5c010* m_iterNode;       // 08
    BlockState_141a5c010* m_iterPos;  // 10
    unsigned int m_index;             // 18
};

// src: PC_PDB_2019 0x141a5c010 (hkbInternal::hks::HksDynamicVector<CodeGenerator::BlockState,16,2>::iterator::prev)
// Steps back one element, to the last element of the previous node at a node's start; null past the beginning.
BlockState_141a5c010* FUN_141a5c010(Iterator_141a5c010* it)
{
    if (!it->m_iterPos) {
        return 0;
    }
    if (it->m_iterPos == it->m_iterNode->m_begin) {
        Node_141a5c010* prev = it->m_iterNode->m_prev;
        if (prev) {
            it->m_iterNode = prev;
            BlockState_141a5c010* last = prev->m_begin + 15;
            it->m_index--;
            it->m_iterPos = last;
        } else {
            it->m_iterNode = prev;
            it->m_iterPos = 0;
        }
    } else {
        it->m_index--;
        it->m_iterPos--;
    }
    return it->m_iterPos;
}
}   // namespace f4m_141a5c010

// @f4 0x141a5c070
namespace f4m_141a5c070 {
namespace hkbInternal {
namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        uint8_t pad[112];
    };
};

template <typename T, int N1, int N2>
class HksDynamicVector {
public:
    struct Node {
        T m_elements[N1];
        T* m_begin;
        Node* m_next;
        Node* m_prev;
    };

    class iterator {
    public:
        T* prev();

        HksDynamicVector* m_container;
        Node* m_iterNode;
        T* m_iterPos;
        unsigned int m_index;
    };
};

// src: PC_PDB_2019 0x141a5c070
template <>
CodeGenerator::ExpDescription*
HksDynamicVector<CodeGenerator::ExpDescription, 4, 2>::iterator::prev() {
    if (!m_iterPos) {
        return nullptr;
    }
    if (m_iterPos == m_iterNode->m_begin) {
        Node* prevNode = m_iterNode->m_prev;
        if (prevNode) {
            m_iterNode = prevNode;
            m_iterPos = prevNode->m_begin + 3;
            --m_index;
        } else {
            m_iterNode = nullptr;
            m_iterPos = nullptr;
        }
    } else {
        --m_index;
        --m_iterPos;
    }
    return m_iterPos;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5c070

// @f4 0x141a5c0d0
namespace f4m_141a5c0d0 {
struct Node_141a5c0d0;

struct Container_141a5c0d0
{
    uint64_t unk00;                        
    Node_141a5c0d0* unk08;                 
    Node_141a5c0d0* current;               
    int32_t index;                         
};

struct Node_141a5c0d0
{
    uint8_t unk0000[0x1e10];               
    Node_141a5c0d0* owner;                 
    uint8_t unk1e18[0x7840 - 0x1e18];      
    Node_141a5c0d0* first;                 
    uint8_t unk7848[0x7850 - 0x7848];      
    Node_141a5c0d0* next;                  
};

Node_141a5c0d0* FUN_141a5c0d0(Container_141a5c0d0* container)
{
    Node_141a5c0d0* node = container->current;
    if (node == 0)
        return node;

    Node_141a5c0d0* owner = container->unk08;
    if (node == owner->first)
    {
        Node_141a5c0d0* next = owner->next;
        if (next != 0)
        {
            container->unk08 = next;
            Node_141a5c0d0* result = (Node_141a5c0d0*)((uint8_t*)next->first + 0x5a30);
            container->index--;
            container->current = result;
            return result;
        }
        container->unk08 = next;
        container->current = next;
        return next;
    }
    container->index--;
    Node_141a5c0d0* result = (Node_141a5c0d0*)((uint8_t*)node - 0x1e10);
    container->current = result;
    return result;
}
}   // namespace f4m_141a5c0d0

// @f4 0x141a5c130
namespace f4m_141a5c130 {
// hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo* hkbInternal::hks::HksDynamicVector<TypeInfo,4,2>::iterator::prev()
// src: PC_PDB_2019 0x141a5c130
struct TypeInfo_141a5c130
{
    int m_type;
    const void* m_proto;
    int m_isStaticType;
};

struct Node_141a5c130
{
    char storage[0x60];
    TypeInfo_141a5c130* m_items;
    Node_141a5c130* m_next;
    Node_141a5c130* m_prev;
};

struct Iterator_141a5c130
{
    void* m_container;
    Node_141a5c130* m_iterNode;
    TypeInfo_141a5c130* m_iterPos;
    unsigned int m_index;
    TypeInfo_141a5c130* FUN_141a5c130();
};

TypeInfo_141a5c130* Iterator_141a5c130::FUN_141a5c130()
{
    if (!m_iterPos)
        return m_iterPos;
    if (m_iterPos == m_iterNode->m_items)
    {
        Node_141a5c130* p = m_iterNode->m_prev;
        if (p)
        {
            m_iterNode = p;
            TypeInfo_141a5c130* pos = p->m_items + 3;
            --m_index;
            m_iterPos = pos;
            return pos;
        }
        m_iterNode = p;
        m_iterPos = 0;
        return 0;
    }
    --m_index;
    return --m_iterPos;
}
}   // namespace f4m_141a5c130

// @f4 0x141a5c180
namespace f4m_141a5c180 {
// src: PC_PDB_2019 0x141a5c180
namespace hkbInternal { struct HksObject; }
namespace hkbInternal { struct lua_State; }
namespace hkbInternal {
namespace hks {
class FrequencyProfiler {
public:
    virtual void profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int);
};
}
}

void hkbInternal::hks::FrequencyProfiler::profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int)
{
    ++*reinterpret_cast<__int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_141a5c180

// @f4 0x141a5c190
namespace f4m_141a5c190 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?profile@GettableProfiler@hks@hkbInternal@@UEAAXPEAUlua_State@3@PEBUHksObject@3@PEAU53@I@Z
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
	class GettableProfiler;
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
	class IProfiler;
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
	class IProfiler
	{
	public:
		virtual ~IProfiler();
		const char* m_opcodeName;
	};
}}
namespace hkbInternal { namespace hks {
	class GettableProfiler : public hkbInternal::hks::IProfiler
	{
	public:
		class NodeB;
		class NodeC;
		class NodeB
		{
		public:
			void inc(hkbInternal::lua_State * s, unsigned int b, bool hasMt, unsigned int c);
			hkbInternal::hks::GettableProfiler::NodeC* m_children[14];
			unsigned __int64 m_mtFreq[14];
		};
		virtual void profile(hkbInternal::lua_State * s, hkbInternal::HksObject const * consts, hkbInternal::HksObject * fp, unsigned int instruction);
		hkbInternal::hks::GettableProfiler::NodeB m_operandTypeFreq;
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
namespace hkbInternal {
	int hks_obj_getmetatable(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj, hkbInternal::HksObject * ret);
}
namespace hkbInternal { namespace hks {
static inline int getMetatable(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    HksObject* obj = top + index;
    if (obj >= s->m_apistack.base && hks_obj_getmetatable(s, obj, top))
    {
        s->m_apistack.top = top + 1;
        return 1;
    }
    return 0;
}

void GettableProfiler::profile(lua_State* s, const HksObject* consts, HksObject* fp, unsigned int instruction)
{
    bool hasMt = false;
    const HksObject& objB = fp[(instruction >> 17) & 0xff];
    unsigned int typeB1 = (objB.t & 0xf) + 1;
    HksObject* top = s->m_apistack.top;
    *top++ = objB;
    s->m_apistack.top = top;
    if (getMetatable(s, -1))
    {
        hasMt = true;
        s->m_apistack.top--;
    }
    int c = (instruction >> 8) & 0x1ff;
    const HksObject* objC = c >= 0x100 ? &consts[c & 0xff] : &fp[c];
    unsigned int typeC = objC->t & 0xf;
    m_operandTypeFreq.inc(s, typeB1, hasMt, typeC + 1);
}
}}
}   // namespace f4m_141a5c190

// @f4 0x141a5c280
namespace f4m_141a5c280 {
extern void FUN_141a54390(void);

int FUN_141a5c280(int64_t argument1,uint32_t *argument2)
{
  **(uint32_t **)(argument1 + 0x438) = *argument2;
  FUN_141a54390();
  return *(int *)(argument1 + 0x440) + -1;
}
}   // namespace f4m_141a5c280

// @f4 0x141a5c2b0
namespace f4m_141a5c2b0 {
extern void FUN_141a54470(void);

int FUN_141a5c2b0(int64_t argument1,uint64_t *argument2)
{
  **(uint64_t **)(argument1 + 0x78) = *argument2;
  FUN_141a54470();
  return *(int *)(argument1 + 0x80) + -1;
}
}   // namespace f4m_141a5c2b0

// @f4 0x141a5c2e0
namespace f4m_141a5c2e0 {
extern void FUN_141a54510(void);

int FUN_141a5c2e0(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x638);
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  value1[3] = argument2[3];
  value1[4] = argument2[4];
  value1[5] = argument2[5];
  FUN_141a54510();
  return *(int *)(argument1 + 0x640) + -1;
}
}   // namespace f4m_141a5c2e0

// @f4 0x141a5c340
namespace f4m_141a5c340 {
struct SourcePair_141a5c340 {
    uint64_t first;
    uint64_t second;
};

struct OwnerObject_141a5c340 {
    uint64_t unk00[71];
    SourcePair_141a5c340* destination;
    uint32_t count;
};

void FUN_141a545f0(OwnerObject_141a5c340* self);

uint32_t FUN_141a5c340(OwnerObject_141a5c340* self, const SourcePair_141a5c340* source)
{
    SourcePair_141a5c340* destination = self->destination;
    destination->first = source->first;
    destination->second = source->second;
    FUN_141a545f0(self);
    return self->count - 1;
}
}   // namespace f4m_141a5c340

// @f4 0x141a5c380
namespace f4m_141a5c380 {
extern void FUN_141a4ad60(uint64_t);
extern void FUN_141a54bd0(uint64_t);

int FUN_141a5c380(int64_t argument1)
{
  FUN_141a4ad60((uint64_t)(*(uint64_t *)(argument1 + 0x1f8)));
  FUN_141a54bd0((uint64_t)(argument1));
  return *(int *)(argument1 + 0x200) + -1;
}
}   // namespace f4m_141a5c380

// @f4 0x141a5c3b0
namespace f4m_141a5c3b0 {
extern void FUN_141a55010(void);

int FUN_141a5c3b0(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x98);
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  FUN_141a55010();
  return *(int *)(argument1 + 0xa0) + -1;
}
}   // namespace f4m_141a5c3b0

// @f4 0x141a5c470
namespace f4m_141a5c470 {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;                   // 0x00
        const void* m_returnAddress;    // 0x08
        short m_tailCallDepth;          // 0x10
        short m_numVarargs;             // 0x12
        int m_numExpectedReturns;       // 0x14
    };

private:
    void grow(lua_State* s);
    ActivationRecord& pushRecord(lua_State* s);

    ActivationRecord* m_records;        // 0x00
    ActivationRecord* m_lastrecord;     // 0x08
    ActivationRecord* m_current;        // 0x10
};

// src: PC_PDB_2019 0x141a5c470
CallStack::ActivationRecord& CallStack::pushRecord(lua_State* s)
{
    ActivationRecord* next = m_current + 1;
    if (next == m_lastrecord)
    {
        grow(s);
        next = m_current + 1;
    }
    m_current = next;
    return *next;
}

} }
}   // namespace f4m_141a5c470

// @f4 0x141a5c4b0
namespace f4m_141a5c4b0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

enum AllocTypes { ALLOC_RESUME_STACK = 0x17 };

class MemoryManager
{
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* ptr, size_t size, AllocTypes type);
};

int OutOfMemoryError(lua_State* apState, size_t size);

union ResumeData_Entry
{
    char bytes[32];
};

} // namespace hks

struct lua_State
{
    char pad00[0x10];
    hks::MemoryManager* m_memory;       // 0x10
};

namespace hks {

class GarbageCollector
{
private:
    ResumeData_Entry* pushVisitStack(int numExtraElements);

    char pad00[0x48];
    lua_State* m_mainState;             // 0x48
    char pad50[8];
    MemoryManager* m_memory;            // 0x58
    char pad60[8];
    ResumeData_Entry* m_resumeData;     // 0x68
    int m_resumeSize;                   // 0x70
    int m_resumeCapacity;               // 0x74
};

// src: PC_PDB_2019 0x141a5c4b0
ResumeData_Entry* GarbageCollector::pushVisitStack(int numExtraElements)
{
    int oldSize = m_resumeSize;
    int oldCapacity = m_resumeCapacity;
    m_resumeSize = oldSize + numExtraElements;
    if (m_resumeSize > oldCapacity)
    {
        int newCapacity = m_resumeSize + 8;
        size_t newBytes = (size_t)newCapacity * sizeof(ResumeData_Entry);
        void* newData = m_memory->allocateNoHeader(newBytes, ALLOC_RESUME_STACK);
        while (!newData)
        {
            OutOfMemoryError(m_mainState, newBytes);
            newData = m_memory->allocateNoHeader(newBytes, ALLOC_RESUME_STACK);
        }
        memcpy(newData, m_resumeData, (size_t)oldSize * sizeof(ResumeData_Entry));
        m_mainState->m_memory->release(m_resumeData, (size_t)oldCapacity * sizeof(ResumeData_Entry), ALLOC_RESUME_STACK);
        m_resumeData = (ResumeData_Entry*)newData;
        m_resumeCapacity = newCapacity;
    }
    return m_resumeData + oldSize;
}

} }
}   // namespace f4m_141a5c4b0

// @f4 0x141a5c5a0
namespace f4m_141a5c5a0 {
struct Reader_141a5c5a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t* base;
    uint64_t limit;
    uint64_t position;
};

void FUN_141a323f0(Reader_141a5c5a0* reader, uint32_t* out, uint32_t size);

uint32_t FUN_141a5c5a0(Reader_141a5c5a0* reader)
{
    uint64_t position = reader->position;
    if (position + 4 <= reader->limit) {
        reader->position = position + 4;
        return *reinterpret_cast<uint32_t*>(reader->base + position);
    }

    uint32_t value;
    FUN_141a323f0(reader, &value, 4);
    return value;
}
}   // namespace f4m_141a5c5a0

// @f4 0x141a5c5e0
namespace f4m_141a5c5e0 {
// src: PC_PDB_2019 0x141a5c5e0

namespace hkbInternal {
struct lua_State;

namespace hks {

class Serializer {
    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void read(void* dst, unsigned __int64 size);
    unsigned __int64 readKsSize();
};

unsigned __int64 Serializer::readKsSize() {
    unsigned __int64 ret;
    if (m_bufferPos + sizeof(ret) <= m_bufferSize) {
        unsigned __int64 pos = m_bufferPos;
        m_bufferPos += sizeof(ret);
        ret = *reinterpret_cast<const unsigned __int64*>(m_buffer + pos);
    } else {
        read(&ret, sizeof(ret));
    }
    return ret;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5c5e0

// @f4 0x141a5c680
namespace f4m_141a5c680 {
// hkbInternal::hks::HksDynamicVector<CodeGenerator::NamePart, 4, 2>::reset
// src: PC_PDB_2019 0x141a5c680

namespace hkbInternal {

namespace hks {

enum AllocTypes { ALLOC_DYNAMIC_VECTOR = 0x21 };

class MemoryManager {
public:
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    void* m_pad00[2];             // 00
    hks::MemoryManager* m_memory;  // 10
};

namespace hks {

class CodeGenerator {
public:
    struct NamePart {
        void* m_data[2];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    void reset()
    {
        unsigned int numKept = 0;
        unsigned int i = 0;
        Chunk* chunk = m_first;
        while (chunk) {
            Chunk* current = chunk;
            chunk = chunk->m_next;
            if (i == NUM_SPARE - 1) {
                current->m_next = 0;
                numKept = i + 1;
            } else if (i >= NUM_SPARE) {
                m_L->m_memory->release(current, sizeof(Chunk), ALLOC_DYNAMIC_VECTOR);
            } else {
                ++numKept;
            }
            ++i;
        }
        m_current = &m_inlineChunk;
        m_size = 0;
        m_top = m_current->m_begin;
        m_last = 0;
        m_capacity = numKept * CHUNK_SIZE;
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::NamePart ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template void VectorType::reset();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a5c680

// @f4 0x141a5c740
namespace f4m_141a5c740 {
struct Owner_141a5c740
{
    uint64_t unk00;             
    uint64_t unk08;             
    void* unk10;                
};

struct Node_141a5c740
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
    void* unk58;                
    void* unk60;                
    Node_141a5c740* next;       
};

struct Inner_141a5c740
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
    void* unk58;                
    void* unk60;                
    void* unk68;                
    void* unk70;                
};

struct Object_141a5c740
{
    Owner_141a5c740* unk00;     
    Inner_141a5c740 unk08;      
    Node_141a5c740* listHead;   
    void* unk88;                
    void* unk90;                
    void* unk98;                
    uint32_t unkA0;             
    uint32_t unkA4;             
};

void FUN_141a064d0(void* owner, Node_141a5c740* node, uint32_t first, uint32_t second);

void FUN_141a5c740(Object_141a5c740* object)
{
    Node_141a5c740* node = object->listHead;
    uint32_t count = 0;
    uint32_t index = 0;

    while (node != 0) {
        Node_141a5c740* current = node;
        node = node->next;
        if (index == 1) {
            current->next = 0;
            count = index + 1;
        } else if (index >= 2) {
            FUN_141a064d0(object->unk00->unk10, current, 0x78, 0x21);
        } else {
            ++count;
        }
        ++index;
    }

    Inner_141a5c740* inner = &object->unk08;
    object->unk88 = inner;
    object->unkA0 = 0;
    object->unk98 = inner->unk60;
    object->unkA4 = count * 4;
    object->unk90 = 0;
}
}   // namespace f4m_141a5c740

// @f4 0x141a5c820
namespace f4m_141a5c820 {
// src: PC_PDB_2019 0x141a5c820
namespace hkbInternal {

struct hksInstruction;

namespace hks {
struct CallSite
{
    jmp_buf m_jumpBuffer;
    CallSite* m_prev;
};
}

struct lua_State
{
    char pad[0x90];
    hks::CallSite* m_callsite;   // +0x90
    char pad98[0x2c];
    int m_errorStatus;           // +0xc4
};

namespace hks {

int runProtected(lua_State* s, void (*func)(lua_State*, void*, int, const hksInstruction*), void* arg, int numResults)
{
    CallSite callsite;
    callsite.m_prev = s->m_callsite;
    s->m_callsite = &callsite;
    int status = setjmp(callsite.m_jumpBuffer);
    if (status == 0)
        func(s, arg, numResults, 0);
    else
        s->m_errorStatus = 0;
    s->m_callsite = s->m_callsite->m_prev;
    return status;
}

}
}
}   // namespace f4m_141a5c820

// @f4 0x141a5ca60
namespace f4m_141a5ca60 {
struct Object_141a5ca60
{
    uint8_t unk00[8];
    uint64_t value;
};

struct Source_141a5ca60
{
    uint8_t unk00[0x11];
    uint8_t index;
};

struct Container_141a5ca60
{
    uint8_t unk00[0x10];
    uint64_t slots[1];
};

struct Owner_141a5ca60
{
    uint8_t unk00[0x10];
    uint8_t* inner;
};

void FUN_141a0a4a0(void* target, void* self, void* source);

void FUN_141a5ca60(void* self, Owner_141a5ca60* owner, Source_141a5ca60* source, Object_141a5ca60* entry)
{
    uint8_t index = source->index;
    uint8_t low = index & 7;
    uint64_t high = index & 0xFFFFFFFFFFFFFFF8;
    uint8_t tag = *(uint8_t*)entry & 0xF;
    *(uint8_t*)((uint8_t*)self + low + high * 8 + 0x10) = tag;

    uint8_t index2 = source->index;
    *(uint64_t*)((uint8_t*)self + index2 * 8 + 0x10) = entry->value;

    uint8_t* inner = owner->inner + 0x58;
    if (*(uint32_t*)(inner + 0x60) == 1)
        FUN_141a0a4a0(inner, self, entry);
}
}   // namespace f4m_141a5ca60

// @f4 0x141a5caf0
namespace f4m_141a5caf0 {
// src: PC_PDB_2019 0x141a5caf0
namespace hkbInternal { namespace hks { class CompilerLexer; } }
namespace hkbInternal {
namespace hks {
class SimpleCompilerState {
public:
    virtual void setLexer(class hkbInternal::hks::CompilerLexer *);
};
}
}

void hkbInternal::hks::SimpleCompilerState::setLexer(class hkbInternal::hks::CompilerLexer * value)
{
    *reinterpret_cast<class hkbInternal::hks::CompilerLexer **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = value;
}
}   // namespace f4m_141a5caf0

// @f4 0x141a5cb00
namespace f4m_141a5cb00 {
struct Obj_141a5cb00
{
    char pad[16];
    __int64 f;
    void FUN_141a5cb00(__int64 v);
};

void Obj_141a5cb00::FUN_141a5cb00(__int64 v)
{
    f = v;
}
}   // namespace f4m_141a5cb00

// @f4 0x141a5cb10
namespace f4m_141a5cb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

struct ChunkHeader
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

class ChunkList
{
public:
    ChunkHeader m_head;
};

}
}

void FUN_141a5cb10(hkbInternal::hks::ChunkList* object, hkbInternal::hks::ChunkList& other)
{
    object->m_head.unknown008 = other.m_head.unknown008;
    other.m_head.unknown008 = 0;
}
}   // namespace f4m_141a5cb10

// @f4 0x141a5cb30
namespace f4m_141a5cb30 {
// src: PC_PDB_2019 0x141a5cb30  void hkbInternal::hks::MemoryManager::setNewAllocations(hkbInternal::hks::MemoryManager::ChunkColor color)
struct FUN_141a5cb30
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    void set(int v);
};

void FUN_141a5cb30::set(int v)
{
    value = v;
}
}   // namespace f4m_141a5cb30

// @f4 0x141a5cb40
namespace f4m_141a5cb40 {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    void* m400; // +0x400
};


void FUN_141a5cb40(Object* apArg1, void* apArg2)
{
    apArg1->m400 = apArg2;
}
}   // namespace f4m_141a5cb40

// @f4 0x141a5cb50
namespace f4m_141a5cb50 {
// src: PC_PDB_2019 0x141a5cb50
namespace hkbInternal {
namespace hks {
class ChunkHeader {
public:
    void setNext(class hkbInternal::hks::ChunkHeader *);
};
}
}

void hkbInternal::hks::ChunkHeader::setNext(class hkbInternal::hks::ChunkHeader * value)
{
    *reinterpret_cast<class hkbInternal::hks::ChunkHeader **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace f4m_141a5cb50

// @f4 0x141a5cb60
namespace f4m_141a5cb60 {
struct Object;

struct Object
{
    uint8_t pad0[0x408];
    void* m408; // +0x408
};


void FUN_141a5cb60(Object* apArg1, void* apArg2)
{
    apArg1->m408 = apArg2;
}
}   // namespace f4m_141a5cb60

// @f4 0x141a5cb70
namespace f4m_141a5cb70 {
struct Container_141a5cb70
{
    uint8_t unk00[0x1c];
    uint32_t count;           
    void* data;               
};

void FUN_141a5cb70(Container_141a5cb70* container, void* pos, void* value)
{
    char* data = (char*)container->data;
    int64_t byteDiff = (char*)pos - data;
    int64_t index = byteDiff >> 5;
    index += (int64_t)(container->count + 1);
    char* dest = data - (index * 8);
    *(void**)(dest - 8) = value;
}
}   // namespace f4m_141a5cb70

// @f4 0x141a5cb90
namespace f4m_141a5cb90 {
namespace hkbInternal { namespace hks {

struct HashTable
{
    struct Node
    {
        int m_unused;
    };
    void setNextNodeInChain(const Node* node, Node* next);
};

void HashTable::setNextNodeInChain(const Node* node, Node* next)
{
    char* base = *(char**)((char*)this + 0x20);
    __int64 index = ((__int64)(const char*)node - (__int64)base) >> 5;
    char* slot = base - (index * 8 + 8);
    *(Node**)slot = next;
}

} }
}   // namespace f4m_141a5cb90

// @f4 0x141a5cbb0
namespace f4m_141a5cbb0 {
namespace hkbInternal {
namespace hks {
namespace CodeGenerator {

class ExpDescription {
public:
    int m_kind;       // ExpressionKind at offset 0
    int unk04;        // padding to align m_data at offset 8
    float m_number;   // unnamed m_data union at offset 8
    void setNumericValue(float number);
};

} // namespace CodeGenerator
} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5cbb0
void hkbInternal::hks::CodeGenerator::ExpDescription::setNumericValue(float number)
{
    m_number = number;
}
}   // namespace f4m_141a5cbb0

// @f4 0x141a5cbc0
namespace f4m_141a5cbc0 {
namespace hkbInternal { namespace hks {
class Preprocessor { public:
 class PreprocessorStateProxy { public:
  unsigned __int64 baseState[4]; Preprocessor* m_owner;
  void setOwner(Preprocessor* owner);
 };
};
// src: PC_PDB_2019 0x141a5cbc0
void Preprocessor::PreprocessorStateProxy::setOwner(Preprocessor* owner) { m_owner = owner; }
} }
}   // namespace f4m_141a5cbc0

// @f4 0x141a5cbd0
namespace f4m_141a5cbd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    int m110; // +0x110
};


int FUN_141a5cbd0(Object* apArg1, int apArg2)
{
    int value = apArg1->m110;
    apArg1->m110 = apArg2;
    return value;
}
}   // namespace f4m_141a5cbd0

// @f4 0x141a5cbe0
namespace f4m_141a5cbe0 {
struct Container_141a5cbe0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t unk18;              
    uint32_t count;              
    uint64_t* data;              
};

void FUN_141a5cbe0(Container_141a5cbe0* container, uint64_t index, uint64_t value)
{
    uint64_t* data = container->data;
    int64_t delta = (int64_t)(index - (uint64_t)data) >> 5;
    uint64_t offset = (uint64_t)(container->count * 2 + 2) + (uint64_t)delta;
    data[-(int64_t)offset - 1] = value;
}
}   // namespace f4m_141a5cbe0

// @f4 0x141a5cc10
namespace f4m_141a5cc10 {
struct Obj_141a5cc10
{
    char pad[16];
    __int64 f;
};

void FUN_141a5cc10(Obj_141a5cc10* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_141a5cc10

// @f4 0x141a5cc20
namespace f4m_141a5cc20 {
// src: PC_PDB_2019 0x141a5cc20
namespace hkbInternal {
namespace hks {
class StructSlot {
public:
    void setProtoIndex(unsigned short);
};
}
}

void hkbInternal::hks::StructSlot::setProtoIndex(unsigned short value)
{
    *reinterpret_cast<unsigned short*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace f4m_141a5cc20

// @f4 0x141a5cc30
namespace f4m_141a5cc30 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_141a5cc30(Object* apArg1, void* apArg2)
{
    void* value = apArg1->m20;
    apArg1->m20 = apArg2;
    return value;
}
}   // namespace f4m_141a5cc30

// @f4 0x141a5cc40
namespace f4m_141a5cc40 {
struct Pair
{
    uint64_t first;
    uint64_t second;
};

struct Target
{
    uint8_t unknown000[0x18];
    uint64_t first;
    uint64_t second;
};

void FUN_141a5cc40(Target* object, const Pair* source)
{
    object->first = source->first;
    object->second = source->second;
}
}   // namespace f4m_141a5cc40

// @f4 0x141a5cc50
namespace f4m_141a5cc50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {

struct HksObject
{
    uint64_t unknown000;
    uint64_t unknown008;
};

namespace hks {

class HashTable
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };
};

}

}

void FUN_141a5cc50(hkbInternal::hks::HashTable::Node* object, const hkbInternal::HksObject reg)
{
    object->m_value.unknown000 = reg.unknown000;
    object->m_value.unknown008 = reg.unknown008;
}
}   // namespace f4m_141a5cc50

// @f4 0x141a5cc60
namespace f4m_141a5cc60 {
struct SlotTable_141a5cc60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t slots[1];   
};

struct SlotIndex_141a5cc60
{
    uint8_t unk00[0x11];
    uint8_t index;       
};

void FUN_141a5cc60(SlotTable_141a5cc60* table, SlotIndex_141a5cc60* key, uint64_t value)
{
    table->slots[key->index] = value;
}
}   // namespace f4m_141a5cc60

// @f4 0x141a5cc70
namespace f4m_141a5cc70 {
// addr: 0x141a5cc70
// src: REASONED: copies the 16-byte pair a neighbour stores at +0x10; the address is
// unnamed in the symbol map.

struct Pair_141a5cc70
{
    const void* pFirst;
    const void* pSecond;
};

struct Holder_141a5cc70
{
    unsigned char m_reserved00[0x10];
    Pair_141a5cc70 m_value;
};

void FUN_141a5cc70(Holder_141a5cc70* self, const Pair_141a5cc70& v)
{
    Pair_141a5cc70 tmp = v;
    self->m_value = tmp;
}
}   // namespace f4m_141a5cc70

// @f4 0x141a5cc80
namespace f4m_141a5cc80 {
// An object holding a table of pointers at offset 0x10.
class PointerTable {
public:
    void FUN_141a5cc80(unsigned int index, void* value);

    uint8_t unk00[0x10];
    void* entries[1];   // 10
};

// Stores the pointer in the given slot of the table.
void PointerTable::FUN_141a5cc80(unsigned int index, void* value)
{
    entries[index] = value;
}
}   // namespace f4m_141a5cc80

// @f4 0x141a5cc90
namespace f4m_141a5cc90 {
struct Slot {
    void* m_name;                       // +0x00
    unsigned short m_protoIndex;        // +0x08
    unsigned char m_type;               // +0x0A
    int m_specialSlot;                  // +0x0C
    unsigned char m_slotIndex;          // +0x10
    unsigned char m_slotPosIndex;       // +0x11
};

struct Inst {
    void* unk00;                        // +0x00
    void* unk08;                        // +0x08
    unsigned char m_slotStorage[128];   // +0x10
};

// src: PC_PDB_2019 0x141a5cc90
void FUN_141a5cc90(Inst* self, Slot const* slot, int type)
{
    unsigned int pos = slot->m_slotPosIndex;
    unsigned long long low = pos & 7;
    unsigned long long high = pos & 0xfffffffffffffff8ULL;
    self->m_slotStorage[high * 8 + low] = (unsigned char)type;
}
}   // namespace f4m_141a5cc90

// @f4 0x141a5ccb0
namespace f4m_141a5ccb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    enum HksObjectType
    {
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint8_t unknown000[0x10];
        };

        struct HksValue
        {
            uint8_t unknown000[8];
        };

        struct StructInst
        {
            ChunkHeader header;
            HksValue unknown010[2];
        };
    }
}

void FUN_141a5ccb0(hkbInternal::hks::StructInst* object, uint32_t offset, hkbInternal::HksObjectType type)
{
    uint64_t slot = offset & 7;
    uint64_t index = (uint64_t)offset & 0xfffffffffffffff8ULL;
    object->unknown010[index].unknown000[slot] = (uint8_t)type;
}
}   // namespace f4m_141a5ccb0

// @f4 0x141a5ccd0
namespace f4m_141a5ccd0 {
struct Obj_141a5ccd0 { unsigned __int64 f; void FUN_141a5ccd0(); };
void Obj_141a5ccd0::FUN_141a5ccd0() { f &= ~1ull; }
}   // namespace f4m_141a5ccd0

// @f4 0x141a5cce0
namespace f4m_141a5cce0 {
namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;

    void tableInsert(lua_State* state, const HksObject* key, const HksObject* value);
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;

    void insert(lua_State* state, const HksObject* key, const HksObject* value);
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void settable_event_outofline(lua_State* s, HksObject table, const HksObject* key,
                             const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5cce0
void settable_event(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return hash->tableInsert(s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return instance->insert(s, key, value);
    }
    settable_event_outofline(s, table, key, value, PC, counter);
}

}}
}   // namespace f4m_141a5cce0

// @f4 0x141a5cd70
namespace f4m_141a5cd70 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?settable_event_number@hks@hkbInternal@@YAXPEAUlua_State@2@UHksObject@2@MPEBU42@PEBUhksInstruction@2@I@Z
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
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		void insertNumber(hkbInternal::lua_State * s, float key, hkbInternal::HksObject const * value);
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
		hkbInternal::hks::HashTable * ensureBackTableForNumberInsert(hkbInternal::lua_State * s, unsigned int arraySize, unsigned int hashSize, float key);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal { namespace hks {
	void settable_event_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
	void settable_event_outofline_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
inline unsigned hksTypeOf(HksObject o) { return o.t & 0xf; }
inline HashTable* hksTableOf(HksObject o) { return o.v.table; }
inline StructInst* hksStructOf(HksObject o) { return o.v.tstruct; }
void settable_event_number(lua_State* s, HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (hksTypeOf(table) == 5)
    {
        HashTable* t = hksTableOf(table);
        if (t->m_meta == 0)
        {
            t->insertNumber(s, key, value);
            return;
        }
    }
    else if (hksTypeOf(table) == 12)
    {
        StructInst* st = hksStructOf(table);
        if (st->m_slotStorage[2].ptr == 0)
        {
            HashTable* back = st->ensureBackTableForNumberInsert(s, 0, 0, key);
            back->insertNumber(s, key, value);
            return;
        }
    }
    settable_event_outofline_number(s, table, key, value, PC, counter);
}
}}
}   // namespace f4m_141a5cd70

// @f4 0x141a5ce60
namespace f4m_141a5ce60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void FUN_141a1b810(HashTable* hash, lua_State* state, const HksObject* key, const HksObject* value);
void FUN_141a55690(StructInst* instance, lua_State* state, const HksObject* key, const HksObject* value);
void FUN_141a31690(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5ce60
void settable_event_141a5ce60(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return FUN_141a1b810(hash, s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return FUN_141a55690(instance, s, key, value);
    }
    FUN_141a31690(s, table, key, value, PC, counter);
}

}}
}   // namespace f4m_141a5ce60

// @f4 0x141a5cf10
namespace f4m_141a5cf10 {
typedef uint64_t (*Callback0R)(void);
extern void FUN_141a2bd50(uint64_t, uint64_t, uint64_t);

void FUN_141a5cf10(int64_t *argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x38)))();
  FUN_141a2bd50((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a5cf10

// @f4 0x141a5cf40
namespace f4m_141a5cf40 {
void FUN_141a2bd50();

void FUN_141a5cf40(void)
{
    FUN_141a2bd50();
    return;
}
}   // namespace f4m_141a5cf40

// @f4 0x141a5cf50
namespace f4m_141a5cf50 {
void FUN_14293791e();

void FUN_141a5cf50(void)
{
    FUN_14293791e();
    return;
}
}   // namespace f4m_141a5cf50

// @f4 0x141a5cf60
namespace f4m_141a5cf60 {
struct UnkObject_141a5cf60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

int64_t FUN_141a5cf60(UnkObject_141a5cf60* obj)
{
    return (int64_t)(obj->unk10 - obj->unk18) >> 4;
}
}   // namespace f4m_141a5cf60

// @f4 0x141a5cf70
namespace f4m_141a5cf70 {
namespace hkbInternal { namespace hks {

struct Method
{
    struct DebugInfo
    {
        int m_first;
        int m_field8;
        int m_fieldC;
        int m_field10;
        int m_field14;
        int m_field18;
        int m_field1C;
        int m_field20;
        int m_field24;
        int m_field28;
        int m_field2C;
        int m_field30;
        int m_field34;
        int m_field38;
        int m_field3C;
    };
    static unsigned __int64 sizeofDebugInfo(const DebugInfo* info);
};

unsigned __int64 Method::sizeofDebugInfo(const DebugInfo* info)
{
    unsigned __int64 a = (unsigned int)info->m_fieldC;
    unsigned __int64 b = (unsigned int)info->m_field1C;
    unsigned __int64 c = (unsigned int)info->m_field3C;
    return (a + 2 * (b + 2 * c) + 0x12) * 4;
}

} }
}   // namespace f4m_141a5cf70

// @f4 0x141a5cf90
namespace f4m_141a5cf90 {
// addr: 0x141a5cf90
// src: reasoned name
int64_t FUN_141a5cf90(uint32_t value)
{
    uint64_t r8 = value;
    uint64_t rcx = value;
    uint64_t rdx;
    _umul128(r8, 0x2492492492492493ull, &rdx);
    rcx -= rdx;
    rcx >>= 1;
    rcx += rdx;
    rcx >>= 2;
    uint64_t rax = rcx * 7;
    r8 -= rax;
    rax = (rcx << 3) + 1;
    return rax + r8;
}
}   // namespace f4m_141a5cf90

// @f4 0x141a5cfd0
namespace f4m_141a5cfd0 {
struct Container_141a5cfd0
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
    uint64_t data;    
    uint64_t unk50;   
    uint64_t end;     
};

bool FUN_141a5cfd0(Container_141a5cfd0* self, int index)
{
    uint64_t address = (uint64_t)(int64_t)index * 16 + self->data;
    return address > self->end;
}
}   // namespace f4m_141a5cfd0

// @f4 0x141a5cff0
namespace f4m_141a5cff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool FUN_141a5cff0(Object* apArg1, void* apArg2)
{
    return (apArg2 > apArg1->m58);
}
}   // namespace f4m_141a5cff0
