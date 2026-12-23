// src/f4staging/f4blk_142780000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142785070
namespace f4m_142785070 {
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
extern char DAT_143080a58;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142785070(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080a58, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142785070

// @f4 0x142785120
namespace f4m_142785120 {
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
class CachedErrorMessage_142785120 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be greater than another")
void CachedErrorMessage_142785120::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Boolean values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785120

// @f4 0x1427851d0
namespace f4m_1427851d0 {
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
void FUN_14277ae60(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427851d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277ae60(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427851d0

// @f4 0x142785250
namespace f4m_142785250 {
extern const unsigned char DAT_142c4bb83[];   // string data the shared empty name is built from
extern const char DAT_143080910[];            // "Array remove count must be an integer"
extern unsigned DAT_1458d4178;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString DAT_1458d4170;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct ScriptTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	ScriptTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void FUN_141b41d40(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void FUN_141b41e70(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void FUN_141b41ed0(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void FUN_14270ac20(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void FUN_142936bcc(void (*apCallback)(void));                               // atexit
void FUN_142b57d10();                                                       // dynamic atexit destructor for 'empty'

// CachedErrorMessageImpl<lambda>::GetErrorMsg // src: PDB 1.10.155
// Formats the array-remove error the first time it is asked and caches the text.
void FUN_142785250(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
		FUN_142936bcc(FUN_142b57d10);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == DAT_1458d4170._data)
		{
			FUN_14270ac20(apError->Functor->__this->pStack, DAT_143080910, 2, apOut, 0x400);
			FUN_141b41e70(&apError->sCachedValue, apOut);
		}
	}

	return FUN_141b41ed0(arMessage, &apError->sCachedValue);
}
}   // namespace f4m_142785250

// @f4 0x142785300
namespace f4m_142785300 {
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
void FUN_14277adc0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142785300(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277adc0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142785300

// @f4 0x142785380
namespace f4m_142785380 {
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
class CachedErrorMessage_142785380 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Struct values cannot be less than another")
void CachedErrorMessage_142785380::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Struct values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785380

// @f4 0x142785430
namespace f4m_142785430 {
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
extern char DAT_143080a90;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142785430(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080a90, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142785430

// @f4 0x1427854e0
namespace f4m_1427854e0 {
extern int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142b57d10[];

void FUN_141b41d40(BSFixedString* object, const char* text);
void FUN_141b41e70(BSFixedString* object, const char* text);
BSFixedString& FUN_141b41ed0(BSFixedString* destination, const BSFixedString* source);
void FUN_142936bcc(void* destructor);
void FUN_14270ac20(void* formatter, const char* reason, int kind, char* buffer, int size);

struct MessageInner {
    char pad[0x10];
    void* formatter;
};

struct MessageOuter {
    MessageInner* inner;
};

struct CachedErrorMessage {
    void* vtable;
    MessageOuter* outer;
    BSFixedString cachedMessage;
};

BSFixedString& FUN_1427854e0(CachedErrorMessage* self, BSFixedString& out)
{
    int initialized = DAT_1458d4178;
    if (!(initialized & 1)) {
        DAT_1458d4178 = initialized | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (self->cachedMessage.pData == DAT_1458d4170.pData) {
        char buffer[0x400];
        MessageOuter* outer = self->outer;
        MessageInner* inner = outer->inner;
        FUN_14270ac20(inner->formatter, "Struct variable name must be a string", 2, buffer, 0x400);
        FUN_141b41e70(&self->cachedMessage, buffer);
    }
    return FUN_141b41ed0(&out, &self->cachedMessage);
}
}   // namespace f4m_1427854e0

// @f4 0x142785590
namespace f4m_142785590 {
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
extern char DAT_143080de0;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142785590(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080de0, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142785590

// @f4 0x142785640
namespace f4m_142785640 {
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
class CachedErrorMessage_142785640 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage_142785640::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785640

// @f4 0x1427856f0
namespace f4m_1427856f0 {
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
void FUN_14277c950(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427856f0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277c950(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427856f0

// @f4 0x142785770
namespace f4m_142785770 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString* source);
void FUN_14270ac20(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void FUN_141b41e70(FixedString* destination, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    FixedString message;

    FixedString* FUN_142785770(FixedString* output);
};

FixedString* CachedErrorMessage::FUN_142785770(FixedString* output)
{
    if (message.text == EmptyMessage().text)
    {
        char buffer[1024];
        FUN_14270ac20((*context)->formatter, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
        FUN_141b41e70(&message, buffer);
    }

    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_142785770

// @f4 0x142785820
namespace f4m_142785820 {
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
extern char DAT_143080340;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142785820(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080340, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142785820

// @f4 0x1427858d0
namespace f4m_1427858d0 {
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
class CachedErrorMessage_1427858d0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array remove position must be an integer")
void CachedErrorMessage_1427858d0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Array remove position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_1427858d0

// @f4 0x142785980
namespace f4m_142785980 {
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
class CachedErrorMessage_142785980 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Variable isn't an array and cannot be searched")
void CachedErrorMessage_142785980::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Variable isn't an array and cannot be searched", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785980

// @f4 0x142785a30
namespace f4m_142785a30 {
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
class CachedErrorMessage_142785a30 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage_142785a30::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785a30

// @f4 0x142785ae0
namespace f4m_142785ae0 {
extern const unsigned char DAT_142c4bb83[];   // string data the shared empty name is built from
extern const char DAT_1430801d8[];            // "Arrays cannot be greater than another"
extern unsigned DAT_1458d4178;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString DAT_1458d4170;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct ScriptTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	ScriptTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void FUN_141b41d40(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void FUN_141b41e70(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void FUN_141b41ed0(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void FUN_14270ac20(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void FUN_142936bcc(void (*apCallback)(void));                               // atexit
void FUN_142b57d10();                                                       // dynamic atexit destructor for 'empty'

// CachedArrayErrorMessage::GetErrorMsg // src: PDB 1.10.155
// Formats "Arrays cannot be greater than another" the first time it is asked and caches the text.
void FUN_142785ae0(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
		FUN_142936bcc(FUN_142b57d10);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == DAT_1458d4170._data)
		{
			FUN_14270ac20(apError->Functor->__this->pStack, DAT_1430801d8, 2, apOut, 0x400);
			FUN_141b41e70(&apError->sCachedValue, apOut);
		}
	}

	return FUN_141b41ed0(arMessage, &apError->sCachedValue);
}
}   // namespace f4m_142785ae0

// @f4 0x142785b90
namespace f4m_142785b90 {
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
class CachedErrorMessage_142785b90 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage_142785b90::GetMessage(BSFixedString* out)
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
}   // namespace f4m_142785b90

// @f4 0x142785c40
namespace f4m_142785c40 {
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
void FUN_14277b9d0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142785c40(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277b9d0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142785c40

// @f4 0x142785cc0
namespace f4m_142785cc0 {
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
class CachedErrorMessage_142785cc0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot set an object to a non-string state")
void CachedErrorMessage_142785cc0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Cannot set an object to a non-string state", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785cc0

// @f4 0x142785d70
namespace f4m_142785d70 {
extern int32_t DAT_1458d4178;
extern void* DAT_1458d4170;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;
extern char DAT_143080b88;

extern void FUN_141b41d40(void*, const char*);
extern void FUN_142936bcc(void*);
extern void FUN_14270ac20(void*, const char*, int, char*, int);
extern void FUN_141b41e70(void*, const char*);
extern void FUN_141b41ed0(void*, void*);

struct Str {
    void* ptr;
};

struct Node {
    char pad00[0x10];
    void* data;
};

struct Holder {
    Node* node;
};

struct Self {
    char pad00[8];
    Holder* holder;
    Str str;
};

struct Lambda {
    Str str;
};

void FUN_142785d70(Self* self, Lambda* lambda)
{
    int32_t guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    if (self->str.ptr == DAT_1458d4170) {
        char buffer[0x400];
        Node* node = self->holder->node;
        FUN_14270ac20(node->data, &DAT_143080b88, 2, buffer, 0x400);
        FUN_141b41e70(&self->str, buffer);
    }

    FUN_141b41ed0(lambda, &self->str);
}
}   // namespace f4m_142785d70

// @f4 0x142785e20
namespace f4m_142785e20 {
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
class CachedErrorMessage_142785e20 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage_142785e20::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785e20

// @f4 0x142785ed0
namespace f4m_142785ed0 {
struct FixedString { const char* value; };
struct ErrorDetails { void* context; void* source; void* arguments; };
struct ErrorSource { ErrorDetails* details; };
struct CachedErrorMessage
{
    void* dispatch;
    ErrorSource* source;
    FixedString message;

    FixedString* FUN_142785ed0(FixedString* result);
};

extern FixedString DAT_1458d4170;
extern int32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern const char DAT_143080760[];
void FUN_142b57d10();
void FUN_142936bcc(void (*cleanup)());
void FUN_141b41d40(FixedString*, const char*);
void FUN_141b41e70(FixedString*, const char*);
FixedString* FUN_141b41ed0(FixedString*, const FixedString*);
void FUN_14270ac20(void*, const char*, uint32_t, char*, uint32_t);

FixedString* CachedErrorMessage::FUN_142785ed0(FixedString* result)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.value == DAT_1458d4170.value)
    {
        char buffer[1024];
        FUN_14270ac20(source->details->arguments, DAT_143080760, 2, buffer, sizeof(buffer));
        FUN_141b41e70(&message, buffer);
    }
    return FUN_141b41ed0(result, &message);
}
}   // namespace f4m_142785ed0

// @f4 0x142785f80
namespace f4m_142785f80 {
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
class CachedErrorMessage_142785f80 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array size must be an integer")
void CachedErrorMessage_142785f80::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Array size must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142785f80
