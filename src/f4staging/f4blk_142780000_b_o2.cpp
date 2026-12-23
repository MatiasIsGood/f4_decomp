// src/f4staging/f4blk_142780000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14278b1b0
namespace f4m_14278b1b0 {
// BSScript::UnpackVariableIndices (0x14278b1b0): walks the instruction stream's argument lists and rewrites each
// identifier argument naming a member or local variable into its index literal; posts a cached error when a name
// resolves to neither.
// Q14: the two CachedErrorMessageImpl<lambda_...> vtables (0x143082720 for the member-variable error, 0x143082738
// for the local-variable error) cannot bind by name (VC2012 lambda hashes depend on the source path), so a novtable
// stand-in installs extern DAT_<vtable> as the vptr, as in the 0x14279b790 draft (user OK 2026-12-03).

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* asString) throw();
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString() throw();
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    const char* pData;
};

template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };
    void FUN_14270a8f0(const class ICachedErrorMessage& arMsg, Severity aeSeverity) throw();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& aFunctor) : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;

    const T& m_functor;
    BSFixedString m_msg;
};

class VDescTable {
public:
    struct Entry {
        BSFixedString name;
        uint64_t type;
    };
    Entry* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

namespace ByteCode {
#pragma pack(push, 4)
class Argument {
public:
    ~Argument() throw()
    {
        if (type == 1 || type == 2 || type == 8)
            reinterpret_cast<BSFixedString*>(&value)->~BSFixedString();
    }
    void Swap(Argument& arOther) throw();
    void FUN_142788fd0(uint32_t& auiIndex) const throw();
    void FUN_142788fb0(uint32_t& auiIndex) const throw();
    static Argument FUN_142788ff0(const BSFixedString& asString) throw();

    uint32_t type;
    uint64_t value;
};
#pragma pack(pop)
}

namespace UnlinkedTypes {
class InstructionStream {
public:
    struct ArgumentSeqElem {
        void* unk00;
        ArgumentSeqElem* pNext;
        uint32_t uiCount;
        ByteCode::Argument* pArgs;
    };

    void UnpackVariableIndices(const Internal::VDescTable& arLocalDesc, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName);

    uint8_t unk00[0x30];
    ArgumentSeqElem* pHead;
};
}
}

namespace {
extern const void* const DAT_143082720[];   // CachedErrorMessageImpl<lambda> vtable (MemberVarError's)
extern const void* const DAT_143082738[];   // CachedErrorMessageImpl<lambda_2941130b797500212f7c3f53a9c0c1a2> vtable
struct MemberVarError { uint32_t& idx; const BSFixedString& type; const BSFixedString& func; static const void* const* Vtable() { return DAT_143082720; } };
struct LocalVarError { uint32_t& idx; const BSFixedString& type; const BSFixedString& func; static const void* const* Vtable() { return DAT_143082738; } };
}
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BSFixedString DAT_14671eb00;
extern BSFixedString DAT_14671eb08;

// src: PC_PDB_2019 0x14278b1b0
void BSScript::UnlinkedTypes::InstructionStream::UnpackVariableIndices(const Internal::VDescTable& arLocalDesc, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName)
{
    for (ArgumentSeqElem* pElem = pHead; pElem; pElem = pElem->pNext) {
        for (uint32_t i = 0; i < pElem->uiCount; ++i) {
            ByteCode::Argument& arg = pElem->pArgs[i];
            if (arg.type == 7 && apReverseMemberVariableLookup) {
                bool bDone = false;
                uint32_t uiIndex = 0;
                arg.FUN_142788fd0(uiIndex);
                if (uiIndex == 0) {
                    arg.Swap(ByteCode::Argument::FUN_142788ff0(DAT_14671eb08));
                } else if (uiIndex == 1) {
                    arg.Swap(ByteCode::Argument::FUN_142788ff0(DAT_14671eb00));
                } else {
                    if (uiIndex >= 2 && uiIndex - 2 < apReverseMemberVariableLookup->size) {
                        BSFixedString svarName((*apReverseMemberVariableLookup)[uiIndex - 2]);
                        if (svarName != BSShaderDataEmptyPath()) {
                            arg.Swap(ByteCode::Argument::FUN_142788ff0(svarName));
                            bDone = true;
                        }
                    }
                    if (!bDone) {
                        const MemberVarError f = { uiIndex, asTypeName, asFunctionName };
                        Internal::CachedErrorMessageImpl<MemberVarError> msg(f);
                        arErrorLogger.FUN_14270a8f0(msg, ErrorLogger::kError);
                    }
                }
            } else if (arg.type == 6) {
                uint32_t uiIndex = 0;
                arg.FUN_142788fb0(uiIndex);
                if (uiIndex < arLocalDesc.usTotalEntries) {
                    const Internal::VDescTable::Entry& kEntry = arLocalDesc.pEntries[uiIndex];
                    arg.Swap(ByteCode::Argument::FUN_142788ff0(kEntry.name));
                } else {
                    const LocalVarError f = { uiIndex, asTypeName, asFunctionName };
                    Internal::CachedErrorMessageImpl<LocalVarError> msg(f);
                    arErrorLogger.FUN_14270a8f0(msg, ErrorLogger::kError);
                }
            }
        }
    }
}
}   // namespace f4m_14278b1b0

