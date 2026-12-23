// src/f4staging/f4blk_142760000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14276e020
namespace f4m_14276e020 {
void FUN_141b41e60(struct FixedString* string);

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;

    ~FixedString() { FUN_141b41e60(this); }
};

namespace BSScript
{
// Script-callable function interface.  src: RTTI
class IFunction
{
public:
    virtual ~IFunction() {}

    uint32_t refCount;  // 0x08
};
}

// A script function with its name and owning object type name.
class NamedScriptFunction : public BSScript::IFunction
{
public:
    void FUN_14276e020();

    FixedString name;      // 0x10
    FixedString typeName;  // 0x18
};

// Destructor body: releases both names, then tears down to the interface.
void NamedScriptFunction::FUN_14276e020()
{
    typeName.~FixedString();
    name.~FixedString();
    this->BSScript::IFunction::~IFunction();
}
}   // namespace f4m_14276e020

// @f4 0x14276e050
namespace f4m_14276e050 {
struct BSFixedString
{
    ~BSFixedString();
};

namespace BSScript
{
    struct IFunction
    {
        virtual void unknown000();
        ~IFunction() {}
    };
}

struct Object : BSScript::IFunction
{
    uint8_t unknown008[0x8];
    BSFixedString unknown010;
    uint8_t unknown011[0x7];
    BSFixedString unknown018;
};

void FUN_14276e050(Object* object)
{
    object->unknown018.~BSFixedString();
    object->unknown010.~BSFixedString();
    object->IFunction::~IFunction();
}
}   // namespace f4m_14276e050

// @f4 0x14276e080
namespace f4m_14276e080 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_14307b7c8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct IFunction_14276e080 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" IFunction_14276e080* FUN_14276e080(IFunction_14276e080* self, uint32_t flags)
{
    FUN_141b41e60(&self->unk18);
    FUN_141b41e60(&self->unk10);
    self->vtable = &DAT_14307b7c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14276e080

// @f4 0x14276e0f0
namespace f4m_14276e0f0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_14307b7c8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct IFunction_14276e080 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" IFunction_14276e080* FUN_14276e0f0(IFunction_14276e080* self, uint32_t flags)
{
    FUN_141b41e60(&self->unk18);
    FUN_141b41e60(&self->unk10);
    self->vtable = &DAT_14307b7c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14276e0f0

// @f4 0x14276e230
namespace f4m_14276e230 {
namespace BSScript
{
    class ErrorLogger;
    class IVirtualMachine;

    namespace Internal
    {
        class CodeTasklet;
    }

    // src: modding community (BSIntrusiveRefCounted)
    class BSIntrusiveRefCounted
    {
    public:
        BSIntrusiveRefCounted() : refCount(0) {}

        long refCount;  // 00
    };

    // src: RTTI (BSScript::Stack); only the field this function needs
    class Stack
    {
    public:
        char pad0[0x88];
        Internal::CodeTasklet* owningTasklet;  // 88
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CodeTasklet)
        class CodeTasklet : public BSIntrusiveRefCounted
        {
        public:
            enum ResumeReason
            {
                kNotResuming = 0,
                kNotResumingNoIncrement = 1,
                kInitialStart = 2
            };

            CodeTasklet(Stack* a_stack, ErrorLogger* a_errorLogger, IVirtualMachine* a_vm);
            virtual ~CodeTasklet();

            Stack* stack;                  // 10
            ErrorLogger* errorLogger;      // 18
            IVirtualMachine* vm;           // 20
            ResumeReason resumeReason;     // 28
        };

        // src: RTTI (vtable ??_7CodeTasklet@Internal@BSScript@@6B@); ctor stores itself as the stack's owning tasklet
        CodeTasklet::CodeTasklet(Stack* a_stack, ErrorLogger* a_errorLogger, IVirtualMachine* a_vm) :
            stack(a_stack),
            errorLogger(a_errorLogger),
            vm(a_vm),
            resumeReason(kInitialStart)
        {
            CodeTasklet* old = a_stack->owningTasklet;
            if (this != old) {
                _InterlockedIncrement(&refCount);
                a_stack->owningTasklet = this;
                if (old && _InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
    }
}
}   // namespace f4m_14276e230

// @f4 0x14276e2a0
namespace f4m_14276e2a0 {
// Writes the object's byte field (+0x28) to a stream: straight into the stream's buffer when it is buffered,
// otherwise through the stream's virtual write. Returns true on success. Real name unknown.

struct StreamBuffer
{
    char unk00[0x10];
    uint8_t* cursor;   // 10
};

class Stream;
int FUN_140466520(Stream* stream, size_t size);   // makes room for size bytes; 0 on success

class Stream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int WriteRaw(size_t size, const void* data);

