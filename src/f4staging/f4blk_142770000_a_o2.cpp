// src/f4staging/f4blk_142770000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14277a520
namespace f4m_14277a520 {
// Real name (symbols of the 2019-10-20 PC development build):
// <lambda_1f3d803f88c5774e6695dfbb76152abf>::operator()
// Source: BSScript/BSScriptInternalCodeTasklet.cpp  // src: PC_PDB_2019 0x14277a520

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_14307fe00[];  // "Unimplemented opcode %d - aborting function"  // src: STRING

// Fixed-capacity string: the character buffer is followed by the pointer to
// the text actually in use and its length.  // src: PDB 1.10.155
struct StaticString
{
    char buffer[1024];    // +0x000
    const char* pString;  // +0x400
    uint32_t sLen;        // +0x408
};

// Script run context; only the stack pointer is read.  // src: PDB 1.10.155
struct ScriptRunContext
{
    void* unk00;  // +0x00
    void* unk08;  // +0x08
    void* stack;  // +0x10
};

// State captured by the error-message lambda.  // src: PDB 1.10.155
struct OpcodeError
{
    int* pOpcode;              // +0x00
    ScriptRunContext* context; // +0x08
};

void FUN_140550b00(StaticString* out, const char* fmt, int opcode); // BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF
void FUN_141b41e70(void* outString, const char* text);              // BSFixedString::operator<<
void FUN_14270ac20(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize); // BSScript::FormatError

void FUN_14277a520(OpcodeError* a_captures, void* a_out)
{
    StaticString serrorBuffer;
    char serrorWithStack[1024];

    serrorBuffer.pString = nullptr;
    serrorBuffer.sLen = 0;
    FUN_140550b00(&serrorBuffer, DAT_14307fe00, *a_captures->pOpcode);

    const char* pString = serrorBuffer.pString;
    const char* errorText = (pString != nullptr) ? pString : (const char*)DAT_142c4bb83;
    FUN_14270ac20(a_captures->context->stack, errorText, 2 /* ERR_ERROR */, serrorWithStack, 0x400);
    FUN_141b41e70(a_out, serrorWithStack);
}
}   // namespace f4m_14277a520

// @f4 0x14277a5d0
namespace f4m_14277a5d0 {
// A Fallout 4 string reference; only its body pointer is read here.
class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);

    const char* data;
};

// Parent object of a callback context; only its type info is read.
struct VMCallbackContextOwner {
    uint8_t pad0[0x10];
    void* typeInfo;  // +0x10
};

// A callback context whose first member points at its owner.
struct VMCallbackContext {
    VMCallbackContextOwner* owner;  // +0x00
};

// Reports a runtime error and fills the output buffer with its message.
void FUN_14270ac20(void* context, const char* message, int severity, char* buffer, uint32_t bufferSize);

// Stores the message that two compared values have different types.
void FUN_14277a5d0(VMCallbackContext* callback, BSFixedString* outValue)
{
    char message[0x400];
    FUN_14270ac20(callback->owner->typeInfo, "Cannot compare non-identical types", 2, message, sizeof(message));
    *outValue = message;
}
}   // namespace f4m_14277a5d0

