// src/f4staging/f4blk_141490000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414980b0
namespace f4m_1414980b0 {
bool FUN_141498110(void* value);
bool FUN_1414987e0(void* value);

// src: modding community (jsoncpp Json::Value layout: the type byte at +8)
struct Value_1414980b0 {
    void* value;         // 00
    unsigned char type;  // 08
};

// src: reasoned; true for type 3 (real) or when either test holds (a numeric check). Name unknown.
bool FUN_1414980b0(Value_1414980b0* value)
{
    return value->type == 3 || FUN_141498110(value) || FUN_1414987e0(value);
}
}   // namespace f4m_1414980b0

// @f4 0x141498110
namespace f4m_141498110 {
// src: PC_PDB_2019 0x141498110
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::isInt64)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
typedef long long Int64;
typedef unsigned long long UInt64;
class Value {
public:
  bool isInt() const;
  bool isInt64() const;
  static const Int64 minInt64;
  static const Int64 maxInt64;
private:
  union ValueHolder {
    Int64 int_;
    UInt64 uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
};
const Int64 Value::minInt64 = Int64(~(UInt64(-1) / 2));
const Int64 Value::maxInt64 = Int64(UInt64(-1) / 2);
inline bool IsIntegral(double d) {
  double integral_part;
  return modf(d, &integral_part) == 0.0;
}
bool Value::isInt64() const {
  switch (type_) {
  case intValue:
    return true;
  case uintValue:
    return value_.uint_ <= UInt64(maxInt64);
  case realValue:
    return value_.real_ >= double(minInt64) &&
           value_.real_ < double(maxInt64) && IsIntegral(value_.real_);
  default:
    break;
  }
  return false;
}
}
}   // namespace f4m_141498110

// @f4 0x1414981b0
namespace f4m_1414981b0 {
// src: PC_PDB_2019 0x1414981b0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::isInt)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
typedef long long Int64;
typedef unsigned long long UInt64;
class Value {
public:
  bool isInt() const;
  bool isInt64() const;
private:
  union ValueHolder {
    Int64 int_;
    UInt64 uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
};
static bool IsIntegral(double d) {
  double integral_part;
  return modf(d, &integral_part) == 0.0;
}
bool Value::isInt() const {
  switch (type_) {
  case intValue:
    return value_.int_ >= -2147483647 - 1 && value_.int_ <= 2147483647;
  case uintValue:
    return value_.uint_ <= 2147483647U;
  case realValue:
    return value_.real_ >= -2147483647 - 1 && value_.real_ <= 2147483647 &&
           IsIntegral(value_.real_);
  default:
    break;
  }
  return false;
}
}
}   // namespace f4m_1414981b0

// @f4 0x141498240
namespace f4m_141498240 {
bool FUN_141498110(void* value);
bool FUN_1414987e0(void* value);

// src: reasoned; true when either test (FUN_141498110, then FUN_1414987e0) holds. Name unknown.
bool FUN_141498240(void* value)
{
    return FUN_141498110(value) || FUN_1414987e0(value);
}
}   // namespace f4m_141498240

// @f4 0x141498270
namespace f4m_141498270 {
extern "C" size_t FUN_141496090(const char* arg1, const char* first, const char* last);

struct StringObj
{
    union
    {
        char inline_buf[0x10];
        char* heap_buf;
    };
    size_t length;
    size_t capacity;
};

bool FUN_141498270(const char* arg1, const StringObj* s)
{
    const size_t cap = s->capacity;
    const char* begin = (cap >= 0x10) ? s->heap_buf : s->inline_buf;
    const size_t len = s->length;
    const char* first = (cap >= 0x10) ? s->heap_buf : (const char*)s;
    const char* last = begin + len;
    return FUN_141496090(arg1, first, last) != 0;
}
}   // namespace f4m_141498270

// @f4 0x1414982b0
namespace f4m_1414982b0 {
// FUN_1414982b0: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* FUN_141496090();

bool FUN_1414982b0()
{
    return FUN_141496090() != 0;
}
}   // namespace f4m_1414982b0

// @f4 0x1414982d0
namespace f4m_1414982d0 {
// src: PDB 1.10.155  Json::Value::isMember

namespace Json {

class Value {
public:
    const Value* find(const char* begin, const char* end) const;
    bool isMember(const char* key) const;
};

bool Value::isMember(const char* key) const {
    size_t keyLen = strlen(key);
    const Value* found = find(key, key + keyLen);
    return found != 0;
}

} // namespace Json
}   // namespace f4m_1414982d0

