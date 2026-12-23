// src/f4staging/f4blk_141a20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141a27000
namespace f4m_141a27000 {
// src: PC_PDB_2019 0x141a27000
namespace hkbInternal {
namespace hks {

enum Opcode { OP_UNUSED };

class CompilerStateInterface {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned int getLineNumber();
};

class CodeGenerator {
public:
    void* m_acceptor;
    void* m_operators;
    void* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;

protected:
    unsigned int appendCode(unsigned int instruction, unsigned int line);
    unsigned int appendCodeABx(Opcode op, int a, unsigned int bc);
};

unsigned int CodeGenerator::appendCodeABx(Opcode op, int a, unsigned int bc)
{
    return appendCode((unsigned int)(((unsigned long long)(unsigned int)op << 25) & 0xfe000000) | (a & 0xff) | (bc << 8), m_stateInterface->getLineNumber());
}

}
}
}   // namespace f4m_141a27000

// @f4 0x141a27070
namespace f4m_141a27070 {
struct Inner_141a27070 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();   
};

struct Outer_141a27070 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner_141a27070* inner;   
};

void FUN_141a27220(Outer_141a27070* self, int index, int value);

void FUN_141a27070(Outer_141a27070* self, int index)
{
    int value = self->inner->unk28();
    FUN_141a27220(self, index, value);
}
}   // namespace f4m_141a27070

// @f4 0x141a270b0
namespace f4m_141a270b0 {
// v04: appendCodeAsBx.  The middle field is formed as (c + 0xffff) << 8,
// which is (c - 1) << 8 modulo 2^32.
// src: PDB 1.10.155 0x141a270b0

namespace hkbInternal {
namespace hks {

class CodeStream
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual unsigned int GetPosition();
};

class CodeGenerator
{
protected:
    void* m_state;            // 0x00
    void* m_allocator;        // 0x08
    void* m_proto;            // 0x10
    void* m_function;         // 0x18
    CodeStream* m_codeStream; // 0x20

    unsigned int appendCode(unsigned int code, unsigned int position);

protected:
    unsigned int FUN_141a270b0(unsigned int a, unsigned int b, unsigned int c);
};

unsigned int CodeGenerator::FUN_141a270b0(unsigned int a, unsigned int b, unsigned int c)
{
    return appendCode((static_cast<unsigned long long>(a) << 25) & 0xfe000000
                          | (c + 0xffff) << 8 | (unsigned char)b,
                      m_codeStream->GetPosition());
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a270b0

// @f4 0x141a27120
namespace f4m_141a27120 {
namespace hkbInternal
{
    struct lua_State;

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        enum Opcode
        {
            OP_LOADNIL = 26
        };

        unsigned int SET_INSN_ARGB(unsigned int insn, unsigned int b);

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            T& operator[](unsigned int index) const;

            unsigned int size() const { return m_size; }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<hksInstruction, 256, 2> m_instructions;
                char m_pad7f0[0xf6c - 0x7f0];
                int m_lastJumpTarget;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            unsigned int appendCodeABC(Opcode op, int a, int b, int c);
            void appendCodeNIL(unsigned int firstReg, unsigned int count);
        };

        // src: PC_PDB_2019 0x141a27120
        void CodeGenerator::appendCodeNIL(unsigned int firstReg, unsigned int count)
        {
            FunctionGenerationState& fs = getTopFun();
            const int pc = fs.m_instructions.size();
            if (pc > fs.m_lastJumpTarget && pc != 0)
            {
                hksInstruction& previous = fs.m_instructions[pc - 1];
                const unsigned int insn = previous.code;
                if ((unsigned char)((insn >> 25) & 0x7f) == OP_LOADNIL)
                {
                    const unsigned int pfrom = reinterpret_cast<const unsigned short&>(previous.code) & 0xff;
                    const unsigned int pto = (unsigned char)(insn >> 17);
                    if (pfrom <= firstReg && firstReg <= pto + 1)
                    {
                        if (firstReg + count - 1 > pto)
                            previous.code = SET_INSN_ARGB(insn, firstReg + count - 1);
                        return;
                    }
                }
            }
            appendCodeABC(OP_LOADNIL, firstReg, firstReg + count - 1, 0);
        }
    }
}
}   // namespace f4m_141a27120

// @f4 0x141a271f0
namespace f4m_141a271f0 {
void FUN_141a26f80(void* arg0, int arg1, int arg2, int arg3, int arg4);

void FUN_141a271f0(void* arg0, int arg1, int arg2)
{
    FUN_141a26f80(arg0, 9, arg1, arg2 + 1, 0);
}
}   // namespace f4m_141a271f0

// @f4 0x141a27220
namespace f4m_141a27220 {
// hkbInternal::hks::CodeGenerator::appendCode
// src: PDB 1.10.155

namespace hkbInternal {

struct hksInstruction
{
    int type;
};

namespace hks {

template <class T, int Capacity, int Kind>
struct HksDynamicVector
{
    T* data;
    int size;
    int capacity;
    int kind;
    int growBy;
    int reserved1;
    int reserved2;
    int reserved3;
    int reserved4[5];
    T values[Capacity];
    T* current;
    int count;
    int pad;

