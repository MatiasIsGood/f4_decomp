// src/f4staging/f4blk_141cf0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <time.h>

// @f4 0x141cf37f0
namespace f4m_141cf37f0 {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

// a list entry (named as in the shared symbol map)
class Entry_141b473a0
{
public:
    Entry_141b473a0();
    void* pUnk00;
    void* pUnk08;
};

class BSLog;

class BSLogManager
{
public:
    // registers a log that buffers its output
    void FUN_141cf45e0(BSLog* apLog);
};

// the log manager singleton
BSLogManager* FUN_141cf4ff0();

class BSLog
{
public:
    BSLog(const char* apName, const char* apPath, bool abUnk, unsigned int auiUnk, unsigned int auiBufferSize);
    static void MakeLogPath(const char* apPath, BSFixedString& arLogPath);
    void CycleLog();

    BSFixedString kName;
    BSFixedString kLogPath;
    bool bUnk10;
    unsigned int uiUnk14;
    InitializedSpinLock kLock;      // +0x18
    char* pBuffer;                  // +0x20
    unsigned int uiBufferSize;      // +0x28
    char* pBufferPos;               // +0x30
    void* pUnk38;
    unsigned short usUnk40;
    Entry_141b473a0 kEntry;         // +0x48
};

// src: PC_PDB_2019 0x141cf37f0
BSLog::BSLog(const char* apName, const char* apPath, bool abUnk, unsigned int auiUnk, unsigned int auiBufferSize) :
    kName(apName),
    bUnk10(abUnk),
    uiUnk14(auiUnk ? auiUnk : 1),
    pBuffer(0),
    uiBufferSize(auiBufferSize),
    pBufferPos(0),
    pUnk38(0),
    usUnk40(0)
{
    if (auiBufferSize)
    {
        pBuffer = static_cast<char*>(GetMemoryManager().Allocate(auiBufferSize, 0, false));
        pBufferPos = pBuffer;
    }
    MakeLogPath(apPath, kLogPath);
    CycleLog();
    if (pBuffer)
        FUN_141cf4ff0()->FUN_141cf45e0(this);
}
}   // namespace f4m_141cf37f0

// @f4 0x141cf3990
namespace f4m_141cf3990 {
class BSFixedString {
public:
    void *entry;
    BSFixedString();
    ~BSFixedString();
    const char *QString() const;
    BSFixedString &operator=(const char *);
    BSFixedString &operator=(const BSFixedString &);
};
class BSSystemFile {
public:
    enum AccessMode { Write = 2 };
    enum OpenMode { Create = 2 };
    unsigned uiFlags;
    void *hFile;
    BSSystemFile();
    BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64, bool);
    ~BSSystemFile();
    BSSystemFile &operator=(BSSystemFile &&);
};
extern bool FUN_141cf4ac0(const char *);
extern int FUN_141b474c0(const char *);
extern int FUN_141b47520(const char *, const char *, bool);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
class BSLog {
    BSFixedString sLogName, sLogPath;
    bool bAddTimestamps;
    unsigned uiLogsToKeep;
    BSSpinLock kBufferLock;
    char *pBuffer;
    unsigned uiBufferSizeC;
    char *pWritePos, *pReadPos;
    bool bFolderExists, bFileOpen;
    BSSystemFile kLog;
public:
    static void MakeLogFilename(const char *, const char *, unsigned, BSFixedString &);
    bool WriteEntry(const char *, bool);
    void CycleLog();
};
// src: PC_PDB_2019 0x141cf3990
void BSLog::CycleLog() {
    BSAutoLock<BSSpinLock> guard(kBufferLock);
    bool cycled = false;
    if (bFileOpen) {
        WriteEntry("Log cycled closed", true);
        kLog = BSSystemFile();
        bFileOpen = false;
        cycled = true;
    }
    if (!bFolderExists) {
        FUN_141cf4ac0(sLogPath.QString());
        bFolderExists = true;
    }
    BSFixedString sdestFileAndPath;
    if (uiLogsToKeep > 1) {
        BSFixedString ssourceFileAndPath;
        const char *name = sLogName.QString();
        const char *path = sLogPath.QString();
        MakeLogFilename(path, name, uiLogsToKeep - 1, sdestFileAndPath);
        FUN_141b474c0(sdestFileAndPath.QString());
        for (int i = uiLogsToKeep - 2; i >= 0; --i) {
            const char *name = sLogName.QString();
            const char *path = sLogPath.QString();
            bool separated = true;
            if (path && *path) {
                char last = path[strlen(path) - 1];
                separated = last == '/' || last == '\\';
            }
            char sep[2] = { separated ? '\0' : '\\', '\0' };
            char buf[260];
            FUN_1400431d0(buf, sizeof buf, "%s%s%s.%u.log", path, sep, name, i);
            for (char *c = buf; c != buf + sizeof buf && *c; ++c) {
                if (*c == '/') *c = '\\';
            }
            ssourceFileAndPath = buf;
            FUN_141b47520(ssourceFileAndPath.QString(), sdestFileAndPath.QString(), true);
            sdestFileAndPath = ssourceFileAndPath;
        }
    } else {
        MakeLogFilename(sLogPath.QString(), sLogName.QString(), 0, sdestFileAndPath);
    }
    kLog = BSSystemFile(sdestFileAndPath.QString(), BSSystemFile::Write, BSSystemFile::Create, false, 0, false);
    if (!(kLog.uiFlags & 0x3fffffff)) {
        bFileOpen = true;
        char smsg[260];
        if (cycled) FUN_1400431d0(smsg, sizeof smsg, "%s log cycled open (%s)", sLogName.QString(), "PC-64");
        else FUN_1400431d0(smsg, sizeof smsg, "%s log opened (%s)", sLogName.QString(), "PC-64");
        WriteEntry(smsg, false);
    } else {
        kLog = BSSystemFile();
    }
}
}   // namespace f4m_141cf3990

