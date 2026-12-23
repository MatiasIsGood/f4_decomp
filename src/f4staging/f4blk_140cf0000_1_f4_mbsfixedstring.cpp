// src/f4staging/f4blk_140cf0000_1_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include <functional>

// @f4 0x140cf14c0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140cf14c0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BSSaveDataSystemUtility {
public:
    char systemState[0x250];
    unsigned activeOperation;
    static BSSaveDataSystemUtility& QInstance();
};

class BGSSaveLoadFileEntry {
public:
    bool LoadGame();
};

namespace SPECIALMenuEvent { struct NameChangedEvent; }
enum SaveLoadMessageType { AUTO_SAVE, QUICK_SAVE };

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    char saveListState[0x38];
    unsigned uiQueuedTasks, SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    char saveNameState[0xe0 - 0x50];
    BSFixedString SavefileNameToDelete;
    char AutosaveFileNames[0x30];
    BSFixedString QuicksaveFileName, ExitsaveFileName;
    enum SAVEFILE_CATEGORY { EXIT_SAVE = 3 };
    void Autosave();
    void Quicksave();
    void GenerateSaveFileName(char* apSaveFileName, bool abDisplayOnly, SAVEFILE_CATEGORY aSaveCategory);
    bool SaveGame(const char* apFileName, int aiDeviceID, unsigned auiOutputStats, bool abCompress);
    void BufferSceneScreenShot();
protected:
    void SendSaveLoadMessageEvent(SaveLoadMessageType aeSaveLoadMessageType);
public:
    bool LoadMostRecentSaveGame();
    bool Quickload();
    bool ExecuteLoadGameFromSystemUtilityData(bool abIgnoreMissingContent);
    void UpdateQueuedTasks();
private:
    __forceinline void SaveOnExit() {
        char pexitfilename[260];
        GenerateSaveFileName(pexitfilename, false, EXIT_SAVE);
        auto current = std::ref(ExitsaveFileName);
        SavefileNameToDelete = current.get();
        SaveGame(pexitfilename, -1, 0, false);
        current.get() = BSFixedString(pexitfilename);
    }
};

class Main {
public:
    char runtimeState[0x25];
    bool quitToMainMenu;
    void RequestQuitGame();
    static void ProcessWindowsMessages();
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*aFunction)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitForJobList, bool abSingleThreaded);
    bool TryWait();
};
}
namespace LoadGameJob {
    void JobFn(void*);
    struct Data {
        BGSSaveLoadManager* manager;
        const char* filename;
        int deviceID;
        unsigned outputStats;
        bool checkForMods, ignoreMissingContent, succeeded;
    };
}
// This call passes only the utility instance. No callback argument is set.
extern bool FUN_14292c1c0(BSSaveDataSystemUtility*);
extern void FUN_141b50560(BSJobs::JobList*);  // Reset the completed job list.
extern Main* DAT_145aa4278;
extern bool DAT_1458d08b3, DAT_145aa425c;
extern BGSSaveLoadManager* DAT_145a735c8;
extern char DAT_145a734c0[260];
extern int DAT_143789b10;
extern unsigned DAT_145a735c4;
extern BSJobs::JobList DAT_145a73618;

static __forceinline void runLoadJob(bool ignoreMissingContent)
{
    LoadGameJob::Data job;
    job.manager = DAT_145a735c8;
    job.filename = DAT_145a734c0;
    job.deviceID = DAT_143789b10;
    job.outputStats = DAT_145a735c4;
    job.checkForMods = false;
    job.ignoreMissingContent = ignoreMissingContent;
    job.succeeded = false;
    DAT_145a73618.AddJob(LoadGameJob::JobFn, &job, 0);
    DAT_145a73618.Submit(0, false);
    while (!DAT_145a73618.TryWait())
        Main::ProcessWindowsMessages();
    FUN_141b50560(&DAT_145a73618);
}

// src: PC_PDB_2019 0x140cf14c0
void BGSSaveLoadManager::UpdateQueuedTasks()
{
    if (!uiQueuedTasks || DAT_1458d08b3 ||
        BSSaveDataSystemUtility::QInstance().activeOperation ||
        !FUN_14292c1c0(&BSSaveDataSystemUtility::QInstance()))
        return;
    if (SaveOperationDelayCounter) {
        --SaveOperationDelayCounter;
        return;
    }

    bool clearTasks = true;
    if (uiQueuedTasks & 0x200)
        Autosave();
    if (uiQueuedTasks & 0x400)
        Quicksave();
    if (uiQueuedTasks & 0x4000) {
        SaveOnExit();
        DAT_145aa4278->quitToMainMenu = true;
    }
    if (uiQueuedTasks & 0x10000) {
        SaveOnExit();
        DAT_145aa4278->RequestQuitGame();
    }
    if (uiQueuedTasks & 1) {
        BufferSceneScreenShot();
        SaveOperationDelayCounter = 2;
        SendSaveLoadMessageEvent(AUTO_SAVE);
        uiQueuedTasks = 0x200;
        clearTasks = false;
    }
    if (uiQueuedTasks & 2)
        SaveGame(0, -1, 0, true);
    if ((uiQueuedTasks & 4) && !LoadMostRecentSaveGame()) {
        DAT_145aa425c = false;
        DAT_145aa4278->quitToMainMenu = true;
    }
    if (uiQueuedTasks & 8) {
        if (uiQueuedTasks & 0x2000)
            BufferSceneScreenShot();
        SaveOperationDelayCounter = 2;
        SendSaveLoadMessageEvent(QUICK_SAVE);
        uiQueuedTasks = 0x400;
        clearTasks = false;
    }
    if (uiQueuedTasks & 0x10)
        Quickload();
    if ((uiQueuedTasks & 0x40) && pQueuedEntryToLoad) {
        pQueuedEntryToLoad->LoadGame();
        pQueuedEntryToLoad = 0;
    }
    if (uiQueuedTasks & 0x80)
        ExecuteLoadGameFromSystemUtilityData(false);
    if (uiQueuedTasks & 0x8000)
        runLoadJob(false);
    if (uiQueuedTasks & 0x100)
        runLoadJob(true);

    if (clearTasks)
        uiQueuedTasks = 0;
}
}   // namespace f4m_140cf14c0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
