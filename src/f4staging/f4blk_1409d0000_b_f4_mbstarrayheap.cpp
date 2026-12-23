// src/f4staging/f4blk_1409d0000_b_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1409db4a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1409db4a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1409db4a0 (the target)
// src: PDB 1.10.155 (namespace, class, struct, union, enumeration, member, method and parameter names, the captured
// locals' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class EnchantmentItem;
class BGSMaterialSwap;
class BGSKeywordForm;
class BGSBlockBashData;
class TESForm;

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the constructor the array uses, the destructor,
// the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the constructor the array uses, the destructor, the
// dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin and end, const and not)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the pair's two members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union SharedVal: the value as an integer or a float)
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    // src: PDB 1.10.155 (the free function templates)
    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);

    template <class TFunctor>
    void ForEachPairFloat(const TFunctor& arFunc, BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
}

// src: PDB 1.10.155 (class TBO_InstanceData: the virtual destructor; its base BSIntrusiveRefCounted at 0x08 is a gap)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class TESObjectARMO, the class of its nested struct; struct TESObjectARMO::InstanceData: the base,
// the members up to the damage types and the member template ForEachDamageType; the size, 0x58)
class TESObjectARMO
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        template <class TFunctor>
        void ForEachDamageType(const TFunctor& arFunc) const;

        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 10
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;  // 18
        BGSBlockBashData* pBlockBashData;                                   // 20
        BGSKeywordForm* pKeywords;                                          // 28
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;  // 30
        uint8_t unknown038[0x20];
    };
};

namespace
{
    // The lambda inside this function's functor, written out as the closure the compiler generates (its constructor, its
    // captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda inside the call operator of GetArmorDamageResistance's lambda: its constructor, its
    // captures in their order, its call operator and their parameters)
    class lambda_f1e13723063e08eff8ec9aa4633260da
    {
    public:
        lambda_f1e13723063e08eff8ec9aa4633260da(TESForm*& _ApwResistedTypeForm, float& _FtotalDamageResistance,
                                                bool& _BfoundMatchingResistance)
            : apwResistedTypeForm(_ApwResistedTypeForm),
              ftotalDamageResistance(_FtotalDamageResistance),
              bfoundMatchingResistance(_BfoundMatchingResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwArmorResistTypeForm, unsigned int auiArmorResistValue) const
        {
            if (apwResistedTypeForm == apwArmorResistTypeForm)
            {
                ftotalDamageResistance += static_cast<float>(auiArmorResistValue);
                bfoundMatchingResistance = true;
            }
            return bfoundMatchingResistance ? BSContainer::Stop : BSContainer::Continue;
        }

        TESForm*& apwResistedTypeForm;
        float& ftotalDamageResistance;
        bool& bfoundMatchingResistance;
    };

    // The lambda of GetArmorDamageResistance (this function's functor), written out as the closure the compiler
    // generates (its constructor, its captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetArmorDamageResistance: its constructor, its captures in
    // their order and its call operator)
    class lambda_df568f18541b45a21491b5a12813e931
    {
    public:
        lambda_df568f18541b45a21491b5a12813e931(const TESObjectARMO::InstanceData& _ArArmorInstance,
                                                float& _FtotalDamageResistance)
            : arArmorInstance(_ArArmorInstance), ftotalDamageResistance(_FtotalDamageResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwResistedTypeForm, float) const;

        const TESObjectARMO::InstanceData& arArmorInstance;
        float& ftotalDamageResistance;
    };
}

// src: PDB 1.10.155 (BGSTypedFormValuePair::ForEachPair, the instance for the inner lambda; the game inlines it here)
template <>
inline void BGSTypedFormValuePair::ForEachPair<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc,
    const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (const BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.i) == BSContainer::Stop)
                break;
        }
    }
}

// src: PDB 1.10.155 (TESObjectARMO::InstanceData::ForEachDamageType, the instance for the inner lambda; the game inlines
// it here)
template <>
inline void TESObjectARMO::InstanceData::ForEachDamageType<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc) const
{
    BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA);
}

// src: PDB 1.10.155 0x1409d05d0 (the lambda's call operator; the game inlines it here)
inline BSContainer::ForEachResult lambda_df568f18541b45a21491b5a12813e931::operator()(TESForm* apwResistedTypeForm,
                                                                                      float) const
{
    bool bfoundMatchingResistance = false;
    arArmorInstance.ForEachDamageType(
        lambda_f1e13723063e08eff8ec9aa4633260da(apwResistedTypeForm, ftotalDamageResistance, bfoundMatchingResistance));
    return BSContainer::Continue;
}

// The instance of the namespace's free function template for GetArmorDamageResistance's lambda, written as its explicit
// specialization (the primary template is declared only; an explicit instantiation does not bind).
// src: PDB 1.10.155 0x1409db4a0 (BGSTypedFormValuePair::ForEachPairFloat, the instance for that lambda)
template <>
void BGSTypedFormValuePair::ForEachPairFloat<lambda_df568f18541b45a21491b5a12813e931>(
    const lambda_df568f18541b45a21491b5a12813e931& arFunc,
    BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.f) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace f4m_1409db4a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
