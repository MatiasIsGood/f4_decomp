// src/f4staging/f4blk_141a20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141a2a040
namespace f4m_141a2a040 {
namespace hkbInternal {
namespace hks {

enum Opcode { OP_ADD = 0x28, OP_SUB = 0x2a, OP_MUL = 0x2c, OP_DIV = 0x2e, OP_MOD = 0x30, OP_POW = 0x32,
              OP_UNM = 0x35, OP_LEN = 0x37, OP_CONCAT = 0x3c };

class CodeGenerator {
public:
    enum ExpressionKind { EXP_RELOCATABLE = 12 };

    class ExpDescription {
    public:
        ExpressionKind m_kind;
        int pad04;
        int m_info;
        uint8_t pad0c[0x60 - 0x0c];
        int m_inferredType;
    };

protected:
    void emithArithmethics(Opcode op, ExpDescription& e1, ExpDescription& e2);
    int constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2);
    unsigned int transformExpressionToRK(ExpDescription& e);
    void freeExpressionTemporary(ExpDescription& e);
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
};

static const int TYPE_UNKNOWN = -1;
static const int TYPE_NUMBER = 3;
static const int TYPE_STRING = 4;
static const int TYPE_ANY = 13;

// src: PC_PDB_2019 0x141a2a040
void CodeGenerator::emithArithmethics(Opcode op, ExpDescription& e1, ExpDescription& e2)
{
    if (constantFold(op, e1, e2))
        return;

    unsigned int rkLeft;
    if ((op != OP_UNM) && (op != OP_LEN))
        rkLeft = transformExpressionToRK(e2);
    else
        rkLeft = 0;
    unsigned int rkRight = transformExpressionToRK(e1);
    if (rkRight > rkLeft) {
        freeExpressionTemporary(e1);
        freeExpressionTemporary(e2);
    } else {
        freeExpressionTemporary(e2);
        freeExpressionTemporary(e1);
    }
    e1.m_info = appendCodeABC(op, 0, rkRight, rkLeft);
    e1.m_kind = EXP_RELOCATABLE;

    switch (op) {
    case OP_ADD: case OP_SUB: case OP_MUL: case OP_DIV: case OP_MOD: case OP_POW: case OP_UNM:
        if (e1.m_inferredType != e2.m_inferredType || e1.m_inferredType != TYPE_NUMBER)
            e1.m_inferredType = TYPE_UNKNOWN;
        break;
    case OP_CONCAT:
        e1.m_inferredType = ((unsigned)(e1.m_inferredType - 3) <= 1 && (unsigned)(e2.m_inferredType - 3) <= 1) ? TYPE_STRING : TYPE_UNKNOWN;
        break;
    case OP_LEN:
        e1.m_inferredType = ((e1.m_inferredType - 4 & ~9) == 0 && e1.m_inferredType != TYPE_ANY) ? TYPE_NUMBER : TYPE_UNKNOWN;
        break;
    default:
        break;
    }
}

}
}
}   // namespace f4m_141a2a040

// @f4 0x141a2a370
namespace f4m_141a2a370 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc20];
    Object2* mc20; // +0xc20
};

struct Object2
{
    int m0; // +0x0
};

Object* FUN_141a26c70(void*, int);

void FUN_141a2a370(void* apArg1, int apArg2)
{
    ((FUN_141a26c70(apArg1, apArg2))->mc20)->m0 = apArg2;
}
}   // namespace f4m_141a2a370

