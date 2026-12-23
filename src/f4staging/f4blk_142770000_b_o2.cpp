// src/f4staging/f4blk_142770000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x14277b020
namespace f4m_14277b020 {
class BSFixedString;

void FUN_141b41e70(BSFixedString* string, const char* text); // assigns

struct Logger_14277b020;

void FUN_14270ac20(Logger_14277b020* logger, const char* format, uint32_t severity, char* buffer, uint32_t bufferSize);

struct State_14277b020
{
    uint8_t           unk00[0x10];
    Logger_14277b020* logger; // 0x10
};

struct Context_14277b020
{
    void FUN_14277b020(BSFixedString* message);

    State_14277b020* state; // 0x00
};

// Reports that a non-array variable was indexed and returns the formatted message.
void Context_14277b020::FUN_14277b020(BSFixedString* message)
{
    char buffer[0x400];
    FUN_14270ac20(state->logger, "Variable isn't an array and cannot be indexed", 2, buffer, sizeof(buffer));
    FUN_141b41e70(message, buffer);
}
}   // namespace f4m_14277b020

// @f4 0x14277b080
namespace f4m_14277b080 {
struct ErrorContext {
    uint64_t unk00;
    uint64_t unk08;
    void* messages;
};

struct ErrorReporter {
    ErrorContext* context;
};

void FUN_14270ac20(void* messages, const char* text, uint32_t severity, char* buffer, uint32_t bufferSize);
void FUN_141b41e70(void* result, const char* text);

// Formats the "index must be an integer" error and hands the text to result.
void FUN_14277b080(ErrorReporter* reporter, void* result) {
    char buffer[1024];
    FUN_14270ac20(reporter->context->messages, "Array element index must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(result, buffer);
}
}   // namespace f4m_14277b080

// @f4 0x14277b0f0
namespace f4m_14277b0f0 {
// A script variable: its type, then its value.
struct ScriptVariable {
    uint32_t FUN_1404de1a0() const;

    // The value as an integer, or 0 when the variable holds another type (3 is the integer type).
    int32_t GetInt() const { return FUN_1404de1a0() == 3 ? intValue : 0; }

    uint64_t type;
    int32_t intValue;
};

struct ResolvedItem;

struct ItemSource {
    void FUN_142779580(void* key, int32_t index, ResolvedItem** result);
};

// Looks an item up by a key and an index taken from a script variable.
struct IndexedLookup {
    ResolvedItem* FUN_14277b0f0(void* key);

    ScriptVariable* index;
    ItemSource* source;
};

// Returns the item the source has for the key at the variable's integer index, or null.
ResolvedItem* IndexedLookup::FUN_14277b0f0(void* key)
{
    int32_t itemIndex = index->GetInt();
    ResolvedItem* result = 0;
    source->FUN_142779580(key, itemIndex, &result);
    return result;
}
}   // namespace f4m_14277b0f0

// @f4 0x14277b160
namespace f4m_14277b160 {
struct Object_14277b160;
struct Object2_14277b160;

struct Object_14277b160
{
    Object2_14277b160* m0; // +0x0
};

struct Object2_14277b160
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1400244d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
Object_14277b160* FUN_1426ef470(void*);
void* FUN_142718050(void*);

void FUN_14277b160(void* apArg1, void* apArg2)
{
    Object_14277b160* result = (Object_14277b160*)FUN_1426ef470(apArg2);
    void* value6 = result->m0;
    if (result->m0 != 0)
    {
        Object2_14277b160* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m0);
        if (value2 != 0)
        {
            FUN_1400244d0(&value2->m10, 0);
            if (_InterlockedDecrement((long*)&value2->m0) == 0)
            {
                FUN_142718050(value2);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, value2, 0);
                return;
            }
        }
        value6 = value2;
    }
}
}   // namespace f4m_14277b160

// @f4 0x14277b1e0
namespace f4m_14277b1e0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// An intrusively counted object (count at +0) with a member at +0x10 that is reset below.
struct CountedObject_14277b1e0
{
	volatile long m_refCount;  // 00
	uint32_t      m_unk04;     // 04
	void*         m_unk08;     // 08
	void*         m_member10;  // 10
};

// Returns the global smart pointer to the object.
struct CountedPointer_14277b1e0;
CountedPointer_14277b1e0* FUN_1426ef470();
// The member's reset, given 0.
void FUN_1400244d0(void* a_member, unsigned int a_value);
// The object's destructor (not bound by name in the symbol map).
void FUN_142718050(CountedObject_14277b1e0* a_object);

