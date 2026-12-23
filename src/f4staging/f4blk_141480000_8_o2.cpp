// src/f4staging/f4blk_141480000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xutility>
#include <string>
#include <vector>
#include <exception>
#include <map>
#include <deque>
#include <iosfwd>
#include <stack>
#include <istream>
#include <ostream>
#include <stdlib.h>
#include <sstream>
#include <algorithm> // min()
#include <cassert>
#include <cmath>
#include <cstddef> // size_t
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <math.h>
#include <memory>
#include <set>
#include <utility>
#include <string.h>

// @f4 0x141488390
namespace f4m_141488390 {
// The string keeps its characters either inline (up to 15) or in a heap buffer.  // src: PDB 1.10.155
struct StringObj {
    union {
        char buffer[16];
        char* pointer;
    } data;
    size_t length;
    size_t capacity;
};

// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(basic_string&&)  // src: PDB 1.10.155
StringObj* FUN_141488390(StringObj* self, StringObj* other)
{
    self->capacity = 15;
    self->length = 0;
    self->data.buffer[0] = 0;
    if (other->capacity < 16) {
        size_t copyLength = other->length + 1;
        if (copyLength != 0)
            memmove(self, other, copyLength);
    } else {
        self->data.pointer = other->data.pointer;
        other->data.pointer = nullptr;
    }
    self->length = other->length;
    self->capacity = other->capacity;
    other->capacity = 15;
    other->length = 0;
    other->data.buffer[0] = 0;
    return self;
}
}   // namespace f4m_141488390

// @f4 0x141488410
namespace f4m_141488410 {
void FUN_1402627d0(void* text, const char* source, unsigned long long count);

// src: reasoned (std::string layout: 16-byte buffer or pointer, size, reserve)
struct String_141488410 {
    union {
        char buffer[16];
        char* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned (std::string range constructor); empty string, then assigns [begin, end) when not empty. Name unknown.
String_141488410* FUN_141488410(String_141488410* text, const char* begin, const char* end)
{
    text->reserve = 15;
    text->size = 0;
    text->buffer[0] = 0;
    if (begin != end) {
        FUN_1402627d0(text, begin, end - begin);
    }
    return text;
}
}   // namespace f4m_141488410

// @f4 0x141488450
namespace f4m_141488450 {
struct StringStorage
{
    union
    {
        char inlineBuffer[16];
        char* heapBuffer;
    };
    size_t length;
    size_t capacity;

