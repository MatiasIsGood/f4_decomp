// src/f4staging/f4blk_1425f0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1425ff790
namespace f4m_1425ff790 {
// FUN_1425ff790: bnet request completion step (reasoned: bnet unit, works on a request result
// that holds a 2000-character message plus two status words).

extern void (*DAT_1465a34c0)(void*);

struct Result_1425ff790
{
    Result_1425ff790() : pFirst(0), pEnd(0), uiSize(0)
    {
        aStorage[0] = 0;
        pLast = pFirst;
        pUnknown7F0 = 0;
        pUnknown7F8 = 0;
    }
    ~Result_1425ff790()
    {
        if (pFirst)
            DAT_1465a34c0(pFirst);
    }

    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[2000];   // inline text buffer
    void* pUnknown7F0;     // meaning unknown
    void* pUnknown7F8;     // meaning unknown
};

struct Handler_1425ff790
{
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void* UnknownVirtual18();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    void* pTarget;          // meaning unknown

    void FUN_1426005f0(void* pArg);
};


struct Context_1425ff790;
void FUN_1425fdca0(Context_1425ff790* pContext, const Result_1425ff790* pResult);

struct State_1425ff790
{
    char aUnknown000[0x148];   // fields not used here
    Handler_1425ff790* pHandler;
    Handler_1425ff790* GetHandler() const { return pHandler; }
    uint64_t uiUnknown150;     // meaning unknown
    uint64_t uiUnknown158;     // meaning unknown
    float fTime;               // name is a guess
    float fStep;               // name is a guess
    long lPending;             // name is a guess (counter dropped by one)
};

struct Extra_1425ff790
{
    char aUnknown000[0x190];   // fields not used here
    uint64_t uiValue;
};

struct Network_1425ff790
{
    char aUnknown00000[0x1a5cc];   // fields not used here
    long lShutdown;                // name is a guess (non-zero skips the work)
};

extern Network_1425ff790* DAT_1466a3978;

struct Request_1425ff790
{
    State_1425ff790* pState;
    Extra_1425ff790* pExtra;
    Context_1425ff790* pContext;

    void FUN_1425ff790(void* pUnused, const Result_1425ff790* pResult, void* pTarget, void* pArg);
};

void Request_1425ff790::FUN_1425ff790(void* pUnused, const Result_1425ff790* pResult, void* pTarget, void* pArg)
{
    long lValue = _InterlockedOr(&DAT_1466a3978->lShutdown, 0);

    if (lValue == 0)
    {
        if (pTarget)
        {
            if (pState->GetHandler()->UnknownVirtual18() == 0)
            {
                pState->GetHandler()->pTarget = pTarget;
                pState->GetHandler()->FUN_1426005f0(pArg);
            }
            Result_1425ff790 kResult;
            FUN_1425fdca0(pContext, &kResult);
        }
        else
        {
            FUN_1425fdca0(pContext, pResult);
        }
        pExtra->uiValue = 0;
    }

    _InterlockedExchangeAdd(&pState->lPending, -1);
    pState->fTime += pState->fStep;
}
}   // namespace f4m_1425ff790
