// src/f4staging/f4blk_142c10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x142c12c10
#pragma push_macro("ADVANCE_INSTRUCTION_POINTER")
#pragma push_macro("CHECK_INSTRUCTION_POINTER")
#pragma push_macro("GET_OPCODE")
#pragma push_macro("GET_OPERAND_A")
#pragma push_macro("GET_OPERAND_B")
#pragma push_macro("GET_OPERAND_BX")
#pragma push_macro("GET_OPERAND_C")
#pragma push_macro("GET_OPERAND_CK")
#pragma push_macro("GET_OPERAND_SBX")
namespace f4m_142c12c10 {
struct lua_Debug;

// src: PDB 1.10.155 (class, struct, union, enumeration, member, method, parameter and layout names of the stand-in types)
namespace hkbInternal {

struct lua_State;
struct HksObject;

enum HksObjectType
{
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
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct hksInstruction
{
    unsigned int code;
};

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class StructProto;
class InternString;
struct Method;
struct Metatable;
class UpValue;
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

namespace hks {

enum Opcode
{
    HKS_OPCODE_GETFIELD = 0,
    HKS_OPCODE_TEST = 1,
    HKS_OPCODE_CALL_I = 2,
    HKS_OPCODE_CALL_C = 3,
    HKS_OPCODE_EQ = 4,
    HKS_OPCODE_EQ_BK = 5,
    HKS_OPCODE_GETGLOBAL = 6,
    HKS_OPCODE_MOVE = 7,
    HKS_OPCODE_SELF = 8,
    HKS_OPCODE_RETURN = 9,
    HKS_OPCODE_GETTABLE_S = 10,
    HKS_OPCODE_GETTABLE_N = 11,
    HKS_OPCODE_GETTABLE = 12,
    HKS_OPCODE_LOADBOOL = 13,
    HKS_OPCODE_TFORLOOP = 14,
    HKS_OPCODE_SETFIELD = 15,
    HKS_OPCODE_SETTABLE_S = 16,
    HKS_OPCODE_SETTABLE_S_BK = 17,
    HKS_OPCODE_SETTABLE_N = 18,
    HKS_OPCODE_SETTABLE_N_BK = 19,
    HKS_OPCODE_SETTABLE = 20,
    HKS_OPCODE_SETTABLE_BK = 21,
    HKS_OPCODE_TAILCALL_I = 22,
    HKS_OPCODE_TAILCALL_C = 23,
    HKS_OPCODE_TAILCALL_M = 24,
    HKS_OPCODE_LOADK = 25,
    HKS_OPCODE_LOADNIL = 26,
    HKS_OPCODE_SETGLOBAL = 27,
    HKS_OPCODE_JMP = 28,
    HKS_OPCODE_CALL_M = 29,
    HKS_OPCODE_CALL = 30,
    HKS_OPCODE_INTRINSIC_INDEX = 31,
    HKS_OPCODE_INTRINSIC_NEWINDEX = 32,
    HKS_OPCODE_INTRINSIC_SELF = 33,
    HKS_OPCODE_INTRINSIC_INDEX_LITERAL = 34,
    HKS_OPCODE_INTRINSIC_NEWINDEX_LITERAL = 35,
    HKS_OPCODE_INTRINSIC_SELF_LITERAL = 36,
    HKS_OPCODE_TAILCALL = 37,
    HKS_OPCODE_GETUPVAL = 38,
    HKS_OPCODE_SETUPVAL = 39,
    HKS_OPCODE_ADD = 40,
    HKS_OPCODE_ADD_BK = 41,
    HKS_OPCODE_SUB = 42,
    HKS_OPCODE_SUB_BK = 43,
    HKS_OPCODE_MUL = 44,
    HKS_OPCODE_MUL_BK = 45,
    HKS_OPCODE_DIV = 46,
    HKS_OPCODE_DIV_BK = 47,
    HKS_OPCODE_MOD = 48,
    HKS_OPCODE_MOD_BK = 49,
    HKS_OPCODE_POW = 50,
    HKS_OPCODE_POW_BK = 51,
    HKS_OPCODE_NEWTABLE = 52,
    HKS_OPCODE_UNM = 53,
    HKS_OPCODE_NOT = 54,
    HKS_OPCODE_LEN = 55,
    HKS_OPCODE_LT = 56,
    HKS_OPCODE_LT_BK = 57,
    HKS_OPCODE_LE = 58,
    HKS_OPCODE_LE_BK = 59,
    HKS_OPCODE_CONCAT = 60,
    HKS_OPCODE_TESTSET = 61,
    HKS_OPCODE_FORPREP = 62,
    HKS_OPCODE_FORLOOP = 63,
    HKS_OPCODE_SETLIST = 64,
    HKS_OPCODE_CLOSE = 65,
    HKS_OPCODE_CLOSURE = 66,
    HKS_OPCODE_VARARG = 67,
    HKS_OPCODE_TAILCALL_I_R1 = 68,
    HKS_OPCODE_CALL_I_R1 = 69,
    HKS_OPCODE_SETUPVAL_R1 = 70,
    HKS_OPCODE_TEST_R1 = 71,
    HKS_OPCODE_NOT_R1 = 72,
    HKS_OPCODE_GETFIELD_R1 = 73,
    HKS_OPCODE_SETFIELD_R1 = 74,
    HKS_OPCODE_NEWSTRUCT = 75,
    HKS_OPCODE_DATA = 76,
    HKS_OPCODE_SETSLOTN = 77,
    HKS_OPCODE_SETSLOTI = 78,
    HKS_OPCODE_SETSLOT = 79,
    HKS_OPCODE_SETSLOTS = 80,
    HKS_OPCODE_SETSLOTMT = 81,
    HKS_OPCODE_CHECKTYPE = 82,
    HKS_OPCODE_CHECKTYPES = 83,
    HKS_OPCODE_GETSLOT = 84,
    HKS_OPCODE_GETSLOTMT = 85,
    HKS_OPCODE_SELFSLOT = 86,
    HKS_OPCODE_SELFSLOTMT = 87,
    HKS_OPCODE_GETFIELD_MM = 88,
    HKS_OPCODE_CHECKTYPE_D = 89,
    HKS_OPCODE_GETSLOT_D = 90,
    HKS_OPCODE_GETGLOBAL_MEM = 91,
    HKS_OPCODE_MAX = 92
};

enum Metamethod
{
    M_MODE,
    M_INDEX,
    M_NEWINDEX,
    M_ADD,
    M_SUB,
    M_MUL,
    M_DIV,
    M_MOD,
    M_POW,
    M_CONCAT,
    M_LEN,
    M_UNM,
    M_LE,
    M_EQ,
    M_LT,
    M_GC,
    M_CALL,
    M_VIZ,
    M_SELF,
    N_METAMETHODS
};

enum AllocTypes
{
    Alloc_Upvalue = 0x12
};

class GenericChunkHeader
{
public:
    void setBlack() { m_flags |= 1; }

    unsigned __int64 m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 getLength() const { return m_lengthbits & 0x3fffffffffffffffui64; }
    const char* getData() const { return m_data; }

    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct Metatable
{
    StructInst* toStruct() const { return (StructInst*)((unsigned __int64)this & ~1ui64); }

    static Metatable* make(const HksObject* object);
};

struct HashTable : public ChunkHeader
{
    class Node
    {
    public:
        HksObject get_key() const { return m_key; }
        HksObject get_value() const { return m_value; }

        HksObject m_key;
        HksObject m_value;
    };