    T& increment();
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        unsigned char prefix[0x3a8];
        HksDynamicVector<hkbInternal::hksInstruction, 256, 2> instructions;
        HksDynamicVector<unsigned int, 256, 2> operands;
    };

    int appendCode(int type, int operand);

protected:
    void dischargeCurrentJumps();
    FunctionGenerationState& getTopFun() const;
};

int CodeGenerator::appendCode(int type, int operand)
{
    dischargeCurrentJumps();
    int index = getTopFun().instructions.count;
    getTopFun().instructions.current->type = type;
    getTopFun().instructions.increment();
    HksDynamicVector<unsigned int, 256, 2>& operands = getTopFun().operands;
    *operands.current = operand;
    operands.increment();
    return index;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a27220

// @f4 0x141a272b0
namespace f4m_141a272b0 {
void FUN_141a2ba30(void* self, void* arg);

void FUN_141a272b0(void* self, int mode, void* arg)
{
    if (mode == 0)
        FUN_141a2ba30(self, arg);
}
}   // namespace f4m_141a272b0

// @f4 0x141a272d0
namespace f4m_141a272d0 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TSTRING = 4,
        TSTRUCT = 12
    };

    namespace hks
    {
        class InternString;

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };

        class StructSlot
        {
        public:
            HksObjectType getType() const { const int type = m_type; return type == 0 ? TNONE : (HksObjectType)type; }

            InternString* m_name;
            unsigned short m_structId;
            unsigned char m_type;
            unsigned char m_position;
            int m_index;
            int m_slot10;
        };

        class StructProto
        {
        public:
            const StructSlot* findSlot(InternString* name) const;
            const StructSlot* findSlot(lua_State* state, Metamethod method) const;

            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };

        namespace StructUtil
        {
            const StructProto* findProto(lua_State* state, unsigned int index);
        }

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            unsigned int size() const { return (unsigned int)(m_top - m_data) + 1; }
            int canPush() const;
            int isFull() const { return m_top >= m_data && (unsigned int)(m_top - m_data) >= N - 1; }

            void push(const T& value)
            {
                ++m_top;
                *m_top = value;
            }

            void pop(unsigned __int64 count)
            {
                while (count--)
                    --m_top;
            }

            T m_storage[N];
            T* m_data;
            T* m_top;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            enum StructChainResult
            {
                SCR_FOUND = 0,
                SCR_UNKNOWN = 1,
                SCR_NOT_FOUND = 2
            };

            class StructResolutionChain
            {
            public:
                struct Entry
                {
                    Entry(const StructProto* proto, const StructSlot* slot, int isSlot) : m_proto(proto), m_slot(slot), m_isSlot(isSlot) {}

                    const StructProto* m_proto;
                    const StructSlot* m_slot;
                    int m_isSlot;
                };

                int m_isConsistentTypes;
                HksObjectType m_resultType;
                const StructProto* m_resultProto;
                HksStaticVector<Entry, 15> m_chain;
            };

        protected:
            StructChainResult resolveStructRead(const StructProto* proto, InternString* slotName, StructResolutionChain& chain, int strictCheck);
            lua_State* m_state;
        };

