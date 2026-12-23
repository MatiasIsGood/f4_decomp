#include "f4_common.h"
#include "BSTArray.h"

class BSFixedString;
bool operator==(const BSFixedString& akLeft, const char* apRight);

// A form; only the entry used here is named.
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID() const;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }
    T* end()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }
};

enum ENUM_FORM_ID {
    kFormIDCount = 0x9F
};

// Finds the image space modifier with a given editor name; returns false to stop the search.
struct ImageSpaceModifierFinder {
    bool operator()(TESForm* apForm)
    {
        if (*m_pName == apForm->GetFormEditorID()) {
            m_pResult = apForm;
            return false;
        }
        return true;
    }

    TESForm* m_pResult;
    const BSFixedString* m_pName;
};

class TESDataHandler {
public:
    // src: PC_PDB_2019 0x140398060
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
    {
        BSTArray<TESForm*>& rForms = m_aFormArrays[aeType];
        TESForm** ppIter = rForms.begin();
        TESForm** ppEnd = rForms.end();
        for (; ppIter != ppEnd; ++ppIter) {
            TESForm* pForm = *ppIter;
            if (pForm && !arFunc(pForm)) {
                break;
            }
        }
    }

    char unk00[0x68];
    BSTArray<TESForm*> m_aFormArrays[kFormIDCount];
};

template void TESDataHandler::ForEachFormOfType<ImageSpaceModifierFinder>(ENUM_FORM_ID, ImageSpaceModifierFinder&);
