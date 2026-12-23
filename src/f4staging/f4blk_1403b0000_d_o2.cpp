// src/f4staging/f4blk_1403b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403bd030
namespace f4m_1403bd030 {
// addr: 0x1403bd030
// src: PC_PDB_2019 0x1403bd030
// src: public symbol name, PC_PDB_2019 0x1403bd030

// group record type tag
extern unsigned int DAT_1436d6dc8;
// child group record type tag
extern unsigned int DAT_1436d6810;

// FORM
struct FORM_1403bd030
{
    unsigned int type;
    unsigned int size;
    unsigned int flags;
    unsigned int id;
};

// TESFile
struct TESFile_1403bd030
{
    // NextForm
    bool FUN_140130f70(bool abSkipIgnored);

    char pad000[0x29c];
    FORM_1403bd030 CurrentForm;
};

// TESObjectCELL::IsFormCellChild
bool FUN_1403bcf20(FORM_1403bd030* apForm);

// TESObjectCELL::FindReferenceInFile
bool FUN_1403bd030(TESFile_1403bd030* apFile, unsigned int aiRefID)
{
    if (!apFile) return false;
    FORM_1403bd030* pForm = &apFile->CurrentForm;
    if (pForm->type == DAT_1436d6dc8) {
        if (!apFile->FUN_140130f70(true)) return false;
    } else if (pForm->type != DAT_1436d6810 || !FUN_1403bcf20(pForm)) {
        return false;
    }
    if (pForm->type != DAT_1436d6810) return false;
    unsigned int uiRemaining = pForm->size - 0x18;
    bool bOk = apFile->FUN_140130f70(true);
    if (!bOk) return false;
    aiRefID &= 0xffffff;
    bool bFound = false;
    unsigned int uiOffset = 0;
    FORM_1403bd030* pCur = &apFile->CurrentForm;
    do {
        if (uiOffset >= uiRemaining) break;
        if (pCur->type != DAT_1436d6810) {
            if ((apFile->CurrentForm.id & 0xffffff) == aiRefID) {
                bFound = true;
                break;
            }
            uiOffset += 0x18;
            uiOffset += pCur->size;
        } else {
            uiOffset += 0x18;
        }
        bOk = apFile->FUN_140130f70(true);
        if (bOk) pCur = &apFile->CurrentForm;
    } while (bOk);
    if (!bOk) return false;
    return bFound;
}
}   // namespace f4m_1403bd030

// @f4 0x1403bd140
namespace f4m_1403bd140 {
// src: PC_PDB_2019 0x1403bd140

class BSFile;
class TESBitArrayFile;
class TESObjectCELL;

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iForm;
    uint32_t iVersionControlID1;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

struct FORM_GROUP {
    uint32_t form;
    uint32_t iGroupSize;
    uint32_t iLabel;
    uint32_t iGroupType;
    uint32_t iVersionControlID1;
    uint32_t iVersionControlID2;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap {
public:
    uint64_t aTableData[6];
};

class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    bool NextForm(bool abSkipGroup);
    bool NextGroup();

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<uint32_t, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    uint64_t m_FileInfo[4];
    uint32_t fileHeaderInfo[3];
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<void*> listMastersData;
    uint32_t iMasterCount;
    TESFile** m_pMasterPtrs;
    uint64_t DeletedFormTime;
    uint8_t cCompileIndex;
    uint16_t sSmallFileCompileIndex;
    uint64_t cCreatedBy[2];
    uint64_t cSummary[2];
    char* pDecompressedFormBuffer;
    uint32_t iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    uint32_t iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

extern "C" {
    extern uint32_t DAT_1436d6810;
    extern uint32_t DAT_1436d6dc8;
}

class TESObjectCELL : public TESForm {
public:
    static bool IsFormCellChild(FORM* apForm);
    static bool FindLandDataInFile(TESFile* apFile);

private:
    static inline bool IsCellChildFormType(uint8_t acFormType) {
        switch (acFormType) {
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4B:
        case 0x4C:
            return true;
        default:
            return false;
        }
    }
};

// src: PC_PDB_2019 0x1403bd140
bool TESObjectCELL::FindLandDataInFile(TESFile* apFile) {
    if (!apFile) {
        return false;
    }

    FORM* pForm = &apFile->m_currentform;
    if (pForm->form != DAT_1436d6dc8) {
        return false;
    }
    if (!apFile->NextForm(true)) {
        return false;
    }
    if (!IsFormCellChild(pForm)) {
        return false;
    }
    if (!apFile->NextForm(true)) {
        return false;
    }
    if (!IsFormCellChild(pForm)) {
        return false;
    }
    if (pForm->form != DAT_1436d6810) {
        return false;
    }

    FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
    if (pGroup->iGroupType == 8) {
        apFile->NextGroup();
        if (!IsFormCellChild(pForm)) {
            return false;
        }
    }
    if (pGroup->iGroupType != 9) {
        return false;
    }

    apFile->NextForm(true);
    bool bFound = false;
    while (IsCellChildFormType(static_cast<uint8_t>(apFile->GetTESForm()))) {
        if (apFile->GetTESForm() == static_cast<ENUM_FORM_ID>(0x4B)) {
            bFound = true;
            break;
        }
        apFile->NextForm(true);
    }
    return bFound;
}
}   // namespace f4m_1403bd140

// @f4 0x1403bd270
namespace f4m_1403bd270 {
// addr: 0x1403bd270
// src: PC_PDB_2019 0x1403bd270 (TESObjectCELL::GetLootBag)
// Under the cell's reference lock, walks the cell's references from the back and returns the
// first one whose base object is the loot bag container.

// src: modding community (NiRefObject)
class NiRefObject_1403bd270
{
public:
    virtual ~NiRefObject_1403bd270();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject_1403bd270 : public NiRefObject_1403bd270
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESBoundObject_1403bd270;

// src: PC_PDB_2019 (OBJ_REFR, only the base object is used)
struct OBJ_REFR_1403bd270
{
    float fAngle[4];                    // 00
    float fLocation[4];                 // 10
    TESBoundObject_1403bd270* pObjectReference;   // 20
};

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its fields are not used here)
class TESForm_1403bd270
{
public:
    virtual ~TESForm_1403bd270();

