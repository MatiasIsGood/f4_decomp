// src/f4staging/f4blk_140110000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>

// @f4 0x140116c20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140116c20 {
#define BSTARRAY_SPECIAL_MEMBERS

enum TES_RETURN_CODE : int;
enum MEM_CONTEXT : int { MC_GAME_MASTERFILE = 0x61 };

class TESObjectCELL;
class TESWorldSpace;
class TESFile;
class NiFile
{
public:
    enum OpenMode : int { OpenMode0 = 0 };
};

bool FUN_1401320c0(TESFile* file); // TESFile::GetActive

struct FILE_HEADER
{
    float fVersion;
    unsigned int iFormCount;
    unsigned int iNextFormID;
};

class TESFile
{
public:
    TES_RETURN_CODE LoadTESInfo(TESFile* pFile);
    bool GenIndexTable(BSSimpleList<TESFile*>* pList, bool bGen);
    bool GetChecked() const;
    bool SetDependenciesChecked();
    bool GetMaster() const;
    bool MastersChanged();
    bool GetSmallFile() const;
    void SetCompileIndex(unsigned char index);
    unsigned char GetCompileIndex();
    bool OpenTES(NiFile::OpenMode mode, bool bOpen);

    uint8_t unknown000[0x70];
    char m_Filename[260];
    uint8_t unknown174[0x328 - 0x174];
    FILE_HEADER fileHeaderInfo;
    uint8_t unknown334[0x370 - 0x334];
    unsigned char cCompileIndex;
    uint8_t unknown371[1];
    unsigned short sSmallFileCompileIndex;
};

class TESFileArray
{
public:
    ~TESFileArray();
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    uint32_t Add(TESFile* const& file)
    {
        const uint32_t capacity = allocator.capacity;
        const uint32_t index = elements.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), capacity, sizeof(TESFile*));
        if (index != UINT32_MAX) {
            TESFile** slot = static_cast<TESFile**>(allocator.data) + index;
            if (slot)
                *slot = file;
        }
        return index;
    }

    struct Iterator
    {
        TESFile** p;
        Iterator(TESFile** ap) : p(ap) {}
        TESFile* operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
        bool operator!=(const Iterator& other) const { return p != other.p; }
    };
    Iterator begin() const { return Iterator(elements.size == 0 ? (TESFile**)0 : (TESFile**)allocator.data); }
    Iterator end() const { return Iterator(elements.size == 0 ? (TESFile**)0 : (TESFile**)allocator.data + elements.size); }
};

class TESFileCollection
{
public:
    ~TESFileCollection();
    bool IsInCollection(TESFile* pFile) const;
    unsigned int AddNormalFile(TESFile* pFile);
    unsigned int AddSmallFile(TESFile* pFile);

    TESFileArray FileA;
    TESFileArray SmallFileA;
};

class TES
{
public:
    void ClearAllCells(bool bClearInterior, bool bClearExterior);
    void InitVars();

    uint8_t unknown000[0x58];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8 - 0x60];
    TESWorldSpace* pWorldSpace;
};

