// src/f4staging/f4blk_1413d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1413d9140
namespace f4m_1413d9140 {
// Returns the printable name of the object.  src: reasoned name
extern "C" const char* FUN_141b41fe0(void* object);
// printf-style formatter for the stack string type.  src: reasoned name
extern "C" int FUN_140550b00(void* string, const char* format, ...);

// Empty string used when the formatted value has no buffer.  src: reasoned name
extern "C" const char DAT_142c4bb83[];

// Fixed-capacity string with a 0x400-byte inline buffer.  src: reasoned name
struct FixedString {
    char data[0x400];       // +0
    const char* ptr;        // +0x400
    uint16_t len;           // +0x408
    uint16_t capacity;      // +0x40a
};

// Engine fixed string.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
};

// Logs an invalid stat registration and forwards the message.  src: reasoned name
BSFixedString& FUN_1413d9140(void** arg1, BSFixedString* out)
{
    void* object = *arg1;

    FixedString text;
    text.ptr = 0;
    text.len = 0;
    text.capacity = 0;

    const char* name = FUN_141b41fe0(object);
    FUN_140550b00(&text, "\"%s\" is not a valid stat, registration ignored", name);

    const char* message = text.ptr ? text.ptr : DAT_142c4bb83;
    return *out = message;
}
}   // namespace f4m_1413d9140

// @f4 0x1413d91b0
namespace f4m_1413d91b0 {
// src: PC_PDB_2019 0x1413d91b0

struct Unknown_1413d91b0;
struct Manager_1413d91b0;
struct Name_1413d91b0;
struct ScriptObject_1413d91b0;
struct ResultHolder_1413d91b0;

extern "C" void FUN_14270a120(void* message);
extern "C" void FUN_14270a140(void* message);
extern "C" void FUN_141b41ca0(void* name);
extern "C" void FUN_141b41e60(void* name);
extern "C" void FUN_141b41d40(void* name, const char* text);
extern "C" void FUN_142936bcc(void* registry);
extern "C" void FUN_141b0f450(void* heap, int* state);
extern "C" void FUN_141b0f2e0(void* heap, void* object, int mode);
extern "C" void* FUN_1426ec110(Unknown_1413d91b0* source);
extern "C" void FUN_1426ed160(Unknown_1413d91b0* source);
extern "C" int FUN_1426ed210(Unknown_1413d91b0* object);
extern "C" void FUN_1426ebfa0(Unknown_1413d91b0* object);
extern "C" void FUN_141337360(void* manager, ResultHolder_1413d91b0* result, Name_1413d91b0* name);
extern "C" void FUN_1413de350(ScriptObject_1413d91b0* object, const char* text, int index, int mode);

struct Manager_1413d91b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;
};

struct Name_1413d91b0 {
    const char* text;                
};

struct ScriptObject_1413d91b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0(void* message, int index, int mode) = 0;
};

struct ErrorPath_1413d91b0 {
    void* vtable;            
    const char* text;        
    const char* labelText;   
};
struct ErrorMessage_1413d91b0 {
    void* vtable;                    
    const char* text;                

    ErrorMessage_1413d91b0() { FUN_14270a120(this); }
    ~ErrorMessage_1413d91b0() { FUN_14270a140(this); }
};

struct LocalName_1413d91b0 {
    const char* text;                

    LocalName_1413d91b0() { FUN_141b41ca0(this); }
    ~LocalName_1413d91b0() { FUN_141b41e60(this); }
};

struct ResultHolder_1413d91b0 {
    Unknown_1413d91b0* object;       

    ResultHolder_1413d91b0(Unknown_1413d91b0* value) : object(value) {}
};

extern Manager_1413d91b0* DAT_14671e578;
extern Name_1413d91b0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142da1020;
extern char DAT_142da1060;
extern uint8_t DAT_142b57d10;
extern void* DAT_145adcf00;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_142d8dce0[];

