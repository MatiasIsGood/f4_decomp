// src/f4staging/f4blk_142800000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x142809720
namespace f4m_142809720 {
class NiAVObject;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<void (*)(void*, bool), void*> VisibilityCallback;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

struct Entry_142809720;

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }
};
struct CallbackMap_142809720;
struct NoOpPreviousValueFunctor_142809720 {};

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor>
bool FUN_14280b870(CallbackMap_142809720* apThis, Entry_142809720* apEntries, unsigned int auiHash,
                   NiAVObject* const& aKey, const VisibilityCallback& aValue,
                   NoOpPreviousValueFunctor_142809720& arFunctor);
// BSTScatterTableBase<...>::Rehash
void FUN_14280d3e0(CallbackMap_142809720* apThis);

extern Entry_142809720* DAT_1438c7928;          // callback map entries

// BSTScatterTable<NiAVObject*, BSTTuple<void(*)(void*,bool),void*>> kernel (BSPreCulledObjects callback map)
struct CallbackMap_142809720
{
};

extern bool DAT_1438c7890;                      // callbacks enabled
extern BSSpinLock DAT_1467222f0;                // callback map lock
extern CallbackMap_142809720 DAT_1438c7908;     // callback map

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObj, const VisibilityCallback& arCallback);
}

// src: PC_PDB_2019 0x142809720
void BSPreCulledObjects::AddVisibilityCallBackForObj(NiAVObject* apObj, const VisibilityCallback& arCallback)
{
    NiAVObject* pObj = apObj;
    if (DAT_1438c7890)
    {
        BSAutoLock<BSSpinLock> lock(DAT_1467222f0);
        if (arCallback.first)
        {
            unsigned int uiHash = BSTScatterTableDefaultHashPolicy<NiAVObject*>()(pObj);
            NoOpPreviousValueFunctor_142809720 functor;
            while (!FUN_14280b870(&DAT_1438c7908, DAT_1438c7928, uiHash, apObj, arCallback, functor))
                FUN_14280d3e0(&DAT_1438c7908);
        }
    }
}
}   // namespace f4m_142809720