// A smart pointer to the object: copying it takes a reference (the release is written out below).
struct CountedPointer_14277b1e0
{
	CountedObject_14277b1e0* m_object;

	CountedPointer_14277b1e0(const CountedPointer_14277b1e0& a_rhs) : m_object(a_rhs.m_object)
	{
		if (a_rhs.m_object)
			_InterlockedIncrement(&a_rhs.m_object->m_refCount);
	}
};

// Takes a reference to the current object, resets its member at +0x10, and drops the reference again; the last
// reference destroys the object and gives its memory back to the game's memory manager.
void FUN_14277b1e0()
{
	CountedPointer_14277b1e0 pointer(*FUN_1426ef470());

	if (pointer.m_object) {
		CountedObject_14277b1e0* object = pointer.m_object;
		FUN_1400244d0(&object->m_member10, 0);
		if (_InterlockedDecrement(&object->m_refCount) == 0) {
			FUN_142718050(object);
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(object, false);
		}
	}
}
}   // namespace f4m_14277b1e0

// @f4 0x14277b270
namespace f4m_14277b270 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

struct BSScriptVariable;
struct BSScriptArray;
struct BSScriptArrayPtr;

const BSScriptArrayPtr& FUN_1426ef470(const BSScriptVariable* apVar);
void FUN_142718050(BSScriptArray* apArray);
void FUN_141b0f450(void* apManager, int32_t* apInitState);
void FUN_141b0f2e0(void* apManager, void* apMemory, bool abAligned);

struct BSScriptArray {
    volatile long uiRefCount;
    uint32_t uiPad04[3];
    BSSpinLock kLock;
};

struct BSScriptArrayPtr {
    BSScriptArray* pObject;

    BSScriptArrayPtr(const BSScriptArrayPtr& arOther) {
        if (arOther.pObject) {
            pObject = arOther.pObject;
            _InterlockedIncrement(&pObject->uiRefCount);
        } else {
            pObject = 0;
        }
    }

    void Release() {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0) {
                FUN_142718050(pObject);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, pObject, false);
            }
        }
    }
};

void FUN_14277b270(void* apSelf, const BSScriptVariable& arLockVar)
{
    (void)apSelf;
    BSScriptArrayPtr spArray(FUN_1426ef470(&arLockVar));
    if (spArray.pObject) {
        spArray.pObject->kLock.Unlock();
    }
    spArray.Release();
}
}   // namespace f4m_14277b270

// @f4 0x14277b330
namespace f4m_14277b330 {
struct ScriptErrorSource
{
    void* unk00;
    void* unk08;
    void* stack;
};

void FUN_14270ac20(void* stack, const char* text, int severity, char* buffer, uint32_t bufferSize);
void FUN_141b41e70(BSFixedString& message, const char* text);

struct ArrayStartIndexError
{
    const ScriptErrorSource* source;