void FUN_1413d91b0(ScriptObject_1413d91b0* object, int index, Unknown_1413d91b0* source, Name_1413d91b0* name)
{
    void* expected = DAT_14671e578->unk30();
    void* actual = FUN_1426ec110(source);

    if (actual == expected)
    {
        ErrorPath_1413d91b0 path;
        FUN_14270a120(&path);
        path.vtable = DAT_142d8dce0;
        path.text = &DAT_142da1020;
        FUN_141b41ca0(&path.labelText);

        object->unk1e0(&path, index, 2);
        FUN_141b41e60(&path.labelText);
        FUN_14270a140(&path);
        return;
    }

    uint32_t flags = DAT_1458d4178;
    if (!(flags & 1))
    {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    if (name->text == DAT_1458d4170.text)
    {
        FUN_1413de350(object, &DAT_142da1060, index, 2);
        return;
    }

    ResultHolder_1413d91b0 result(source);
    if (source)
        FUN_1426ed160(source);

    FUN_141337360(DAT_145adcf00, &result, name);

    Unknown_1413d91b0* created = result.object;
    if (created && !FUN_1426ed210(created))
    {
        FUN_1426ebfa0(created);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, created, 0);
    }
}
}   // namespace f4m_1413d91b0

// @f4 0x1413d93d0
namespace f4m_1413d93d0 {
// Global lookup table and diagnostic-report state.
extern void* DAT_145adcde0;
extern int   DAT_1438cce00;
extern char  DAT_1438cc980;

// Object lifetime helpers, table lookup, and diagnostic reporting.
void FUN_1426ed160(void* object);
int  FUN_1426ed210(void* object);
void FUN_1426ebfa0(void* object);
void FUN_1413273c0(void* table, void** out, void* arg);
void FUN_141b0f450(void* report, void* state);
void FUN_141b0f2e0(void* report, void* object, int flags);

// Resolve an object through the global table; release it and report a
// diagnostic when the resolved object is no longer valid.
void FUN_1413d93d0(void* arg1, void* arg2, void* object, void* arg4)
{
    void* found = object;
    void** slot = &found;
    if (found) FUN_1426ed160(found);
    FUN_1413273c0(DAT_145adcde0, slot, arg4);
    void* result = *slot;
    if (result) {
        if (!FUN_1426ed210(result)) {
            FUN_1426ebfa0(result);
            if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, result, 0);
        }
    }
}
}   // namespace f4m_1413d93d0

// @f4 0x1413d9590
namespace f4m_1413d9590 {
// A reference-counted handle that pins an engine object for the duration of the operation.  src: reasoned name
struct SmartHandle {
    void* object;
};

class Resource;
class HandleSource;

void FUN_141b41d70(SmartHandle* dest, HandleSource* src);
void FUN_141b41e60(SmartHandle* handle);
void FUN_141375ad0(void* manager, Resource** resource, SmartHandle* handle, void* owner, uint32_t flags);
void FUN_1426ed160(Resource* resource);
int32_t FUN_1426ed210(Resource* resource);
void FUN_1426ebfa0(Resource* resource);
void FUN_1426f0960(void* object);
void FUN_141b0f2e0(void* heap, void* block, uint32_t flags);
void FUN_141b0f450(void* heap, const void* level);

extern void* DAT_1458d3308;
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;

// Returns a block to the engine heap (the debug check reports an unexpected heap state first).  src: reasoned name
inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, 0);
}

// Loads a resource through the manager and tears it down when it cannot be unlocked.  src: reasoned name
bool ReleaseResource(void* self, uint32_t flags, Resource* resource, HandleSource* source, void* owner)
{
    {
        SmartHandle handle;
        FUN_141b41d70(&handle, source);
        Resource* found = resource;
        if (found)
            FUN_1426ed160(found);
        FUN_141375ad0(DAT_1458d3308, &found, &handle, owner, flags);
        Resource* check = found;
        if (check && !FUN_1426ed210(check)) {
            FUN_1426ebfa0(check);
            FreeBlock(check);
        }
        FUN_141b41e60(&handle);
    }
    FUN_1426f0960(owner);
    return true;
}
}   // namespace f4m_1413d9590

