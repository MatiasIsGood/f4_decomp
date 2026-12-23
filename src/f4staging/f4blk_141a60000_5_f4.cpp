// src/f4staging/f4blk_141a60000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a655a0
namespace f4m_141a655a0 {
extern const char *DAT_14383e238;
extern const char *DAT_14383e230;
extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }

class NumberBuf;
extern void FUN_14175b980(NumberBuf *self, const char *s, int len);
class NumberBuf {
public:
  NumberBuf(const char *s, int len) { FUN_14175b980(this, s, len); }
  ~NumberBuf() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

class hkbCompiledExpressionSet {
public:
  struct Token {
    hkReal m_data;
    signed char m_type;
    signed char m_operator;
  };
  enum { TOKEN_TYPE_NUMBER = 2 };

private:
  bool getNextNumberToken(const hkStringBuf &expression, Token &token, int &currIndex);
};

// src: PC_PDB_2019 0x141a655a0
bool hkbCompiledExpressionSet::getNextNumberToken(const hkStringBuf &expression, Token &token, int &currIndex) {
  int numChars = 1;
  char c[2];
  c[0] = expression[currIndex + numChars];
  c[1] = 0;
  while (currIndex + numChars <= expression.getLength() - 1) {
    if (!hkString::strStr(DAT_14383e238, c)) {
      break;
    }
    numChars++;
    c[0] = expression[currIndex + numChars];
  }
  if (c[0] == 32 || c[0] == 40 || c[0] == 41 || c[0] == 44 || hkString::strStr(DAT_14383e230, c)) {
    NumberBuf numberString(expression.cString() + currIndex, numChars);
    token.m_type = TOKEN_TYPE_NUMBER;
    token.m_data = hkString::atof(numberString.cString());
    currIndex += numChars;
    return true;
  }
  return false;
}
}   // namespace f4m_141a655a0
