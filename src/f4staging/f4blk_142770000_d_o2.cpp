// src/f4staging/f4blk_142770000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14277d9b0
namespace f4m_14277d9b0 {
extern char DAT_143080f78;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277d9b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143080f78;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277d9b0

// @f4 0x14277da30
namespace f4m_14277da30 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_143081068[];

void FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);
void FUN_141b41ca0(FixedString* text);
void FUN_141b41e60(FixedString* text);
void FUN_14270a8f0(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void FUN_14277da30(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    FUN_14270a120(&error);
    error.message = message;
    error.dispatch = DAT_143081068;
    FUN_141b41ca0(&error.cachedText);
    FUN_14270a8f0(log, &error, severity);
    FUN_141b41e60(&error.cachedText);
    FUN_14270a140(&error);
}
}   // namespace f4m_14277da30

// @f4 0x14277dab0
namespace f4m_14277dab0 {
extern char DAT_1430810f8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277dab0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430810f8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277dab0

// @f4 0x14277db30
namespace f4m_14277db30 {
extern char DAT_143080f48;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277db30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143080f48;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277db30

// @f4 0x14277dbb0
namespace f4m_14277dbb0 {
extern char DAT_143081170;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277dbb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143081170;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277dbb0

// @f4 0x14277dc30
namespace f4m_14277dc30 {
extern char DAT_143081278;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277dc30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143081278;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277dc30

// @f4 0x14277dcb0
namespace f4m_14277dcb0 {
struct ScriptLog;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* vtable;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_143080f18[];

CachedErrorMessage* FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);
FixedString* FUN_141b41ca0(FixedString* text);
void FUN_141b41e60(FixedString* text);
void FUN_14270a8f0(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void FUN_14277dcb0(ScriptLog* log, const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    FUN_14270a120(&error);
    error.message = message;
    error.vtable = DAT_143080f18;
    FUN_141b41ca0(&error.cachedText);
    FUN_14270a8f0(log, &error, severity);
    FUN_141b41e60(&error.cachedText);
    FUN_14270a140(&error);
}
}   // namespace f4m_14277dcb0

// @f4 0x14277dd30
namespace f4m_14277dd30 {
// Forward declarations for types not in shared headers

struct BSScript_ICachedErrorMessage_vtbl;  // src: PDB 1.10.155

struct BSScript_ICachedErrorMessage  // src: PDB 1.10.155
{
    BSScript_ICachedErrorMessage_vtbl *__vftable;
};

struct CachedErrorMessageImpl_lambda : BSScript_ICachedErrorMessage  // src: reasoned
{
    const void *m_functor;
};

struct BSScript_ErrorLogger;  // src: PDB 1.10.155

struct PostErrorLocals  // src: reasoned
{
    CachedErrorMessageImpl_lambda cachedMsg;
    BSFixedString fixedStr;
};

// Callee declarations
extern void __fastcall FUN_14270a120(BSScript_ICachedErrorMessage *pThis);
extern void __fastcall FUN_14270a140(BSScript_ICachedErrorMessage *pThis);
extern void __fastcall FUN_141b41ca0(BSFixedString *pThis);
extern void __fastcall FUN_141b41e60(BSFixedString *pThis);
extern void __fastcall FUN_14270a8f0(BSScript_ErrorLogger *pThis, BSScript_ICachedErrorMessage *pError, unsigned int aSeverity);

// Vtable for CachedErrorMessageImpl lambda
extern const void *DAT_143081020;

void __fastcall FUN_14277dd30(
    BSScript_ErrorLogger *pThis,
    const void *aFunctorOrString,
    unsigned int aSeverity)
{
    PostErrorLocals locals;

    FUN_14270a120(&locals.cachedMsg);
    locals.cachedMsg.__vftable = (BSScript_ICachedErrorMessage_vtbl *)&DAT_143081020;
    locals.cachedMsg.m_functor = aFunctorOrString;
    FUN_141b41ca0(&locals.fixedStr);
    FUN_14270a8f0(pThis, &locals.cachedMsg, aSeverity);
    FUN_141b41e60(&locals.fixedStr);
    FUN_14270a140(&locals.cachedMsg);
}
}   // namespace f4m_14277dd30

// @f4 0x14277ddb0
namespace f4m_14277ddb0 {
extern char DAT_1430813e0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277ddb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430813e0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277ddb0

// @f4 0x14277de30
namespace f4m_14277de30 {
extern char DAT_143081260;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277de30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143081260;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277de30

// @f4 0x14277deb0
namespace f4m_14277deb0 {
extern char DAT_1430813c8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277deb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430813c8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277deb0

// @f4 0x14277df30
namespace f4m_14277df30 {
extern char DAT_1430812c0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277df30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430812c0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277df30

// @f4 0x14277dfb0
namespace f4m_14277dfb0 {
extern char DAT_143081428;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14277dfb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143081428;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14277dfb0
