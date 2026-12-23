// src/f4staging/f4blk_141a20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a280e0
namespace f4m_141a280e0 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

Object* FUN_141a26c70(void*);
void FUN_141a281b0(void*, void*);

void FUN_141a280e0(void* apArg1)
{
    StackObj20 tmp;
    void* value = FUN_141a26c70(apArg1)->m10;
    tmp.m0 = 5;
    tmp.m8 = value;
    FUN_141a281b0(apArg1, &tmp);
}
}   // namespace f4m_141a280e0

// @f4 0x141a28120
namespace f4m_141a28120 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

void FUN_141a281b0(void*, void*);

void FUN_141a28120(void* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 1;
    FUN_141a281b0(apArg1, &tmp);
}
}   // namespace f4m_141a28120

// @f4 0x141a28150
namespace f4m_141a28150 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[0x4];
        float value;
    };

    namespace hks
    {
        class CodeGenerator
        {
        public:
            unsigned int FUN_141a28150(float value);
        protected:
            unsigned int resolveConstant(const HksObject* object);
        };
    }
}

unsigned int hkbInternal::hks::CodeGenerator::FUN_141a28150(float value)
{
    HksObject object;
    object.type = 3;
    object.value = value;
    return resolveConstant(&object);
}
}   // namespace f4m_141a28150

// @f4 0x141a28180
namespace f4m_141a28180 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_141a281b0(void*, void*);

void FUN_141a28180(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 4;
    FUN_141a281b0(apArg1, &tmp);
}
}   // namespace f4m_141a28180

// @f4 0x141a281b0
namespace f4m_141a281b0 {
namespace hkbInternal
{
struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    uint64_t v;
};

namespace hks
{
class HashTable
{
public:
    HksObject getValue(const HksObject* key) const;
    void tableInsert(lua_State* state, const HksObject* key, const HksObject* value);
};

template <typename T, int N, int M>
struct HksDynamicVectorNode
{
    T buffer[N];
    T* begin;
    HksDynamicVectorNode<T, N, M>* next;
    HksDynamicVectorNode<T, N, M>* prev;
};

template <typename T, int N, int M>
class HksDynamicVector
{
public:
    lua_State* m_state;
    HksDynamicVectorNode<T, N, M> m_stackNode;
    HksDynamicVectorNode<T, N, M>* m_firstNode;
    HksDynamicVectorNode<T, N, M>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    T& increment();

    unsigned int push_back(const T& val)
    {
        *m_bufferNextPlace = val;
        increment();
        return m_size - 1;
    }
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        lua_State* m_state;
        void* m_method;
        HashTable* m_constantsHash;
        HksDynamicVector<HksObject, 32, 2> m_constants;
    };

    uint64_t unk00;
    uint64_t unk08;
    lua_State* m_state;

protected:
    FunctionGenerationState& getTopFun() const;
    unsigned int resolveConstant(const HksObject* key);
};

// src: PC_PDB_2019 0x141a281b0
unsigned int CodeGenerator::resolveConstant(const HksObject* key)
{
    HksObject res = getTopFun().m_constantsHash->getValue(key);
    if ((res.t & 0xf) == 3)
    {
        return static_cast<unsigned int>(res.v);
    }

    unsigned int index;
    if ((key->t & 0xf) == 5)
    {
        res.t = 0;
        index = getTopFun().m_constants.push_back(res);
    }
    else
    {
        index = getTopFun().m_constants.push_back(*key);
    }

    HksObject indexObj;
    indexObj.t = 3;
    indexObj.v = index;
    getTopFun().m_constantsHash->tableInsert(m_state, key, &indexObj);
    return index;
}
}
}
}   // namespace f4m_141a281b0

// @f4 0x141a282a0
namespace f4m_141a282a0 {
// src: PC_PDB_2019 0x141a282a0
// A constant slot already recorded in the memo table maps straight to the
// evaluation stack index it was given. A new constant reserves two nil slots
// and records the first of them.

namespace hkbInternal
{

struct lua_State;

enum HksType
{
    HKS_TNIL = 0,
    HKS_TINT = 2,
    HKS_TMASK = 0xf
};

union HksValue
{
    void* p;
    bool b;
    double n;
    long long i;
    unsigned int u;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

class HashTable
{
public:
    HksObject getValue(HksObject const* key) const;
    void tableInsert(lua_State* s, HksObject const* key, HksObject const* value);
};

// A vector that keeps its first elements in a node inside the object and grows
// through a chain of heap nodes.
template <typename T, int STACK_SIZE, int GROWTH>
class HksDynamicVector
{
public:
    // One link of the growth chain: the elements and the links that follow them.
    struct Node
    {
        T m_buffer[STACK_SIZE];  // 0x000
        T* m_bufferBegin;        // 0x200 elements start here
        Node* m_next;            // 0x208
        Node* m_prev;            // 0x210
    };

    T& increment();

    // Adds an element and answers the index it was given.
    unsigned int push(T const& value)
    {
        *m_bufferNextPlace = value;
        increment();
        return m_size - 1;
    }