// @f4 0x1413d9800
namespace f4m_1413d9800 {
class BSFixedString;

class BSScriptObjectBindingsLambda
{
public:
    void operator()(void* arError);
};

struct LambdaContext
{
    void* object;
    BSFixedString* objectName;
};

struct BSStringBuffer
{
    char text[1024];
    const char* result;
    int pad428;
};

extern char DAT_142d930c0[];
extern char DAT_142c4bb83[];

void FUN_140550b00(void* buffer, const char* format, const char* value, const char* fallback);
const char* FUN_141b41fe0(BSFixedString* setting);
void FUN_141b41e70(void* error, const char* value);
void FUN_1426ec040(void* object, char* buffer, unsigned int length, bool flag);

// src: PC_PDB_2019 0x1413d9800
void BSScriptObjectBindingsLambda::operator()(void* arError)
{
    LambdaContext* context = (LambdaContext*)this;
    char objectBuffer[1024];
    BSStringBuffer buffer;

    FUN_1426ec040(context->object, objectBuffer, 0x400, false);
    buffer.result = nullptr;
    buffer.pad428 = 0;
    FUN_140550b00(&buffer, DAT_142d930c0, FUN_141b41fe0(context->objectName), objectBuffer);
    FUN_141b41e70(arError, buffer.result != nullptr ? buffer.result : DAT_142c4bb83);
}
}   // namespace f4m_1413d9800

// @f4 0x1413d99f0
namespace f4m_1413d99f0 {
// src: PDB 1.10.155 (function purpose/layout)
struct BSScript_IVirtualMachine;
struct BSScript_Object;

// src: PDB 1.10.155
struct BSScript_ICachedErrorMessage {
    void** vtable;
    const char* stringData;
};

// src: PDB 1.10.155
struct BSFixedString {
    unsigned __int64 data;
};

// src: PDB 1.10.155
struct BSTSmartPointer_BSScript_Object {
    BSScript_Object* pPtr;
};

extern const unsigned char DAT_142d8dce0[];  // vtable
extern const char DAT_142da10a8[];           // "Unbound scripts cannot start timers"
extern unsigned char DAT_1438cc980[];        // MemoryManager singleton buffer
extern unsigned DAT_1438cce00;               // MemoryManager init fence
extern unsigned __int64 DAT_1459da230;       // TimerEventHandler singleton
extern unsigned __int64 DAT_14671e578;       // BSScript::Object::pHandlePolicy

extern "C" unsigned __int64 FUN_1426ec110(BSScript_Object* apSelf); // src: PDB 1.10.155 BSScript::Object::GetHandle
extern "C" void FUN_1426ed160(BSScript_Object* apSelf);             // src: PDB 1.10.155 BSScript::Object::IncRef
extern "C" int FUN_1426ed210(BSScript_Object* apSelf);              // src: PDB 1.10.155 BSScript::Object::DecRef
extern "C" void FUN_1426ebfa0(BSScript_Object* apSelf);             // src: PDB 1.10.155 BSScript::Object::~Object
extern "C" void FUN_14270a120(BSScript_ICachedErrorMessage* apThis); // src: PDB 1.10.155 BSScript::ICachedErrorMessage::ICachedErrorMessage
extern "C" void FUN_14270a140(BSScript_ICachedErrorMessage* apThis); // src: PDB 1.10.155 BSScript::ICachedErrorMessage::~ICachedErrorMessage
extern "C" void FUN_141b41ca0(BSFixedString* apThis);                 // src: PDB 1.10.155 BSFixedString::BSFixedString
extern "C" void FUN_141b41e60(BSFixedString* apThis);                 // src: PDB 1.10.155 BSFixedString::~BSFixedString
extern "C" void FUN_14146dfc0(void* apSingleton, float afDuration, unsigned int auiFlags, BSTSmartPointer_BSScript_Object* apObject); // src: PDB 1.10.155 GameScript::TimerEventHandler::StartGameTimeTimer
extern "C" void FUN_141b0f450(char* apInitialized, unsigned* apInitFence); // src: PDB 1.10.155 MemoryManager::UpdateInitState
extern "C" void FUN_141b0f2e0(void* apBuffer, void* apPtr, unsigned int abFlag); // src: PDB 1.10.155 MemoryManager::Deallocate

struct Locals_1413d99f0 {
    BSTSmartPointer_BSScript_Object apObject; // +0x20
    BSScript_ICachedErrorMessage v12;         // +0x28
    BSFixedString v14;                        // +0x38
};

// src: PDB 1.10.155 GameScript::`anonymous namespace'::mem_ScriptObject_StartTimerGameTime
extern "C" void FUN_1413d99f0(
    BSScript_IVirtualMachine* apVM,
    unsigned int auiStackID,
    BSScript_Object* apSelf,
    float afDuration,
    unsigned int auiFlags)
{
    Locals_1413d99f0 locals;
    unsigned __int64 emptyHandle;
    void** handlePolicyVtable;

    handlePolicyVtable = *(void***)(unsigned __int64)DAT_14671e578;
    emptyHandle = ((unsigned __int64 (*)(void*))handlePolicyVtable[6])((void*)(unsigned __int64)DAT_14671e578);

    if (FUN_1426ec110(apSelf) != emptyHandle) {
        locals.apObject.pPtr = apSelf;
        if (apSelf != 0) {
            FUN_1426ed160(apSelf);
        }
        FUN_14146dfc0((void*)(unsigned __int64)DAT_1459da230, afDuration, auiFlags, &locals.apObject);
        if (locals.apObject.pPtr != 0) {
            BSScript_Object* pPtr = locals.apObject.pPtr;
            if (FUN_1426ed210(pPtr) == 0) {
                FUN_1426ebfa0(pPtr);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, pPtr, 0);
            }
        }
    } else {
        FUN_14270a120(&locals.v12);
        locals.v12.vtable = (void**)DAT_142d8dce0;
        locals.v12.stringData = DAT_142da10a8;
        FUN_141b41ca0(&locals.v14);
        (*(void (**)(BSScript_IVirtualMachine*, BSScript_ICachedErrorMessage*, unsigned int, unsigned int))(*(void***)apVM + 0x3C))(apVM, &locals.v12, auiStackID, 2);
        FUN_141b41e60(&locals.v14);
        FUN_14270a140(&locals.v12);
    }
}
}   // namespace f4m_1413d99f0

