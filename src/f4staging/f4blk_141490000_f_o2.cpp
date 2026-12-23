// src/f4staging/f4blk_141490000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <map>
#include <sstream>
#include <string>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x14149f0b0
namespace f4m_14149f0b0 {
// VS2012 std::string layout.
struct PathString
{
	const char* begin() const { return c_str(); }
	const char* end() const { const char* p = c_str(); uint64_t n = size; return p + n; }
	const char* c_str() const { return 16 <= reserved ? data.ptr : data.buffer; }

	union
	{
		char  buffer[16];
		char* ptr;
	} data;             // 00
	uint64_t size;      // 10
	uint64_t reserved;  // 18
};

struct PathStep
{
	PathString key;    // 00
	uint32_t   index;  // 20
	uint32_t   kind;   // 24 (1 = array index, 2 = member name)
};

struct JsonValue
{
	void FUN_14149fe80();                                             // convert to an array
	JsonValue* FUN_14148b810(uint32_t a_index);                       // element (created on demand)
	JsonValue* FUN_141496090(const char* a_begin, const char* a_end);  // member by name

	uint64_t unk00;  // 00
	uint8_t  type;   // 08
};

extern JsonValue* DAT_145adfa90;  // the shared null value

// src: reasoned - follows the path from a_value, returning the null value when a member is missing.
struct JsonPath
{
	JsonValue* FUN_14149f0b0(JsonValue* a_value) const;

	PathStep* first;  // 00
	PathStep* last;   // 08
};

JsonValue* JsonPath::FUN_14149f0b0(JsonValue* a_value) const
{
	for (PathStep* step = first; step != last; ++step) {
		if (step->kind == 1) {
			if (a_value->type == 6)
				a_value->FUN_14149fe80();
			a_value = a_value->FUN_14148b810(step->index);
		} else if (step->kind == 2) {
			a_value = a_value->FUN_141496090(step->key.c_str(), step->key.end());
			if (!a_value)
				a_value = DAT_145adfa90;
		}
	}
	return a_value;
}
}   // namespace f4m_14149f0b0

// @f4 0x14149f160
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace f4m_14149f160 {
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

    char* FUN_141494c60(const char* value, size_t length);

    // duplicateStringValue
    static inline char* duplicateStringValue(const char* value, size_t length)
    {
        return FUN_141494c60(value, length);
    }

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
                storage_.policy_ = static_cast<DuplicationPolicy>(allocate & 0x3);
                storage_.length_ = length & 0x3FFFFFFF;
            }
            CZString(const CZString& other)
                : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                            ? duplicateStringValue(other.cstr_, other.storage_.length_)
                            : other.cstr_)
            {
                storage_.policy_ = (other.cstr_
                    ? (static_cast<DuplicationPolicy>(other.storage_.policy_) == noDuplication ? noDuplication : duplicate)
                    : static_cast<DuplicationPolicy>(other.storage_.policy_));
                storage_.length_ = other.storage_.length_;
            }
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator==(const CZString& other) const
            {
                if (!cstr_)
                    return index_ == other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                if (this_len != other_len)
                    return false;
                int comp = memcmp(this->cstr_, other.cstr_, this_len);
                return comp == 0;
            }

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
                DuplicationPolicy policy_ : 2;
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

        Value(ValueType type = nullValue)
        {
            initBasic(type);
            switch (type)
            {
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
            default:
                assert(false);
            }
        }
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

        Value& operator=(Value other);

        Value& resolveReference(const char* key);
        Value& resolveReference(const char* key, const char* end);

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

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

// Value::nullRef
extern const Json::Value& DAT_145adfa90;

