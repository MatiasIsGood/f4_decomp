// src/f4staging/f4blk_141a20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a241a0
namespace f4m_141a241a0 {
// src: PC_PDB_2019 0x141a241a0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, union, enumeration and member names, bases and layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

namespace hkbInternal
{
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

    namespace hks
    {
        class StructProto;
        struct HashTable;
        class InternString;
        class StructInst;
        struct UserData;
        struct cclosure;
        struct HksClosure;
    }

    // src: PDB 1.10.155 (union members, the size, 0x8)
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

    // src: PDB 1.10.155 (members, the size, 0x10)
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {

        // src: PDB 1.10.155 (enumerators)
        enum Opcode
        {
            HKS_OPCODE_GETFIELD = 0,
            HKS_OPCODE_TEST = 1,
            HKS_OPCODE_CALL_I = 2,
            HKS_OPCODE_CALL_C = 3,
            HKS_OPCODE_RETURN = 9,
            HKS_OPCODE_TFORLOOP = 14,
            HKS_OPCODE_JMP = 0x1c,
            HKS_OPCODE_CALL = 0x1e,
            HKS_OPCODE_FORPREP = 0x3e,
            HKS_OPCODE_FORLOOP = 0x3f
        };

        // src: PDB 1.10.155 (members, the size, 0x20)
        template <typename T, int kCapacity>
        class HksStaticVector
        {
        public:
            HksStaticVector()
                : m_data(reinterpret_cast<T*>(m_dataStorage)), m_currentPosition(m_data - 1)
            {
            }

            unsigned __int64 m_dataStorage[2];
            T* m_data;
            T* m_currentPosition;
        };

        template <typename T, int kNodeSize, int kGrowth>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[kNodeSize];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            void decrement();

            lua_State* const m_state;
            Node m_stackNode;
            Node* m_firstNode;
            Node* m_currentNode;
            T* m_bufferCurrentPlace;
            T* m_bufferNextPlace;
            unsigned int m_size;
            unsigned int m_storageSize;
        };

        template <typename T, int kNodeSize, int kGrowth>
        class HksDynamicDestructVector : public HksDynamicVector<T, kNodeSize, kGrowth>
        {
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

        // src: PDB 1.10.155 (bases, the size, 0x9320)
        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            // src: PDB 1.10.155 (enumerators)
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

            // src: PDB 1.10.155 (members at their offsets, the size, 0x70)
            class ExpDescription
            {
            public:
                ExpDescription(ExpressionKind kind, int info)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(TNONE), m_inferredProto(0)
                {
                    switch (kind)
                    {
                    case VGLOBAL:
                    case VNONRELOC:
                    case VCALL:
                    case VVARARG:
                    case VINTRINSIC:
                        m_inferredType = TNONE;
                        break;
                    default:
                        break;
                    }
                    m_data.d.m_info = info;
                }

                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                        const StructProto* m_proto;
                        HksObject m_structIndex;
                        int m_intrinsicType;
                        unsigned int m_a;
                        unsigned int m_b;
                        unsigned int m_c;
                    } d;
                    float m_numericValue;
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            // src: PDB 1.10.155 (members at their offsets, the size, 0x1e10; untouched ranges are gaps)
            class FunctionGenerationState
            {
            public:
                unsigned char unknown000[0xc44];
                unsigned int m_firstFreeReg;
                unsigned char unknownc48[0x11c8];
            };

            virtual void onFunctionArgumentsEnd(const unsigned int firstLine);

        protected:
            HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
            FunctionGenerationState& getTopFun() const;
            int hasMultipleReturn(const ExpDescription& exp) const;
            void fixExpressionToNextRegister(ExpDescription& exp);
            unsigned int appendCodeABC(Opcode opcode, int a, int b, int c);
            void setLastInstructionLine(unsigned int line);

            unsigned char unknown010[0x9310];
        };