// @f4 0x1413d9b40
namespace f4m_1413d9b40 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458d3308;

struct BSScriptObject;

void FUN_1426ed160(BSScriptObject *);
void FUN_141372f30(unsigned __int64, BSScriptObject **);
int FUN_1426ed210(BSScriptObject *);
void FUN_1426ebfa0(BSScriptObject *);
void FUN_141b0f450(void *, void *);
void FUN_141b0f2e0(void *, BSScriptObject *, int);

// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllEvents  // src: PDB 1.10.155
void mem_ScriptObject_UnregisterForAllEvents(void *apVM, unsigned int auiStackID, BSScriptObject *apSelf)
{
    BSScriptObject *apSelfa = apSelf;
    if (apSelf != nullptr)
        FUN_1426ed160(apSelf);
    FUN_141372f30(DAT_1458d3308, &apSelfa);
    BSScriptObject *held = apSelfa;
    if (held != nullptr && FUN_1426ed210(held) == 0)
    {
        FUN_1426ebfa0(held);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, held, 0);
    }
}
}   // namespace f4m_1413d9b40

// @f4 0x1413d9c60
namespace f4m_1413d9c60 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObject {
    void** vtable;
};

struct CombatEventHandler;

extern ScriptVirtualMachine* DAT_1458d3308;
extern CombatEventHandler* DAT_145adcbb0;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void* FUN_1426ec110(ScriptObject* object);
void FUN_1426ed160(ScriptObject* object);
int FUN_1426ed210(ScriptObject* object);
void FUN_1426ebfa0(ScriptObject* object);
void FUN_1412eadb0(CombatEventHandler* handler, ScriptObject** slot, void* handle);
void FUN_141b0f450(MemoryManager* manager, int* flags);

