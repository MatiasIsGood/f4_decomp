// src/f4staging/f4blk_142780000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14278abd0
namespace f4m_14278abd0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

class BSFixedString
{
public:
    ~BSFixedString();
};

class ScrapHeap
{
public:
    void Deallocate(void* memory);
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        ~AutoScrapBuffer();

    private:
        void* buffer;
    };
};

namespace BSScript
{
namespace ByteCode
{
class PackedInstructionStream
{
public:
    struct InstructionInfo;
};
}

namespace UnlinkedTypes
{
struct InstructionOperand
{
    uint32_t kind;
    uint32_t payload[2];

    void Destroy()
    {
        if (kind == 1 || kind == 2 || kind == 8)
            reinterpret_cast<BSFixedString*>(payload)->~BSFixedString();
    }
};

struct InstructionBlock
{
    InstructionBlock* previous;
    InstructionBlock* next;
    uint32_t count;
    InstructionOperand* operands;
};

class InstructionStream
{
public:
    ~InstructionStream();

private:
    ScrapHeap* heap;
    uint32_t instructionCount;
    uint32_t argumentCount;
    uint32_t localVariableBitCount;
    uint32_t memberVariableBitCount;
    MemoryManager::AutoScrapBuffer buffer;
    ByteCode::PackedInstructionStream::InstructionInfo* baseInstruction;
    ByteCode::PackedInstructionStream::InstructionInfo* currentInstruction;
    InstructionBlock* firstBlock;
    InstructionBlock* currentBlock;
    InstructionBlock** tail;
};

// src: PC_PDB_2019 0x14278abd0
InstructionStream::~InstructionStream()
{
    AllocationContextScope scope;
    scope.Enter(21);

    InstructionBlock* block = firstBlock;
    if (block)
    {
        do
        {
            InstructionBlock* next = block->next;
            for (uint32_t index = 0; index < block->count; ++index)
                block->operands[index].Destroy();
            heap->Deallocate(block);
            block = next;
        } while (block);
    }

    scope.Leave();
}
}
}
}   // namespace f4m_14278abd0
