// src/f4staging/f4blk_1402a0000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "CHUNK_ID.h"
#include <new>

// @f4 0x1402a6c90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402a6c90 {
#define BSTARRAY_SPECIAL_MEMBERS

enum TES_RETURN_CODE {
    kTESReturn_None = 0
};

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

struct TESFileHeader {
    float version;
    uint32_t formCount;
    uint32_t nextObjectID;
};

class TESObjectCELL;
class TESBitArrayFile;
struct FORM_GROUP;

class TESFile {
public:
    bool NextChunk();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiMaxBytes);
    uint32_t GetChunkDataSize() const { return m_actualChunkSize; }

    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t ThreadSafeFileMap[6];
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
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
    TESFileHeader fileHeaderInfo;
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<uint64_t*> listMastersData;
    uint32_t iMasterCount;
    TESFile** m_pMasterPtrs;
    uint64_t DeletedFormTime;
    uint8_t cCompileIndex;
    uint16_t sSmallFileCompileIndex;
    void* cCreatedBy[2];
    void* cSummary[2];
    char* pDecompressedFormBuffer;
    uint32_t iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    uint32_t iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

class BGSLocalizedString {
public:
    void SetString(const char* apStr);
    void LoadChunk(TESFile& arFile);

    const char* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = reinterpret_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                new (pSlot) T(arItem);
            }
        }
        return uiIndex;
    }
};

namespace BGSCharacterTint {

enum EntrySlot {
    kSlot_None = 0
};

namespace Template {

class Entry {
public:
    static Entry* Create(EntrySlot aeSlot, uint16_t ausID, TESForm* apOwner);
    void Load(TESFile* apFile);

    void* vftable;
    BGSLocalizedString Name;
};

class Group {
public:
    void Load(TESFile* apFile, TESForm* apOwner);

    BGSLocalizedString Name;
    uint32_t ID;
    uint32_t ChargenIndex;
    BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
};

}
}

// src: PC_PDB_2019 0x1402a6c90
void BGSCharacterTint::Template::Group::Load(TESFile* apFile, TESForm* apOwner) {
    Name.LoadChunk(*apFile);
    apFile->NextChunk();

    bool bDone = false;
    while (!bDone) {
        uint32_t uislotAndID = 0;
        switch (static_cast<uint32_t>(apFile->GetTESChunk())) {
        case 0x45475454:
            if (apFile->GetChunkDataSize() > 0) {
                apFile->GetChunkData(&ChargenIndex, sizeof(ChargenIndex));
            }
            bDone = true;
            break;

        case 0x49544554:
            apFile->GetChunkData(&uislotAndID, sizeof(uislotAndID));
            {
                EntrySlot eSlot = static_cast<EntrySlot>(static_cast<uint16_t>(uislotAndID));
                Entry* pEntry = Entry::Create(eSlot, static_cast<uint16_t>(uislotAndID >> 16), apOwner);
                if (pEntry) {
                    EntriesA.Add(pEntry);
                    pEntry->Name.SetString("");
                }
                if (!apFile->NextChunk()) {
                    return;
                }
                pEntry->Load(apFile);
            }
            break;
        }
    }
}
}   // namespace f4m_1402a6c90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
