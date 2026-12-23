// src/f4staging/f4blk_140110000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1401128f0
namespace f4m_1401128f0 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T> class NiTMallocInterface;

template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int AddFirstEmpty(const T& arElement);
    void SetSize(unsigned int uiSize);

    __forceinline void SetAt(unsigned int uiIndex, T aElement)
    {
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        if (uiIndex >= m_usSize)
        {
            m_usSize = uiIndex + 1;
            ++m_usESize;
        }
        else if (!m_pBase[uiIndex])
        {
            ++m_usESize;
        }
        m_pBase[uiIndex] = aElement;
    }

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    uint64_t uiUnknown08;   // meaning unknown (not used here)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();
    uint64_t uiUnknown08;   // meaning unknown (not used here)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    unsigned int iIndex;
};

class TESForm;
class TESObjectList;
class TESRegionList;
class TESObjectCELL;
struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddAddonNode(BGSAddonNode* apAddonNode);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
};

// src: PC_PDB_2019 0x1401128f0
void TESDataHandler::AddAddonNode(BGSAddonNode* apAddonNode)
{
    if (!apAddonNode)
        return;

    MemoryContextScope kContext(0x62);
    unsigned int& riIndex = apAddonNode->iIndex;
    unsigned int uiIndex = riIndex;
    if ((uiIndex < arrayAddonNodes.m_usSize && arrayAddonNodes.m_pBase[uiIndex] && arrayAddonNodes.m_pBase[uiIndex] != apAddonNode) || uiIndex == 0xFFFFFFFF)
        riIndex = arrayAddonNodes.AddFirstEmpty(apAddonNode);
    else
        arrayAddonNodes.SetAt(uiIndex, apAddonNode);
}
}   // namespace f4m_1401128f0

// @f4 0x140112bb0
namespace f4m_140112bb0 {
// src: PC_PDB_2019 0x140112bb0
// Shared/FileIO/TESDataHandler.cpp

class TESForm;
class TESObjectList;
class TESRegionList;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* FUN_141b0efd0(void* apThis, unsigned __int64 auiSize, unsigned int auiAlignment, bool abClear);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

// The memory context a new cell is created in.
const uint32_t kContextCellCreate = 0x67;

// Creating a new cell clears the flag bit that says the cell came from a file.
const unsigned short kCellFlagsMask = 0xFFFD;

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class ALLOC>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiSize);

    void SetAt(unsigned int auiIndex, T const& arValue)
    {
        if (auiIndex >= m_usMaxSize)
            SetSize(auiIndex + m_usIncrease);

        if (auiIndex >= m_usSize)
        {
            m_usSize = static_cast<unsigned short>(auiIndex + 1);
            ++m_usUsed;
        }
        else if (!m_pBase[auiIndex])
        {
            ++m_usUsed;
        }

        m_pBase[auiIndex] = arValue;
    }

    T* m_pBase;                   // +0x08
    unsigned short m_usMaxSize;   // +0x10
    unsigned short m_usSize;      // +0x12
    unsigned short m_usUsed;      // +0x14
    unsigned short m_usIncrease;  // +0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

struct CellReferenceArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct WaterUpdateSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESObjectCELL
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void SetAltered(bool abAltered);          // +0x148
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void SetEditorID(const char* apName);     // +0x1D8

    TESObjectCELL();

    void SetInterior(bool abInterior);
    void CreateCellData();

    uint64_t unk08;                    // +0x08
    uint64_t unk10;                    // +0x10
    uint64_t unk18;                    // +0x18
    uint64_t unk20;                    // +0x20
    uint64_t unk28;                    // +0x28
    BSSpinLock GrassCreateLock;        // +0x30
    BSSpinLock GrassTaskLock;          // +0x38
    unsigned short sCellFlags;         // +0x40
    unsigned short sCellGameFlags;     // +0x42
    unsigned char cCellState;          // +0x44
    bool bAutoWaterLoaded;             // +0x45
    bool bCellDetached;                // +0x46
    unsigned char unk47;               // +0x47
    uint64_t unk48;                    // +0x48
    uint64_t unk50;                    // +0x50
    uint64_t unk58;                    // +0x58
    float fWaterHeight;                // +0x60
    unsigned int unk64;                // +0x64
    uint64_t unk68;                    // +0x68
    CellReferenceArray ReferencesA;    // +0x70
    uint64_t unk88;                    // +0x88
    WaterUpdateSet WaterSet;           // +0x90
    BSSpinLock kSpinLock;              // +0xC0
    uint64_t unkC8;                    // +0xC8
    uint64_t unkD0;                    // +0xD0
    uint64_t unkD8;                    // +0xD8
    uint64_t unkE0;                    // +0xE0
    unsigned int RootVisibilityCellID; // +0xE8
    unsigned short usVisCalcDate;      // +0xEC
    unsigned short usPreCombineDate;   // +0xEE
};

