#include "f4_common.h"
#include <intrin.h>

extern "C"
{
    extern unsigned int _tls_index;
    extern "C" unsigned char DAT_1438ccdf0[0x40];
    extern "C" unsigned char DAT_1438cc970[0x40];
    extern "C" unsigned char DAT_1459dacc8[0x20];
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void* FUN_141b0efd0(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
}

struct AVWeightPairPoolNode;
extern __declspec(thread) AVWeightPairPoolNode* DAT_146a8c8a8;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

namespace NPCAutoCalc
{
    class AVWeightPair
    {
    public:
        AVWeightPair() : unk00(0), pad08(0), unk10(0), unk18(0) {}

        unsigned long long unk00;
        unsigned int pad08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    class AVWeightPairPool
    {
    public:
        AVWeightPairPool() : healthPair(), actionPointsPair(), staminaPair() {}

        AVWeightPair healthPair;
        AVWeightPair actionPointsPair;
        AVWeightPair staminaPair;
    };

    AVWeightPairPool* GetAVWeightPairPool();
}

struct AVWeightPairPoolNode
{
    AVWeightPairPoolNode();

    AVWeightPairPoolNode* pNext;
    NPCAutoCalc::AVWeightPairPool pool;
};

inline AVWeightPairPoolNode::AVWeightPairPoolNode() : pNext(0), pool()
{
}

inline void* operator new(size_t auiSize)
{
    if (*(unsigned int*)(DAT_1438ccdf0 + 0x10) != 2)
        FUN_141b0f450((char*)(DAT_1438cc970 + 0x10), &*(unsigned int*)(DAT_1438ccdf0 + 0x10));
    return FUN_141b0efd0((char*)(DAT_1438cc970 + 0x10), auiSize, 0, false);
}

class MemoryContext
{
public:
    MemoryContext() : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 101;
    }

    ~MemoryContext() { DAT_146a8c9c0 = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: PC_PDB_2019 0x1405c19f0
NPCAutoCalc::AVWeightPairPool* NPCAutoCalc::GetAVWeightPairPool()
{
    NPCAutoCalc::AVWeightPairPool * pResult = 0;
    if (!DAT_146a8c8a8)
    {
        MemoryContext context;
        AVWeightPairPoolNode * pNode = new AVWeightPairPoolNode;
        AVWeightPairPoolNode * pHead =(AVWeightPairPoolNode *) *(void * *)(DAT_1459dacc8 + 0x10);
        DAT_146a8c8a8 = pNode;
        AVWeightPairPoolNode * pPrevious;
        do
        {
            pPrevious = pHead;
            pNode = DAT_146a8c8a8;
            pNode->pNext = pPrevious;
            pHead =(AVWeightPairPoolNode *) _InterlockedCompareExchange64((__int64 *)(DAT_1459dacc8 + 0x10),(__int64) DAT_146a8c8a8,(__int64) pPrevious);
        }
        while (pHead != pPrevious);
    }
    AVWeightPairPoolNode * pNode =(AVWeightPairPoolNode *) DAT_146a8c8a8;
    if (pNode)
    {
        pResult = & pNode->pool;
    }
    return pResult;
}