    void* m_state;               // 0x000
    Node m_stackNode;            // 0x008
    Node* m_firstNode;           // 0x220
    Node* m_currentNode;         // 0x228
    T* m_bufferCurrentPlace;     // 0x230
    T* m_bufferNextPlace;        // 0x238
    unsigned int m_size;         // 0x240
    unsigned int m_storageSize;  // 0x244
};

class CodeGenerator
{
public:
    // The state of the function being generated.
    class FunctionGenerationState
    {
    public:
        void* m_unk00;                                  // 0x000
        void* m_unk08;                                  // 0x008
        HashTable* m_memoTable;                         // 0x010
        HksDynamicVector<HksObject, 32, 2> m_stack;     // 0x018
    };

protected:
    FunctionGenerationState& getTopFun() const;
    unsigned int resolveMemoSlot(unsigned int constantSlot);

private:
    void* m_unk00;       // 0x00
    void* m_unk08;       // 0x08
    lua_State* m_state;  // 0x10
};

unsigned int CodeGenerator::resolveMemoSlot(unsigned int constantSlot)
{
    FunctionGenerationState& topFun = getTopFun();

    HksObject lookupKey;
    lookupKey.v.i = constantSlot;
    lookupKey.t = HKS_TINT;

    {
        HksObject res = topFun.m_memoTable->getValue(&lookupKey);
        if ((res.t & HKS_TMASK) == HKS_TINT)
            return res.v.u;
    }

    HksObject nilValue;
    nilValue.t = HKS_TNIL;

    unsigned int slot = getTopFun().m_stack.push(nilValue);
    getTopFun().m_stack.push(nilValue);

    HksObject value;
    value.v.i = slot;
    HashTable* memoTable = topFun.m_memoTable;
    value.t = HKS_TINT;
    memoTable->tableInsert(m_state, &lookupKey, &value);
    return slot;
}

}

}
}   // namespace f4m_141a282a0

// @f4 0x141a283b0
namespace f4m_141a283b0 {
namespace hkbInternal {
namespace hks {
class InternString;
class StructProto;

template <class T, unsigned N> struct HksDynamicVector {
  struct Node {
    T storage[N];
    T *m_buffer;
    Node *m_nextNode, *m_prevNode;
  };
  void *m_state;
  Node m_stackNode;
  Node *m_firstNode, *m_currentNode;
  T *m_bufferCurrentPlace, *m_bufferNextPlace;
  unsigned m_size, m_storageSize;

  struct iterator {
    const HksDynamicVector *m_container;
    Node *m_iterNode;
    T *m_iterPos;
    unsigned m_index;

    iterator(const HksDynamicVector *owner, Node *node, T *pos, unsigned index)
        : m_container(owner), m_iterNode(node), m_iterPos(pos), m_index(index) {
    }
    iterator &operator--() {
      if (m_iterPos) {
        if (m_iterPos == m_iterNode->m_buffer) {
          if (m_iterNode->m_prevNode) {
            m_iterNode = m_iterNode->m_prevNode;
            m_iterPos = m_iterNode->m_buffer + (N - 1);
          } else {
            m_iterPos = 0;
            m_iterNode = 0;
            return *this;
          }
        } else {
          --m_iterPos;
        }
        --m_index;
      }
      return *this;
    }
    iterator &operator++() {
      if (m_iterPos) {
        if (m_iterPos == m_iterNode->m_buffer + (N - 1)) {
          if (m_iterNode->m_nextNode) {
            m_iterNode = m_iterNode->m_nextNode;
            m_iterPos = m_iterNode->m_buffer;
            ++m_index;
          } else {
            m_iterPos = 0;
            m_iterNode = 0;
          }
        } else {
          ++m_iterPos;
          ++m_index;
        }
        if (m_iterPos == m_container->m_bufferNextPlace) {
          m_iterNode = 0;
          m_iterPos = 0;
        }
      }
      return *this;
    }
  };
  iterator last() const {
    if (m_bufferCurrentPlace) {
      iterator it(this, m_currentNode, m_bufferNextPlace, m_size);
      --it;
      return it;
    }
    return iterator(this, 0, 0, 0);
  }
};

class CodeGenerator {
public:
  enum ExpressionKind { Unresolved, Upvalue = 7, Global = 8 };
  class ExpDescription {
  public:
    ExpressionKind m_kind;
    struct Payload {
      unsigned info;
      unsigned aux;
      const StructProto *tableProto;
      struct {
        int type;
        InternString *name;
      } key;
      int m_hasJump;
      char m_expressionState[12];
    } m_data;
    int m_trueExitsJumpList, m_falseExitsJumpList;
    struct LookupChain {
      unsigned char storage[16];
      unsigned char *data, *position;
      void clear() {
        data = storage;
        position = data - 1;
      }
    } m_structLookupChain;
    int m_inferredType;
    const StructProto *m_inferredProto;