// @f4 0x141a2a400
namespace f4m_141a2a400 {
namespace hkbInternal {
namespace hks {
class InternString;
}
struct HksObject {
  int t;
  hks::InternString *string;
};
namespace hks {
class StructProto;
struct StructSlot {
  char m_slotData[17];
  unsigned char m_slotPosIndex;
};
enum Opcode { SELF = 8, DATA = 76, SELFSLOT = 86, SELFSLOTCHAIN = 87 };
template <class T, int N, int G> class HksDynamicVector {
public:
  T &operator[](unsigned) const;
};
class CodeGenerator {
protected:
  class ExpDescription {
  public:
    int m_kind;
    union {
      __int64 storage[6];
      unsigned info;
    } m_data;
    char m_exitsAndChain[40];
    int m_inferredType;
    const StructProto *m_inferredProto;
  };
  class FunctionGenerationState {
  public:
    void *m_state, *m_method, *m_constantsHash;
    HksDynamicVector<HksObject, 32, 2> m_constants;
    char m_generationState[3115];
    unsigned m_firstFreeReg;
  };
  class StructResolutionChain {
  public:
    struct Entry {
      const StructProto *m_proto;
      const StructSlot *m_slot;
      int m_isAbortOnNil;
    };
    int m_isConsistentTypes, m_resultType;
    const StructProto *m_resultProto;
    struct Entries {
      Entry storage[15];
      Entry *m_data, *m_currentPosition;
      Entries() : m_data(storage), m_currentPosition(storage - 1) {}
      unsigned size() const { return unsigned(m_currentPosition - m_data) + 1; }
    } entries;
    StructResolutionChain()
        : m_isConsistentTypes(1), m_resultType(-1), m_resultProto(0) {}
    unsigned size() const { return entries.size(); }
  };
  enum StructChainResult { Resolved, Dynamic, Absent };
  unsigned fixExpressionToAnyRegister(ExpDescription &);
  void freeExpressionTemporary(ExpDescription &);
  FunctionGenerationState &getTopFun() const;
  unsigned growStack(unsigned);
  unsigned transformExpressionToRK(ExpDescription &);
  StructChainResult resolveStructRead(const StructProto *, InternString *,
                                      StructResolutionChain &, int);
  void signalSlotUnreadable(const StructProto *, InternString *);
  unsigned appendCodeABC(Opcode, int, int, int);
  unsigned appendCodeABx(Opcode, int, unsigned);
  void applySelf(ExpDescription &, ExpDescription &);
};
// src: PC_PDB_2019 0x141a2a400
void CodeGenerator::applySelf(ExpDescription &exp, ExpDescription &key) {
  fixExpressionToAnyRegister(exp);
  freeExpressionTemporary(exp);
  unsigned base = getTopFun().m_firstFreeReg;
  growStack(2);
  unsigned index = transformExpressionToRK(key);
  if (exp.m_inferredType == 12 && index >= 256 &&
      (getTopFun().m_constants[index & ~256u].t & 15) == 4) {
    HksObject name = getTopFun().m_constants[index & ~256u];
    StructResolutionChain chain;
    StructChainResult resolved =
        resolveStructRead(exp.m_inferredProto, name.string, chain, 1);
    if (resolved == Resolved) {
      if (chain.size() == 1)
        appendCodeABC(SELFSLOT, base, exp.m_data.info,
                      chain.entries.m_data[0].m_slot->m_slotPosIndex);
      else {
        appendCodeABC(SELFSLOTCHAIN, base, exp.m_data.info, chain.size() / 3);
        for (unsigned i = 0; i / 3 < chain.size() / 3; i += 3) {
          int last = chain.entries.m_data[i + 2].m_slot->m_slotPosIndex;
          int first = 0;
          if (chain.entries.m_data[i].m_slot)
            first = chain.entries.m_data[i].m_slot->m_slotPosIndex;
          appendCodeABx(DATA, first, last);
        }
        appendCodeABx(
            DATA, chain.entries.m_data[chain.size() - 1].m_slot->m_slotPosIndex,
            0);
      }
    } else if (resolved == Absent)
      signalSlotUnreadable(exp.m_inferredProto, name.string);
    else
      appendCodeABC(SELF, base, exp.m_data.info, index);
  } else
    appendCodeABC(SELF, base, exp.m_data.info, index);
  freeExpressionTemporary(key);
  exp.m_data.info = base;
  exp.m_kind = 13;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2a400

// @f4 0x141a2a6f0
namespace f4m_141a2a6f0 {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    union {
        int b;
        float n;
        void* p;
    } v;
};

namespace hks {

class StructProto;
class InternString;

template <class T, int N, int M>
struct HksDynamicVector {
    T* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
    T& operator[](unsigned int i) const throw();
};

template <class T, int N>
struct HksStaticVector {
    T m_data[N];
    unsigned int m_size;
};

class CodeGenerator {
public:
    enum StructChainResult { kResolved = 0 };

    class ExpDescription {
    public:
        int m_kind;
        struct Data {
            int m_a;
            unsigned int m_rk;
            const StructProto* m_proto;
            HksObject m_object;
            char m_rest[0x38 - 0x28];
        } m_data;
        int m_trueExitsJumpList;
        int m_falseExitsJumpList;
        char m_structLookupChain[32];
        int m_inferredType;
        int m_pad;
        const StructProto* m_inferredProto;
    };

    class StructResolutionChain {
    public:
        int m_count;
        int m_slot;
        const StructProto* m_proto;
        char m_buffer[0x168];
        char* m_first;
        char* m_last;
        StructResolutionChain() : m_count(1), m_slot(-1), m_proto(0)
        {
            m_first = m_buffer;
            m_last = m_first - 0x18;
        }
    };

    class FunctionGenerationState {
    public:
        char pad[0x18];
        HksDynamicVector<HksObject, 32, 2> m_constants;
    };

    struct Settings {
        int m_flag;
        char pad[36];
    };

protected:
    void indexExpression(ExpDescription& tableExp, ExpDescription& keyExp) throw();
    unsigned int transformExpressionToRK(ExpDescription& exp) throw();
    FunctionGenerationState& getTopFun() const throw();
    StructChainResult resolveStructRead(const StructProto* proto, InternString* key, StructResolutionChain& chain, int depth) throw();

    char pad0[0x28];
    Settings m_settings;
};

// src: PC_PDB_2019 0x141a2a6f0
void CodeGenerator::indexExpression(ExpDescription& tableExp, ExpDescription& keyExp) throw()
{
    unsigned int rk = transformExpressionToRK(keyExp);
    tableExp.m_kind = 10;
    tableExp.m_data.m_rk = rk;

    if (!m_settings.m_flag)
        return;

    if (tableExp.m_inferredType == 12 && keyExp.m_kind == 4) {
        HksObject o = getTopFun().m_constants[keyExp.m_data.m_a];
        tableExp.m_kind = 9;
        tableExp.m_data.m_object = o;
        tableExp.m_data.m_proto = tableExp.m_inferredProto;
        if ((o.t & 0xf) == 4) {
            StructResolutionChain chain;
            if (resolveStructRead(tableExp.m_inferredProto, (InternString*)o.v.p, chain, 0) == kResolved && chain.m_count != 0) {
                tableExp.m_inferredType = chain.m_slot;
                tableExp.m_inferredProto = chain.m_proto;
                return;
            }
        }
    } else if (tableExp.m_inferredType == 12 && ((unsigned int)(keyExp.m_kind - 2) & ~3u) == 0 && keyExp.m_kind != 4) {
        tableExp.m_kind = 9;
        HksObject o;
        if (keyExp.m_kind == 2) {
            o.v.b = 1;
            o.t = 1;
        } else if (keyExp.m_kind == 3) {
            o.t = 1;
            o.v.b = 0;
        } else {
            o.t = 3;
            o.v.n = *(float*)&keyExp.m_data.m_a;
        }
        tableExp.m_data.m_object = o;
        tableExp.m_data.m_proto = tableExp.m_inferredProto;
    }
    tableExp.m_inferredType = -1;
}

}
}
}   // namespace f4m_141a2a6f0

// @f4 0x141a2a880
namespace f4m_141a2a880 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0
    };