        // src: PC_PDB_2019 0x141a272d0
        CodeGenerator::StructChainResult CodeGenerator::resolveStructRead(const StructProto* proto, InternString* slotName, StructResolutionChain& chain, int strictCheck)
        {
            StructChainResult result = SCR_NOT_FOUND;
            const StructSlot* slot = 0;
            for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i)
            {
                if (proto->m_slots[i].m_name == slotName)
                {
                    slot = &proto->m_slots[i];
                    break;
                }
            }
            if (slot)
            {
                if (chain.m_chain.isFull())
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                chain.m_chain.push(StructResolutionChain::Entry(proto, slot, 0));
                const HksObjectType type = slot->getType();
                const StructProto* typeProto = 0;
                if (type == TSTRUCT)
                    typeProto = StructUtil::findProto(m_state, slot->m_structId);
                if (chain.m_resultType != TNONE)
                {
                    chain.m_isConsistentTypes = chain.m_isConsistentTypes && chain.m_resultType == type;
                    chain.m_isConsistentTypes = chain.m_isConsistentTypes && chain.m_resultProto == typeProto;
                }
                chain.m_resultProto = typeProto;
                chain.m_resultType = type;
                result = SCR_FOUND;
            }
            else
            {
                if (proto->m_hasBacking)
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                if (!proto->m_hasMeta)
                {
                    chain.m_resultType = TNONE;
                    return result;
                }
                chain.m_chain.push(StructResolutionChain::Entry(proto, 0, 0));
            }
            if (proto->m_hasMeta)
            {
                const StructSlot* metaSlot = &proto->m_slots[1];
                const unsigned __int64 savedSize = chain.m_chain.size();
                const int savedConsistent = chain.m_isConsistentTypes;
                const HksObjectType savedType = chain.m_resultType;
                const StructProto* savedProto = chain.m_resultProto;
                if (chain.m_chain.isFull())
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                chain.m_chain.push(StructResolutionChain::Entry(proto, metaSlot, 1));
                if (metaSlot->m_type != TSTRUCT)
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                lua_State* state = m_state;
                const StructProto* metaProto = StructUtil::findProto(state, metaSlot->m_structId);
                const StructSlot* indexSlot = metaProto->findSlot(state, HKS_METAMETHOD_INDEX);
                if (indexSlot)
                {
                    if (!chain.m_chain.canPush())
                    {
                        chain.m_resultType = TNONE;
                        return SCR_UNKNOWN;
                    }
                    chain.m_chain.push(StructResolutionChain::Entry(metaProto, indexSlot, 1));
                    if (indexSlot->m_type != TSTRUCT)
                    {
                        chain.m_resultType = TNONE;
                        return SCR_UNKNOWN;
                    }
                    const StructChainResult sub = resolveStructRead(StructUtil::findProto(m_state, indexSlot->m_structId), slotName, chain, strictCheck);
                    if (sub == SCR_FOUND)
                        return SCR_FOUND;
                    if (sub == SCR_UNKNOWN)
                        return SCR_UNKNOWN;
                    if (sub == SCR_NOT_FOUND)
                    {
                        chain.m_chain.pop(chain.m_chain.size() - savedSize);
                        chain.m_isConsistentTypes = savedConsistent;
                        chain.m_resultProto = savedProto;
                        chain.m_resultType = savedType;
                        return result;
                    }
                }
                else
                {
                    if (metaProto->m_hasBacking)
                    {
                        chain.m_resultType = TNONE;
                        return SCR_UNKNOWN;
                    }
                    chain.m_chain.pop(chain.m_chain.size() - savedSize);
                    chain.m_isConsistentTypes = savedConsistent;
                    chain.m_resultProto = savedProto;
                    chain.m_resultType = savedType;
                    return result;
                }
            }
            return result;
        }
    }
}
}   // namespace f4m_141a272d0

// @f4 0x141a276c0
namespace f4m_141a276c0 {
// Stand-ins for the Havok types this function touches, laid out at the offsets from the build's type records.
namespace hkbInternal {

namespace hks { class InternString; }

enum HksObjectType : int {
    HKS_NONE = 0,
    HKS_NUMBER = 1,
    HKS_TABLE = 12,
    HKS_INVALID = -1
};

struct HksObject {
    uint64_t m_typeBits;
    uint64_t m_value;
};

class StructProto {
public:
    unsigned char m_opaque[0x18];
    hks::InternString* m_name;
};

namespace hks {

class InternString {
public:
    unsigned char m_opaque[56];
};

template <class T, int N, int M>
class HksDynamicVector {
public:
    T& operator[](unsigned int index) const;
};

class CodeGenerator {
public:
    enum StructAssignmentType {
        ASSIGN_OK = 0,
        ASSIGN_POSSIBLE = 1,
        ASSIGN_BAD = 2
    };

    enum ExpressionKind {
        EXPR_INVALID = 0,
        EXPR_ANY = 1,
        EXPR_NUMBER = 2,
        EXPR_STRING = 3,
        EXPR_TABLE = 4,
        EXPR_ARRAY = 5
    };

    class ExpDescription {
    public:
        ExpressionKind m_kind;                  // +0x00
        unsigned char m_pad0[4];
        struct {
            uint32_t m_index;                   // +0x08
            unsigned char m_pad[44];
        } m_data;
        unsigned char m_pad1[0x28];
        HksObjectType m_inferredType;           // +0x60
        unsigned char m_pad2[4];
        const StructProto* m_inferredProto;     // +0x68
    };

    class StructResolutionChain {
    public:
        int m_isConsistentTypes;                // +0x00
        HksObjectType m_resultType;             // +0x04
        const StructProto* m_resultProto;       // +0x08
        unsigned char m_pad[376];
    };

    class FunctionGenerationState {
    public:
        unsigned char m_opaque[0x18];
        HksDynamicVector<HksObject, 32, 2> m_objects;
    };

protected:
    FunctionGenerationState& getTopFun() const;
    void signalError(const char* message, InternString* slotName, HksObjectType type);
    void signalError(const char* message, InternString* found, InternString* slotName, InternString* expected);