    void initGlobal(unsigned constant) {
      m_kind = Global;
      m_trueExitsJumpList = m_falseExitsJumpList = -1;
      m_structLookupChain.clear();
      m_inferredProto = 0;
      m_inferredType = -1;
      m_data.info = constant;
    }
  };
  class FunctionGenerationState {
  public:
    char m_generationData[0x1e10];
    ExpressionKind resolveVariable(InternString *name, ExpDescription &exp,
                                   int isLocal);
    unsigned resolveUpvalue(InternString *name, ExpDescription &exp);
  };
  char m_parserState[0x560];
  HksDynamicVector<FunctionGenerationState, 4> m_fungenStack;

protected:
  unsigned resolveConstant(InternString *name);
  void resolveVariable(InternString *name, ExpDescription &exp);
};

// src: PC_PDB_2019 0x141a283b0
void CodeGenerator::resolveVariable(InternString *name, ExpDescription &exp) {
  exp.m_data.m_hasJump = 0;
  HksDynamicVector<FunctionGenerationState, 4>::iterator i =
      m_fungenStack.last();
  ExpressionKind kind = i.m_iterPos->resolveVariable(name, exp, 1);
  while (kind == Unresolved) {
    --i;
    if (!i.m_iterPos) {
      exp.initGlobal(resolveConstant(name));
      return;
    }
    kind = i.m_iterPos->resolveVariable(name, exp, 0);
  }
  if (m_fungenStack.m_bufferCurrentPlace != i.m_iterPos) {
    while ((++i).m_iterPos) {
      unsigned index = i.m_iterPos->resolveUpvalue(name, exp);
      exp.m_kind = Upvalue;
      exp.m_data.info = index;
    }
  }
}
}
}
}   // namespace f4m_141a283b0

// @f4 0x141a28580
namespace f4m_141a28580 {
unsigned int FUN_141a28ce0(void*, int);
void FUN_141a29270(void*, void*);
void FUN_141a29840(void*, void*);
void FUN_141a28d20(void*, void*, unsigned int);

void FUN_141a28580(void* apArg1, void* apArg2)
{
    FUN_141a29270(apArg1, apArg2);
    FUN_141a29840(apArg1, apArg2);
    unsigned int result = FUN_141a28ce0(apArg1, 1);
    unsigned int index = result - 1;
    FUN_141a28d20(apArg1, apArg2, index);
}
}   // namespace f4m_141a28580

// @f4 0x141a285d0
namespace f4m_141a285d0 {
namespace hkbInternal
{
namespace hks
{

enum Opcode { OP_SETLIST = 0x40, OP_EXTRAARG = 0x4c };

class CodeGenerator
{
public:
    virtual void Slot00();

protected:
    class FunctionGenerationState
    {
    public:
        char pad00[0xc44];
        int m_freeRegister;             // 0xc44
    };

    FunctionGenerationState& getTopFun() const;
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
    unsigned int appendCodeABx(Opcode op, int a, unsigned int bx);
    void signalError(const char* msg);

    void flushList(unsigned int baseRegister, unsigned int numElements, int elemsToStore);
};

extern const char DAT_142df82f0[];

// src: PC_PDB_2019 0x141a285d0
void CodeGenerator::flushList(unsigned int baseRegister, unsigned int numElements, int elemsToStore)
{
    unsigned int block = (numElements - 1) / 50 + 1;
    int count = elemsToStore;
    if (count == -1)
        count = 0;
    if (block <= 0x1ff)
    {
        appendCodeABC(OP_SETLIST, baseRegister, count, block);
    }
    else
    {
        if (block >= 0x1ffff)
            signalError(DAT_142df82f0);
        appendCodeABC(OP_SETLIST, baseRegister, count, 0);
        appendCodeABx(OP_EXTRAARG, 0, block);
    }
    getTopFun().m_freeRegister = baseRegister + 1;
}

}
}
}   // namespace f4m_141a285d0

// @f4 0x141a286a0
namespace f4m_141a286a0 {
// src: PC_PDB_2019 0x141a286a0

namespace hkbInternal
{
namespace hks
{
class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        int m_type;
    };

protected:
    // True for the two expression types that can carry more than one return value.
    int hasMultipleReturn(const ExpDescription& desc) const;
};
}
}

int hkbInternal::hks::CodeGenerator::hasMultipleReturn(const ExpDescription& desc) const
{
    return desc.m_type == 14 || desc.m_type == 15;
}
}   // namespace f4m_141a286a0

// @f4 0x141a286c0
namespace f4m_141a286c0 {
struct Flags_141a25aa0;
struct Target_141a297f0;

struct Instruction_141a286c0 {
    uint32_t opcode;
    uint32_t unk04;
    uint32_t arg;
};

struct Value_141a286c0 {
    uint32_t value;
};

struct Global_141a286c0 {
    uint8_t unk00[0xc44];
    uint32_t unkC44;
};
Flags_141a25aa0* FUN_141a26ca0(void*, uint32_t);
uint32_t FUN_141a4c350(uint32_t current, uint32_t index);
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a28ce0(void*, uint32_t);

void FUN_141a286c0(void* context, Instruction_141a286c0* instruction, uint32_t index)
{
    uint32_t opcode = instruction->opcode;
    if (opcode == 0xe) {
        Value_141a286c0* value = reinterpret_cast<Value_141a286c0*>(FUN_141a26ca0(context, instruction->arg));
        value->value = (value->value & 0xffff00ff) | ((uint32_t)((uint64_t)(index + 1) << 8) & 0xff00);
        return;
    }
    if (opcode == 0xf) {
        Value_141a286c0* value = reinterpret_cast<Value_141a286c0*>(FUN_141a26ca0(context, instruction->arg));
        uint32_t result = FUN_141a4c350(value->value, index + 1);
        value->value = result;
        Global_141a286c0* global = reinterpret_cast<Global_141a286c0*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(context)));
        value->value = ((global->unkC44 ^ result) & 0xff) ^ result;
        FUN_141a28ce0(context, 1);
    }
}
}   // namespace f4m_141a286c0