    namespace hks
    {
        class StructProto;

        enum Opcode
        {
            OP_MOVE = 7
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

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                iterator() {}
                iterator(HksDynamicVector* vector, Node* node, T* ptr, unsigned int index)
                    : m_vector(vector), m_node(node), m_ptr(ptr), m_index(index)
                {
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getEndIterator()
            {
                if (m_top)
                {
                    iterator it(this, m_current, m_end, m_size);
                    it.prev();
                    return it;
                }
                return iterator(this, 0, 0, 0);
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
                EXP_STRUCT_INDEXED = 9,
                EXP_INDEXED = 10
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
                char m_header[0xc44];
                unsigned int m_firstFreeReg;
                char m_padc48[0x1138 - 0xc48];
                HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            ExpDescription& getTopExp() const;
            unsigned int appendCodeABC(Opcode op, int a, int b, int c);
            unsigned int growStack(unsigned int count);
            void fixAssignmentConflicts();
        };

        // src: PC_PDB_2019 0x141a2a880
        void CodeGenerator::fixAssignmentConflicts()
        {
            const unsigned int extra = getTopFun().m_firstFreeReg;
            int conflict = 0;
            ExpDescription& v = getTopExp();
            HksDynamicVector<ExpDescription, 4, 2>::iterator i = getTopFun().m_assignLHS.getEndIterator();
            for (ExpDescription* lh = i.get(); lh; lh = i.prev())
            {
                if (lh->m_kind == EXP_INDEXED)
                {
                    if (lh->m_data.m_s.m_info == v.m_data.m_s.m_info)
                    {
                        lh->m_data.m_s.m_info = extra;
                        conflict = 1;
                    }
                    if (lh->m_data.m_s.m_aux == v.m_data.m_s.m_info)
                    {
                        lh->m_data.m_s.m_aux = extra;
                        conflict = 1;
                    }
                }
                else if (lh->m_kind == EXP_STRUCT_INDEXED)
                {
                    if (lh->m_data.m_s.m_info == v.m_data.m_s.m_info)
                    {
                        lh->m_data.m_s.m_info = extra;
                        conflict = 1;
                    }
                }
            }
            if (conflict)
            {
                appendCodeABC(OP_MOVE, extra, v.m_data.m_s.m_info, 0);
                growStack(1);
            }
        }
    }
}
}   // namespace f4m_141a2a880

// @f4 0x141a2a9f0
namespace f4m_141a2a9f0 {
namespace hkbInternal
{
    namespace hks
    {
        unsigned int SET_INSN_ARGB(unsigned int insn, unsigned int b);

