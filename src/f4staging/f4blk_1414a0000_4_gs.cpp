// src/f4staging/f4blk_1414a0000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a4520
namespace f4m_1414a4520 {
// src: PC_PDB_2019 0x1414a4520
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (FastWriter::writeValue)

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

class Value;
extern const Value& DAT_145adfa90;

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  const char* asCString() const;
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return DAT_145adfa90;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);
std::string valueToQuotedStringN(const char* value, unsigned int length);

class FastWriter {
public:
  virtual ~FastWriter();
  void writeValue(const Value& value);

private:
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};

void FastWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    if (!dropNullPlaceholders_)
      document_ += "null";
    break;
  case intValue:
    document_ += valueToString(value.asInt64());
    break;
  case uintValue:
    document_ += valueToString(value.asUInt64());
    break;
  case realValue:
    document_ += valueToString(value.asDouble());
    break;
  case stringValue:
    document_ += valueToQuotedString(value.asCString());
    break;
  case booleanValue:
    document_ += valueToString(value.asBool());
    break;
  case arrayValue: {
    document_ += '[';
    int size = value.size();
    for (int index = 0; index < size; ++index) {
      if (index > 0)
        document_ += ',';
      writeValue(value[index]);
    }
    document_ += ']';
  } break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    document_ += '{';
    for (Value::Members::iterator it = members.begin(); it != members.end(); ++it) {
      const std::string& name = *it;
      if (it != members.begin())
        document_ += ',';
      document_ += valueToQuotedStringN(name.data(), static_cast<unsigned>(name.length()));
      document_ += yamlCompatiblityEnabled_ ? ": " : ":";
      writeValue(value[name]);
    }
    document_ += '}';
  } break;
  }
}

}
}   // namespace f4m_1414a4520

// @f4 0x1414a4ca0
namespace f4m_1414a4ca0 {
// src: PC_PDB_2019 0x1414a4ca0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::writeValue)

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

class Value;
extern const Value& DAT_145adfa90;

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  const char* asCString() const;
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return DAT_145adfa90;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);

class StyledStreamWriter {
public:
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent() { *document_ << '\n' << indentString_; }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *document_ << value;
  }
  void writeWithIndent(const std::string& value) {
    if (!indented_)
      writeIndent();
    *document_ << value;
    indented_ = false;
  }

  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void StyledStreamWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    pushValue("null");
    break;
  case intValue:
    pushValue(valueToString(value.asInt64()));
    break;
  case uintValue:
    pushValue(valueToString(value.asUInt64()));
    break;
  case realValue:
    pushValue(valueToString(value.asDouble()));
    break;
  case stringValue:
    pushValue(valueToQuotedString(value.asCString()));
    break;
  case booleanValue:
    pushValue(valueToString(value.asBool()));
    break;
  case arrayValue:
    writeArrayValue(value);
    break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    if (members.empty())
      pushValue("{}");
    else {
      writeWithIndent("{");
      indent();
      Value::Members::iterator it = members.begin();
      for (;;) {
        const std::string& name = *it;
        const Value& childValue = value[name];
        writeCommentBeforeValue(childValue);
        writeWithIndent(valueToQuotedString(name.c_str()));
        *document_ << " : ";
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *document_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("}");
    }
  } break;
  }
}

}
}   // namespace f4m_1414a4ca0
