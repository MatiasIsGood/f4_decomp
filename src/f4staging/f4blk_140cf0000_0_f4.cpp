// src/f4staging/f4blk_140cf0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140cf0800
namespace f4m_140cf0800 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSaveDataSystemUtilityFile;
class BSSystemUtility;

extern void FUN_141b0e360(MemoryManager* apManager, bool abFull);
extern void FUN_14292c6c0(BSSystemUtility* apUtility);

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
        RESULT_OK = 0
    };

    class SaveDataEntry
    {
    public:
        struct FileTime
        {
            uint32_t dwLowDateTime;
            uint32_t dwHighDateTime;
        };

        SaveDataEntry()
            : bValid(false)
            , uiMetadata(0)
            , usDeviceID(0)
            , usFlags(0)
        {
            cFileName[0] = '\0';
            memset(&stFileTime, 0, sizeof(stFileTime));
        }

        char cFileName[0x104];       // +0x000
        FileTime stFileTime;         // +0x104
        bool bValid;                 // +0x10C
        char cDetail[0x10B];         // +0x10D
        uint64_t uiMetadata;         // +0x218
        uint16_t usDeviceID;         // +0x220
        uint16_t usFlags;            // +0x222
    };

    static BSSaveDataSystemUtility& QInstance();
    bool GetMostRecentlyAccessedSaveDataEntry(SaveDataEntry& arEntry);

    virtual ~BSSaveDataSystemUtility();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void FindSaveData(const char* apPattern, SaveDataEntry& arEntry, uint32_t auiFlags);
    virtual void Slot7();
    virtual void Slot8();
    virtual void LoadSaveFile(BSSaveDataSystemUtilityFile* apFile);
    virtual void Slot10();
    virtual void Slot11();
    virtual void LoadAutoSaveFile(BSSaveDataSystemUtilityFile* apFile);

    uint8_t aBaseData[0x250];        // +0x008
    RESULT eLastResult;              // +0x258
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void SetLostFocus(bool abLostFocus);

    BSSaveDataSystemUtility& GetSaveDataSystemUtility()
    {
        return BSSaveDataSystemUtility::QInstance();
    }
};

class BSSaveDataSystemUtilityFile
{
public:
    typedef void (*CompleteCallbackFn)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);

    uint8_t aHeaderData[0x1B0];           // +0x000
    char cFileName[0x100];                // +0x1B0
    bool bAutoLoad;                       // +0x2B0
    uint8_t aBodyData[0x7DF];             // +0x2B1
    CompleteCallbackFn pCompleteCallback; // +0xA90
};

class BGSSaveLoadFile
{
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSSaveLoadFile(const char* apFileName, bool abWrite, uint32_t auiFlags);
    void SetSaveFileName(const char* apFileName);

    uint8_t aFileState[0x108];                 // +0x000
    BSSaveDataSystemUtilityFile* pSysUtilFile; // +0x108
    uint64_t uiTailState;                      // +0x110
};

class BGSSaveLoadManager
{
public:
    bool ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock);

protected:
    static void SysUtilLoadCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t aManagerData[0x130];     // +0x000
    BGSSaveLoadFile* pSaveLoadFile;  // +0x130
    bool bReturnedFromSysUtil;       // +0x138
    bool bSysUtilLoadDataComplete;   // +0x139
};

// src: PC_PDB_2019 0x140cf0800
bool BGSSaveLoadManager::ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock)
{
    if (bSysUtilLoadDataComplete == true)
        return false;

    if (!abAutoLoad)
        BSSystemUtility::QInstance().SetLostFocus(true);

    BGSSaveLoadFile* pFile = new BGSSaveLoadFile("SaveData", false, 0);
    pFile->SetSaveFileName("SaveData");
    pSaveLoadFile = pFile;

    BSSaveDataSystemUtilityFile* pSysFile = pFile->pSysUtilFile;
    bool bResult = true;
    pSysFile->pCompleteCallback = &BGSSaveLoadManager::SysUtilLoadCompleteCallback;
    bReturnedFromSysUtil = false;

    if (abAutoLoad == true)
    {
        BSSaveDataSystemUtility::SaveDataEntry entry;
        if (abMostRecentlyAccessed)
        {
            if (!BSSystemUtility::QInstance().GetSaveDataSystemUtility().GetMostRecentlyAccessedSaveDataEntry(entry))
                BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }
        else
        {
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }

        if (strlen(entry.cFileName) != 0)
        {
            strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), entry.cFileName);
            pSysFile->bAutoLoad = true;
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadAutoSaveFile(pFile->pSysUtilFile);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), "-SAVE-");
        BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadSaveFile(pFile->pSysUtilFile);
    }

    if (bResult)
    {
        if (abBlock)
        {
            while (!bReturnedFromSysUtil)
            {
                FUN_14292c6c0(&BSSystemUtility::QInstance());
                Sleep(30);
            }
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
        else if (bReturnedFromSysUtil)
        {
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
    }

    FUN_141b0e360(&MemoryManager::Instance(), false);
    return bResult;
}
}   // namespace f4m_140cf0800