        class CodeGenerator
        {
        public:
            enum ExpressionKind
            {
                VRELOCABLE = 12,
                VNONRELOC = 13,
                VCALL = 14,
                VVARARG = 15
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
                        const void* m_proto;
                        unsigned __int64 m_structIndex[2];
                        int m_intrinsicType;
                        unsigned int m_a;
                        unsigned int m_b;
                        unsigned int m_c;
                    } d;
                    float m_numericValue;
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                unsigned __int64 m_structLookupChain[4];
                int m_inferredType;
                const void* m_inferredProto;
            };

            class FunctionGenerationState
            {
            public:
                unsigned char unk00[0xc44];
                unsigned int m_firstFreeReg;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            // Q14: getTopFunInst is a read-only same-TU const helper; noalias lets the caller treat it as non-aliasing with exp.
            __declspec(noalias) unsigned int& getTopFunInst(unsigned int index) const;
            unsigned int growStack(unsigned int count);
            void fixReturnCount(ExpDescription& exp, unsigned int numResults);
        };

        // src: PC_PDB_2019 0x141a2a9f0
        void CodeGenerator::fixReturnCount(ExpDescription& exp, unsigned int numResults)
        {
            // Q14: __restrict on this together with noalias on getTopFunInst models the same-TU read-only modref of getTopFunInst.
            const CodeGenerator* __restrict self = this;
            if (exp.m_kind == VCALL)
            {
                // Q14: evaluate both instruction references before reading and patching ArgC.
                unsigned int& src = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                unsigned int& dst = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                dst = (src & ~0xff00u) | static_cast<unsigned int>((static_cast<unsigned __int64>(numResults + 1) << 8) & 0xff00u);
            }
            else if (exp.m_kind == VVARARG)
            {
                self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info)) =
                    SET_INSN_ARGB(self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info)), numResults + 1);
                // Q14: evaluate both instruction references before reading getTopFun() and patching ArgA.
                unsigned int& src = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                unsigned int& dst = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                dst = (src & ~0xffu) | (getTopFun().m_firstFreeReg & 0xffu);
                growStack(1);
            }
        }
    }
}
}   // namespace f4m_141a2a9f0