class TESDataHandler
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    TESObjectList* pObjectList;           // +0x60
    CellReferenceArray pFormArrayA[159];  // +0x68
    TESRegionList* pRegionList;           // +0xF50
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;  // +0xF58

    TESObjectCELL* NewCell(const char* apName);
};

TESObjectCELL* TESDataHandler::NewCell(const char* apName)
{
    BSMemoryContext context(kContextCellCreate);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* pMemory = FUN_141b0efd0(DAT_1438cc980, sizeof(TESObjectCELL), 0, false);
    TESObjectCELL* pCell = pMemory ? new (pMemory) TESObjectCELL() : 0;

    pCell->SetEditorID(apName);
    pCell->SetInterior(true);
    pCell->sCellFlags &= kCellFlagsMask;
    pCell->CreateCellData();

    unsigned int uiIndex = arrayInteriorCells.m_usSize;
    arrayInteriorCells.SetAt(uiIndex, pCell);

    pCell->SetAltered(true);
    return pCell;
}
}   // namespace f4m_140112bb0

// @f4 0x140112fb0
namespace f4m_140112fb0 {
// src: PC_PDB_2019 0x140112fb0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, member and method names, layouts)

class TESWorldSpace;
class TESObjectCELL;

extern uint32_t DAT_1436d6810; // GRUP
extern uint32_t DAT_1436d6ed0; // WRLD
extern uint32_t DAT_1436d6dc8; // CELL

TESForm* FUN_140152c90(unsigned int auiFormID); // TESForm::GetFormByNumericID
ENUM_FORM_ID FUN_1401537f0(unsigned int auiFormString); // TESForm::GetFormTypeFromFormString

struct AutoMemContext
{
    AutoMemContext(uint32_t uiContext) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = uiContext;
    }
    ~AutoMemContext()
    {
        DAT_146a8c9c0 = uiPreviousContext;
    }
    uint32_t uiPreviousContext;
};

struct FORM
{
    uint32_t uiFormType;
    uint32_t uiLength;
    uint32_t uiLabel;
    uint32_t uiFormID;
    uint32_t uiVersionControl;
    uint16_t usFormVersion;
    uint16_t usVCVersion;
};

struct FORM_GROUP
{
    uint32_t uiFormType;
    uint32_t uiGroupLength;
    uint32_t uiLabel;
    uint32_t uiGroupType;
    uint32_t uiStamp;
    uint32_t uiUnknown;
};

struct EXTERIOR_DATA_PERSIST
{
    int iCellX;
    int iCellY;
    uint32_t uiFlags;
};

class NiFile
{
public:
    enum OpenMode
    {
        kRead = 0
    };
};

class TESFile
{
public:
    bool OpenTES(NiFile::OpenMode aeMode, bool abLock);
    bool CloseTES(bool abForce);
    TESFile* GetIndexFile(unsigned int auiIndex);
    bool NextGroup();
    bool NextForm(bool abSkipIgnored);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(char* apData);
    bool GetChunkData(void* apData, unsigned int auiSize);
    void AdjustFormIDFileIndex(unsigned int& auiFormID) const;
    bool GetOptimizedFile() const;

    uint8_t unknown000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }
        T* pEntry;
    };
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(data) + size); }
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
};

struct TESFileCollection
{
    BSTArray<TESFile*> Files;
    BSTArray<TESFile*> SmallFiles;

    TESFile* GetFile(uint32_t auiIndex)
    {
        TESFile* pFile = 0;
        if (auiIndex < Files.size)
            pFile = Files[auiIndex];
        return pFile;
    }
};

class TESWorldSpace : public TESForm
{
public:
    bool GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY);

    uint8_t unknown020[0x2d0 - sizeof(TESForm)];
};

bool GetExecutableDirectory(char* apPath, unsigned __int64 auiSize);

namespace NiPath
{
    void RemoveDotDots(char* apPath);
}

