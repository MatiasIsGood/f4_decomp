// src/f4staging/f4blk_140200000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140201f70
namespace f4m_140201f70 {
// addr: 0x140201f70
// src: public symbol PC_PDB_2019 0x140201f70

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_142c66908;

void FUN_141b0f450(char* apHeap, unsigned int* apInitFlag);
void* FUN_141b0efd0(char* apHeap, size_t aSize, unsigned int aAlign, bool aAligned);

struct GridScatterTable_140201f70;
struct GridSetShimFunctor_140201f70;
void FUN_140224fd0(const GridScatterTable_140201f70* apTable, const GridSetShimFunctor_140201f70& arFunctor);

struct FuncBaseBase_140201f70
{
    const void* pVtbl;
    FuncBaseBase_140201f70(const void* apVtbl) : pVtbl(apVtbl) {}
};

struct Callee_140201f70
{
    const void* pCaptured0;
    const void* pCaptured1;
    Callee_140201f70(const void* ap0, const void* ap1) : pCaptured0(ap0), pCaptured1(ap1) {}
};

struct FuncImpl_140201f70 : public FuncBaseBase_140201f70
{
    Callee_140201f70 kCallee;
    void* pPad18;

    FuncImpl_140201f70(const void* ap0, const void* ap1)
        : FuncBaseBase_140201f70(&DAT_142c66908)
        , kCallee(ap0, ap1)
    {}
};

struct FuncBase_140201f70
{
    void* aStorage[3];
    FuncImpl_140201f70* pImpl;

    FuncBase_140201f70(const void* ap0, const void* ap1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* pMem = FUN_141b0efd0(&DAT_1438cc980, sizeof(FuncImpl_140201f70), 0, false);
        if (!pMem)
            std::_Xbad_alloc();
        pImpl = ::new (pMem) FuncImpl_140201f70(ap0, ap1);
    }

    ~FuncBase_140201f70()
    {
        if (pImpl)
        {
            typedef void (__fastcall *DeleteFn)(FuncImpl_140201f70*, bool);
            DeleteFn fn = reinterpret_cast<DeleteFn>((*reinterpret_cast<void* const**>(pImpl))[4]);
            fn(pImpl, static_cast<void*>(pImpl) != static_cast<void*>(&aStorage[0]));
        }
    }
};

struct GridSetShimFunctor_140201f70
{
    const void* pFunctor;
    GridSetShimFunctor_140201f70(const void* apFunctor) : pFunctor(apFunctor) {}
};

struct GridScatterTable_140201f70
{
    void* pUnknown;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        GridSetShimFunctor_140201f70 kShim(&arFunctor);
        FUN_140224fd0(this, kShim);
    }
};

struct FuncRefWrapper_140201f70
{
    const FuncBase_140201f70* pFunc;
    FuncRefWrapper_140201f70(const FuncBase_140201f70& arFunc) : pFunc(&arFunc) {}
};

struct Grid_140201f70
{
    void* pUnknown00;
    GridScatterTable_140201f70 kTable;

    void ForEach(const FuncBase_140201f70& arFunc) const
    {
        FuncRefWrapper_140201f70 kWrapper(arFunc);
        kTable.ForEach(kWrapper);
    }
};

struct GridNode_140201f70
{
    void* pNode;
    Grid_140201f70* pGrid;
};

enum ForEachResult_140201f70
{
    kContinue_140201f70 = 1
};

class Lambda_140201f70
{
public:
    ForEachResult_140201f70 FUN_140201f70(const GridNode_140201f70& arNode) const;
};

ForEachResult_140201f70 Lambda_140201f70::FUN_140201f70(const GridNode_140201f70& arNode) const
{
    Callee_140201f70 kCallee(&arNode, this);
    FuncBase_140201f70 kFunc(kCallee.pCaptured0, kCallee.pCaptured1);
    if (arNode.pGrid)
        arNode.pGrid->ForEach(kFunc);
    return kContinue_140201f70;
}
}   // namespace f4m_140201f70