// @f4 0x141498300
namespace f4m_141498300 {
// src: PC_PDB_2019 0x141498300
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (BuiltStyledStreamWriter::isMultineArray)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  unsigned int size() const;
  Value const& operator[](int index) const;
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  bool hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
private:
  void* value_;
  signed char type_;
  char opaque_[7];
  char** comments_;
  char opaque2_[0x10];
};
class StreamWriter {
public:
  virtual ~StreamWriter();
protected:
  std::ostream* sout_;
};
class BuiltStyledStreamWriter : public StreamWriter {
public:
  bool isMultineArray(Value const& value);
private:
  void writeValue(Value const& value);
  bool hasCommentForValue(const Value& value) {
    return value.hasComment(commentBefore) || value.hasComment(commentAfterOnSameLine) || value.hasComment(commentAfter);
  }
  std::vector<std::string> childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  int cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

bool BuiltStyledStreamWriter::isMultineArray(Value const& value) {
  int size = value.size();
  bool isMultiLine = size * 3 >= rightMargin_;
  childValues_.clear();
  for (int index = 0; index < size && !isMultiLine; ++index) {
    Value const& childValue = value[index];
    isMultiLine = ((childValue.isArray() || childValue.isObject()) && childValue.size() > 0);
  }
  if (!isMultiLine) {
    childValues_.reserve(size);
    addChildValues_ = true;
    int lineLength = 4 + (size - 1) * 2;
    for (int index = 0; index < size; ++index) {
      if (hasCommentForValue(value[index])) {
        isMultiLine = true;
      }
      writeValue(value[index]);
      lineLength += static_cast<int>(childValues_[index].length());
    }
    addChildValues_ = false;
    isMultiLine = isMultiLine || lineLength >= rightMargin_;
  }
  return isMultiLine;
}
}
}   // namespace f4m_141498300

// @f4 0x141498470
namespace f4m_141498470 {
// src: PC_PDB_2019 0x141498470
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::isMultineArray)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  unsigned int size() const;
  Value const& operator[](int index) const;
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  bool hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
private:
  void* value_;
  signed char type_;
  char opaque_[7];
  char** comments_;
  char opaque2_[0x10];
};
class StyledStreamWriter {
public:
  bool isMultineArray(Value const& value);
private:
  void writeValue(Value const& value);
  bool hasCommentForValue(const Value& value) {
    return value.hasComment(commentBefore) || value.hasComment(commentAfterOnSameLine) || value.hasComment(commentAfter);
  }
  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
bool StyledStreamWriter::isMultineArray(Value const& value) {
  int size = value.size();
  bool isMultiLine = size * 3 >= rightMargin_;
  childValues_.clear();
  for (int index = 0; index < size && !isMultiLine; ++index) {
    Value const& childValue = value[index];
    isMultiLine = ((childValue.isArray() || childValue.isObject()) && childValue.size() > 0);
  }
  if (!isMultiLine) {
    childValues_.reserve(size);
    addChildValues_ = true;
    int lineLength = 4 + (size - 1) * 2;
    for (int index = 0; index < size; ++index) {
      if (hasCommentForValue(value[index])) {
        isMultiLine = true;
      }
      writeValue(value[index]);
      lineLength += static_cast<int>(childValues_[index].length());
    }
    addChildValues_ = false;
    isMultiLine = isMultiLine || lineLength >= rightMargin_;
  }
  return isMultiLine;
}
}
}   // namespace f4m_141498470

// @f4 0x1414985e0
namespace f4m_1414985e0 {
// src: PC_PDB_2019 0x1414985e0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::isMultineArray)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  unsigned int size() const;
  Value const& operator[](int index) const;
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  bool hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
private:
  void* value_;
  signed char type_;
  char opaque_[7];
  char** comments_;
  char opaque2_[0x10];
};
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  bool isMultineArray(Value const& value);
private:
  void writeValue(Value const& value);
  bool hasCommentForValue(const Value& value) {
    return value.hasComment(commentBefore) || value.hasComment(commentAfterOnSameLine) || value.hasComment(commentAfter);
  }
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};
bool StyledWriter::isMultineArray(Value const& value) {
  int size = value.size();
  bool isMultiLine = size * 3 >= rightMargin_;
  childValues_.clear();
  for (int index = 0; index < size && !isMultiLine; ++index) {
    Value const& childValue = value[index];
    isMultiLine = ((childValue.isArray() || childValue.isObject()) && childValue.size() > 0);
  }
  if (!isMultiLine) {
    childValues_.reserve(size);
    addChildValues_ = true;
    int lineLength = 4 + (size - 1) * 2;
    for (int index = 0; index < size; ++index) {
      if (hasCommentForValue(value[index])) {
        isMultiLine = true;
      }
      writeValue(value[index]);
      lineLength += static_cast<int>(childValues_[index].length());
    }
    addChildValues_ = false;
    isMultiLine = isMultiLine || lineLength >= rightMargin_;
  }
  return isMultiLine;
}
}
}   // namespace f4m_1414985e0

