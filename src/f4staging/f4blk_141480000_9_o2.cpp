// src/f4staging/f4blk_141480000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <memory>
#include <sstream>
#include <exception>
#include <map>
#include <assert.h>
#include <string.h>

// @f4 0x1414893c0
namespace f4m_1414893c0 {
// src: PC_PDB_2019 0x1414893c0
// src: jsoncpp 1.6.2 include/json/path.h (Json::PathArgument, implicit copy constructor)

namespace Json {
class PathArgument {
public:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  PathArgument(const PathArgument& other);
private:
  std::string key_;
  unsigned int index_;
  Kind kind_;
};

PathArgument::PathArgument(const PathArgument& other) : key_(other.key_), index_(other.index_), kind_(other.kind_) {}
}
}   // namespace f4m_1414893c0

// @f4 0x141489410
namespace f4m_141489410 {
struct StrRep_141489410 {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
    const char* c_str() const { return cap < 16 ? buf : ptr; }
};

struct Entry_141489410 : StrRep_141489410 {
    uint32_t a;
    uint32_t b;
};

void FUN_1402627d0(void* self, const char* s, uint64_t n);

Entry_141489410* FUN_141489410(Entry_141489410* self, const StrRep_141489410* src)
{
    const char* s = src->c_str();
    self->cap = 15;
    self->size = 0;
    self->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    FUN_1402627d0(self, s, n);
    self->a = 0;
    self->b = 2;
    return self;
}
}   // namespace f4m_141489410

// @f4 0x1414894a0
namespace f4m_1414894a0 {
// src: PC_PDB_2019 0x1414894a0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (PathArgument::PathArgument(const char*))

namespace Json {
class PathArgument {
public:
  PathArgument(const char* key);
private:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  std::string key_;
  unsigned int index_;
  Kind kind_;
};

PathArgument::PathArgument(const char* key) : key_(key), index_(), kind_(kindKey) {}
}
}   // namespace f4m_1414894a0

// @f4 0x141489630
namespace f4m_141489630 {
namespace Json {

class Value;

struct ErrorInfo {
    int code;
    size_t line;
};

struct Features {
    bool strictMode_;
    bool allowComments_;
    bool allowTrailingCommas_;
    bool allowSingleQuotes_;

    Features()
        : strictMode_(true),
          allowComments_(false),
          allowTrailingCommas_(false),
          allowSingleQuotes_(false) {}
};

struct Deque {
    void* m0;
    size_t m1;
    size_t m2;
    size_t m3;
    void* m4;

    Deque() {
        m0 = 0;
        m1 = 0;
        m2 = 0;
        m3 = 0;
        m4 = 0;
        std::allocator<void*> alloc;
        void** p = alloc.allocate(2);
        m0 = p;
        p[0] = 0;
        p[1] = 0;
        ((void**)m0)[0] = this;
    }

    ~Deque() {
        m0 = 0;
    }
};

class Reader {
    Deque nodes_;
    Deque errors_;
    std::string document_;
    const char* begin_;
    const char* end_;
    const char* current_;
    const char* lastValueEnd_;
    Value* lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

public:
    // src: PC_PDB_2019 0x141489630
    Reader();
};

// src: PC_PDB_2019 0x141489630
Reader::Reader()
    : begin_(0),
      end_(0),
      current_(0),
      lastValueEnd_(0),
      lastValue_(0),
      collectComments_(false) {}

} // namespace Json
}   // namespace f4m_141489630

// @f4 0x141489730
namespace f4m_141489730 {
namespace Json
{
	class Exception : public std::exception
	{
	public:
		Exception(std::string const& msg) : msg_(msg) {}
		virtual ~Exception() throw();
		virtual char const* what() const throw();

	protected:
		std::string msg_;
	};

	class RuntimeError : public Exception
	{
	public:
		RuntimeError(std::string const& msg);
	};

	// src: PC_PDB_2019 0x141489730
	RuntimeError::RuntimeError(std::string const& msg) : Exception(msg)
	{
	}
}
}   // namespace f4m_141489730

// @f4 0x141489810
namespace f4m_141489810 {
struct TextString;
// Replaces the text with count characters of another string starting at offset.
void FUN_140262680(TextString* string, const TextString* source, size_t offset, size_t count);

// A string laid out like the standard library's: a 16-byte buffer that holds short text in place, the length
// and the capacity.
struct TextString {
    TextString(const TextString& other)
    {
        capacity = 15;
        size = 0;
        buffer[0] = 0;
        FUN_140262680(this, &other, 0, static_cast<size_t>(-1));
    }

    char buffer[16];
    size_t size;
    size_t capacity;
};

// Two values with a name.
struct NamedPair {
    NamedPair(const NamedPair& other);

