// src/f4staging/f4blk_1402a0000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x1402afc70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402afc70 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long auiMilliseconds);

// src: PC_PDB_2019 (DISMEMBERMENT_CREATION_DATA, 0xA0 bytes: the reference pose, the actor, the nodes and texture sets,
// the cut and its flags; copied out of line)
struct DISMEMBERMENT_CREATION_DATA
{
    DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& arData);
    ~DISMEMBERMENT_CREATION_DATA();

    char cData[0xA0];
};

// src: PC_PDB_2019 (BSTAtomicValue: a value changed with interlocked operations)
template <class T>
struct BSTAtomicValue
{
    T Value;
};

namespace BSTLocklessQueue
{
    // src: PC_PDB_2019 (PtrMultiProdCons: a lockless queue of pointers, many producers and consumers, 0xA00 bytes)
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons
    {
    public:
        // Takes the next pointer, or null when the queue is empty.
        T* Next();

        char cData[0xA00];
    };
}

class BGSDismembermentManager
{
public:
    // src: PC_PDB_2019 (DismemberState: the creation data, then the cut's working arrays and nodes)
    class DismemberState
    {
    public:
        __forceinline explicit DismemberState(const DISMEMBERMENT_CREATION_DATA& arData) :
            kData(arData),
            pFirstNode(0),
            pSecondNode(0)
        {
        }
        ~DismemberState();

        DISMEMBERMENT_CREATION_DATA kData;                    // 0x00
        BSTArray<void*, BSTArrayHeapAllocator> kFirstArray;   // 0xA0
        BSTArray<void*, BSTArrayHeapAllocator> kSecondArray;  // 0xB8
        void* pFirstNode;                                     // 0xD0
        void* pSecondNode;                                    // 0xD8
    };

    // src: PC_PDB_2019 (DismemberStateRing, 0x8380 bytes: the free states, their storage, a 256-slot ring of pending
    // states and its cursors, each on its own cache line)
    class DismemberStateRing
    {
    public:
        bool TryPush(const DISMEMBERMENT_CREATION_DATA& aData);

        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;   // 0x0000
        char BufferA[0x7000];                                             // 0x0A00
        DismemberState* PendingA[256];                                    // 0x7A00
        BSTAtomicValue<unsigned __int64> Claimed;                         // 0x8200
        char cPad8208[0x38];
        volatile unsigned __int64 Committed;                              // 0x8240
        char cPad8248[0x38];
        unsigned __int64 ProcessCursor;                                   // 0x8280
        char cPad8288[0x38];
        volatile unsigned __int64 PostProcessCursor;                      // 0x82C0
        char cPad82C8[0x38];
        BSTAtomicValue<unsigned __int64> ConsumptionBarrier;              // 0x8300
        char cPad8308[0x78];
    };
};

// Takes a free state, claims the next pending slot (unless the ring is full up to the post-process cursor), builds
// the state there from the creation data and commits the slot in claim order. Returns whether a free state was taken.
// src: PC_PDB_2019 0x1402afc70
bool BGSDismembermentManager::DismemberStateRing::TryPush(const DISMEMBERMENT_CREATION_DATA& aData)
{
    DismemberState* pState = Free.Next();
    const bool bHaveState = pState != 0;
    if (bHaveState)
    {
        unsigned int uiSpins = 0;
        unsigned __int64 uiSeen = Claimed.Value;
        unsigned __int64 uiNext = uiSeen + 1;
        unsigned __int64 uiSlot = uiSeen;
        while (static_cast<unsigned char>(PostProcessCursor ^ uiNext) != 0)
        {
            uiSeen = static_cast<unsigned __int64>(_InterlockedCompareExchange64(reinterpret_cast<__int64*>(&Claimed.Value),
                static_cast<__int64>(uiNext), static_cast<__int64>(uiSlot)));
            if (uiSeen == uiSlot)
            {
                PendingA[static_cast<unsigned char>(uiSlot)] = new (pState) DismemberState(aData);
                _mm_mfence();
                while (Committed != uiSlot)
                {
                    if (uiSpins < 10000)
                    {
                        ++uiSpins;
                        Sleep(0);
                    }
                    else
                    {
                        Sleep(1);
                    }
                }
                Committed = uiNext;
                break;
            }
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            uiNext = uiSeen + 1;
            uiSlot = uiSeen;
        }
    }
    return bHaveState;
}
}   // namespace f4m_1402afc70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
