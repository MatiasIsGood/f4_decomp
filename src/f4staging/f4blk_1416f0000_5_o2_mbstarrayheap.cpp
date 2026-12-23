// src/f4staging/f4blk_1416f0000_5_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"

// @f4 0x1416f5450
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f5450 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

struct ChainC
{
    uint8_t pad0[0x40];
    uint16_t m40;
};

struct ChainB
{
    uint8_t pad0[0xc0];
    ChainC* mC0;
};

struct ChainA
{
    uint8_t pad0[0xc0];
    ChainB* mC0;
};

struct SwapEntry
{
    void* m0;
    ChainA* m8;
    uint8_t pad10[0x31];
    uint8_t m41;
    uint8_t pad42[6];
};

struct BShkbAnimationGraph
{
};

struct SwapArray : BSTArray<SwapEntry, BSTArrayHeapAllocator>
{
    SwapEntry& operator[](unsigned int auiIndex) { return ((SwapEntry*)QBuffer())[auiIndex]; }
};

struct BShkbAnimationGraphSwapData
{
    SwapArray m_swapData;
    void* pStateMachine;
};

struct hkbStateMachine
{
    struct ActiveTransitionInfo
    {
        uint64_t field0;
        uint64_t field8;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
    };
};

struct Object4
{
};

struct TransitionArray
{
    hkbStateMachine::ActiveTransitionInfo* mData;
    int32_t mSize;
    int32_t mCapacity;

    int64_t GetSize() const { return mSize; }
    hkbStateMachine::ActiveTransitionInfo* End() const { return mData + mSize; }
};

struct StateMachineClone
{
    uint8_t padF0[0xf0];
    TransitionArray active;
};

Object4* FUN_14173d880(void*, void*);
void* FUN_14173df20(void*);
void* FUN_1416fcbe0(void);
uint64_t FUN_1416dc990(void*, void*, uint64_t);
void FUN_14189a230(void*);
void FUN_14189b610(void*, int);
void FUN_1416fbd60(void*, unsigned int, unsigned int);
void FUN_1416fa8b0(void*);

unsigned int FUN_1416f5450(const BShkbAnimationGraph& arAnimationGraph, BShkbAnimationGraphSwapData& arSwapData, unsigned int auiIndex)
{
    unsigned int result = 0;

    if (arSwapData.m_swapData[auiIndex].m41 != 0)
    {
        void* pState = *(void**)((uint8_t*)&arAnimationGraph + 0x280);
        if (pState == 0 || *(int32_t*)((uint8_t*)pState + 0x14) == 0)
        {
            void* pBehaviorGraph = *(void**)((uint8_t*)&arAnimationGraph + 0x248);
            bool bRemove;
            Object4* pNodeClone;

            if (pBehaviorGraph != 0 && arSwapData.m_swapData[auiIndex].m8 != 0 && arSwapData.m_swapData[auiIndex].m8->mC0 != 0)
            {
                pNodeClone = FUN_14173d880(pBehaviorGraph, arSwapData.m_swapData[auiIndex].m8->mC0);
            }
            else
            {
                pNodeClone = 0;
            }

            bRemove = pNodeClone == 0;
            if (bRemove)
            {
                if (arSwapData.pStateMachine != 0 &&
                    pBehaviorGraph != 0 &&
                    arSwapData.m_swapData[auiIndex].m8 != 0 &&
                    arSwapData.m_swapData[auiIndex].m8->mC0 != 0)
                {
                    void* pGlobalTransitionData = FUN_14173df20(pBehaviorGraph);
                    if (pGlobalTransitionData != 0)
                    {
                        void* pTemplateStateMachine = FUN_1416fcbe0();
                        int stateMapIndex = (int)FUN_1416dc990(
                            (uint8_t*)pGlobalTransitionData + 0x30,
                            pTemplateStateMachine,
                            UINT64_MAX);

                        if (stateMapIndex != -1)
                        {
                            void* pStates = *(void**)((uint8_t*)pGlobalTransitionData + 0x10);
                            int stateIndex = *(int32_t*)((uint8_t*)pStates + (int64_t)stateMapIndex * 0x30 + 0x28);

                            if (stateIndex != -1)
                            {
                                void* pStateInfo = *(void**)((uint8_t*)pStates + (int64_t)stateIndex * 0x30);
                                if (pStateInfo != 0)
                                {
                                    Object4* pStateClone = FUN_14173d880(pBehaviorGraph, pStateInfo);
                                    if (pStateClone != 0 &&
                                        *(int32_t*)((uint8_t*)pStateClone + 0xf8) > 0 &&
                                        arSwapData.m_swapData[auiIndex].m8->mC0->mC0 != 0)
                                    {
                                        hkbStateMachine::ActiveTransitionInfo* pTransition = ((StateMachineClone*)pStateClone)->active.mData;
                                        hkbStateMachine::ActiveTransitionInfo* pEnd =
                                            ((StateMachineClone*)pStateClone)->active.End();

                                        if (pTransition != pEnd)
                                        {
                                            do
                                            {
                                                hkbStateMachine::ActiveTransitionInfo activeTransitionInfo = *pTransition;
                                                if (bRemove && (((arSwapData.m_swapData[auiIndex].m8->mC0->mC0->m40) ^ (uint16_t)(activeTransitionInfo.field10 >> 32)) & 0xfe00) != 0)
                                                {
                                                    bRemove = true;
                                                }
                                                else
                                                {
                                                    bRemove = false;
                                                }

                                                FUN_14189a230(&activeTransitionInfo);
                                                ++pTransition;
                                            } while (pTransition != pEnd);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                if (bRemove)
                {
                    if (arSwapData.pStateMachine != 0 &&
                        arSwapData.m_swapData[auiIndex].m8 != 0)
                    {
                        FUN_14189b610(arSwapData.pStateMachine, (int)(auiIndex + 1));
                        result = 1;
                    }

                    if (arSwapData.pStateMachine == 0)
                    {
                        FUN_1416fbd60(&arSwapData, auiIndex, 1);
                        result |= 2;
                    }
                    else
                    {
                        FUN_1416fa8b0(&arSwapData.m_swapData[auiIndex]);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_1416f5450
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