// @f4 0x140cf0ba0
namespace f4m_140cf0ba0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
int BSprintf(const char* apFormat, ...);

namespace SettingHandlerMap
{
void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick;

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum AccessMode
    {
        AM_READ = 0
    };
    enum OpenMode
    {
        OM_EXISTING = 0
    };

    BSSystemFile(const char* apPath, AccessMode aeAccess, OpenMode aeOpen, bool abSynchronous, unsigned __int64 auiBufferSize,
                 bool abNoBuffering);
    ~BSSystemFile();

    bool IsValid() const { return (uiState & 0x3fffffff) == 0; }
    ErrorCode GetSize(unsigned __int64& aruiSize)
    {
        ErrorCode eError = DoGetSize(aruiSize);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead)
    {
        ErrorCode eError = DoRead(apBuffer, auiSize, aruiRead);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }

private:
    ErrorCode DoGetSize(unsigned __int64& aruiSize) const;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead) const;

public:
    unsigned int uiState;
    unsigned int unk04;
    void* hFile;
};

struct FindData
{
    unsigned int dwFileAttributes;
    unsigned int unk04[10];
    char cFileName[260];
    char cAlternateFileName[14];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& abComplete);

    uint8_t unk000[0x110];
    FindData kFindData;
    uint8_t unk250[0x10];
};

struct BSSaveDataSystemUtilityImage
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiSize;
    void* pData;

    BSSaveDataSystemUtilityImage& operator=(const BSSaveDataSystemUtilityImage& arOther)
    {
        uiWidth = arOther.uiWidth;
        uiHeight = arOther.uiHeight;
        uiSize = arOther.uiSize;
        pData = arOther.pData;
        return *this;
    }
};

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
    };

    static BSSaveDataSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void SaveData(class BSSaveDataSystemUtilityFile* apFile);

    uint64_t unk08;
    char eState;
};

class BSSaveDataSystemUtilityFile
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void* GetBuffer();

    uint8_t unk008[0x1a8];
    char cTitle[0x101];
    char cSubTitle[0x80];
    char cDetail[0x400];
    uint8_t unk731[0x11f];
    BSSaveDataSystemUtilityImage kIconImage;
    uint8_t unk868[0x200];
    BSSaveDataSystemUtilityImage kBackgroundImage;
    uint8_t unk880[0x8];
    void (*pCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);
};

class BSMsgDialogSystemUtility
{
public:
    static BSMsgDialogSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Unk01();
    virtual void ShowMessage(const char* apMessage, unsigned int auiMilliseconds);
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    BSMsgDialogSystemUtility& GetMsgDialog() { return BSMsgDialogSystemUtility::QInstance(); }
    BSSaveDataSystemUtility& GetSaveData() { return BSSaveDataSystemUtility::QInstance(); }
};

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apName, bool abWrite, unsigned int auiSize);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    uint8_t unk000[0x108];
    BSSaveDataSystemUtilityFile* pFile;
    uint64_t unk110;
};

class BGSSaveLoadFileEntry
{
public:
    BGSSaveLoadFileEntry(const char* apFileName, int aiDeviceID);
    ~BGSSaveLoadFileEntry();

    const char* GetPlayerName();
    unsigned int GetPlayerLevel();
    const char* GetPlayTime();
    const char* GetLocation()
    {
        if (!pLocation)
            LoadData();
        return pLocation;
    }
    const char* GetPlayerRaceName()
    {
        LoadData();
        return pRaceName;
    }

protected:
    void LoadData();

public:
    char* pFileName;
    char* pPlayerName;
    char* pRaceName;
    char* pLocation;
    uint8_t unk20[0x44];
    bool bLoaded;
    uint8_t unk65[0xb];
};

class BGSSaveLoadHeader
{
public:
    static void LoadHeaderData(BGSSaveLoadFile* apFile, BGSSaveLoadFileEntry& arEntry);
};

extern const char* DAT_143731330;
extern const char* DAT_143731870;
extern const char* DAT_1437318b8;
extern const char DAT_142d383a0[];
extern const char DAT_142c6d088[];

