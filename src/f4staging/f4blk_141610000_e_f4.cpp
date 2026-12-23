// src/f4staging/f4blk_141610000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x14161eb80
namespace f4m_14161eb80 {
// src: PC_PDB_2019 0x14161eb80

class BSFixedString {
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

struct SubgraphIdentifier {

    bool operator==(const SubgraphIdentifier& a) const { return uiID == a.uiID; }
    union {
        unsigned __int64 uiID;
        unsigned int uiLow;
    };
};

class hkbCharacter {
public:
    char pad[0x80];
    class hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph {
public:
    char pad[0x30];
    unsigned __int64 m_uniqueIdForBS;
};

class hkbStateMachine {
public:
    char pad[0x38];
    hkStringPtr m_name;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};

template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), uiLength(0), uiMaxLength(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    unsigned int length() const
    {
        if (uiLength == 0xFFFF)
            return (unsigned int)strlen(pString);
        return uiLength;
    }
    char cBuffer[N];
    const char* pString;
    unsigned short uiLength;
    unsigned short uiMaxLength;
};

class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& arGraph, unsigned __int64 auiID, SubgraphIdentifier& arIdentifier);
};
extern BSBehaviorGraphSwapSingleton* DAT_145a58600;
extern SubgraphIdentifier DAT_145b02cf0;

namespace BShkbUtils {
    void CreateBehaviorPrependedName(const hkbBehaviorGraph* apGraph, const hkStringPtr& arName, BSStaticStringT<260>& arResult);
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int uiCapacity;
    union {
        void* pHeap;
        char cLocal[N];
    };
    void* GetData() const { return (uiCapacity & 0x80000000) ? (void*)&cLocal : pHeap; }
};

template <class T>
class BSTIterator {
public:
    BSTIterator(T* p) : pCur(p) {}
    ~BSTIterator() {}
    bool operator!=(const BSTIterator& a) const { return pCur != a.pCur; }
    bool operator==(const BSTIterator& a) const { return pCur == a.pCur; }
    T* operator->() const { return pCur; }
    BSTIterator& operator++() { ++pCur; return *this; }
    T* pCur;
};

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    typedef BSTIterator<T> iterator;
    __forceinline iterator ibegin() const { return iterator(!size ? 0 : data()); }
    __forceinline iterator iend() const { return iterator(!size ? 0 : data() + size); }
    __forceinline iterator iat(unsigned int i) const { return iterator(!size ? 0 : data() + i); }
    T* data() const { return (T*)this->GetData(); }
    T* iter(unsigned int i) const { return size ? data() + i : 0; }
    T* begin() const { return iter(0); }
    T* end() const { return size ? data() + size : 0; }
    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

class AnimGraphExt {
public:
    char pad[0x138];
    SubgraphIdentifier Identifier;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        SubgraphIdentifier Identifier;
        BSFixedString BehaviorPrependedStateMachineName;
        bool bInUse;
    };

private:
    bool RemoveStateMachineFromContourQueue(const hkbContext& arContextC, const hkbStateMachine& arStateMachineC, PushedSpeedContourInfo& arContourInfo);
public:
    char pad[0x328];
    BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> > SpeedContourQueueA;
    char pad2[0x370 - 0x350];
    AnimGraphExt* pExt;
};

bool BShkbAnimationGraph::RemoveStateMachineFromContourQueue(const hkbContext& arContextC, const hkbStateMachine& arStateMachineC, PushedSpeedContourInfo& arContourInfo)
{
    bool bResult = false;
    SubgraphIdentifier identifier;
    BSStaticStringT<260> behaviorPrependedName;
    BShkbUtils::CreateBehaviorPrependedName(arContextC.m_behavior, arStateMachineC.m_name, behaviorPrependedName);
    if (behaviorPrependedName.length()) {
        identifier = pExt ? pExt->Identifier : DAT_145b02cf0;
        hkbBehaviorGraph* pBehavior = arContextC.m_behavior;
        if (pBehavior != (arContextC.m_rootBehavior ? arContextC.m_rootBehavior : arContextC.m_character->m_behaviorGraph) && pBehavior)
            DAT_145a58600->GetSubGraphID(*this, pBehavior->m_uniqueIdForBS, identifier);
        if (identifier.uiID) {
            arContourInfo.Identifier = identifier;
            arContourInfo.BehaviorPrependedStateMachineName = behaviorPrependedName.c_str();
    BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::iterator it = SpeedContourQueueA.ibegin();
    while (it != SpeedContourQueueA.iend() && true) {
        if (arContourInfo.Identifier == it->Identifier && arContourInfo.BehaviorPrependedStateMachineName.pData == it->BehaviorPrependedStateMachineName.pData) {
            unsigned int uiIndex = (unsigned int)(it.pCur - SpeedContourQueueA.data());
            SpeedContourQueueA.Remove(uiIndex, 1);
            it = SpeedContourQueueA.iat(uiIndex);
        } else {
            ++it;
        }
    }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14161eb80