    StructAssignmentType checkSlotAssign(InternString* slotName, const ExpDescription& val, StructResolutionChain& chain);
};

extern const char DAT_142df8780[];
extern const char DAT_142df87d0[];

// src: PC_PDB_2019 0x141a276c0
CodeGenerator::StructAssignmentType CodeGenerator::checkSlotAssign(
    InternString* slotName, const ExpDescription& val, StructResolutionChain& chain)
{
    if (!chain.m_isConsistentTypes)
        return ASSIGN_BAD;

    const StructProto* proto = nullptr;
    HksObjectType type = HKS_NONE;

    switch (val.m_kind) {
    case EXPR_ANY:
        return ASSIGN_OK;
    case EXPR_NUMBER:
    case EXPR_STRING:
        type = HKS_NUMBER;
        break;
    case EXPR_TABLE: {
        const HksObject obj = getTopFun().m_objects[val.m_data.m_index];
        type = static_cast<HksObjectType>(obj.m_typeBits & 0xf);
        if (type == HKS_TABLE)
            proto = *reinterpret_cast<const StructProto* const*>(reinterpret_cast<const unsigned char*>(obj.m_value) + 0x18);
        break;
    }
    case EXPR_ARRAY:
        type = static_cast<HksObjectType>(3);
        break;
    default:
        type = val.m_inferredType;
        proto = val.m_inferredProto;
        break;
    }

    if (type == HKS_NONE)
        return ASSIGN_OK;

    if (chain.m_resultType == HKS_INVALID)
        return ASSIGN_POSSIBLE;

    if (type == HKS_INVALID)
        return static_cast<StructAssignmentType>(type + 3);

    if (chain.m_resultType != type)
        signalError(DAT_142df8780, slotName, chain.m_resultType);

    if (proto == chain.m_resultProto)
        return ASSIGN_POSSIBLE;

    InternString* foundName = proto->m_name;
    InternString* expectedName = chain.m_resultProto->m_name;
    signalError(DAT_142df87d0, foundName, slotName, expectedName);
    return ASSIGN_POSSIBLE;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a276c0

// @f4 0x141a277d0
namespace f4m_141a277d0 {
extern void FUN_141a2ba50(uint64_t, uint64_t, uint64_t);

void FUN_141a277d0(int64_t argument1,int64_t argument2)
{
  if (((*(int *)(argument1 + 0x28) == 0) || (argument2 == 0)) || (*(int *)(argument2 + 0xc) != 0)) {
    return;
  }
  FUN_141a2ba50((uint64_t)(argument1), (uint64_t)("Attempt to assign to number indexes on instances of structure \'%s\' is not allowed."), (uint64_t)(*(uint64_t *)(argument2 + 0x18)));
  return;
}
}   // namespace f4m_141a277d0

// @f4 0x141a27800
namespace f4m_141a27800 {
namespace hkbInternal {
struct lua_State;
namespace hks { class InternString; }
struct HksObject {
    size_t type;
    hks::InternString* string;
};
struct HksCompilerSettings { int m_emitStructCode; };
namespace hks {
class CompilerStateInterface;
enum HksValueType { Unknown = -1, Nil, String = 4, Struct = 12 };
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int valueType() const {
        int type = m_type;
        if (type == Nil)
            type = Unknown;
        return type;
    }
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    const StructSlot* findSlot(InternString*) const;
};
namespace StructUtil { const StructProto* findProto(lua_State*, unsigned); }
template<class T, int N, int G> class HksDynamicVector {
public:
    T& operator[](unsigned) const;
};
class CompilerParseAcceptor { public: virtual ~CompilerParseAcceptor(); };
class BinOperatorEnum {};
class UnOperatorEnum {};
class CodeGenerator : public CompilerParseAcceptor, BinOperatorEnum, UnOperatorEnum {
    lua_State* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;
    HksCompilerSettings m_settings;
protected:
    enum StructAssignmentType { UnresolvedAssignment = 3, DynamicAssignment = 4 };
    enum ExpressionKind { NilLiteral = 1, TrueLiteral, FalseLiteral, Constant, NumberLiteral, Call = 12, VarArg };
    class ExpDescription {
    public:
        ExpressionKind m_kind;
        union { unsigned info; __int64 storage[6]; } m_data;
        char m_exitsAndChain[40];
        int m_inferredType;
    };
    class FunctionGenerationState {
    public:
        void *m_state, *m_method, *m_constantsHash;
        HksDynamicVector<HksObject,32,2> m_constants;
    };
    class StructResolutionChain {
    public:
        struct Entry { const StructProto* m_proto; const StructSlot* m_slot; int m_isAbortOnNil; };
        int m_isConsistentTypes, m_resultType;
        const StructProto* m_resultProto;
        Entry m_storage[15];
        Entry* m_data;
        Entry* m_currentPosition;
        void append(const StructProto* proto, const StructSlot* slot) {
            Entry entry = {proto, slot, 1};
            *++m_currentPosition = entry;
        }
    };
    FunctionGenerationState& getTopFun() const;
    void signalError(const char*);
    void signalError(const char*, InternString*);
    void signalError(const char*, InternString*, InternString*);
    StructAssignmentType checkSlotAssign(InternString*, const ExpDescription&, StructResolutionChain&);
    StructAssignmentType checkStructSlotConstruct(const StructProto*, const ExpDescription&, const ExpDescription&, StructResolutionChain&);
};
extern const char DAT_142df86f0[], DAT_142df8830[], DAT_142df8890[];

// src: PC_PDB_2019 0x141a27800
CodeGenerator::StructAssignmentType CodeGenerator::checkStructSlotConstruct(
    const StructProto* proto, const ExpDescription& indexExp, const ExpDescription& valExp, StructResolutionChain& chain) {
    if (!m_settings.m_emitStructCode || !proto)
        return DynamicAssignment;
    switch (indexExp.m_kind) {
    case NilLiteral:
        signalError("Table index is nil.");
        break;
    case Constant: {
        HksObject key = getTopFun().m_constants[indexExp.m_data.info];
        if ((key.type & 15) == String) {
            const StructSlot* slot = proto->findSlot(key.string);
            if (slot) {
                chain.m_isConsistentTypes = 1;
                chain.m_resultType = slot->valueType();
                if (chain.m_resultType == Struct)
                    chain.m_resultProto = StructUtil::findProto(m_state, slot->m_protoIndex);
                chain.append(proto, slot);
                return checkSlotAssign(key.string, valExp, chain);
            }
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(DAT_142df86f0, key.string, proto->m_name);
            break;
        } else {
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(DAT_142df8830, proto->m_name);
            break;
        }
    }
    case TrueLiteral:
    case FalseLiteral:
    case NumberLiteral:
        if (proto->m_hasBacking)
            return DynamicAssignment;
        signalError(DAT_142df8890, proto->m_name);
        break;
    case Call:
    case VarArg:
        if (indexExp.m_inferredType != String && indexExp.m_inferredType != Unknown) {
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(DAT_142df8830, proto->m_name);
            break;
        }
        return UnresolvedAssignment;
    }
    return UnresolvedAssignment;
}
}
}
}   // namespace f4m_141a27800

// @f4 0x141a27a00
namespace f4m_141a27a00 {
// src: PC_PDB_2019 0x141a27a00
namespace hkbInternal {
namespace hks {
class InternString;
struct StructSlot { InternString* m_name; unsigned short pad[8]; };
struct StructProto {
  unsigned long long m_slotsSize;
  int m_hasMeta;
  int m_hasBacking;
  int m_isForward;
  unsigned short m_protoIndex;
  InternString* m_name;
  StructSlot m_slots[1];
};
class CodeGenerator {
public:
  char pad[0x28];
  int m_flag;
  void checkConstructorSlotAssign(const StructProto* proto, InternString* slotName);
protected:
  void signalError(const char* fmt, InternString* a, InternString* b);
};
extern const char DAT_142df86f0[];
void CodeGenerator::checkConstructorSlotAssign(const StructProto* proto, InternString* slotName)
{
  if (m_flag == 0 || !proto) return;
  const StructSlot* found = 0;
  for (unsigned long long i = 0; i < proto->m_slotsSize; i++) {
    if (proto->m_slots[i].m_name == slotName) { found = &proto->m_slots[i]; break; }
  }
  if (found) return;
  if (proto->m_hasBacking != 0) return;
  signalError(DAT_142df86f0, slotName, proto->m_name);
}
}
}
}   // namespace f4m_141a27a00

// @f4 0x141a27a70
namespace f4m_141a27a70 {
// src: PC_PDB_2019 0x141a27a70 (function name, parameter names and the local)
// src: PDB 1.10.155 (class, struct, union, member, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// hkbInternal::hks::s_compilerTypeName (src: PDB 1.10.155), a const char*[16] the shared map does not name: entry i is the name of the type whose value is i - 2
extern const char* DAT_14383b5d0[];

namespace hkbInternal
{
    // src: PDB 1.10.155 (enumeration, the enumerators)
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