// @f4 0x141a28760
namespace f4m_141a28760 {
void FUN_141a28780(void* self, uint32_t index, void* value);

void FUN_141a28760(void* self, uint32_t index, uint32_t count, void* value)
{
    if (index > count)
        FUN_141a28780(self, count, value);
}
}   // namespace f4m_141a28760

// @f4 0x141a28780
namespace f4m_141a28780 {
namespace hkbInternal {
namespace hks {

class CodeGenerator_a28780;

struct FunctionGenerationState141a28780 {
    uint8_t pad00[0xf5c];
    int line;
};

struct CompilerParseAcceptor141a28780 {
    uint8_t pad00[8];
};

struct BinOperatorEnum141a28780 {
    uint8_t pad00[1];
};

struct UnOperatorEnum141a28780 {
    uint8_t pad00[1];
};

class CodeGenerator_a28780 {
public:
    void signalLimitExceeded(unsigned int limit, char const* what);

private:
    CompilerParseAcceptor141a28780 base0;
    BinOperatorEnum141a28780 base8;
    UnOperatorEnum141a28780 base9;
    uint8_t pad0a[6];
    void* m_state;
    void* m_next;
    void* m_stateInterface;
    uint8_t pad38[0xf8];
    uint8_t pad130[0xc48];
    uint8_t pad778[0x7d98];
};

}
}

extern "C" int FUN_141a05f50(char* buffer, size_t size, const char* format, ...);

namespace hkbInternal {
namespace hks {
FunctionGenerationState141a28780* FUN_141a26c70(const CodeGenerator_a28780* obj);
void FUN_141a2ba30(CodeGenerator_a28780* obj, const char* message);
}
}

// src: PC_PDB_2019 0x141a28780
void hkbInternal::hks::CodeGenerator_a28780::signalLimitExceeded(unsigned int limit, char const* what)
{
    char msg[0x100];

    if (FUN_141a26c70(this)->line == 0)
        FUN_141a05f50(msg, 0x100, "Main function has more than %i %s", limit, what);
    else
        FUN_141a05f50(msg, 0x100, "Function at line %i has more than %i %s", FUN_141a26c70(this)->line, limit, what);

    FUN_141a2ba30(this, msg);
}
}   // namespace f4m_141a28780

// @f4 0x141a28820
namespace f4m_141a28820 {
// src: PC_PDB_2019 0x141a28820
struct InternString;
struct StaticVec16 {
  unsigned char data[16]; unsigned char* m_cur; unsigned char* m_last;
  void init() { m_cur = data; m_last = data - 1; }
};
struct ExpDescription {
  int m_kind; int pad4; unsigned int m_data; char pad0c[0x2c];
  int m_trueExitsJumpList; int m_falseExitsJumpList;
  StaticVec16 m_chain;
  int m_inferredType; int pad64; const void* m_inferredProto;
};
struct CodeGenerator { char pad[1]; };
unsigned int FUN_141a28180(CodeGenerator* cg, InternString* name);
void FUN_141a28820(CodeGenerator* self, ExpDescription* exp, InternString* name)
{
  if (!exp) return;
  unsigned int idx = FUN_141a28180(self, name);
  exp->m_kind = 4;
  exp->m_trueExitsJumpList = -1;
  exp->m_falseExitsJumpList = -1;
  exp->m_chain.init();
  exp->m_inferredProto = 0;
  exp->m_inferredType = 4;
  exp->m_data = idx;
}
}   // namespace f4m_141a28820

// @f4 0x141a28880
namespace f4m_141a28880 {
int FUN_141a2b750(void* self, void* arg);
void FUN_141a291e0(void* self, void* arg);
void FUN_141a29270(void* self, void* arg);

void FUN_141a28880(void* self, void* arg)
{
    if (FUN_141a2b750(self, arg))
    {
        FUN_141a291e0(self, arg);
        return;
    }
    FUN_141a29270(self, arg);
}
}   // namespace f4m_141a28880

// @f4 0x141a288d0
namespace f4m_141a288d0 {
namespace hkbInternal
{
    namespace hks
    {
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
                EXP_NIL = 1,
                EXP_TRUE = 2,
                EXP_FALSE = 3,
                EXP_CONSTANT = 4,
                EXP_NUMBER = 5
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
                    float m_number;
                    const void* m_pointer;
                } m_data;
            };

            class FunctionGenerationState
            {
            public:
                char m_header[0x258];
                unsigned int m_numConstants;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void resolveExpressionToValue(ExpDescription& exp);
            unsigned int resolveConstantNil();
            unsigned int resolveConstantBool(int b);
            unsigned int resolveConstant(float n);
            unsigned int fixExpressionToAnyRegister(ExpDescription& exp);
            unsigned int transformExpressionToRK(ExpDescription& exp);
        };

