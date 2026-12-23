// src/f4staging/f4blk_1400b0000_a_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x1400bad50
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1400bad50 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400bad50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types below)

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, assignments, dereference,
// conversion, getPtr, comparisons, Acquire and Release); the bodies as the game's own copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

class HandleManager;


// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer, its parameters, the const overload this function calls)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class TESObjectREFR: bases, GetHandle); layout from the PDB records of its bases
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// src: PDB 1.10.155 (struct REF_ACTIVATE_DATA: members at their offsets, the size 0x8)
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;
};

template <class T>
unsigned int CountSimpleListItems(const BSSimpleList<T>& arList)
{
    unsigned int uiCount = 0;
    for (const BSSimpleList<T>* pNode = &arList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item)
            ++uiCount;
    }
    return uiCount;
}

// src: PDB 1.10.155 (class ExtraActivateRef: base, CompareImpl and its parameter, members at their offsets, the size 0x30)
class ExtraActivateRef : public BSExtraData
{
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    const REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef) const;

    unsigned char cActivateFlags;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;
};


const REF_ACTIVATE_DATA* ExtraActivateRef::GetData(TESObjectREFR* apRef) const
{
    const REF_ACTIVATE_DATA* pFoundData = 0;
    if (apRef)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHandle = apRef->GetHandle();
        for (const BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &ParentList; pNode && (pNode->m_pkNext || pNode->m_item); pNode = pNode->m_pkNext)
        {
            REF_ACTIVATE_DATA* pData = pNode->m_item;
            if (pData->hActivateRef == hHandle)
            {
                pFoundData = pData;
                break;
            }
        }
    }
    return pFoundData;
}

bool ExtraActivateRef::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraActivateRef& rCompare = static_cast<const ExtraActivateRef&>(arCompare);
    bool bDifferent; // Q14: the single result flag, kept for the bytes (the PDB lists no such local)
    if (cActivateFlags != rCompare.cActivateFlags || CountSimpleListItems(ParentList) != CountSimpleListItems(rCompare.ParentList))
        bDifferent = true;
    else
    {
        bDifferent = false;
        const BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &ParentList; // Q14: the current list node, kept for the bytes (the PDB lists no such local)
        while (pNode && (pNode->m_pkNext || pNode->m_item) && !bDifferent)
        {
            REF_ACTIVATE_DATA* pData = pNode->m_item; // Q14: the current entry, kept for the bytes (the PDB lists no such local)
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdataref(pData->hActivateRef);
            const REF_ACTIVATE_DATA* pFound = rCompare.GetData(spdataref); // Q14: the found entry, kept for the bytes (the PDB lists no such local)
            if (pFound && !memcmp(pFound, pData, sizeof(REF_ACTIVATE_DATA)))
                pNode = pNode->m_pkNext;
            else
                bDifferent = true;
        }
    }
    return bDifferent;
}
}   // namespace f4m_1400bad50
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
