// src/f4staging/f4blk_1403e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1403ef8a0
namespace f4m_1403ef8a0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer);
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectREFR;
class BGSScene;
class BGSInventoryList;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The object a handle points to, or null.
template <class T>
inline NiPointer<T> GetSmartPointer(const BSPointerHandle<T>& arHandle)
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spObject);
    return spObject;
}

// src: PC_PDB_2019 (BGSLoadFormBuffer: the form's change flags at 0x40)
class BGSLoadFormBuffer
{
public:
    char cData00[0x40];
    unsigned int uiChangeFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSScene: its flags at 0x28)
class BGSScene
{
public:
    bool QIsPlaying() const { return (cSceneFlags & 1) != 0; }   // name assumed

    char cData00[0x28];
    unsigned char cSceneFlags;   // 0x28
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();
    BGSScene* GetSceneExtra() const throw();
    void SetSceneExtra(BGSScene* apScene) throw();
};

// src: PC_PDB_2019 (TESForm: form flags at 0x10, form type at 0x1a)
class TESForm
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);

    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    void SetDisabled(bool abDisabled) throw();

    char cData08[8];
    unsigned int iFormFlags;              // 0x10
    char cData14[6];
    unsigned char cFormType;              // 0x1a
    char cData1b[5];
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the inventory at 0xf8 and the extra data at 0x100)
class TESObjectREFR : public TESForm
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);

    void DecRefCount() { kHandleRefObject.DecRefCount(); }
    void FUN_140152b90(BGSLoadFormBuffer* apBuffer) throw();   // TESForm::InitLoadGame
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const throw();
    bool FUN_140481c40() const throw();   // whether the reference is enabled opposite to its enable parent
    void UpdateEnableStateChildrenFlagsRecursive() throw();

    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xf8 - 0x30];
    BGSInventoryList* pInventoryList;     // 0xf8
    ExtraDataList* pExtraList;            // 0x100
};

// Finishes loading the reference from a save: its enable state from its enable parent, the extra data and inventory
// when they changed, and a stale scene.
// src: PC_PDB_2019 0x1403ef8a0
void TESObjectREFR::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FUN_140152b90(apLoadGameBuffer);
    NiPointer<TESObjectREFR> spParent = GetSmartPointer(GetEnableStateParent());
    if (spParent)
    {
        if (FUN_140481c40())
            SetDisabled(!spParent->IsDisabled());
        else
            SetDisabled(spParent->IsDisabled());
    }
    UpdateEnableStateChildrenFlagsRecursive();
    const TESObjectREFR* pAsActor = cFormType == 0x41 ? this : 0;   // an actor (ACHR) has more extra-data change flags
    if (apLoadGameBuffer->uiChangeFlags & (pAsActor ? 0xa6061b40 : 0xa6021f40))
        pExtraList->InitLoadGame(apLoadGameBuffer);
    if ((apLoadGameBuffer->uiChangeFlags & 0x8000020) && pInventoryList)
        pInventoryList->InitLoadGame(apLoadGameBuffer);
    BGSScene* pScene = pExtraList->GetSceneExtra();
    if (pScene && !pScene->QIsPlaying())
        pExtraList->SetSceneExtra(0);
}
}   // namespace f4m_1403ef8a0
