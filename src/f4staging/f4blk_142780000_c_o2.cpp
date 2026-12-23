// src/f4staging/f4blk_142780000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x14278c000
namespace f4m_14278c000 {
extern "C" void* DAT_143082128;
extern "C" void FUN_14278bed0(void* self, void* functor);

struct WriteInstructionsFunctor_14278c000 {
    void* vtable;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern "C" uint8_t FUN_14278c000(void* self, void* a2, void* a3)
{
    WriteInstructionsFunctor_14278c000 functor;
    functor.vtable = &DAT_143082128;
    functor.unk08 = a2;
    functor.unk10 = a3;
    functor.unk18 = 0;
    functor.unk20 = 0;
    functor.unk24 = 1;
    FUN_14278bed0(self, &functor);
    return functor.unk24;
}
}   // namespace f4m_14278c000

// @f4 0x14278c800
namespace f4m_14278c800 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14278c800
{
    explicit ScopedMemoryContext_14278c800(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14278c800() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment) throw();
};

namespace BSScript {

namespace ByteCode {
class Argument
{
public:
    Argument(const Argument& arOther) throw();

    uint32_t kType;             // 0x00
    char cValBuffer[8];         // 0x04
};
}

namespace UnlinkedTypes {

class InstructionStream
{
public:
    struct ArgumentSeqElem
    {
        ArgumentSeqElem* pPrev;                 // 0x00
        ArgumentSeqElem* pNext;                 // 0x08
        uint32_t uiCount;                       // 0x10
        ByteCode::Argument* pArguments;         // 0x18
        char storage[32 * sizeof(ByteCode::Argument)];  // 0x20
    };

    void AddArgument(const ByteCode::Argument& arArgument);

    ScrapHeap* pScrapHeap;                      // 0x00
    uint32_t uiNumInstructions;                 // 0x08
    uint32_t uiNumArguments;                    // 0x0c
    char pad10[0x30 - 0x10];
    ArgumentSeqElem* pHead;                     // 0x30
    ArgumentSeqElem* pCurrent;                  // 0x38
    ArgumentSeqElem** ppTail;                   // 0x40
};

// src: PC_PDB_2019 0x14278c800
void InstructionStream::AddArgument(const ByteCode::Argument& arArgument)
{
    ScopedMemoryContext_14278c800 scope(0x15);
    if (!pCurrent || pCurrent->uiCount == 32)
    {
        ArgumentSeqElem* elem = (ArgumentSeqElem*)pScrapHeap->Allocate(sizeof(ArgumentSeqElem), 8);
        elem->pNext = 0;
        elem->pArguments = (ByteCode::Argument*)elem->storage;
        elem->uiCount = 0;
        elem->pPrev = pCurrent;
        *ppTail = elem;
        ppTail = &elem->pNext;
        pCurrent = elem;
    }
    if (!pHead)
        pHead = pCurrent;
    ArgumentSeqElem* current = pCurrent;
    new (&current->pArguments[current->uiCount++]) ByteCode::Argument(arArgument);
    ++uiNumArguments;
}

}
}
}   // namespace f4m_14278c800

// @f4 0x14278c8f0
namespace f4m_14278c8f0 {
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

namespace BSScript
{
    namespace ByteCode
    {
        // src: PC_PDB_2019 0x14278c8f0
        enum Opcode
        {
        };

        struct InstructionInfo_14278c8f0
        {
            char pad00[12];
        };
    }

    namespace UnlinkedTypes
    {
        // src: PC_PDB_2019 BSScript::UnlinkedTypes::InstructionStream
        class InstructionStream
        {
        public:
            char pad00[0x28];
            ByteCode::InstructionInfo_14278c8f0* pCurrentInstruction;
        };

        struct ArgumentArray_14278c8f0
        {
            ArgumentArray_14278c8f0()
            {
                FUN_141b10fd0(&allocator);
                FUN_141b10d00(&base);
            }

            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;
        };

        // src: PC_PDB_2019 BSScript::UnlinkedTypes::InstructionBuilder
        class InstructionBuilder
        {
        public:
            InstructionBuilder(InstructionStream& arBuilder, ByteCode::Opcode aeOpcode);