    Node* getHashPart() const { return m_hashPart; }
    unsigned int getMask() const { return m_mask; }
    const Node* getNextNodeInChain(const Node* node) const { return ((const Node* const*)m_hashPart)[-1 - (node - m_hashPart)]; }

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void insertNumber(lua_State* s, float key, const HksObject* value);
    HksObject getByString(const HksObject key) const;
    HksObject getByNumber(float k) const;
    HksObject getValue(const HksObject* key) const;
    void arrayInserts(lua_State* s, unsigned int start, unsigned int end, HksObject* values);
    unsigned int contiguousArraySize() const;
    void setArraySize(lua_State* s, unsigned int size);
    HksObject getNext(HksObject* key);
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
    HksObject getArrayValue(int k) const;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct cclosure : public ChunkHeader
{
    int (*m_function)(lua_State*);
    HashTable* m_env;
    short m_numUpvalues;
    short m_flags;
    InternString* m_name;
    HksObject m_upvalues[1];
};

class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};

struct Method : public ChunkHeader
{
    template <class T>
    struct Array
    {
        unsigned int size;
        T* data;
    };
    struct DebugInfo;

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
#pragma pack(push, 1)
    struct MethodCache
    {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };
#pragma pack(pop)

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

enum StructSlotType
{
    HKS_SLOT_NORMAL,
    HKS_SLOT_META,
    HKS_SLOT_BACKING,
    HKS_SLOT_PADDING
};

class StructSlot
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getProtoIndex() const { return m_protoIndex; }
    const StructProto* getProto(lua_State* s) const;

    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getIndex() const { return m_protoIndex; }
    const StructSlot* getSlot(unsigned int index) const { return &m_slots[index]; }

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

namespace StructUtil {
const StructProto* findProto(lua_State* s, unsigned int index);
StructInst* newInstance(lua_State* s, const StructProto* proto, unsigned int arraySize, unsigned int hashSize);
void throwTypeError(lua_State* s, HksObjectType type, const StructProto* proto, const HksObject* obj, const char* msg, ...);
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* obj, const char* msg, ...);

inline unsigned int posIndexToSlotIndex(unsigned int index) { return (unsigned int)(index / sizeof(HksValue) * 7 + index % sizeof(HksValue) - 1); }
inline unsigned __int64 posIndexToTypeOffset(unsigned int index) { return (index & ~(sizeof(HksValue) - 1)) * sizeof(HksValue) + (index & (sizeof(HksValue) - 1)); }
}

class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return (const StructProto*)m_slotStorage[1].ptr; }
    unsigned char* getStart() const { return (unsigned char*)m_slotStorage; }
    Metatable* getMetatable() const { return (Metatable*)m_slotStorage[2].ptr; }
    HashTable* getBackTable() const { return m_slotStorage[3].table; }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const { return (HksObjectType)getStart()[StructUtil::posIndexToTypeOffset(offset)]; }
    void setValueTypePosOffset(const unsigned int offset, HksObjectType type) { getStart()[StructUtil::posIndexToTypeOffset(offset)] = (unsigned char)type; }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }
    HksObject getPosOffset(const unsigned int offset) const;
    HksObject getArrayValue(int k) const;
    unsigned int getArraySize() const;

    template <int barrier>
    void setHksObjectPosOffset(lua_State* s, const unsigned int offset, const HksObject* obj);
    HashTable* ensureBackTableForArrayInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, int index);
    HksObject getValue(const HksObject* key) const;
    HksObject getByString(const HksObject key) const;
    HksObject getByNumber(float k) const;
    HksObject getNext(HksObject* key) const;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void insertNumber(lua_State* s, float key, const HksObject* value);

    HksValue m_slotStorage[2];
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

    void popRecord(ActivationRecord* record) { m_current = record - 1; }
    void growApiStack(lua_State* s, int extra);
    HksObject* functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc);
    void functionTailCall(lua_State* s, HksObject* function, HksObject* top);
    template <int isLua>
    HksObject* functionCall(lua_State* s, int numReturns, HksObject* function, HksObject* top, const hksInstruction* pc);
    template <int restoreTop>
    HksObject* cFunctionReturn(lua_State* s, int numReturnValues);
    int getCurrentNumVarArgs() const { return m_current->m_numVarargs; }

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class GarbageCollector
{
public:
    void writeBarrierNewObject(UpValue* _new);
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);

    uint8_t unk00[0x60];
    int m_phase;
    uint8_t unk64[0xec];
};

struct UserData : public ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

class StaticStringCache
{
public:
    HksObject getRegister(int index) { return m_objects[index]; }

    HksObject m_objects[41];
};

struct HksGlobal
{
    uint8_t unk000[0x58];
    GarbageCollector m_collector;
    uint8_t unk1a8[0x20];
    HksObject m_registry;
    StructProto** m_structProtos;
    uint8_t unk1e0[0x28];
    StaticStringCache m_staticStringCache;
    uint8_t unk498[0x110];
};

struct DebugHook
{
    void (*m_callback)(lua_State*, lua_Debug*);
    int m_mask;
    int m_count;
    int m_counter;
    bool m_inuse;
    const hksInstruction* m_prevPC;
};

struct CallSite;
}

struct lua_State : public hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4
    };

    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);
const char* hksi_lua_typename(lua_State* s, int type);
void hksi_lua_concat(lua_State* s, int n);
}

