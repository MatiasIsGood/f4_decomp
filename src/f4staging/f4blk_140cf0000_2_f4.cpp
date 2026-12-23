// src/f4staging/f4blk_140cf0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140cf2e10
namespace f4m_140cf2e10 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

struct SavefileMetadata {
    char FileNameA[260];
};

class BGSSaveLoadFileEntry {
public:
    char *pFileName, *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
    int iVersion;
    unsigned uiSaveGameNumber, iPlayerLevel;
    float fLevelProgress, fLevelThreshold;
    unsigned iScreenshotWidth, iScreenshotHeight, iScreenshotOffset;
    uint64_t FileTime, SaveTime;
    int iDeviceID;
    bool bLoaded, bCorrupt, NeedsSync;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    BGSSaveLoadFileEntry(const char*, int);
    void CalculateFileTime();
};

extern int SaveFileSort(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

class SaveGameArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSSaveLoadFileEntry** Entries() const {
        return static_cast<BGSSaveLoadFileEntry**>(data);
    }
    __forceinline void InsertSorted(BGSSaveLoadFileEntry* entry) {
        int first = 0, last = size;
        unsigned index = static_cast<unsigned>(-1);
        if (last == 0) {
            index = 0;
        } else {
            --last;
            while (first <= last && index == -1) {
                int mid = first + ((last - first) >> 1);
                int order = SaveFileSort(entry, Entries()[static_cast<unsigned>(mid)]);
                if (order > 0)
                    first = mid + 1;
                else if (order < 0)
                    last = mid - 1;
                else
                    index = mid;
            }
            if (index == -1)
                index = first;
        }
        if (index != -1) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            if (InsertUninitialized(functor, data, capacity, index, sizeof(entry))) {
                new (Entries() + static_cast<unsigned>(index)) BGSSaveLoadFileEntry*(entry);
            }
        }
    }
};

class BGSSaveLoadManager {
    void* eventSink;
    SaveGameArray SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned iSaveGameCount;
protected:
    BGSSaveLoadFileEntry* AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID);
};

// src: PC_PDB_2019 0x140cf2e10
BGSSaveLoadFileEntry* BGSSaveLoadManager::AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID) {
    BGSSaveLoadFileEntry* entry = 0;
    MemoryContextScope scope(0x58);
    char pfileName[260];
    strcpy_s(pfileName, sizeof(pfileName), arSaveMetaData.FileNameA);
    const size_t length = strlen(pfileName);
    if (length > 4) {
        const char* extension = pfileName + length - 4;
        if (_stricmp(extension, ".fos") == 0) {
            pfileName[length - 4] = '\0';
            entry = new BGSSaveLoadFileEntry(pfileName, aiDeviceID);
            entry->CalculateFileTime();
            SaveGameListA.InsertSorted(entry);
            ++iSaveGameCount;
        }
    }
    return entry;
}
}   // namespace f4m_140cf2e10