    struct lua_State;

    namespace hks
    {
        struct HashTable;
        struct HksClosure;
        class InternString;
        struct StructInst;
        struct UserData;
        struct cclosure;
        class StructProto;

        // src: PDB 1.10.155 (members at their offsets, the size, 0x8)
        class GenericChunkHeader
        {
        public:
            unsigned __int64 m_flags;
        };

        // src: PDB 1.10.155 (base, members at their offsets, the size, 0x38)
        class InternString : public GenericChunkHeader
        {
        public:
            unsigned __int64 m_lengthbits;
            unsigned int m_hash;
            char m_data[30];
        };

        // src: PDB 1.10.155 (members at their offsets, the size, 0x38, gaps named by their offset)
        class StructProto
        {
        public:
            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            unsigned char unknown020[0x18];
        };

        // src: PDB 1.10.155 (class template, members at their offsets)
        template <typename StoreT, int StoreN>
        class HksStaticVector
        {
        public:
            StoreT m_storage[StoreN];
            StoreT* m_data;
            StoreT* m_top;
        };

    }

    namespace hks
    {
        // src: PDB 1.10.155 (base, the virtual destructor)
        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        // src: PDB 1.10.155 (bases)
        struct BinOperatorEnum
        {
        };

        // src: PDB 1.10.155 (base)
        struct UnOperatorEnum
        {
        };

