// src/f4staging/f4blk_141a60000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a64f10
namespace f4m_141a64f10 {
extern const char *DAT_14383e230, *DAT_14383e238;
extern hkError *DAT_145b03130;
extern unsigned __int64 FUN_1417c8e30(void *, unsigned __int64,
                                      unsigned __int64);
template <class T, class Allocator> class hkStringMap {
public:
  T getWithDefault(const char *key, T def) {
    return static_cast<T>(
        FUN_1417c8e30(this, reinterpret_cast<hkUlong>(key), def));
  }
};

class hkbCompiledExpressionSet {
public:
  struct Token {
    hkReal m_data;
    signed char m_type, m_operator;
  };
  enum { VARIABLE = 3, OPEN_PAREN, CLOSE_PAREN, COMMA, CHARACTER_PROPERTY };

private:
  typedef hkStringMap<int, hkContainerHeapAllocator> NameMap;
  bool getNextOperatorToken(const hkStringBuf &, Token &, int &, const Token &);
  bool getNextNumberToken(const hkStringBuf &, Token &, int &);
  bool getNextFunctionOperatorToken(const hkStringBuf &, Token &, int &);
  bool isNextCharacterOperand(const hkStringBuf &, int);
  bool getNextToken(const hkStringBuf &, Token &, int &, NameMap *, NameMap *,
                    const Token &);
};

// src: PC_PDB_2019 0x141a64f10
bool hkbCompiledExpressionSet::getNextToken(
    const hkStringBuf &expression, Token &token, int &currIndex,
    NameMap *varNameToIdMap, NameMap *characterPropertyNameToIdMap,
    const Token &previousToken) {
  while (currIndex < expression.getLength() && expression[currIndex] == ' ')
    ++currIndex;
  if (currIndex > expression.getLength() - 1)
    return false;
  char c[2] = {expression[currIndex], 0};
  if (c[0] == '(') {
    token.m_type = OPEN_PAREN;
    ++currIndex;
  } else if (c[0] == ')') {
    token.m_type = CLOSE_PAREN;
    ++currIndex;
  } else if (hkString::strStr(DAT_14383e230, c))
    return getNextOperatorToken(expression, token, currIndex, previousToken);
  else if (c[0] == ',') {
    token.m_type = COMMA;
    ++currIndex;
  } else if (hkString::strStr(DAT_14383e238, c))
    return getNextNumberToken(expression, token, currIndex);
  else if (!getNextFunctionOperatorToken(expression, token, currIndex)) {
    int scanned = 1, length = scanned;
    while (isNextCharacterOperand(expression, currIndex + scanned)) {
      if ((expression.cString() + currIndex)[scanned] != ' ')
        length = scanned + 1;
      ++scanned;
    }
    hkStringBuf name(expression.cString() + currIndex, length);
    if (varNameToIdMap) {
      int id = varNameToIdMap->getWithDefault(name.cString(), -1);
      if (id != -1) {
        token.m_data = static_cast<float>(id);
        token.m_type = VARIABLE;
      } else {
        id = characterPropertyNameToIdMap->getWithDefault(name.cString(), -1);
        if (id != -1) {
          token.m_data = static_cast<float>(id);
          token.m_type = CHARACTER_PROPERTY;
        } else {
          token.m_data = -1.0f;
          hkStringBuf message;
          message.printf("Invalid token (%s) in expression %s", name.cString(),
                         expression.cString());
          DAT_145b03130->message(hkError::MESSAGE_WARNING, 0x6a4f2a8c,
                                 message.cString(),
                                 "Utils\\hkbCompiledExpressionSet.cpp", 939);
          return false;
        }
      }
    } else {
      token.m_data = -1.0f;
      token.m_type = VARIABLE;
    }
    currIndex += length;
  }
  return true;
}
}   // namespace f4m_141a64f10
