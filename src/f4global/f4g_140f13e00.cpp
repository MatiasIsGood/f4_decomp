#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSSaveGameBuffer;
class BSTempEffect;

enum TEMP_EFFECT_TYPE;

// A reference-counted pointer of the scene graph
template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// Writes values into a save game
class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(unsigned int auiValue);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiFlags);
};

// A short-lived visual effect attached to a reference
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual bool RegisterStreamables(void* apStream);
    virtual void SaveBinary(void* apStream);
    virtual bool IsEqual(const BSTempEffect* apOther);
    virtual void ProcessClone(void* apCloningProcess);
    virtual void unk108();
    virtual void unk110();
    virtual const void* GetStreamableRTTI();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void Update(bool abCallback, float afTimeElapsed) {}
    virtual void unk160();
    virtual bool GetShouldSave();
    virtual void unk170();
    virtual TEMP_EFFECT_TYPE GetType();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void FinishLoadGame(void* apBuffer);
};

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> TempEffectArray;

template <>
class BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class const_iterator
    {
    public:
        const_iterator(NiPointer<BSTempEffect>* a_p) : m_p(a_p) {}
        NiPointer<BSTempEffect>& operator*() const { return *m_p; }
        const_iterator& operator++() { ++m_p; return *this; }
        bool operator!=(const const_iterator& a_rhs) const { return m_p != a_rhs.m_p; }

    private:
        NiPointer<BSTempEffect>* m_p;
    };

    bool empty() const { return size == 0; }
    const_iterator begin() { return const_iterator(empty() ? nullptr : static_cast<NiPointer<BSTempEffect>*>(data)); }
    const_iterator end() { return const_iterator(empty() ? nullptr : static_cast<NiPointer<BSTempEffect>*>(data) + size); }
};

namespace {

// Saves the effects that are worth saving, headed by their number
// src: PC_PDB_2019 0x140f13e00
void ConditionedSaveGameArray(BGSSaveGameBuffer* apSaveGameBuffer, TempEffectArray& arArray)
{
    BGSSaveGameBuffer* pBuffer = apSaveGameBuffer;
    unsigned int uiCount = 0;
    for (NiPointer<BSTempEffect>& spEffect : arArray) {
        if (spEffect->GetShouldSave())
            ++uiCount;
    }

    pBuffer->SaveVariableSizedValue(uiCount);

    for (NiPointer<BSTempEffect>& spEffect : arArray) {
        if (spEffect->GetShouldSave()) {
            const TEMP_EFFECT_TYPE eType = spEffect->GetType();
            pBuffer->SaveDataEndian(&eType, sizeof(eType), 4, 0);
            spEffect->SaveGame(pBuffer);
        }
    }
}
}