        // src: PDB 1.10.155 (bases, nested enumerations and class; further members of the class are not used here)
        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            // src: PDB 1.10.155 (enumeration, the enumerators)
            enum ExpressionKind
            {
                VVOID = 0,
                VNIL = 1,
                VTRUE = 2,
                VFALSE = 3,
                VK = 4,
                VKNUM = 5,
                VLOCAL = 6,
                VUPVAL = 7,
                VGLOBAL = 8,
                VSLOT = 9,
                VINDEXED = 10,
                VJMP = 11,
                VRELOCABLE = 12,
                VNONRELOC = 13,
                VCALL = 14,
                VVARARG = 15,
                VINTRINSIC = 0x10
            };

            // src: PDB 1.10.155 (enumeration, the enumerators)
            enum IntrinsicType
            {
                HKS_NO_INTRINSIC = 0,
                HKS_INTRINSIC_INDEX = 1,
                HKS_INTRINSIC_INDEX_LITERAL = 2,
                HKS_INTRINSIC_NEWINDEX = 3,
                HKS_INTRINSIC_NEWINDEX_LITERAL = 4,
                HKS_INTRINSIC_SELF = 5,
                HKS_INTRINSIC_SELF_LITERAL = 6,
                HKS_INTRINSIC_SELF_PLACEHOLDER = 7
            };

            // src: PDB 1.10.155 (members at their offsets, the size, 0x70)
            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                // m_data, the union of the expression's fields (src: PDB 1.10.155): never read here, so a gap from the end of m_kind to m_trueExitsJumpList
                unsigned char unknown004[0x34];
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                hkbInternal::HksObjectType m_inferredType;
                const hkbInternal::hks::StructProto* m_inferredProto;
            };

        protected:
            void signalError(const char* text);
            int checkTypedAssign(hkbInternal::HksObjectType varType, const hkbInternal::hks::StructProto* varProto,
                                 const ExpDescription& val);
        };
    }

    // src: PC_PDB_2019 0x141a05f50
    int hkss_stringPrint(char*, const unsigned __int64, const char*, ...);
}

// src: PC_PDB_2019 0x141a27a70
int hkbInternal::hks::CodeGenerator::checkTypedAssign(hkbInternal::HksObjectType varType,
                                                      const hkbInternal::hks::StructProto* varProto,
                                                      const ExpDescription& val)
{
    char buf[1024];

    if (varType == hkbInternal::TNIL)
        return 0;
    if (val.m_inferredType == hkbInternal::TNONE)
        return 1;
    if (val.m_inferredType == hkbInternal::TNIL)
        return 0;
    if (val.m_inferredType == varType)
    {
        if (varType != hkbInternal::TSTRUCT)
            return 0;
        if (val.m_inferredProto == varProto)
            return 0;
    }

    const char* inferredName = val.m_inferredType == hkbInternal::TSTRUCT ? val.m_inferredProto->m_name->m_data
                                                                           : "";
    const char* inferredKind = val.m_inferredType == hkbInternal::TSTRUCT
                                   ? "struct "
                                   : DAT_14383b5d0[(int)val.m_inferredType + 2];
    const char* varName = varType == hkbInternal::TSTRUCT ? varProto->m_name->m_data : "";
    const char* varKind = varType == hkbInternal::TSTRUCT ? "struct " : DAT_14383b5d0[(int)varType + 2];
    hkbInternal::hkss_stringPrint(buf, sizeof(buf), "Attempting to set local variable of type '%s%s' to type '%s%s'", varKind, varName, inferredKind, inferredName);
    signalError(buf);
    return 0;
}
}   // namespace f4m_141a27a70

// @f4 0x141a27b70
namespace f4m_141a27b70 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TSTRUCT = 12
    };

    namespace hks
    {
        class StructProto;
        struct Method;

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            void decrement();
            T& pop() { T* p = m_top; decrement(); return *p; }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            T m_storage[N];
            T* m_data;
            T* m_top;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            enum ExpressionKind
            {
                EXP_VOID = 0
            };

            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    void* m_ptr;
                    char m_raw[0x30];
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    HksObjectType m_type;
                    const StructProto* m_proto;
                    int m_known;
                };

                class ExpListEntry
                {
                public:
                    HksDynamicVector<TypeInfo, 4, 2> m_types;
                    int m_hasPending;
                    HksDynamicVector<TypeInfo, 4, 2> m_pending;
                };

                char m_header[0x17c0];
                HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            int checkTypedAssign(HksObjectType type, const StructProto* proto, const ExpDescription& exp);
            void emitTypeCheck(const FunctionGenerationState::TypeInfo& info, unsigned int reg);
            static FunctionGenerationState::TypeInfo copyTypeInfo(const FunctionGenerationState::TypeInfo* p) { return *p; }
            void emitExpressionListEntryTyping(const ExpDescription& topExp);
        };

        // src: PC_PDB_2019 0x141a27b70
        void CodeGenerator::emitExpressionListEntryTyping(const ExpDescription& topExp)
        {
            if (getTopFun().m_expListStack.m_top->m_hasPending)
            {
                FunctionGenerationState::TypeInfo t = copyTypeInfo(&getTopFun().m_expListStack.m_top->m_pending.pop());
                if (t.m_type != TNONE && checkTypedAssign(t.m_type, t.m_proto, topExp))
                    emitTypeCheck(t, topExp.m_data.m_s.m_info);
            }
        }
    }
}
}   // namespace f4m_141a27b70

