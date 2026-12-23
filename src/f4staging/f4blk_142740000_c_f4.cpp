// src/f4staging/f4blk_142740000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14274c550
namespace f4m_14274c550 {
// Builds the text of the object behind the context.  src: reasoned name
struct SourceVTable {
    void* unknown[1];
    void (*GetText)(void* self, class BSFixedString* text);  // 0x08
};

// A one-pointer string value.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text) throw();
    ~BSFixedString() throw();

    void* data;
};

// Initialises an empty string.  src: reasoned name
extern "C" void FUN_141b41ca0(BSFixedString* self);

// Returns the string characters.  src: reasoned name
extern "C" char* FUN_141b41fe0(BSFixedString* self);

// Formats the text into the buffer.  src: reasoned name
extern "C" void FUN_14270b250(const char* text, int32_t index, char* buffer, int32_t size);

// The object whose text is built.  src: reasoned name
struct Source {
    SourceVTable* vtable;  // 0x00
};

// The context: the object and the index that goes with it.  src: reasoned name
struct Context {
    Source* source;   // 0x00
    int32_t* index;   // 0x08
};

// Builds the display text of the object.  src: reasoned name
void Context_BuildText(Context* self, BSFixedString* out)
{
    BSFixedString temp;
    FUN_141b41ca0(&temp);

    self->source->vtable->GetText(self->source, &temp);

    const char* text = FUN_141b41fe0(&temp);
    char buffer[0x400];
    FUN_14270b250(text, *self->index, buffer, 0x400);

    *out = buffer;
}
}   // namespace f4m_14274c550

// @f4 0x14274c600
namespace f4m_14274c600 {
void FUN_141b107a0(uint32_t* crcOut, uint32_t value, uint32_t seed);        // BSCRC32::GenerateCRC  src: PDB 1.10.155
void FUN_142703a20(void* stack);                                            // BSScript::Stack::~Stack  src: PDB 1.10.155
void FUN_14270ac20(void* stack, const char* message, int severity, char* buffer, uint32_t bufferSize);  // BSScript::FormatError  src: PDB 1.10.155
void FUN_141b0f450(void* heap, void* initState);                            // MemoryManager init  src: PDB 1.10.155

extern char DAT_1438cc980;      // the MemoryManager singleton
extern int DAT_1438cce00;       // its init state (2 = ready)

// Reference counted script string handle.  src: PDB 1.10.155
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    void* data;
};

void FUN_141b41ca0(BSFixedString* string);              // BSFixedString::BSFixedString()  src: PDB 1.10.155
const char* FUN_141b41fe0(BSFixedString* string);       // BSFixedString::QString  src: PDB 1.10.155

// src: PDB 1.10.155 (BSScript::ICachedErrorMessage)
class ICachedErrorMessage
{
public:
    virtual void Unk_00();
    virtual void GetErrorMsg(BSFixedString& message) const;  // 01
};

// src: PDB 1.10.155 (BSScript::Stack : BSIntrusiveRefCounted)
struct ScriptStack
{
    volatile long refCount;      // +0x00
};

// src: PDB 1.10.155 (tHashSet<StackTableItem, UInt32>::_Entry)
struct StackTableEntry
{
    uint32_t stackId;            // +0x00
    uint32_t reserved;           // +0x04
    ScriptStack* stack;          // +0x08
    StackTableEntry* next;       // +0x10
};

// Hash set of running stacks, keyed by stack id.  src: PDB 1.10.155
struct StackTable
{
    void* unk00;                 // +0x00
    uint32_t unk08;              // +0x08
    uint32_t size;               // +0x0C
    uint32_t freeCount;          // +0x10
    uint32_t freeIndex;          // +0x14
    StackTableEntry* endPtr;     // +0x18
    uint64_t unk20;              // +0x20
    StackTableEntry* entries;    // +0x28

    StackTableEntry* Find(uint32_t key, uint32_t hash)
    {
        if (!entries)
            return 0;
        StackTableEntry* entry = &entries[hash & (size - 1)];
        if (!entry || !entry->next)
            return 0;
        StackTableEntry* found = 0;
        do
        {
            if (entry->stackId == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != endPtr);
        return found;
    }
};

// src: PDB 1.10.155 (BSScript::Internal::VirtualMachine)
struct VirtualMachine
{
    unsigned char pad00[0xbd58];
    BSSpinLock stackLock;        // +0xbd58
    StackTable allStacks;        // +0xbd60
};

// src: PDB 1.10.155 (VirtualMachine::PostCachedErrorToLogger lambda captures)
struct PostCachedErrorLambda
{
    VirtualMachine* vm;                         // +0x00
    const uint32_t* stackId;                    // +0x08
    const ICachedErrorMessage* errorMessage;    // +0x10
    const int* severity;                        // +0x18
};

// src: PDB 1.10.155 (BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>)
class StackPtr
{
public:
    StackPtr() : pObject(0) {}
    ~StackPtr()
    {
        ScriptStack* p = pObject;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            FUN_142703a20(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
        }
    }
    ScriptStack* pObject;
};

// Scoped lock over a BSSpinLock pointer.  src: PDB 1.10.155 (BSAutoLock)
struct BSAutoLock_14274c600
{
    BSSpinLock* lock;
    explicit BSAutoLock_14274c600(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~BSAutoLock_14274c600()
    {
        if (lock)
            lock->Unlock();
    }
};

// Formats the cached script error with its stack trace into out.  src: PDB 1.10.155 (PostCachedErrorToLogger lambda)
void FUN_14274c600(PostCachedErrorLambda* self, BSFixedString* out)
{
    StackPtr stack;
    {
        BSAutoLock_14274c600 guard(&self->vm->stackLock);
        const uint32_t* stackId = self->stackId;
        VirtualMachine* vm = self->vm;
        uint32_t hash;
        FUN_141b107a0(&hash, *stackId, 0);
        StackTableEntry* found = vm->allStacks.Find(*stackId, hash);
        if (found && found->stack)
        {
            stack.pObject = found->stack;
            _InterlockedIncrement(&stack.pObject->refCount);
        }
    }
    BSFixedString originalError;
    FUN_141b41ca0(&originalError);
    self->errorMessage->GetErrorMsg(originalError);
    char errorText[1024];
    const char* message = FUN_141b41fe0(&originalError);
    FUN_14270ac20(stack.pObject, message, *self->severity, errorText, 0x400);
    *out = errorText;
}
}   // namespace f4m_14274c600