namespace Json
{
    // src: PC_PDB_2019 0x14149f160
    // Line numbering of the amalgamated source, which the assertion records.
#line 3380 "src\\lib_json\\jsoncpp.cpp"
    // @param key is not null-terminated.
    Value& Value::resolveReference(char const* key, char const* end)
    {
        JSON_ASSERT_MESSAGE(type_ == nullValue || type_ == objectValue, "in Json::Value::resolveReference(key, end): requires objectValue");
        if (type_ == nullValue)
            *this = Value(objectValue);
        CZString actualKey(key, static_cast<unsigned>(end - key), CZString::duplicateOnCopy);
        ObjectValues::iterator it = value_.map_->lower_bound(actualKey);
        if (it != value_.map_->end() && (*it).first == actualKey)
            return (*it).second;

        ObjectValues::value_type defaultValue(actualKey, DAT_145adfa90);
        it = value_.map_->insert(it, defaultValue);
        Value& value = (*it).second;
        return value;
    }
}
}   // namespace f4m_14149f160
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x14149f430
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace f4m_14149f430 {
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

    char* FUN_141494c60(const char* value, size_t length);

    // duplicateStringValue
    static inline char* duplicateStringValue(const char* value, size_t length)
    {
        return FUN_141494c60(value, length);
    }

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
                storage_.policy_ = static_cast<DuplicationPolicy>(allocate & 0x3);
                storage_.length_ = length & 0x3FFFFFFF;
            }
            CZString(const CZString& other)
                : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                            ? duplicateStringValue(other.cstr_, other.storage_.length_)
                            : other.cstr_)
            {
                storage_.policy_ = (other.cstr_
                    ? (static_cast<DuplicationPolicy>(other.storage_.policy_) == noDuplication ? noDuplication : duplicate)
                    : static_cast<DuplicationPolicy>(other.storage_.policy_));
                storage_.length_ = other.storage_.length_;
            }
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator==(const CZString& other) const
            {
                if (!cstr_)
                    return index_ == other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                if (this_len != other_len)
                    return false;
                int comp = memcmp(this->cstr_, other.cstr_, this_len);
                return comp == 0;
            }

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
                DuplicationPolicy policy_ : 2;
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

        Value(ValueType type = nullValue)
        {
            initBasic(type);
            switch (type)
            {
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
            default:
                assert(false);
            }
        }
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

        Value& operator=(Value other);

        Value& resolveReference(const char* key);
        Value& resolveReference(const char* key, const char* end);

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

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

// Value::nullRef
extern const Json::Value& DAT_145adfa90;

namespace Json
{
    // src: PC_PDB_2019 0x14149f430
    // Line numbering of the amalgamated source, which the assertion records.
#line 3360 "src\\lib_json\\jsoncpp.cpp"
    // @param key is null-terminated.
    Value& Value::resolveReference(const char* key)
    {
        JSON_ASSERT_MESSAGE(type_ == nullValue || type_ == objectValue, "in Json::Value::resolveReference(): requires objectValue");
        if (type_ == nullValue)
            *this = Value(objectValue);
        CZString actualKey(key, static_cast<unsigned>(strlen(key)), CZString::noDuplication); // NOTE!
        ObjectValues::iterator it = value_.map_->lower_bound(actualKey);
        if (it != value_.map_->end() && (*it).first == actualKey)
            return (*it).second;

        ObjectValues::value_type defaultValue(actualKey, DAT_145adfa90);
        it = value_.map_->insert(it, defaultValue);
        Value& value = (*it).second;
        return value;
    }
}
}   // namespace f4m_14149f430
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x14149f740
namespace f4m_14149f740 {
extern const wchar_t DAT_142db8898[];
extern const wchar_t DAT_142db8e90[];
extern const wchar_t DAT_142db8db0[];
char* FUN_141494c60(const char*, size_t);
namespace Json {
class Value {
    struct CommentInfo {
        char* comment_;
        void setComment(const char* text, size_t len);
    };
};

// src: PC_PDB_2019 0x14149f740
void Value::CommentInfo::setComment(const char* text, size_t len) {
    if (comment_) {
        free(comment_);
        comment_ = 0;
    }
    if (!text)
        _wassert(DAT_142db8e90, DAT_142db8898, 2602);
    if (!(text[0] == '\0' || text[0] == '/')) {
        std::ostringstream oss;
        oss << "in Json::Value::setComment(): Comments must start with /";
        _wassert(DAT_142db8db0, DAT_142db8898, 2605);
        abort();
    }
    comment_ = FUN_141494c60(text, len);
}
}
}   // namespace f4m_14149f740

// @f4 0x14149f8c0
namespace f4m_14149f8c0 {
// jsoncpp (public domain / MIT), the amalgamated jsoncpp.cpp the game links.  src: PC_PDB_2019 (Json::Value layout)
namespace Json {

typedef int64_t LargestInt;
typedef uint64_t LargestUInt;
typedef unsigned int ArrayIndex;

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

enum CommentPlacement {
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

char* FUN_141494ae0(const char* value, unsigned int length);   // duplicateAndPrefixStringValue

static inline void decodePrefixedString(bool isPrefixed, char const* prefixed, unsigned* length, char const** value)
{
    if (!isPrefixed) {
        *length = static_cast<unsigned>(strlen(prefixed));
        *value = prefixed;
    } else {
        *length = *reinterpret_cast<unsigned const*>(prefixed);
        *value = prefixed + sizeof(unsigned);
    }
}

class Value {
public:
    class CZString {
    public:
        bool operator<(CZString const& other) const;

    private:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        char const* cstr_;
        union {
            ArrayIndex index_;
            StringStorage storage_;
        };
    };