    uint64_t first;
    uint64_t second;
    TextString name;
};

NamedPair::NamedPair(const NamedPair& other) : first(other.first), second(other.second), name(other.name)
{
}
}   // namespace f4m_141489810

// @f4 0x141489880
namespace f4m_141489880 {
struct StandInString {
    unsigned char data[16];
    size_t length;
    size_t capacity;

    StandInString(const StandInString& from);
};

extern "C" void FUN_140262680(StandInString* self, const StandInString* from, size_t pos, size_t count);

StandInString::StandInString(const StandInString& from)
{
    capacity = 15;
    length = 0;
    data[0] = 0;
    FUN_140262680(this, &from, 0, (size_t)-1);
}

namespace Json {
namespace Reader {

struct StructuredError {
    unsigned __int64 offset_start;
    unsigned __int64 offset_limit;
    StandInString message;

    StructuredError(const StructuredError& from);
};

// src: PC_PDB_2019 0x141489880
StructuredError::StructuredError(const StructuredError& from)
    : offset_start(from.offset_start), offset_limit(from.offset_limit), message(from.message)
{
}

} // namespace Reader
} // namespace Json
}   // namespace f4m_141489880

// @f4 0x1414899c0
namespace f4m_1414899c0 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned char u20;
	char pad21[0xf];
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned char u40;
	char pad41[0xf];
	volatile unsigned __int64 u50;
	volatile unsigned __int64 u58;
	volatile unsigned int u60;
	volatile unsigned int u64;
	volatile unsigned char u68;
};
extern void* DAT_142db87e0[];

Object* FUN_1414899c0(Object* apThis)
{
	apThis->pVtable = DAT_142db87e0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0xf;
	apThis->u20 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0xf;
	apThis->u40 = 0;
	apThis->u68 = 0;
	apThis->u60 = 0x4a;
	apThis->u64 = 3;
	return apThis;
}
}   // namespace f4m_1414899c0

// @f4 0x141489a10
namespace f4m_141489a10 {
extern const wchar_t DAT_142db8898[], DAT_142db8ee8[];
namespace Json {
enum ValueType {nullValue, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue};
class Value {
    class CZString {
        const char* cstr_; unsigned index_;
    public:
        CZString(const CZString&); ~CZString(); bool operator<(const CZString&) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        CommentInfo(); ~CommentInfo(); void setComment(const char*, size_t);
        char* comment_;
    };
    union ValueHolder { int64_t int_; uint64_t uint_; double real_; bool bool_; char* string_; ObjectValues* map_; } value_;
    ValueType type_ : 8;
    unsigned allocated_ : 1;
    CommentInfo* comments_;
    size_t start_, limit_;
public:
    Value(const Value&);
    ~Value();
};
char* FUN_141494ae0(const char*, unsigned);
static inline void decodePrefixedString(bool prefixed, const char* input, unsigned& length, const char*& text) {
    if (!prefixed) { length = static_cast<unsigned>(strlen(input)); text = input; }
    else { length = *reinterpret_cast<const unsigned*>(input); text = input + sizeof(unsigned); }
}
// src: PC_PDB_2019 0x141489a10
Value::Value(const Value& other) : type_(other.type_), allocated_(false), comments_(0), start_(other.start_), limit_(other.limit_) {
    switch (type_) {
    case nullValue: case intValue: case uintValue: case realValue: case booleanValue:
        value_ = other.value_; break;
    case stringValue:
        if (other.value_.string_ && other.allocated_) {
            unsigned length; const char* text;
            decodePrefixedString(other.allocated_, other.value_.string_, length, text);
            value_.string_ = FUN_141494ae0(text, length); allocated_ = true;
        } else { value_.string_ = other.value_.string_; allocated_ = false; }
        break;
    case arrayValue: case objectValue:
        value_.map_ = new ObjectValues(*other.value_.map_); break;
    default: _wassert(DAT_142db8ee8, DAT_142db8898, 2818);
    }
    if (other.comments_) {
        comments_ = new CommentInfo[3];
        for (int i = 0; i < 3; ++i) {
            const CommentInfo& comment = other.comments_[i];
            if (comment.comment_) comments_[i].setComment(comment.comment_, strlen(comment.comment_));
        }
    }
}
}
}   // namespace f4m_141489a10

