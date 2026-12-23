// src/f4staging/f4blk_141490000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141492c00
namespace f4m_141492c00 {
// src: PC_PDB_2019 0x141492c00
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::decodeNumber)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(long long value) { initBasic(intValue); value_.int_ = value; }
  Value(unsigned long long value) { initBasic(uintValue); value_.uint_ = value; }
  Value(const Value& other);
  Value& operator=(Value other);
  ~Value();
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  bool decodeNumber(Token& token, Value& decoded);
private:
  bool decodeDouble(Token& token, Value& decoded);
};

bool OurReader::decodeNumber(Token& token, Value& decoded) {
  Location current = token.start_;
  bool isNegative = *current == '-';
  unsigned long long maxIntegerValue;
  if (isNegative) {
    ++current;
    maxIntegerValue = 0x8000000000000000ULL;
  } else
    maxIntegerValue = 0xffffffffffffffffULL;
  unsigned long long threshold = maxIntegerValue / 10;
  unsigned long long value = 0;
  while (current < token.end_) {
    Char c = *current++;
    if (c < '0' || c > '9')
      return decodeDouble(token, decoded);
    unsigned int digit(c - '0');
    if (value >= threshold) {
      if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10) {
        return decodeDouble(token, decoded);
      }
    }
    value = value * 10 + digit;
  }
  if (isNegative)
    decoded = -(long long)(value);
  else if (value <= (unsigned long long)(0x7fffffff))
    decoded = (long long)(value);
  else
    decoded = value;
  return true;
}
}
}   // namespace f4m_141492c00

// @f4 0x141492f10
namespace f4m_141492f10 {
// src: PC_PDB_2019 0x141492f10
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::decodeNumber)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(long long value) { initBasic(intValue); value_.int_ = value; }
  Value(unsigned long long value) { initBasic(uintValue); value_.uint_ = value; }
  Value(const Value& other);
  Value& operator=(Value other);
  ~Value();
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  bool decodeNumber(Token& token, Value& decoded);
private:
  bool decodeDouble(Token& token, Value& decoded);
};

bool Reader::decodeNumber(Token& token, Value& decoded) {
  Location current = token.start_;
  bool isNegative = *current == '-';
  unsigned long long maxIntegerValue;
  if (isNegative) {
    ++current;
    maxIntegerValue = 0x8000000000000000ULL;
  } else
    maxIntegerValue = 0xffffffffffffffffULL;
  unsigned long long threshold = maxIntegerValue / 10;
  unsigned long long value = 0;
  while (current < token.end_) {
    Char c = *current++;
    if (c < '0' || c > '9')
      return decodeDouble(token, decoded);
    unsigned int digit(c - '0');
    if (value >= threshold) {
      if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10) {
        return decodeDouble(token, decoded);
      }
    }
    value = value * 10 + digit;
  }
  if (isNegative)
    decoded = -(long long)(value);
  else if (value <= (unsigned long long)(0x7fffffff))
    decoded = (long long)(value);
  else
    decoded = value;
  return true;
}
}
}   // namespace f4m_141492f10
