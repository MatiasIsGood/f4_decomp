// src/f4staging/f4blk_140110000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14011d180
namespace f4m_14011d180 {
extern const char DAT_142c4bb83[];
template <int N> struct BSStaticStringT {
    char storage[N];
    char *text;
    unsigned length;
    BSStaticStringT() : text(0), length(0) {}
    const char *c_str() const { return text ? text : DAT_142c4bb83; }
};
class BSFixedString {
public:
    const char *data;
    BSFixedString(const char *);
    BSFixedString &operator=(const char *);
    ~BSFixedString();
};
extern bool FUN_141b458a0(const char *, BSStaticStringT<260> &, BSStaticStringT<260> &);
extern const char *DAT_1436d5108, *DAT_1436d5110;
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void FUN_141b10830(unsigned &, const char *, unsigned);
extern void FUN_141b7d900(const char *, void *, bool);
struct ArchiveSlot {
    BSFixedString name;
    void *stream;
    ArchiveSlot *next;
};
extern ArchiveSlot *DAT_1436d5378, *DAT_1436d5368;
extern unsigned DAT_1436d535c;
static inline bool IsArchiveRegistered(const BSFixedString &name) {
    unsigned hash;
    FUN_141b10830(hash, name.data, 0);
    if (DAT_1436d5378) {
        ArchiveSlot *slot = DAT_1436d5378 + ((DAT_1436d535c - 1) & hash);
        if (slot && slot->next) {
            do {
                if (slot->name.data == name.data)
                    return true;
                slot = slot->next;
            } while (slot && slot != DAT_1436d5368);
        }
    }
    return false;
}
namespace BSResource { namespace Archive2 { class RegisteredEvent; } }
template <class Event> class BSTEventSource;
enum BSEventNotifyControl { kContinue, kStop };
class TESDataHandler {
public:
    struct ArchiveRegistrationListener {
        virtual ~ArchiveRegistrationListener() {}
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                               BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    };
    static void RegisterBaseArchivesForFile(const char *);
};
extern void FUN_141b714c0(TESDataHandler::ArchiveRegistrationListener *);
extern void FUN_141b714e0(TESDataHandler::ArchiveRegistrationListener *);

// src: PC_PDB_2019 0x14011d180
void TESDataHandler::RegisterBaseArchivesForFile(const char *apPluginName) {
    BSStaticStringT<260> pluginBaseName, pluginExt;
    FUN_141b458a0(apPluginName, pluginBaseName, pluginExt);
    if (!_stricmp(pluginExt.c_str(), ".ESP") || !_stricmp(pluginExt.c_str(), ".ESM") ||
        !_stricmp(pluginExt.c_str(), ".ESL")) {
        ArchiveRegistrationListener registrationListener;
        FUN_141b714c0(&registrationListener);
        char ppattern[260] = {};
        FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), DAT_1436d5108);
        BSFixedString strPattern(ppattern);
        if (!IsArchiveRegistered(strPattern))
            FUN_141b7d900(ppattern, 0, false);
        FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), DAT_1436d5110);
        strPattern = ppattern;
        if (!IsArchiveRegistered(strPattern))
            FUN_141b7d900(ppattern, 0, false);
        FUN_141b714e0(&registrationListener);
    }
}
}   // namespace f4m_14011d180

// @f4 0x14011dd10
namespace f4m_14011dd10 {
enum TES_RETURN_CODE : int;
class BSFile;
class TESBitArrayFile;

// src: PC_PDB_2019, with the hash table storage fields inferred from its insertion calls.
template <class Entry>
struct ScatterTableStorage {
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    Entry* end;
    void* allocator;
    Entry* entries;
    unsigned int allocationSize;
};

struct ThreadSafeFileEntry;

// src: PC_PDB_2019
class TESFile {
public:
    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    ScatterTableStorage<ThreadSafeFileEntry> ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { Detach(); }

    T* operator->() const { return ptr; }
    T* Get() const { return ptr; }

private:
    void Detach()
    {
        T* object = ptr;
        if (object)
            RefCountPolicy::Release(object);
    }

    T* ptr;
};

namespace BSResource {

// src: PC_PDB_2019
enum ErrorCode {
    kSuccess = 0
};

class Location;

// src: PC_PDB_2019 virtual names and reasoned stream flags.
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual void DoGetName(void*) const;
    virtual void DoClone(BSTSmartPointer<Stream>&) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t size, uint64_t& bytesRead) const;