// @f4 0x141a2aae0
namespace f4m_141a2aae0 {
namespace hkbInternal {
namespace hks {
class StructProto;
template<class T, int Capacity, int Growth> class HksDynamicVector {
public:
    struct Node {
        T m_bufferStorage[Capacity];
        T *m_buffer;
        Node *m_nextNode, *m_prevNode;
    };
    void *m_state;
    Node m_stackNode;
    Node *m_firstNode, *m_currentNode;
    T *m_bufferCurrentPlace, *m_bufferNextPlace;
    unsigned m_size, m_storageSize;
    void decrement();
};
template<class T, int Capacity, int Growth>
class HksDynamicDestructVector : public HksDynamicVector<T, Capacity, Growth> {};

class CodeGenerator {
protected:
    class ExpDescription {
    public:
        enum Kind { VoidExpression = 0, VarArg = 15 };
        Kind m_kind;
    };
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            int m_type;
            const StructProto *m_proto;
            int m_isStaticType;
        };
        class ExpListEntry {
        public:
            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;
            int m_hasTypeConstraints;
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;
        };
        char m_beforeFirstFreeReg[3140];
        unsigned m_firstFreeReg;
        char m_beforeExpListStack[6080 - 3144];
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
    };
    ExpDescription &getTopExp() const;
    FunctionGenerationState &getTopFun() const;
    int hasMultipleReturn(const ExpDescription &) const;
    void emitTypeCheck(const FunctionGenerationState::TypeInfo &, unsigned);
    void fixReturnCount(ExpDescription &, unsigned);
    unsigned growStack(unsigned);
    void fixExpressionToNextRegister(ExpDescription &);
    void emitExpressionListEntryTyping(const ExpDescription &);
    void appendCodeNIL(unsigned, unsigned);
    int fixExpressionForAssignment(unsigned numAssignments, unsigned numExpressions);
};

// src: PC_PDB_2019 0x141a2aae0
int CodeGenerator::fixExpressionForAssignment(unsigned numAssignments, unsigned numExpressions) {
    ExpDescription &exp = getTopExp();
    int extra = int(numAssignments - numExpressions);
    if (hasMultipleReturn(exp)) {
        if (++extra < 0)
            extra = 0;
        FunctionGenerationState::ExpListEntry &entry = *getTopFun().m_expListStack.m_bufferCurrentPlace;
        if (entry.m_hasTypeConstraints) {
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2> &constraints = entry.m_typeConstraints;
            unsigned adjustment = 1;
            if (exp.m_kind == ExpDescription::VarArg)
                adjustment = 0;
            emitTypeCheck(*constraints.m_bufferCurrentPlace, getTopFun().m_firstFreeReg - adjustment);
            constraints.decrement();
            unsigned reg = getTopFun().m_firstFreeReg - adjustment + 1;
            fixReturnCount(exp, extra);
            if (extra > 1) {
                for (unsigned i = 0; i < unsigned(extra - 1); ++i) {
                    emitTypeCheck(*constraints.m_bufferCurrentPlace, reg++);
                    constraints.decrement();
                }
                growStack(extra - 1);
            }
        } else {
            fixReturnCount(exp, extra);
            if (extra > 1)
                growStack(extra - 1);
        }
    } else {
        if (exp.m_kind != ExpDescription::VoidExpression) {
            fixExpressionToNextRegister(exp);
            emitExpressionListEntryTyping(exp);
        }
        if (extra > 0) {
            unsigned first = getTopFun().m_firstFreeReg;
            growStack(extra);
            appendCodeNIL(first, extra);
            return 1;
        }
    }
    return 0;
}
}
}
}   // namespace f4m_141a2aae0

