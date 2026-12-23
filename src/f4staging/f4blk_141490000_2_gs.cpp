// src/f4staging/f4blk_141490000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <map>
#include <stack>
#include <deque>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141492300
namespace f4m_141492300 {
// src: PC_PDB_2019 0x141492300
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::decodeDouble)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
  }
  ~Value() {
    switch (type_) {
    case stringValue:
      if (allocated_)
        free(value_.string_);
      break;
    case arrayValue:
    case objectValue:
      delete value_.map_;
      break;
    default:
      break;
    }
    if (comments_)
      delete[] comments_;
  }
  Value(const Value& other);
  Value& operator=(Value other);
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

struct OurFeatures {
  bool allowComments_;
  bool strictRoot_;
  bool allowDroppedNullPlaceholders_;
  bool allowNumericKeys_;
  bool allowSingleQuotes_;
  bool failIfExtra_;
  bool rejectDupKeys_;
  bool allowSpecialFloats_;
  int stackLimit_;
};

class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  bool decodeDouble(Token& token, Value& decoded);
private:
  bool addError(const std::string& message, Token& token, Location extra = 0);
  std::stack<Value*> nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int stackDepth_;
  const OurFeatures features_;
  bool collectComments_;
};

inline bool OurReader::addError(const std::string& message, Token& token, Location extra) {
  ErrorInfo info;
  info.token_ = token;
  info.message_ = message;
  info.extra_ = extra;
  errors_.push_back(info);
  return false;
}

bool OurReader::decodeDouble(Token& token, Value& decoded) {
  double value = 0;
  const int bufferSize = 32;
  int count;
  int length = int(token.end_ - token.start_);

  if (length < 0) {
    return addError("Unable to parse token length", token);
  }

  char format[] = "%lf";

  if (length <= bufferSize) {
    Char buffer[bufferSize + 1];
    memcpy(buffer, token.start_, length);
    buffer[length] = 0;
    count = sscanf(buffer, format, &value);
  } else {
    std::string buffer(token.start_, token.end_);
    count = sscanf(buffer.c_str(), format, &value);
  }

  if (count != 1)
    return addError("'" + std::string(token.start_, token.end_) +
                        "' is not a number.",
                    token);
  decoded = value;
  return true;
}
}
}   // namespace f4m_141492300

// @f4 0x141492780
namespace f4m_141492780 {
// src: PC_PDB_2019 0x141492780
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::decodeDouble(Token&, Value&))

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
  }
  Value(const Value& other);
  Value& operator=(Value other);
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
    bool bool_;
    char* string_;
    void* map_;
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
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  bool decodeDouble(Token& token, Value& decoded);
private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }
  std::stack<Value*> nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int features_;
  bool collectComments_;
};

bool Reader::decodeDouble(Token& token, Value& decoded) {
  double value = 0;
  const int bufferSize = 32;
  int count;
  int length = int(token.end_ - token.start_);

  if (length < 0) {
    return addError("Unable to parse token length", token);
  }

  char format[] = "%lf";

  if (length <= bufferSize) {
    Char buffer[bufferSize + 1];
    memcpy(buffer, token.start_, length);
    buffer[length] = 0;
    count = sscanf(buffer, format, &value);
  } else {
    std::string buffer(token.start_, token.end_);
    count = sscanf(buffer.c_str(), format, &value);
  }

  if (count != 1)
    return addError("'" + std::string(token.start_, token.end_) +
                        "' is not a number.",
                    token);
  decoded = value;
  return true;
}
}
}   // namespace f4m_141492780