        // src: PC_PDB_2019 0x141a241a0
        void CodeGenerator::onFunctionArgumentsEnd(const unsigned int firstLine)
        {
            HksDynamicDestructVector<ExpDescription, 8, 2>& expStack = getExpStack(); // Q14: the expression stack, kept for the bytes (the PDB lists no such local); calling the getter again for the decrement measured 437 B against 282 B and differs
            ExpDescription* exp = expStack.m_bufferCurrentPlace; // the popped argument expression: read before the decrement, used after it
            expStack.decrement();
            ExpDescription* func = getExpStack().m_bufferCurrentPlace; // the function expression below the popped one
            int info = func->m_data.d.m_info; // the function expression's register index
            int numArgs; // the argument count minus one (-1 after a multiple-return last argument)
            if (hasMultipleReturn(*exp))
            {
                numArgs = -1;
            }
            else
            {
                if (exp->m_kind != VVOID)
                    fixExpressionToNextRegister(*exp);
                numArgs = getTopFun().m_firstFreeReg - info - 1;
            }
            if (func->m_inferredType == TIFUNCTION)
            {
                new (func) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL_I, info, numArgs + 1, 2));
            }
            else if (func->m_inferredType == TCFUNCTION)
            {
                new (func) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL_C, info, numArgs + 1, 2));
            }
            else
            {
                new (func) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL, info, numArgs + 1, 2));
            }

            setLastInstructionLine(firstLine);
            getTopFun().m_firstFreeReg = info + 1;
        }
    }
}
}   // namespace f4m_141a241a0

// @f4 0x141a24480
namespace f4m_141a24480 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TIFUNCTION = 9
    };

    namespace hks
    {
        class StructProto;
        struct Method;

        enum Opcode
        {
            OP_CLOSURE = 66,
            OP_DATA = 76
        };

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

            class iterator
            {
            public:
                T* get() const { return m_ptr; }

                T* next()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data + (N - 1))
                        {
                            m_node = m_node->m_next;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data;
                                ++m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            ++m_ptr;
                            ++m_index;
                        }
                        if (m_ptr == m_vector->m_end)
                            m_ptr = 0;
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getStartIterator()
            {
                iterator it;
                it.m_vector = this;
                if (m_top)
                {
                    it.m_node = m_head;
                    it.m_ptr = m_head->m_data;
                    it.m_index = 0;
                }
                else
                {
                    it.m_node = 0;
                    it.m_ptr = 0;
                    it.m_index = 0;
                }
                return it;
            }

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            T& increment();
            void decrement();

            void push(const T& value)
            {
                *m_end = value;
                increment();
            }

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
            HksStaticVector() : m_data(m_storage), m_top(m_storage - 1) {}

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
                EXP_VOID = 0,
                EXP_LOCAL = 6,
                EXP_RELOCABLE = 12
            };

            class ExpDescription
            {
            public:
                ExpDescription(ExpressionKind kind, int info, HksObjectType type, const StructProto* proto)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(type), m_inferredProto(proto)
                {
                    m_data.m_s.m_info = info;
                }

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

            class UpvalueDescription
            {
            public:
                void* m_name;
                int m_index;
                int m_isLocal;
            };

            class FunctionGenerationState
            {
            public:
                ~FunctionGenerationState();
                void popConstantsHash();

                lua_State* m_state;
                Method* m_method;
                char m_pad10[0xc50 - 0x10];
                HksDynamicVector<Method*, 8, 2> m_childMethods;
                char m_padcd8[0xe90 - 0xcd8];
                HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
                char m_padf58[0x1e10 - 0xf58];
            };

            virtual void onFunctionBodystatEnd();

        protected:
            ExpDescription& getTopExp() const;
            void closeFunction();
            unsigned int appendCodeABx(Opcode op, int a, unsigned int bx);

            lua_State* m_state;
            char m_pad18[0x560 - 0x18];
            HksDynamicDestructVector<FunctionGenerationState, 4, 4> m_fungenStack;
        };

        // src: PC_PDB_2019 0x141a24480
        void CodeGenerator::onFunctionBodystatEnd()
        {
            closeFunction();
            FunctionGenerationState& fs = *m_fungenStack.m_top;
            FunctionGenerationState& parent = m_fungenStack[m_fungenStack.m_size - 2];
            parent.m_childMethods.push(fs.m_method);
            m_fungenStack.decrement();
            new (&getTopExp()) ExpDescription(EXP_RELOCABLE, appendCodeABx(OP_CLOSURE, 0, parent.m_childMethods.m_size - 1), TIFUNCTION, 0);
            HksDynamicVector<UpvalueDescription, 8, 2>::iterator it = fs.m_upvalues.getStartIterator();
            for (UpvalueDescription* up = it.get(); up; up = it.next())
            {
                if (up->m_isLocal)
                    appendCodeABx(OP_DATA, 1, up->m_index);
                else
                    appendCodeABx(OP_DATA, 2, up->m_index);
            }
            fs.popConstantsHash();
            fs.~FunctionGenerationState();
        }
    }
}
}   // namespace f4m_141a24480

