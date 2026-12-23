// src/f4staging/f4blk_1400c0000_9_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400c96b0
namespace f4m_1400c96b0 {
class TESForm;
class ExtraLinkedRef;

// Closure of the linked-reference removal predicate built in ExtraLinkedRef::InitItem: captures this and the owner by reference.
struct RemoveLinkedReference
{
    RemoveLinkedReference* FUN_1400c96b0(ExtraLinkedRef* apLinkedRef, TESForm** appOwner);

    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

// src: reasoned name unknown; kept as the placeholder.
RemoveLinkedReference* RemoveLinkedReference::FUN_1400c96b0(ExtraLinkedRef* apLinkedRef, TESForm** appOwner)
{
    pLinkedRef = apLinkedRef;
    ppOwner = appOwner;
    return this;
}
}   // namespace f4m_1400c96b0

// @f4 0x1400c96f0
namespace f4m_1400c96f0 {
class TESFile;
class TESObjectREFR;

class TESForm
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    template <class T>
    static bool InitItemT(T*& aprForm, unsigned int& aiFormID, TESForm* apOwner);
};

void noop();

class ExtraLinkedRef
{
public:
    struct LinkedRef
    {
        bool IsTransient() const;

        void* pKeyword;
        TESObjectREFR* pRef;
    };

    uint8_t unk00[0x38];
    bool bTransientRefs;
};

// Closure of the linked-reference removal predicate built in ExtraLinkedRef::InitItem: captures this and the owner by reference.
struct RemoveLinkedReference
{
    uint32_t FUN_1400c96f0(ExtraLinkedRef::LinkedRef& arRef, bool& abRemove);

    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

// src: reasoned name unknown; kept as the placeholder.
uint32_t RemoveLinkedReference::FUN_1400c96f0(ExtraLinkedRef::LinkedRef& arRef, bool& abRemove)
{
    uint32_t uiFormID = 0;
    TESObjectREFR* pRef = arRef.pRef;
    bool bLoad = !pLinkedRef->bTransientRefs && !arRef.IsTransient();
    if (bLoad)
    {
        if (!TESForm::InitItemT<TESObjectREFR>(pRef, uiFormID, *ppOwner))
            noop();
    }
    else if (pRef)
    {
        uiFormID = (uint32_t)(uintptr_t)pRef;
        TESForm::AddCompileIndex(uiFormID, (*ppOwner)->GetFile(-1));
        pRef = (TESObjectREFR*)(uintptr_t)uiFormID;
    }
    if (pRef)
        arRef.pRef = pRef;
    else
        abRemove = true;
    return 1;
}
}   // namespace f4m_1400c96f0