// @f4 0x141489be0
namespace f4m_141489be0 {
// A small string with an inline buffer.  src: reasoned name
struct Str
{
    union
    {
        char* m_pData;    // 0x00
        char m_buf[0x10]; // 0x00
    };
    unsigned long long m_size;   // 0x10
    unsigned long long m_cap;    // 0x18
};

// The object.  src: reasoned name
struct Self
{
    void* m_p0;          // 0x00
    unsigned int m_kind : 8;   // 0x08
    unsigned int m_flag : 1;   // bit 8
    unsigned int m_pad : 23;
    char pad00c[4];
    void* m_q10;         // 0x10
    void* m_q18;         // 0x18
    void* m_q20;         // 0x20
};

// Builds the value from the string.  src: reasoned name
extern "C" void* FUN_141494ae0(const char* a1, int a2);

// Initializes the object from the string.
// src: reasoned name
Self* FUN_141489be0(Self* self, Str* a2)
{
    self->m_kind = 4;
    self->m_flag = 1;
    self->m_q10 = NULL;
    self->m_q18 = NULL;
    self->m_q20 = NULL;

    unsigned long long n = a2->m_size;
    const char* data = (a2->m_cap < 0x10) ? (const char*)a2 : a2->m_pData;
    self->m_p0 = FUN_141494ae0(data, (int)n);
    return self;
}
}   // namespace f4m_141489be0

// @f4 0x141489c30
namespace f4m_141489c30 {
// src: modding community (jsoncpp Json::Value: value union, type byte, allocated bit, comments, start, limit)
struct Value_141489c30 {
    void* value;             // 00
    unsigned int type : 8;   // 08
    unsigned int allocated : 1;
    void* comments;          // 10
    void* start;             // 18
    void* limit;             // 20
};

// src: modding community (Json::Value constructor taking a const char* string; type 4); returns the value. Name unknown.
Value_141489c30* FUN_141489c30(Value_141489c30* json, void* const* source)
{
    json->type = 4;
    json->allocated = 0;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    json->value = *source;
    return json;
}
}   // namespace f4m_141489c30

// @f4 0x141489c60
namespace f4m_141489c60 {
// src: modding community (jsoncpp Json::Value layout)
struct Value_141489c60 {
    long long value;         // 00
    unsigned int type : 8;   // 08
    unsigned int allocated : 1;
    void* comments;          // 10
    void* start;             // 18
    void* limit;             // 20
};

// src: modding community (Json::Value constructor taking an int; type 1, intValue); returns the value. Name unknown.
Value_141489c60* FUN_141489c60(Value_141489c60* json, int number)
{
    json->type = 1;
    json->allocated = 0;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    json->value = number;
    return json;
}
}   // namespace f4m_141489c60

// @f4 0x141489c90
namespace f4m_141489c90 {
// src: modding community (jsoncpp Json::Value layout)
struct Value_141489c90 {
    unsigned long long value;  // 00
    unsigned int type : 8;     // 08
    unsigned int allocated : 1;
    void* comments;            // 10
    void* start;               // 18
    void* limit;               // 20
};

// src: modding community (Json::Value constructor taking an unsigned int; type 2, uintValue); returns the value. Name unknown.
Value_141489c90* FUN_141489c90(Value_141489c90* json, unsigned int number)
{
    json->type = 2;
    json->allocated = 0;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    json->value = number;
    return json;
}
}   // namespace f4m_141489c90

// @f4 0x141489cc0
namespace f4m_141489cc0 {
// src: modding community (jsoncpp Json::Value layout)
struct Value_141489cc0 {
    double value;              // 00
    unsigned int type : 8;     // 08
    unsigned int allocated : 1;
    void* comments;            // 10
    void* start;               // 18
    void* limit;               // 20
};

// src: modding community (Json::Value constructor taking a double; type 3, realValue); returns the value. Name unknown.
Value_141489cc0* FUN_141489cc0(Value_141489cc0* json, double number)
{
    json->type = 3;
    json->allocated = 0;
    json->value = number;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    return json;
}
}   // namespace f4m_141489cc0

// @f4 0x141489cf0
namespace f4m_141489cf0 {
void* FUN_141494ae0(const char* text, int length);

struct Value_141489cf0
{
    void* handle;           // 0x00
    union
    {
        uint8_t type;       // 0x08
        uint32_t flags;     // 0x08
    };
    char pad0c[4];
    uint64_t a;             // 0x10
    uint64_t b;             // 0x18
    uint64_t c;             // 0x20
};

Value_141489cf0* FUN_141489cf0(Value_141489cf0* self, const char* begin, const char* end)
{
    self->type = 4;
    self->flags |= 0x100;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->handle = FUN_141494ae0(begin, (int)(end - begin));
    return self;
}
}   // namespace f4m_141489cf0

// @f4 0x141489d30
namespace f4m_141489d30 {
extern void* FUN_141494ae0(const char* text, size_t length);

struct StringToken141489d30 {
    void* text;
    union {
        unsigned char kind;
        unsigned int flags;
    };
    void* unk10;
    void* unk18;
    void* unk20;