    void FUN_14277b330(BSFixedString& message) const;
};

// Builds the error text for a non-integer array start index.
void ArrayStartIndexError::FUN_14277b330(BSFixedString& message) const
{
    char buffer[1024];
    FUN_14270ac20(source->stack, "Array start index must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(message, buffer);
}
}   // namespace f4m_14277b330

// @f4 0x14277b390
namespace f4m_14277b390 {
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

// Reports "Variable isn't an array and cannot be searched".  src: STRING "Variable isn't an array and cannot be searched"
void FUN_14277b390(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't an array and cannot be searched", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b390

// @f4 0x14277b3f0
namespace f4m_14277b3f0 {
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

// Reports "Type of element to find doesn't match array element type".  src: STRING "Type of element to find doesn't match array element type"
void FUN_14277b3f0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Type of element to find doesn't match array element type", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b3f0

// @f4 0x14277b500
namespace f4m_14277b500 {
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

// Reports "Struct variable name must be a string".  src: STRING "Struct variable name must be a string"
void FUN_14277b500(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Struct variable name must be a string", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b500

// @f4 0x14277b560
namespace f4m_14277b560 {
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

// Reports "Array start index must be an integer".  src: STRING "Array start index must be an integer"
void FUN_14277b560(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array start index must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b560

// @f4 0x14277b5c0
namespace f4m_14277b5c0 {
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

// Reports "Variable isn't an array of structs and cannot be searched".  src: STRING "Variable isn't an array of structs and cannot be searched"
void FUN_14277b5c0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't an array of structs and cannot be searched", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b5c0

// @f4 0x14277b610
namespace f4m_14277b610 {
void FUN_141b41d70(void*, void*);

void* FUN_14277b610(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d70(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277b610

// @f4 0x14277b640
namespace f4m_14277b640 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, const char* text, int mode, void* out, int size);
extern "C" void* FUN_141b41e70(void* self, const char* text);
extern "C" const char DAT_143080540;

struct FUN_14277b640_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14277b640(FUN_14277b640_Struct* self, void* out)
{
    char buffer[0x400];
    char result[0x400];

    void* text = FUN_141b41fe0(reinterpret_cast<uint8_t*>(self) + 8);
    FUN_1400431d0(buffer, 0x400, &DAT_143080540, text);

    void* obj = *reinterpret_cast<void**>(self);
    void* vtableObj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    FUN_14270ac20(vtableObj, buffer, 2, result, 0x400);

    FUN_141b41e70(out, result);
}
}   // namespace f4m_14277b640

// @f4 0x14277b6e0
namespace f4m_14277b6e0 {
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

// Reports "Type of variable to find doesn't match struct variable type".  src: STRING "Type of variable to find doesn't match struct variable type"
void FUN_14277b6e0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Type of variable to find doesn't match struct variable type", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b6e0

// @f4 0x14277b750
namespace f4m_14277b750 {
// Compares two script variables captured by a BSScriptInternalCodeTasklet lambda.

struct BSScriptStruct;

struct BSScriptVariable {
    struct ComplexTypeInfo {
        unsigned int variableIndex; // src: reasoned
    };
    union {
        ComplexTypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } VarType;
    unsigned __int64 uiValue;
};

struct StructSmartPointer {
    BSScriptStruct* pPtr;
};

struct BSScriptStruct {
    volatile long uiRefCount;
    BSSpinLock StructLock;
    void* pType;
    unsigned char bConstructed;
    unsigned char bValid;
};

extern "C" {
StructSmartPointer* FUN_1426ef250(BSScriptVariable* var);
int FUN_1404de1a0(BSScriptVariable* var);
int FUN_142779cd0(void* tasklet, BSScriptVariable* var, const BSScriptVariable* other);
void FUN_14271b7e0(BSScriptStruct* self);
void FUN_141b0f450(void* buffer, unsigned int* fence);
void FUN_141b0f2e0(void* manager, void* memory, bool zero);
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
}

// src: PC_PDB_2019 0x14277b750 (real symbol <lambda_14bc8f35ebd88d5bb2deba19bd34df54>::operator(), BSScriptInternalCodeTasklet.obj;
// un-nameable static-lambda operator, so a reasoned name is used)
bool CompareBSScriptVariables(const BSScriptVariable* arVar, BSScriptVariable* a2)
{
    StructSmartPointer* ref = FUN_1426ef250(a2);
    BSScriptStruct* pPtr = nullptr;
    if (ref->pPtr != nullptr) {
        pPtr = ref->pPtr;
        _InterlockedIncrement(&pPtr->uiRefCount);
    }
    if (pPtr == nullptr)
        goto notFound;

    pPtr->StructLock.Lock();

    BSScriptVariable* compared = (BSScriptVariable*)pPtr
        + (unsigned __int64)arVar->VarType.pComplexTypeInfo->variableIndex + 2;

    int rawType = 0;
    bool equal = (*(const unsigned char*)arVar->uiValue != 0
                  && ((rawType = FUN_1404de1a0(compared)) == 0
                      || (((unsigned int)(compared->VarType.eRawType - 11) <= 6
                            || (compared->VarType.eRawType >= 0x12
                                && (compared->VarType.eRawType & 1) != 0)
                            || rawType == 1
                            || (unsigned int)(rawType - 6) <= 1)
                          && compared->uiValue == 0)))
                 || FUN_142779cd0(arVar[1].VarType.pComplexTypeInfo, compared,
                                  (const BSScriptVariable*)arVar[1].uiValue) == 0;

    pPtr->StructLock.Unlock();

    if (_InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        FUN_14271b7e0(pPtr);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, pPtr, false);
    }
    return equal;

notFound:
    return false;
}
}   // namespace f4m_14277b750

// @f4 0x14277b8a0
namespace f4m_14277b8a0 {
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

// Reports "Array add count must be an integer".  src: STRING "Array add count must be an integer"
void FUN_14277b8a0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array add count must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b8a0

// @f4 0x14277b900
namespace f4m_14277b900 {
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

// Reports "Variable isn't an array and cannot be added to".  src: STRING "Variable isn't an array and cannot be added to"
void FUN_14277b900(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't an array and cannot be added to", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277b900

// @f4 0x14277b960
namespace f4m_14277b960 {
struct ScriptErrorContext;
struct InternedString
{
    const char* text;
};

struct ScriptRuntime
{
    void* dispatch;
    void* scriptPolicy;
    ScriptErrorContext* errors;
};

struct ScriptInvocation
{
    ScriptRuntime* runtime;
};

void FUN_14270ac20(ScriptErrorContext* errors, const char* message, uint32_t severity,
                  char* buffer, uint32_t capacity);
InternedString& FUN_141b41e70(InternedString* result, const char* text);

void FUN_14277b960(ScriptInvocation* invocation, InternedString* result)
{
    char message[1024];
    FUN_14270ac20(invocation->runtime->errors,
                  "Cannot add values to an array with a negative or zero count",
                  2, message, sizeof(message));
    FUN_141b41e70(result, message);
}
}   // namespace f4m_14277b960

// @f4 0x14277b9d0
namespace f4m_14277b9d0 {
class BSFixedString;

int  FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(BSFixedString* string, const char* text); // assigns

struct Logger_14277b9d0;

void FUN_14270ac20(Logger_14277b9d0* logger, const char* format, uint32_t severity, char* buffer, uint32_t bufferSize);

struct State_14277b9d0
{
    uint8_t           unk00[0x10];
    Logger_14277b9d0* logger; // 0x10
};

struct Array_14277b9d0
{
    uint8_t  unk00[0x28];
    uint32_t size; // 0x28
};

struct Context_14277b9d0
{
    void FUN_14277b9d0(BSFixedString* message);

    Array_14277b9d0** array; // 0x00
    uint32_t*         count; // 0x08
    State_14277b9d0*  state; // 0x10
};

// Reports that the array cannot grow by the requested count and returns the formatted message.
void Context_14277b9d0::FUN_14277b9d0(BSFixedString* message)
{
    char format[0x400];
    FormatTextBuffer(format, sizeof(format), "Array has %u elements out of a maximum of %u and cannot be expanded to add %u more items",
                     (*array)->size, 0x80, *count);
    char buffer[0x400];
    FUN_14270ac20(state->logger, format, 2, buffer, sizeof(buffer));
    FUN_141b41e70(message, buffer);
}
}   // namespace f4m_14277b9d0

// @f4 0x14277ba80
namespace f4m_14277ba80 {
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

// Reports "Array insert position must be an integer".  src: STRING "Array insert position must be an integer"
void FUN_14277ba80(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array insert position must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277ba80

// @f4 0x14277bae0
namespace f4m_14277bae0 {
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

// Reports "Variable isn't an array and cannot be inserted into".  src: STRING "Variable isn't an array and cannot be inserted into"
void FUN_14277bae0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't an array and cannot be inserted into", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277bae0

// @f4 0x14277bb40
namespace f4m_14277bb40 {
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

// Reports "Cannot insert a value into an array with a negative index".  src: STRING "Cannot insert a value into an array with a negative index"
void FUN_14277bb40(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot insert a value into an array with a negative index", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277bb40

// @f4 0x14277bba0
namespace f4m_14277bba0 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct BSFixedString;
struct ScriptStack;

struct ErrorSource
{
    void* unk00;
    void* unk08;
    ScriptStack* stack;
};

void FUN_14270ac20(ScriptStack* stack, const char* text, uint32_t severity, char* buffer, uint32_t size);
void FUN_141b41e70(BSFixedString* string, const char* text);

struct ArrayFullError
{
    const ErrorSource* source;

    void FUN_14277bba0(BSFixedString* message) const;
};

// Builds the "array is full" error text (128-element limit), decorates it with the
// script stack, and stores the result in the message string.
void ArrayFullError::FUN_14277bba0(BSFixedString* message) const
{
    char text[1024];
    FormatTextBuffer(text, sizeof(text), "Array is full with %u elements and cannot be expanded to add more items", 128);
    char buffer[1024];
    FUN_14270ac20(source->stack, text, 2, buffer, sizeof(buffer));
    FUN_141b41e70(message, buffer);
}
}   // namespace f4m_14277bba0

// @f4 0x14277bc40
namespace f4m_14277bc40 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, const char* src, int mode, char* out, int outSize);
extern "C" void FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_143080830[];

struct FUN_14277bc40_Struct {
    uint32_t* unk00;
    uint32_t* unk08;
    uint64_t unk10;
};

extern "C" void FUN_14277bc40(FUN_14277bc40_Struct* self, void* out)
{
    uint32_t* p8 = self->unk08;
    uint32_t count = *p8;
    if (count != 0) {
        count = count - 1;
    } else {
        count = 0;
    }

    uint32_t* p0 = self->unk00;
    uint32_t value = *p0;

    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, DAT_143080830, value, count);

    uint64_t* p10 = reinterpret_cast<uint64_t*>(self->unk10);
    void* obj = reinterpret_cast<void*>(p10[2]);

    char outBuffer[0x400];
    FUN_14270ac20(obj, buffer, 2, outBuffer, 0x400);

    FUN_141b41e70(out, outBuffer);
}
}   // namespace f4m_14277bc40

// @f4 0x14277bcf0
namespace f4m_14277bcf0 {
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

// Reports "Variable isn't an array and cannot be removed from".  src: STRING "Variable isn't an array and cannot be removed from"
void FUN_14277bcf0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't an array and cannot be removed from", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277bcf0

// @f4 0x14277bd50
namespace f4m_14277bd50 {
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

// Reports "Array remove position must be an integer".  src: STRING "Array remove position must be an integer"
void FUN_14277bd50(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array remove position must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277bd50

// @f4 0x14277bdb0
namespace f4m_14277bdb0 {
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

// Reports "Array remove count must be an integer".  src: STRING "Array remove count must be an integer"
void FUN_14277bdb0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Array remove count must be an integer", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277bdb0

// @f4 0x14277be10
namespace f4m_14277be10 {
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

// Reports "Variable isn't an array and cannot be removed from".  src: STRING "Variable isn't an array and cannot be removed from"
void FUN_14277be10(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't an array and cannot be removed from", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277be10

// @f4 0x14277be70
namespace f4m_14277be70 {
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

// Reports "Cannot remove values from an array with a negative index".  src: STRING "Cannot remove values from an array with a negative index"
void FUN_14277be70(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot remove values from an array with a negative index", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277be70

// @f4 0x14277bed0
namespace f4m_14277bed0 {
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

// Reports "Cannot remove values from an array with a negative or zero count".  src: STRING "Cannot remove values from an array with a negative or zero count"
void FUN_14277bed0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot remove values from an array with a negative or zero count", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277bed0

// @f4 0x14277bf40
namespace f4m_14277bf40 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, const char* src, int mode, char* out, int outSize);
extern "C" void FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_1430809c8[];

struct FUN_14277bc40_Struct {
    uint32_t* unk00;
    uint32_t* unk08;
    uint64_t unk10;
};

extern "C" void FUN_14277bf40(FUN_14277bc40_Struct* self, void* out)
{
    uint32_t* p8 = self->unk08;
    uint32_t count = *p8;
    if (count != 0) {
        count = count - 1;
    } else {
        count = 0;
    }

    uint32_t* p0 = self->unk00;
    uint32_t value = *p0;

    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, DAT_1430809c8, value, count);

    uint64_t* p10 = reinterpret_cast<uint64_t*>(self->unk10);
    void* obj = reinterpret_cast<void*>(p10[2]);

    char outBuffer[0x400];
    FUN_14270ac20(obj, buffer, 2, outBuffer, 0x400);

    FUN_141b41e70(out, outBuffer);
}
}   // namespace f4m_14277bf40

// @f4 0x14277bff0
namespace f4m_14277bff0 {
struct ScriptStack;
struct BSFixedString;

void FUN_14270ac20(ScriptStack* stack, const char* text, int severity, char* buffer, uint32_t bufferSize);
void FUN_141b41e70(BSFixedString* message, const char* text);

struct StackHolder
{
    void* unk00;
    void* unk08;
    ScriptStack* stack;
};

struct ClearArrayErrorCapture
{
    const StackHolder* source;

    void FUN_14277bff0(BSFixedString* message) const;
};

// Formats the "cannot clear a non-array variable" script error for the captured stack into a message string.
void ClearArrayErrorCapture::FUN_14277bff0(BSFixedString* message) const
{
    char buffer[1024];
    FUN_14270ac20(source->stack, "Variable isn't an array and cannot cleared", 2, buffer, sizeof(buffer));
    FUN_141b41e70(message, buffer);
}
}   // namespace f4m_14277bff0
