// src/f4staging/f4blk_140c50000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140c53c20
namespace f4m_140c53c20 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
};

extern const NiRTTI DAT_145a6ac98;   // ReferenceEffect::ms_RTTI (no map name; ReferenceEffect::GetRTTI 0x140c7cdc0 returns it)

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

class WeaponEnchantmentController : public ReferenceEffectController
{
};

// src: PC_PDB_2019 (class BSTempEffect, 48 bytes); only what is used here is declared
class BSTempEffect : public NiObject
{
public:
    char cPad10[0x30 - 0x10];   // fLifetime, pCell, fAge, bInitialized, uiEffectID
};

// src: PC_PDB_2019 (class ReferenceEffect, 72 bytes); only what is used here is declared
class ReferenceEffect : public BSTempEffect
{
public:
    ReferenceEffectController* pController;   // 30
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists); only what is used here is declared
class ProcessLists
{
public:
    // src: PC_PDB_2019 (ForEachMagicTempEffect<ClearControllerEnchantmentEffectsVisitor>, kept at 0x140c55970)
    template <class F>
    void ForEachMagicTempEffect(F& arFunctor) const
    {
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        MagicEffectA.ForEach(arFunctor);
    }

    char cPad00[0x118];
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;   // 118
    mutable BSSpinLock MagicEffectsLock;               // 130
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace
{
// src: PC_PDB_2019 (ClearControllerEnchantmentEffectsVisitor, operator() kept at 0x140c55e70)
class ClearControllerEnchantmentEffectsVisitor
{
public:
    explicit ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController* apController) : pController(apController) {}

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (NiObject::IsKindOf(&DAT_145a6ac98, apEffect))
        {
            ReferenceEffect* pEffect = static_cast<ReferenceEffect*>(apEffect);
            if (pEffect->pController == pController)
                pEffect->pController = 0;
        }
        return BSContainer::kContinue;
    }

    ReferenceEffectController* pController;
};
}

// src: PC_PDB_2019 (class ActorMagicCaster, 256 bytes); only what is used here is declared
class ActorMagicCaster
{
public:
    void DetachEnchantmentVisuals();

    char cPad00[0xe8];   // MagicCaster, SimpleAnimationGraphManagerHolder, BSTEventSink, CastingArtData ... pWaitingForCastingArt
    WeaponEnchantmentController* pWeaponEnchantmentController;   // E8
};

// src: PC_PDB_2019 0x140c53c20
void ActorMagicCaster::DetachEnchantmentVisuals()
{
    if (pWeaponEnchantmentController)
    {
        ClearControllerEnchantmentEffectsVisitor kVisitor(pWeaponEnchantmentController);
        DAT_1458cee98->ForEachMagicTempEffect(kVisitor);
        delete pWeaponEnchantmentController;
        pWeaponEnchantmentController = 0;
    }
}
}   // namespace f4m_140c53c20