            InstructionStream& rBuilder;
            ByteCode::Opcode eOpcode;
            unsigned int uiNumArguments;
            ByteCode::InstructionInfo_14278c8f0* pInstruction;
            bool bAllArgsValid;
            ArgumentArray_14278c8f0 AllArgumentsA;
        };

        // src: PC_PDB_2019 0x14278c8f0
        InstructionBuilder::InstructionBuilder(InstructionStream& arBuilder, ByteCode::Opcode aeOpcode)
            : rBuilder(arBuilder), eOpcode(aeOpcode), uiNumArguments(0), pInstruction(0), bAllArgsValid(true)
        {
            pInstruction = rBuilder.pCurrentInstruction++;
        }
    }
}
}   // namespace f4m_14278c8f0

// @f4 0x14278c950
namespace f4m_14278c950 {
struct Out_14278c950 {
    uint32_t a;  // 00
    uint16_t b;  // 04
};
struct Object_14278c950 {
    char pad00[8];
    uint32_t a;           // 08
    uint16_t b;           // 0C
    char pad0e[2];
    Out_14278c950* out;   // 10
    bool ready;           // 18
    char pad19[7];
    char member[8];       // 20
};
void FUN_14278c9c0(Object_14278c950* object);
void FUN_142791980(void* member);

// Computes the values when not ready (FUN_14278c9c0), copies them out, then runs FUN_142791980 on +0x20.
void FUN_14278c950(Object_14278c950* object)
{
    if (!object->ready) {
        object->a = 0;
        FUN_14278c9c0(object);
    }
    object->out->a = object->a;
    object->out->b = object->b;
    FUN_142791980(object->member);
}
}   // namespace f4m_14278c950

// @f4 0x14278c9a0
namespace f4m_14278c9a0 {
struct Object_14278c9a0 {
    void* target;    // 00
    char pad08[4];
    uint32_t count;  // 0C
};
void FUN_14278c800(void* target);

// Runs FUN_14278c800 on the target and counts the call.
void FUN_14278c9a0(Object_14278c9a0* object)
{
    FUN_14278c800(object->target);
    ++object->count;
}
}   // namespace f4m_14278c9a0

// @f4 0x14278c9c0
namespace f4m_14278c9c0 {
struct Record
{
    uint32_t type;
    uint32_t payload[2];
};

struct RecordBlock
{
    RecordBlock* previous;
    RecordBlock* next;
    uint32_t count;
    Record* records;
};

struct BlockAllocator;
struct RecordStack
{
    BlockAllocator* allocator;
    uint32_t blockCapacity;
    uint32_t count;
    void* storage;
    void* owner;
    RecordBlock* firstBlock;
    RecordBlock* spareBlocks;
    RecordBlock* activeBlock;
    RecordBlock* lastBlock;
    RecordBlock** appendLink;
};

void FUN_141b14580(BlockAllocator* allocator, RecordBlock* block);
void FUN_141b41e60(uint32_t* payload);

struct RecordScope
{
    RecordStack* stack;
    uint32_t startingCount;
    uint32_t count;
};

void FUN_14278c9c0(RecordScope* scope)
{
    RecordBlock* block = scope->stack->lastBlock;
    if (!block)
        return;

    scope->stack->count -= scope->count;
    RecordBlock* exhausted = 0;
    while (scope->count)
    {
        if (exhausted)
        {
            block = exhausted->previous;
            block->next = 0;
            scope->stack->appendLink = &block->next;
            FUN_141b14580(scope->stack->allocator, exhausted);
            scope->stack->lastBlock = block;
        }

        uint32_t removeCount = scope->count;
        uint32_t oldCount = block->count;
        if (removeCount >= oldCount)
        {
            exhausted = block;
            removeCount = oldCount;
        }

        Record* record = block->records + (oldCount - 1);
        block->count = oldCount - removeCount;
        scope->count -= removeCount;
        if (removeCount)
        {
            do
            {
                const uint32_t type = record->type;
                --removeCount;
                if (type - 1 <= 1 || type == 8)
                    FUN_141b41e60(record->payload);
                --record;
            } while (removeCount);
        }
    }
}
}   // namespace f4m_14278c9c0

