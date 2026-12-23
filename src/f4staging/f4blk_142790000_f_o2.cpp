// src/f4staging/f4blk_142790000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14279f040
namespace f4m_14279f040 {
struct String_142796a40;

struct Object_14279f040
{
    void* data;                              
};

struct Callable_14279f040
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(Object_14279f040& result);
};

struct Impl_14279f040
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    Callable_14279f040* callable;            
};

struct Holder_14279f040
{
    Impl_14279f040* impl;                    
};

extern char DAT_143082e90;
extern void (*DAT_142c178d0)();

const char* FUN_141b41fe0(const Object_14279f040* str);
extern "C" void FUN_141b41e60(String_142796a40* str);
void FUN_141b41e70(Object_14279f040* str, const char* text);
void FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);

void FUN_14279f040(Holder_14279f040* holder, Object_14279f040& out)
{
    Impl_14279f040* impl = holder->impl;
    Callable_14279f040* callable = impl->callable;
    if (!callable)
    {
        DAT_142c178d0();
        __debugbreak();
        __assume(0);
    }

    Object_14279f040 temp;
    char buffer[0x400];
    callable->unk10(temp);
    FUN_1400431d0(buffer, 0x400, &DAT_143082e90, FUN_141b41fe0(&temp));
    FUN_141b41e60((String_142796a40*)&temp);
    FUN_141b41e70(&out, buffer);
}
}   // namespace f4m_14279f040

