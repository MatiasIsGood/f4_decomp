// src/f4staging/f4blk_142770000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x14277c050
namespace f4m_14277c050 {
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

// Reports "Cannot create a struct into a non-struct variable".  src: STRING "Cannot create a struct into a non-struct variable"
void FUN_14277c050(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot create a struct into a non-struct variable", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277c050

// @f4 0x14277c0b0
namespace f4m_14277c0b0 {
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

// Reports "Variable isn't a struct and therefore has no member variables".  src: STRING "Variable isn't a struct and therefore has no member variables"
void FUN_14277c0b0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Variable isn't a struct and therefore has no member variables", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277c0b0

// @f4 0x14277c120
namespace f4m_14277c120 {
struct Context_14277c120 {
    void* names;   // 00
    void* table;   // 08
};
void FUN_141b41ca0(void* name);
void FUN_142788e70(void* names, void* name);
void FUN_142779830(void* table, void* key, void* name, void** result);
void FUN_141b41e60(void* name);

// Looks the key up (FUN_142779830) under the context's current name (FUN_142788e70); null when not found.
void* FUN_14277c120(Context_14277c120* context, void* key)
{
    char name[8];
    FUN_141b41ca0(name);
    FUN_142788e70(context->names, name);
    void* result = 0;
    FUN_142779830(context->table, key, name, &result);
    FUN_141b41e60(name);
    return result;
}
}   // namespace f4m_14277c120

// @f4 0x14277c190
namespace f4m_14277c190 {
struct Object_14277c190;
struct Object2_14277c190;

struct Object_14277c190
{
    Object2_14277c190* m0; // +0x0
};

struct Object2_14277c190
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1400244d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
Object_14277c190* FUN_1426ef250(void*);
void* FUN_14271b7e0(void*);

void FUN_14277c190(void* apArg1, void* apArg2)
{
    Object_14277c190* result = (Object_14277c190*)FUN_1426ef250(apArg2);
    void* value6 = result->m0;
    if (result->m0 != 0)
    {
        Object2_14277c190* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m0);
        if (value2 != 0)
        {
            FUN_1400244d0(&value2->m4, 0);
            if (_InterlockedDecrement((long*)&value2->m0) == 0)
            {
                FUN_14271b7e0(value2);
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
}   // namespace f4m_14277c190

// @f4 0x14277c210
namespace f4m_14277c210 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// An intrusively counted object (count at +0) with a member at +4 that is reset below.
struct CountedObject_14277c210
{
	volatile long m_refCount;  // 00
	uint32_t      m_member04;  // 04
};

// Returns the global smart pointer to the object.
struct CountedPointer_14277c210;
CountedPointer_14277c210* FUN_1426ef250();
// The member's reset, given 0.
void FUN_1400244d0(void* a_member, unsigned int a_value);
// The object's destructor (not bound by name in the symbol map).
void FUN_14271b7e0(CountedObject_14277c210* a_object);

// A smart pointer to the object: copying it takes a reference (the release is written out below).
struct CountedPointer_14277c210
{
	CountedObject_14277c210* m_object;

	CountedPointer_14277c210(const CountedPointer_14277c210& a_rhs) : m_object(a_rhs.m_object)
	{
		if (a_rhs.m_object)
			_InterlockedIncrement(&a_rhs.m_object->m_refCount);
	}
};

// Takes a reference to the current object, resets its member at +4, and drops the reference again; the last
// reference destroys the object and gives its memory back to the game's memory manager.
void FUN_14277c210()
{
	CountedPointer_14277c210 pointer(*FUN_1426ef250());

	if (pointer.m_object) {
		CountedObject_14277c210* object = pointer.m_object;
		FUN_1400244d0(&object->m_member04, 0);
		if (_InterlockedDecrement(&object->m_refCount) == 0) {
			FUN_14271b7e0(object);
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(object, false);
		}
	}
}
}   // namespace f4m_14277c210

// @f4 0x14277c2a0
namespace f4m_14277c2a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_14271b7e0(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct Struct {
    long refCount;
    BSSpinLock lock;
};

struct StructPtr {
    Struct* ptr;
};

StructPtr* FUN_1426ef250(void* var);

void FUN_14277c2a0(void* closure, void* var)
{
    StructPtr* result = FUN_1426ef250(var);
    Struct* value6 = result->ptr;
    if (result->ptr != 0)
    {
        Struct* value2 = result->ptr;
        _InterlockedIncrement(&result->ptr->refCount);
        if (value2 != 0)
        {
            value2->lock.Unlock();
            if (_InterlockedDecrement(&value2->refCount) == 0)
            {
                FUN_14271b7e0(value2);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, value2, 0);
            }
        }
        value6 = value2;
    }
}
}   // namespace f4m_14277c2a0

// @f4 0x14277c350
namespace f4m_14277c350 {
void FUN_141b41d70(void*, void*);

void* FUN_14277c350(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d70(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277c350

// @f4 0x14277c380
namespace f4m_14277c380 {
struct LocalizationService;

struct FixedString
{
    const void* entry;
};

struct ScriptMessageOwner
{
    void* dispatch;
    void* scriptState;
    LocalizationService* localization;
};

struct AssignmentError
{
    ScriptMessageOwner* owner;
    FixedString variableName;
};

const char* FUN_141b41fe0(const FixedString* string);
int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
void FUN_14270ac20(LocalizationService* localization, const char* source,
                   uint32_t options, char* destination, uint32_t capacity);
FixedString* FUN_141b41e70(FixedString* string, const char* text);

void FUN_14277c380(const AssignmentError* error, FixedString& message)
{
    char source[1024];
    char translated[1024];
    FUN_1400431d0(source, sizeof(source),
                  "Assigning None to a non-object variable named \"%s\"",
                  FUN_141b41fe0(&error->variableName));
    FUN_14270ac20(error->owner->localization, source, 1, translated, sizeof(translated));
    FUN_141b41e70(&message, translated);
}
}   // namespace f4m_14277c380

// @f4 0x14277c410
namespace f4m_14277c410 {
void FUN_141b41d70(void*, void*);

void* FUN_14277c410(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d70(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277c410

// @f4 0x14277c440
namespace f4m_14277c440 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, const char* text, int mode, void* out, int size);
extern "C" void* FUN_141b41e70(void* self, const char* text);
extern "C" const char DAT_143080b08;

struct FUN_14277b640_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14277c440(FUN_14277b640_Struct* self, void* out)
{
    char buffer[0x400];
    char result[0x400];

    void* text = FUN_141b41fe0(reinterpret_cast<uint8_t*>(self) + 8);
    FUN_1400431d0(buffer, 0x400, &DAT_143080b08, text);

    void* obj = *reinterpret_cast<void**>(self);
    void* vtableObj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    FUN_14270ac20(vtableObj, buffer, 2, result, 0x400);

    FUN_141b41e70(out, result);
}
}   // namespace f4m_14277c440

// @f4 0x14277c4d0
namespace f4m_14277c4d0 {
void FUN_141b41d70(void*, void*);

void* FUN_14277c4d0(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d70(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14277c4d0

// @f4 0x14277c500
namespace f4m_14277c500 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, void* a, uint32_t b, void* c, uint32_t d);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" char DAT_143080b40;

struct Cls_14277c500 {
    void* vtable;
};

extern "C" void* FUN_14277c500(Cls_14277c500* self, void* out)
{
    void* rax = FUN_141b41fe0(reinterpret_cast<uint8_t*>(self) + 8);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, &DAT_143080b40, rax);
    void* vtable = self->vtable;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    char buffer2[0x400];
    FUN_14270ac20(fn, buffer, 1, buffer2, 0x400);
    return FUN_141b41e70(out, buffer2);
}
}   // namespace f4m_14277c500

// @f4 0x14277c5a0
namespace f4m_14277c5a0 {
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

// Reports "Self variable is read-only, cannot assign a value to it".  src: STRING "Self variable is read-only, cannot assign a value to it"
void FUN_14277c5a0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Self variable is read-only, cannot assign a value to it", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277c5a0

// @f4 0x14277c600
namespace f4m_14277c600 {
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

// Reports "Cannot set an object to a non-string state".  src: STRING "Cannot set an object to a non-string state"
void FUN_14277c600(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot set an object to a non-string state", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277c600

// @f4 0x14277c650
namespace f4m_14277c650 {
// A small list header: cleared as a pointer and as a count.
struct List_14277c650
{
    void Clear()
    {
        head = NULL;
        count = 0;
        tail = NULL;
    }

    union
    {
        void*    head;  // 0x00
        uint32_t count; // 0x00
    };
    void* tail;         // 0x08
};

void FUN_1426f0fb0(List_14277c650* list, void* source);

struct Object_14277c650
{
    Object_14277c650* FUN_14277c650(void* owner, void* source, void* const* extra); // constructor

    void*          owner; // 0x00
    List_14277c650 list;  // 0x08
    void*          extra; // 0x18
};

Object_14277c650* Object_14277c650::FUN_14277c650(void* o, void* source, void* const* e)
{
    owner = o;
    list.Clear();
    FUN_1426f0fb0(&list, source);
    extra = *e;
    return this;
}
}   // namespace f4m_14277c650

// @f4 0x14277c6a0
namespace f4m_14277c6a0 {
extern uint8_t DAT_143080bf0[];

void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41ca0(uint64_t);
void FUN_141b41e60(uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);
uint64_t FUN_141b41fe0(uint64_t);
void FUN_14270ac20(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);
void FUN_142710580(uint64_t, uint64_t);

void FUN_14277c6a0(int64_t *arg1, uint64_t arg2)
{
    uint64_t value1;
    uint64_t value2;
    uint8_t value3 [8];
    uint8_t value4 [8];
    uint8_t value5 [1024];
    uint8_t value6 [1024];

    FUN_141b41ca0((uint64_t)(value4));
    FUN_141b41ca0((uint64_t)(value3));
    FUN_142710580((uint64_t)(arg1 + 1), (uint64_t)(value4));
    FUN_142710580((uint64_t)(arg1 + 3), (uint64_t)(value3));
    value1 = FUN_141b41fe0((uint64_t)(value3));
    value2 = FUN_141b41fe0((uint64_t)(value4));
    FUN_1400431d0((uint64_t)(value5), (uint64_t)(0x400), (uint64_t)(DAT_143080bf0), (uint64_t)(value2), (uint64_t)(value1));
    FUN_14270ac20((uint64_t)(*(uint64_t *)(*arg1 + 0x10)), (uint64_t)(value5), (uint64_t)(2), (uint64_t)(value6), (uint32_t)(0x400));
    FUN_141b41e70((uint64_t)(arg2), (uint64_t)(value6));
    FUN_141b41e60((uint64_t)(value3));
    FUN_141b41e60((uint64_t)(value4));
    return;
}
}   // namespace f4m_14277c6a0

// @f4 0x14277c7b0
namespace f4m_14277c7b0 {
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

// Reports "Cannot access a variable of a None struct".  src: STRING "Cannot access a variable of a None struct"
void FUN_14277c7b0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot access a variable of a None struct", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277c7b0

// @f4 0x14277c820
namespace f4m_14277c820 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct FUN_14277c820_Name {
    char unknown0[0x10];
    char text[8];
};

struct FUN_14277c820_Sink {
    char unknown0[0x10];
    void* handler;
};

struct FUN_14277c820_Owner {
    FUN_14277c820_Name** name;
    void* object;
    FUN_14277c820_Sink* sink;

    void FUN_14277c820(BSFixedString* result);
};

const char* FUN_141b41fe0(void* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_14270ac20(void* handler, const char* text, int mode, char* output, uint32_t outputSize);

extern const char DAT_143080da8[];

// Builds a formatted description from the object and owner names, passes it through the handler and stores the result.
void FUN_14277c820_Owner::FUN_14277c820(BSFixedString* result)
{
    char formatted[0x400];
    char output[0x400];
    const char* objectName = FUN_141b41fe0(object);
    const char* ownerName = FUN_141b41fe0((char*)*name + 0x10);
    FormatTextBuffer(formatted, sizeof(formatted), DAT_143080da8, ownerName, objectName);
    FUN_14270ac20(sink->handler, formatted, 2, output, sizeof(output));
    *result = output;
}
}   // namespace f4m_14277c820

// @f4 0x14277c8e0
namespace f4m_14277c8e0 {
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

// Reports "Cannot access a member variable of a non-struct variable".  src: STRING "Cannot access a member variable of a non-struct variable"
void FUN_14277c8e0(Caller* caller, Output* out)
{
    char buffer[0x400];
    FUN_14270ac20(caller->machine->log, "Cannot access a member variable of a non-struct variable", 2, buffer, sizeof(buffer));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14277c8e0

// @f4 0x14277c950
namespace f4m_14277c950 {
// Real name (Bethesda 1.10.155 PDB, ported by identical body): the error-message
// lambda of BSScript::Internal::CodeTasklet::FindArrayElementImpl. It formats the
// "array start index out of range" error with the current stack trace and appends
// it to the cached message string.  // src: PDB 1.10.155

extern const char DAT_143080e20[];  // "Array start index %d is out of range (%d-%u)"  // src: STRING

// The dynamic array of script variables at the tail of BSScript::Array.
// src: PDB 1.10.155
struct ScriptArrayElements
{
    void* data;             // +0x00
    uint32_t capacity;      // +0x08
    uint32_t pad0C;         // +0x0C
    uint32_t size;          // +0x10 element count
    uint32_t pad14;         // +0x14
};

// BSScript::Array, as far as the element count is concerned.  // src: PDB 1.10.155
struct ScriptArray
{
    uint32_t uiRefCount;            // +0x00 BSIntrusiveRefCounted
    uint32_t pad04;                 // +0x04
    uint64_t elementType;           // +0x08 BSScript::TypeInfo
    uint32_t owningThread;          // +0x10 BSSpinLock::owningThread
    uint32_t lockCount;             // +0x14 BSSpinLock::lockCount
    ScriptArrayElements elements;   // +0x18
};

// BSTSmartPointer<BSScript::Array> is just the pointer.  // src: PDB 1.10.155
struct ScriptArrayPtr
{
    ScriptArray* pPtr;  // +0x00
};

// BSScript::Internal::CodeTasklet; only the stack pointer is read.  // src: PDB 1.10.155
struct CodeTasklet
{
    uint32_t uiRefCount;  // +0x00 BSIntrusiveRefCounted
    uint32_t pad04;       // +0x04
    void* vftable;        // +0x08 IFuncCallQuery
    void* pStack;         // +0x10 BSScript::Stack
};

// What the error-message lambda captured.  // src: PDB 1.10.155
struct FindArrayElementError
{
    int* aStartIndex;                    // +0x00
    bool* aReverseFind;                  // +0x08
    const ScriptArrayPtr* aspArray;      // +0x10
    CodeTasklet* __this;                 // +0x18
};

int FUN_1400431d0(char* buf, uint64_t bufSize, const char* fmt, ...);  // BSsprintf
void FUN_141b41e70(void* outString, const char* text);                 // BSFixedString::operator<<
void FUN_14270ac20(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize);  // BSScript::FormatError

void FUN_14277c950(FindArrayElementError* a_captures, void* a_out)
{
    char error[1024];
    char errorWithStack[1024];

    FUN_1400431d0(error, 0x400, DAT_143080e20,
        *a_captures->aStartIndex,
        *a_captures->aReverseFind ? -1 : 0,
        a_captures->aspArray->pPtr->elements.size - 1);
    FUN_14270ac20(a_captures->__this->pStack, error, 2 /* ERR_ERROR */, errorWithStack, 0x400);
    FUN_141b41e70(a_out, errorWithStack);
}
}   // namespace f4m_14277c950