        // src: PC_PDB_2019 0x141a288d0
        unsigned int CodeGenerator::transformExpressionToRK(ExpDescription& exp)
        {
            resolveExpressionToValue(exp);
            const ExpressionKind kind = exp.m_kind;
            switch (kind)
            {
            case EXP_NIL:
            case EXP_TRUE:
            case EXP_FALSE:
            case EXP_NUMBER:
                if (getTopFun().m_numConstants <= 255)
                {
                    switch (kind)
                    {
                    case EXP_NIL: exp.m_data.m_s.m_info = resolveConstantNil(); break;
                    case EXP_NUMBER: exp.m_data.m_s.m_info = resolveConstant(exp.m_data.m_number); break;
                    default: exp.m_data.m_s.m_info = resolveConstantBool(kind == EXP_TRUE); break;
                    }
                    exp.m_kind = EXP_CONSTANT;
                    return exp.m_data.m_s.m_info | 0x100;
                }
                break;
            case EXP_CONSTANT:
                if (exp.m_data.m_s.m_info <= 255)
                    return exp.m_data.m_s.m_info | 0x100;
                break;
            default:
                break;
            }
            return fixExpressionToAnyRegister(exp);
        }

    }
}
}   // namespace f4m_141a288d0

// @f4 0x141a289a0
namespace f4m_141a289a0 {
namespace hkbInternal {
struct lua_State;

namespace hks {
class InternString;

struct Method {
    struct LocalInfo {
        InternString* name;
        unsigned int startPC;
        unsigned int endPC;
    };
};

template <class T, int BlockSize, int Growth> class HksDynamicVector {
public:
    T& increment();
    T& next() { return *nextEntry; }
    unsigned int size() const { return count; }

private:
    struct Block;
    lua_State* state;
    T inlineEntries[BlockSize];
    unsigned char blockHeader[0x18];
    Block* firstBlock;
    Block* currentBlock;
    T* lastEntry;
    T* nextEntry;
    unsigned int count;
    unsigned int capacity;
};

class CodeGenerator {
protected:
    class FunctionGenerationState {
    public:
        unsigned char precedingState[0xcd8];
        HksDynamicVector<Method::LocalInfo, 16, 2> locals;
    };

    FunctionGenerationState& getTopFun() const;
    unsigned int internLocalVariable(InternString* name);
};

// src: PC_PDB_2019 0x141a289a0
unsigned int CodeGenerator::internLocalVariable(InternString* name)
{
    FunctionGenerationState& function = getTopFun();
    Method::LocalInfo& local = function.locals.next();
    local.name = name;
    local.startPC = 0;
    local.endPC = 0;
    function.locals.increment();
    return function.locals.size() - 1;
}
}
}
}   // namespace f4m_141a289a0

// @f4 0x141a289f0
namespace f4m_141a289f0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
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

        struct Method
        {
            struct LocalInfo
            {
                void* m_name;
                int m_startpc;
                int m_endpc;
            };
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
                HksDynamicVector<unsigned int, 256, 2> m_code;
                char m_pad7f0[0xcd8 - 0x7f0];
                HksDynamicVector<Method::LocalInfo, 16, 2> m_localInfos;
                HksDynamicVector<unsigned short, 16, 2> m_activeLocals;
                unsigned int m_numActiveLocals;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void updateBlockVars(unsigned int numvars);
        };

        // src: PC_PDB_2019 0x141a289f0
        void CodeGenerator::updateBlockVars(unsigned int numvars)
        {
            FunctionGenerationState& fs = getTopFun();
            const int pc = fs.m_code.size();
            for (unsigned int i = 0; i < numvars; ++i)
                fs.m_localInfos[fs.m_activeLocals[fs.m_numActiveLocals + i]].m_startpc = pc;
            fs.m_numActiveLocals += numvars;
        }
    }
}
}   // namespace f4m_141a289f0

// @f4 0x141a28ae0
namespace f4m_141a28ae0 {
// src: PC_PDB_2019 0x141a28ae0
// hkbInternal::hks::CodeGenerator::createLocalVariable(const char*, unsigned int, HksObjectType, const StructProto*)


namespace hkbInternal
{

struct lua_State;

enum HksObjectType
{
	HKS_OBJECT_TYPE_NONE = 0
};

namespace hks
{

class InternString;
class StructProto;

class StringTable
{
public:
	InternString* internPinned(lua_State* apLuaState, const char* apName, unsigned long long auiLength);
};

class LuaContext
{
public:
	unsigned char m_auPad000[0x1a8];
	StringTable   m_stringTable;   // +0x1a8
};

class LuaState
{
public:
	unsigned char m_auPad00[0x10];
	LuaContext*   m_pContext;      // +0x10
};

class CodeGenerator
{
protected:
	void createLocalVariable(const char* apName, unsigned int auiOffset, HksObjectType aeType, const StructProto* apProto);
	void createLocalVariable(InternString* apInterned, unsigned int auiOffset, HksObjectType aeType, const StructProto* apProto);

public:
	unsigned char m_auPad00[0x10];
	LuaState*     m_pLuaState;     // +0x10
};

}
}

// The interned name is produced inline as the argument, so the receiver copy lands last.
void hkbInternal::hks::CodeGenerator::createLocalVariable(const char* apName, unsigned int auiOffset,
	HksObjectType aeType, const StructProto* apProto)
{
	unsigned long long uiLength = strlen(apName);

	createLocalVariable(
		m_pLuaState->m_pContext->m_stringTable.internPinned((lua_State*)m_pLuaState, apName, uiLength),
		auiOffset, aeType, apProto);
}
}   // namespace f4m_141a28ae0