// @f4 0x141a2ac70
namespace f4m_141a2ac70 {
extern char DAT_142df8270[];

namespace hkbInternal
{

struct lua_State;

// src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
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

struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class InternString;

} // namespace hks

// src: PDB 1.10.155 (members at their offsets, the size)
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

// src: PDB 1.10.155 (members at their offsets, the size)
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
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
    HKS_OPCODE_SETTABLE_S = 0x10,
    HKS_OPCODE_SETTABLE_S_BK = 0x11,
    HKS_OPCODE_SETTABLE_N = 0x12,
    HKS_OPCODE_SETTABLE_N_BK = 0x13,
    HKS_OPCODE_SETTABLE = 0x14,
    HKS_OPCODE_SETTABLE_BK = 0x15,
    HKS_OPCODE_TAILCALL_I = 0x16,
    HKS_OPCODE_TAILCALL_C = 0x17,
    HKS_OPCODE_TAILCALL_M = 0x18,
    HKS_OPCODE_LOADK = 0x19,
    HKS_OPCODE_LOADNIL = 0x1a,
    HKS_OPCODE_SETGLOBAL = 0x1b,
    HKS_OPCODE_JMP = 0x1c,
    HKS_OPCODE_CALL_M = 0x1d,
    HKS_OPCODE_CALL = 0x1e,
    HKS_OPCODE_INTRINSIC_INDEX = 0x1f,
    HKS_OPCODE_INTRINSIC_NEWINDEX = 0x20,
    HKS_OPCODE_INTRINSIC_SELF = 0x21,
    HKS_OPCODE_INTRINSIC_INDEX_LITERAL = 0x22,
    HKS_OPCODE_INTRINSIC_NEWINDEX_LITERAL = 0x23,
    HKS_OPCODE_INTRINSIC_SELF_LITERAL = 0x24,
    HKS_OPCODE_TAILCALL = 0x25,
    HKS_OPCODE_GETUPVAL = 0x26,
    HKS_OPCODE_SETUPVAL = 0x27,
    HKS_OPCODE_ADD = 0x28,
    HKS_OPCODE_ADD_BK = 0x29,
    HKS_OPCODE_SUB = 0x2a,
    HKS_OPCODE_SUB_BK = 0x2b,
    HKS_OPCODE_MUL = 0x2c,
    HKS_OPCODE_MUL_BK = 0x2d,
    HKS_OPCODE_DIV = 0x2e,
    HKS_OPCODE_DIV_BK = 0x2f,
    HKS_OPCODE_MOD = 0x30,
    HKS_OPCODE_MOD_BK = 0x31,
    HKS_OPCODE_POW = 0x32,
    HKS_OPCODE_POW_BK = 0x33,
    HKS_OPCODE_NEWTABLE = 0x34,
    HKS_OPCODE_UNM = 0x35,
    HKS_OPCODE_NOT = 0x36,
    HKS_OPCODE_LEN = 0x37,
    HKS_OPCODE_LT = 0x38,
    HKS_OPCODE_LT_BK = 0x39,
    HKS_OPCODE_LE = 0x3a,
    HKS_OPCODE_LE_BK = 0x3b,
    HKS_OPCODE_CONCAT = 0x3c,
    HKS_OPCODE_TESTSET = 0x3d,
    HKS_OPCODE_FORPREP = 0x3e,
    HKS_OPCODE_FORLOOP = 0x3f,
    HKS_OPCODE_SETLIST = 0x40,
    HKS_OPCODE_CLOSE = 0x41,
    HKS_OPCODE_CLOSURE = 0x42,
    HKS_OPCODE_VARARG = 0x43,
    HKS_OPCODE_TAILCALL_I_R1 = 0x44,
    HKS_OPCODE_CALL_I_R1 = 0x45,
    HKS_OPCODE_SETUPVAL_R1 = 0x46,
    HKS_OPCODE_TEST_R1 = 0x47,
    HKS_OPCODE_NOT_R1 = 0x48,
    HKS_OPCODE_GETFIELD_R1 = 0x49,
    HKS_OPCODE_SETFIELD_R1 = 0x4a,
    HKS_OPCODE_NEWSTRUCT = 0x4b,
    HKS_OPCODE_DATA = 0x4c,
    HKS_OPCODE_SETSLOTN = 0x4d,
    HKS_OPCODE_SETSLOTI = 0x4e,
    HKS_OPCODE_SETSLOT = 0x4f,
    HKS_OPCODE_SETSLOTS = 0x50,
    HKS_OPCODE_SETSLOTMT = 0x51,
    HKS_OPCODE_CHECKTYPE = 0x52,
    HKS_OPCODE_CHECKTYPES = 0x53,
    HKS_OPCODE_GETSLOT = 0x54,
    HKS_OPCODE_GETSLOTMT = 0x55,
    HKS_OPCODE_SELFSLOT = 0x56,
    HKS_OPCODE_SELFSLOTMT = 0x57,
    HKS_OPCODE_GETFIELD_MM = 0x58,
    HKS_OPCODE_CHECKTYPE_D = 0x59,
    HKS_OPCODE_GETSLOT_D = 0x5a,
    HKS_OPCODE_GETGLOBAL_MEM = 0x5b,
    HKS_OPCODE_MAX = 0x5c
};

class InternString;

// src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
enum StructSlotType
{
    HKS_SLOT_NORMAL = 0,
    HKS_SLOT_META = 1,
    HKS_SLOT_BACKING = 2,
    HKS_SLOT_PADDING = 3
};

// src: PDB 1.10.155 (members at their offsets, the size)
class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    uint8_t unknown00b;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    uint8_t unknown012[6];
};