// @f4 0x141a24660
namespace f4m_141a24660 {
struct InlineBuffer16
{
  uint8_t storage[0x10];
  uint8_t *begin;
  uint8_t *last;

  InlineBuffer16()
  {
    begin = storage;
    last = storage - 1;
  }
};

struct ExpDescription
{
  uint32_t kind;
  uint32_t pad04;
  uint32_t info;
  uint8_t pad0c[0x2c];
  uint64_t unk38;
  InlineBuffer16 buf;
  uint32_t type;
  uint32_t pad64;
  uint64_t typeInfo;

  ExpDescription() : kind(0), unk38(0xffffffffffffffffULL)
  {
    typeInfo = 0;
    type = 0xffffffff;
    info = 0;
  }

  ExpDescription(uint32_t k, uint32_t i, uint32_t t, uint64_t ti)
    : kind(k), unk38(0xffffffffffffffffULL)
  {
    type = t;
    typeInfo = ti;
    info = i;
  }
};

struct ConstructorState
{
  ExpDescription exp;
  ExpDescription *topExp;
  uint64_t unk78;
  uint32_t unk80;
  uint8_t pad84[0x4c];
  InlineBuffer16 buf;
  uint8_t padf0[0x10];
  uint32_t pc;
  uint32_t pad104;
  uint64_t unk108;

  ConstructorState(ExpDescription *top, uint32_t codePc)
    : topExp(top), unk78(0), unk80(0), pc(codePc), unk108(0) {}
};

struct StructTypeInfo
{
  uint8_t pad00[0x14];
  uint16_t id;
};

struct CodeGenState
{
  uint8_t pad00[0x28];
  int32_t flag28;
  uint8_t pad2c[0x24];
  uint8_t ctorStates[0x470];
  ConstructorState *currentCtor;
  uint8_t pad4c8[0x8e50];
  StructTypeInfo *structType;
};

extern ExpDescription *FUN_141a26d20(CodeGenState *);
extern uint32_t FUN_141a26f80(CodeGenState *, uint32_t, int32_t, int32_t, int32_t);
extern uint32_t FUN_141a27000(CodeGenState *, uint32_t, int32_t, uint32_t);
extern void FUN_141a28580(CodeGenState *, ExpDescription *);
extern ConstructorState *FUN_141a54af0(void *);

inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

void FUN_141a24660(CodeGenState *self)
{
  if (self->flag28 != 0 && self->structType != 0) {
    uint32_t pc = FUN_141a26f80(self, 0x4b, 0, 0, 0);
    FUN_141a27000(self, 0x4c, 0, self->structType->id);
    ConstructorState *state = FUN_141a54af0(self->ctorStates);
    if (state != 0) {
      new (state) ConstructorState(FUN_141a26d20(self), pc);
    }
    self->currentCtor->unk108 = (uint64_t)self->structType;
    ExpDescription *top = FUN_141a26d20(self);
    if (top != 0) {
      new (top) ExpDescription(0xc, pc, 0xc, (uint64_t)self->structType);
    }
    self->structType = 0;
  }
  else {
    uint32_t pc = FUN_141a26f80(self, 0x34, 0, 0, 0);
    ConstructorState *state = FUN_141a54af0(self->ctorStates);
    if (state != 0) {
      new (state) ConstructorState(FUN_141a26d20(self), pc);
    }
    ExpDescription *top = FUN_141a26d20(self);
    if (top != 0) {
      new (top) ExpDescription(0xc, pc, 5, 0);
    }
  }
  FUN_141a28580(self, FUN_141a26d20(self));
}
}   // namespace f4m_141a24660