    void* pSourceFiles;         // 08
    unsigned int iFormFlags;    // 10
    unsigned int iFormID;       // 14
    unsigned short sFormFlags;  // 18
    unsigned char cFormType;    // 1a
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 0x20)
class TESObjectREFR_1403bd270 : public TESForm_1403bd270, public BSHandleRefObject_1403bd270
{
public:
    void* pEventSinks[(0xb8 - 0x30) / 8];   // 30 event sink and interface bases
    class TESObjectCELL_1403bd270* pParentCell;       // b8
    OBJ_REFR_1403bd270 data;                          // c0
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer_1403bd270
{
public:
    NiPointer_1403bd270(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            static_cast<BSHandleRefObject_1403bd270*>(m_pObject)->IncRefCount();
    }
    NiPointer_1403bd270(const NiPointer_1403bd270& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            static_cast<BSHandleRefObject_1403bd270*>(m_pObject)->IncRefCount();
    }
    ~NiPointer_1403bd270()
    {
        if (m_pObject)
            static_cast<BSHandleRefObject_1403bd270*>(m_pObject)->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
struct BSTArray_1403bd270 : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

// the loot bag container base object
extern TESBoundObject_1403bd270* DAT_1458d3068;

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL_1403bd270
{
public:
    TESObjectREFR_1403bd270* FUN_1403bd270() throw();

private:
    void CellRefLockLeave() { kSpinLock.Unlock(); }

    char formBase[0x70];                                 // 00 TESForm, TESFullName, cell data
    BSTArray_1403bd270<NiPointer_1403bd270<TESObjectREFR_1403bd270> > ReferencesA;     // 70
    char waterData[0xc0 - 0x88];                         // 88
    BSSpinLock kSpinLock;                                // c0
};

// src: PC_PDB_2019 (the out-of-line entry to the cell's reference lock)
void FUN_1403c4720(TESObjectCELL_1403bd270* cell);

TESObjectREFR_1403bd270* TESObjectCELL_1403bd270::FUN_1403bd270() throw()
{
    TESObjectREFR_1403bd270* pLootBag = 0;
    FUN_1403c4720(this);
    for (int i = ReferencesA.size - 1; i >= 0; --i)
    {
        TESObjectREFR_1403bd270* pRef = ReferencesA[i].m_pObject;
        if (!pRef) continue;
        pRef->IncRefCount();
        if (pRef->data.pObjectReference == DAT_1458d3068) { pLootBag = pRef; pRef->DecRefCount(); break; }
        pRef->DecRefCount();
    }

    CellRefLockLeave();
    return pLootBag;
}
}   // namespace f4m_1403bd270

// @f4 0x1403bd4b0
namespace f4m_1403bd4b0 {
// TESObjectCELL::FillLootBag  // src: PC_PDB_2019 0x1403bd4b0

extern "C" unsigned __int64 DAT_1458d3068;

extern "C" {
    extern short FUN_14008b350(void* extraList);
    extern bool FUN_14014f1f0(uint8_t formType);
    extern void FUN_1403c4720(void* cell);
    extern void FUN_1403f9380(void* bagRef, void* itemRef, int count);
    extern void FUN_14040ecd0(void* itemRef);
}

struct BSHandleRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESBoundObject {
    char pad[0x1a];
    uint8_t cFormType;
    char pad2[0x139];
    uint32_t flags;
};

struct TESObjectREFR {
    char pad0[0x10];
    uint32_t iFormFlags;
    char pad14[0xc];
    BSHandleRefObject handleRefObject;
    char pad30[0xb0];
    TESBoundObject* pObjectReference;
    char padE8[0x18];
    void* spExtraList;
};

struct TESObjectCELL {
    char pad0[0x70];
    TESObjectREFR** references;
    char pad78[8];
    uint32_t referenceCount;
    char pad84[0x3c];
    BSSpinLock kSpinLock;

    void FillLootBag(TESObjectREFR* apBagRef);
};

void TESObjectCELL::FillLootBag(TESObjectREFR* apBagRef)
{
    if (apBagRef == nullptr)
        return;
    if (apBagRef->pObjectReference != (TESBoundObject*)DAT_1458d3068)
        return;

    FUN_1403c4720(this);

    for (int index = (int)referenceCount - 1; index >= 0; --index) {
        TESObjectREFR* itemRef = references[index];
        if (itemRef != nullptr) {
            _InterlockedIncrement(&itemRef->handleRefObject.m_uiRefCount);

            uint32_t formFlags = itemRef->iFormFlags;
            uint8_t flagA = (uint8_t)(formFlags >> 5);
            uint8_t flagB = (uint8_t)(formFlags >> 0xb);
            if ((flagA & 1) == 0 && (flagB & 1) == 0) {
                TESBoundObject* object = itemRef->pObjectReference;
                int formType = object->cFormType;
                bool canHold;
                if (formType != 0x22) {
                    canHold = FUN_14014f1f0(formType);
                    if (!canHold)
                        goto release_ref;
                } else {
                    canHold = ((object->flags >> 1) & 1) != 0;
                    if (!canHold)
                        goto release_ref;
                }
                short count = FUN_14008b350(itemRef->spExtraList);
                FUN_1403f9380(apBagRef, itemRef, count);
                FUN_14040ecd0(itemRef);
            }

        release_ref:
            BSHandleRefObject* handle = &itemRef->handleRefObject;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }

    kSpinLock.Unlock();
}
}   // namespace f4m_1403bd4b0

// @f4 0x1403bd5e0
namespace f4m_1403bd5e0 {
// Always false (a trivial override).
bool FUN_1403bd5e0()
{
    return false;
}
}   // namespace f4m_1403bd5e0

// @f4 0x1403bd5f0
namespace f4m_1403bd5f0 {
struct Object;
struct Type1_50;
struct Arg1;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x28];
	unsigned char u40;
	char pad41[0xf];
	Type1_50* p50;
	char pad58[0x70];
	unsigned __int64 uc8;
};

struct Type1_50
{
	unsigned int u0;
	unsigned int u4;
};

struct Arg1
{
	char pad00[0x2a8];
	unsigned int u2a8;
};

unsigned char FUN_140131f50(Arg1*);
unsigned int FUN_1403bba00(Object*, Arg1*);
unsigned __int64 FUN_140131330(Arg1*, unsigned int);
void FUN_140491ef0(unsigned __int64, Arg1*, unsigned int, unsigned int);
unsigned int FUN_1401312a0(Arg1*);

unsigned char FUN_1403bd5f0(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned char r0 = FUN_140131f50(apArg1);
	if ((unsigned char)r0)
	{
	if ((apThis->u40 & 1))
	{
	unsigned int r1 = FUN_1403bba00(apThis, apArg1);
	unsigned __int64 v0;
	v0 = r1;
	if ((unsigned int)r1)
	{
	unsigned __int64 r2 = FUN_140131330(apArg1, (unsigned int)r1);
	v0 = r2;
	}
	}
	else
	{
	unsigned __int64 v1 = apThis->uc8;
	if (v1)
	{
	Type1_50* v2 = apThis->p50;
	unsigned int v4;
	unsigned int v3;
	if (v2)
	{
	v3 = v2->u0;
	v4 = v2->u4;
	}
	else
	{
	v3 = 0;
	v4 = 0;
	}
	FUN_140491ef0(v1, apArg1, v3, v4);
	}
	}
	unsigned int r4 = FUN_1401312a0(apArg1);
	if ((unsigned int)r4 == 0x3f)
	{
	unsigned int v5 = apThis->u14;
	if (apArg1->u2a8 == v5)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403bd5f0
