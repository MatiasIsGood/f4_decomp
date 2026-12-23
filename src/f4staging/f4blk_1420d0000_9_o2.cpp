// src/f4staging/f4blk_1420d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d9600
namespace f4m_1420d9600 {
uint8_t* FUN_142088350(void* context, void* output, void* scratch);
void FUN_1420d3a80(void* context, uint32_t value);

uint8_t* FUN_1420d9600(void* context, uint8_t* result)
{
    *result = 1;
    uint32_t value;
    uint8_t status;
    uint8_t* ret = FUN_142088350(context, &status, &value);
    if (*ret != 0)
        FUN_1420d3a80(context, value);
    else
        *result = 0;
    return result;
}
}   // namespace f4m_1420d9600

// @f4 0x1420d9660
namespace f4m_1420d9660 {
struct CheckResult
{
    bool Result;
};

CheckResult* FUN_1420d9660(int vm, CheckResult& v)
{
    v.Result = false;
    return &v;
}
}   // namespace f4m_1420d9660

// @f4 0x1420d9a00
namespace f4m_1420d9a00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
};

namespace Abc {
class Code {
public:
    enum OpCode { op_nop };
};
}

namespace TR {
class State {
public:
    void exec_opcode(Abc::Code::OpCode op, unsigned __int64& pos);
};

class Block {
public:
    Block* pPrev;
    Block* pNext;
    unsigned long IsInitialized : 1;
    unsigned long Type;
    State* pState;
    unsigned __int64 From;
    unsigned __int64 CurOpStackSize;
};
}

struct ExceptionHolder {
    char pad[0xa8];
    bool HasException;
};
struct CallFrameOwner {
    char pad[0x28];
    ExceptionHolder* pVM;
};
class CallFrame {
public:
    char pad[0x28];
    CallFrameOwner* pOwner;
};

class FlashUI {
public:
    virtual ~FlashUI();
    char pad[8];
};

struct BlockList {
    TR::Block* pLast;
    TR::Block* pFirst;
};

class Tracer : public FlashUI {
public:
    void TraceBlock(unsigned __int64 bcp, const TR::Block& initBlock);
    CheckResult MergeBlock(TR::Block& to, const TR::Block& from);
    void InitializeBlock(TR::Block& block, const TR::Block& from);

private:
    void SkipDeadCode(unsigned __int64& bcp);
    void RegisterOrigOpCode(unsigned __int64 bcp);
    bool SubstituteOpCode(Abc::Code::OpCode op, unsigned __int64& bcp, TR::State& state);

    __forceinline TR::Block* FindBlock(unsigned __int64 bcp)
    {
        TR::Block* block = Blocks.pLast;
        while (block && bcp < block->From)
            block = block->pPrev;
        return block;
    }

    bool Done;
    void* Heap;
    const CallFrame& CF;
    void* MI;
    unsigned __int64 CurrOffset;
    char BCode[16];
    const unsigned char* pCode;
    const unsigned __int64 CodeEnd;
    unsigned __int64 PrintOffset;
    TR::Block* CurrBlock;
    char Arrays[0xa0];
    BlockList Blocks;
};

// src: PC_PDB_2019 0x1420d9a00
void Tracer::TraceBlock(unsigned __int64 bcp, const TR::Block& initBlock)
{
    TR::Block* block = FindBlock(bcp);
    CurrBlock = block;
    if (block->IsInitialized) {
        if (block != &initBlock) {
            if (!MergeBlock(*block, initBlock).Result)
                return;
        }
    } else {
        InitializeBlock(*block, initBlock);
    }

    while (bcp < CodeEnd) {
        if (CF.pOwner->pVM->HasException)
            return;

        TR::Block* prev = CurrBlock;
        block = FindBlock(bcp);
        if (block && block->From == bcp) {
            CurrBlock = block;
            if (block->IsInitialized) {
                if (block != prev) {
                    if (!MergeBlock(*block, *prev).Result)
                        return;
                }
            } else {
                InitializeBlock(*block, *prev);
            }
        }

        SkipDeadCode(bcp);
        if (bcp >= CodeEnd)
            return;
        RegisterOrigOpCode(bcp);
        unsigned char code = pCode[bcp];
        ++bcp;
        TR::State* state = CurrBlock->pState;
        Abc::Code::OpCode op = static_cast<Abc::Code::OpCode>(code);
        if (!SubstituteOpCode(op, bcp, *state)) {
            if (CF.pOwner->pVM->HasException)
                return;
            CurrBlock->pState->exec_opcode(op, bcp);
        }
    }
}

}
}
}
}   // namespace f4m_1420d9a00

// @f4 0x1420d9c30
namespace f4m_1420d9c30 {
void FUN_1420d9c50(void*, void*);

void* FUN_1420d9c30(void* apArg1, void* apArg2)
{
    FUN_1420d9c50(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1420d9c30

// @f4 0x1420d9c50
namespace f4m_1420d9c50 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point
{
public:
    T x;
    T y;
};

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    // Sets this matrix to the inverse of m.
    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }

    // Maps p through the inverse of this matrix.
    // src: PC_PDB_2019 0x1420d9c50
    void TransformByInverse(Point<T>* result, const Point<T>& p) const
    {
        GetInverse().Transform(result, p);
    }

    T M[2][4];
};

template void Matrix2x4<float>::TransformByInverse(Point<float>* result, const Point<float>& p) const;

}
}
}   // namespace f4m_1420d9c50
