// src/f4staging/f4blk_141490000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <deque>
#include <map>
#include <algorithm>

// @f4 0x14149b190
namespace f4m_14149b190 {
// src: PC_PDB_2019 0x14149b190
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readArray)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value {
public:
  class CZString {
  public:
    CZString(const CZString& other);
    ~CZString();
    bool operator<(const CZString& other) const;
  private:
    char const* cstr_;
    unsigned index_;
  };
  typedef std::map<CZString, Value> ObjectValues;

  __forceinline Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    }
  }
  __declspec(noalias) ~Value();   // Q14: noalias chosen for the bytes
  Value& operator[](int index);

  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2 & 0x1;
  }
  void setOffsetStart(size_t start) { start_ = start; }

private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }

  union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;

  class Token;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

public:
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // the deque's end() is folded with another instantiation: named by its address
  class Nodes : public std::deque<Value*> {
  public:
    iterator FUN_141494e10();
    Value* top() { return *(FUN_141494e10() - 1); }
  };

  bool readArray(Token& tokenStart);
  __declspec(noalias) bool readToken(Token& token);   // Q14: noalias chosen for the bytes
  bool readValue();
  bool recoverFromError(TokenType skipUntilToken);

  // the inlined copy of recoverFromError in the error path
  __forceinline bool recoverInline(TokenType skipUntilToken) {
    int errorCount = int(errors_.size());
    Token skip;
    for (;;) {
      if (!readToken(skip))
        errors_.resize(errorCount);
      if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
        break;
    }
    errors_.resize(errorCount);
    return false;
  }

  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverInline(skipUntilToken);
  }

  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }

  Value& currentValue() { return *(nodes_.top()); }

  Nodes nodes_;
  std::deque<ErrorInfo> errors_;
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

bool OurReader::readArray(Token& tokenStart) {
  Value init(arrayValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  skipSpaces();
  if (*current_ == ']') {
    Token endArray;
    readToken(endArray);
    return true;
  }
  int index = 0;
  for (;;) {
    Value& value = currentValue()[index++];
    nodes_.push_back(&value);
    bool ok = readValue();
    nodes_.pop_back();
    if (!ok)
      return recoverFromError(tokenArrayEnd);

    Token token;
    ok = readToken(token);
    while (token.type_ == tokenComment && ok) {
      ok = readToken(token);
    }
    bool badTokenType = (token.type_ != tokenArraySeparator && token.type_ != tokenArrayEnd);
    if (!ok || badTokenType) {
      return addErrorAndRecover("Missing ',' or ']' in array declaration", token, tokenArrayEnd);
    }
    if (token.type_ == tokenArrayEnd)
      break;
  }
  return true;
}

}
}   // namespace f4m_14149b190

// @f4 0x14149b620
namespace f4m_14149b620 {
// src: PC_PDB_2019 0x14149b620
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readArray)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value {
public:
  class CZString {
  public:
    CZString(const CZString& other);
    ~CZString();
    bool operator<(const CZString& other) const;
  private:
    char const* cstr_;
    unsigned index_;
  };
  typedef std::map<CZString, Value> ObjectValues;

  __forceinline Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    }
  }
  __declspec(noalias) ~Value();   // Q14: noalias chosen for the bytes
  Value& operator[](int index);

  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2 & 0x1;
  }
  void setOffsetStart(size_t start) { start_ = start; }

private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }

  union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

class Reader {
public:
  typedef char Char;
  typedef const Char* Location;

  class Token;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

public:
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // the deque's end() is folded with another instantiation: named by its address
  class Nodes : public std::deque<Value*> {
  public:
    iterator FUN_141494e10();
    Value* top() { return *(FUN_141494e10() - 1); }
  };

  bool readArray(Token& tokenStart);
  __declspec(noalias) bool readToken(Token& token);   // Q14: noalias chosen for the bytes
  bool readValue();
  bool recoverFromError(TokenType skipUntilToken);

  // the inlined copy of recoverFromError in the error path
  __forceinline bool recoverInline(TokenType skipUntilToken) {
    int errorCount = int(errors_.size());
    Token skip;
    for (;;) {
      if (!readToken(skip))
        errors_.resize(errorCount);
      if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
        break;
    }
    errors_.resize(errorCount);
    return false;
  }

  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverInline(skipUntilToken);
  }

  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }

  Value& currentValue() { return *(nodes_.top()); }

  Nodes nodes_;
  std::deque<ErrorInfo> errors_;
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

bool Reader::readArray(Token& tokenStart) {
  Value init(arrayValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  skipSpaces();
  if (*current_ == ']') {
    Token endArray;
    readToken(endArray);
    return true;
  }
  int index = 0;
  for (;;) {
    Value& value = currentValue()[index++];
    nodes_.push_back(&value);
    bool ok = readValue();
    nodes_.pop_back();
    if (!ok)
      return recoverFromError(tokenArrayEnd);

    Token token;
    ok = readToken(token);
    while (token.type_ == tokenComment && ok) {
      ok = readToken(token);
    }
    bool badTokenType = (token.type_ != tokenArraySeparator && token.type_ != tokenArrayEnd);
    if (!ok || badTokenType) {
      return addErrorAndRecover("Missing ',' or ']' in array declaration", token, tokenArrayEnd);
    }
    if (token.type_ == tokenArrayEnd)
      break;
  }
  return true;
}

}
}   // namespace f4m_14149b620