// @f4 0x14278bca0
namespace f4m_14278bca0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_1438c29c4;
extern uint8_t DAT_143082168;
extern uint8_t DAT_143082148;

struct ScrapHeap_14278bca0;

extern ScrapHeap_14278bca0* FUN_141b0e470(void* manager);
extern void FUN_141b0f450(void* allocator, int* state);
extern void FUN_14278a270(void* packed, void* functor);
extern void FUN_14278c9c0(void* instruction);
extern void FUN_142791980(void* array);
extern void FUN_141b14580(void* heap, void* instruction);
extern void FUN_14278a250(void* functor);
extern void FUN_142791aa0(void* table);

struct InstructionFunctor_14278bca0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ScatterTable_14278bca0 {
    uint32_t unk00;              
    uint32_t field04;            
    uint32_t field08;            
    uint32_t field0c;            
    void* allocator;             
};

static inline void SwapScatterTables_14278bca0(ScatterTable_14278bca0& first, ScatterTable_14278bca0& second)
{
    uint32_t count = first.field04;
    first.field04 = second.field04;
    second.field04 = count;
    count = first.field08;
    first.field08 = second.field08;
    second.field08 = count;
    count = first.field0c;
    first.field0c = second.field0c;
    second.field0c = count;
    void* allocator = first.allocator;
    first.allocator = second.allocator;
    second.allocator = allocator;
}

struct OffsetMapHolder_14278bca0 {
    uint64_t unk00;                        
    ScatterTable_14278bca0 offsetMap;      
    ScrapHeap_14278bca0* scrapHeap;        
    uint64_t unk28;                        
};

struct BuildInstructionOffsetMapFunctor_14278bca0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    ScatterTable_14278bca0 offsetMap;      
    ScrapHeap_14278bca0* scrapHeap;        
    uint64_t unk38;                        
};

struct InstructionData_14278bca0 {
    uint32_t count;      
    uint16_t field04;    
    uint16_t unk06;      
};

struct GeneratedInstruction_14278bca0 {
    uint64_t unk00;                        
    uint32_t count;                        
    uint16_t field0c;                      
    uint16_t unk0e;                        
    InstructionData_14278bca0* data;       
    uint8_t flag;                          
    uint8_t unk19;                         
    uint16_t unk1a;                        
    uint32_t unk1c;                        
    BSTArrayHeapAllocator argsAllocator;   
    BSTArrayBase argsBase;                 
};

struct UnpackInstructionsFunctor_14278bca0 {
    void* vtable;
    void* stream;
    OffsetMapHolder_14278bca0* holder;             
    uint32_t field18;                              
    uint32_t unk1c;                                
    ScrapHeap_14278bca0* scrapHeap;                
    GeneratedInstruction_14278bca0* instruction;   
    uint64_t unk30;                                
    uint64_t unk38;                                
};

struct InstructionStream_14278bca0 {
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
};

struct PackedStream_14278bca0 {
    uint8_t unk00;       
    uint8_t unk01;       
    uint8_t unk02;       
    uint8_t unk03;       
    uint8_t unk04;       
    uint8_t unk05;       
    uint8_t unk06;       
    uint8_t unk07;       
};