    ErrorCode Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | kOpenFlags, previous) != previous);
        return DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~kOpenFlags, previous) != previous);
        DoClose();
    }

    ErrorCode Read(void* buffer, uint64_t size, uint64_t& bytesRead) const
    {
        if (!(flags & kWriteAccess))
            return DoRead(buffer, size, bytesRead);
        return static_cast<ErrorCode>(1);
    }

    unsigned int DecRef()
    {
        long oldFlags = flags;
        long expectedFlags;
        long newFlags;
        do {
            expectedFlags = oldFlags;
            newFlags = expectedFlags - kRefCountIncrement;
            oldFlags = _InterlockedCompareExchange(&flags, newFlags, expectedFlags);
        } while (oldFlags != expectedFlags);

        return static_cast<unsigned long>(newFlags) >> kRefCountShift;
    }

    unsigned int totalSize;

private:
    enum {
        kWriteAccess = 1,
        kOpenFlags = 0xe,
        kRefCountShift = 12,
        kRefCountIncrement = 1 << kRefCountShift
    };
    long flags;
};

ErrorCode GetOrCreateStream(const char* filename, BSTSmartPointer<Stream>& stream,
                            bool writable, Location* location);

}

// src: PC_PDB_2019
int BSsprintf(char* buffer, size_t length, const char* format, ...);
char* BSstristr(char* text, const char* fragment);
void FUN_1401549f0(unsigned int& formID, TESFile* file);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned names for the starts-enabled quest table and its insertion arguments.
struct QuestEntry;
struct NoOpPreviousValueFunctor {};

struct StartsEnabledQuestTable : ScatterTableStorage<QuestEntry> {
    void SetAt(const unsigned int& formID, const bool& enabled)
    {
        NoOpPreviousValueFunctor previousValue;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, formID, 0);
        const unsigned int hash = crc;  // Q14: Keep the hash value across retries.
        if (!FUN_1401227b0(this, entries, hash, &formID, &enabled, &previousValue)) {
            do {
                FUN_14012b300(this);
            } while (!FUN_1401227b0(this, entries, hash, &formID, &enabled, &previousValue));
        }
    }

private:
    static bool FUN_1401227b0(StartsEnabledQuestTable* table, QuestEntry* entries, unsigned int hash,
                              const unsigned int* formID, const bool* enabled,
                              NoOpPreviousValueFunctor* previousValue);
    static void FUN_14012b300(StartsEnabledQuestTable* table);
};

extern StartsEnabledQuestTable DAT_1436d5390;
extern const char DAT_142c4bb84[];

namespace {

// src: PC_PDB_2019 0x14011dd10
void LoadInStartsEnabledQuestsForFile(TESFile* apFile)
{
    char pfile[260];
    if (apFile)
        BSsprintf(pfile, sizeof(pfile), apFile->m_Filename);

    char* extension = BSstristr(pfile, DAT_142c4bb84);
    if (extension)
        *extension = '\0';

    char pfilename[260];
    BSsprintf(pfilename, sizeof(pfilename), "SEQ\\%s.SEQ", pfile);
    BSTSmartPointer<BSResource::Stream> spstream;
    BSResource::GetOrCreateStream(pfilename, spstream, false, 0);
    if (BSResource::Stream* stream = spstream.Get()) {
        if (stream->Open() != BSResource::kSuccess)
            return;

        unsigned int size = spstream->totalSize;
        if (size) {
            uint64_t uiread;
            MemoryManager::AutoScrapBuffer buff(size, 8);
            unsigned int* formIDs = static_cast<unsigned int*>(buff.pPtr);
            uiread = 0;
            spstream->Read(formIDs, size, uiread);
            if (uiread == size) {
                if (unsigned int count = size / sizeof(*formIDs)) {
                    const bool enabled = true;
                    for (unsigned int i = 0; i < count; ++i) {
                        FUN_1401549f0(formIDs[i], apFile);
                        DAT_1436d5390.SetAt(formIDs[i], enabled);
                    }
                }
            }
        }
        spstream->Close();
    }
}

}
}   // namespace f4m_14011dd10