// @f4 0x14279f820
namespace f4m_14279f820 {
extern char DAT_143082ee0[];
struct Owner_14279f820 {
    char pad00[0x10];
    char name[8];  // 10
};
struct Context_14279f820 {
    void* name;            // 00
    Owner_14279f820* owner;       // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082ee0) for the context's name and its owner's name.
void FUN_14279f820(Context_14279f820* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082ee0, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279f820

// @f4 0x14279f8c0
namespace f4m_14279f8c0 {
extern char DAT_143082f40[];
struct Owner_14279f8c0 {
    char pad00[0x10];
    char name[8];  // 10
};
struct Context_14279f8c0 {
    void* name;            // 00
    Owner_14279f8c0* owner;       // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082f40) for the context's name and its owner's name.
void FUN_14279f8c0(Context_14279f8c0* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082f40, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279f8c0

// @f4 0x14279f960
namespace f4m_14279f960 {
struct ErrorHandler_14279f960
{
    void* unk00;
    void* unk08;
    void* dispatcher;
};

struct Context_14279f960
{
    ErrorHandler_14279f960* handler;
    void** source;
    uint64_t unk10;
    uint8_t* status;
};

struct FixedString_14279f960
{
    void* data;
};

struct Lambda_14279f960
{
    void** flagAddress;
    uint64_t unk08;
    void** source;
};

struct ErrorMessage_14279f960
{
    const void* vtbl;
    Lambda_14279f960* capture;
    FixedString_14279f960 text;
    Lambda_14279f960 lambda;
};

extern "C" const void* const DAT_143083460[1];

extern "C" bool FUN_14279bdb0(ErrorHandler_14279f960* handler, void* flag, void* sourceData, uint32_t flags);
extern "C" void FUN_14270a120(ErrorMessage_14279f960* message);
extern "C" void FUN_141b41ca0(FixedString_14279f960* text);
extern "C" void FUN_14270a8f0(void* dispatcher, ErrorMessage_14279f960* message, uint32_t severity);
extern "C" void FUN_141b41e60(FixedString_14279f960* text);
extern "C" void FUN_14270a140(ErrorMessage_14279f960* message);

int FUN_14279f960(Context_14279f960* ctx, void* flag)
{
    if (flag == 0)
        return 1;

    void* sourceData = *ctx->source;
    if (FUN_14279bdb0(ctx->handler, flag, sourceData, 0))
        return 1;

    ErrorMessage_14279f960 message;
    message.lambda.flagAddress = &flag;
    message.lambda.unk08 = ctx->unk10;
    message.lambda.source = ctx->source;

    void* dispatcher = ctx->handler->dispatcher;

    FUN_14270a120(&message);
    message.vtbl = DAT_143083460;
    message.capture = &message.lambda;
    FUN_141b41ca0(&message.text);
    FUN_14270a8f0(dispatcher, &message, 2);
    FUN_141b41e60(&message.text);
    FUN_14270a140(&message);
    *ctx->status = 0;
    return 1;
}
}   // namespace f4m_14279f960

// @f4 0x14279fa50
namespace f4m_14279fa50 {
// An interned string: the pointer names a shared, reference-counted string block.
// src: RTTI (BSFixedString)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    void* data;  // 0x00
};

// A script object descriptor; the declared type name sits at offset 0x10.
// src: reasoned name (Papyrus type descriptor used in signature checks)
struct ScriptObjectInfo
{
    uint8_t padding[0x10];
    BSFixedString typeName;  // 0x10
};

// A wrapper that holds a pointer to a script object descriptor.
// src: reasoned name
struct ScriptObjectRef
{
    ScriptObjectInfo* object;  // 0x00
};

// A script function descriptor; its declared name is fetched virtually.
// src: reasoned name
class ScriptFunction
{
public:
    virtual void reservedSlot();
    virtual const BSFixedString* getName();
};

// The context captured when the loader detects an overridden function with a
// mismatched signature: the override, the defining object and the parent object.
// src: reasoned name
struct SignatureMismatchContext
{
    ScriptFunction** overrideFunction;  // 0x00
    ScriptObjectInfo* thisObject;       // 0x08
    ScriptObjectRef* parentObject;      // 0x10
};

// Returns the C string held by an interned string block.  src: modding community
extern "C" const char* FUN_141b41fe0(const BSFixedString* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Formats the loader's "overridden function has a different signature" diagnostic
// into outMessage.  src: STRING "Error: Overridden function"
void BSScript_LogOverriddenSignatureMismatch(SignatureMismatchContext* self, BSFixedString& outMessage)
{
    char buffer[0x400];
    const char* parent = FUN_141b41fe0(&self->parentObject->object->typeName);
    const char* object = FUN_141b41fe0(&self->thisObject->typeName);
    FormatTextBuffer(buffer, sizeof(buffer),
        "Error: Overridden function \"%s\" in object \"%s\" does not have the same signature as in parent object \"%s\".",
        FUN_141b41fe0((*self->overrideFunction)->getName()),
        object, parent);
    outMessage = buffer;
}
}   // namespace f4m_14279fa50

// @f4 0x14279fb20
namespace f4m_14279fb20 {
struct IFunction_14279fb20;
struct ObjectTypeInfo_14279fb20;
struct ErrorLogger_14279fb20;

struct LinkerProcessor_14279fb20
{
    uint8_t pad00[0x10];
    ErrorLogger_14279fb20* errorLogger;
};

struct FormatLambda_14279fb20
{
    const IFunction_14279fb20** function;
    ObjectTypeInfo_14279fb20* objectType;
};

struct BSFixedString_14279fb20
{
    const char* data;
};

struct CachedError_14279fb20
{
    const void* const* vptr;
    FormatLambda_14279fb20* lambda;
    BSFixedString_14279fb20 string;
};

struct Capture_14279fb20
{
    LinkerProcessor_14279fb20* processor;
    ObjectTypeInfo_14279fb20* objectType;
    bool* result;
};

extern const void* const DAT_143083478[];

bool FUN_14279bdb0(LinkerProcessor_14279fb20* processor, const IFunction_14279fb20* function, const ObjectTypeInfo_14279fb20* objectType, bool flag);
void FUN_14270a120(CachedError_14279fb20* error);
void FUN_14270a8f0(ErrorLogger_14279fb20* logger, const CachedError_14279fb20* error, uint32_t severity);
void FUN_14270a140(CachedError_14279fb20* error);
void FUN_141b41ca0(BSFixedString_14279fb20* string);
void FUN_141b41e60(BSFixedString_14279fb20* string);

// src: PC_PDB_2019 0x14279fb20
int FUN_14279fb20(Capture_14279fb20* self, const IFunction_14279fb20* apFunction)
{
    if (apFunction != 0 && !FUN_14279bdb0(self->processor, apFunction, self->objectType, true))
    {
        FormatLambda_14279fb20 lambda;
        lambda.function = &apFunction;
        lambda.objectType = self->objectType;
        ErrorLogger_14279fb20* logger = self->processor->errorLogger;
        CachedError_14279fb20 error;
        FUN_14270a120(&error);
        error.vptr = DAT_143083478;
        error.lambda = &lambda;
        FUN_141b41ca0(&error.string);
        FUN_14270a8f0(logger, &error, 2);
        FUN_141b41e60(&error.string);
        FUN_14270a140(&error);
        *self->result = false;
    }
    return 1;
}
}   // namespace f4m_14279fb20

// @f4 0x14279fc00
namespace f4m_14279fc00 {
struct BSFixedString_14279fc00 {
    void* data;
};

struct Inner_14279fc00 {
    virtual void Unk00();
    virtual void* GetA();
    virtual void Unk02();
    virtual void* GetB();
};

struct Outer_14279fc00 {
    Inner_14279fc00** unk00;
    void* unk08;
};

void* FUN_141b41fe0(void* object);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
BSFixedString_14279fc00& FUN_141b41e70(BSFixedString_14279fc00* self, const char* text);

extern const char DAT_143083010;

void FUN_14279fc00(Outer_14279fc00* outer, BSFixedString_14279fc00* result)
{
    void* a = FUN_141b41fe0((char*)outer->unk08 + 0x10);

    Inner_14279fc00* inner = *outer->unk00;
    void* b = FUN_141b41fe0(inner->GetB());

    Inner_14279fc00* inner2 = *outer->unk00;
    void* c = FUN_141b41fe0(inner2->GetA());

    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, &DAT_143083010, c, b, a);
    FUN_141b41e70(result, buffer);
}
}   // namespace f4m_14279fc00

// @f4 0x14279fcd0
namespace f4m_14279fcd0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(void* name);
extern const char DAT_143083080[];

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Object_14279fcd0
{
    void* first;    // 0x00
    void* second;   // 0x08
    void* third;    // 0x10

    void FUN_14279fcd0(BSFixedString* out);
};

void Object_14279fcd0::FUN_14279fcd0(BSFixedString* out)
{
    char buffer[0x400];
    const char* c = FUN_141b41fe0(third);
    const char* b = FUN_141b41fe0(second);
    const char* a = FUN_141b41fe0(first);
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143083080, a, b, c);
    *out = buffer;
}
}   // namespace f4m_14279fcd0

// @f4 0x14279fd80
namespace f4m_14279fd80 {
extern char DAT_1430830c0[];
struct Context_14279fd80 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x1430830c0) for the context's three names.
void FUN_14279fd80(Context_14279fd80* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_1430830c0, FUN_141b41fe0(context->a), FUN_141b41fe0(context->b), FUN_141b41fe0(context->c));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279fd80

// @f4 0x14279fe30
namespace f4m_14279fe30 {
extern char DAT_143083130[];
struct Context_14279fe30 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143083130) for the context's three names.
void FUN_14279fe30(Context_14279fe30* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143083130, FUN_141b41fe0(context->a), FUN_141b41fe0(context->b), FUN_141b41fe0(context->c));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279fe30

// @f4 0x14279fee0
namespace f4m_14279fee0 {
extern char DAT_1430831a0[];
struct Context_14279fee0 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x1430831a0) for the context's three names.
void FUN_14279fee0(Context_14279fee0* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_1430831a0, FUN_141b41fe0(context->a), FUN_141b41fe0(context->b), FUN_141b41fe0(context->c));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279fee0
