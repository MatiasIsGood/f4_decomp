// src/f4staging/f4blk_141a60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x141a65260
namespace f4m_141a65260 {
template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum& operator=(ENUM e)
    {
        m_storage = static_cast<STORAGE>(e);
        return *this;
    }

    operator ENUM() const
    {
        return static_cast<ENUM>(m_storage);
    }

    STORAGE m_storage;
};

class hkStringBuf
{
public:
    const char* cString() const { return m_data; }
    char* m_data;
};

class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0,
            TOKEN_TYPE_OPERATOR = 1,
            TOKEN_TYPE_NUMBER = 2,
            TOKEN_TYPE_VARIABLE_INDEX = 3,
            TOKEN_TYPE_OPENING_PAREN = 4,
            TOKEN_TYPE_CLOSING_PAREN = 5,
            TOKEN_TYPE_COMMA = 6,
            TOKEN_TYPE_CHARACTER_PROPERTY_INDEX = 7
        };

        enum Operator
        {
            OP_NOP = 0,
            OP_RAND01 = 1,
            OP_LOGICAL_NOT = 2,
            OP_UNARY_MINUS = 3,
            OP_UNARY_PLUS = 4,
            OP_SIN = 5,
            OP_COS = 6,
            OP_ASIN = 7,
            OP_ACOS = 8,
            OP_SQRT = 9,
            OP_FABS = 10,
            OP_CEIL = 11,
            OP_FLOOR = 12,
            OP_SQRTINV = 13,
            OP_MUL = 14,
            OP_DIV = 15,
            OP_ADD = 16,
            OP_SUB = 17,
            OP_LOGICAL_OR = 18,
            OP_LOGICAL_AND = 19,
            OP_EQ = 20,
            OP_NEQ = 21,
            OP_LT = 22,
            OP_GT = 23,
            OP_LEQ = 24,
            OP_GEQ = 25,
            OP_POW = 26,
            OP_MAX2 = 27,
            OP_MIN2 = 28,
            OP_RANDRANGE = 29,
            OP_ATAN2_APPROX = 30,
            OP_CLAMP = 31,
            OP_MOD = 32
        };

        float m_data;
        hkEnum<TokenType, signed char> m_type;
        hkEnum<Operator, signed char> m_operator;
    };

private:
    bool isTokenFunction(Token::Operator op);
    int getFunctionArgumentCount(Token::Operator op);
    bool getNextOperatorToken(const hkStringBuf& expression, Token& token, int& currIndex, const Token& previousToken);
};

// src: PC_PDB_2019 0x141a65260
bool hkbCompiledExpressionSet::getNextOperatorToken(const hkStringBuf& expression, Token& token, int& currIndex, const Token& previousToken)
{
    const char* s = expression.cString() + currIndex;
    switch (*s)
    {
    case '!':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_NEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_LOGICAL_NOT;
        }
        break;

    case '*':
        token.m_operator = Token::OP_MUL;
        break;

    case '/':
        token.m_operator = Token::OP_DIV;
        break;

    case '%':
        token.m_operator = Token::OP_MOD;
        break;

    case '+':
        {
            const Token* __restrict prev = &previousToken;
            if (prev->m_type != Token::TOKEN_TYPE_NONE &&
                (prev->m_type != Token::TOKEN_TYPE_OPERATOR ||
                 (isTokenFunction(prev->m_operator) && getFunctionArgumentCount(prev->m_operator) == 0)) &&
                prev->m_type != Token::TOKEN_TYPE_OPENING_PAREN &&
                prev->m_type != Token::TOKEN_TYPE_COMMA)
            {
                token.m_operator = Token::OP_ADD;
            }
            else
            {
                token.m_operator = Token::OP_UNARY_PLUS;
            }
        }
        break;

    case '-':
        {
            const Token* __restrict prev = &previousToken;
            if (prev->m_type != Token::TOKEN_TYPE_NONE &&
                (prev->m_type != Token::TOKEN_TYPE_OPERATOR ||
                 (isTokenFunction(prev->m_operator) && getFunctionArgumentCount(prev->m_operator) == 0)) &&
                prev->m_type != Token::TOKEN_TYPE_OPENING_PAREN &&
                prev->m_type != Token::TOKEN_TYPE_COMMA)
            {
                token.m_operator = Token::OP_SUB;
            }
            else
            {
                token.m_operator = Token::OP_UNARY_MINUS;
            }
        }
        break;

    case '|':
        if (s[1] == '|')
        {
            token.m_operator = Token::OP_LOGICAL_OR;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '&':
        if (s[1] == '&')
        {
            token.m_operator = Token::OP_LOGICAL_AND;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '=':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_EQ;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '<':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_LEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_LT;
        }
        break;

    case '>':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_GEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_GT;
        }
        break;
    }

    token.m_type = Token::TOKEN_TYPE_OPERATOR;
    ++currIndex;
    return true;
}
}   // namespace f4m_141a65260