class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();

    void CopySaveGames(bool bFromMemoryStick);

protected:
    static void SysUtilSaveCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t unk008[0x128];
    BGSSaveLoadFile* pSaveLoadFile;
    uint8_t unk138[0x18];
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
};

// src: PC_PDB_2019 0x140cf0ba0
void BGSSaveLoadManager::CopySaveGames(bool bFromMemoryStick)
{
    bool bOldCopySetting = bCopySaveGameToHostOrMemStick.uValue.b;
    bCopySaveGameToHostOrMemStick.uValue.b = false;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);

    char cpath[0x104];
    strcat_s(cpath, 0x104, "Saves");
    strcat_s(cpath, 0x104, "/");
    BSSystemDir systemDir(cpath);
    bool bisComplete = false;
    BSSystemFile::ErrorCode eError = systemDir.NextEntry(bisComplete);
    while (!bisComplete && eError == BSSystemFile::EC_NONE)
    {
        if (systemDir.kFindData.dwFileAttributes & 0x2a0)
        {
            const char* pName = systemDir.kFindData.cFileName;
            if (!_strnicmp(pName + strlen(pName) - 4, ".fos", 4))
            {
                char cfileName[0x104];
                FormatTextBuffer(cfileName, 0x104, "%s%s", cpath, systemDir.kFindData.cFileName);
                BSSystemFile systemFile(cfileName, BSSystemFile::AM_READ, BSSystemFile::OM_EXISTING, false, 0, false);
                if (systemFile.IsValid())
                {
                    unsigned __int64 uifileSize = 0;
                    systemFile.GetSize(uifileSize);
                    BGSSaveLoadFile* pSaveLoadFile = new BGSSaveLoadFile("SaveData", false, (unsigned int)uifileSize);
                    BSSaveDataSystemUtilityFile* pFile = pSaveLoadFile->pFile;
                    unsigned __int64 uibytesRead = 0;
                    systemFile.Read(pFile->GetBuffer(), uifileSize, uibytesRead);
                    if (systemFile.IsValid())
                    {
                        char cmessage[0x104];
                        FormatTextBuffer(cmessage, 0x104, "Copying the save game file to the target...\n\n");
                        strcat_s(cmessage, 0x104, cfileName);
                        BSSystemUtility::QInstance().GetMsgDialog().ShowMessage(cmessage, 1000);

                        BGSSaveLoadFileEntry entry(cfileName, 0);
                        BGSSaveLoadHeader::LoadHeaderData(pSaveLoadFile, entry);
                        entry.bLoaded = true;
                        strcpy_s(pFile->cTitle, 0x100, "-SAVE-PLAYER-");
                        strcpy_s(pFile->cSubTitle, 0x80,
                                 (entry.GetLocation() && strlen(entry.GetLocation())) ? entry.GetLocation() : "Location");
                        const char* pPlayTime = entry.GetPlayTime() ? entry.GetPlayTime() : DAT_1437318b8;
                        const char* pRaceName = entry.GetPlayerRaceName() ? entry.GetPlayerRaceName() : DAT_142c6d088;
                        const char* pPlayerName = entry.GetPlayerName() ? entry.GetPlayerName() : DAT_143731870;
                        char cstring[0x100];
                        const char* pLevelText = DAT_143731330;
                        FormatTextBuffer(cstring, 0x100, DAT_142d383a0, pPlayerName, pLevelText, entry.GetPlayerLevel(),
                                         pRaceName, DAT_1437318b8, pPlayTime);
                        strcpy_s(pFile->cDetail, 0x400, cstring);
                        pFile->kIconImage = SaveDataIconEncodedImage;
                        pFile->kBackgroundImage = SaveDataBackgroundImage;
                        pFile->pCompleteCallback = SysUtilSaveCompleteCallback;
                        this->pSaveLoadFile = pSaveLoadFile;
                        BSSystemUtility::QInstance().GetSaveData().SaveData(pFile);
                        while (BSSystemUtility::QInstance().GetSaveData().eState == 1)
                            Sleep(10);
                    }
                    else
                    {
                        BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to read the save game file buffer %s.\n",
                                 cfileName);
                    }
                }
                else
                {
                    BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to open the save game file %s.\n", cfileName);
                }
            }
        }
        eError = systemDir.NextEntry(bisComplete);
    }

    bCopySaveGameToHostOrMemStick.uValue.b = bOldCopySetting;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);
}
}   // namespace f4m_140cf0ba0
