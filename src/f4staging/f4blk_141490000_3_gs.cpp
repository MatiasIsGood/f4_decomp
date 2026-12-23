// src/f4staging/f4blk_141490000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <deque>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stack>

// @f4 0x141493070
namespace f4m_141493070 {
// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this function and its callees use.
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

namespace Json
{
    typedef char Char;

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

    char* FUN_141494ae0(const char* value, unsigned int length);

    // duplicateAndPrefixStringValue
    static inline char* duplicateAndPrefixStringValue(const char* value, unsigned int length)
    {
        return FUN_141494ae0(value, length);
    }

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        class ObjectValues
        {
        public:
            ~ObjectValues();
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
        }

        Value(const std::string& value)
        {
            initBasic(stringValue, true);
            value_.string_ = duplicateAndPrefixStringValue(value.data(), static_cast<unsigned>(value.length()));
        }

        Value(double value)
        {
            initBasic(realValue);
            value_.real_ = value;
        }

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

        Value& operator=(Value other)
        {
            swap(other);
            return *this;
        }

        void swap(Value& other)
        {
            swapPayload(other);
            std::swap(comments_, other.comments_);
            std::swap(start_, other.start_);
            std::swap(limit_, other.limit_);
        }

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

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

    // std::stack<Value*> over std::deque<Value*>. The deque's end() was folded with an
    // identical instantiation, so it is reached through its address placeholder.
    class ValueStack : public std::deque<Value*>
    {
    public:
        iterator FUN_141494e10();

        Value*& top() { return *(FUN_141494e10() - 1); }
    };

    class OurReader
    {
    public:
        typedef const Char* Location;

        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

    private:
        bool decodeDouble(Token& token);

        bool decodeDouble(Token& token, Value& decoded)
        {
            double value = 0;
            const int bufferSize = 32;
            int count;
            ptrdiff_t const length = token.end_ - token.start_;

            // Sanity check to avoid buffer overflow exploits.
            if (length < 0)
            {
                return addError("Unable to parse token length", token);
            }
            size_t const ulength = static_cast<size_t>(length);

            // Avoid using a string constant for the format control string given to sscanf.
            char format[] = "%lf";

            if (length <= bufferSize)
            {
                Char buffer[bufferSize + 1];
                memcpy(buffer, token.start_, ulength);
                buffer[length] = 0;
                count = sscanf(buffer, format, &value);
            }
            else
            {
                std::string buffer(token.start_, token.end_);
                count = sscanf(buffer.c_str(), format, &value);
            }

            if (count != 1)
                return addError("'" + std::string(token.start_, token.end_) + "' is not a number.", token);
            decoded = value;
            return true;
        }

        bool decodeString(Token& token);
        bool decodeString(Token& token, std::string& decoded);

        bool addError(const std::string& message, Token& token, Location extra = 0);

        Value& currentValue() { return *(nodes_.top()); }

        ValueStack nodes_;
        std::deque<ErrorInfo> errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141493070
    bool OurReader::decodeString(Token& token)
    {
        std::string decoded_string;
        if (!decodeString(token, decoded_string))
            return false;
        Value decoded(decoded_string);
        currentValue().swapPayload(decoded);
        currentValue().setOffsetStart(token.start_ - begin_);
        currentValue().setOffsetLimit(token.end_ - begin_);
        return true;
    }
}
}   // namespace f4m_141493070

// @f4 0x1414932a0
namespace f4m_1414932a0 {
void FreeDefaultAlignedAllocation(void* memory);
void* AllocateDefaultAlignedBytes(size_t size);

// The engine routes the global new and delete through its own heap.
inline void* __cdecl operator new(size_t size)
{
    return AllocateDefaultAlignedBytes(size);
}

inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the reader parts this function uses.
namespace Json
{
    typedef char Char;
    class Value;

    /// Converts a unicode code-point to UTF-8 (codePointToUTF8, a static helper of the reader part).
    std::string FUN_1414918a0(unsigned int cp);

    class OurReader
    {
    public:
        typedef const Char* Location;

    private:
        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        bool decodeString(Token& token, std::string& decoded);

        bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (!decodeUnicodeEscapeSequence(token, current, end, unicode))
                return false;
            if (unicode >= 0xD800 && unicode <= 0xDBFF)
            {
                // surrogate pairs
                if (end - current < 6)
                    return addError("additional six characters expected to parse unicode surrogate pair.", token, current);
                unsigned int surrogatePair;
                if (*(current++) == '\\' && *(current++) == 'u')
                {
                    if (decodeUnicodeEscapeSequence(token, current, end, surrogatePair))
                    {
                        unicode = 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
                    }
                    else
                        return false;
                }
                else
                    return addError("expecting another \\u token to begin the second half of a unicode surrogate pair", token, current);
            }
            return true;
        }

        bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (end - current < 4)
                return addError("Bad unicode escape sequence in string: four digits expected.", token, current);
            unicode = 0;
            for (int index = 0; index < 4; ++index)
            {
                Char c = *current++;
                unicode *= 16;
                if (c >= '0' && c <= '9')
                    unicode += c - '0';
                else if (c >= 'a' && c <= 'f')
                    unicode += c - 'a' + 10;
                else if (c >= 'A' && c <= 'F')
                    unicode += c - 'A' + 10;
                else
                    return addError("Bad unicode escape sequence in string: hexadecimal digit expected.", token, current);
            }
            return true;
        }

        bool addError(const std::string& message, Token& token, Location extra = 0)
        {
            ErrorInfo info;
            info.token_ = token;
            info.message_ = message;
            info.extra_ = extra;
            errors_.push_back(info);
            return false;
        }

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x1414932a0
    bool OurReader::decodeString(Token& token, std::string& decoded)
    {
        decoded.reserve(token.end_ - token.start_ - 2);
        Location current = token.start_ + 1; // skip '"'
        Location end = token.end_ - 1;       // do not include '"'
        while (current != end)
        {
            Char c = *current++;
            if (c == '"')
                break;
            else if (c == '\\')
            {
                if (current == end)
                    return addError("Empty escape sequence in string", token, current);
                Char escape = *current++;
                switch (escape)
                {
                case '"':
                    decoded += '"';
                    break;
                case '/':
                    decoded += '/';
                    break;
                case '\\':
                    decoded += '\\';
                    break;
                case 'b':
                    decoded += '\b';
                    break;
                case 'f':
                    decoded += '\f';
                    break;
                case 'n':
                    decoded += '\n';
                    break;
                case 'r':
                    decoded += '\r';
                    break;
                case 't':
                    decoded += '\t';
                    break;
                case 'u':
                {
                    unsigned int unicode;
                    if (!decodeUnicodeCodePoint(token, current, end, unicode))
                        return false;
                    decoded += FUN_1414918a0(unicode);
                }
                break;
                default:
                    return addError("Bad escape sequence in string", token, current);
                }
            }
            else
            {
                decoded += c;
            }
        }
        return true;
    }
}
}   // namespace f4m_1414932a0

// @f4 0x141493a30
namespace f4m_141493a30 {
// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this function and its callees use.
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

namespace Json
{
    typedef char Char;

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

    char* FUN_141494ae0(const char* value, unsigned int length);

    // duplicateAndPrefixStringValue
    static inline char* duplicateAndPrefixStringValue(const char* value, unsigned int length)
    {
        return FUN_141494ae0(value, length);
    }

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        class ObjectValues
        {
        public:
            ~ObjectValues();
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
        }

        Value(const std::string& value)
        {
            initBasic(stringValue, true);
            value_.string_ = duplicateAndPrefixStringValue(value.data(), static_cast<unsigned>(value.length()));
        }

        Value(double value)
        {
            initBasic(realValue);
            value_.real_ = value;
        }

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

        Value& operator=(Value other)
        {
            swap(other);
            return *this;
        }

        void swap(Value& other)
        {
            swapPayload(other);
            std::swap(comments_, other.comments_);
            std::swap(start_, other.start_);
            std::swap(limit_, other.limit_);
        }

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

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

    // std::stack<Value*> over std::deque<Value*>. The deque's end() was folded with an
    // identical instantiation, so it is reached through its address placeholder.
    class ValueStack : public std::deque<Value*>
    {
    public:
        iterator FUN_141494e10();

        Value*& top() { return *(FUN_141494e10() - 1); }
    };

    class Reader
    {
    public:
        typedef const Char* Location;

        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

    private:
        bool decodeDouble(Token& token);

        bool decodeDouble(Token& token, Value& decoded)
        {
            double value = 0;
            const int bufferSize = 32;
            int count;
            ptrdiff_t const length = token.end_ - token.start_;

            // Sanity check to avoid buffer overflow exploits.
            if (length < 0)
            {
                return addError("Unable to parse token length", token);
            }
            size_t const ulength = static_cast<size_t>(length);

            // Avoid using a string constant for the format control string given to sscanf.
            char format[] = "%lf";

            if (length <= bufferSize)
            {
                Char buffer[bufferSize + 1];
                memcpy(buffer, token.start_, ulength);
                buffer[length] = 0;
                count = sscanf(buffer, format, &value);
            }
            else
            {
                std::string buffer(token.start_, token.end_);
                count = sscanf(buffer.c_str(), format, &value);
            }

            if (count != 1)
                return addError("'" + std::string(token.start_, token.end_) + "' is not a number.", token);
            decoded = value;
            return true;
        }