namespace hkbInternal {
namespace ktl {
template <class T>
inline T kmin(const T a, const T b) { return a < b ? a : b; }
template <class T>
inline T kmin(const T a, const T b, const T c) { return kmin(kmin(a, b), c); }
}

// Values cross these helpers by value: a register copy of an object, or the object made from one.
inline HksObject MakeRegister(const HksObject object) { return object; }
inline HksObject MakeObject(const HksObject reg) { return reg; }
inline HksObject MakeRegister(const HksObjectType type, const HksValue value)
{
    HksObject reg;
    reg.t = type & 0xf;
    reg.v = value;
    return reg;
}
inline HksObject MakeNumber(const float val)
{
    HksObject reg;
    reg.v.number = val;
    reg.t = TNUMBER;
    return reg;
}
inline HksObjectType RegType(const HksObject reg) { return (HksObjectType)(reg.t & 0xf); }
inline void* RegPointer(const HksObject reg) { return reg.v.ptr; }
inline hks::HashTable* RegTable(const HksObject reg) { return (hks::HashTable*)RegPointer(reg); }
inline hks::StructInst* RegStruct(const HksObject reg) { return (hks::StructInst*)RegPointer(reg); }
inline hks::UserData* RegUserdata(const HksObject reg) { return (hks::UserData*)RegPointer(reg); }
inline hks::InternString* RegString(const HksObject reg) { return (hks::InternString*)RegPointer(reg); }
inline float RegNumber(const HksObject reg) { return reg.v.number; }
inline int RegBoolean(const HksObject reg) { return reg.v.boolean; }
inline void hks_obj_newnil(HksObject* ret) { ret->t = TNIL; }
inline void hks_obj_newboolean(int b, HksObject* ret)
{
    ret->t = TBOOLEAN;
    ret->v.boolean = b != 0;
}
inline void hks_obj_newnumber(float n, HksObject* ret)
{
    ret->v.number = n;
    ret->t = TNUMBER;
}
inline int hks_obj_toboolean(const HksObject* obj)
{
    HksObjectType type = (HksObjectType)(obj->t & 0xf);
    if (type == TNIL || (type == TBOOLEAN && obj->v.boolean == 0))
        return 0;
    return 1;
}

namespace hks {
inline bool string_equal(const HksObject a, const HksObject b)
{
    return RegType(a) == RegType(b) && a.v.str == b.v.str;
}
inline HksObject* R_A(unsigned int inst, HksObject* fp) { return fp + ((unsigned short)inst & 0xff); }
inline HksObject* R_B(unsigned int inst, HksObject* fp) { return fp + ((inst >> 17) & 0xff); }
inline HksObject* R_C(unsigned int inst, HksObject* fp) { return fp + ((inst >> 8) & 0xff); }
inline const HksObject* K_BX(unsigned int inst, const HksObject* consts) { return consts + ((inst >> 8) & 0x1ffff); }
// Q14: RK_B and RK_C are forced inline, as the game inlines them at every call in this loop.
__forceinline const HksObject* RK_B(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    int index = (inst >> 17) & 0x1ff;
    const HksObject* object = index >= 0x100 ? consts + (index & 0xff) : fp + index;
    return object;
}
__forceinline const HksObject* RK_C(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    int index = (inst >> 8) & 0x1ff;
    const HksObject* object = index >= 0x100 ? consts + (index & 0xff) : fp + index;
    return object;
}

inline int toboolean_reg(const HksObject o)
{
    if (RegType(o) == TNIL || (RegType(o) == TBOOLEAN && RegBoolean(o) == 0))
        return 0;
    return 1;
}
extern const HksObject DAT_145b0a498; // src: PDB 1.10.155 hkbInternal::hks::NilValue
inline HksObject StructInst::getArrayValue(int k) const
{
    if (getBackTable())
        return getBackTable()->getArrayValue(k);
    return DAT_145b0a498;
}
inline unsigned int StructInst::getArraySize() const
{
    return getBackTable() ? getBackTable()->contiguousArraySize() : 0;
}
inline HksObject StructInst::getByNumber(float k) const
{
    if (getBackTable())
        return getBackTable()->getByNumber(k);
    return DAT_145b0a498;
}
inline HksObject StructInst::getPosOffset(const unsigned int offset) const
{
    return MakeRegister(getValueTypePosOffset(offset), getValuePosOffset(offset));
}

inline HksObject*& S_API_STACK_TOP(lua_State* s) { return s->m_apistack.top; }
inline HksObject*& S_API_STACK_BASE(lua_State* s) { return s->m_apistack.base; }
inline HksObject S_API_STACK_POP(lua_State* s)
{
    HksObject obj = *(S_API_STACK_TOP(s) - 1);
    --S_API_STACK_TOP(s);
    return obj;
}
inline void S_API_STACK_PUSH_KR(lua_State* s, const HksObject obj1, const HksObject obj2, const HksObject obj3)
{
    HksObject* top = S_API_STACK_TOP(s);
    top[0] = MakeObject(obj1);
    top[1] = MakeObject(obj2);
    top[2] = MakeObject(obj3);
    S_API_STACK_TOP(s) = top + 3;
}
inline void S_API_STACK_PUSH(lua_State* s, const HksObject& obj1, const HksObject& obj2, const HksObject& obj3)
{
    HksObject* top = S_API_STACK_TOP(s);
    HksObject o1 = obj1;
    HksObject o2 = obj2;
    HksObject o3 = obj3;
    top[0] = o1;
    top[1] = o2;
    top[2] = o3;
    S_API_STACK_TOP(s) = top + 3;
}
inline bool stateCheckStack(lua_State* s, int extra) { return s->m_apistack.top + extra > s->m_apistack.alloc_top; }

HksObject gettable_event_outofline_table(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_table(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_struct(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_other(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_tail(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, const HksObject h, unsigned int counter);
void settable_event_outofline(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
void settable_event_outofline_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_table(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_struct(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_other(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter);
void settable_event_outofline_number(lua_State* s, const HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
void specialize_getfield_for_struct(unsigned int* pc, const HksObject table, const HksObject key);
unsigned int SET_INSN_OPCODE(unsigned int insn, unsigned int opcode);

__forceinline HksObject gettable_event_number(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getByNumber(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_number_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getByNumber(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_number_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_number_outofline_other(s, table, key, PC, counter);
}

__forceinline void settable_event_number(lua_State* s, const HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->insertNumber(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insertNumber(s, key, value);
            return;
        }
    }
    settable_event_outofline_number(s, table, key, value, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline HksObject gettable_event(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getValue(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getValue(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_outofline_other(s, table, key, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline HksObject gettable_event_string(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getByString(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_string_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getByString(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_string_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_string_outofline_other(s, table, key, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline void settable_event(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->tableInsert(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insert(s, key, value);
            return;
        }
    }
    settable_event_outofline(s, table, key, value, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline void settable_event_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->insertString(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insertString(s, key, value);
            return;
        }
    }
    settable_event_outofline_string(s, table, key, value, PC, counter);
}

int stringToNumber(const char* str, unsigned __int64 length, float& result);
inline int tonumber(const HksObject* o, float* dd)
{
    HksObjectType type = (HksObjectType)(o->t & 0xf);
    if (type == TNUMBER)
    {
        *dd = o->v.number;
        return 0;
    }
    if (type == TSTRING)
    {
        float temp;
        if (stringToNumber(o->v.str->getData(), o->v.str->getLength(), temp))
        {
            *dd = temp;
            return 0;
        }
    }
    return 1;
}

inline int equalTObject(const HksObject* o1, const HksObject* o2)
{
    HksObjectType type = (HksObjectType)(o1->t & 0xf);
    if (type != (o2->t & 0xf))
        return 0;
    switch (type)
    {
    case TNIL:
        return 1;
    case TBOOLEAN:
        return o1->v.boolean == o2->v.boolean;
    case TNUMBER:
        return o1->v.number == o2->v.number;
    default:
        return o1->v.ptr == o2->v.ptr;
    }
}

inline void GC_WRITE_BARRIER(GarbageCollector& gc, const ChunkHeader* to, const HksObject* from)
{
    if (gc.m_phase == 1)
        gc.writeBarrier(to, from);
}
inline void GarbageCollector::writeBarrierNewObject(UpValue* _new)
{
    if (m_phase == 1)
        _new->setBlack();
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline int callCFunction(lua_State* s, const cclosure* cc)
{
    int (*const function)(lua_State*) = cc->m_function;
    if (++s->m_numberOfCCalls > 128)
        hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
    int n = function(s);
    --s->m_numberOfCCalls;
    return n;
}

// Symbols of the arithmetic operators for error messages.
extern const char* DAT_14383b6c8;
extern const char* DAT_14383b6d0;
extern const char* DAT_14383b6d8;
extern const char* DAT_14383b6e0;
extern const char* DAT_14383b6e8;
extern const char* DAT_14383b6f0;
extern const char* DAT_14383b6f8;

struct OpcodeAdd
{
    enum { event = M_ADD };
    static float go(float a, float b) { return a + b; }
    static const char* name() { return DAT_14383b6c8; }
};
struct OpcodeSub
{
    enum { event = M_SUB };
    static float go(float a, float b) { return a - b; }
    static const char* name() { return DAT_14383b6d0; }
};
struct OpcodeMul
{
    enum { event = M_MUL };
    static float go(float a, float b) { return a * b; }
    static const char* name() { return DAT_14383b6d8; }
};
struct OpcodeDiv
{
    enum { event = M_DIV };
    static float go(float a, float b) { return a / b; }
    static const char* name() { return DAT_14383b6e0; }
};
struct OpcodeMod
{
    enum { event = M_MOD };
    static float go(float a, float b) { return a - floorf(a / b) * b; }
    static const char* name() { return DAT_14383b6e8; }
};
struct OpcodePow
{
    enum { event = M_POW };
    static float go(float a, float b) { return powf(a, b); }
    static const char* name() { return DAT_14383b6f0; }
};
struct OpcodeUnm
{
    enum { event = M_UNM };
    static float go(float a, float) { return -a; }
    static const char* name() { return DAT_14383b6f8; }
};

void callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op, const hksInstruction* pc);

// Arithmetic on operands that are not both numbers: numeric strings first, then the metamethod.
// @f4-second-body 0x141a45b80
// @f4-second-body 0x141a45cd0
// @f4-second-body 0x141a45e20
// @f4-second-body 0x141a45fb0
// @f4-second-body 0x141a46100
// @f4-second-body 0x141a46260
// @f4-second-body 0x141a463b0
template <class Op>
HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float a;
    float b;
    if (tonumber(&left, &a) == 0 && tonumber(&right, &b) == 0)
        return MakeNumber(Op::go(a, b));
    if (stateCheckStack(s, 3))
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, (Metamethod)Op::event, Op::name(), PC);
    return S_API_STACK_POP(s);
}

inline HksObject* CallStack::functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc)
{
    ActivationRecord* record = m_current;
    unsigned int numExpected = record->m_numExpectedReturns;
    unsigned int numReturns = ktl::kmin<unsigned int>((unsigned int)(s->m_apistack.top - results), numReturnValues, numExpected);
    HksObject* destination = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < numReturns; ++i)
        destination[i] = results[i];
    HksObject* base = record->m_base;
    HksClosure* func = 0;
    if (restoreTop)
        func = base[-1].v.closure;
    HksObject* top;
    if (numExpected != -1)
    {
        if (restoreTop)
            top = base + func->m_cache.m_numRegisters + record->m_numVarargs;
        else
            top = destination + numExpected;
        for (HksObject* result = destination + numReturns; result < top; ++result)
            hks_obj_newnil(result);
    }
    else
        top = destination + numReturns;
    out_func = func;
    out_pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    popRecord(record);
    return base;
}

inline UpValue* closureGetUpValue(const HksClosure* closure, int n) { return closure->m_upvalues[n]; }
inline void closureSetUpValue(HksClosure* closure, int n, UpValue* upval) { closure->m_upvalues[n] = upval; }

}
}

namespace hkbInternal {
namespace hks {
// @f4-second-body 0x141a0df00
const StructProto* StructUtil::findProto(lua_State* s, unsigned int index)
{
    return s->m_global->m_structProtos[index - 1];
}

// Hash of a pointer that is aligned to eight bytes.
static unsigned int FUN_141a36e80(unsigned int mask, const void* pointer)
{
    unsigned __int64 bits = (unsigned __int64)pointer;
    return (unsigned int)((((bits >> 3 ^ bits) >> 5) ^ bits) & mask);
}
static unsigned int FUN_141a36e40(unsigned int mask, int number)
{
    return mask & number;
}
// @f4-second-body 0x141a36e50
static unsigned int HASH_NUMBER(unsigned int mask, float number)
{
    return FUN_141a36e40(mask, (int)number);
}
// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(const HksObject key) const
{
    if (m_hashPart)
    {
        const Node* node = m_hashPart + FUN_141a36e80(m_mask, RegString(key));
        do
        {
            if (string_equal(node->m_key, key))
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return DAT_145b0a498;
}
// @f4-second-body 0x141a1bb70
HksObject HashTable::getByNumber(float k) const
{
    if (m_arrayPart)
    {
        const int index = (int)k;
        if ((float)index == k)
        {
            const unsigned int arrayIndex = index - 1;
            if (arrayIndex < m_arraySize)
                return m_arrayPart[arrayIndex];
        }
    }
    if (m_hashPart)
    {
        const Node* node = m_hashPart + HASH_NUMBER(m_mask, k);
        do
        {
            const HksObject key = node->get_key();
            if (RegType(key) == TNUMBER && RegNumber(key) == k)
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return DAT_145b0a498;
}
}
}

namespace hkbInternal {
namespace hks {
// src: PDB 1.10.155 hkbInternal::hks::floatingpointbyte2uint
static unsigned int FUN_141a31e40(unsigned char input)
{
    if ((input & 0xf8) == 0)
        return input & 7;
    return ((input & 7) + 8) * (1 << ((input >> 3) - 1));
}
// @f4-second-body 0x141a31e70
// Puts back the instruction that specialize_getfield_for_struct replaced.
static void FUN_141a31e70(unsigned int* pc)
{
    const unsigned int original = pc[2];
    pc[1] = HKS_OPCODE_DATA << 25;
    pc[2] = HKS_OPCODE_DATA << 25;
    pc[0] = original;
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);

inline Metatable* Metatable::make(const HksObject* object)
{
    const int type = object->t & 0xf;
    if (type == TNIL)
        return 0;
    if (type == TSTRUCT)
        return (Metatable*)((unsigned __int64)object->v.tstruct | 1);
    return (Metatable*)object->v.table;
}

inline Metatable* getmetatable(lua_State* s, const HksObject* object)
{
    const int type = RegType(*object);
    switch (type)
    {
    case TTABLE:
        return RegTable(*object)->m_meta;
    case TSTRUCT:
        return RegStruct(*object)->getMetatable();
    case TUSERDATA:
        return RegUserdata(*object)->m_meta;
    default:
    {
        HksObject meta;
        meta = s->m_global->m_registry.v.table->getByString(s->m_global->m_staticStringCache.getRegister(type + 27));
        return Metatable::make(&meta);
    }
    }
}

// src: PDB 1.10.155 hkbInternal::hks::getBinaryHandler
static HksObject FUN_141a32180(lua_State* s, const HksObject* op, Metamethod event)
{
    Metatable* meta = getmetatable(s, op);
    if (!meta)
        return DAT_145b0a498;
    return HKS_METATABLE_GET(s, meta, event);
}

HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event)
{
    if ((op1->t & 0xf) != (op2->t & 0xf))
        return DAT_145b0a498;
    const HksObject handler1 = FUN_141a32180(s, op1, event);
    if (RegType(handler1) == TNIL)
        return DAT_145b0a498;
    const HksObject handler2 = FUN_141a32180(s, op2, event);
    if (RegType(handler2) == TNIL || ((handler1.t ^ handler2.t) & 0xf) != 0 || handler1.v.native != handler2.v.native)
        return DAT_145b0a498;
    return handler1;
}
}
}

// Operand fields of an instruction word.
#define GET_OPCODE(insn) ((unsigned short)((insn) >> 25) & 0x7fu)
#define GET_OPERAND_A(insn) ((unsigned short)(insn) & 0xff)
#define GET_OPERAND_B(insn) ((insn) >> 17 & 0xff)
#define GET_OPERAND_C(insn) ((insn) >> 8 & 0xff)
#define GET_OPERAND_CK(insn) ((insn) >> 8 & 0x1ff)
#define GET_OPERAND_BX(insn) ((insn) >> 8 & 0x1ffff)
#define GET_OPERAND_SBX(insn) ((int)GET_OPERAND_BX(insn) - 0xffff)

void hkbLuaInterpreterCheck(hkbInternal::lua_State* s);

namespace hkbInternal {
int vm_intern_inext(lua_State* s);
int vm_intern_next(lua_State* s);
int FUN_141a2ddb0(lua_State* s); // src: PDB 1.10.155 hkbInternal::hks_next_placeholder
void FUN_141a539e0(lua_State* s, int index); // src: PDB 1.10.155 hkbInternal::hksi_lua_settop

namespace hks {
HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* arg_end);
void closePendingUpvalues(lua_State* s, HksObject* lfp);
int compareString(InternString* o1, InternString* o2);
HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op);
HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event);
void callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op, const hksInstruction* pc);
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* pc);
HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes allocType);
}
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// The instruction pointer has to stay inside the running method's code, on an instruction boundary.
// Q14: forced inline, as the game inlines it at every step of the secure loop.
__forceinline bool validInstructionPointer(const HksClosure* closure, const hksInstruction* pc)
{
    return pc >= closure->m_method->instructions.data && pc <= closure->m_method->instructions.data + closure->m_method->instructions.size && ((const char*)pc - (const char*)closure->m_method->instructions.data) % sizeof(hksInstruction) == 0;
}

// Byte code that is shared between states must not be rewritten; in the secure mode every step is checked as well.
enum BytecodeSharingMode
{
    BYTECODE_SHARING_OFF = 0,
    BYTECODE_SHARING_ON = 1,
    BYTECODE_SHARING_SECURE = 2
};

#define CHECK_INSTRUCTION_POINTER() if (sharing == BYTECODE_SHARING_SECURE) { if (!validInstructionPointer(closure, pc)) { hksi_luaL_error(s, "VM Kernel error: invalid instruction pointer."); return 0; } }
#define ADVANCE_INSTRUCTION_POINTER(count) pc += (count); CHECK_INSTRUCTION_POINTER()


// Runs byte code of the current closure until the call that started it returns.
int FUN_142c12c10(lua_State* s, const hksInstruction* init_pc, int call_depth)
{
    const BytecodeSharingMode sharing = BYTECODE_SHARING_OFF;
    hkbLuaInterpreterCheck(s);

    HksObject* base = S_API_STACK_BASE(s);
    HksClosure* closure = base[-1].v.closure;
    const HksObject* consts = closure->m_cache.consts;
    HksObject* call_top = 0;
    HksObject* tailcall_top = 0;
    HksObject* cache;
    const hksInstruction* pc = init_pc;
    CHECK_INSTRUCTION_POINTER();

    HksObject R1 = MakeRegister(DAT_145b0a498);
    for (;;)
    {
        unsigned int insn = pc->code;
        ADVANCE_INSTRUCTION_POINTER(1);
        HksObject* ra = R_A(insn, base);
        switch (GET_OPCODE(insn))
        {
        case HKS_OPCODE_GETFIELD:
            R1 = MakeRegister(*R_B(insn, base));
        case HKS_OPCODE_GETFIELD_R1:
        {
            int c = GET_OPERAND_C(insn);
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject key = MakeRegister(consts[c]);
                if (RegType(R1) == TSTRUCT)
                {
                    specialize_getfield_for_struct((unsigned int*)&pc[-1].code, R1, key);
                    ADVANCE_INSTRUCTION_POINTER(-1);
                    break;
                }
            }
            const HksObject result = MakeRegister(gettable_event_string(s, R1, MakeRegister(consts[c]), pc, 0x20));
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(result);
            R1 = result;
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_GETFIELD_MM:
        {
            const HksObject object = MakeRegister(*R_B(insn, base));
            int c = GET_OPERAND_C(insn);
            const HksObject result = MakeRegister(gettable_event_string(s, object, MakeRegister(consts[c]), pc, 0x20));
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(result);
            R1 = result;
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_CHECKTYPE:
        {
            unsigned int expected = GET_OPERAND_BX(insn);
            unsigned int actual = ra->t & 0xf;
            if (actual == TNIL || actual == expected)
                break;
            StructUtil::throwTypeError(s, (HksObjectType)expected, 0, ra, "Type check failed:");
            break;
        }
        case HKS_OPCODE_CHECKTYPES:
        {
            const StructProto* proto = StructUtil::findProto(s, GET_OPERAND_BX(insn));
            unsigned int actual = ra->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && ra->v.tstruct->getProto() == proto))
                break;
            StructUtil::throwTypeError(s, TSTRUCT, proto, ra, "Type check failed:");
            break;
        }
        case HKS_OPCODE_GETSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            *ra = MakeObject(inst->getPosOffset(position));
            break;
        }
        case HKS_OPCODE_SELFSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            *ra = MakeObject(inst->getPosOffset(position));
            break;
        }
        case HKS_OPCODE_SELFSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = MakeObject(inst->getPosOffset(position));
                    goto selfslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto selfslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if (RegType(next) == TNIL)
                    goto selfslotmt_nil;
                inst = RegStruct(next);
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                *ra = MakeObject(inst->getPosOffset(position));
            }
            goto selfslotmt_done;
        selfslotmt_nil:
            hks_obj_newnil(ra);
        selfslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_GETTABLE_S:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_C(insn, consts, base);
                if ((key->t & 0xf) != TSTRING)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_GETTABLE_N);
                    break;
                }
                const HksObject object = MakeRegister(*R_B(insn, base));
                HksObject value = gettable_event_string(s, object, MakeRegister(*key), pc, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = MakeObject(value);
                ADVANCE_INSTRUCTION_POINTER(2);
                break;
            }
        case HKS_OPCODE_GETTABLE_N:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_C(insn, consts, base);
                if ((key->t & 0xf) != TNUMBER)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_GETTABLE);
                    break;
                }
                float number = key->v.number;
                const HksObject object = MakeRegister(*R_B(insn, base));
                HksObject value = gettable_event_number(s, object, number, pc, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = MakeObject(value);
                ADVANCE_INSTRUCTION_POINTER(2);
                break;
            }
        case HKS_OPCODE_GETTABLE:
        {
            const HksObject object = MakeRegister(*R_B(insn, base));
            const HksObject* key = RK_C(insn, consts, base);
            HksObject value = gettable_event(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(value);
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_GETSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = MakeObject(inst->getPosOffset(position));
                    goto getslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto getslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if (RegType(next) == TNIL)
                    goto getslotmt_nil;
                inst = RegStruct(next);
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                *ra = MakeObject(inst->getPosOffset(position));
            }
            goto getslotmt_done;
        getslotmt_nil:
            hks_obj_newnil(ra);
        getslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_SETSLOTMT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = (insn >> 17) & 0xf;
            const HksObject* value = RK_C(insn, consts, base);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = (insn >> 21) & 0xf;
            const StructProto* proto = 0;
            if (expected == TSTRUCT)
            {
                proto = StructUtil::findProto(s, GET_OPERAND_BX(pc->code));
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            const hksInstruction* end = pc + count + 1;
            unsigned int actual = value->t & 0xf;
            if (expected != TNIL && actual != TNIL && (expected != actual || (expected == TSTRUCT && value->v.tstruct->getProto() != proto)))
                StructUtil::throwTypeError(s, (HksObjectType)expected, proto, value, "Invalid type on assignment of in instance of '%s': ", inst->getProto()->getName()->getData());
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int slotPosition = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (slotPosition != 0 && inst->getValueTypePosOffset(slotPosition) != TNIL)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                {
                    if (slotPosition != 0)
                    {
                        inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                        goto setslotmt_done;
                    }
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                }
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if (RegType(next) == TNIL && slotPosition != 0)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                if (RegType(next) == TNIL)
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                inst = RegStruct(next);
            }
            inst->setHksObjectPosOffset<1>(s, GET_OPERAND_A(pc->code), value);
        setslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_MOVE:
            R1 = MakeRegister(*R_B(insn, base));
            *ra = MakeObject(R1);
            break;
        case HKS_OPCODE_ADD:
        case HKS_OPCODE_ADD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeAdd::go(left->v.number, right->v.number), ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeAdd>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_SUB:
        case HKS_OPCODE_SUB_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float a = left->v.number;
                float b = right->v.number;
                float number = OpcodeSub::go(a, b);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeSub>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_MUL:
        case HKS_OPCODE_MUL_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float number = OpcodeMul::go(left->v.number, right->v.number);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeMul>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_DIV:
        case HKS_OPCODE_DIV_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float a = left->v.number;
                float b = right->v.number;
                float number = OpcodeDiv::go(a, b);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeDiv>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_MOD:
        case HKS_OPCODE_MOD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            float a = left->v.number;
            float b = right->v.number;
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeMod::go(a, b), ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeMod>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_POW:
        case HKS_OPCODE_POW_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float a = left->v.number;
                float b = right->v.number;
                float number = OpcodePow::go(a, b);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodePow>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_UNM:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNUMBER)
            {
                hks_obj_newnumber(OpcodeUnm::go(rb->v.number, 0.0f), ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeUnm>(s, *rb, *rb, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_SETSLOTN:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            ra->v.tstruct->setValueTypePosOffset(position, TNIL);
            break;
        }
        case HKS_OPCODE_SETSLOTS:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = R_C(insn, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && value->v.tstruct->getProto()->getIndex() == protoIndex))
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructProto* expectedProto = inst->getProto();
                const char* ownerName = expectedProto->getName()->getData();
                const StructSlot* slot = expectedProto->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, TSTRUCT, StructUtil::findProto(s, slot->getProtoIndex()), value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), ownerName);
            }
            break;
        }
        case HKS_OPCODE_SETSLOT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || actual == expected)
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructProto* expectedProto = inst->getProto();
                const char* ownerName = expectedProto->getName()->getData();
                const StructSlot* slot = expectedProto->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, slot, value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), ownerName);
            }
            break;
        }
        case HKS_OPCODE_SETSLOTI:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            ra->v.tstruct->setHksObjectPosOffset<1>(s, position, value);
            break;
        }
        case HKS_OPCODE_SETFIELD:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETFIELD_R1:
        {
            const HksObject* value = RK_C(insn, consts, base);
            int b = GET_OPERAND_B(insn);
            settable_event_string(s, R1, consts[b].v.str, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_SETTABLE_S:
        case HKS_OPCODE_SETTABLE_S_BK:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_B(insn, consts, base);
                if ((key->t & 0xf) != TSTRING)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_SETTABLE_N);
                    break;
                }
                const HksObject* value = RK_C(insn, consts, base);
                settable_event_string(s, MakeRegister(*ra), key->v.str, value, pc, 0x20);
                base = S_API_STACK_BASE(s);
                break;
            }
        case HKS_OPCODE_SETTABLE_N:
        case HKS_OPCODE_SETTABLE_N_BK:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_B(insn, consts, base);
                if ((key->t & 0xf) != TNUMBER)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_SETTABLE);
                    break;
                }
                const HksObject* value = RK_C(insn, consts, base);
                settable_event_number(s, MakeRegister(*ra), key->v.number, value, pc, 0x20);
                base = S_API_STACK_BASE(s);
                break;
            }
        case HKS_OPCODE_SETTABLE:
        case HKS_OPCODE_SETTABLE_BK:
        {
            const HksObject* key = RK_B(insn, consts, base);
            const HksObject* value = RK_C(insn, consts, base);
            settable_event(s, MakeRegister(*ra), key, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_CALL_I:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_CALL_I_R1:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
        call_ifunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if (RegType(R1) != TIFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_CALL_C);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            ++call_depth;
            closure = ra->v.closure;
            base = s->m_callStack.functionCall<1>(s, nresults, ra, arg_end, pc);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_CALL_C:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
        call_cfunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if ((ra->t & 0xf) != TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_CALL_M);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, nresults, ra, arg_end, pc);
            int n = callCFunction(s, cc);
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            break;
        }
        case HKS_OPCODE_CALL_M:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
        call_metamethod:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                unsigned int type = ra->t & 0xf;
                if (type == TIFUNCTION || type == TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_CALL);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            call_top = non_function_call(s, ra, arg_end);
            base = S_API_STACK_BASE(s);
            ra = R_A(insn, base);
            int newType = ra->t & 0xf;
            if (newType == TIFUNCTION)
            {
                R1 = MakeRegister(*ra);
                goto call_ifunction;
            }
            if (newType == TCFUNCTION)
                goto call_cfunction;
            hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, newType));
            break;
        }
        case HKS_OPCODE_CALL:
        call_any:
            switch ((HksObjectType)(ra->t & 0xf))
            {
            case TIFUNCTION:
                R1 = MakeRegister(*ra);
                goto call_ifunction;
            case TCFUNCTION:
                goto call_cfunction;
            default:
                goto call_metamethod;
            }
        case HKS_OPCODE_RETURN:
        {
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            int nresults = GET_OPERAND_B(insn) - 1;
            if (call_depth > 0)
            {
                --call_depth;
                base = s->m_callStack.functionReturn(s, nresults, ra, true, closure, pc);
                consts = closure->m_cache.consts;
                CHECK_INSTRUCTION_POINTER();
                break;
            }
            if (nresults != -1)
            {
                S_API_STACK_TOP(s) = R_A(insn, base) + nresults;
                return nresults;
            }
            return (int)(S_API_STACK_TOP(s) - R_A(insn, base));
        }
        case HKS_OPCODE_GETGLOBAL_MEM:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            if (cache->t == closure->m_env->m_version && cache->v.table == closure->m_env)
            {
                R1 = MakeRegister(cache[1]);
                *ra = MakeObject(R1);
                ADVANCE_INSTRUCTION_POINTER(1);
                break;
            }
            cache->v.table = 0;
            ADVANCE_INSTRUCTION_POINTER(1);
            goto getglobal_lookup;
        }
        case HKS_OPCODE_GETGLOBAL:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            ADVANCE_INSTRUCTION_POINTER(1);
        getglobal_lookup:
            const HksObject key = MakeRegister(*K_BX(insn, consts));
            HashTable* env = closure->m_env;
            R1 = env->getByString(key);
            if (RegType(R1) != TNIL)
            {
                cache->t = closure->m_env->m_version;
                cache->v.table = closure->m_env;
                *(cache + 1) = MakeObject(R1);
                *ra = MakeObject(R1);
                break;
            }
            cache->v.table = 0;
            Metatable* meta = env->m_meta;
            if (meta)
            {
                const HksObject handler = MakeRegister(HKS_METATABLE_GET(s, meta, M_INDEX));
                if (RegType(handler) == TNIL)
                {
                    hks_obj_newnil(ra);
                    break;
                }
                HksValue table;
                table.table = env;
                const HksObject result = gettable_event_string_outofline_tail(s, MakeRegister(TTABLE, table), key, pc, handler, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = result;
                R1 = MakeRegister(result);
            }
            else
                hks_obj_newnil(ra);
            break;
        }
        case HKS_OPCODE_LOADK:
            *ra = *K_BX(insn, consts);
            break;
        case HKS_OPCODE_LT:
        case HKS_OPCODE_LT_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            const HksObject bv = MakeRegister(*left);
            const HksObject cv = MakeRegister(*right);
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number < right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) < 0) == expected;
            else
            {
                const HksObject handler = getrelhandler(s, left, right, M_LT, "<");
                if (stateCheckStack(s, 3))
                    s->m_callStack.growApiStack(s, 3);
                S_API_STACK_PUSH(s, handler, bv, cv);
                vm_call_internal(s, (void*)2, 1, pc);
                base = S_API_STACK_BASE(s);
                const HksObject result = S_API_STACK_POP(s);
                matches = toboolean_reg(result) == expected;
            }
            if (matches)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_JMP:
            ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
            break;
        case HKS_OPCODE_TEST:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_TEST_R1:
        {
            int expected = GET_OPERAND_C(insn);
            if (toboolean_reg(R1) == expected)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_GETUPVAL:
        {
            const HksObject* value = closureGetUpValue(closure, GET_OPERAND_B(insn))->loc;
            *ra = *value;
            R1 = MakeRegister(*value);
            break;
        }
        case HKS_OPCODE_SETUPVAL:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETUPVAL_R1:
        {
            UpValue* uv = closureGetUpValue(closure, GET_OPERAND_B(insn));
            *uv->loc = MakeObject(R1);
            GC_WRITE_BARRIER(s->m_global->m_collector, uv, uv->loc);
            break;
        }
        case HKS_OPCODE_EQ:
        case HKS_OPCODE_EQ_BK:
        {
            const HksObject bv = MakeRegister(*RK_B(insn, consts, base));
            const HksObject cv = MakeRegister(*RK_C(insn, consts, base));
            int expected = GET_OPERAND_A(insn);
            int equal = 0;
            unsigned int bt = bv.t & 0xf;
            if (equalTObject(&bv, &cv))
                equal = 1;
            else if (bt == (cv.t & 0xf))
            {
                switch (bt)
                {
                case TTABLE:
                case TUSERDATA:
                case TSTRUCT:
                {
                    const HksObject handler = getcomphandler(s, &bv, &cv, M_EQ);
                    if (RegType(handler) != TNIL)
                    {
                        if (stateCheckStack(s, 3))
                            s->m_callStack.growApiStack(s, 3);
                        S_API_STACK_PUSH(s, handler, bv, cv);
                        vm_call_internal(s, (void*)2, 1, pc);
                        base = S_API_STACK_BASE(s);
                        const HksObject result = S_API_STACK_POP(s);
                        equal = toboolean_reg(result);
                    }
                }
                }
            }
            if (equal == expected)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_TFORLOOP:
        {
            int nresults = GET_OPERAND_C(insn);
            HksObject* control;
            if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_inext)
            {
                int index = (int)ra[2].v.number + 1;
                HksObject res;
                if ((ra[1].t & 0xf) == TTABLE)
                    res = ra[1].v.table->getArrayValue(index);
                else
                    res = ra[1].v.tstruct->getArrayValue(index);
                ra[4] = res;
                if ((res.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                else
                    ra[2].v.number += 1.0f;
                control = &ra[3];
                *control = ra[2];
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_next)
            {
                HksObject value;
                if ((ra[1].t & 0xf) == TTABLE)
                    value = ra[1].v.table->getNext(&ra[2]);
                else
                    value = ra[1].v.tstruct->getNext(&ra[2]);
                if ((value.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                control = &ra[3];
                ra[3] = ra[2];
                ra[4] = value;
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == FUN_141a2ddb0)
            {
                control = &ra[3];
                if ((ra[1].t & 0xf) == TTABLE)
                    ra[1].v.table->hksNext(ra[2], ra[3], ra[4]);
                else
                    ra[1].v.tstruct->struct_next_implementation(ra[2], ra[3], ra[4]);
                if ((ra[2].t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[3]);
            }
            else
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    ra = R_A(insn, S_API_STACK_BASE(s));
                }
                S_API_STACK_PUSH(s, ra[0], ra[1], ra[2]);
                vm_call_internal(s, (void*)2, nresults, pc);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                for (int i = nresults - 1; i >= 0; --i)
                    ra[3 + i] = S_API_STACK_POP(s);
                control = &ra[3];
                ra[2] = *control;
            }
            if ((control->t & 0xf) != TNIL)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_FORPREP:
        {
            float init = 0.0f;
            float limit = 0.0f;
            float step = 0.0f;
            if (tonumber(&ra[0], &init) || tonumber(&ra[1], &limit) || tonumber(&ra[2], &step))
                hksi_luaL_error(s, "number expected for loop variables");
            float count = (limit - init) / step;
            if (!(count >= 0.0f))
                count = -1.0f;
            if (!(1073741824.0f - count >= 0.0f))
                count = -1.0f;
            ra[2].v.number = step;
            ra[1].t = TLIGHTUSERDATA;
            ra[2].t = TNUMBER;
            ra[1].v.ptr = (void*)(__int64)((int)count + 1);
            hks_obj_newnumber(init - step, &ra[0]);
            hks_obj_newnumber(init, &ra[3]);
            ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
            insn = pc->code;
            ADVANCE_INSTRUCTION_POINTER(1);
            ra = R_A(insn, base);
        }
        case HKS_OPCODE_FORLOOP:
        {
            int count = ra[1].v.native;
            float next = ra[2].v.number + ra[0].v.number;
            if (count > 0)
            {
                --count;
                ra[1].v.ptr = (void*)(__int64)count;
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
                HksObject* index = &ra[0];
                index->t = TNUMBER;
                index->v.number = next;
                hks_obj_newnumber(next, &ra[3]);
            }
            break;
        }
        case HKS_OPCODE_LOADBOOL:
        {
            HksValue* value = &ra->v;
            value->boolean = GET_OPERAND_B(insn);
            ra->t = TBOOLEAN;
            int skipped = GET_OPERAND_C(insn);
            ADVANCE_INSTRUCTION_POINTER(skipped);
            break;
        }
        case HKS_OPCODE_LE:
        case HKS_OPCODE_LE_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number <= right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) <= 0) == expected;
            else
            {
                const HksObject handler = getcomphandler(s, left, right, M_LE);
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                }
                if (RegType(handler) != TNIL)
                {
                    S_API_STACK_PUSH(s, handler, *left, *right);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = toboolean_reg(result) == expected;
                }
                else
                {
                    const HksObject lessHandler = getrelhandler(s, left, right, M_LT, "<");
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                    S_API_STACK_PUSH(s, lessHandler, *right, *left);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = !toboolean_reg(result) == expected;
                }
            }
            if (matches)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_NEWTABLE:
        {
            HksValue value;
            value.table = HashTable::Create(s, FUN_141a31e40(GET_OPERAND_B(insn)), FUN_141a31e40(GET_OPERAND_C(insn)));
            HksValue* target = &ra->v;
            *target = value;
            ra->t = TTABLE;
            R1 = MakeRegister(TTABLE, value);
            break;
        }
        case HKS_OPCODE_NEWSTRUCT:
        {
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            const StructProto* proto = StructUtil::findProto(s, protoIndex);
            HksValue value;
            value.tstruct = StructUtil::newInstance(s, proto, FUN_141a31e40(GET_OPERAND_B(insn)), FUN_141a31e40(GET_OPERAND_C(insn)));
            HksValue* target = &ra->v;
            *target = value;
            ra->t = TSTRUCT;
            R1 = MakeRegister(TSTRUCT, value);
            break;
        }
        case HKS_OPCODE_SELF:
        {
            const HksObject* rb = R_B(insn, base);
            const HksObject object = MakeRegister(*rb);
            const HksObject key = MakeRegister(*RK_C(insn, consts, base));
            ra[1] = MakeObject(*rb);
            const HksObject result = gettable_event_string(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(result);
            R1 = MakeRegister(result);
            break;
        }
        case HKS_OPCODE_NOT:
            R1 = MakeRegister(*R_B(insn, base));
        case HKS_OPCODE_NOT_R1:
        {
            HksValue* value = &ra->v;
            value->boolean = !toboolean_reg(R1);
            ra->t = TBOOLEAN;
            break;
        }
        case HKS_OPCODE_LEN:
        {
            const HksObject* rb = R_B(insn, base);
            switch ((HksObjectType)(rb->t & 0xf))
            {
            case TTABLE:
                hks_obj_newnumber((float)rb->v.table->contiguousArraySize(), ra);
                break;
            case TSTRUCT:
                hks_obj_newnumber((float)rb->v.tstruct->getArraySize(), ra);
                break;
            case TSTRING:
                hks_obj_newnumber((float)(int)rb->v.str->getLength(), ra);
                break;
            default:
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    rb = R_B(insn, S_API_STACK_BASE(s));
                }
                HksObject nilValue = DAT_145b0a498;
                callBinaryHandler(s, rb, &nilValue, M_LEN, "#", pc);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = MakeObject(S_API_STACK_POP(s));
                break;
            }
            }
            break;
        }
        case HKS_OPCODE_TAILCALL_I:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_TAILCALL_I_R1:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
        tailcall_ifunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if (RegType(R1) != TIFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_TAILCALL_C);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            closure = ra->v.closure;
            s->m_callStack.functionTailCall(s, ra, arg_end);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            CHECK_INSTRUCTION_POINTER();
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_TAILCALL_C:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
        tailcall_cfunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if ((ra->t & 0xf) != TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_TAILCALL_M);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, -1, ra, arg_end, pc);
            int n = callCFunction(s, cc);
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            break;
        }
        case HKS_OPCODE_TAILCALL_M:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
        tailcall_metamethod:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                unsigned int type = ra->t & 0xf;
                if (type == TIFUNCTION || type == TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_TAILCALL);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            tailcall_top = non_function_call(s, ra, arg_end);
            base = S_API_STACK_BASE(s);
            ra = R_A(insn, base);
            int newType = ra->t & 0xf;
            if (newType == TIFUNCTION)
            {
                R1 = MakeRegister(*ra);
                goto tailcall_ifunction;
            }
            if (newType == TCFUNCTION)
                goto tailcall_cfunction;
            hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, newType));
            break;
        }
        case HKS_OPCODE_TAILCALL:
        tailcall_any:
            switch ((HksObjectType)(ra->t & 0xf))
            {
            case TIFUNCTION:
                R1 = MakeRegister(*ra);
                goto tailcall_ifunction;
            case TCFUNCTION:
                goto tailcall_cfunction;
            default:
                goto tailcall_metamethod;
            }
        case HKS_OPCODE_SETLIST:
        {
            int n = GET_OPERAND_B(insn);
            int block = GET_OPERAND_CK(insn);
            HashTable* table;
            if ((ra->t & 0xf) == TTABLE)
                table = ra->v.table;
            else
                table = ra->v.tstruct->ensureBackTableForArrayInsert(s, 0, 0, 0);
            if (block == 0)
            {
                block = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            int first = (block - 1) * 50;
            if (n == 0)
            {
                n = (int)(S_API_STACK_TOP(s) - (ra + 1));
                table->setArraySize(s, first + n);
            }
            table->arrayInserts(s, first + 1, first + n, ra + 1);
            FUN_141a539e0(s, closure->m_cache.m_numRegisters);
            break;
        }
        case HKS_OPCODE_LOADNIL:
        {
            HksObject* last = R_B(insn, base);
            for (; ra <= last; ++ra)
                hks_obj_newnil(ra);
            break;
        }
        case HKS_OPCODE_SETGLOBAL:
        {
            const HksObject* key = K_BX(insn, consts);
            HksValue value;
            value.table = closure->m_env;
            settable_event_string(s, MakeRegister(TTABLE, value), key->v.str, ra, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_TESTSET:
        {
            const HksObject* rb = R_B(insn, base);
            int expected = GET_OPERAND_C(insn);
            if (hks_obj_toboolean(rb) == expected)
            {
                *ra = *rb;
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_CONCAT:
        {
            unsigned int a = GET_OPERAND_A(insn);
            int first = GET_OPERAND_B(insn);
            int last = GET_OPERAND_C(insn);
            int n = last - first + 1;
            if (stateCheckStack(s, n))
            {
                s->m_callStack.growApiStack(s, n);
                base = S_API_STACK_BASE(s);
            }
            memcpy(S_API_STACK_TOP(s), base + first, n * sizeof(HksObject));
            S_API_STACK_TOP(s) += n;
            hksi_lua_concat(s, n);
            base = S_API_STACK_BASE(s);
            base[a] = MakeObject(S_API_STACK_POP(s));
            break;
        }
        case HKS_OPCODE_CLOSE:
            closePendingUpvalues(s, ra);
            break;
        case HKS_OPCODE_CLOSURE:
        {
            int index = GET_OPERAND_BX(insn);
            HksClosure* created = createHksClosure(s, closure->m_method->children.data[index], closure->m_env);
            ra->t = TIFUNCTION;
            ra->v.closure = created;
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
                closureSetUpValue(created, i, 0);
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
            {
                unsigned int capture = pc->code;
                ADVANCE_INSTRUCTION_POINTER(1);
                int source = GET_OPERAND_BX(capture);
                UpValue* uv;
                if (GET_OPERAND_A(capture) == 1)
                {
                    for (uv = s->pending; uv; uv = uv->m_next)
                    {
                        if (uv->loc == base + source)
                            break;
                    }
                    if (!uv)
                    {
                        closure->m_mayHaveUpvalues = 1;
                        uv = (UpValue*)getMemoryNoSweep(s, sizeof(UpValue), Alloc_Upvalue);
                        memset(&uv->m_storage, 0, sizeof(UpValue) - sizeof(ChunkHeader));
                        uv->loc = base + source;
                        uv->m_next = s->pending;
                        s->m_global->m_collector.writeBarrierNewObject(uv);
                        s->pending = uv;
                    }
                }
                else
                    uv = closureGetUpValue(closure, source);
                GC_WRITE_BARRIER(s->m_global->m_collector, created, uv->loc);
                closureSetUpValue(created, i, uv);
            }
            break;
        }
        case HKS_OPCODE_VARARG:
        {
            unsigned int count = GET_OPERAND_B(insn);
            unsigned int available = s->m_callStack.getCurrentNumVarArgs();
            unsigned int copied = ktl::kmin<unsigned int>(available, count - 1);
            int needed = (int)(ra + copied - S_API_STACK_TOP(s));
            if (needed > 0 && stateCheckStack(s, needed))
            {
                s->m_callStack.growApiStack(s, needed);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
            }
            const HksObject* source = base - available - 1;
            HksObject* destination = ra;
            for (unsigned int i = 0; i < copied; ++i)
                *destination++ = *source++;
            for (__int64 i = (int)copied; i < (int)count; ++i)
                hks_obj_newnil(&ra[i]);
            if (count == 0)
                S_API_STACK_TOP(s) = ra + copied;
            break;
        }
        case HKS_OPCODE_CHECKTYPE_D:
        {
            if (sharing != BYTECODE_SHARING_OFF)
                break;
            unsigned int actual = ra->t & 0xf;
            if (actual != TNIL && (actual != TSTRUCT || ra->v.tstruct->getProto() != StructUtil::findProto(s, GET_OPERAND_BX(insn))))
            {
                --pc;
                FUN_141a31e70((unsigned int*)&pc->code);
                break;
            }
            insn = pc->code;
            ADVANCE_INSTRUCTION_POINTER(1);
            ra = R_A(insn, base);
        }
        case HKS_OPCODE_GETSLOT_D:
        {
            if (sharing != BYTECODE_SHARING_OFF)
                break;
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            if (inst->getValueTypePosOffset(position) == TNIL && inst->getProto()->m_hasMeta)
            {
                const StructSlot* slot = inst->getProto()->getSlot(StructUtil::posIndexToSlotIndex(position));
                HksObject key;
                key.v.str = slot->getName();
                key.t = TSTRING;
                const HksObject result = MakeRegister(gettable_event_outofline_struct(s, *rb, &key, pc, 0x20));
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = result;
                R1 = result;
            }
            else
            {
                R1 = MakeRegister(inst->getPosOffset(position));
                *ra = MakeObject(R1);
            }
            ADVANCE_INSTRUCTION_POINTER(1);
            break;
        }
        }
    }
}
}   // namespace f4m_142c12c10
#pragma pop_macro("ADVANCE_INSTRUCTION_POINTER")
#pragma pop_macro("CHECK_INSTRUCTION_POINTER")
#pragma pop_macro("GET_OPCODE")
#pragma pop_macro("GET_OPERAND_A")
#pragma pop_macro("GET_OPERAND_B")
#pragma pop_macro("GET_OPERAND_BX")
#pragma pop_macro("GET_OPERAND_C")
#pragma pop_macro("GET_OPERAND_CK")
#pragma pop_macro("GET_OPERAND_SBX")