// @f4 0x141a27c20
namespace f4m_141a27c20 {
struct Object;
struct Object2;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned short m14;
};

void FUN_141a27000(void*, int, void*, int);

void FUN_141a27c20(void* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg2->m0 != 0xc)
    {
        if (((unsigned int)(apArg2->m0 + 1)) <= 1)
        {
            return;
        }
        FUN_141a27000(apArg1, 0x52, apArg3, apArg2->m0);
        return;
    }
    FUN_141a27000(apArg1, 0x53, apArg3, apArg2->m8->m14);
}
}   // namespace f4m_141a27c20

// @f4 0x141a27c60
namespace f4m_141a27c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void* FUN_141a0dea0(void*, void*);
int FUN_141a0e2f0(void*, void*, void*, void*);
void* FUN_141a2ba30(void*, const char*);
int FUN_141a2ba50(void*, const char*, void*);

void FUN_141a27c60(Object3* apArg1, void* apArg2, Object2* apArg3, Object* apArg4)
{
    int result = FUN_141a0e2f0(apArg2, apArg2, apArg3, apArg4);
    apArg4->m0 = 0;
    if (result != -2)
    {
        if (result != -1)
        {
            if (result != 0xc)
            {
                apArg3->m0 = result;
                return;
            }
            FUN_141a2ba30(apArg1, "Type declaration 'struct' is not allowed.");
            return;
        }
        void* result3 = FUN_141a0dea0(apArg1->m10, apArg2);
        if (result3 != 0)
        {
            apArg3->m0 = 0xc;
            apArg4->m0 = result3;
            return;
        }
        FUN_141a2ba50(apArg1, "Type declaration '%s' does not match any built-in type or structure.", apArg2);
    }
    else
    {
        apArg3->m0 = 0xffffffff;
    }
}
}   // namespace f4m_141a27c60

// @f4 0x141a27d10
namespace f4m_141a27d10 {
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a2ba30(uint64_t, uint64_t);

void FUN_141a27d10(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  uint8_t buffer408 [1024];

  FUN_141a05f50((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)("Cannot index instances of \'%s\' with \'%s\'"), (uint64_t)(*(int64_t *)(argument2 + 0x18) + 0x14), (uint64_t)(argument3 + 0x14));
  FUN_141a2ba30((uint64_t)(argument1), (uint64_t)(buffer408));
  return;
}
}   // namespace f4m_141a27d10