        bool decodeString(Token& token);
        bool decodeString(Token& token, std::string& decoded);

        bool addError(const std::string& message, Token& token, Location extra = 0);

        Value& currentValue() { return *(nodes_.top()); }

        ValueStack nodes_;
        std::deque<ErrorInfo> errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141493a30
    bool Reader::decodeString(Token& token)
    {
        std::string decoded_string;
        if (!decodeString(token, decoded_string))
            return false;
        Value decoded(decoded_string);
        currentValue().swapPayload(decoded);
        currentValue().setOffsetStart(token.start_ - begin_);
        currentValue().setOffsetLimit(token.end_ - begin_);
        return true;
    }
}
}   // namespace f4m_141493a30

// @f4 0x141493c60
namespace f4m_141493c60 {
void FreeDefaultAlignedAllocation(void* memory);
void* AllocateDefaultAlignedBytes(size_t size);

// The engine routes the global new and delete through its own heap.
inline void* __cdecl operator new(size_t size)
{
    return AllocateDefaultAlignedBytes(size);
}

inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the reader parts this function uses.
namespace Json
{
    typedef char Char;
    class Value;

    /// Converts a unicode code-point to UTF-8 (codePointToUTF8, a static helper of the reader part).
    std::string FUN_1414918a0(unsigned int cp);

    class Reader
    {
    public:
        typedef const Char* Location;

    private:
        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        bool decodeString(Token& token, std::string& decoded);

        bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (!decodeUnicodeEscapeSequence(token, current, end, unicode))
                return false;
            if (unicode >= 0xD800 && unicode <= 0xDBFF)
            {
                // surrogate pairs
                if (end - current < 6)
                    return addError("additional six characters expected to parse unicode surrogate pair.", token, current);
                unsigned int surrogatePair;
                if (*(current++) == '\\' && *(current++) == 'u')
                {
                    if (decodeUnicodeEscapeSequence(token, current, end, surrogatePair))
                    {
                        unicode = 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
                    }
                    else
                        return false;
                }
                else
                    return addError("expecting another \\u token to begin the second half of a unicode surrogate pair", token, current);
            }
            return true;
        }

        bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (end - current < 4)
                return addError("Bad unicode escape sequence in string: four digits expected.", token, current);
            unicode = 0;
            for (int index = 0; index < 4; ++index)
            {
                Char c = *current++;
                unicode *= 16;
                if (c >= '0' && c <= '9')
                    unicode += c - '0';
                else if (c >= 'a' && c <= 'f')
                    unicode += c - 'a' + 10;
                else if (c >= 'A' && c <= 'F')
                    unicode += c - 'A' + 10;
                else
                    return addError("Bad unicode escape sequence in string: hexadecimal digit expected.", token, current);
            }
            return true;
        }

        bool addError(const std::string& message, Token& token, Location extra = 0)
        {
            ErrorInfo info;
            info.token_ = token;
            info.message_ = message;
            info.extra_ = extra;
            errors_.push_back(info);
            return false;
        }

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141493c60
    bool Reader::decodeString(Token& token, std::string& decoded)
    {
        decoded.reserve(token.end_ - token.start_ - 2);
        Location current = token.start_ + 1; // skip '"'
        Location end = token.end_ - 1;       // do not include '"'
        while (current != end)
        {
            Char c = *current++;
            if (c == '"')
                break;
            else if (c == '\\')
            {
                if (current == end)
                    return addError("Empty escape sequence in string", token, current);
                Char escape = *current++;
                switch (escape)
                {
                case '"':
                    decoded += '"';
                    break;
                case '/':
                    decoded += '/';
                    break;
                case '\\':
                    decoded += '\\';
                    break;
                case 'b':
                    decoded += '\b';
                    break;
                case 'f':
                    decoded += '\f';
                    break;
                case 'n':
                    decoded += '\n';
                    break;
                case 'r':
                    decoded += '\r';
                    break;
                case 't':
                    decoded += '\t';
                    break;
                case 'u':
                {
                    unsigned int unicode;
                    if (!decodeUnicodeCodePoint(token, current, end, unicode))
                        return false;
                    decoded += FUN_1414918a0(unicode);
                }
                break;
                default:
                    return addError("Bad escape sequence in string", token, current);
                }
            }
            else
            {
                decoded += c;
            }
        }
        return true;
    }
}
}   // namespace f4m_141493c60