// @f4 0x141a654b0
namespace f4m_141a654b0 {
class hkStringBuf;
struct StrBufView {
  const char *m_data;
  int m_size;
};
extern const char *FUN_141654af0(const char *haystack, const char *needle);
extern int FUN_1416549e0(const char *src);

struct FunctionOpStruct {
  const char *functionName;
  signed char m_operator;
};
extern FunctionOpStruct DAT_14383e240[27];

struct TokenX {
  float m_data;
  signed char m_type;
  signed char m_operator;
};

class hkbCompiledExpressionSet {
public:
  bool getNextFunctionOperatorToken(const hkStringBuf &exprBuf, TokenX &token, int &currIndex);
private:
  bool isNextCharacterOperand(const hkStringBuf &expression, int currIndex);
};

// src: PC_PDB_2019 0x141a654b0
bool hkbCompiledExpressionSet::getNextFunctionOperatorToken(const hkStringBuf &exprBuf, TokenX &token, int &currIndex)
{
  const StrBufView &expression = *reinterpret_cast<const StrBufView *>(&exprBuf);
  token.m_type = 1;
  for (int i = 0; i < 27; i++) {
    const char *p = FUN_141654af0(expression.m_data + currIndex, DAT_14383e240[i].functionName);
    if (p && p == expression.m_data + currIndex) {
      int idx = currIndex + FUN_1416549e0(DAT_14383e240[i].functionName);
      while (idx < (expression.m_size - 1) && expression.m_data[idx] == 32) idx++;
      if (!isNextCharacterOperand(exprBuf, idx)) {
        token.m_operator = DAT_14383e240[i].m_operator;
        currIndex = idx;
        return true;
      }
    }
  }
  return false;
}
}   // namespace f4m_141a654b0