// @f4 0x14278cab0
namespace f4m_14278cab0 {
extern "C" void __cdecl FUN_141b114b0(void* allocator);
extern "C" void __cdecl FUN_141b41d40(void* str, const char* src);
extern "C" void __cdecl FUN_141b41e60(void* str);
extern "C" void* __cdecl FUN_141b41ed0(void* dst, const void* src);
extern "C" void __cdecl FUN_14278ad40(void* stream);
extern "C" int __cdecl FUN_142936bcc(void(__cdecl* func)());
extern "C" void __cdecl FUN_142b57d10();

extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned DAT_1458d4178;

struct BSFixedString {  // src: PC_PDB_2019 0x14278cab0
    void* pData;        // src: PDB 1.10.155

    BSFixedString(const char* src) { FUN_141b41d40(this, src); }
    ~BSFixedString() { FUN_141b41e60(this); }
    BSFixedString& operator=(const BSFixedString& rhs) {
        FUN_141b41ed0(this, &rhs);
        return *this;
    }

    static const BSFixedString& QEmptyString() {  // src: PDB 1.10.155
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(DAT_1458d4170, reinterpret_cast<const char*>(DAT_142c4bb83));
            FUN_142936bcc(FUN_142b57d10);
        }
        return *reinterpret_cast<const BSFixedString*>(DAT_1458d4170);
    }
};

struct BSScrapArrayAllocator {  // src: PDB 1.10.155
    void* pScrapHeap;
    void* pBuffer;
    uint32_t iCapacity;

    void Deallocate() { FUN_141b114b0(this); }
};

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator {  // src: PDB 1.10.155
    uint32_t iSize;

    void Clear() {
        T* p = static_cast<T*>(pBuffer);
        if (p != nullptr) {
            uint32_t count = iSize;
            if (count != 0) {
                uint64_t i = count;
                do {
                    p->~T();
                    ++p;
                } while (--i != 0);
            }
            Deallocate();
            iSize = 0;
        }
    }
};

namespace BSScript {
namespace IFunction {
enum FunctionType {  // src: PC_PDB_2019 0x14278cab0
    kFunctionType_Normal = 0
};
}  // namespace IFunction

namespace UnlinkedTypes {
struct InstructionStream {  // src: PC_PDB_2019 0x14278cab0
    uint8_t pad[0x48];

    void Clear() { FUN_14278ad40(this); }
};

class Function {  // src: PC_PDB_2019 0x14278cab0
public:
    BSFixedString sReturnType;
    BSFixedString sDocString;
    bool bNative;
    bool bStatic;
    BSScript::IFunction::FunctionType eFunctionType;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> ArgumentNamesA;
    BSScrapArray<BSFixedString> ArgumentTypesA;
    BSScrapArray<BSFixedString> LocalNamesA;
    BSScrapArray<BSFixedString> LocalTypesA;
    InstructionStream FunctionCode;

    void Clear();
};
}  // namespace UnlinkedTypes
}  // namespace BSScript

extern "C" __declspec(thread) int DAT_146a8c9c0;  // src: reasoned

namespace {
struct ScopedMemContext {  // src: reasoned
    int saved;
    ScopedMemContext(int ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~ScopedMemContext() { DAT_146a8c9c0 = saved; }
};
}  // namespace

// src: PC_PDB_2019 0x14278cab0
void BSScript::UnlinkedTypes::Function::Clear() {
    ScopedMemContext memContext(21);
    sReturnType = BSFixedString::QEmptyString();
    sDocString = BSFixedString::QEmptyString();
    uiUserFlags = 0;
    ArgumentNamesA.Clear();
    ArgumentTypesA.Clear();
    LocalNamesA.Clear();
    LocalTypesA.Clear();
    bNative = false;
    bStatic = false;
    FunctionCode.Clear();
}
}   // namespace f4m_14278cab0

// @f4 0x14278cc90
namespace f4m_14278cc90 {
struct FixedString
{
    const char* text;
};

struct FixedStringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
    uint64_t allocationState;
};

