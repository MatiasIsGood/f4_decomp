// src/f4staging/f4blk_142790000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x14279d350
namespace f4m_14279d350 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Inner_14279d350
{
    char pad00[0xc0];
    char name[8];       // 0xc0 BSFixedString
};

const char* FUN_141b41fe0(const void* fixedString) throw();
extern const char DAT_143082a68[];

struct Ctx_14279d350
{
    const void* first;          // 0x00
    Inner_14279d350* second;    // 0x08

    void FUN_14279d350(BSFixedString* out);
};

void Ctx_14279d350::FUN_14279d350(BSFixedString* out)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143082a68, FUN_141b41fe0(first), FUN_141b41fe0(second->name));
    *out = buffer;
}
}   // namespace f4m_14279d350

// @f4 0x14279d3f0
namespace f4m_14279d3f0 {
extern uint8_t DAT_143082ab0[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14279d3f0(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(*(int64_t *)argument1[2] + 0x20));
  value2 = FUN_141b41fe0((uint64_t)(argument1[1] + 0xc0));
  value3 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082ab0),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279d3f0

// @f4 0x14279d4b0
namespace f4m_14279d4b0 {
extern uint8_t DAT_143082b20[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14279d4b0(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(*(int64_t *)argument1[2] + 0x20));
  value2 = FUN_141b41fe0((uint64_t)(argument1[1] + 0xc0));
  value3 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082b20),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279d4b0

// @f4 0x14279d570
namespace f4m_14279d570 {
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct ScriptObjectType
{
    uint8_t typeData[0xc0];
    FixedString name;
};

struct UnlinkedPropertyError
{
    const FixedString* property;
    const ScriptObjectType* objectType;
};

const char* FUN_141b41fe0(const FixedString* string);
int FUN_1400431d0(char* output, size_t capacity, const char* format, ...);
void FUN_141b41e70(FixedString* output, const char* text);

void FUN_14279d570(const UnlinkedPropertyError* error, FixedString* output)
{
    char message[1024];
    const char* objectName = FUN_141b41fe0(&error->objectType->name);
    const char* propertyName = FUN_141b41fe0(error->property);
    FUN_1400431d0(message, sizeof(message), "Error: Property \"%s\" missing on unlinked object \"%s\".",
                  propertyName, objectName);
    FUN_141b41e70(output, message);
}
}   // namespace f4m_14279d570

// @f4 0x14279d7d0
namespace f4m_14279d7d0 {
extern char DAT_143082bb0[];
struct Owner_14279d7d0 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279d7d0 {
    void* name;            // 00
    Owner_14279d7d0* owner;       // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082bb0) for the context's name and its owner's name.
void FUN_14279d7d0(Context_14279d7d0* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082bb0, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279d7d0

// @f4 0x14279d870
namespace f4m_14279d870 {
const char* FUN_141b41fe0(const BSFixedString* string);
void FUN_141b41e70(BSFixedString* string, const char* text);
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Script state; its name comes first.
struct ScriptState
{
    BSFixedString name;
};

// Script class; only its name is used here.
struct ScriptClass
{
    uint8_t pad00[0xc0];
    BSFixedString name;  // 0xc0
};

// Attempt to define a state in a class.
struct StateDefinition
{
    ScriptState* state;   // 0x00
    ScriptClass* owner;   // 0x08

    void FUN_14279d870(BSFixedString& message);
};

// Builds the error reported when the owning class is still unlinked and const.
void StateDefinition::FUN_14279d870(BSFixedString& message)
{
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer),
        "Error: State \"%s\" cannot be defined in unlinked class \"%s\" because the class is const.",
        FUN_141b41fe0(&state->name), FUN_141b41fe0(&owner->name));
    FUN_141b41e70(&message, buffer);
}
}   // namespace f4m_14279d870

// @f4 0x14279d910
namespace f4m_14279d910 {
extern char DAT_143082c68[];
struct Owner_14279d910 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279d910 {
    void* name;            // 00
    Owner_14279d910* owner;       // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082c68) for the context's name and its owner's name.
void FUN_14279d910(Context_14279d910* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082c68, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279d910

// @f4 0x14279d9c0
namespace f4m_14279d9c0 {
extern const unsigned char DAT_143083370[];

struct BSScript_IFunction;
struct BSScript_LinkerProcessorType;
struct BSScript_UnlinkedTypes_Object;
struct BSScript_ErrorLogger;

// src: PDB 1.10.155
struct BSScript_UnlinkedTypes_Function
{
    BSFixedString sReturnType;
};

// src: PDB 1.10.155
struct BSScript_LinkerProcessorType
{
    char pad[0x10];
    BSScript_ErrorLogger* pErrorLogger;
};

// src: PDB 1.10.155
struct LambdaCapture
{
    BSScript_LinkerProcessorType* pLinker;
    BSScript_UnlinkedTypes_Object* pUnlinkedClass;
    const BSFixedString* pStateName;
    const char* pLinkedType;
    bool* pbFuncsValid;
};

// src: PDB 1.10.155
struct SmartPointer_IFunction
{
    BSScript_IFunction* pPtr;
};

// src: PDB 1.10.155
struct BSScript_ICachedErrorMessage
{
    const void* pVftable;
    void* pMessages;
};

// src: PDB 1.10.155
struct BSScript_IFunctionType
{
    void** pVftable;
    volatile long refCount;
};

// src: PDB 1.10.155
struct ScrapAllocation
{
    void* pHeap;
};

// src: PDB 1.10.155
struct ErrorContext
{
    BSScript_ICachedErrorMessage error;
    BSFixedString emptyName;
    void* messageArgs[3];
};

extern "C"
{
    bool FUN_14279b4e0(BSScript_LinkerProcessorType* pLinker,
                       const BSScript_UnlinkedTypes_Object* pUnlinkedClass,
                       BSScript_UnlinkedTypes_Function* pFunc,
                       BSFixedString* pReturnType,
                       const BSFixedString* pStateName,
                       const void* pHashMap,
                       SmartPointer_IFunction* pOutFunc);

    void FUN_14279bff0(BSScript_LinkerProcessorType* pLinker,
                       SmartPointer_IFunction* pFunc,
                       const void* pLinkedType);

    void FUN_14270a120(BSScript_ICachedErrorMessage* pMsg);
    void FUN_14270a140(BSScript_ICachedErrorMessage* pMsg);

    void FUN_141b41ca0(BSFixedString* pString);
    void FUN_141b41e60(BSFixedString* pString);

    void FUN_14270a8f0(BSScript_ErrorLogger* pLogger,
                       BSScript_ICachedErrorMessage* pMsg,
                       int severity);

    void FUN_1427089f0(BSScript_UnlinkedTypes_Function* pFunc);
    void FUN_141b14580(void* pHeap, void* pBlock);
}

// <lambda_0ab67797c4ab6f588294c434ebbe7fff>::operator()  // src: PC_PDB_2019 0x14279d9c0
__int64 FUN_14279d9c0(LambdaCapture* pCapture,
                      BSScript_UnlinkedTypes_Function* pUnlinkedFunc,
                      BSScript_UnlinkedTypes_Function* pFunc)
{
    if (pFunc)
    {
        SmartPointer_IFunction func;
        func.pPtr = nullptr;

        if (!FUN_14279b4e0(pCapture->pLinker,
                           pCapture->pUnlinkedClass,
                           pFunc,
                           &pUnlinkedFunc->sReturnType,
                           pCapture->pStateName,
                           pCapture->pLinkedType + 0xd8,
                           &func))
        {
            ErrorContext ctx;
            ctx.messageArgs[0] = pUnlinkedFunc;
            ctx.messageArgs[1] = (void*)pCapture->pStateName;
            ctx.messageArgs[2] = (void*)pCapture->pUnlinkedClass;

            BSScript_ErrorLogger* pLogger = pCapture->pLinker->pErrorLogger;
            FUN_14270a120(&ctx.error);
            ctx.error.pVftable = DAT_143083370;
            ctx.error.pMessages = ctx.messageArgs;

            FUN_141b41ca0(&ctx.emptyName);
            FUN_14270a8f0(pLogger, &ctx.error, 2);
            FUN_141b41e60(&ctx.emptyName);
            FUN_14270a140(&ctx.error);

            *pCapture->pbFuncsValid = false;
        }

        if (*pCapture->pbFuncsValid)
            FUN_14279bff0(pCapture->pLinker, &func, pCapture->pLinkedType);

        FUN_1427089f0(pFunc);

        ScrapAllocation* allocation =
            (ScrapAllocation*)((char*)pFunc - sizeof(ScrapAllocation));
        FUN_141b14580(allocation->pHeap, allocation);

        BSScript_IFunctionType* pFunction = (BSScript_IFunctionType*)func.pPtr;
        if (pFunction && _InterlockedDecrement(&pFunction->refCount) == 0)
        {
            void(__fastcall* pDestructor)(BSScript_IFunctionType*, int) =
                (void(__fastcall*)(BSScript_IFunctionType*, int))pFunction->pVftable[0];
            pDestructor(pFunction, 1);
        }
    }
    return 1;
}
}   // namespace f4m_14279d9c0

// @f4 0x14279db20
namespace f4m_14279db20 {
extern uint8_t DAT_143082ca0[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14279db20(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[2] + 0xc0));
  value2 = FUN_141b41fe0((uint64_t)(argument1[1]));
  value3 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082ca0),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279db20

// @f4 0x14279dbd0
namespace f4m_14279dbd0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_142701850(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_14279dbd0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_142701850(apThis->u0, auiArg1, auiArg1);
	return 1;
}
}   // namespace f4m_14279dbd0

// @f4 0x14279df40
namespace f4m_14279df40 {
extern "C" {
void FUN_140046a20(void* target, void* arg);
void FUN_141b41ca0(void* guard);
void FUN_141b41e60(void* guard);
void FUN_14270a120(void* message);
void FUN_14270a140(void* message);
void FUN_14270a8f0(void* receiver, void* message, uint32_t count);
extern char DAT_1430833a0;
}

struct ScriptCallContext { void* holders; void* receiverHolder; void* capture; };
struct Holder { void* value; };
struct ReceiverHolder { void* padding0; void* padding1; void* receiver; };
struct MessageCapture { void* argument; void* captured; };
struct CachedMessage { void* vtable; MessageCapture* capture; };
struct MessageGuard { void* owner; void* reserved; };

struct CallFrame {
    MessageCapture capture;
    CachedMessage message;
    MessageGuard guard;
};

int FUN_14279df40(ScriptCallContext* context, void* argument)
{
    Holder* holder = (Holder*)context->holders;
    FUN_140046a20((char*)holder->value + 0x20, argument);

    CallFrame frame;
    frame.capture.argument = argument;
    frame.capture.captured = context->capture;

    ReceiverHolder* receiverHolder = (ReceiverHolder*)context->receiverHolder;
    void* receiver = receiverHolder->receiver;

    FUN_14270a120(&frame.message);
    frame.message.vtable = &DAT_1430833a0;
    frame.message.capture = &frame.capture;
    FUN_141b41ca0(&frame.guard);

    FUN_14270a8f0(receiver, &frame.message, 1);
    FUN_141b41e60(&frame.guard);
    FUN_14270a140(&frame.message);
    return 1;
}
}   // namespace f4m_14279df40
