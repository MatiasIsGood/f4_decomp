// src/f4staging/f4blk_140d00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d00110
namespace f4m_140d00110 {
enum ENUM_FORM_ID { kFormNone = 0 };
enum INITIAL_DATA_TYPE { kInitialDataNone = 0 };

class BGSChangeFlags {
public:
    unsigned int uiFlags;
};

class BGSFormChanges {
public:
    BGSChangeFlags ChangeFlags;
};

class TESObjectCELL;
class TESObjectREFR;
class BGSSaveFormBuffer;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03(); virtual void vfunc04(); virtual void vfunc05();
    virtual void vfunc06(); virtual void vfunc07(); virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc0a();
    virtual void vfunc0b(); virtual void vfunc0c(); virtual void vfunc0d(); virtual void vfunc0e(); virtual void vfunc0f();
    virtual void vfunc10();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) throw();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15(); virtual void vfunc16();
    virtual void vfunc17(); virtual void vfunc18(); virtual void vfunc19(); virtual void vfunc1a(); virtual void vfunc1b();
    virtual void vfunc1c(); virtual void vfunc1d(); virtual void vfunc1e(); virtual void vfunc1f(); virtual void vfunc20();
    virtual void vfunc21(); virtual void vfunc22(); virtual void vfunc23(); virtual void vfunc24(); virtual void vfunc25();
    virtual void vfunc26(); virtual void vfunc27(); virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc2a();
    virtual void vfunc2b(); virtual void vfunc2c(); virtual void vfunc2d(); virtual void vfunc2e(); virtual void vfunc2f();
    virtual void vfunc30(); virtual void vfunc31(); virtual void vfunc32();
    virtual TESObjectREFR* IsReference() throw();
    void SaveGameNoThrow(BGSSaveFormBuffer* apSaveGameBuffer) throw() { SaveGame(apSaveGameBuffer); }

    unsigned int GetFormID() const { return formID; }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

    char pad08[0xc];
    unsigned int formID;
    unsigned short pad18;
    unsigned char formType;
    unsigned char pad1b;
};

extern void FUN_140154060(TESForm* self, bool abValue) throw();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    void IncRefCount() { _InterlockedIncrement(&uiRefCountAndHandle); }
    long uiRefCountAndHandle;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& aHandle) throw();
};

class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL* apCell) throw();
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const throw();
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex) throw();
};
extern TESDataHandler* DAT_1458cf080;

class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm) throw();
    void InitForms(bool abLoadModels) throw();
};
extern BGSSaveLoadGame* DAT_145a73360;

class BGSSaveLoadManager {
public:
    unsigned char GetMinorVersion() throw();
};
extern BGSSaveLoadManager* DAT_145a735c8;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer() throw();
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer() throw();
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion) throw();
    unsigned int GetOverhead() throw();
    unsigned int GetBufferSize() const { return uiBufferPosition; }
    unsigned int uiFormID;
    BGSChangeFlags ChangeFlags;
    unsigned char cVersion;
    char pad21[7];
    TESForm* pForm;
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apSaveGameBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags) throw();
};

class BGSSaveLoadStatsMap {
protected:
    void AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer& arSaveFormBuffer) throw();
    void AddForm(unsigned int aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize,
                 unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion, bool abUnloaded) throw();
};

// src: PC_PDB_2019 0x140d00110
void BGSSaveLoadStatsMap::AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges) {
    TESObjectREFR* pRef = apForm->IsReference();
    if (pRef) {
        FUN_140154060(pRef, true);
        pRef->spExtraList->SetPersistentCell(static_cast<TESWorldSpace*>(DAT_1458cf080->GetFormOfTypeAtIndex(0x4a, 0))->GetPersistentCell());
    }
    DAT_145a73360->LoadForm(apForm);
    DAT_145a73360->InitForms(false);
    BGSSaveFormBuffer saveFormBuffer;
    BGSChangeFlags changeFlags = arChanges.ChangeFlags;
    saveFormBuffer.uiBufferPosition = 0;
    saveFormBuffer.SetHeader(apForm->GetFormID(), changeFlags, apForm->GetFormType(), DAT_145a735c8->GetMinorVersion());
    saveFormBuffer.pForm = apForm;
    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changeFlags);
    apForm->SaveGameNoThrow(&saveFormBuffer);
    unsigned int uiCompressedSize = GetCompressedSize(saveFormBuffer);
    AddForm(apForm->GetFormID(), apForm, apForm->GetFormType(), arChanges.ChangeFlags, saveFormBuffer.GetBufferSize(), uiCompressedSize,
            saveFormBuffer.GetOverhead(), 0, saveFormBuffer.cVersion, true);
    if (pRef) {
        pRef->IncRefCount();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pRef->GetHandle());
    }
}
}   // namespace f4m_140d00110
