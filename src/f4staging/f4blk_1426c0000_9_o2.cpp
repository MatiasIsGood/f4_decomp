// src/f4staging/f4blk_1426c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <ctype.h>

// @f4 0x1426c9200
namespace f4m_1426c9200 {
uint64_t FUN_1426a0030(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426c9530(uint64_t, uint64_t);

uint8_t FUN_1426c9200(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1426a0030(value1, arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult1) != 0)) {
        FUN_1426c9530(reinterpret_cast<uintptr_t>(&localState1), arg3);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1426c9200

// @f4 0x1426c9250
namespace f4m_1426c9250 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426a1070(uint64_t* in, void* out);

bool FUN_1426c9250(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426a1070(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c9250

// @f4 0x1426c92a0
namespace f4m_1426c92a0 {
// FUN_1426c92a0: reads the value of a key from a JSON object into the destination through FUN_1426a1070. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426a1070(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426c92a0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426a1070(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c92a0

// @f4 0x1426c9330
namespace f4m_1426c9330 {
// FUN_1426c9330: reads the value of a key from a JSON object into the destination through FUN_1426a1120. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426a1120(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426c9330(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426a1120(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c9330

// @f4 0x1426c93c0
namespace f4m_1426c93c0 {
// FUN_1426c93c0: reads the value of a key from a JSON object into the destination through FUN_1426c9660. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426c9660(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426c93c0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426c9660(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c93c0

// @f4 0x1426c9450
namespace f4m_1426c9450 {
struct HuntContext {
    uint64_t node;
    uint64_t key;
};

struct LockOwner {
    uint64_t reserved;
    void* mutex;
};

int FUN_1426a0030(void* owner, void* value, HuntContext* out);
void FUN_1426c9710(HuntContext* context, void* value);

bool FUN_1426c9450(LockOwner* owner, void* value, void* callback)
{
    HuntContext context = {};
    if (!FUN_1426a0030(owner->mutex, value, &context)) {
        FUN_1426c9710(&context, callback);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c9450

// @f4 0x1426c94a0
namespace f4m_1426c94a0 {
// FUN_1426c94a0: reads the value of a key from a JSON object into the destination through FUN_1426c97c0. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426c97c0(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426c94a0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426c97c0(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c94a0

// @f4 0x1426c9530
namespace f4m_1426c9530 {
// src: string in the executable ("Source is bigger than available space on buffer")

struct SourceText_1426c9530
{
    const char* text;
    uint64_t length;
};

struct OutputBuffer_1426c9530
{
    uint64_t unk00;
    uint64_t length;
    char data[256];
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern uint64_t DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern "C" char DAT_1430383c0[];

extern "C" uint64_t FUN_1426ca310(const char* text, int count, OutputBuffer_1426c9530* output);
extern "C" uint8_t FUN_14260e980(uint8_t ch);

void FUN_1426c9530(const SourceText_1426c9530* source, OutputBuffer_1426c9530* output)
{
    const char* current = source->text;
    const char* end = source->text + source->length;
    bool escaped = false;

    for (; current != end; ++current)
    {
        uint8_t ch;

        if (escaped)
        {
            ch = *current;
            if (ch == 'u')
            {
                uint64_t consumed = FUN_1426ca310(current - 1, 6, output);
                current -= 2;
                current += consumed;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = FUN_14260e980(ch);
        }
        else
        {
            if (*current == '\\')
            {
                escaped = true;
                continue;
            }
            ch = *current;
        }

        uint64_t one = 1;

        if (output->length + 1 > 255)
        {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LOG_SEV_ERROR, DAT_1430383c0,
                    "Source is bigger than available space on buffer");
        }

        uint64_t available = 255 - output->length;
        uint64_t& count = (available > 1) ? one : available;
        memcpy(output->data + output->length, &ch, count);
        output->length += count;
        output->data[output->length] = 0;
    }
}
}   // namespace f4m_1426c9530

// @f4 0x1426c9660
namespace f4m_1426c9660 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142673c00(void* output, const char* bytes, unsigned int count);
size_t FUN_1426ca5b0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426c9660(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426ca5b0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142673c00(output, &value, 1);
    }
}
}   // namespace f4m_1426c9660

// @f4 0x1426c9710
namespace f4m_1426c9710 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142612520(void* output, const char* bytes, unsigned int count);
size_t FUN_1426ca730(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426c9710(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426ca730(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142612520(output, &value, 1);
    }
}
}   // namespace f4m_1426c9710

// @f4 0x1426c97c0
namespace f4m_1426c97c0 {
struct TextView
{
    const char* data;
    size_t length;
};

struct TextBuffer;

char FUN_14260e980(char escape);
void FUN_1426715f0(TextBuffer* output, const char* text, size_t length);
ptrdiff_t FUN_1426ca8b0(const char* text, size_t length, TextBuffer* output);

void FUN_1426c97c0(const TextView& input, TextBuffer& output)
{
    const char* cursor = input.data;
    const char* end = cursor + input.length;
    bool escaping = false;
    for (; cursor != end; ++cursor)
    {
        char character;
        if (escaping)
        {
            character = *cursor;
            if (character == 'u')
            {
                cursor += FUN_1426ca8b0(cursor - 1, 6, &output) - 2;
                escaping = false;
                continue;
            }
            escaping = false;
            character = FUN_14260e980(character);
        }
        else
        {
            character = *cursor;
            if (character == '\\')
            {
                escaping = true;
                continue;
            }
        }
        const char appended = character;
        FUN_1426715f0(&output, &appended, 1);
    }
}
}   // namespace f4m_1426c97c0

// @f4 0x1426c9870
namespace f4m_1426c9870 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _1426cbfa0_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 8, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 8) {
                    reinterpret_cast<_1426cbfa0_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_1426c9870

// @f4 0x1426c9a40
namespace f4m_1426c9a40 {
struct TextCursor
{
    const char* text;
    size_t length;

    TextCursor* FUN_1426c9a40();
};

TextCursor* TextCursor::FUN_1426c9a40()
{
    while (length > 0)
    {
        const char character = *text;
        if (!isspace(character) && character != '[' && character != ']')
            break;

        ++text;
        --length;
    }
    return this;
}
}   // namespace f4m_1426c9a40

// @f4 0x1426c9aa0
namespace f4m_1426c9aa0 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice_1426c9aa0 {
    const char* ptr;
    size_t len;
};

StrSlice_1426c9aa0* target_1426c9aa0(StrSlice_1426c9aa0* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace f4m_1426c9aa0

// @f4 0x1426c9b00
namespace f4m_1426c9b00 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice_1426c9aa0 {
    const char* ptr;
    size_t len;
};

StrSlice_1426c9aa0* FUN_1426c9b00(StrSlice_1426c9aa0* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace f4m_1426c9b00