    template <class T> int Write(const T& value)
    {
        int error;
        if (buffered && buffer) {
            error = FUN_140466520(this, sizeof(T));
            if (error == 0) {
                StreamBuffer* b = buffer;
                *(T*)b->cursor = value;
                b->cursor += sizeof(T);
            }
        } else {
            error = WriteRaw(sizeof(T), &value);
        }
        return error;
    }

    char unk08[0x10 - 0x08];
    StreamBuffer* buffer;   // 10
    bool buffered;          // 18
};

struct ByteFieldOwner
{
    bool FUN_14276e2a0(Stream& stream);

    char unk00[0x28];
    uint8_t value;   // 28
};

bool ByteFieldOwner::FUN_14276e2a0(Stream& stream)
{
    uint8_t v = value;
    return stream.Write(v) == 0;
}
}   // namespace f4m_14276e2a0

// @f4 0x14276e320
namespace f4m_14276e320 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };
}
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& value) const
    {
        T buffer;
        BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&buffer));
        if (result == BSStorageDefs::kSuccess)
            value = buffer;
        return result;
    }
};

namespace BSScript
{
    class Stack;
    class ErrorLogger;
    class IVirtualMachine;
    namespace Internal
    {
        class VirtualMachine;
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
        };

        class CodeTasklet : public IFuncCallQuery
        {
        public:
            bool LoadTasklet(const BSStorage& storage, IVirtualMachine& vm);
        private:
            enum State : unsigned int { kStateCount = 6 };
            Stack* stack;
            VirtualMachine& vm;
            ErrorLogger& errorLogger;
            State state;
        };

        // src: PC_PDB_2019 0x14276e320
        bool CodeTasklet::LoadTasklet(const BSStorage& storage, IVirtualMachine&)
        {
            unsigned char savedState = 0;
            bool valid = storage.Read(savedState) == BSStorageDefs::kSuccess && savedState < kStateCount;
            state = static_cast<State>(savedState);
            return valid;
        }
    }
}
}   // namespace f4m_14276e320

// @f4 0x14276e9e0
namespace f4m_14276e9e0 {
struct VirtualMachine;
struct ErrorLogger;
struct CodeTasklet;

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct FixedString
{
    const char* text;
};

// A script value: a type word and one payload word.
struct ScriptVariable
{
    union
    {
        uint64_t typeBits;
        uint32_t basicType;
    };
    uint64_t payload;

    void SetNone()
    {
        typeBits = 0;
        basicType = 0;
        payload = 0;
    }
};

// The shared "no value" variable, built on first use and released at exit.
extern ScriptVariable DAT_145a69250;
extern uint32_t DAT_145a69260;
void DAT_142bd23c0();
int FUN_142936bcc(void (*cleanup)());

inline ScriptVariable* GetNoneVariable()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.SetNone();
        FUN_142936bcc(DAT_142bd23c0);
    }
    return &DAT_145a69250;
}

void FUN_1426f0fb0(ScriptVariable* destination, const ScriptVariable* source);

struct StackFrame
{
    StackFrame* previous;
    void* owningStack;
    void* owningFunction;
    void* owningType;
    uint32_t instructionPointer;
};

struct StackPage
{
    void* memory;
    uint64_t size;
};

struct ScriptStack
{
    uint64_t referenceCount;
    void* pagePolicy;
    void* profilePolicy;
    uint64_t pageCapacity;
    StackPage pages[3];
    uint64_t pageCount;
    uint32_t frameCount;
    StackFrame* topFrame;
    uint32_t stackId;
    uint32_t freezeState;
    ScriptVariable returnValue;
};

// Position in the packed instruction stream: a 64-bit word and a bit offset inside it.
struct CodeReader
{
    const uint64_t* cursor;
    uint64_t bitOffset;

    int32_t ReadOpcode()
    {
        uint64_t bits = *cursor >> bitOffset;
        const uint64_t endOffset = bitOffset + 6;
        if (endOffset > 64)
        {
            bits += cursor[1] << static_cast<uint8_t>(64 - bitOffset);
        }
        const int32_t opcode = static_cast<int32_t>(bits) & 0x3f;
        bitOffset = endOffset & 0x3f;
        cursor += endOffset >> 6;
        return opcode;
    }
};