// @f4 0x141cf3d20
namespace f4m_141cf3d20 {
class BSLog;
class MemoryManager;
class ScrapHeap;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *FUN_141b0e470(MemoryManager *self);
extern void *FUN_141b13f70(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern int FUN_1400431d0(char *apDest, size_t auiSize, const char *apFormat, ...);
extern bool FUN_141cf4130(BSLog *self, char *apBuffer, unsigned auiBytes, bool abFlush);
extern void FUN_141b14580(ScrapHeap *self, void *apMem);

static inline ScrapHeap *GetThreadScrapHeap() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0e470(reinterpret_cast<MemoryManager *>(DAT_1438cc980));
}

class BSLogLock {
    BSSpinLock *lock;
public:
    explicit BSLogLock(BSSpinLock& value) : lock(&value) { lock->Lock(); }
    ~BSLogLock() { if (lock) lock->Unlock(); }
};
class BSLog {
    const char *sLogName, *sLogPath;
    bool bAddTimestamps;
    unsigned uiLogsToKeep;
    BSSpinLock kBufferLock;
    char *pBuffer;
    const unsigned uiBufferSizeC;
    char *pWritePos, *pReadPos;
    bool bFolderExists, bFileOpen;
public:
    bool WriteEntry(const char *asEntry, bool abFlush);
};

// src: PC_PDB_2019 0x141cf3d20
bool BSLog::WriteEntry(const char *asEntry, bool abFlush) {
    BSLogLock guard(kBufferLock);
    if (bFileOpen && asEntry) {
        unsigned length = static_cast<unsigned>(strlen(asEntry));
        bool addNewline = !length || asEntry[length - 1] != '\n';
        unsigned bytes = length + (addNewline ? 1u : 0u);
        char *buffer;
        if (bAddTimestamps) {
            time_t now;
            time(&now);
            struct tm local;
            localtime_s(&local, &now);
            char stimestamp[260];
            strftime(stimestamp, sizeof(stimestamp), "[%m/%d/%Y - %I:%M:%S%p]", &local);
            bytes += static_cast<unsigned>(strlen(stimestamp)) + 1;
            unsigned capacity = bytes + 1;
            buffer = static_cast<char *>(FUN_141b13f70(GetThreadScrapHeap(), capacity, 8));
            FUN_1400431d0(buffer, capacity, "%s %s%s", stimestamp, asEntry, addNewline ? "\n" : "");
        } else {
            unsigned capacity = bytes + 1;
            buffer = static_cast<char *>(FUN_141b13f70(GetThreadScrapHeap(), capacity, 8));
            FUN_1400431d0(buffer, capacity, "%s%s", asEntry, addNewline ? "\n" : "");
        }
        FUN_141cf4130(this, buffer, bytes, abFlush);
        FUN_141b14580(GetThreadScrapHeap(), buffer);
    }
    return false;
}
}   // namespace f4m_141cf3d20
