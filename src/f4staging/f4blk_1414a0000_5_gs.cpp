// src/f4staging/f4blk_1414a0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>

// @f4 0x1414a5220
namespace f4m_1414a5220 {
// src: PC_PDB_2019 0x1414a5220
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::writeValue)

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

inline void decodePrefixedString(bool isPrefixed, const char* prefixed, unsigned* length, const char** value) {
  if (!isPrefixed) {
    *length = static_cast<unsigned>(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<const unsigned*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  bool getString(const char** str, const char** cend) const {
    if (type_ != stringValue)
      return false;
    if (value_.string_ == 0)
      return false;
    unsigned length;
    decodePrefixedString(this->allocated_, this->value_.string_, &length, str);
    *cend = *str + length;
    return true;
  }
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
    char* string_;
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

class StyledWriter {
public:
  virtual ~StyledWriter();

private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent();
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      document_ += value;
  }
  void writeWithIndent(const std::string& value) {
    writeIndent();
    document_ += value;
  }

  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

void StyledWriter::writeValue(const Value& value) {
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
  case stringValue: {
    const char* str;
    const char* end;
    bool ok = value.getString(&str, &end);
    if (ok)
      pushValue(valueToQuotedStringN(str, static_cast<unsigned>(end - str)));
    else
      pushValue("");
    break;
  }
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
        document_ += " : ";
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        document_ += ',';
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("}");
    }
  } break;
  }
}

}
}   // namespace f4m_1414a5220