// Papyrus native: removes this object's hit-event registrations for the target.
void FUN_1413d9c60(ScriptVirtualMachine* machine, uint32_t stackId, ScriptObject* self, ScriptObject* target)
{
    void* handle;
    if (target != 0) {
        handle = FUN_1426ec110(target);
    } else {
        ScriptObject* noneTarget = reinterpret_cast<ScriptObject* (*)(ScriptVirtualMachine*)>(machine->vtable[51])(machine);
        handle = reinterpret_cast<void* (*)(ScriptObject*)>(noneTarget->vtable[6])(noneTarget);
    }
    ScriptObject* previous = self;
    if (self != 0) {
        FUN_1426ed160(self);
    }
    FUN_1412eadb0(DAT_145adcbb0, &previous, handle);
    ScriptObject* released = previous;
    if (released != 0) {
        if (FUN_1426ed210(released) == 0) {
            FUN_1426ebfa0(released);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(released, false);
        }
    }
}
}   // namespace f4m_1413d9c60

// @f4 0x1413d9d20
namespace f4m_1413d9d20 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObject {
    void** vtable;
};

struct CombatEventHandler;

extern ScriptVirtualMachine* DAT_1458d3308;
extern CombatEventHandler* DAT_145adcbb0;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void* FUN_1426ec110(ScriptObject* object);
void FUN_1426ed160(ScriptObject* object);
int FUN_1426ed210(ScriptObject* object);
void FUN_1426ebfa0(ScriptObject* object);
void FUN_1412eb230(CombatEventHandler* handler, ScriptObject** slot, void* handle);
void FUN_141b0f450(MemoryManager* manager, int* flags);

// Papyrus native: removes this object's hit-event registrations for the target.
void FUN_1413d9d20(ScriptVirtualMachine* machine, uint32_t stackId, ScriptObject* self, ScriptObject* target)
{
    void* handle;
    if (target != 0) {
        handle = FUN_1426ec110(target);
    } else {
        ScriptObject* noneTarget = reinterpret_cast<ScriptObject* (*)(ScriptVirtualMachine*)>(machine->vtable[51])(machine);
        handle = reinterpret_cast<void* (*)(ScriptObject*)>(noneTarget->vtable[6])(noneTarget);
    }
    ScriptObject* previous = self;
    if (self != 0) {
        FUN_1426ed160(self);
    }
    FUN_1412eb230(DAT_145adcbb0, &previous, handle);
    ScriptObject* released = previous;
    if (released != 0) {
        if (FUN_1426ed210(released) == 0) {
            FUN_1426ebfa0(released);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(released, false);
        }
    }
}
}   // namespace f4m_1413d9d20

// @f4 0x1413d9f00
namespace f4m_1413d9f00 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

struct Shared_FUN_1413d9f00;
void FUN_1426ed160(Shared_FUN_1413d9f00* obj) throw();
int32_t FUN_1426ed210(Shared_FUN_1413d9f00* obj) throw();
void FUN_1426ebfa0(Shared_FUN_1413d9f00* obj) throw();

class Handler_FUN_1413d9f00 {
public:
    void FUN_1413d9f00(void* unused, Shared_FUN_1413d9f00* arg);
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42(Shared_FUN_1413d9f00** held);
};

void Handler_FUN_1413d9f00::FUN_1413d9f00(void* unused, Shared_FUN_1413d9f00* arg)
{
    Shared_FUN_1413d9f00* held = arg;
    if (held)
        FUN_1426ed160(held);
    Slot42(&held);
    Shared_FUN_1413d9f00* obj = held;
    if (obj) {
        if (FUN_1426ed210(obj) == 0) {
            FUN_1426ebfa0(obj);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(obj, false);
        }
    }
}
}   // namespace f4m_1413d9f00