// src: PDB 1.10.155 (members at their offsets, the size)
class StructProto
{
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    uint8_t unknown016[2];
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PDB 1.10.155 (members at their offsets and the methods used, the size)
template <class TMapValue, int Capacity>
class HksStaticVector
{
public:
    HksStaticVector()
    {
        m_data = reinterpret_cast<TMapValue*>(m_dataStorage);
        m_currentPosition = m_data - 1;
    }

    unsigned int getSize() const { return (unsigned int)(m_currentPosition - m_data) + 1; }
    const TMapValue& operator[](unsigned int index) const { return m_data[index]; }

    unsigned __int64 m_dataStorage[(sizeof(TMapValue) * Capacity + 7) / 8];
    TMapValue* m_data;
    TMapValue* m_currentPosition;
};

// src: PDB 1.10.155 (the method used, the template arguments)
template <class TMapValue, int Capacity, int GrowthFactor>
class HksDynamicVector
{
public:
    TMapValue& operator[](unsigned int) const;
};

// src: PDB 1.10.155 (the class, its nested types and the methods used)
class CodeGenerator
{
public:
    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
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

    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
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

    // src: PDB 1.10.155 (members at their offsets, the size)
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
                const StructProto* m_proto;
                HksObject m_structIndex;
                IntrinsicType m_intrinsicType;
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

    // src: PDB 1.10.155 (members at their offsets, the size)
    class FunctionGenerationState
    {
    public:
        // src: PDB 1.10.155 (members at their offsets, the size)
        class TypeInfo
        {
        public:
            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isStaticType;
        };

        uint8_t unknown000[0xf70];
        HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
    };

    // src: PDB 1.10.155 (members at their offsets, the size)
    class StructResolutionChain
    {
    public:
        // src: PDB 1.10.155 (members at their offsets, the size)
        struct Entry
        {
            const StructProto* m_proto;
            const StructSlot* m_slot;
            int m_isAbortOnNil;
        };

        StructResolutionChain() : m_isConsistentTypes(1), m_resultType(TNONE), m_resultProto(0) {}

        int m_isConsistentTypes;
        HksObjectType m_resultType;
        const StructProto* m_resultProto;
        HksStaticVector<Entry, 15> m_chain;
    };

    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
    enum StructChainResult
    {
        SLOT_FOUND = 0,
        SLOT_RUNTIME = 1,
        SLOT_UNREACHABLE = 2
    };

    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
    enum StructAssignmentType
    {
        STRUCT_ASSIGN_NIL = 0,
        STRUCT_ASSIGN_NOTP = 1,
        STRUCT_ASSIGN_GEN = 2,
        STRUCT_ASSIGN_RUNTIME = 3,
        STRUCT_ASSIGN_BACKING = 4
    };

protected:
    void storeVariable(ExpDescription& var, ExpDescription& exp);