struct FixedStringBuffer260
{
    FixedStringBuffer260() : pString(0), uiLength(0) {}

    char acBuffer[0x108];
    char* pString;
    unsigned int uiLength;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

TESForm* FUN_140152eb0(const char* apEditorID);

class BSFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned __int64 auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abWrite, bool abAppend);
    virtual unsigned __int64 GetLine(char* apBuffer, unsigned __int64 auiMaxBytes, wchar_t acMark);
    void Close();

    uint8_t data008[0x1a8];
};

namespace
{
    // Looks the cell up in the COCInfo.dat table next to the executable.
    // @f4-second-body 0x14011e020
    bool RunCOCInfoLookUp(const char* apCellID, int& aiOutX, int& aiOutY, TESWorldSpace*& apWorld)
    {
        bool bOpened = false;
        char acPath[260] = "";
        GetExecutableDirectory(acPath, 260);
        NiPath::RemoveDotDots(acPath);
        FixedStringBuffer260 kFileName;
        FormatFixedString260(&kFileName, "%sCOCInfo.dat", acPath);
        BSFile kFile(kFileName.pString ? kFileName.pString : "", NiFile::kRead, 0x2800, false);
        if (kFile.Open(false, false))
        {
            bOpened = true;
            while (!apWorld)
            {
                char acLine[0x400];
                if (!kFile.GetLine(acLine, 0x400, L'\n'))
                    break;
                char* pWorldID = strchr(acLine, '\t');
                if (pWorldID)
                {
                    *pWorldID = '\0';
                    char* pX = strchr(pWorldID + 1, '\t');
                    if (pX)
                    {
                        *pX = '\0';
                        char* pY = strchr(pX + 1, '\t');
                        if (pY)
                        {
                            *pY = '\0';
                            if (_stricmp(acLine, apCellID) == 0)
                            {
                                TESForm* pForm = FUN_140152eb0(pWorldID + 1);
                                if (pForm && pForm->cFormType == 0x4a)
                                {
                                    apWorld = static_cast<TESWorldSpace*>(pForm);
                                    aiOutX = atoi(pX + 1);
                                    aiOutY = atoi(pY + 1);
                                }
                            }
                        }
                    }
                }
            }
            kFile.Close();
        }
        return bOpened;
    }
}

class TESDataHandler
{
public:
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY);

    uint8_t unknown000[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
    uint8_t unknownF50[0xfc0 - 0xf50];
    TESFileCollection CompiledFileCollection;
    uint8_t unknownFF0[0x1020 - 0xff0];
};

