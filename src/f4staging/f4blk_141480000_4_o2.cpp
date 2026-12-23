// src/f4staging/f4blk_141480000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <map>
#include <sstream>
#include <string>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <deque>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <yvals.h>
#include <stddef.h>
#include <stdint.h>
#include <utility>

// @f4 0x1414844d0
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace f4m_1414844d0 {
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
        bool operator<(const Value& other) const;

        ArrayIndex size() const;
        void clear();
        void resize(ArrayIndex newSize);
        Value& operator[](ArrayIndex index);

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

typedef std::_Tree_unchecked_const_iterator<
    std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > >
    ObjectValuesUncheckedIterator;

// src: PC_PDB_2019 0x1414844d0
// std::lexicographical_compare over two Json::Value::ObjectValues, from Json::Value::operator<.
template bool std::_Lexicographical_compare<ObjectValuesUncheckedIterator, ObjectValuesUncheckedIterator>(
    ObjectValuesUncheckedIterator _First1, ObjectValuesUncheckedIterator _Last1,
    ObjectValuesUncheckedIterator _First2, ObjectValuesUncheckedIterator _Last2);
}   // namespace f4m_1414844d0
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x141484820
namespace f4m_141484820 {
namespace Json {

// src: PC_PDB_2019 (jsoncpp)
class OurReader {
public:
    enum TokenType {
        tokenEndOfStream = 0
    };
    typedef const char* Location;

    class Token {
    public:
        TokenType type_;
        Location start_;
        Location end_;
    };

    // The error text: a std::string whose assignment copies the other string's text.
    class Message {
    public:
        Message& operator=(const Message& right)
        {
            if (this != &right)
                FUN_140262680(right, 0, (size_t)-1);
            return *this;
        }
        // src: std::basic_string::assign(const basic_string&, size_type, size_type)
        Message& FUN_140262680(const Message& right, size_t offset, size_t count);

        char* buffer[2];
        size_t size;
        size_t reserved;
    };

    class ErrorInfo {
    public:
        Token token_;
        Message message_;
        Location extra_;
    };
};

}  // namespace Json

// Iterator of a std::deque<Json::OurReader::ErrorInfo>: the checked iterator base and the element index.
class ErrorIterator : public std::_Iterator_base12 {
public:
    // src: std::_Deque_iterator::operator*
    Json::OurReader::ErrorInfo& FUN_14148bad0() const;

    Json::OurReader::ErrorInfo& operator*() const { return FUN_14148bad0(); }
    ErrorIterator& operator++()
    {
        ++_Myoff;
        return *this;
    }
    bool operator!=(const ErrorIterator& right) const { return _Myoff != right._Myoff; }

    size_t _Myoff;
};

// Moves the errors of [first, last) onto dest one by one and returns the end of the copy (std::_Move for
// deque iterators of Json::OurReader::ErrorInfo).
// src: PC_PDB_2019 0x141484820
ErrorIterator FUN_141484820(ErrorIterator first, ErrorIterator last, ErrorIterator dest, std::_Nonscalar_ptr_iterator_tag)
{
    for (; first != last; ++dest, ++first)
        *dest = std::move(*first);
    return dest;
}
}   // namespace f4m_141484820

// @f4 0x141484a60
namespace f4m_141484a60 {
uint8_t * FUN_140262680(uint8_t *, uint8_t *, uint64_t, uint64_t);
uint64_t FUN_14148bb10(int64_t);

uint64_t * FUN_141484a60(uint64_t *a1,int64_t a2,int64_t a3,int64_t *a4)
{
    uint64_t *v1;
    uint64_t *v2;

    if (*(int64_t *)(a2 + 0x10) != *(int64_t *)(a3 + 0x10)) {
        do {
            v1 = (uint64_t *)FUN_14148bb10(a2);
            v2 = (uint64_t *)FUN_14148bb10((int64_t)(a4));
            *v2 = *v1;
            v2[1] = v1[1];
            v2[2] = v1[2];
            if ((uint8_t *)(v2 + 3) != (uint8_t *)(v1 + 3)) {
                FUN_140262680((uint8_t *)(v2 + 3), (uint8_t *)(v1 + 3),0,0xffffffffffffffff);
            }
            v2[7] = v1[7];
            a4[2] = a4[2] + 1;
            *(int64_t *)(a2 + 0x10) = *(int64_t *)(a2 + 0x10) + 1;
        } while (*(int64_t *)(a2 + 0x10) != *(int64_t *)(a3 + 0x10));
    }
    *a1 = 0;
    a1[1] = 0;
    if ((int64_t *)*a4 != (int64_t *)0x0) {
        v1 = *(uint64_t **)*a4;
        if (v1 == (uint64_t *)0x0) {
            {
                std::_Lockit lock(3);
            }
            a1[2] = a4[2];
            return a1;
        }
        *a1 = *v1;
    }
    a1[2] = a4[2];
    return a1;
}
}   // namespace f4m_141484a60

// @f4 0x141484ee0
namespace f4m_141484ee0 {
// Task: reproduce std::_Move_backward for std::deque<Json::Reader::ErrorInfo>.
// src: PDB 1.10.155 (std::_Move_backward<...deque<Json::Reader::ErrorInfo>...>)
//
// Same instantiated element/iterator types as the library text, but the loop
// body is written out and the element fetch goes through the game's own
// out-of-line iterator dereference (FUN_14148bb10) instead of a second local
// instantiation of that member.


namespace Json {

class Reader {
public:
    enum TokenType {
        tokenNone = 0,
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

    struct Token {
        TokenType type_;
        const char* start_;
        const char* end_;
    };

    struct Location {
        Location() : line_(0), column_(0) {}
        Location(int line, int column) : line_(line), column_(column) {}

        int line_;
        int column_;
    };

    struct ErrorInfo {
        Token token_;
        std::string message_;
        Location location_;
    };
};

} // namespace Json

typedef std::deque<Json::Reader::ErrorInfo> ErrorInfoDeque;
typedef ErrorInfoDeque::iterator ErrorInfoIterator;

// src: PDB 1.10.155 (std::_Deque_iterator<...>::operator*)
extern Json::Reader::ErrorInfo& FUN_14148bb10(const ErrorInfoIterator& _Iter);

ErrorInfoIterator FUN_141484ee0(ErrorInfoIterator _First, ErrorInfoIterator _Last, ErrorInfoIterator _Dest) {
    while (!(_First == _Last)) {
        --_Last;
        Json::Reader::ErrorInfo& source = FUN_14148bb10(_Last);
        --_Dest;
        Json::Reader::ErrorInfo& target = FUN_14148bb10(_Dest);
        target = source;
    }
    return _Dest;
}
}   // namespace f4m_141484ee0
