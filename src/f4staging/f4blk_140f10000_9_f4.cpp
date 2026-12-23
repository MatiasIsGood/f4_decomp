// src/f4staging/f4blk_140f10000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140f196a0
namespace f4m_140f196a0 {
// src: PC_PDB_2019 (class BSTempEffect: the virtuals this functor uses)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void unresolved_vfunc_01();   // slot 1
    virtual void unresolved_vfunc_02();   // slot 2
    virtual void unresolved_vfunc_03();   // slot 3
    virtual void unresolved_vfunc_04();   // slot 4
    virtual void unresolved_vfunc_05();   // slot 5
    virtual void unresolved_vfunc_06();   // slot 6
    virtual void unresolved_vfunc_07();   // slot 7
    virtual void unresolved_vfunc_08();   // slot 8
    virtual void unresolved_vfunc_09();   // slot 9
    virtual void unresolved_vfunc_10();   // slot 10
    virtual void unresolved_vfunc_11();   // slot 11
    virtual void unresolved_vfunc_12();   // slot 12
    virtual void unresolved_vfunc_13();   // slot 13
    virtual void unresolved_vfunc_14();   // slot 14
    virtual void unresolved_vfunc_15();   // slot 15
    virtual void unresolved_vfunc_16();   // slot 16
    virtual void unresolved_vfunc_17();   // slot 17
    virtual void unresolved_vfunc_18();   // slot 18
    virtual void unresolved_vfunc_19();   // slot 19
    virtual void unresolved_vfunc_20();   // slot 20
    virtual void unresolved_vfunc_21();   // slot 21
    virtual void unresolved_vfunc_22();   // slot 22
    virtual void unresolved_vfunc_23();   // slot 23
    virtual void unresolved_vfunc_24();   // slot 24
    virtual void unresolved_vfunc_25();   // slot 25
    virtual void unresolved_vfunc_26();   // slot 26
    virtual void unresolved_vfunc_27();   // slot 27
    virtual void unresolved_vfunc_28();   // slot 28
    virtual void unresolved_vfunc_29();   // slot 29
    virtual void unresolved_vfunc_30();   // slot 30
    virtual void unresolved_vfunc_31();   // slot 31
    virtual void unresolved_vfunc_32();   // slot 32
    virtual void unresolved_vfunc_33();   // slot 33
    virtual void unresolved_vfunc_34();   // slot 34
    virtual void unresolved_vfunc_35();   // slot 35
    virtual void unresolved_vfunc_36();   // slot 36
    virtual void unresolved_vfunc_37();   // slot 37
    virtual void unresolved_vfunc_38();   // slot 38
    virtual void unresolved_vfunc_39();   // slot 39
    virtual void unresolved_vfunc_40();   // slot 40
    virtual void unresolved_vfunc_41();   // slot 41
    virtual void unresolved_vfunc_42();   // slot 42
    virtual bool Update(float afTime);                              // slot 43
    virtual void unresolved_vfunc_44();   // slot 44
    virtual void unresolved_vfunc_45();   // slot 45
    virtual void unresolved_vfunc_46();   // slot 46
    virtual void unresolved_vfunc_47();   // slot 47
    virtual void unresolved_vfunc_48();   // slot 48
    virtual void unresolved_vfunc_49();   // slot 49
    virtual void unresolved_vfunc_50();   // slot 50
    virtual void unresolved_vfunc_51();   // slot 51
    virtual void unresolved_vfunc_52();   // slot 52
    virtual bool GetStackable() const;                              // slot 53
    virtual bool GetStackableMatch(BSTempEffect* apEffect) const;   // slot 54
    virtual void Push();                                            // slot 55
    virtual void Pop();                                             // slot 56
};

// src: PC_PDB_2019 (class TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueDetachTempEffect(BSTempEffect* apEffect);
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>: data, capacity, size)
class TempEffectArray
{
public:
    class iterator
    {
    public:
        iterator(BSTempEffect* const* apCurrent) : pCurrent(apCurrent) {}
        BSTempEffect* operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        BSTempEffect* const* pCurrent;
    };

    iterator begin() const
    {
        BSTempEffect* const* pBegin = 0;
        if (uiSize)
            pBegin = pData;
        return iterator(pBegin);
    }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    // Calls the functor on every element until it asks to stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (arFunctor(*kIter) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    BSTempEffect** pData;      // 0x00
    unsigned int uiCapacity;   // 0x08
    char cArray0C[0x04];
    unsigned int uiSize;       // 0x10
    char cArray14[0x04];
};

// src: PC_PDB_2019 (class ProcessLists: the magic temp effects and their lock)
class ProcessLists
{
public:
    // Calls the functor on every magic temp effect, under the effects' lock.
    template <class F>
    void ForEachMagicTempEffect(F& arFunctor) const
    {
        BSAutoLock<BSSpinLock> kLock(kMagicEffectsLock);
        aMagicEffects.ForEach(arFunctor);
    }

    char cProcessLists00[0x118];
    TempEffectArray aMagicEffects;           // 0x118
    mutable BSSpinLock kMagicEffectsLock;    // 0x130
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue interface
extern ProcessLists* DAT_1458cee98;         // the process lists

namespace
{
    // Pops the stacked effects that match an effect.
    struct PopMatchingEffectsFunctor
    {
        BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
        {
            if (apEffect && apEffect->GetStackable() && apEffect->GetStackableMatch(pEffect))
                apEffect->Pop();
            return BSContainer::Continue;
        }

        BSTempEffect* pEffect;
    };

    // Updates a temp effect; an effect that has finished is detached, and the stacked effects it matched are popped.
    struct UpdateAndRemoveFunctor
    {
        bool operator()(BSTempEffect* apEffect) const;

        float fTime;
    };
}

// src: PC_PDB_2019 0x140f196a0
bool UpdateAndRemoveFunctor::operator()(BSTempEffect* apEffect) const
{
    bool bRemove = true;
    if (apEffect)
    {
        bRemove = !apEffect->Update(fTime);
        if (bRemove)
        {
            DAT_145ac64f0->QueueDetachTempEffect(apEffect);

            PopMatchingEffectsFunctor kPopMatching = { apEffect };
            DAT_1458cee98->ForEachMagicTempEffect(kPopMatching);
        }
    }
    return bRemove;
}
}   // namespace f4m_140f196a0