    typedef std::map<CZString, Value> ObjectValues;

    void setComment(const char* comment, size_t len, CommentPlacement placement);

private:
    struct CommentInfo {
        CommentInfo();
        ~CommentInfo();

        void setComment(const char* text, size_t len);

        char* comment_;
    };

    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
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

// src: PC_PDB_2019 0x14149f8c0
void Value::setComment(const char* comment, size_t len, CommentPlacement placement)
{
    if (!comments_)
        comments_ = new CommentInfo[numberOfCommentPlacement];
    if ((len > 0) && (comment[len - 1] == '\n')) {
        // Always discard trailing newline, to aid indentation.
        len -= 1;
    }
    comments_[placement].setComment(comment, len);
}

}  // namespace Json
}   // namespace f4m_14149f8c0

// @f4 0x14149fe80
namespace f4m_14149fe80 {
// src: PC_PDB_2019 0x14149fe80
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::size)

extern wchar_t DAT_142db8898[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
    unsigned int index() const { return index_; }
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  unsigned int size() const;
private:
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
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
extern wchar_t DAT_142db8ee8[];
unsigned int Value::size() const {
  switch (type_) {
  case nullValue:
  case intValue:
  case uintValue:
  case realValue:
  case booleanValue:
  case stringValue:
    return 0;
  case arrayValue:
    if (!value_.map_->empty()) {
      ObjectValues::const_iterator itLast = value_.map_->end();
      --itLast;
      return (*itLast).first.index() + 1;
    }
    return 0;
  case objectValue:
    return unsigned int(value_.map_->size());
  }
  if (!(false)) DAT_142c17b18(DAT_142db8ee8, DAT_142db8898, 3259);
  return 0;
}
}
}   // namespace f4m_14149fe80

// @f4 0x14149ff60
namespace f4m_14149ff60 {
// src: PC_PDB_2019 0x14149ff60
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::skipCommentTokens, readToken inlined)

extern const char DAT_142c4c193[];
extern const char DAT_142c4c197[];
extern const char DAT_142db888f[];

namespace Json {
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType {
    tokenEndOfStream = 0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString,
    tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  void skipCommentTokens(Token& token);
private:
  bool readToken(Token& token);
  bool readComment();
  void readNumber();
  bool readString();
  bool readStringSingleQuote();
  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }
  bool match(Location pattern, int patternLength) {
    if (end_ - current_ < patternLength)
      return false;
    int index = patternLength;
    while (index--)
      if (current_[index] != pattern[index + 1])
        return false;
    current_ += patternLength;
    return true;
  }
  Char getNextChar() {
    if (current_ == end_)
      return 0;
    return *current_++;
  }
  char unused_[0x78];
  Location end_;
  Location current_;
  char unused2_[0x34];
  bool allowComments_;
  char unused3_[3];
  bool allowSingleQuotes_;
};

inline bool OurReader::readToken(Token& token) {
  skipSpaces();
  token.start_ = current_;
  Char c = getNextChar();
  bool ok = true;
  switch (c) {
  case '{':
    token.type_ = tokenObjectBegin;
    break;
  case '}':
    token.type_ = tokenObjectEnd;
    break;
  case '[':
    token.type_ = tokenArrayBegin;
    break;
  case ']':
    token.type_ = tokenArrayEnd;
    break;
  case '"':
    token.type_ = tokenString;
    ok = readString();
    break;
  case '\x27':
    if (allowSingleQuotes_) {
      token.type_ = tokenString;
      ok = readStringSingleQuote();
      break;
    }
  case '/':
    token.type_ = tokenComment;
    ok = readComment();
    break;
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
  case '-':
    token.type_ = tokenNumber;
    readNumber();
    break;
  case 't':
    token.type_ = tokenTrue;
    ok = match(DAT_142c4c193, 3);
    break;
  case 'f':
    token.type_ = tokenFalse;
    ok = match(DAT_142c4c197, 4);
    break;
  case 'n':
    token.type_ = tokenNull;
    ok = match(DAT_142db888f, 3);
    break;
  case ',':
    token.type_ = tokenArraySeparator;
    break;
  case ':':
    token.type_ = tokenMemberSeparator;
    break;
  case 0:
    token.type_ = tokenEndOfStream;
    break;
  default:
    ok = false;
    break;
  }
  if (!ok)
    token.type_ = tokenError;
  token.end_ = current_;
  return true;
}

void OurReader::skipCommentTokens(Token& token) {
  if (allowComments_) {
    do {
      readToken(token);
    } while (token.type_ == tokenComment);
  } else {
    readToken(token);
  }
}
}
}   // namespace f4m_14149ff60