// @f4 0x141498760
namespace f4m_141498760 {
namespace Json
{
    class Value
    {
    public:
        bool FUN_141498110() const;  // isInt64
        bool FUN_1414987e0() const;  // isUInt64

        bool IsIntegral() const { return FUN_141498110() || FUN_1414987e0(); }
        bool IsDouble() const { return type == 3 || IsIntegral(); }
        bool isNumeric() const;

        double value;  // 00
        int8_t type;   // 08
    };

    // src: RTTI (Json::Value from the jsoncpp classes in the executable); isNumeric is the library's name.
    bool Value::isNumeric() const
    {
        return IsIntegral() || IsDouble();
    }
}
}   // namespace f4m_141498760

// @f4 0x1414987e0
namespace f4m_1414987e0 {
struct JsonNumber
{
    enum Type { SignedInteger = 1, UnsignedInteger, Real };

    union
    {
        int64_t signedValue;
        uint64_t unsignedValue;
        double realValue;
    };
    int8_t type;
};

inline bool IsIntegral(double number)
{
    double integerPart;
    return modf(number, &integerPart) == 0.0;
}

bool FUN_1414987e0(const JsonNumber* value)
{
    switch (value->type)
    {
    case JsonNumber::SignedInteger:
        return value->signedValue >= 0;
    case JsonNumber::UnsignedInteger:
        return true;
    case JsonNumber::Real:
        return value->realValue >= 0.0 &&
               value->realValue < 18446744073709551616.0 &&
               IsIntegral(value->realValue);
    default:
        return false;
    }
}
}   // namespace f4m_1414987e0

// @f4 0x141498860
namespace f4m_141498860 {
// src: PC_PDB_2019 0x141498860
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::isUInt)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
typedef long long Int64;
typedef unsigned long long UInt64;
class Value {
public:
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
private:
  union ValueHolder {
    Int64 int_;
    UInt64 uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
};
static bool IsIntegral(double d) {
  double integral_part;
  return modf(d, &integral_part) == 0.0;
}
bool Value::isUInt() const {
  switch (type_) {
  case intValue:
    return value_.int_ >= 0 && UInt64(value_.int_) <= UInt64(0xffffffffU);
  case uintValue:
    return value_.uint_ <= 0xffffffffU;
  case realValue:
    return value_.real_ >= 0 && value_.real_ <= 0xffffffffU &&
           IsIntegral(value_.real_);
  default:
    break;
  }
  return false;
}
}
}   // namespace f4m_141498860

// @f4 0x141498900
namespace f4m_141498900 {
unsigned int FUN_14149fe80(void* object);

// src: reasoned; true when the index is below FUN_14149fe80's count. Name unknown.
bool FUN_141498900(void* object, unsigned int index)
{
    return index < FUN_14149fe80(object);
}
}   // namespace f4m_141498900

// @f4 0x141498a40
namespace f4m_141498a40 {
void* FUN_14148de90(void* object, void* key);

// src: reasoned; stores FUN_14148de90's result in *result and returns result. Name unknown.
void** FUN_141498a40(void* object, void** result, void* key)
{
    *result = FUN_14148de90(object, key);
    return result;
}
}   // namespace f4m_141498a40

// @f4 0x141498a60
namespace f4m_141498a60 {
void* FUN_14148df40(void* object, void* key);

// src: reasoned; stores FUN_14148df40's result in *result and returns result. Name unknown.
void** FUN_141498a60(void* object, void** result, void* key)
{
    *result = FUN_14148df40(object, key);
    return result;
}
}   // namespace f4m_141498a60

// @f4 0x141498a80
namespace f4m_141498a80 {
// src: PC_PDB_2019 0x141498a80
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Path::make)

namespace Json {
class Value {
public:
  Value& operator[](unsigned int index);
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
private:
  friend class Path;
  Value& resolveReference(const char* key, const char* end);
private:
  char opaque_[0x28];
};
class PathArgument {
public:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  std::string key_;
  unsigned int index_;
  Kind kind_;
};
class Path {
public:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;
  Value& make(Value& root) const;
private:
  Args args_;
};

Value& Path::make(Value& root) const {
  Value* node = &root;
  for (Args::const_iterator it = args_.begin(); it != args_.end(); ++it) {
    const PathArgument& arg = *it;
    if (arg.kind_ == PathArgument::kindIndex) {
      node = &((*node)[arg.index_]);
    } else if (arg.kind_ == PathArgument::kindKey) {
      node = &((*node)[arg.key_]);
    }
  }
  return *node;
}
}
}   // namespace f4m_141498a80