extern TES* tes;
extern __declspec(thread) bool DAT_146a8c6f9; // thread-local flag set at entry and cleared on both exits
extern bool DAT_1458d36c0;
static unsigned int DAT_1458d3058; // iTotalForms: file-static of this unit in the PDB
extern unsigned int DAT_1458d305c;

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave()
    {
        DAT_146a8c9c0 = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

class TESDataHandler
{
public:
    bool CompileFiles(bool abDownloadedContentOnly);
    ~TESDataHandler();
    void GenerateDefaultObjects();
    void InitAllForms();
    void SetMasterFileLargeBuffer(int iSize);
    static void RegisterAdditionalArchivesForFile(const char* pFilename, unsigned int uiIndex);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    class TESObjectList* pObjectList;
    TESFileArray pFormArrayA[159];
    class TESRegionList* pRegionList;
    struct NiArrayStorage {
        void* vtable;
        void* data;
        uint16_t capacity, freeIndex, size, growBy;
    };
    NiArrayStorage arrayInteriorCells;
    NiArrayStorage arrayAddonNodes;
    struct FormList {
        void* head;
        void* tail;
        unsigned int count;
    } listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    TESFileArray ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    class TESRegionDataManager* pRegionDataManager;
};

struct LoadOrderCallback
{
    TESDataHandler* pDataHandler;
    bool* pInitialLoad;

    LoadOrderCallback(TESDataHandler* dataHandler, bool* initialLoad) : pDataHandler(dataHandler), pInitialLoad(initialLoad) {}
};

extern TESDataHandler* DAT_1458cf080;
// PDB name: TESDataHandler::ForEachCompiledFileInLoadOrder<lambda> (param arFunc), a member template taking a
// lambda that captures this and initialload. The lambda's generated name cannot be reproduced, so the callee is
// declared by address and the closure is spelled as a struct with the same two captures.
void FUN_140120c80(TESDataHandler* pDataHandler, const LoadOrderCallback& callback);

// src: PC_PDB_2019 0x140116c20
bool TESDataHandler::CompileFiles(bool abDownloadedContentOnly)
{
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, __FILE__, __LINE__);
    DAT_146a8c6f9 = true;

    tes->ClearAllCells(false, false);
    if (!abDownloadedContentOnly)
        tes->pWorldSpace = 0;
    tes->pInteriorCell = 0;
    tes->InitVars();

    DAT_1458d36c0 = false;
    BSSimpleList<TESFile*>* node = &listFiles;

    TESFile* file = 0;
    if (bSaveLoadGame)
    {
        pActiveFile->LoadTESInfo(0);
        pActiveFile->GenIndexTable(&listFiles, true);
    }

    while (node && node->m_item)
    {
        file = node->m_item;
        if (file->GetChecked())
        {
            if (!file->SetDependenciesChecked())
            {
                GenerateDefaultObjects();
                DAT_146a8c6f9 = false;
                return false;
            }
        }
        node = node->m_pkNext;
    }

    node = &listFiles;
    while (node && node->m_item)
    {
        file = node->m_item;
        if (file->GetChecked())
        {
            if (!file->GetMaster() && !bMasterSave)
                file->MastersChanged();
            if (FUN_1401320c0(file))
            {
                pActiveFile = file;
                node = node->m_pkNext;
                continue;
            }
            if (!CompiledFileCollection.IsInCollection(file))
            {
                if (file->GetSmallFile())
                {
                    uint32_t index = CompiledFileCollection.SmallFileA.Add(file);
                    file->SetCompileIndex(0xFE);
                    file->sSmallFileCompileIndex = (unsigned short)index;
                }
                else
                {
                    uint32_t index = CompiledFileCollection.FileA.Add(file);
                    file->SetCompileIndex((unsigned char)index);
                    file->sSmallFileCompileIndex = 0;
                }
            }
            RegisterAdditionalArchivesForFile(file->m_Filename, file->GetCompileIndex());
        }
        node = node->m_pkNext;
    }

    iNextID = 0xFF000800;
    TESFile* activeFile = pActiveFile;
    if (activeFile)
    {
        if (!CompiledFileCollection.IsInCollection(activeFile))
        {
            if (activeFile->GetSmallFile())
            {
                uint32_t index = CompiledFileCollection.AddSmallFile(activeFile);
                activeFile->SetCompileIndex(0xFE);
                activeFile->sSmallFileCompileIndex = (unsigned short)index;
            }
            else
            {
                uint32_t index = CompiledFileCollection.AddNormalFile(activeFile);
                activeFile->SetCompileIndex((unsigned char)index);
                activeFile->sSmallFileCompileIndex = 0;
            }
        }
        // The binary reads the last list entry here, not the active file.
        RegisterAdditionalArchivesForFile(file->m_Filename, file->GetCompileIndex());
    }
    DAT_1458d3058 = 0;
    for (TESFile* openFile : CompiledFileCollection.FileA)
    {
        if (openFile->OpenTES((NiFile::OpenMode)0, false))
            DAT_1458d3058 += openFile->fileHeaderInfo.iFormCount;
    }
    for (TESFile* openFile : CompiledFileCollection.SmallFileA)
    {
        if (openFile->OpenTES((NiFile::OpenMode)0, false))
            DAT_1458d3058 += openFile->fileHeaderInfo.iFormCount;
    }

    bLoadingFiles = true;
    if (!abDownloadedContentOnly)
        GenerateDefaultObjects();
    DAT_1458d305c = 0;
    SetMasterFileLargeBuffer(-3);

    bool initialload = true;
    FUN_140120c80(this, LoadOrderCallback(this, &initialload));

    DAT_1458cf080->SetMasterFileLargeBuffer(-1);
    bLoadingFiles = false;
    InitAllForms();
    DAT_146a8c6f9 = false;
    return true;
}
}   // namespace f4m_140116c20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