// @f4 0x141a27d60
namespace f4m_141a27d60 {
namespace hkbInternal {
struct lua_State;
enum HksObjectType { Unknown = -1, Nil = 0, Struct = 12 };
namespace hks {
class InternString;
class StructSlot {
public:
  InternString *m_name;
  unsigned short m_protoIndex;
  unsigned char m_type;
  int m_specialSlot;
  unsigned char m_slotIndex, m_slotPosIndex;
  HksObjectType valueType() const {
    int type = m_type;
    if (type == Nil)
      type = Unknown;
    return HksObjectType(type);
  }
};
enum Metamethod { MetaNewIndex = 2 };
class StructProto {
public:
  size_t m_slotsSize;
  int m_hasMeta, m_hasBacking, m_isForward;
  unsigned short m_protoIndex;
  InternString *m_name;
  StructSlot m_slots[1];
  const StructSlot *findSlot(lua_State *, Metamethod) const;
  const StructSlot *findSlot(InternString *name) const {
    for (size_t i = 0; i < m_slotsSize; ++i)
      if (m_slots[i].m_name == name)
        return &m_slots[i];
    return 0;
  }
};
namespace StructUtil {
const StructProto *findProto(lua_State *, unsigned);
}
template <class T, int N> class HksStaticVector {
public:
  unsigned __int64 m_dataStorage[(N * sizeof(T) + 7) / 8];
  T *m_data;
  T *m_currentPosition;
  int canPush() const {
    return m_currentPosition < m_data ||
           unsigned(m_currentPosition - m_data) < N - 1;
  }
  unsigned size() const { return unsigned(m_currentPosition - m_data) + 1; }
  void push(const T &entry) { *++m_currentPosition = entry; }
  void pop(size_t n) {
    while (n--) {
      m_currentPosition->~T();
      --m_currentPosition;
    }
  }
};
class CompilerParseAcceptor {
public:
  virtual ~CompilerParseAcceptor();
};
class BinOperatorEnum {};
class UnOperatorEnum {};
class CodeGenerator : public CompilerParseAcceptor,
                      BinOperatorEnum,
                      UnOperatorEnum {
  lua_State *m_state;

protected:
  enum StructChainResult { Resolved, Dynamic, Absent };
  class StructResolutionChain {
  public:
    struct Entry {
      const StructProto *m_proto;
      const StructSlot *m_slot;
      int m_isAbortOnNil;
    };
    int m_isConsistentTypes;
    HksObjectType m_resultType;
    const StructProto *m_resultProto;
    HksStaticVector<Entry, 15> m_chain;
    void append(const StructProto *proto, const StructSlot *slot,
                int abortOnNil) {
      Entry entry = {proto, slot, abortOnNil};
      m_chain.push(entry);
    }
    struct State {
      int consistent;
      HksObjectType type;
      size_t size;
      const StructProto *proto;
    };
    void save(State &s) const {
      s.size = m_chain.size();
      s.consistent = m_isConsistentTypes;
      s.type = m_resultType;
      s.proto = m_resultProto;
    }
    void restore(const State &s) {
      m_chain.pop(m_chain.size() - s.size);
      m_isConsistentTypes = s.consistent;
      m_resultProto = s.proto;
      m_resultType = s.type;
    }
  };
  StructChainResult resolveStructWrite(const StructProto *, InternString *,
                                       StructResolutionChain &);
};

// src: PC_PDB_2019 0x141a27d60
CodeGenerator::StructChainResult
CodeGenerator::resolveStructWrite(const StructProto *proto,
                                  InternString *slotName,
                                  StructResolutionChain &chain) {
  StructChainResult result = Absent;
  const StructSlot *slot = proto->findSlot(slotName);
  if (slot) {
    if (!chain.m_chain.canPush()) {
      return Dynamic;
    }
    chain.append(proto, slot, 0);
    HksObjectType type = slot->valueType();
    const StructProto *fieldProto = 0;
    if (type == Struct)
      fieldProto = StructUtil::findProto(m_state, slot->m_protoIndex);
    if (chain.m_resultType != Unknown &&
        (chain.m_resultType != type || chain.m_resultProto != fieldProto))
      return Dynamic;
    chain.m_resultProto = fieldProto;
    chain.m_resultType = type;
    result = Resolved;
  } else {
    if (proto->m_hasBacking) {
      return Dynamic;
    }
    if (!proto->m_hasMeta) {
      return Absent;
    }
    chain.append(proto, 0, 0);
  }
  if (proto->m_hasMeta) {
    StructResolutionChain::State saved;
    chain.save(saved);
    const StructSlot *meta = &proto->m_slots[1];
    if (!chain.m_chain.canPush()) {
      return Dynamic;
    }
    chain.append(proto, meta, 1);
    if (meta->m_type != Struct) {
      return Dynamic;
    }
    lua_State *state = m_state;
    const StructProto *metaProto =
        StructUtil::findProto(state, meta->m_protoIndex);
    const StructSlot *indexSlot = metaProto->findSlot(state, MetaNewIndex);
    if (indexSlot) {
      if (!chain.m_chain.canPush()) {
        return Dynamic;
      }
      chain.append(metaProto, indexSlot, 1);
      if (indexSlot->m_type != Struct) {
        return Dynamic;
      }
      const StructProto *indexProto =
          StructUtil::findProto(m_state, indexSlot->m_protoIndex);
      StructChainResult childResult =
          resolveStructWrite(indexProto, slotName, chain);
      if (childResult == Resolved)
        return childResult;
      if (childResult == Dynamic)
        return childResult;
      if (childResult == Absent)
        return Dynamic;

    } else {
      if (metaProto->m_hasBacking) {
        return Dynamic;
      }
      chain.restore(saved);
      return result;
    }
  }
  return result;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a27d60