// src: PC_PDB_2019 0x140112fb0
TESWorldSpace* TESDataHandler::GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY)
{
    AutoMemContext kMemCtx(0x61);

    TESWorldSpace* pcellworld = 0;
    bool bContinueSearch = true; // Q14: whether the file search runs, kept for the bytes (the PDB lists no such local)
    unsigned int uiStartFile = 0; // first compiled file to search; read at several uses

    if (CompiledFileCollection.Files.size != 0 && CompiledFileCollection.GetFile(0)->GetOptimizedFile())
    {
        bContinueSearch = !RunCOCInfoLookUp(apCellID, aiOutX, aiOutY, pcellworld);
        if (!pcellworld && CompiledFileCollection.Files.size > 1)
        {
            uiStartFile = 1;
            bContinueSearch = true;
        }
    }

    if (bContinueSearch)
    {
        aiOutX = 0;
        aiOutY = 0;
        if (apCellID && apCellID[0] != '\0')
        {
            bool bHasOptimized = false; // Q14: whether any compiled file is optimized, kept for the bytes (the PDB lists no such local)
            for (unsigned int uiIndex = uiStartFile; uiIndex < CompiledFileCollection.Files.size; ++uiIndex)
            {
                TESFile* pFile = CompiledFileCollection.GetFile(uiIndex);
                if (pFile && pFile->GetOptimizedFile())
                {
                    bHasOptimized = true;
                    break;
                }
            }

            if (bHasOptimized)
            {
                for (BSTArray<TESForm*>::iterator it = pFormArrayA[74].begin(), itEnd = pFormArrayA[74].end(); it != itEnd; ++it)
                {
                    TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(*it);
                    if (pWorld->GetExtCellDataFromFileByEditorID(apCellID, aiOutX, aiOutY))
                    {
                        pcellworld = pWorld;
                        if (pcellworld)
                            break;
                    }
                }
            }
            else
            {
                for (unsigned int uiFileIndex = uiStartFile; uiFileIndex < CompiledFileCollection.Files.size; ++uiFileIndex)
                {
                    TESFile* pFile = CompiledFileCollection.GetFile(uiFileIndex);
                    if (pFile && pFile->OpenTES(NiFile::kRead, false))
                    {
                        bool bFound = false; // whether the target group or cell was found in this file; read at several uses
                        FORM* pForm = &pFile->m_currentform;
                        while (pForm && !bFound)
                        {
                            bool bNext;
                            if (pForm->uiFormType == DAT_1436d6810)
                            {
                                FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                                if (pGroup->uiGroupType == 0 && pGroup->uiLabel == DAT_1436d6ed0)
                                {
                                    bFound = true;
                                    bNext = pFile->NextForm(true);
                                }
                                else
                                {
                                    bNext = pFile->NextGroup();
                                }
                            }
                            else
                            {
                                bNext = pFile->NextForm(true);
                            }
                            if (!bNext)
                                break;
                            pForm = &pFile->m_currentform;
                        }

                        if (bFound)
                        {
                            bFound = false;
                            pForm = &pFile->m_currentform;
                            while (pForm && !bFound)
                            {
                                bool bNext = false;
                                if (pForm->uiFormType == DAT_1436d6ed0)
                                {
                                    unsigned int iformID = pForm->uiFormID;
                                    unsigned int uiFileIndexByte = iformID >> 24;
                                    TESFile* pIndexFile = pFile->GetIndexFile(uiFileIndexByte + 1);
                                    if (!pIndexFile)
                                        pIndexFile = pFile;
                                    pIndexFile->AdjustFormIDFileIndex(iformID);
                                    pcellworld = dynamic_cast<TESWorldSpace*>(FUN_140152c90(iformID));
                                    bNext = pFile->NextForm(true);
                                }
                                else if (pForm->uiFormType == DAT_1436d6dc8)
                                {
                                    CHUNK_ID eChunk = pFile->GetTESChunk();
                                    if (eChunk == static_cast<CHUNK_ID>(0x44494445)) // EDID
                                    {
                                        int iSize = static_cast<int>(pFile->m_actualChunkSize) + 1;
                                        MemoryManager::AutoScrapBuffer fileIDB(iSize, 8);
                                        char* pcBuffer = static_cast<char*>(fileIDB.pPtr);
                                        memset(pcBuffer, 0, iSize);
                                        pFile->GetChunkData(pcBuffer);
                                        if (_stricmp(pcBuffer, apCellID) == 0)
                                        {
                                            bFound = true;
                                            while (eChunk != static_cast<CHUNK_ID>(0))
                                            {
                                                if (eChunk == static_cast<CHUNK_ID>(0x434c4358)) // XCLC
                                                {
                                                    EXTERIOR_DATA_PERSIST data;
                                                    memset(&data, 0, sizeof(data));
                                                    pFile->GetChunkData(&data, sizeof(data));
                                                    aiOutX = data.iCellX;
                                                    aiOutY = data.iCellY;
                                                    break;
                                                }
                                                if (!pFile->NextChunk())
                                                    break;
                                                eChunk = pFile->GetTESChunk();
                                            }
                                        }
                                    }
                                    bNext = pFile->NextForm(true);
                                }
                                else if (pForm->uiFormType == DAT_1436d6810)
                                {
                                    FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                                    switch (pGroup->uiGroupType)
                                    {
                                    case 0:
                                        if (pGroup->uiLabel == DAT_1436d6ed0)
                                        {
                                            bNext = pFile->NextForm(true);
                                        }
                                        else
                                        {
                                            FUN_1401537f0(pGroup->uiLabel);
                                            bNext = false;
                                        }
                                        break;
                                    case 1:
                                    case 4:
                                    case 5:
                                        bNext = pFile->NextForm(true);
                                        break;
                                    case 6:
                                        bNext = pFile->NextGroup();
                                        break;
                                    default:
                                        bNext = false;
                                        break;
                                    }
                                }
                                else
                                {
                                    bNext = false;
                                }

                                if (!bNext)
                                    break;
                                pForm = &pFile->m_currentform;
                            }
                        }

                        pFile->CloseTES(false);
                        if (bFound)
                            break;
                        pcellworld = 0;
                    }
                }
            }
        }
    }

    return pcellworld;
}
}   // namespace f4m_140112fb0