void FUN_14278bca0(InstructionStream_14278bca0* stream, PackedStream_14278bca0* packed)
{
    BuildInstructionOffsetMapFunctor_14278bca0 offsetFunctor;
    offsetFunctor.vtable = &DAT_143082148;
    offsetFunctor.unk08 = 0;
    offsetFunctor.offsetMap.field04 = 0;
    offsetFunctor.offsetMap.field08 = 0;
    offsetFunctor.offsetMap.field0c = 0;
    offsetFunctor.offsetMap.allocator = &DAT_1438c29c4;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    offsetFunctor.scrapHeap = FUN_141b0e470(&DAT_1438cc980);
    offsetFunctor.unk38 = 0;

    FUN_14278a270(packed, &offsetFunctor);

    OffsetMapHolder_14278bca0 holder;
    holder.offsetMap.field04 = 0;
    holder.offsetMap.field08 = 0;
    holder.offsetMap.field0c = 0;
    holder.offsetMap.allocator = &DAT_1438c29c4;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    holder.scrapHeap = FUN_141b0e470(&DAT_1438cc980);

    SwapScatterTables_14278bca0(holder.offsetMap, offsetFunctor.offsetMap);

    UnpackInstructionsFunctor_14278bca0 unpackFunctor;
    unpackFunctor.stream = stream;
    holder.unk28 = offsetFunctor.unk38;
    unpackFunctor.holder = &holder;
    unpackFunctor.field18 = stream->unk08;
    offsetFunctor.unk38 = 0;
    unpackFunctor.vtable = &DAT_143082168;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    unpackFunctor.scrapHeap = FUN_141b0e470(&DAT_1438cc980);
    unpackFunctor.instruction = 0;
    unpackFunctor.unk30 = 0;
    unpackFunctor.unk38 = 0;

    FUN_14278a270(packed, &unpackFunctor);

    stream->unk10 = packed->unk06;
    stream->unk14 = packed->unk07;
    unpackFunctor.vtable = &DAT_143082168;

    if (unpackFunctor.scrapHeap != 0 && unpackFunctor.instruction != 0)
    {
        GeneratedInstruction_14278bca0* instruction = unpackFunctor.instruction;
        if (instruction->flag == 0)
        {
            instruction->count = 0;
            FUN_14278c9c0(instruction);
        }
        instruction->data->count = instruction->count;
        instruction->data->field04 = instruction->field0c;
        FUN_142791980(&instruction->argsAllocator);
        FUN_141b14580(unpackFunctor.scrapHeap, unpackFunctor.instruction);
        unpackFunctor.instruction = 0;
    }

    FUN_14278a250(&unpackFunctor);
    FUN_142791aa0(&holder.offsetMap);
    FUN_142791aa0(&offsetFunctor.offsetMap);
    FUN_14278a250(&offsetFunctor);
}
}   // namespace f4m_14278bca0

// @f4 0x14278bed0
namespace f4m_14278bed0 {
namespace BSScript {
namespace ByteCode {

// One instruction argument (12 bytes).
struct Argument {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

class PackedInstructionStream {
public:
    // One opcode with its argument count (12 bytes).
    struct InstructionInfo {
        uint32_t opcode;
        uint16_t argCount;
        uint16_t unk06;
        uint32_t unk08;
    };
};

}  // namespace ByteCode

namespace UnlinkedTypes {

class InstructionStream {
public:

    // A block of arguments in the chained argument storage.
    struct ArgumentBlock {
        uint64_t unk00;
        ArgumentBlock* next;
        uint32_t count;
        uint32_t unk14;
        ByteCode::Argument* arguments;
    };

    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor();
        virtual uint32_t VisitArgument(const ByteCode::Argument& argument) = 0;
        virtual uint32_t VisitInstruction(uint32_t opcode, uint16_t argCount) = 0;
    };

    void ForEachInstruction(InstructionFunctor& functor) const;

    uint64_t unk00;
    uint32_t instructionCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ByteCode::PackedInstructionStream::InstructionInfo* instructions;
    uint64_t unk28;
    ArgumentBlock* firstArgumentBlock;
};

// src: PC_PDB_2019 0x14278bed0
void InstructionStream::ForEachInstruction(InstructionFunctor& functor) const
{
    ArgumentBlock* block = firstArgumentBlock;
    uint32_t argIndex = 0;
    bool stop = false;
    for (uint32_t i = 0; i < instructionCount && !stop; ++i) {
        const ByteCode::PackedInstructionStream::InstructionInfo& info = instructions[i];
        stop = functor.VisitInstruction(info.opcode, info.argCount) == 0;
        if (!stop) {
            bool stopArgs = false;
            for (uint32_t a = 0; a < info.argCount; ++a) {
                if (!stopArgs) {
                    stopArgs = functor.VisitArgument(block->arguments[argIndex]) == 0;
                }
                ++argIndex;
                if (argIndex >= block->count) {
                    block = block->next;
                    argIndex = 0;
                }
            }
        }
    }
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace f4m_14278bed0

// @f4 0x14278bfd0
namespace f4m_14278bfd0 {
extern void* DAT_143082188[];

// Reasoned: BSScript::UnlinkedTypes CollectStringsFunctor: vtable plus the captured string set.
struct FUN_14278bfd0_Functor
{
    void** vtable;  // 0x00
    void*  strings; // 0x08
};

struct FUN_14278bfd0_Types;
void FUN_14278bed0(FUN_14278bfd0_Types* types, FUN_14278bfd0_Functor* functor);

// Reasoned: collects the strings of the types into the set.
struct FUN_14278bfd0_Types
{
    void FUN_14278bfd0(void* strings);
};

void FUN_14278bfd0_Types::FUN_14278bfd0(void* strings)
{
    FUN_14278bfd0_Functor functor;
    functor.vtable = DAT_143082188;
    functor.strings = strings;
    FUN_14278bed0(this, &functor);
}
}   // namespace f4m_14278bfd0
