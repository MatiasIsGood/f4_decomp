// src/f4staging/f4blk_1414a0000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <sstream>
#include <iomanip>
#include <cstring>

// @f4 0x1414a17e0
namespace f4m_1414a17e0 {
// src: PC_PDB_2019 0x1414a17e0
// src: jsoncpp 0.10.5 dist/jsoncpp.cpp, Json::valueToQuotedString (MIT licence, (c) Baptiste Lepilleur and The JsonCpp Authors)

std::ios_base& FUN_141497830(std::ios_base& base);
std::ios_base& FUN_1414a1070(std::ios_base& base);

namespace Json {

static inline bool isControlCharacter(char ch) { return ch > 0 && ch <= 0x1F; }

inline bool containsControlCharacter(const char* str) {
  while (*str) {
    if (isControlCharacter(*(str++)))
      return true;
  }
  return false;
}

std::string valueToQuotedString(const char* value) {
  if (value == 0)
    return "";
  if (strpbrk(value, "\"\\\b\f\n\r\t") == 0 &&
      !containsControlCharacter(value))
    return std::string("\"") + value + "\"";
  std::string::size_type maxsize = strlen(value) * 2 + 3;
  std::string result;
  result.reserve(maxsize);
  result += "\"";
  for (const char* c = value; *c != 0; ++c) {
    switch (*c) {
    case '\"':
      result += "\\\"";
      break;
    case '\\':
      result += "\\\\";
      break;
    case '\b':
      result += "\\b";
      break;
    case '\f':
      result += "\\f";
      break;
    case '\n':
      result += "\\n";
      break;
    case '\r':
      result += "\\r";
      break;
    case '\t':
      result += "\\t";
      break;
    default:
      if (isControlCharacter(*c)) {
        std::ostringstream oss;
        oss << "\\u" << FUN_141497830 << FUN_1414a1070 << std::setfill('0')
            << std::setw(4) << static_cast<int>(*c);
        result += oss.str();
      } else {
        result += *c;
      }
      break;
    }
  }
  result += "\"";
  return result;
}

}
}   // namespace f4m_1414a17e0

// @f4 0x1414a1df0
namespace f4m_1414a1df0 {
// src: PC_PDB_2019 0x1414a1df0
// src: jsoncpp 0.10.5 dist/jsoncpp.cpp, Json::valueToQuotedStringN (MIT licence, (c) Baptiste Lepilleur and The JsonCpp Authors)

const char* FUN_1414a0a40(const char* s, const char* accept, size_t n);
std::ios_base& FUN_141497830(std::ios_base& base);
std::ios_base& FUN_1414a1070(std::ios_base& base);

namespace Json {

static inline bool isControlCharacter(char ch) { return ch > 0 && ch <= 0x1F; }

inline bool containsControlCharacter0(const char* str, unsigned len) {
  char const* end = str + len;
  while (end != str) {
    if (isControlCharacter(*str) || 0 == *str)
      return true;
    ++str;
  }
  return false;
}

std::string valueToQuotedStringN(const char* value, unsigned length) {
  if (value == 0)
    return "";
  if (FUN_1414a0a40(value, "\"\\\b\f\n\r\t", length) == 0 &&
      !containsControlCharacter0(value, length))
    return std::string("\"") + value + "\"";
  std::string::size_type maxsize = length * 2 + 3;
  std::string result;
  result.reserve(maxsize);
  result += "\"";
  char const* end = value + length;
  for (const char* c = value; c != end; ++c) {
    switch (*c) {
    case '\"':
      result += "\\\"";
      break;
    case '\\':
      result += "\\\\";
      break;
    case '\b':
      result += "\\b";
      break;
    case '\f':
      result += "\\f";
      break;
    case '\n':
      result += "\\n";
      break;
    case '\r':
      result += "\\r";
      break;
    case '\t':
      result += "\\t";
      break;
    default:
      if ((isControlCharacter(*c)) || (*c == 0)) {
        std::ostringstream oss;
        oss << "\\u" << FUN_141497830 << FUN_1414a1070 << std::setfill('0')
            << std::setw(4) << static_cast<int>(*c);
        result += oss.str();
      } else {
        result += *c;
      }
      break;
    }
  }
  result += "\"";
  return result;
}

}
}   // namespace f4m_1414a1df0