// @f4 0x141a28b50
namespace f4m_141a28b50 {
namespace hkbInternal
{

struct lua_State;

enum HksObjectType
{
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

namespace hks
{

class InternString;
class StructProto;

struct Method
{
    struct LocalInfo
    {
        InternString* name;
        int start_pc;
        int end_pc;
    };
};

template <typename T, int N, int M>
struct HksDynamicVectorNode
{
    T buffer[N];
    T* begin;
    HksDynamicVectorNode<T, N, M>* next;
    HksDynamicVectorNode<T, N, M>* prev;
};

// A vector stored as a chain of fixed-size nodes, the first of which lives inside the vector.
template <typename T, int N, int M>
class HksDynamicVector
{
public:
    lua_State* m_state;
    HksDynamicVectorNode<T, N, M> m_stackNode;
    HksDynamicVectorNode<T, N, M>* m_firstNode;
    HksDynamicVectorNode<T, N, M>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    unsigned int size() const { return m_size; }

    T& increment();

    T& operator[](unsigned int index)
    {
        unsigned int nodeIndex = index >> 4;
        unsigned int offset = index & 0xf;
        if ((m_size >> 4) == nodeIndex)
        {
            return m_currentNode->begin[offset];
        }
        else
        {
            HksDynamicVectorNode<T, N, M>* node = m_firstNode;
            for (unsigned int i = 0; i < nodeIndex; ++i)
            {
                node = node->next;
            }
            return node->begin[offset];
        }
    }
};

struct Block64
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
};

struct Block512
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
    Block64 b4;
    Block64 b5;
    Block64 b6;
    Block64 b7;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        // What is known at compile time about the value a local holds.
        class TypeInfo
        {
        public:
            TypeInfo() : m_type(TNONE), m_proto(0), m_isKnown(0) {}

            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isKnown;
        };

        Block512 blk000;
        Block512 blk200;
        Block512 blk400;
        Block512 blk600;
        Block512 blk800;
        Block512 blka00;
        Block64 blkc00;
        Block64 blkc40;
        Block64 blkc80;
        uint64_t unkcc0;
        uint64_t unkcc8;
        uint64_t unkcd0;
        HksDynamicVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;
        Block64 blke90;
        Block64 blked0;
        Block64 blkf10;
        uint64_t unkf50;
        uint64_t unkf58;
        uint64_t unkf60;
        uint64_t unkf68;
        HksDynamicVector<TypeInfo, 16, 2> m_localTypes;
    };

protected:
    FunctionGenerationState& getTopFun() const;
    void checkLimit(unsigned int value, unsigned int limit, const char* what);
    unsigned int internLocalVariable(InternString* name);
    void createLocalVariable(InternString* name, unsigned int offset, HksObjectType eType, const StructProto* proto);
};

// Declares a local in the function being generated, 'offset' slots above the active ones: records its debug
// entry and what is known about its type.
// src: PC_PDB_2019 0x141a28b50
void CodeGenerator::createLocalVariable(InternString* name, unsigned int offset, HksObjectType eType,
    const StructProto* proto)
{
    FunctionGenerationState& fs = getTopFun();
    checkLimit(fs.m_numActiveLocals + 1 + offset, 200, "local variables");
    if (fs.m_localVars.size() <= fs.m_numActiveLocals + offset)
    {
        fs.m_localVars.increment();
        fs.m_localTypes.increment();
    }
    fs.m_localVars[fs.m_numActiveLocals + offset] = static_cast<unsigned short>(internLocalVariable(name));

    FunctionGenerationState::TypeInfo ti;
    if (eType != TNONE)
    {
        ti.m_type = eType;
        ti.m_isKnown = 1;
        if (eType == TSTRUCT)
        {
            ti.m_proto = proto;
        }
    }
    fs.m_localTypes[fs.m_numActiveLocals + offset] = ti;
}

}
}
}   // namespace f4m_141a28b50

// @f4 0x141a28ce0
namespace f4m_141a28ce0 {
extern "C" unsigned int FUN_141a298f0(void*, unsigned int);
extern "C" void* FUN_141a26c70(void*);
unsigned int FUN_141a28ce0(void* self, unsigned int count) {

    unsigned int grown = FUN_141a298f0(self, count);
    void* fun = FUN_141a26c70(self);
    *(unsigned int*)((char*)fun + 0xc44) = grown;
    return grown;
}
}   // namespace f4m_141a28ce0

// @f4 0x141a28d20
namespace f4m_141a28d20 {
namespace hkbInternal {
namespace hks {
class CodeGenerator;
}
}
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    class ExpDescription;
protected:
    void transformJumpyToRegister(hkbInternal::hks::CodeGenerator::ExpDescription & exp, unsigned int reg);
    void transformToRegister(hkbInternal::hks::CodeGenerator::ExpDescription &, unsigned int);
    unsigned int appendCodeJump();
    void concatJumpLists(int &, int);
    int emitCurrentLabel();
    int hasJumps(hkbInternal::hks::CodeGenerator::ExpDescription const &) const;
    void patchJumpsToHere(int);
    int checkNeedsValue(int);
    unsigned int emitLabelledLoadbool(unsigned int, int, int);
    void patchJumpListAux(int, int, unsigned int, int);
};
}
}

