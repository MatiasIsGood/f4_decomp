// src/f4staging/f4blk_141490000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <map>
#include <sstream>
#include <string>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141496090
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace f4m_141496090 {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2 with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    typedef unsigned int ArrayIndex;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CZString
        {
        public:
            enum DuplicationPolicy
            {
                noDuplication = 0,
                duplicate,
                duplicateOnCopy
            };

            CZString(ArrayIndex index) : cstr_(0), index_(index) {}
            CZString(char const* str, unsigned length, DuplicationPolicy allocate) : cstr_(str)
            {
                // allocate != duplicate
                storage_.policy_ = allocate & 0x3;
                storage_.length_ = length & 0x3FFFFFFF;
            }
            CZString(const CZString& other);
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator<(const CZString& other) const
            {
                if (!cstr_)
                    return index_ < other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                unsigned min_len = std::min(this_len, other_len);
                int comp = memcmp(this->cstr_, other.cstr_, min_len);
                if (comp < 0)
                    return true;
                if (comp > 0)
                    return false;
                return (this_len < other_len);
            }

        private:
            struct StringStorage
            {
                unsigned policy_ : 2;
                unsigned length_ : 30;
            };

            const char* cstr_;
            union
            {
                ArrayIndex index_;
                StringStorage storage_;
            };
        };

        typedef std::map<CZString, Value> ObjectValues;

        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        Value(ValueType type = nullValue);
        Value(const Value& other);
        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value const* find(char const* key, char const* end) const;

    private:
        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

namespace Json
{
    // src: PC_PDB_2019 0x141496090
    // Line numbering of the amalgamated source, which the assertion records.
#line 3407 "src\\lib_json\\jsoncpp.cpp"
    Value const* Value::find(char const* key, char const* end) const
    {
        JSON_ASSERT_MESSAGE(type_ == nullValue || type_ == objectValue, "in Json::Value::find(key, end, found): requires objectValue or nullValue");
        if (type_ == nullValue)
            return NULL;
        CZString actualKey(key, static_cast<unsigned>(end - key), CZString::noDuplication);
        ObjectValues::const_iterator it = value_.map_->find(actualKey);
        if (it == value_.map_->end())
            return NULL;
        return &(*it).second;
    }
}
}   // namespace f4m_141496090
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x1414962c0
namespace f4m_1414962c0 {
// src: PC_PDB_2019 0x1414962c0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::get(const std::string&, const Value&))

namespace Json {
class Value {
public:
  ~Value();
  Value(const Value& other);
  Value const* find(char const* key, char const* end) const;
  Value get(char const* key, char const* end, Value const& defaultValue) const;
  Value get(char const* key, Value const& defaultValue) const;
  Value get(std::string const& key, Value const& defaultValue) const;
private:
  void* value_;
  unsigned char type_;
  unsigned char allocated_;
  void* comments_;
};
Value Value::get(std::string const& key, Value const& defaultValue) const { return get(key.data(), key.data() + key.length(), defaultValue); }
}
}   // namespace f4m_1414962c0

// @f4 0x141496320
namespace f4m_141496320 {
struct ScaleformValue;

extern const ScaleformValue* DAT_145adfa90;

const ScaleformValue* FUN_14148b810(const ScaleformValue* array, uint32_t index,
                                   uint32_t indexContext, const ScaleformValue* fallback, uint32_t flags);
void FUN_141489a10(ScaleformValue* result, const ScaleformValue* value);

ScaleformValue* FUN_141496320(const ScaleformValue* array, ScaleformValue* result,
                              uint32_t index, const ScaleformValue* fallback)
{
    const ScaleformValue* value = FUN_14148b810(array, index, index, fallback, 0);
    FUN_141489a10(result, value == DAT_145adfa90 ? fallback : value);
    return result;
}
}   // namespace f4m_141496320

// @f4 0x141496370
namespace f4m_141496370 {
// src: PC_PDB_2019 0x141496370
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::get(key, end, default))

namespace Json {
class Value {
public:
  ~Value();
  Value(const Value& other);
  Value const* find(char const* key, char const* end) const;
  Value get(char const* key, char const* end, Value const& defaultValue) const;
  Value get(char const* key, Value const& defaultValue) const;
  Value get(std::string const& key, Value const& defaultValue) const;
private:
  void* value_;
  unsigned char type_;
  unsigned char allocated_;
  void* comments_;
};
Value Value::get(char const* key, char const* end, Value const& defaultValue) const { Value const* found = find(key, end); return !found ? defaultValue : *found; }
}
}   // namespace f4m_141496370

// @f4 0x1414963b0
namespace f4m_1414963b0 {
// src: PC_PDB_2019 0x1414963b0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::get(const char*, const Value&))

namespace Json {
class Value {
public:
  ~Value();
  Value(const Value& other);
  Value const* find(char const* key, char const* end) const;
  Value get(char const* key, char const* end, Value const& defaultValue) const;
  Value get(char const* key, Value const& defaultValue) const;
  Value get(std::string const& key, Value const& defaultValue) const;
private:
  void* value_;
  unsigned char type_;
  unsigned char allocated_;
  void* comments_;
};
Value Value::get(char const* key, Value const& defaultValue) const { return get(key, key + strlen(key), defaultValue); }
}
}   // namespace f4m_1414963b0

// @f4 0x1414963f0
namespace f4m_1414963f0 {
// src: PC_PDB_2019 0x1414963f0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::getComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  std::string getComment(CommentPlacement placement) const;
  bool hasComment(CommentPlacement placement) const;
private:
  void* value_;
  unsigned char type_;
  unsigned char allocated_;
  char** comments_;
};
bool Value::hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
std::string Value::getComment(CommentPlacement placement) const {
  if (hasComment(placement))
    return comments_[placement];
  return "";
}
}
}   // namespace f4m_1414963f0

// @f4 0x141496480
namespace f4m_141496480 {
void FUN_141496740(void* a, void* result, void* c, void* d, unsigned int e);

// src: reasoned; FUN_141496740 with a zero fifth argument, returning the result pointer it filled. Name unknown.
void* FUN_141496480(void* a, void* result, void* c, void* d)
{
    FUN_141496740(a, result, c, d, 0);
    return result;
}
}   // namespace f4m_141496480