// @f4 0x14277a630
namespace f4m_14277a630 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Arrays cannot be less than another".  src: STRING "Arrays cannot be less than another"
void FUN_14277a630(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Arrays cannot be less than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a630

// @f4 0x14277a690
namespace f4m_14277a690 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Boolean values cannot be less than another".  src: STRING "Boolean values cannot be less than another"
void FUN_14277a690(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Boolean values cannot be less than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a690

// @f4 0x14277a6f0
namespace f4m_14277a6f0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Object values cannot be less than another".  src: STRING "Object values cannot be less than another"
void FUN_14277a6f0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Object values cannot be less than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a6f0

// @f4 0x14277a750
namespace f4m_14277a750 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Struct values cannot be less than another".  src: STRING "Struct values cannot be less than another"
void FUN_14277a750(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Struct values cannot be less than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a750

// @f4 0x14277a7b0
namespace f4m_14277a7b0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void FUN_14277a7b0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot compare non-identical types", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a7b0

// @f4 0x14277a810
namespace f4m_14277a810 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct ErrorLogger;

// Script object whose error logger is at 0x10.
struct ScriptErrorSource
{
    uint8_t pad00[0x10];
    ErrorLogger* logger;  // 0x10
};

void FUN_14270ac20(ErrorLogger* logger, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);
void FUN_141b41e70(FixedString* string, const char* text);

// Builds the cached error message for comparing arrays.
struct ArrayCompareErrorMessage
{
    ScriptErrorSource* source;

    void FUN_14277a810(FixedString* message) const;
};

// Formats the message into a local buffer and stores it in message.
void ArrayCompareErrorMessage::FUN_14277a810(FixedString* message) const
{
    char buffer[0x400];
    FUN_14270ac20(source->logger, "Arrays cannot be less than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(message, buffer);
}
}   // namespace f4m_14277a810

// @f4 0x14277a870
namespace f4m_14277a870 {
class BSFixedString_FUN_141b41e70
{
public:
    BSFixedString_FUN_141b41e70& operator=(const char* str);
    const char* data;
};

struct Inner_14277a870 {
    char pad[0x10];
    void* context;
};

struct Owner_14277a870 {
    Inner_14277a870* inner;
    void FUN_14277a870(BSFixedString_FUN_141b41e70* out);
};

void FUN_14270ac20(void* context, const char* fmt, int count, char* buffer, uint32_t size);

void Owner_14277a870::FUN_14277a870(BSFixedString_FUN_141b41e70* out)
{
    char buffer[0x400];
    FUN_14270ac20(inner->context, "Boolean values cannot be less than another", 2, buffer, 0x400);
    *out = buffer;
}
}   // namespace f4m_14277a870

// @f4 0x14277a8d0
namespace f4m_14277a8d0 {
struct Localization;
struct FixedString;

struct ScriptEnvironment
{
    void* dispatch;
    void* services;
    Localization* localization;
};

struct ObjectComparison
{
    ScriptEnvironment* environment;

    void FUN_14277a8d0(FixedString& message) const;
};

void FUN_14270ac20(Localization* localization, const char* message, uint32_t category,
                  char* buffer, uint32_t capacity);
FixedString* FUN_141b41e70(FixedString* text, const char* value);

void ObjectComparison::FUN_14277a8d0(FixedString& message) const
{
    char buffer[1024];
    FUN_14270ac20(environment->localization, "Object values cannot be less than another",
                  2, buffer, sizeof(buffer));
    FUN_141b41e70(&message, buffer);
}
}   // namespace f4m_14277a8d0

// @f4 0x14277a930
namespace f4m_14277a930 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Struct values cannot be less than another".  src: STRING "Struct values cannot be less than another"
void FUN_14277a930(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Struct values cannot be less than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a930

// @f4 0x14277a990
namespace f4m_14277a990 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void FUN_14277a990(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot compare non-identical types", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a990

// @f4 0x14277a9f0
namespace f4m_14277a9f0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Arrays cannot be greater than another".  src: STRING "Arrays cannot be greater than another"
void FUN_14277a9f0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277a9f0

// @f4 0x14277aa50
namespace f4m_14277aa50 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Boolean values cannot be greater than another".  src: STRING "Boolean values cannot be greater than another"
void FUN_14277aa50(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Boolean values cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277aa50

// @f4 0x14277aab0
namespace f4m_14277aab0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Object values cannot be greater than another".  src: STRING "Object values cannot be greater than another"
void FUN_14277aab0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Object values cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277aab0

// @f4 0x14277ab10
namespace f4m_14277ab10 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Struct values cannot be greater than another".  src: STRING "Struct values cannot be greater than another"
void FUN_14277ab10(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Struct values cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277ab10

// @f4 0x14277ab70
namespace f4m_14277ab70 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void FUN_14277ab70(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot compare non-identical types", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277ab70

// @f4 0x14277abd0
namespace f4m_14277abd0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Arrays cannot be greater than another".  src: STRING "Arrays cannot be greater than another"
void FUN_14277abd0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277abd0

// @f4 0x14277ac30
namespace f4m_14277ac30 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Boolean values cannot be greater than another".  src: STRING "Boolean values cannot be greater than another"
void FUN_14277ac30(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Boolean values cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277ac30

// @f4 0x14277ac90
namespace f4m_14277ac90 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Object values cannot be greater than another".  src: STRING "Object values cannot be greater than another"
void FUN_14277ac90(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Object values cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277ac90

// @f4 0x14277acf0
namespace f4m_14277acf0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Struct values cannot be greater than another".  src: STRING "Struct values cannot be greater than another"
void FUN_14277acf0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Struct values cannot be greater than another", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277acf0

// @f4 0x14277ad50
namespace f4m_14277ad50 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Array size must be an integer".  src: STRING "Array size must be an integer"
void FUN_14277ad50(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array size must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277ad50

// @f4 0x14277adc0
namespace f4m_14277adc0 {
// Real name (Bethesda 1.10.155 PDB, ported by identical body): a lambda's
// operator() used by BSScript::Internal::CachedErrorMessageImpl::GetErrorMsg.
// The lambda captures a pointer to the script run context and the offending
// array size; it formats the "array too small" error message and appends it,
// with the current stack trace, to the output string.  // src: PDB 1.10.155

struct ScriptRunContext {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    void* stack;      // +0x10  // BSScript::Stack
};

// State captured by the error-message lambda.
struct ArraySizeError {
    ScriptRunContext* context; // +0x00
    int arraySize;             // +0x08
};

extern const char DAT_1430802d0[]; // "Array size of %d must be greater then or equal to 0"  // src: STRING

void FUN_1400431d0(char* buf, uint32_t bufSize, const char* fmt, ...);   // BSsprintf
void FUN_141b41e70(void* outString, const char* text);                   // BSFixedString::operator<<
void FUN_14270ac20(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize); // BSScript::FormatError

void FUN_14277adc0(ArraySizeError* a_args, void* a_out)
{
    char serror[1024];
    char serrorWithStack[1024];

    FUN_1400431d0(serror, 0x400, DAT_1430802d0, a_args->arraySize);
    FUN_14270ac20(a_args->context->stack, serror, 2 /* ERR_ERROR */, serrorWithStack, 0x400);
    FUN_141b41e70(a_out, serrorWithStack);
}
}   // namespace f4m_14277adc0

// @f4 0x14277ae60
namespace f4m_14277ae60 {
extern const char DAT_143080308[];  // "Array size of %d is too large, must be %u or smaller"

extern int FormatTextBuffer(char* buf, unsigned __int64 size, const char* fmt, ...);
extern void FUN_14270ac20(void* stack, const char* msg, int severity, char* outBuf, unsigned int bufSize);

class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);
};

void FUN_14277ae60(void* a1, BSFixedString* a2)
{
    char serror[1024];
    char serrorWithStack[1024];

    FormatTextBuffer(serror, 0x400, DAT_143080308, *(int*)((char*)a1 + 8), 128);
    FUN_14270ac20(*(void**)((char*)*(void**)a1 + 16), serror, 2, serrorWithStack, 0x400);
    *a2 = serrorWithStack;
}
}   // namespace f4m_14277ae60

// @f4 0x14277af00
namespace f4m_14277af00 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Cannot create an array into a non-array variable".  src: STRING "Cannot create an array into a non-array variable"
void FUN_14277af00(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot create an array into a non-array variable", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277af00

// @f4 0x14277af60
namespace f4m_14277af60 {
struct ScriptErrorSource {
    void* header[2];
    void* translator;
};

struct ScriptErrorContext {
    ScriptErrorSource* source;
};

void FUN_14270ac20(void* translator, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);
void FUN_141b41e70(void* str, const char* text);

// src: STRING "Cannot get the length of of a non-array variable": formats that script error into a string.
void GetNonArrayLengthError(ScriptErrorContext* context, void* result)
{
    char buffer[1024];
    FUN_14270ac20(context->source->translator, "Cannot get the length of of a non-array variable", 2, buffer, sizeof(buffer));
    FUN_141b41e70(result, buffer);
}
}   // namespace f4m_14277af60

// @f4 0x14277afc0
namespace f4m_14277afc0 {
struct Log;
struct Output;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};

struct Caller {
    Machine* machine;
};

void FUN_14270ac20(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void FUN_141b41e70(Output* out, const char* text);

// Reports "Array element index must be an integer".  src: STRING "Array element index must be an integer"
void FUN_14277afc0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array element index must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277afc0