// src: PC_PDB_2019 0x141a28d20
void hkbInternal::hks::CodeGenerator::transformJumpyToRegister(hkbInternal::hks::CodeGenerator::ExpDescription & exp, unsigned int reg)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&exp;
    int v1;
    int v2;
    int v3;
    int v4;

    ((hkbInternal::hks::CodeGenerator *)(self))->transformToRegister(*(hkbInternal::hks::CodeGenerator::ExpDescription *)(a1), reg);
    if (*(int *)a1 == 0xb) {
        ((hkbInternal::hks::CodeGenerator *)(self))->concatJumpLists(*(int *)((int *)(a1 + 0x38)), *(int *)(a1 + 8));
    }
    v1 = ((hkbInternal::hks::CodeGenerator *)(self))->hasJumps(*(hkbInternal::hks::CodeGenerator::ExpDescription const *)(a1));
    if (v1 == 0) goto LAB_141a28e1f;
    v3 = -1;
    v4 = -1;
    v1 = ((hkbInternal::hks::CodeGenerator *)(self))->checkNeedsValue(*(int *)(a1 + 0x38));
    if (v1 == 0) {
        v1 = ((hkbInternal::hks::CodeGenerator *)(self))->checkNeedsValue(*(int *)(a1 + 0x3c));
        if (v1 != 0) goto LAB_141a28d92;
    }
    else {
LAB_141a28d92:
        if (*(int *)a1 == 0xb) {
            v2 = -1;
        }
        else {
            v2 = ((hkbInternal::hks::CodeGenerator *)(self))->appendCodeJump();
        }
        v3 = ((hkbInternal::hks::CodeGenerator *)(self))->emitLabelledLoadbool(reg, 0, 1);
        v4 = ((hkbInternal::hks::CodeGenerator *)(self))->emitLabelledLoadbool(reg, 1, 0);
        ((hkbInternal::hks::CodeGenerator *)(self))->patchJumpsToHere(v2);
    }
    v1 = ((hkbInternal::hks::CodeGenerator *)(self))->emitCurrentLabel();
    ((hkbInternal::hks::CodeGenerator *)(self))->patchJumpListAux(*(int *)(a1 + 0x3c), v1, reg, v3);
    ((hkbInternal::hks::CodeGenerator *)(self))->patchJumpListAux(*(int *)(a1 + 0x38), v1, reg, v4);
LAB_141a28e1f:
    *(uint64_t *)(a1 + 0x38) = 0xffffffffffffffff;
    *(uint32_t *)(a1 + 8) = reg;
    *(uint32_t *)a1 = 0xd;
    return;
}
}   // namespace f4m_141a28d20