    StringToken141489d30* InitFromString(const char* str);
};

// src: reasoned name
StringToken141489d30* StringToken141489d30::InitFromString(const char* str)
{
    kind = 4;
    flags |= 0x100;
    unk10 = 0;
    unk18 = 0;
    unk20 = 0;
    text = FUN_141494ae0(str, strlen(str));
    return this;
}
}   // namespace f4m_141489d30

// @f4 0x141489ea0
namespace f4m_141489ea0 {
// src: reasoned layout from this initializer
struct Record_141489ea0 {
    char kind;               // 00
    char pad01[7];
    unsigned int type : 8;   // 08
    unsigned int flag : 1;
    void* unk10;             // 10
    void* unk18;             // 18
    void* unk20;             // 20
};

// src: reasoned; initializes the record (kind, type 5, flag clear, three null pointers) and returns it. Name unknown.
Record_141489ea0* FUN_141489ea0(Record_141489ea0* record, char kind)
{
    record->type = 5;
    record->flag = 0;
    record->unk10 = 0;
    record->unk18 = 0;
    record->unk20 = 0;
    record->kind = kind;
    return record;
}
}   // namespace f4m_141489ea0

// @f4 0x141489ec0
namespace f4m_141489ec0 {
// FUN_141489ec0: copies the eight-byte payload from the source and writes a
// null terminator just past it, returning the destination.  src: unknown (Q9)
struct InlineString {
    uint64_t value;    // 0x00
    char terminator;   // 0x08
};

InlineString* FUN_141489ec0(InlineString* dest, const InlineString* src) {
    dest->value = src->value;
    dest->terminator = 0;
    return dest;
}
}   // namespace f4m_141489ec0

// @f4 0x141489ed0
namespace f4m_141489ed0 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned char u8;
};


Object* FUN_141489ed0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_141489ed0

// @f4 0x141489ee0
namespace f4m_141489ee0 {
// src: reasoned layout: a pointer and an "empty" flag
struct Slot_141489ee0 {
    void* value;  // 00
    bool empty;   // 08
};

// src: reasoned; returns a filled slot by value. Name unknown.
Slot_141489ee0 FUN_141489ee0(void* const& value)
{
    Slot_141489ee0 slot;
    slot.value = value;
    slot.empty = false;
    return slot;
}
}   // namespace f4m_141489ee0

// @f4 0x141489ef0
namespace f4m_141489ef0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_141489ef0(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_141489ef0

// @f4 0x141489f10
namespace f4m_141489f10 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_141489f10(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_141489f10

// @f4 0x141489f30
namespace f4m_141489f30 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned char u8;
};


Object* FUN_141489f30(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_141489f30

// @f4 0x141489f40
namespace f4m_141489f40 {
// src: reasoned layout: a pointer and an "empty" flag
struct Slot_141489f40 {
    void* value;  // 00
    bool empty;   // 08
};

// src: reasoned; returns a filled slot by value (a second instantiation). Name unknown.
Slot_141489f40 FUN_141489f40(void* const& value)
{
    Slot_141489f40 slot;
    slot.value = value;
    slot.empty = false;
    return slot;
}
}   // namespace f4m_141489f40

// @f4 0x141489f50
namespace f4m_141489f50 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned char u8;
};


Object* FUN_141489f50(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_141489f50

// @f4 0x141489f60
namespace f4m_141489f60 {
struct DispatchObject141489f60 { const void* dispatch; };
extern const char DAT_142db87c8[];

DispatchObject141489f60* FUN_141489f60(DispatchObject141489f60* self)
{
    self->dispatch = DAT_142db87c8;
    return self;
}
}   // namespace f4m_141489f60

// @f4 0x141489f70
namespace f4m_141489f70 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_141489f70(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_141489f70

// @f4 0x141489f80
namespace f4m_141489f80 {
extern "C" void* DAT_142c17858;
extern "C" void* DAT_142c17860;

struct Cls_141489f80 {
    void* first;
    void* second;
};

extern "C" Cls_141489f80* FUN_141489f80(Cls_141489f80* self, void** src)
{
    self->first = nullptr;
    self->second = nullptr;
    void* p = *src;
    if (p != nullptr) {
        void* q = *static_cast<void**>(p);
        if (q == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c17860)(lockit);
            return self;
        }
        self->first = *static_cast<void**>(q);
    }
    return self;
}
}   // namespace f4m_141489f80

// @f4 0x141489ff0
namespace f4m_141489ff0 {
extern "C" {
    void FUN_140003110(void* param);
}

void FUN_141489ff0(void** param) {
    void* ptr = param[0];
    FUN_140003110(ptr);
    param[0] = nullptr;
}
}   // namespace f4m_141489ff0