void FUN_141b41ed0(FixedString* output, const FixedString* source);

struct StringPairTable
{
    uint8_t tableState[0x28];
    FixedStringArray keys;
    FixedStringArray values;

    void FUN_14278cc90(uint32_t index, FixedString* key, FixedString* value) const;
};

void StringPairTable::FUN_14278cc90(uint32_t index, FixedString* key, FixedString* value) const
{
    FUN_141b41ed0(key, &keys.entries[index]);
    FUN_141b41ed0(value, &values.entries[index]);
}
}   // namespace f4m_14278cc90

// @f4 0x14278ccf0
namespace f4m_14278ccf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14278ccf0
{
    explicit ScopedMemoryContext_14278ccf0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14278ccf0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b41ed0(void* dest, void* value) throw();

struct Holder_14278ccf0
{
    char pad00[0x28];
    char* first;            // 0x28
    char pad30[0x18];
    char* second;           // 0x48

    void FUN_14278ccf0(uint32_t index, void* a, void* b);
};

void Holder_14278ccf0::FUN_14278ccf0(uint32_t index, void* a, void* b)
{
    ScopedMemoryContext_14278ccf0 scope(0x15);
    FUN_141b41ed0(first + (uint64_t)index * 8, a);
    FUN_141b41ed0(second + (uint64_t)index * 8, b);
}
}   // namespace f4m_14278ccf0

// @f4 0x14278cd80
namespace f4m_14278cd80 {
extern uint64_t FUN_141b41ed0(uint64_t, uint64_t);

uint64_t FUN_14278cd80(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_141b41ed0((uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument1 + 0x68) + (argument2 & 0xffffffff) * 8));
  return FUN_141b41ed0((uint64_t)(argument4), (uint64_t)(*(int64_t *)(argument1 + 0x88) + (argument2 & 0xffffffff) * 8));
}
}   // namespace f4m_14278cd80

// @f4 0x14278cde0
namespace f4m_14278cde0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14278cde0
{
    explicit ScopedMemoryContext_14278cde0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14278cde0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other) throw();

    const char* pData;
};

struct ScrapArray_14278cde0
{
    void* allocator;            // 0x00
    BSFixedString* data;        // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
    char pad18[8];
};

namespace BSScript { namespace UnlinkedTypes {

// src: PC_PDB_2019 0x14278cde0
class Function
{
public:
    void SetLocal(unsigned int auiIndex, const BSFixedString& arsName, const BSFixedString& arsType);

    char pad00[0x60];
    ScrapArray_14278cde0 LocalNamesA;       // 0x60
    ScrapArray_14278cde0 LocalTypesA;       // 0x80
};

void Function::SetLocal(unsigned int auiIndex, const BSFixedString& arsName, const BSFixedString& arsType)
{
    ScopedMemoryContext_14278cde0 scope(0x15);
    LocalNamesA.data[auiIndex] = arsName;
    LocalTypesA.data[auiIndex] = arsType;
}

}}
}   // namespace f4m_14278cde0

// @f4 0x14278ce80
namespace f4m_14278ce80 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

void FUN_141b41ca0(BSFixedString_FUN_141b41e60* self) throw();

struct FixedStringDefault_14278ce80 : BSFixedString_FUN_141b41e60
{
    FixedStringDefault_14278ce80() throw() { FUN_141b41ca0(this); }
};

struct Record_14278ce80
{
    void* key;                  // 0x00
    char pad08[9];
    uint8_t kind;               // 0x11
    char pad12[0x26];
    uint32_t count;             // 0x38
    char pad3c[0xc];
    void** items;               // 0x48

    bool FUN_14278ce80(const Record_14278ce80& other) const;
};

bool Record_14278ce80::FUN_14278ce80(const Record_14278ce80& other) const
{
    bool equal = key == other.key && kind == other.kind && count == other.count;
    FixedStringDefault_14278ce80 a;
    FixedStringDefault_14278ce80 b;
    FixedStringDefault_14278ce80 c;
    for (uint32_t i = 0; equal && i < count; ++i)
        equal = equal && items[i] == other.items[i];
    return equal;
}
}   // namespace f4m_14278ce80