    StringStorage* FUN_141488450(const char* text, size_t textLength);
};

StringStorage* FUN_1402627d0(StringStorage* string, const char* text, size_t length);

StringStorage* StringStorage::FUN_141488450(const char* text, size_t textLength)
{
    capacity = sizeof(inlineBuffer) - 1;
    length = 0;
    inlineBuffer[0] = '\0';
    FUN_1402627d0(this, text, textLength);
    return this;
}
}   // namespace f4m_141488450

// @f4 0x141488480
namespace f4m_141488480 {
uint64_t FUN_1400030d0(uint32_t);

uint64_t FUN_141488480(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1400030d0(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_141488480

// @f4 0x1414884e0
namespace f4m_1414884e0 {
uint64_t FUN_1400030d0(uint32_t);

uint64_t FUN_1414884e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1400030d0(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_1414884e0

// @f4 0x141488540
namespace f4m_141488540 {
uint64_t FUN_1400030d0(uint32_t);

uint64_t FUN_141488540(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1400030d0(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_141488540

// @f4 0x1414885a0
namespace f4m_1414885a0 {
// src: reasoned (an empty tag passed by address)
struct Tag_1414885a0
{
};

// src: reasoned
struct Object_1414885a0
{
    Object_1414885a0* FUN_1414885a0(void* source);
};

void FUN_141487dc0(Object_1414885a0* object, void* source, Tag_1414885a0* tag);

// Initialises the object from the source and returns it.
Object_1414885a0* Object_1414885a0::FUN_1414885a0(void* source)
{
    Tag_1414885a0 tag;
    FUN_141487dc0(this, source, &tag);
    return this;
}
}   // namespace f4m_1414885a0

// @f4 0x1414885c0
namespace f4m_1414885c0 {
void* FUN_14148cf40(void*);

void* FUN_1414885c0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf40(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1414885c0

// @f4 0x1414885f0
namespace f4m_1414885f0 {
namespace Json
{
class Value
{
public:
    class CZString
    {
    public:
        CZString(const CZString& arOther);
        ~CZString();

        unsigned char m_pad_0000[16];       // +0x00
    };

    Value(const Value& arOther);
    ~Value();

    unsigned char m_pad_0000[40];           // +0x00
};
}

namespace std
{
template <class A, class B>
struct pair
{
    A first;                                // +0x00
    B second;                               // +0x10

    pair(const pair& arThat)
        : first(arThat.first), second(arThat.second)
    {
    }
};
}

template struct std::pair<const Json::Value::CZString, Json::Value>;

// src: PC_PDB_2019 0x1414885f0
}   // namespace f4m_1414885f0

// @f4 0x141488630
namespace f4m_141488630 {
void* FUN_14148cf90(void*);

void* FUN_141488630(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf90(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141488630

// @f4 0x141488660
namespace f4m_141488660 {
// The 16-byte block the container allocates first.  src: reasoned name
struct Block {
    void* m_owner;   // +0x00
    void* m_field8;  // +0x08
};

// The container initialised by this function.  src: reasoned name
struct Container {
    Block* m_block;  // +0x00
    void* m_f8;      // +0x08
    void* m_f10;     // +0x10
    void* m_f18;     // +0x18
    void* m_f20;     // +0x20
};

// Allocates aligned bytes.  src: reasoned name
void* AllocateDefaultAlignedBytes(size_t size);

// The standard library's out-of-memory reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// Initialises the container and its first block.  src: reasoned name
Container* InitContainer(Container* self)
{
    self->m_block = NULL;
    self->m_f8 = NULL;
    self->m_f10 = NULL;
    self->m_f18 = NULL;
    self->m_f20 = NULL;

    Block* block = (Block*)AllocateDefaultAlignedBytes(0x10);
    if (block == NULL)
        std::_Xbad_alloc();

    self->m_block = block;
    block->m_owner = NULL;
    block->m_field8 = NULL;

    Block* current = self->m_block;
    current->m_owner = self;

    return self;
}
}   // namespace f4m_141488660

// @f4 0x141488820
#pragma push_macro("CPPTL_AUTOLINK_DLL")
#pragma push_macro("CPPTL_AUTOLINK_NAME")
#pragma push_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma push_macro("JSONCPP_DEPRECATED")
#pragma push_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma push_macro("JSON_API")
#pragma push_macro("JSON_ASSERT")
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma push_macro("JSON_CONFIG_H_INCLUDED")
#pragma push_macro("JSON_FAIL_MESSAGE")
#pragma push_macro("JSON_FORWARDS_H_INCLUDED")
#pragma push_macro("JSON_HAS_INT64")
#pragma push_macro("JSON_JSON_H_INCLUDED")
#pragma push_macro("JSON_USE_CPPTL")
#pragma push_macro("JSON_USE_EXCEPTION")
#pragma push_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma push_macro("JSON_WRITER_H_INCLUDED")
namespace f4m_141488820 {
#define JSON_USE_EXCEPTION 0
#ifndef JSON_JSON_H_INCLUDED
#define JSON_JSON_H_INCLUDED
#ifndef JSON_AUTOLINK_H_INCLUDED
#define JSON_AUTOLINK_H_INCLUDED
#ifndef JSON_CONFIG_H_INCLUDED
#define JSON_CONFIG_H_INCLUDED
#ifndef JSON_USE_EXCEPTION
#define JSON_USE_EXCEPTION 1
#endif
#ifdef JSON_IN_CPPTL
#ifndef JSON_USE_CPPTL
#define JSON_USE_CPPTL 1
#endif
#endif
#ifdef JSON_IN_CPPTL
#define JSON_API CPPTL_API
#elif defined(JSON_DLL_BUILD)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllexport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#elif defined(JSON_DLL)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllimport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#endif // ifdef JSON_IN_CPPTL
#if !defined(JSON_API)
#define JSON_API
#endif
#if defined(_MSC_VER) && _MSC_VER <= 1200 // MSVC 6
#define JSON_USE_INT64_DOUBLE_CONVERSION 1
#pragma warning(disable : 4786)
#endif // if defined(_MSC_VER)  &&  _MSC_VER < 1200 // MSVC 6
#if defined(_MSC_VER) && _MSC_VER >= 1500 // MSVC 2008
#define JSONCPP_DEPRECATED(message) __declspec(deprecated(message))
#elif defined(__clang__) && defined(__has_feature)
#if __has_feature(attribute_deprecated_with_message)
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#endif
#elif defined(__GNUC__) &&  (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 5))
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#elif defined(__GNUC__) &&  (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 1))
#define JSONCPP_DEPRECATED(message)  __attribute__((__deprecated__))
#endif
#if !defined(JSONCPP_DEPRECATED)
#define JSONCPP_DEPRECATED(message)
#endif // if !defined(JSONCPP_DEPRECATED)
namespace Json {
typedef int Int;
typedef unsigned int UInt;
#if defined(JSON_NO_INT64)
typedef int LargestInt;
typedef unsigned int LargestUInt;
#undef JSON_HAS_INT64
#else                 // if defined(JSON_NO_INT64)
#if defined(_MSC_VER) // Microsoft Visual Studio
typedef __int64 Int64;
typedef unsigned __int64 UInt64;
#else                 // if defined(_MSC_VER) // Other platforms, use long long
typedef long long int Int64;
typedef unsigned long long int UInt64;
#endif // if defined(_MSC_VER)
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
#define JSON_HAS_INT64
#endif // if defined(JSON_NO_INT64)
} // end namespace Json
#endif // JSON_CONFIG_H_INCLUDED
#ifdef JSON_IN_CPPTL
#endif
#if !defined(JSON_NO_AUTOLINK) && !defined(JSON_DLL_BUILD) &&                   !defined(JSON_IN_CPPTL)
#define CPPTL_AUTOLINK_NAME "json"
#undef CPPTL_AUTOLINK_DLL
#ifdef JSON_DLL
#define CPPTL_AUTOLINK_DLL
#endif
#endif
#endif // JSON_AUTOLINK_H_INCLUDED
#ifndef CPPTL_JSON_H_INCLUDED
#define CPPTL_JSON_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_FORWARDS_H_INCLUDED
#define JSON_FORWARDS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class FastWriter;
class StyledWriter;
class Reader;
class Features;
typedef unsigned int ArrayIndex;
class StaticString;
class Path;
class PathArgument;
class Value;
class ValueIteratorBase;
class ValueIterator;
class ValueConstIterator;
} // namespace Json
#endif // JSON_FORWARDS_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_USE_CPPTL_SMALLMAP
#else
#endif
#ifdef JSON_USE_CPPTL
#endif
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Exception;
class JSON_API RuntimeError;
class JSON_API LogicError;
void throwRuntimeError(std::string const& msg);
void throwLogicError(std::string const& msg);
enum ValueType {
  nullValue = 0, ///< 'null' value
  intValue,      ///< signed integer value
  uintValue,     ///< unsigned integer value
  realValue,     ///< double value
  stringValue,   ///< UTF-8 string value
  booleanValue,  ///< bool value
  arrayValue,    ///< array value (ordered list)
  objectValue    ///< object value (collection of name/value pairs).
};
enum CommentPlacement {
  commentBefore = 0,      ///< a comment placed on the line before a value
  commentAfterOnSameLine, ///< a comment just after a value on the same line
  commentAfter, ///< a comment on the line after a value (only make sense for
  numberOfCommentPlacement
};
class JSON_API StaticString {
public:
  explicit StaticString(const char* czstring) : c_str_(czstring) {}
  operator const char*() const { return c_str_; }
  const char* c_str() const { return c_str_; }
private:
  const char* c_str_;
};
class JSON_API Value {
  friend class ValueIteratorBase;
public:
  typedef std::vector<std::string> Members;
  typedef ValueIterator iterator;
  typedef ValueConstIterator const_iterator;
  typedef Json::UInt UInt;
  typedef Json::Int Int;
#if defined(JSON_HAS_INT64)
  typedef Json::UInt64 UInt64;
  typedef Json::Int64 Int64;
#endif // defined(JSON_HAS_INT64)
  typedef Json::LargestInt LargestInt;
  typedef Json::LargestUInt LargestUInt;
  typedef Json::ArrayIndex ArrayIndex;
  static const Value& null;  ///< We regret this reference to a global instance; prefer the simpler Value().
  static const Value& nullRef;  ///< just a kludge for binary-compatibility; same as null
  static const LargestInt minLargestInt;
  static const LargestInt maxLargestInt;
  static const LargestUInt maxLargestUInt;
  static const Int minInt;
  static const Int maxInt;
  static const UInt maxUInt;
#if defined(JSON_HAS_INT64)
  static const Int64 minInt64;
  static const Int64 maxInt64;
  static const UInt64 maxUInt64;
#endif // defined(JSON_HAS_INT64)
private:
#ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
  class CZString {
  public:
    enum DuplicationPolicy {
      noDuplication = 0,
      duplicate,
      duplicateOnCopy
    };
    CZString(ArrayIndex index);
    CZString(char const* str, unsigned length, DuplicationPolicy allocate);
    CZString(CZString const& other);
    ~CZString();
    CZString& operator=(CZString other);
    bool operator<(CZString const& other) const;
    bool operator==(CZString const& other) const;
    ArrayIndex index() const;
    char const* data() const;
    unsigned length() const;
    bool isStaticString() const;
  private:
    void swap(CZString& other);
    struct StringStorage {
      DuplicationPolicy policy_: 2;
      unsigned length_: 30; // 1GB max
    };
    char const* cstr_;  // actually, a prefixed string, unless policy is noDup
    union {
      ArrayIndex index_;
      StringStorage storage_;
    };
  };
public:
#ifndef JSON_USE_CPPTL_SMALLMAP
  typedef std::map<CZString, Value> ObjectValues;
#else
  typedef CppTL::SmallMap<CZString, Value> ObjectValues;
#endif // ifndef JSON_USE_CPPTL_SMALLMAP
#endif // ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
public:
  Value(ValueType type = nullValue);
  Value(Int value);
  Value(UInt value);
#if defined(JSON_HAS_INT64)
  Value(Int64 value);
  Value(UInt64 value);
#endif // if defined(JSON_HAS_INT64)
  Value(double value);
  Value(const char* value); ///< Copy til first 0. (NULL causes to seg-fault.)
  Value(const char* beginValue, const char* endValue); ///< Copy all, incl zeroes.
  Value(const StaticString& value);
  Value(const std::string& value); ///< Copy data() til size(). Embedded zeroes too.
#ifdef JSON_USE_CPPTL
  Value(const CppTL::ConstString& value);
#endif
  Value(bool value);
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  void swap(Value& other);
  void swapPayload(Value& other);
  ValueType type() const;
  bool operator<(const Value& other) const;
  bool operator<=(const Value& other) const;
  bool operator>=(const Value& other) const;
  bool operator>(const Value& other) const;
  bool operator==(const Value& other) const;
  bool operator!=(const Value& other) const;
  int compare(const Value& other) const;
  const char* asCString() const; ///< Embedded zeroes could cause you trouble!
  std::string asString() const; ///< Embedded zeroes are possible.
  bool getString(
      char const** str, char const** end) const;
#ifdef JSON_USE_CPPTL
  CppTL::ConstString asConstString() const;
#endif
  Int asInt() const;
  UInt asUInt() const;
#if defined(JSON_HAS_INT64)
  Int64 asInt64() const;
  UInt64 asUInt64() const;
#endif // if defined(JSON_HAS_INT64)
  LargestInt asLargestInt() const;
  LargestUInt asLargestUInt() const;
  float asFloat() const;
  double asDouble() const;
  bool asBool() const;
  bool isNull() const;
  bool isBool() const;
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
  bool isUInt64() const;
  bool isIntegral() const;
  bool isDouble() const;
  bool isNumeric() const;
  bool isString() const;
  bool isArray() const;
  bool isObject() const;
  bool isConvertibleTo(ValueType other) const;
  ArrayIndex size() const;
  bool empty() const;
  bool operator!() const;
  void clear();
  void resize(ArrayIndex size);
  Value& operator[](ArrayIndex index);
  Value& operator[](int index);
  const Value& operator[](ArrayIndex index) const;
  const Value& operator[](int index) const;
  Value get(ArrayIndex index, const Value& defaultValue) const;
  bool isValidIndex(ArrayIndex index) const;
  Value& append(const Value& value);
  Value& operator[](const char* key);
  const Value& operator[](const char* key) const;
  Value& operator[](const std::string& key);
  const Value& operator[](const std::string& key) const;
  Value& operator[](const StaticString& key);
#ifdef JSON_USE_CPPTL
  Value& operator[](const CppTL::ConstString& key);
  const Value& operator[](const CppTL::ConstString& key) const;
#endif
  Value get(const char* key, const Value& defaultValue) const;
  Value get(const char* key, const char* end, const Value& defaultValue) const;
  Value get(const std::string& key, const Value& defaultValue) const;
#ifdef JSON_USE_CPPTL
  Value get(const CppTL::ConstString& key, const Value& defaultValue) const;
#endif
  Value const* find(char const* key, char const* end) const;
  Value const* demand(char const* key, char const* end);
  Value removeMember(const char* key);
  Value removeMember(const std::string& key);
  bool removeMember(const char* key, Value* removed);
  bool removeMember(std::string const& key, Value* removed);
  bool removeMember(const char* key, const char* end, Value* removed);
  bool removeIndex(ArrayIndex i, Value* removed);
  bool isMember(const char* key) const;
  bool isMember(const std::string& key) const;
  bool isMember(const char* key, const char* end) const;
#ifdef JSON_USE_CPPTL
  bool isMember(const CppTL::ConstString& key) const;
#endif
  Members getMemberNames() const;
  void setComment(const char* comment, CommentPlacement placement);
  void setComment(const char* comment, size_t len, CommentPlacement placement);
  void setComment(const std::string& comment, CommentPlacement placement);
  bool hasComment(CommentPlacement placement) const;
  std::string getComment(CommentPlacement placement) const;
  std::string toStyledString() const;
  const_iterator begin() const;
  const_iterator end() const;
  iterator begin();
  iterator end();
  void setOffsetStart(size_t start);
  void setOffsetLimit(size_t limit);
  size_t getOffsetStart() const;
  size_t getOffsetLimit() const;
private:
  void initBasic(ValueType type, bool allocated = false);
  Value& resolveReference(const char* key);
  Value& resolveReference(const char* key, const char* end);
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
    char* string_;  // actually ptr to unsigned, followed by str, unless !allocated_
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1; // Notes: if declared as bool, bitfield is useless.
  CommentInfo* comments_;
  size_t start_;
  size_t limit_;
};
class JSON_API PathArgument {
public:
  friend class Path;
  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char* key);
  PathArgument(const std::string& key);
private:
  enum Kind {
    kindNone = 0,
    kindIndex,
    kindKey
  };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};
class JSON_API Path {
public:
  Path(const std::string& path,
       const PathArgument& a1 = PathArgument(),
       const PathArgument& a2 = PathArgument(),
       const PathArgument& a3 = PathArgument(),
       const PathArgument& a4 = PathArgument(),
       const PathArgument& a5 = PathArgument());
  const Value& resolve(const Value& root) const;
  Value resolve(const Value& root, const Value& defaultValue) const;
  Value& make(Value& root) const;
private:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;
  void makePath(const std::string& path, const InArgs& in);
  void addPathInArg(const std::string& path,
                    const InArgs& in,
                    InArgs::const_iterator& itInArg,
                    PathArgument::Kind kind);
  void invalidPath(const std::string& path, int location);
  Args args_;
};
class JSON_API ValueIteratorBase {
public:
  typedef std::bidirectional_iterator_tag iterator_category;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef ValueIteratorBase SelfType;
  ValueIteratorBase();
  explicit ValueIteratorBase(const Value::ObjectValues::iterator& current);
  bool operator==(const SelfType& other) const { return isEqual(other); }
  bool operator!=(const SelfType& other) const { return !isEqual(other); }
  difference_type operator-(const SelfType& other) const {
    return other.computeDistance(*this);
  }
  Value key() const;
  UInt index() const;
  std::string name() const;
  JSONCPP_DEPRECATED("Use `key = name();` instead.")
  char const* memberName() const;
  char const* memberName(char const** end) const;
protected:
  Value& deref() const;
  void increment();
  void decrement();
  difference_type computeDistance(const SelfType& other) const;
  bool isEqual(const SelfType& other) const;
  void copy(const SelfType& other);
private:
  Value::ObjectValues::iterator current_;
  bool isNull_;
};
class JSON_API ValueConstIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef const Value value_type;
  typedef const Value& reference;
  typedef const Value* pointer;
  typedef ValueConstIterator SelfType;
  ValueConstIterator();
private:
  explicit ValueConstIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const ValueIteratorBase& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
class JSON_API ValueIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef Value value_type;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef Value& reference;
  typedef Value* pointer;
  typedef ValueIterator SelfType;
  ValueIterator();
  ValueIterator(const ValueConstIterator& other);
  ValueIterator(const ValueIterator& other);
private:
  explicit ValueIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const SelfType& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_H_INCLUDED
#ifndef CPPTL_JSON_READER_H_INCLUDED
#define CPPTL_JSON_READER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef CPPTL_JSON_FEATURES_H_INCLUDED
#define CPPTL_JSON_FEATURES_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class JSON_API Features {
public:
  static Features all();
  static Features strictMode();
  Features();
  bool allowComments_;
  bool strictRoot_;
  bool allowDroppedNullPlaceholders_;
  bool allowNumericKeys_;
};
} // namespace Json
#endif // CPPTL_JSON_FEATURES_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  struct StructuredError {
    size_t offset_start;
    size_t offset_limit;
    std::string message;
  };
  Reader();
  Reader(const Features& features);
  bool
  parse(const std::string& document, Value& root, bool collectComments = true);
  bool parse(const char* beginDoc,
             const char* endDoc,
             Value& root,
             bool collectComments = true);
  bool parse(std::istream& is, Value& root, bool collectComments = true);
  JSONCPP_DEPRECATED("Use getFormattedErrorMessages() instead.")
  std::string getFormatedErrorMessages() const;
  std::string getFormattedErrorMessages() const;
  std::vector<StructuredError> getStructuredErrors() const;
  bool pushError(const Value& value, const std::string& message);
  bool pushError(const Value& value, const std::string& message, const Value& extra);
  bool good() const;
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
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  bool readToken(Token& token);
  void skipSpaces();
  bool match(Location pattern, int patternLength);
  bool readComment();
  bool readCStyleComment();
  bool readCppStyleComment();
  bool readString();
  void readNumber();
  bool readValue();
  bool readObject(Token& token);
  bool readArray(Token& token);
  bool decodeNumber(Token& token);
  bool decodeNumber(Token& token, Value& decoded);
  bool decodeString(Token& token);
  bool decodeString(Token& token, std::string& decoded);
  bool decodeDouble(Token& token);
  bool decodeDouble(Token& token, Value& decoded);
  bool decodeUnicodeCodePoint(Token& token,
                              Location& current,
                              Location end,
                              unsigned int& unicode);
  bool decodeUnicodeEscapeSequence(Token& token,
                                   Location& current,
                                   Location end,
                                   unsigned int& unicode);
  bool addError(const std::string& message, Token& token, Location extra = 0);
  bool recoverFromError(TokenType skipUntilToken);
  bool addErrorAndRecover(const std::string& message,
                          Token& token,
                          TokenType skipUntilToken);
  void skipUntilSpace();
  Value& currentValue();
  Char getNextChar();
  void
  getLocationLineAndColumn(Location location, int& line, int& column) const;
  std::string getLocationLineAndColumn(Location location) const;
  void addComment(Location begin, Location end, CommentPlacement placement);
  void skipCommentTokens(Token& token);
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  Features features_;
  bool collectComments_;
};  // Reader
class JSON_API CharReader {
public:
  virtual ~CharReader() {}
  virtual bool parse(
      char const* beginDoc, char const* endDoc,
      Value* root, std::string* errs) = 0;
  class Factory {
  public:
    virtual ~Factory() {}
    virtual CharReader* newCharReader() const = 0;
  };  // Factory
};  // CharReader
class JSON_API CharReaderBuilder : public CharReader::Factory {
public:
  Json::Value settings_;
  CharReaderBuilder();
  virtual ~CharReaderBuilder();
  virtual CharReader* newCharReader() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
  static void strictMode(Json::Value* settings);
};
bool JSON_API parseFromStream(
    CharReader::Factory const&,
    std::istream&,
    Value* root, std::string* errs);
JSON_API std::istream& operator>>(std::istream&, Value&);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_READER_H_INCLUDED
#ifndef JSON_WRITER_H_INCLUDED
#define JSON_WRITER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class Value;
class JSON_API StreamWriter {
protected:
  std::ostream* sout_;  // not owned; will not delete
public:
  StreamWriter();
  virtual ~StreamWriter();
  virtual int write(Value const& root, std::ostream* sout) = 0;
  class JSON_API Factory {
  public:
    virtual ~Factory();
    virtual StreamWriter* newStreamWriter() const = 0;
  };  // Factory
};  // StreamWriter
std::string JSON_API writeString(StreamWriter::Factory const& factory, Value const& root);
class JSON_API StreamWriterBuilder : public StreamWriter::Factory {
public:
  Json::Value settings_;
  StreamWriterBuilder();
  virtual ~StreamWriterBuilder();
  virtual StreamWriter* newStreamWriter() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
};
class JSON_API Writer {
public:
  virtual ~Writer();
  virtual std::string write(const Value& root) = 0;
};
class JSON_API FastWriter : public Writer {
public:
  FastWriter();
  virtual ~FastWriter() {}
  void enableYAMLCompatibility();
  void dropNullPlaceholders();
  void omitEndingLineFeed();
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};
class JSON_API StyledWriter : public Writer {
public:
  StyledWriter();
  virtual ~StyledWriter() {}
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};
class JSON_API StyledStreamWriter {
public:
  StyledStreamWriter(std::string indentation = "\t");
  ~StyledStreamWriter() {}
public:
  void write(std::ostream& out, const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
#if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(Int value);
std::string JSON_API valueToString(UInt value);
#endif // if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(LargestInt value);
std::string JSON_API valueToString(LargestUInt value);
std::string JSON_API valueToString(double value);
std::string JSON_API valueToString(bool value);
std::string JSON_API valueToQuotedString(const char* value);
JSON_API std::ostream& operator<<(std::ostream&, const Value& root);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // JSON_WRITER_H_INCLUDED
#endif // JSON_JSON_H_INCLUDED
#ifndef CPPTL_JSON_ASSERTIONS_H_INCLUDED
#define CPPTL_JSON_ASSERTIONS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if JSON_USE_EXCEPTION
# define JSON_ASSERT(condition)                                                 {if (!(condition)) {Json::throwLogicError( "assert json failed" );}}
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     Json::throwLogicError(oss.str());                                           abort();                                                                    }
#else // JSON_USE_EXCEPTION
# define JSON_ASSERT(condition) assert(condition)
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     assert(false && oss.str().c_str());                                         abort();                                                                    }
#endif
#define JSON_ASSERT_MESSAGE(condition, message)                                 if (!(condition)) {                                                           JSON_FAIL_MESSAGE(message);                                                 }
#endif // CPPTL_JSON_ASSERTIONS_H_INCLUDED
namespace Json {
struct CommentStyle {
  enum Enum {
    None,  ///< Drop all comments.
    Most,  ///< Recover odd behavior of previous versions (not implemented yet).
    All  ///< Keep all comments.
  };
};
struct BuiltStyledStreamWriter : public StreamWriter
{
  BuiltStyledStreamWriter(
      std::string const& indentation,
      CommentStyle::Enum cs,
      std::string const& colonSymbol,
      std::string const& nullSymbol,
      std::string const& endingLineFeedSymbol);
  virtual int write(Value const& root, std::ostream* sout);
private:
  void writeValue(Value const& value);
  void writeArrayValue(Value const& value);
  bool isMultineArray(Value const& value);
  void pushValue(std::string const& value);
  void writeIndent();
  void writeWithIndent(std::string const& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(Value const& root);
  void writeCommentAfterValueOnSameLine(Value const& root);
  static bool hasCommentForValue(const Value& value);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  CommentStyle::Enum cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
} // namespace Json
namespace Json {
inline StreamWriter::StreamWriter()
    : sout_(NULL)
{
}
// src: PC_PDB_2019 0x141488820
BuiltStyledStreamWriter::BuiltStyledStreamWriter(
      std::string const& indentation,
      CommentStyle::Enum cs,
      std::string const& colonSymbol,
      std::string const& nullSymbol,
      std::string const& endingLineFeedSymbol)
  : rightMargin_(74)
  , indentation_(indentation)
  , cs_(cs)
  , colonSymbol_(colonSymbol)
  , nullSymbol_(nullSymbol)
  , endingLineFeedSymbol_(endingLineFeedSymbol)
  , addChildValues_(false)
  , indented_(false)
{
}
} // namespace Json
}   // namespace f4m_141488820
#pragma pop_macro("CPPTL_AUTOLINK_DLL")
#pragma pop_macro("CPPTL_AUTOLINK_NAME")
#pragma pop_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma pop_macro("JSONCPP_DEPRECATED")
#pragma pop_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma pop_macro("JSON_API")
#pragma pop_macro("JSON_ASSERT")
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma pop_macro("JSON_CONFIG_H_INCLUDED")
#pragma pop_macro("JSON_FAIL_MESSAGE")
#pragma pop_macro("JSON_FORWARDS_H_INCLUDED")
#pragma pop_macro("JSON_HAS_INT64")
#pragma pop_macro("JSON_JSON_H_INCLUDED")
#pragma pop_macro("JSON_USE_CPPTL")
#pragma pop_macro("JSON_USE_EXCEPTION")
#pragma pop_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma pop_macro("JSON_WRITER_H_INCLUDED")

// @f4 0x141488940
namespace f4m_141488940 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Json
{
class Value
{
public:
    class CZString
    {
    public:
        CZString* FUN_141488940(const CZString& other);

    private:
        const char* cstring;
        int policy : 2;
        unsigned int index : 30;
    };
};
}

const char* FUN_141494c60(const char* source, uint64_t index);

Json::Value::CZString* Json::Value::CZString::FUN_141488940(const Json::Value::CZString& other)
{
    cstring = (other.policy != 0 && other.cstring != NULL)
        ? f4m_141488940::FUN_141494c60(other.cstring, other.index)
        : other.cstring;
    policy = other.cstring != NULL ? (other.policy != 0) : other.policy;
    index = other.index;
    return this;
}
}   // namespace f4m_141488940

// @f4 0x141488a50
namespace f4m_141488a50 {
// Same code as 0x14007f520 (matched). Original name unknown.

void* FUN_141488a50(void** self) { *self = NULL; return self; }
}   // namespace f4m_141488a50

// @f4 0x141488a60
namespace f4m_141488a60 {
// src: PC_PDB_2019 0x141488a60
// src: jsoncpp 1.6.2 include/json/reader.h (OurReader::ErrorInfo, implicit copy constructor)

namespace Json {
class OurReader {
public:
  enum TokenType { tokenEndOfStream = 0, tokenError = 13 };
  class Token {
  public:
    TokenType type_;
    const char* start_;
    const char* end_;
  };
  class ErrorInfo {
  public:
    ErrorInfo(const ErrorInfo& other);
    Token token_;
    std::string message_;
    const char* extra_;
  };
};

OurReader::ErrorInfo::ErrorInfo(const ErrorInfo& other) : token_(other.token_), message_(other.message_), extra_(other.extra_) {}
}
}   // namespace f4m_141488a60

// @f4 0x141488af0
namespace f4m_141488af0 {
struct SmallString;
void FUN_140262680(SmallString* target, const SmallString& source, size_t position, size_t count);

// A short-buffer string (16 inline bytes).
struct SmallString {
    void CopyConstruct(const SmallString& other) {
        capacity = 15;
        size = 0;
        buffer[0] = 0;
        FUN_140262680(this, other, 0, static_cast<size_t>(-1));
    }

    char buffer[16];
    size_t size;
    size_t capacity;
};

struct NamedRecord {
    NamedRecord* FUN_141488af0(const NamedRecord& other);

    uint64_t key0;
    uint64_t key1;
    uint64_t key2;
    SmallString name;
    uint64_t value;
};

// Copy-constructs the record in place.
NamedRecord* NamedRecord::FUN_141488af0(const NamedRecord& other) {
    key0 = other.key0;
    key1 = other.key1;
    key2 = other.key2;
    name.CopyConstruct(other.name);
    value = other.value;
    return this;
}
}   // namespace f4m_141488af0

// @f4 0x141488c10
namespace f4m_141488c10 {
namespace Json {
// src: RTTI (jsoncpp)
class Writer { public: virtual ~Writer(); };
// src: RTTI (jsoncpp)
class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter();
private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
// src: RTTI (jsoncpp)
FastWriter::FastWriter() : yamlCompatiblityEnabled_(false), dropNullPlaceholders_(false), omitEndingLineFeed_(false) {}
}
}   // namespace f4m_141488c10

// @f4 0x141488c40
namespace f4m_141488c40 {
struct Object_141488c40
{
    Object_141488c40* FUN_141488c40();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 1.
Object_141488c40* Object_141488c40::FUN_141488c40()
{
    value = 1;
    return this;
}
}   // namespace f4m_141488c40

// @f4 0x141488e30
namespace f4m_141488e30 {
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

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this constructor uses.
namespace Json
{
    typedef unsigned int ArrayIndex;

    /** \brief Experimental and untested: represents an element of the "path" to
     * access a node.
     */
    class PathArgument
    {
    public:
        friend class Path;

        PathArgument();
        PathArgument(ArrayIndex index);
        PathArgument(const char* key);
        PathArgument(const std::string& key);

    private:
        enum Kind
        {
            kindNone = 0,
            kindIndex,
            kindKey
        };
        std::string key_;
        ArrayIndex index_;
        Kind kind_;
    };

    /** \brief Experimental and untested: represents a "path" to access a node.
     */
    class Path
    {
    public:
        Path(const std::string& path,
             const PathArgument& a1 = PathArgument(),
             const PathArgument& a2 = PathArgument(),
             const PathArgument& a3 = PathArgument(),
             const PathArgument& a4 = PathArgument(),
             const PathArgument& a5 = PathArgument());

    private:
        typedef std::vector<const PathArgument*> InArgs;
        typedef std::vector<PathArgument> Args;

        void makePath(const std::string& path, const InArgs& in)
        {
            const char* current = path.c_str();
            const char* end = current + path.length();
            InArgs::const_iterator itInArg = in.begin();
            while (current != end)
            {
                if (*current == '[')
                {
                    ++current;
                    if (*current == '%')
                        addPathInArg(path, in, itInArg, PathArgument::kindIndex);
                    else
                    {
                        ArrayIndex index = 0;
                        for (; current != end && *current >= '0' && *current <= '9'; ++current)
                            index = index * 10 + ArrayIndex(*current - '0');
                        args_.push_back(index);
                    }
                    if (current == end || *current++ != ']')
                        invalidPath(path, int(current - path.c_str()));
                }
                else if (*current == '%')
                {
                    addPathInArg(path, in, itInArg, PathArgument::kindKey);
                    ++current;
                }
                else if (*current == '.')
                {
                    ++current;
                }
                else
                {
                    const char* beginName = current;
                    while (current != end && !strchr("[.", *current))
                        ++current;
                    args_.push_back(std::string(beginName, current));
                }
            }
        }

        void addPathInArg(const std::string& /*path*/, const InArgs& in, InArgs::const_iterator& itInArg,
                          PathArgument::Kind kind)
        {
            if (itInArg == in.end())
            {
                // Error: missing argument %d
            }
            else if ((*itInArg)->kind_ != kind)
            {
                // Error: bad argument type
            }
            else
            {
                args_.push_back(**itInArg);
            }
        }

        void invalidPath(const std::string& /*path*/, int /*location*/)
        {
            // Error: invalid path.
        }

        Args args_;
    };

    // src: PC_PDB_2019 0x141488e30
    Path::Path(const std::string& path,
               const PathArgument& a1,
               const PathArgument& a2,
               const PathArgument& a3,
               const PathArgument& a4,
               const PathArgument& a5)
    {
        InArgs in;
        in.push_back(&a1);
        in.push_back(&a2);
        in.push_back(&a3);
        in.push_back(&a4);
        in.push_back(&a5);
        makePath(path, in);
    }
}
}   // namespace f4m_141488e30
