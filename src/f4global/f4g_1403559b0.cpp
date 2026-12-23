#include "f4_common.h"
#include "BSTArray.h"

enum ENUM_FORM_ID : int;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08; // meaning unknown
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESRace : public TESForm {};
class IKeywordFormBase;
class IRaceSubGraphDataFunctor;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap; // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class U>
    uint32_t Add(U aItem);

    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class BGSAnimationSubGraphDataSingleton
{
public:
    void ForEachDataOfRace(uint32_t aiFormID, IRaceSubGraphDataFunctor& arFunctor) const;
};

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70; // BGSAnimationSubGraphDataSingleton::pinstanceS

namespace
{
    struct lambda_be64ae6f12ee87e8991bbd251f786bb4
    {
        BSTArray<const IKeywordFormBase*, BSScrapArrayAllocator>* pKeywords;
        IRaceSubGraphDataFunctor* pFunctor;

        void operator()(TESForm* apForm) const
        {
            if (apForm && apForm->cFormType == 0x11) {
                TESRace* pRace = static_cast<TESRace*>(apForm);
                pKeywords->Add(pRace);
                DAT_1458ced70->ForEachDataOfRace(pRace->iFormID, *pFunctor);
                pKeywords->Clear();
            }
        }
    };
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1403559b0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const lambda_be64ae6f12ee87e8991bbd251f786bb4&);