struct CodeTasklet
{
    const void* dispatch;
    uint64_t referenceCount;
    ScriptStack* stack;
    VirtualMachine* machine;
    ErrorLogger* errorLogger;
    int32_t resumeReason;
    StackFrame* topFrame;
    void* frameVariables;
    uint32_t codeBitCount;
    uintptr_t codeStart;

    uint32_t GetBitPosition(const CodeReader& reader) const
    {
        return static_cast<uint32_t>(reader.bitOffset) +
               (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(reader.cursor)) - static_cast<uint32_t>(codeStart)) * 8;
    }
};

// The unknown-opcode message is built lazily from the opcode and the tasklet.
struct OpcodeErrorSource
{
    int32_t* opcode;
    CodeTasklet* tasklet;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const OpcodeErrorSource* source;
    FixedString cachedText;
};

extern const void* const DAT_143080f18[];

void FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);
void FUN_141b41ca0(FixedString* text);
void FUN_141b41e60(FixedString* text);
void FUN_14270a8f0(ErrorLogger* logger, CachedErrorMessage* error, uint32_t severity);

void FUN_14277a420(CodeTasklet* tasklet, CodeReader* reader);
void FUN_14276f080(CodeTasklet* tasklet, CodeReader* reader);
void FUN_14276f3d0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_14276f710(CodeTasklet* tasklet, CodeReader* reader);
void FUN_14276fa90(CodeTasklet* tasklet, CodeReader* reader);
void FUN_14276fdd0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142770150(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142770490(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142770810(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142770b60(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142770f00(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142771250(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142771420(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427716b0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142771950(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142771b80(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142771d50(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142772050(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427724b0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427728f0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142772d30(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142773170(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427735b0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142773640(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142773780(CodeTasklet* tasklet, CodeReader* reader);
bool FUN_1427738c0(CodeTasklet* tasklet, CodeReader* reader);
bool FUN_1427739a0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142773a90(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142773e80(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427742e0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427745d0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427749d0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142774cb0(CodeTasklet* tasklet, CodeReader* reader, bool reverse);
void FUN_142775170(CodeTasklet* tasklet, CodeReader* reader, bool reverse);
void FUN_142775800(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142775d60(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427762f0(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142776560(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142776b30(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142776d80(CodeTasklet* tasklet, CodeReader* reader);
void FUN_142777030(CodeTasklet* tasklet, CodeReader* reader);
void FUN_1427772e0(CodeTasklet* tasklet, CodeReader* reader);

void FUN_14273dde0(VirtualMachine* machine, ScriptStack* stack);
void FUN_14273e0a0(VirtualMachine* machine, ScriptStack* stack);
bool FUN_14273f680(VirtualMachine* machine, ScriptStack* stack, bool keepReturnValue, bool resumeCaller);
void FUN_142768060(VirtualMachine* machine, CodeTasklet* tasklet);

// Returns no value from the current function. True when a calling frame was resumed and the tasklet can go on.
inline bool ReturnNone(CodeTasklet* tasklet, CodeReader* reader)
{
    const ScriptVariable* none = GetNoneVariable();
    bool resumed = false;
    FUN_1426f0fb0(&tasklet->stack->returnValue, none);
    if (tasklet->stack->frameCount <= 1)
    {
        FUN_14273dde0(tasklet->machine, tasklet->stack);
    }
    else if (FUN_14273f680(tasklet->machine, tasklet->stack, true, true))
    {
        FUN_14277a420(tasklet, reader);
        FUN_14276f080(tasklet, reader);
        resumed = true;
    }
    return resumed;
}

// Runs up to 100 instructions of the tasklet's current function, then hands the tasklet back to the machine.
void FUN_14276e9e0(CodeTasklet* tasklet)
{
    AllocationContextScope scope;
    scope.Enter(0x13);

    CodeReader reader;
    reader.cursor = 0;
    reader.bitOffset = 0;
    FUN_14277a420(tasklet, &reader);

    if (tasklet->resumeReason == 3)
    {
        FUN_14276f080(tasklet, &reader);
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 2)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 5)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 4)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 1)
    {
        tasklet->resumeReason = 0;
    }

    bool keepRunning = true;
    uint32_t instructionCount = 0;
    do
    {
        const uint32_t position = tasklet->GetBitPosition(reader);
        tasklet->topFrame->instructionPointer = position;
        if (tasklet->stack->freezeState == 1)
        {
            FUN_14273e0a0(tasklet->machine, tasklet->stack);
            scope.Leave();
            return;
        }

        if (position < tasklet->codeBitCount)
        {
            int32_t opcode = reader.ReadOpcode();
            switch (opcode)
            {
            case 0:
                continue;
            case 1:
                FUN_14276f3d0(tasklet, &reader);
                continue;
            case 2:
                FUN_14276f710(tasklet, &reader);
                continue;
            case 3:
                FUN_14276fa90(tasklet, &reader);
                continue;
            case 4:
                FUN_14276fdd0(tasklet, &reader);
                continue;
            case 5:
                FUN_142770150(tasklet, &reader);
                continue;
            case 6:
                FUN_142770490(tasklet, &reader);
                continue;
            case 7:
                FUN_142770810(tasklet, &reader);
                continue;
            case 8:
                FUN_142770b60(tasklet, &reader);
                continue;
            case 9:
                FUN_142770f00(tasklet, &reader);
                continue;
            case 10:
                FUN_142771250(tasklet, &reader);
                continue;
            case 11:
                FUN_142771420(tasklet, &reader);
                continue;
            case 12:
                FUN_1427716b0(tasklet, &reader);
                continue;
            case 13:
                FUN_142771950(tasklet, &reader);
                continue;
            case 14:
                FUN_142771b80(tasklet, &reader);
                continue;
            case 36:
                FUN_142771d50(tasklet, &reader);
                continue;
            case 15:
                FUN_142772050(tasklet, &reader);
                continue;
            case 16:
                FUN_1427724b0(tasklet, &reader);
                continue;
            case 17:
                FUN_1427728f0(tasklet, &reader);
                continue;
            case 18:
                FUN_142772d30(tasklet, &reader);
                continue;
            case 19:
                FUN_142773170(tasklet, &reader);
                continue;
            case 20:
                FUN_1427735b0(tasklet, &reader);
                continue;
            case 21:
                FUN_142773640(tasklet, &reader);
                continue;
            case 22:
                FUN_142773780(tasklet, &reader);
                continue;
            case 23:
            case 24:
            case 25:
            case 28:
            case 29:
                keepRunning = FUN_1427738c0(tasklet, &reader);
                continue;
            case 26:
                keepRunning = FUN_1427739a0(tasklet, &reader);
                continue;
            case 27:
                FUN_142773a90(tasklet, &reader);
                continue;
            case 30:
                FUN_142773e80(tasklet, &reader);
                continue;
            case 31:
                FUN_1427742e0(tasklet, &reader);
                continue;
            case 32:
                FUN_1427745d0(tasklet, &reader);
                continue;
            case 33:
                FUN_1427749d0(tasklet, &reader);
                continue;
            case 34:
                FUN_142774cb0(tasklet, &reader, false);
                continue;
            case 35:
                FUN_142774cb0(tasklet, &reader, true);
                continue;
            case 40:
                FUN_142775170(tasklet, &reader, false);
                continue;
            case 41:
                FUN_142775170(tasklet, &reader, true);
                continue;
            case 42:
                FUN_142775800(tasklet, &reader);
                continue;
            case 43:
                FUN_142775d60(tasklet, &reader);
                continue;
            case 44:
                FUN_1427762f0(tasklet, &reader);
                continue;
            case 45:
                FUN_142776560(tasklet, &reader);
                continue;
            case 46:
                FUN_142776b30(tasklet, &reader);
                continue;
            case 37:
                FUN_142776d80(tasklet, &reader);
                continue;
            case 38:
                FUN_142777030(tasklet, &reader);
                continue;
            case 39:
                FUN_1427772e0(tasklet, &reader);
                continue;
            default:
            {
                ErrorLogger* logger = tasklet->errorLogger;
                OpcodeErrorSource source;
                source.opcode = &opcode;
                source.tasklet = tasklet;
                CachedErrorMessage error;
                FUN_14270a120(&error);
                error.dispatch = DAT_143080f18;
                error.source = &source;
                FUN_141b41ca0(&error.cachedText);
                FUN_14270a8f0(logger, &error, 2);
                FUN_141b41e60(&error.cachedText);
                FUN_14270a140(&error);
                break;
            }
            }
        }

        // End of the function body, or an instruction that cannot be run.
        keepRunning = ReturnNone(tasklet, &reader);
    } while (keepRunning && ++instructionCount < 100);

    if (keepRunning)
    {
        tasklet->topFrame->instructionPointer = tasklet->GetBitPosition(reader);
        tasklet->resumeReason = 1;
        FUN_142768060(tasklet->machine, tasklet);
    }
    scope.Leave();
}
}   // namespace f4m_14276e9e0
