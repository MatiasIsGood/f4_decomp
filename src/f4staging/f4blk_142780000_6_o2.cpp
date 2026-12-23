// src/f4staging/f4blk_142780000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142786030
namespace f4m_142786030 {
struct StringEntry;
struct ErrorContext;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    ErrorContext* context;
    FixedString message;

    FixedString* FUN_142786030(FixedString* output);
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void FUN_141b41d40(FixedString* string, const char* text);
FixedString* FUN_141b41ed0(FixedString* output, const FixedString* source);
void FUN_14277bc40(ErrorContext* context, FixedString* message);
int FUN_142936bcc(void (*cleanup)());
void FUN_142b57d10();

FixedString* CachedErrorMessage::FUN_142786030(FixedString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.entry == DAT_1458d4170.entry)
        FUN_14277bc40(context, &message);
    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_142786030

// @f4 0x1427860b0
namespace f4m_1427860b0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void FUN_14270ac20(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_1427860b0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage_1427860b0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_1427860b0

// @f4 0x142786210
namespace f4m_142786210 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277bf40(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142786210(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277bf40(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142786210

// @f4 0x142786340
namespace f4m_142786340 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void FUN_14270ac20(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142786340 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array insert position must be an integer")
void CachedErrorMessage_142786340::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Array insert position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142786340

// @f4 0x1427863f0
namespace f4m_1427863f0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277c440(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427863f0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277c440(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427863f0

// @f4 0x142786470
namespace f4m_142786470 {
struct StringEntry;
struct ErrorFormatter;

struct ScriptString
{
    StringEntry* entry;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    ScriptString message;

    ScriptString* FUN_142786470(ScriptString* output);
};

extern ScriptString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void FUN_141b41d40(ScriptString* string, const char* text);
void FUN_141b41e70(ScriptString* string, const char* text);
ScriptString* FUN_141b41ed0(ScriptString* output, const ScriptString* source);
void FUN_14270ac20(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int FUN_142936bcc(void (*callback)());
void FUN_142b57d10();

ScriptString* CachedErrorMessage::FUN_142786470(ScriptString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.entry == DAT_1458d4170.entry)
    {
        char buffer[1024];
        FUN_14270ac20((*context)->formatter, "Array start index must be an integer", 2, buffer, sizeof(buffer));
        FUN_141b41e70(&message, buffer);
    }
    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_142786470

// @f4 0x142786680
namespace f4m_142786680 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277c500(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142786680(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277c500(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142786680

// @f4 0x142786700
namespace f4m_142786700 {
struct StringEntry;
struct ErrorFormatter;

struct ScriptString
{
    StringEntry* entry;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    ScriptString message;

    ScriptString* FUN_142786700(ScriptString* output);
};

extern ScriptString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void FUN_141b41d40(ScriptString* string, const char* text);
void FUN_141b41e70(ScriptString* string, const char* text);
ScriptString* FUN_141b41ed0(ScriptString* output, const ScriptString* source);
void FUN_14270ac20(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int FUN_142936bcc(void (*callback)());
void FUN_142b57d10();

ScriptString* CachedErrorMessage::FUN_142786700(ScriptString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.entry == DAT_1458d4170.entry)
    {
        char buffer[1024];
        FUN_14270ac20((*context)->formatter, "Type of element to find doesn't match array element type", 2, buffer, sizeof(buffer));
        FUN_141b41e70(&message, buffer);
    }
    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_142786700

// @f4 0x1427867b0
namespace f4m_1427867b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277c380(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427867b0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277c380(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427867b0

// @f4 0x142786830
namespace f4m_142786830 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_1430804f8;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142786830(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_1430804f8, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142786830

// @f4 0x142786af0
namespace f4m_142786af0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277c6a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142786af0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277c6a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142786af0

// @f4 0x142786b70
namespace f4m_142786b70 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080798;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142786b70(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080798, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142786b70

// @f4 0x142786c20
namespace f4m_142786c20 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277c820(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142786c20(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277c820(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142786c20

// @f4 0x142786e00
namespace f4m_142786e00 {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    void** provider;        // +0x08
    BSFixedString message;  // +0x10
};

// The "array element index must be an integer" text.  src: string in the executable
extern "C" char DAT_142c4bb83[];

// The format text handed to the formatter.  src: string in the executable
extern "C" char DAT_1430803e0[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* DAT_1458d4170;
extern "C" int DAT_1458d4178;

// The runtime's exit-handler table.  src: CRT
extern "C" char DAT_142b57d10[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void FUN_141b41d40(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int FUN_142936bcc(void* table);

// Formats the detailed message for the offending element.  src: reasoned name
extern "C" void FUN_14270ac20(void* owner, const char* format, int argument, char* buffer, uint32_t size);

// Assigns text to an interned string.  src: reasoned name
extern "C" void FUN_141b41e70(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void FUN_141b41ed0(void* dest, const void* source);

// Builds the "array element index must be an integer" diagnostic and hands the
// caller the message.  src: reasoned name
void FUN_142786e00(ErrorContext* self, BSFixedString* out)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }

    if (self->message.data == DAT_1458d4170)
    {
        char buffer[0x400];
        FUN_14270ac20(*reinterpret_cast<void**>(static_cast<char*>(*self->provider) + 0x10),
                      DAT_1430803e0, 2, buffer, sizeof(buffer));
        FUN_141b41e70(&self->message, buffer);
    }

    FUN_141b41ed0(out, &self->message);
}
}   // namespace f4m_142786e00

// @f4 0x142786eb0
namespace f4m_142786eb0 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_1430808a8;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds the cached error text on first use and copies it to the result.
FixedString* FUN_142786eb0(CachedErrorMessage* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_1430808a8, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142786eb0