// @f4 0x141a28e40
namespace f4m_141a28e40 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction {
  unsigned code;
};
struct HksObject {
  unsigned t;
  size_t v;
};
namespace hks {
class InternString;
struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct LocalInfo {
    InternString *name;
    int start_pc, end_pc;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<LocalInfo> localInfo;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<hksInstruction> instructions;
  Array<HksObject> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
};
template <class T, unsigned N> struct HksDynamicVector {
  struct Node {
    T m_bufferStorage[N];
    T *m_buffer;
    Node *m_nextNode;
    Node *m_prevNode;
  };
  lua_State *m_state;
  Node m_stackNode;
  Node *m_firstNode, *m_currentNode;
  T *m_bufferCurrentPlace, *m_bufferNextPlace;
  unsigned m_size, m_storageSize;
  __forceinline void copyOut(T *destination) const {
    const unsigned count = m_size;
    Node *node = m_firstNode;
    unsigned i = 0;
    while (count - i > N) {
      T *out = destination + i;
      const T *in = node->m_buffer;
      for (unsigned j = 0; j < N; ++j)
        out[j] = in[j];
      node = node->m_nextNode;
      i += N;
    }
    memcpy(destination + i, node->m_buffer, (count - i) * sizeof(T));
  }
};
struct UpvalueDescription {
  InternString *m_name;
  unsigned m_index;
  int m_isLocal;
};
struct FunctionGenerationState {
  lua_State *m_state;
  Method *m_method;
  void *m_constantsHash;
  HksDynamicVector<HksObject, 32> m_constants;
  char m_localBlocks[0x3a8 - 0x260];
  HksDynamicVector<hksInstruction, 256> m_instructions;
  HksDynamicVector<unsigned, 256> m_debugLineNumbers;
  InternString *m_name;
  int m_listJpc;
  unsigned m_firstFreeReg, m_maxStackSize;
  HksDynamicVector<Method *, 8> m_childMethods;
  HksDynamicVector<Method::LocalInfo, 16> m_localVarsDebugInfo;
  char m_localVars[0xe90 - 0xe20];
  HksDynamicVector<UpvalueDescription, 8> m_upvalues;
  unsigned char m_flags;
  unsigned m_lineDefined, m_numParams, m_lastLineDefined;
};
struct CompilerStateInterface;
struct StateMethods {
  void *earlierMethods[4];
  InternString *(*source)(CompilerStateInterface *);
};
struct CompilerStateInterface {
  StateMethods *methods;
};
class CodeGenerator {
public:
  char generatorHeader[16];
  lua_State *m_state;
  void *m_next;
  CompilerStateInterface *m_stateInterface;

protected:
  void closeFunction();
};
extern void FUN_141a26db0(void *self, unsigned int topRegister);
extern void FUN_141a271f0(void *self, unsigned int firstRegister, unsigned int numReturns);
extern void *FUN_141a26c70(void *self);
extern void *FUN_141a1b390(void *s, unsigned __int64 size, int allocType);
extern void *FUN_141a1b3a0(void *s, unsigned __int64 size, int allocType);
extern void FUN_141a4d3e0(void *self, void *destination, unsigned __int64 destinationSize);
extern void FUN_141a4d040(void *self, unsigned int *destination, unsigned __int64 destinationSize);
extern void FUN_141a4d1e0(void *self, void *destination, unsigned __int64 destinationSize);
extern void FUN_141a4d2e0(void *self, void *destination, unsigned __int64 destinationSize);
// src: PC_PDB_2019 0x141a28e40
void CodeGenerator::closeFunction() {
  FUN_141a26db0(this, 0);
  FUN_141a271f0(this, 0, 0);
  FunctionGenerationState &state = *static_cast<FunctionGenerationState *>(FUN_141a26c70(this));
  Method *method = state.m_method = static_cast<Method *>(FUN_141a1b390(m_state, sizeof(Method), 5));
  memset(&method->num_upvals, 0, sizeof(Method) - offsetof(Method, num_upvals));
  size_t debugSize = sizeof(Method::DebugInfo) + sizeof(unsigned) * size_t(state.m_debugLineNumbers.m_size) +
                     sizeof(Method::LocalInfo) * size_t(state.m_localVarsDebugInfo.m_size) +
                     sizeof(InternString *) * size_t(state.m_upvalues.m_size);
  method->m_debug = static_cast<Method::DebugInfo *>(FUN_141a1b3a0(m_state, debugSize, 37));
  memset(method->m_debug, 0, sizeof(Method::DebugInfo));
  method->instructions.size = state.m_instructions.m_size;
  method->instructions.data = static_cast<hksInstruction *>(
      FUN_141a1b3a0(m_state, method->instructions.size * sizeof(hksInstruction), 10));
  FUN_141a4d3e0(&state.m_instructions, method->instructions.data, method->instructions.size);
  method->m_debug->lineInfo.size = state.m_debugLineNumbers.m_size;
  if (method->m_debug->lineInfo.size > 0) {
    method->m_debug->lineInfo.data = reinterpret_cast<unsigned *>(method->m_debug + 1);
    FUN_141a4d040(&state.m_debugLineNumbers, method->m_debug->lineInfo.data, method->m_debug->lineInfo.size);
  }
  method->constants.size = state.m_constants.m_size;
  if (method->constants.size) {
    method->constants.data =
        static_cast<HksObject *>(FUN_141a1b3a0(m_state, method->constants.size * sizeof(HksObject), 6));
    FUN_141a4d1e0(&state.m_constants, method->constants.data, method->constants.size);
  }
  unsigned children = state.m_childMethods.m_size;
  if (children) {
    method->children.data = static_cast<Method **>(FUN_141a1b3a0(m_state, children * sizeof(Method *), 11));
    state.m_childMethods.copyOut(method->children.data);
  }
  method->children.size = children;
  method->m_debug->localInfo.size = state.m_localVarsDebugInfo.m_size;
  if (method->m_debug->localInfo.size > 0) {
    method->m_debug->localInfo.data = reinterpret_cast<Method::LocalInfo *>(
        reinterpret_cast<unsigned *>(method->m_debug + 1) + method->m_debug->lineInfo.size);
    FUN_141a4d2e0(&state.m_localVarsDebugInfo, method->m_debug->localInfo.data,
                  method->m_debug->localInfo.size);
  }
  method->num_upvals = static_cast<unsigned short>(state.m_upvalues.m_size);
  method->m_debug->upvalInfo.size = state.m_upvalues.m_size;
  if (method->m_debug->upvalInfo.size > 0) {
    method->m_debug->upvalInfo.data = reinterpret_cast<InternString **>(
        reinterpret_cast<char *>(method->m_debug + 1) + method->m_debug->lineInfo.size * sizeof(unsigned) +
        method->m_debug->localInfo.size * sizeof(Method::LocalInfo));
    if (state.m_upvalues.m_bufferCurrentPlace) {
      HksDynamicVector<UpvalueDescription, 8>::Node *node = state.m_upvalues.m_firstNode;
      UpvalueDescription *it = node->m_buffer;
      for (unsigned i = 0; it;) {
        method->m_debug->upvalInfo.data[i] = it->m_name;
        if (it == node->m_buffer + 7) {
          if (node->m_nextNode) {
            node = node->m_nextNode;
            it = node->m_buffer;
            ++i;
          } else {
            it = 0;
            node = 0;
          }
        } else {
          ++it;
          ++i;
        }
        if (it == state.m_upvalues.m_bufferNextPlace)
          break;
      }
    }
  }
  method->num_params = static_cast<unsigned char>(state.m_numParams);
  method->m_flags = state.m_flags;
  method->m_debug->name = state.m_name;
  method->m_debug->line_defined = state.m_lineDefined;
  method->m_debug->last_line_defined = state.m_lastLineDefined;
  method->m_numRegisters = static_cast<unsigned short>(state.m_maxStackSize);
  method->m_debug->source = m_stateInterface->methods->source(m_stateInterface);
}
}
}
}   // namespace f4m_141a28e40
