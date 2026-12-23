// src/f4staging/f4blk_140130000_b_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"

// @f4 0x14013b870
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14013b870 {
// Source: disassembly of 0x14013b870 + PDB function facts (name, parameters) and PDB class layouts of
// BGSDestructibleObjectForm, DestructibleObjectData, BGSDamageType, BGSDamageType::Data,
// BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>, BGSTypedFormValuePair::SharedVal;
// shared BSTArray.h; BSTArray<T, Allocator> as BSTArray_inst.h (flag-only copy, Q5 debt); BaseFormComponent.h, TESForm.h.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESObjectREFR;
class ActorValueInfo;
class MagicItem;
class DestructibleObjectStage;

// src: PC_PDB_2019 BSTArrayConstIterator<T> (pCurrent)
template<class T> class BSTArrayConstIterator
{
public:
    // src: reasoned (iterator constructor, body from the disassembly)
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PC_PDB_2019 BSTArrayIterator<T> : BSTArrayConstIterator<T>
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    // src: reasoned (iterator members, bodies from the disassembly)
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return this->pCurrent != arOther.pCurrent; }
};

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer())); }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size); }
};

// src: PC_PDB_2019 BGSTypedFormValuePair::SharedVal
struct BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// src: PC_PDB_2019 BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>
template<class T0, class T1> struct BSTTuple
{
    T0 First;
    T1 Second;
};

// src: PC_PDB_2019 DestructibleObjectData (fields up to the last one used)
class DestructibleObjectData
{
public:
    unsigned int iHealth;
    unsigned char cNumStages;
    unsigned char cFlags;
    DestructibleObjectStage** pStagesArray;
    BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pDamageTypesA;
};

// src: PC_PDB_2019 BGSDamageType
class BGSDamageType : public TESForm
{
public:
    // src: PC_PDB_2019 BGSDamageType::Data
    struct Data
    {
        ActorValueInfo* pResistance;
        MagicItem* pSpell;
    };
    Data kData;
};

// src: PC_PDB_2019 BGSDestructibleObjectForm
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void DamageObject(TESObjectREFR* apRef, float afDamage, bool abSelfDamage);
    void DamageObject(TESObjectREFR* apRef, const ActorValueInfo* apResistance, float afDamage, bool abSelfDamage);

    DestructibleObjectData* pData;
};

void BGSDestructibleObjectForm::DamageObject(TESObjectREFR* apRef, const ActorValueInfo* apResistance, float afDamage, bool abSelfDamage)
{
    if (pData && pData->pDamageTypesA) {
        for (auto& kPair : *pData->pDamageTypesA) {
            TESForm* pForm = kPair.First;
            unsigned int uiValue = kPair.Second.i;
            // src: reasoned (form type 12 = the damage type forms whose kData this reads)
            if (pForm && pForm->cFormType == 12 && uiValue && static_cast<BGSDamageType*>(pForm)->kData.pResistance == apResistance) {
                float fResist = uiValue * 0.01f;
                afDamage *= 1.0f - (fResist > 1.0f ? 1.0f : fResist);   // Q14: clamp written inside the product, as the game's code
            }
        }
    }
    DamageObject(apRef, afDamage, abSelfDamage);
}
}   // namespace f4m_14013b870
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