    FunctionGenerationState& getTopFun() const;
    unsigned int appendCodeABC(Opcode, int, int, int);
    unsigned int appendCodeABx(Opcode, int, unsigned int);
    StructAssignmentType checkSlotAssign(InternString*, const ExpDescription&, StructResolutionChain&);
    int checkTypedAssign(HksObjectType, const StructProto*, const ExpDescription&);
    void emitTypeCheck(const FunctionGenerationState::TypeInfo&, unsigned int);
    StructChainResult resolveStructWrite(const StructProto*, InternString*, StructResolutionChain&);
    unsigned int transformExpressionToRK(ExpDescription&);
    void transformJumpyToRegister(ExpDescription&, unsigned int);
    unsigned int fixExpressionToAnyRegister(ExpDescription&);
    void freeExpressionTemporary(ExpDescription&);
    void signalError(const char*, InternString*, InternString*);
};

// src: PC_PDB_2019 0x141a2ac70
void CodeGenerator::storeVariable(ExpDescription& var, ExpDescription& exp)
{
    switch (var.m_kind)
    {
    case VINDEXED:
        appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, transformExpressionToRK(exp));
        break;
    case VSLOT:
    {
        unsigned int value = transformExpressionToRK(exp); // the transformed register, used by every store branch below (the PDB lists no such local)
        HksObject key = var.m_data.d.m_structIndex;
        if ((key.t & 0xf) == TSTRING)
        {
            StructResolutionChain chain;
            StructChainResult result = resolveStructWrite(var.m_data.d.m_proto, key.v.str, chain);
            if (result == SLOT_FOUND)
            {
                StructAssignmentType type = checkSlotAssign(key.v.str, exp, chain);
                if (type == STRUCT_ASSIGN_NIL && chain.m_chain.getSize() == 1)
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTN, var.m_data.d.m_info, 0, chain.m_chain[0].m_slot->m_slotPosIndex);
                }
                else if (type == STRUCT_ASSIGN_NOTP && chain.m_chain.getSize() == 1)
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTI, var.m_data.d.m_info, chain.m_chain[0].m_slot->m_slotPosIndex, value);
                }
                else if (type == STRUCT_ASSIGN_GEN && chain.m_chain.getSize() == 1)
                {
                    if (chain.m_resultType == TSTRUCT)
                    {
                        appendCodeABC(HKS_OPCODE_SETSLOTS, var.m_data.d.m_info, chain.m_chain[0].m_slot->m_slotPosIndex, value);
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->m_protoIndex);
                    }
                    else
                    {
                        appendCodeABC(HKS_OPCODE_SETSLOT, var.m_data.d.m_info, chain.m_chain[0].m_slot->m_slotPosIndex, value);
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultType);
                    }
                }
                else if (type == STRUCT_ASSIGN_RUNTIME)
                {
                    appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, value);
                }
                else
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTMT, var.m_data.d.m_info, (chain.m_chain.getSize() / 3) | ((chain.m_resultType == TNONE ? 0 : chain.m_resultType) << 4), value);
                    if (chain.m_resultType == TSTRUCT)
                    {
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->m_protoIndex);
                    }
                    for (unsigned int i = 0; i / 3 < chain.m_chain.getSize() / 3; i += 3)
                    {
                        int a = 0;
                        unsigned int bx = chain.m_chain[i + 2].m_slot->m_slotPosIndex;
                        const StructSlot* slot = chain.m_chain[i].m_slot;
                        if (slot)
                        {
                            a = slot->m_slotPosIndex;
                        }
                        appendCodeABx(HKS_OPCODE_DATA, a, bx);
                    }
                    appendCodeABx(HKS_OPCODE_DATA, chain.m_chain[chain.m_chain.getSize() - 1].m_slot->m_slotPosIndex, 0);
                }
            }
            else if (result == SLOT_RUNTIME)
            {
                appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, value);
            }
            else
            {
                signalError(DAT_142df8270, key.v.str, var.m_data.d.m_proto->m_name);
            }
        }
        else
        {
            appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, value);
        }
        break;
    }
    case VGLOBAL:
        appendCodeABx(HKS_OPCODE_SETGLOBAL, fixExpressionToAnyRegister(exp), var.m_data.d.m_info);
        break;
    case VUPVAL:
    {
        unsigned int reg = fixExpressionToAnyRegister(exp);
        if (var.m_inferredType != TNONE && checkTypedAssign(var.m_inferredType, var.m_inferredProto, exp))
        {
            FunctionGenerationState::TypeInfo typeInfo;
            typeInfo.m_type = var.m_inferredType;
            typeInfo.m_proto = var.m_inferredProto;
            typeInfo.m_isStaticType = 1;
            emitTypeCheck(typeInfo, reg);
        }
        appendCodeABC(HKS_OPCODE_SETUPVAL, reg, var.m_data.d.m_info, 0);
        break;
    }
    case VLOCAL:
    {
        freeExpressionTemporary(exp);
        transformJumpyToRegister(exp, var.m_data.d.m_info);
        const FunctionGenerationState::TypeInfo* __restrict localType = &getTopFun().m_localVarsTyping[var.m_data.d.m_info]; // Q14: address of the local's type record, kept for the bytes; __restrict makes the three-word copy read all three words before storing (1306 B either way, but without it the copy interleaves its loads and stores and differs in 18 bytes; the PDB lists no such local)
        FunctionGenerationState::TypeInfo t = *localType;
        if (t.m_isStaticType && checkTypedAssign(t.m_type, t.m_proto, exp))
        {
            emitTypeCheck(t, var.m_data.d.m_info);
        }
        return;
    }
    }
    freeExpressionTemporary(exp);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2ac70
