// src/f4staging/f4blk_141490000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <deque>
#include <stack>
#include <string>
#include <vector>
#include <intrin.h>
#include <set>

// @f4 0x1414970b0
namespace f4m_1414970b0 {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp, amalgamated into jsoncpp.cpp: the reader parts this function uses.
namespace Json
{
    typedef char Char;
    class Value;

    class Reader
    {
    public:
        typedef const Char* Location;

        struct StructuredError
        {
            size_t offset_start;
            size_t offset_limit;
            std::string message;
        };

        std::vector<StructuredError> getStructuredErrors() const;

    private:
        enum TokenType
        {
            tokenEndOfStream = 0
        };

        class Token
        {
        public:
            TokenType type_;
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

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x1414970b0
    std::vector<Reader::StructuredError> Reader::getStructuredErrors() const
    {
        std::vector<Reader::StructuredError> allErrors;
        for (Errors::const_iterator itError = errors_.begin(); itError != errors_.end(); ++itError)
        {
            const ErrorInfo& error = *itError;
            Reader::StructuredError structured;
            structured.offset_start = error.token_.start_ - begin_;
            structured.offset_limit = error.token_.end_ - begin_;
            structured.message = error.message_;
            allErrors.push_back(structured);
        }
        return allErrors;
    }
}
}   // namespace f4m_1414970b0

// @f4 0x141497590
namespace f4m_141497590 {
extern uint8_t DAT_145adfa8e;

void FUN_14148d510(void*, void*);
void FUN_1402627d0(void*, const char*, uint64_t);
void FUN_141484250(void*, void*, uint32_t, std::string*, uint8_t);
void FUN_140003110(void*);

void FUN_141497590(std::set<std::string>* valid_keys)
{
    FUN_14148d510(valid_keys, *(void**)(*(uint64_t*)valid_keys + 8));
    *(uint64_t*)(*(uint64_t*)valid_keys + 8) = *(uint64_t*)valid_keys;
    *(uint64_t*)*(uint64_t*)valid_keys = *(uint64_t*)valid_keys;
    *(uint64_t*)(*(uint64_t*)valid_keys + 0x10) = *(uint64_t*)valid_keys;
    *(uint64_t*)((uint8_t*)valid_keys + 8) = 0;

    {
        std::string key;
        uint64_t result[2];
        FUN_1402627d0(&key, "indentation", 0xb);
        __nop();
        FUN_141484250(valid_keys, result, 0, &key, DAT_145adfa8e);
    }
    {
        std::string key;
        uint64_t result[2];
        FUN_1402627d0(&key, "commentStyle", 0xc);
        __nop();
        FUN_141484250(valid_keys, result, 0, &key, DAT_145adfa8e);
    }
    {
        std::string key;
        uint64_t result[2];
        FUN_1402627d0(&key, "enableYAMLCompatibility", 0x17);
        __nop();
        FUN_141484250(valid_keys, result, 0, &key, DAT_145adfa8e);
    }
    {
        std::string key;
        uint64_t result[2];
        FUN_1402627d0(&key, "dropNullPlaceholders", 0x14);
        __nop();
        FUN_141484250(valid_keys, result, 0, &key, DAT_145adfa8e);
    }
}
}   // namespace f4m_141497590

// @f4 0x1414978f0
namespace f4m_1414978f0 {
namespace Json {

class Writer
{
public:
	virtual ~Writer();
};

class StyledWriter : public Writer
{
public:
	void indent();

private:
	std::vector<std::string> childValues_;
	std::string document_;
	std::string indentString_;
	int rightMargin_;
	int indentSize_;
	bool addChildValues_;
};

}

// src: PC_PDB_2019 0x1414978f0
void Json::StyledWriter::indent()
{
	indentString_ += std::string(indentSize_, ' ');
}
}   // namespace f4m_1414978f0

// @f4 0x141497e90
namespace f4m_141497e90 {
extern "C" __declspec(dllimport) void __cdecl _wassert(
    const wchar_t* expression, const wchar_t* file, unsigned int line);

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

class ObjectValues {
public:
    void* head_;
    unsigned __int64 size_;

    unsigned __int64 size() const { return size_; }
};

union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
};

class Value {
public:
    ValueHolder value_;
    ValueType type_ : 8;
    unsigned int allocated_ : 1;
    void* comments_;
    unsigned __int64 start_;
    unsigned __int64 limit_;

    bool isConvertibleTo(ValueType other) const;
    bool isInt() const;
    bool isUInt() const;
    bool isNumeric() const;
    double asDouble() const;
    std::string asString() const;
};

static_assert(sizeof(Value) == 40, "Json::Value layout");

inline bool InRange(double value, double minimum, double maximum) {
    return value >= minimum && value <= maximum;
}

// src: PC_PDB_2019 0x141497e90
bool Value::isConvertibleTo(ValueType other) const {
    switch (other) {
    case nullValue:
        return (isNumeric() && asDouble() == 0.0) ||
               (type_ == booleanValue && value_.bool_ == false) ||
               (type_ == stringValue && asString() == "") ||
               (type_ == arrayValue && value_.map_->size() == 0) ||
               (type_ == objectValue && value_.map_->size() == 0) ||
               type_ == nullValue;
    case intValue:
        return isInt() ||
               (type_ == realValue && InRange(value_.real_, -2147483648.0, 2147483647.0)) ||
               type_ == booleanValue || type_ == nullValue;
    case uintValue:
        return isUInt() ||
               (type_ == realValue && InRange(value_.real_, 0.0, 4294967295.0)) ||
               type_ == booleanValue || type_ == nullValue;
    case realValue:
        return isNumeric() || type_ == booleanValue || type_ == nullValue;
    case booleanValue:
        return isNumeric() || type_ == booleanValue || type_ == nullValue;
    case stringValue:
        return isNumeric() || type_ == booleanValue || type_ == stringValue ||
               type_ == nullValue;
    case arrayValue:
        return type_ == arrayValue || type_ == nullValue;
    case objectValue:
        return type_ == objectValue || type_ == nullValue;
    }
    _wassert(L"false", L"src\\lib_json\\jsoncpp.cpp", 0xca3);
    return false;
}

}
}   // namespace f4m_141497e90