// @f4 0x141a656f0
namespace f4m_141a656f0 {
extern void* DAT_14383e230;
extern "C" void* FUN_141654af0(void* context, uint8_t* bytes);

struct StringData_141a656f0
{
    uint8_t* unk00;
    uint32_t length;
};

bool FUN_141a656f0(void* self, const StringData_141a656f0* data, int32_t index)
{
    int32_t limit = (int32_t)data->length - 2;
    if (index > limit)
        return false;

    uint8_t ch = data->unk00[index];
    uint8_t bytes[2];
    bytes[1] = 0;
    bytes[0] = ch;

    uint8_t temp = (uint8_t)(ch - 0x28);
    if ((temp & 0xfa) != 0 || ch == 0x2d)
    {
        void* context = DAT_14383e230;
        if (FUN_141654af0(context, bytes) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_141a656f0

// @f4 0x141a65750
namespace f4m_141a65750 {
// src: PC_PDB_2019 0x141a65750
class hkbCompiledExpressionSet
{
private:
    class Token
    {
    public:
        enum Operator
        {
            OP_NONE,          // 0
            OP_1,             // 1
            OP_NOT,           // 2
            OP_MINUS,         // 3
            OP_PLUS,          // 4
            OP_5,             // 5
            OP_6,             // 6
            OP_7,             // 7
            OP_8,             // 8
            OP_9,             // 9
            OP_10,            // 10
            OP_11,            // 11
            OP_12,            // 12
            OP_13,            // 13
            OP_MULTIPLY,      // 14
            OP_DIVIDE,        // 15
            OP_POSITIVE,      // 16
            OP_NEGATIVE,      // 17
            OP_OR,            // 18
            OP_AND,           // 19
            OP_EQUAL,         // 20
            OP_NOT_EQUAL,     // 21
            OP_LESS,          // 22
            OP_GREATER,       // 23
            OP_LESS_EQUAL,    // 24
            OP_GREATER_EQUAL, // 25
            OP_26,            // 26
            OP_27,            // 27
            OP_28,            // 28
            OP_29,            // 29
            OP_30,            // 30
            OP_31,            // 31
            OP_MODULO,        // 32
            OP_33,            // 33
            OP_34,            // 34
            OP_35,            // 35
            OP_36,            // 36
            OP_37,            // 37
            OP_38,            // 38
            OP_39,            // 39
            OP_40,            // 40
            OP_41,            // 41
            OP_42,            // 42
            OP_43             // 43
        };
    };

    bool isOperatorLeftAssociative(Token::Operator op);
};

bool hkbCompiledExpressionSet::isOperatorLeftAssociative(Token::Operator op)
{
    switch (op)
    {
    case Token::OP_1:
    case Token::OP_NOT:
    case Token::OP_MINUS:
    case Token::OP_PLUS:
    case Token::OP_5:
    case Token::OP_6:
    case Token::OP_7:
    case Token::OP_8:
    case Token::OP_9:
    case Token::OP_10:
    case Token::OP_11:
    case Token::OP_12:
    case Token::OP_13:
    case Token::OP_26:
    case Token::OP_27:
    case Token::OP_28:
    case Token::OP_29:
    case Token::OP_30:
    case Token::OP_31:
    case Token::OP_33:
    case Token::OP_34:
    case Token::OP_35:
    case Token::OP_36:
    case Token::OP_37:
    case Token::OP_38:
    case Token::OP_39:
    case Token::OP_40:
    case Token::OP_41:
    case Token::OP_42:
    case Token::OP_43:
        return false;

    case Token::OP_MULTIPLY:
    case Token::OP_DIVIDE:
    case Token::OP_POSITIVE:
    case Token::OP_NEGATIVE:
    case Token::OP_OR:
    case Token::OP_AND:
    case Token::OP_EQUAL:
    case Token::OP_NOT_EQUAL:
    case Token::OP_LESS:
    case Token::OP_GREATER:
    case Token::OP_LESS_EQUAL:
    case Token::OP_GREATER_EQUAL:
    case Token::OP_MODULO:
        return true;

    }
    return false;
}
}   // namespace f4m_141a65750

// @f4 0x141a657c0
namespace f4m_141a657c0 {
bool FUN_141a657c0(unsigned int, int formType)
{
    if ((unsigned int)formType > 0x2b)
        return false;
    if (formType == 1 || (formType >= 5 && formType <= 13) ||
        (formType >= 26 && formType <= 31) || (formType >= 33 && formType <= 43))
        return true;
    return false;
}
}   // namespace f4m_141a657c0

// @f4 0x141a657f0
namespace f4m_141a657f0 {
class hkbCompiledExpressionSet {
public:
  struct Token {
    enum Operator {
      OP_NOP,
      OP_RAND01,
      OP_LOGICAL_NOT,
      OP_UNARY_MINUS,
      OP_UNARY_PLUS,
      OP_SIN,
      OP_COS,
      OP_ASIN,
      OP_ACOS,
      OP_SQRT,
      OP_FABS,
      OP_CEIL,
      OP_FLOOR,
      OP_SQRTINV,
      OP_MUL,
      OP_DIV,
      OP_ADD,
      OP_SUB,
      OP_LOGICAL_OR,
      OP_LOGICAL_AND,
      OP_EQ,
      OP_NEQ,
      OP_LT,
      OP_GT,
      OP_LEQ,
      OP_GEQ,
      OP_POW,
      OP_MAX2,
      OP_MIN2,
      OP_RANDRANGE,
      OP_ATAN2APPROX,
      OP_CLAMP,
      OP_MOD,
      OP_DEG2RAD,
      OP_RAD2DEG,
      OP_COSD,
      OP_SIND,
      OP_ACOSD,
      OP_ASIND,
      OP_ATAN2APPROXD,
      OP_SIGN,
      OP_LERP,
      OP_CLERP,
      OP_COND
    };
  };

  int getPrecedence(Token::Operator op);
};

// src: PC_PDB_2019 0x141a657f0
int hkbCompiledExpressionSet::getPrecedence(Token::Operator op) {
  switch (op) {
  case Token::OP_RAND01:
  case Token::OP_SIN:
  case Token::OP_COS:
  case Token::OP_ASIN:
  case Token::OP_ACOS:
  case Token::OP_SQRT:
  case Token::OP_FABS:
  case Token::OP_CEIL:
  case Token::OP_FLOOR:
  case Token::OP_SQRTINV:
  case Token::OP_POW:
  case Token::OP_MAX2:
  case Token::OP_MIN2:
  case Token::OP_RANDRANGE:
  case Token::OP_ATAN2APPROX:
  case Token::OP_CLAMP:
  case Token::OP_DEG2RAD:
  case Token::OP_RAD2DEG:
  case Token::OP_COSD:
  case Token::OP_SIND:
  case Token::OP_ACOSD:
  case Token::OP_ASIND:
  case Token::OP_ATAN2APPROXD:
  case Token::OP_SIGN:
  case Token::OP_LERP:
  case Token::OP_CLERP:
  case Token::OP_COND:
    return 6;
  case Token::OP_LOGICAL_NOT:
  case Token::OP_UNARY_MINUS:
  case Token::OP_UNARY_PLUS:
    return 5;
  case Token::OP_MUL:
  case Token::OP_DIV:
  case Token::OP_MOD:
    return 4;
  case Token::OP_ADD:
  case Token::OP_SUB:
    return 3;
  case Token::OP_LOGICAL_OR:
  case Token::OP_LOGICAL_AND:
    return 2;
  case Token::OP_EQ:
  case Token::OP_NEQ:
  case Token::OP_LT:
  case Token::OP_GT:
  case Token::OP_LEQ:
  case Token::OP_GEQ:
    return 1;
  default:
    return -1;
  }
}
}   // namespace f4m_141a657f0

// @f4 0x141a65890
namespace f4m_141a65890 {
int FUN_141a65890(uint8_t *self,int a1)
{
    switch(a1) {
    case 1:
        return 0;
    default:
        return -1;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x28:
        return 1;
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x27:
        return 2;
    case 0x1f:
    case 0x29:
    case 0x2b:
        return 3;
    case 0x2a:
        return 5;
    }
}
}   // namespace f4m_141a65890

// @f4 0x141a65920
namespace f4m_141a65920 {
// FUN_141a65920 // src: reasoned -- hkbCompiledExpressionSet expression token evaluator
typedef struct {
    char pad[4];
    signed char m_type; // +4
    char pad2[1];       // stride 6
} Tok;

typedef struct {
    void* pad[2];
    int* m_intData;     // +0x10
    char pad2[0x18];    // +0x18..+0x2f
    void** m_ptrData;   // +0x30
} Holder;
float FUN_141a65920(Tok** a0, Holder const* a1, int const* a2, int a3)
{
    Holder const* h = a1;
    long long idx = a3;
    int n = a2[idx];
    signed char type = (*a0)[idx].m_type;

    switch (type) {
    case 0: { bool b = h->m_intData[n] != 0; return (float)b; }
    case 1: return (float)*(signed char const*)&h->m_intData[n];
    case 2: return (float)*(short const*)&h->m_intData[n];
    case 3: return (float)h->m_intData[n];
    case 4: { float f; memcpy(&f, &h->m_intData[n], 4); return f; }
    case 5: {
        long long vi = h->m_intData[n];
        if (h->m_ptrData[vi] == 0) return 0.0f;
        return 1.0f;
    }
    default: return 0.0f;
    }
}
}   // namespace f4m_141a65920

// @f4 0x141a659f0
namespace f4m_141a659f0 {
void FUN_141a659f0(uint32_t *argument1,int argument2)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  if (0 < argument2) {
    do {
      if (argument1 != (uint32_t *)0x0) {
        *argument1 = 0;
        *(uint16_t *)(argument1 + 1) = 0;
      }
      argument1 = argument1 + 2;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141a659f0

// @f4 0x141a65a20
namespace f4m_141a65a20 {
void FUN_141a65a20(uint64_t *argument1,int argument2,uint64_t *argument3)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  if (0 < argument2) {
    do {
      if (argument1 != (uint64_t *)0x0) {
        *argument1 = *argument3;
      }
      argument1 = argument1 + 1;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141a65a20

// @f4 0x141a65a40
namespace f4m_141a65a40 {
void FUN_141a65a40()
{
}
}   // namespace f4m_141a65a40

// @f4 0x141a65a50
namespace f4m_141a65a50 {
// FUN_141a65a50: adds a byte offset to a buffer pointer.
char* FUN_141a65a50(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_141a65a50

// @f4 0x141a65a60
namespace f4m_141a65a60 {
void FUN_141a65a60(float* a, float* b)
{
    float temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace f4m_141a65a60

// @f4 0x141a65a70
namespace f4m_141a65a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141a65a70(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141a65a70

// @f4 0x141a65a90
namespace f4m_141a65a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141a65a90(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141a65a90

// @f4 0x141a65ab0
namespace f4m_141a65ab0 {
// src: PC_PDB_2019 0x141a65ab0
// hkEnum<enum hkbCompiledExpressionSet::Token::TokenType, signed char>::hkEnum(e)
// stores the enum value into the one-byte m_storage field and returns this.

namespace hkbCompiledExpressionSet {
struct Token {
    enum TokenType {
        TOKEN_TYPE_INVALID = 0
    };
};
}

template <typename E, typename S>
struct hkEnum {
    S m_storage;
    hkEnum(E e) : m_storage(static_cast<S>(e)) {}
};

template struct hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>;
}   // namespace f4m_141a65ab0

// @f4 0x141a65ac0
namespace f4m_141a65ac0 {
// The original is the constructor of hkEnum<TokenType, signed char>: it stores the
// enum value in its one-byte field and returns the object.
namespace hkbCompiledExpressionSet {
struct Token {
    enum TokenType {
        TOKEN_INVALID = 0,
        TOKEN_VALID = 1
    };
};
}

struct hkEnumStorage {
    signed char m_storage;
};

// src: PC_PDB_2019 0x141a65ac0
hkEnumStorage* FUN_141a65ac0(hkEnumStorage* p, hkbCompiledExpressionSet::Token::TokenType e)
{
    p->m_storage = static_cast<signed char>(e);
    return p;
}
}   // namespace f4m_141a65ac0

// @f4 0x141a65ad0
namespace f4m_141a65ad0 {
// src: PC_PDB_2019 0x141a65ad0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkEnum_enum_hkbCompiledExpressionSet_Token_Token_db57
{
    hkEnum_enum_hkbCompiledExpressionSet_Token_Token_db57() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbCompiledExpressionSet_Token_Opera_654a
{
    hkEnum_enum_hkbCompiledExpressionSet_Token_Opera_654a() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

namespace hkbCompiledExpressionSet {
class Token
{
public:
    Token();

    float m_data;   // 00
    hkEnum_enum_hkbCompiledExpressionSet_Token_Token_db57 m_type;   // 04 hkEnum<enum hkbCompiledExpressionSet::Token::TokenType,signed char>
    hkEnum_enum_hkbCompiledExpressionSet_Token_Opera_654a m_operator;   // 05 hkEnum<enum hkbCompiledExpressionSet::Token::Operator,signed char>
};
}


hkbCompiledExpressionSet::Token::Token()
    : m_data(0.0f), m_type(), m_operator()
{
}
}   // namespace f4m_141a65ad0

// @f4 0x141a65ae0
namespace f4m_141a65ae0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a65ae0)

struct hkMemoryAllocator_141a65ae0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a65ae0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a65ae0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a65ae0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a65ae0<Elem_141a65ae0>;
}   // namespace f4m_141a65ae0

// @f4 0x141a65b50
namespace f4m_141a65b50 {
// src: reasoned 0x141a65b50
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char DAT_14382a4d0[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad;
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void FUN_141a65b50(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 4);
    hkArrayClear(self->children, 8);
    new ((void*)self) hkBaseObject();
}
}   // namespace f4m_141a65b50

// @f4 0x141a65bf0
namespace f4m_141a65bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a65bf0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a65bf0

// @f4 0x141a65cf0
namespace f4m_141a65cf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a65b50(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a65cf0(hkObj* self, uint32_t flags) {
    FUN_141a65b50(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a65cf0

// @f4 0x141a65d50
namespace f4m_141a65d50 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141a65d50(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a65d50

// @f4 0x141a65db0
namespace f4m_141a65db0 {
struct PtrArray_141a65db0 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};

void FUN_1414d7200(void* lock, PtrArray_141a65db0* array, int32_t itemSize);

void FUN_141a65db0(PtrArray_141a65db0* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141a65db0

// @f4 0x141a65e10
namespace f4m_141a65e10 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

// src: PC_PDB_2019 0x141a65e10
template <>
void hkArrayBase<bool>::_pushBack(hkMemoryAllocator& alloc, bool const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(bool)));
    hkArrayUtil::constructWithCopy<bool>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141a65e10

// @f4 0x141a65e60
namespace f4m_141a65e60 {
struct HashSlot;
struct HashTable;

struct HashSlot_141a65e60
{
    uint32_t value;
};

struct HashTable_141a65e60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*,void*,HashTable*,int,int);

HashSlot_141a65e60* FUN_141a65e60(HashTable_141a65e60* table, HashSlot_141a65e60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a65e60

// @f4 0x141a65eb0
namespace f4m_141a65eb0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a65eb0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}

    STORAGE m_storage;
};

class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0
        };

        enum Operator
        {
            OP_NOP = 0
        };

        Token() : m_data(0.0f), m_type(TOKEN_TYPE_NONE), m_operator(OP_NOP) {}

        float                           m_data;
        hkEnum<TokenType, signed char>  m_type;
        hkEnum<Operator, signed char>   m_operator;
    };
};

template void hkArrayBase<hkbCompiledExpressionSet::Token>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141a65eb0

// @f4 0x141a65f80
namespace f4m_141a65f80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a65f80)

struct hkMemoryAllocator_141a65f80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a65f80 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a65f80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a65f80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a65f80<Elem_141a65f80>;
}   // namespace f4m_141a65f80
