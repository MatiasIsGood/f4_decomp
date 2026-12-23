// src/f4staging/f4blk_141490000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <deque>
#include <stack>
#include <map>
#include <algorithm>

// @f4 0x14149c030
namespace f4m_14149c030 {
// src: PC_PDB_2019 0x14149c030
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readObject)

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

__declspec(noreturn) void throwRuntimeError(const std::string& msg);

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
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
  std::string asString() const;
  bool isMember(const char* key, const char* end) const { const Value* value = find(key, end); return value != 0; }
  bool isMember(const std::string& key) const { return isMember(key.data(), key.data() + key.length()); }
  const Value* find(const char* key, const char* end) const;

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
  Value& resolveReference(const char* key, const char* end);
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
    reference back() { return *(FUN_141494e10() - 1); }
  };

  bool readObject(Token& tokenStart);
  __declspec(noalias) bool decodeString(Token& token, std::string& decoded);   // Q14: noalias chosen for the bytes
  __declspec(noalias) bool decodeNumber(Token& token, Value& decoded);   // Q14: noalias chosen for the bytes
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

  __declspec(noalias) bool addError(const std::string& message, Token& token, Location extra = 0);   // Q14: noalias chosen for the bytes

  // the inlined copy of addError
  bool addErrorInline(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addErrorInline(message, token);
    return recoverInline(skipUntilToken);
  }

  // the copy that calls recoverFromError out of line
  bool addErrorAndRecoverOutOfLine(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverFromError(skipUntilToken);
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

  std::stack<Value*, Nodes> nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int stackDepth_;
  struct Features {
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
    bool allowSingleQuotes_;
    bool failIfExtra_;
    bool rejectDupKeys_;
    bool allowSpecialFloats_;
    int stackLimit_;
  } features_;
  bool collectComments_;
};

bool OurReader::readObject(Token& tokenStart) {
  Token tokenName;
  std::string name;
  Value init(objectValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  while (readToken(tokenName)) {
    bool initialTokenOk = true;
    while (tokenName.type_ == tokenComment && initialTokenOk)
      initialTokenOk = readToken(tokenName);
    if (!initialTokenOk)
      break;
    if (tokenName.type_ == tokenObjectEnd && name.empty())
      return true;
    name = "";
    if (tokenName.type_ == tokenString) {
      if (!decodeString(tokenName, name))
        return recoverFromError(tokenObjectEnd);
    } else if (tokenName.type_ == tokenNumber && features_.allowNumericKeys_) {
      Value numberName(nullValue);
      if (!decodeNumber(tokenName, numberName))
        return recoverFromError(tokenObjectEnd);
      name = numberName.asString();
    } else {
      break;
    }

    Token colon;
    if (!readToken(colon) || colon.type_ != tokenMemberSeparator) {
      return addErrorAndRecover("Missing ':' after object member name", colon, tokenObjectEnd);
    }
    if (name.length() >= (1U << 30))
      throwRuntimeError("keylength >= 2^30");
    const bool duplicate = features_.rejectDupKeys_ && currentValue().isMember(name);   // Q14: local chosen for the bytes
    if (duplicate) {
      std::string msg = "Duplicate key: '" + name + "'";
      return addErrorAndRecover(msg, tokenName, tokenObjectEnd);
    }
    Value& value = currentValue()[name];
    nodes_.push(&value);
    bool ok = readValue();
    nodes_.pop();
    if (!ok)
      return recoverFromError(tokenObjectEnd);

    Token comma;
    if (!readToken(comma) ||
        (comma.type_ != tokenObjectEnd && comma.type_ != tokenArraySeparator &&
         comma.type_ != tokenComment)) {
      return addErrorAndRecoverOutOfLine("Missing ',' or '}' in object declaration", comma, tokenObjectEnd);
    }
    bool finalizeTokenOk = true;
    while (comma.type_ == tokenComment && finalizeTokenOk)
      finalizeTokenOk = readToken(comma);
    if (comma.type_ == tokenObjectEnd)
      return true;
  }
  return addErrorAndRecoverOutOfLine("Missing '}' or object member name", tokenName, tokenObjectEnd);
}

}
}   // namespace f4m_14149c030

// @f4 0x14149c920
namespace f4m_14149c920 {
// src: PC_PDB_2019 0x14149c920
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readObject)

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
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
  std::string asString() const;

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
  Value& resolveReference(const char* key, const char* end);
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

  bool readObject(Token& tokenStart);
  __declspec(noalias) bool decodeString(Token& token, std::string& decoded);   // Q14: noalias chosen for the bytes
  __declspec(noalias) bool decodeNumber(Token& token, Value& decoded);   // Q14: noalias chosen for the bytes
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

  // the copy that calls recoverFromError out of line
  bool addErrorAndRecoverOutOfLine(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverFromError(skipUntilToken);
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
  struct Features {
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
  } features_;
  bool collectComments_;
};

bool Reader::readObject(Token& tokenStart) {
  Token tokenName;
  std::string name;
  Value init(objectValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  while (readToken(tokenName)) {
    bool initialTokenOk = true;
    while (tokenName.type_ == tokenComment && initialTokenOk)
      initialTokenOk = readToken(tokenName);
    if (!initialTokenOk)
      break;
    if (tokenName.type_ == tokenObjectEnd && name.empty())
      return true;
    name = "";
    if (tokenName.type_ == tokenString) {
      if (!decodeString(tokenName, name))
        return recoverFromError(tokenObjectEnd);
    } else if (tokenName.type_ == tokenNumber && features_.allowNumericKeys_) {
      Value numberName(nullValue);
      if (!decodeNumber(tokenName, numberName))
        return recoverFromError(tokenObjectEnd);
      name = numberName.asString();
    } else {
      break;
    }

    Token colon;
    if (!readToken(colon) || colon.type_ != tokenMemberSeparator) {
      return addErrorAndRecover("Missing ':' after object member name", colon, tokenObjectEnd);
    }
    Value& value = currentValue()[name];
    nodes_.push_back(&value);
    bool ok = readValue();
    nodes_.pop_back();
    if (!ok)
      return recoverFromError(tokenObjectEnd);

    Token comma;
    if (!readToken(comma) ||
        (comma.type_ != tokenObjectEnd && comma.type_ != tokenArraySeparator &&
         comma.type_ != tokenComment)) {
      return addErrorAndRecover("Missing ',' or '}' in object declaration", comma, tokenObjectEnd);
    }
    bool finalizeTokenOk = true;
    while (comma.type_ == tokenComment && finalizeTokenOk)
      finalizeTokenOk = readToken(comma);
    if (comma.type_ == tokenObjectEnd)
      return true;
  }
  return addErrorAndRecoverOutOfLine("Missing '}' or object member name", tokenName, tokenObjectEnd);
}

}
}   // namespace f4m_14149c920
