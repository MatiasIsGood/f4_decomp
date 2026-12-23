// src/f4staging/f4blk_141b60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141b6f390
namespace f4m_141b6f390 {
// src: PC_PDB_2019 0x141b6f390
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};
namespace BSResource { struct ArchiveRegisteredEvent; }
template <class T> class BSTEventSink;
template <class T> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
};
struct ArchiveManager_141b6f390 {
    uint8_t pad[0x1cc0];
    BSTEventSource<BSResource::ArchiveRegisteredEvent> source;
};
extern ArchiveManager_141b6f390* DAT_145c05fe8;
namespace BSResource {
void RegisterArchiveRegisteredEventSink(BSTEventSink<ArchiveRegisteredEvent>* apSink)
{
    MemoryContextScope scope(9);
    DAT_145c05fe8->source.RegisterSink(apSink);
}
}
}   // namespace f4m_141b6f390

// @f4 0x141b6f6c0
namespace f4m_141b6f6c0 {
// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~BSMemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    unsigned uiPrevious;
};

// The kit's BSFixedString is data only, so its constructor, destructor and QString are called by address.
extern BSFixedString* FUN_141b41d40(BSFixedString* self, const char* apString);  // BSFixedString::BSFixedString(const char*)
extern void FUN_141b41e60(BSFixedString* self);                                   // BSFixedString::~BSFixedString
extern const char* FUN_141b41fe0(const BSFixedString* self);                      // BSFixedString::QString

// bscore/bsstaticstring.h: a fixed buffer plus the pointer and length of the text in it
template <unsigned N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), uiLength(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char acBuffer[N];        // 0x000
    const char* pString;     // 0x108
    unsigned uiLength;       // 0x110
};

namespace FilePathUtilities {
bool SplitPath(const char* apFilePath, BSStaticStringT<260>& arsDirName, BSStaticStringT<260>& arsFileName);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(BSTSmartPointer&& arOther) : pPtr(arOther.pPtr) { arOther.pPtr = 0; }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    void swap(BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr) {
            T* pOld = pPtr;
            pPtr = arOther.pPtr;
            arOther.pPtr = pOld;
        }
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource {

enum ErrorCode { EC_NONE = 0, EC_UNSUPPORTED = 8 };

struct ID {
    ID(const char* apName);  // 0x141b6f0e0

    unsigned uiFile;
    unsigned uiExt;
    unsigned uiDir;
};

class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual unsigned __int64 DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* arInfo);

    void Close();  // 0x14002e780
    void SetFlags(unsigned auiFlags)
    {
        unsigned uiOld;
        do {
            uiOld = uiFlags;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | auiFlags, uiOld) != uiOld);
    }
    // __forceinline: the game has Open inline at both call sites; plain inline leaves the second one a call
    __forceinline ErrorCode Open()
    {
        SetFlags(8);
        return DoOpen();
    }
    void IncRef()
    {
        unsigned uiValue = uiFlags;
        unsigned uiPrevious;
        do {
            uiPrevious = uiValue;
            uiValue = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiPrevious + 0x1000, uiPrevious);
        } while (uiValue != uiPrevious);
    }
    void DecRef()
    {
        unsigned uiValue = uiFlags;
        unsigned uiPrevious;
        unsigned uiNext;
        do {
            uiPrevious = uiValue;
            uiNext = uiPrevious - 0x1000;
            uiValue = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNext, uiPrevious);
        } while (uiValue != uiPrevious);
        if (!(uiNext & 0xfffff000))
            delete this;
    }

    unsigned uiTotalSize;  // 0x08
    unsigned uiFlags;      // 0x0c
};

class Stream : public StreamBase {
public:
    virtual void DoClone(void* arspStream) const;
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const;
    virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned __int64& arRead) const;

    ErrorCode Read(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const
    {
        return (uiFlags & 1) ? EC_UNSUPPORTED : DoRead(apBuffer, aBytes, arRead);
    }
    ErrorCode ReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned __int64& arRead) const
    {
        return (uiFlags & 1) ? EC_UNSUPPORTED : DoReadAt(apBuffer, aBytes, aOffset, arRead);
    }
};

typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class Location {
public:
    virtual ~Location();
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char* apName, StreamPtr& arspStream, Location*& arpLocation, bool abWritable, void* apInfo);
};

class ArchiveFoundStreamCB {
public:
    virtual ~ArchiveFoundStreamCB();
    virtual void FoundStream(const char* apDir, const char* apFile, const ID& arID);
};

class MemoryFileLocation {
public:
    bool Install(const ID& arID, const BSFixedString& arName, const StreamPtr& arspSource);  // 0x141b8d010
    ErrorCode CreateStream(const ID& arID, StreamPtr& arspStream);                            // 0x141b8d290
};

struct ArchiveRegisteredEvent {
    ArchiveRegisteredEvent(const char* apName, const StreamPtr& arspStream);  // 0x141b7ce90
    ~ArchiveRegisteredEvent();                                                 // 0x141b7cee0

    const char* pName;
    StreamPtr spStream;
};

namespace Archive2 {

struct Header {
    unsigned uiMagic;                       // 0x00
    unsigned uiVersion;                     // 0x04
    unsigned uiType;                        // 0x08
    unsigned uiFileCount;                   // 0x0c
    unsigned __int64 uiStringTableOffset;   // 0x10
};

class DataReader {
public:
    struct DataLoader {
        DataLoader() : Buffer(0x100000, 8), InitialPosition(0), Position(0), IOBufferPos(0), IOBufferEnd(0) {}
        DataLoader(unsigned __int64 aOffset)
            : Buffer(0x100000, 8), InitialPosition(aOffset), Position(aOffset), IOBufferPos(0), IOBufferEnd(0)
        {
        }

        ErrorCode FillBuffer(const StreamPtr& arspStream)
        {
            unsigned __int64 uiRead = 0;
            ErrorCode eResult = arspStream->ReadAt(Buffer.pPtr, 0x100000, Position, uiRead);
            IOBufferPos = 0;
            IOBufferEnd = uiRead;
            Position += uiRead;
            return eResult;
        }
        // DataLoader::GetData (0x141b78970): the game has it inline where the size is a constant
        ErrorCode GetDataInline(const StreamPtr& arspStream, void* apData, unsigned __int64 aSize)
        {
            char* pDest = static_cast<char*>(apData);
            ErrorCode eResult = EC_NONE;
            unsigned __int64 uiLeft = aSize;
            while (uiLeft && !eResult) {
                if (IOBufferPos == IOBufferEnd) {
                    eResult = FillBuffer(arspStream);
                } else {
                    unsigned __int64 uiCopy = IOBufferEnd - IOBufferPos;
                    if (uiLeft < uiCopy)
                        uiCopy = uiLeft;
                    memcpy_s(pDest, uiLeft, static_cast<char*>(Buffer.pPtr) + IOBufferPos, uiCopy);
                    IOBufferPos += uiCopy;
                    uiLeft -= uiCopy;
                    pDest += uiCopy;
                }
            }
            return eResult;
        }

        MemoryManager::AutoScrapBuffer Buffer;   // 0x00
        StreamPtr spStream;                      // 0x08
        unsigned __int64 InitialPosition;        // 0x10
        unsigned __int64 Position;               // 0x18
        unsigned __int64 IOBufferPos;            // 0x20
        unsigned __int64 IOBufferEnd;            // 0x28
    };

    struct StringLoader : DataLoader {
        StringLoader(const StreamPtr& arspStream, unsigned __int64 aOffset, unsigned auiCount)
            : DataLoader(aOffset), TotalStrings(auiCount), NextStringIndex(0)
        {
            LoadNext(arspStream);
        }
        void Reset(const StreamPtr& arspStream)
        {
            Position = InitialPosition;
            IOBufferPos = IOBufferEnd;
            NextStringIndex = 0;
            CurrentStringLength = 0;
            LoadNext(arspStream);
        }
        void LoadNext(const StreamPtr& arspStream)
        {
            if (NextStringIndex < TotalStrings) {
                if (GetDataInline(arspStream, &CurrentStringLength, sizeof(CurrentStringLength)) ||
                    FUN_141b78970(this, arspStream, CurrentString, CurrentStringLength))
                    CurrentStringLength = 0;
                ++NextStringIndex;
            } else {
                CurrentStringLength = 0;
            }
            CurrentString[CurrentStringLength] = 0;
        }

        char CurrentString[260];              // 0x30
        unsigned TotalStrings;                // 0x134
        unsigned NextStringIndex;             // 0x138
        unsigned short CurrentStringLength;   // 0x13c
    };

    DataReader(const StreamPtr& arspStream, DataLoader* apDataLoader, StringLoader* apStringLoader, unsigned auiTotalFiles)
        : spStream(arspStream), pDataLoader(apDataLoader), pStringLoader(apStringLoader), uiTotalFiles(auiTotalFiles)
    {
    }
    DataReader(DataReader&& arOther)
        : spStream(static_cast<StreamPtr&&>(arOther.spStream)), pDataLoader(arOther.pDataLoader),
          pStringLoader(arOther.pStringLoader), uiTotalFiles(arOther.uiTotalFiles)
    {
    }

    StreamPtr spStream;            // 0x00
    DataLoader* pDataLoader;       // 0x08
    StringLoader* pStringLoader;   // 0x10
    unsigned uiTotalFiles;         // 0x18

    // DataLoader::GetData, out of line (callees.h spelling)
    friend ErrorCode FUN_141b78970(DataLoader* self, const StreamPtr& arspStream, void* apData, unsigned __int64 aSize);
};
ErrorCode FUN_141b78970(DataReader::DataLoader* self, const StreamPtr& arspStream, void* apData, unsigned __int64 aSize);

class RegisteredEvent : public DataReader {
public:
    RegisteredEvent(const char* apName, unsigned auiType, unsigned auiFileCount, DataReader&& arReader)
        : DataReader(static_cast<DataReader&&>(arReader)), NameID(apName), pName(apName), uiType(auiType),
          uiFileCount(auiFileCount)
    {
    }

    ID NameID;              // 0x20
    const char* pName;      // 0x30
    unsigned uiType;        // 0x38
    unsigned uiFileCount;   // 0x3c
};

class Manager {
public:
    ErrorCode RegisterBSA(const StreamPtr& arspStream, const ID& aNameID, ArchiveFoundStreamCB* apCB);  // 0x141b7a7b0

    char managerState[0x1c68];
    char RegisteredEventSource[0x58];          // 0x1c68  BSTEventSource<Archive2::RegisteredEvent>
    char ArchiveRegisteredEventSource[0x108];  // 0x1cc0  BSTEventSource<ArchiveRegisteredEvent>
    char MemoryFileNames[0x48];                // 0x1dc8  BSTSet<BSFixedString>
    MemoryFileLocation MemoryFiles;            // 0x1e10
};

extern Manager* DAT_145c05fe8;

// BSTSet<BSFixedString>::GetIsElement
extern bool FUN_140bc0830(void* self, const BSFixedString& arElem);
// BSTEventSource<Archive2::RegisteredEvent>::Notify
extern void FUN_141b79d80(void* self, const RegisteredEvent& arEvent);
// BSTEventSource<ArchiveRegisteredEvent>::Notify
extern void FUN_141b79780(void* self, const ArchiveRegisteredEvent& arEvent);

// src: PC_PDB_2019 0x141b6f6c0
void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB)
{
    if (apNameText && *apNameText) {
        BSMemoryContextScope memoryContext(9);
        StreamPtr spstream;
        Location* plocation = 0;
        if (apStart->DoCreateStream(apNameText, spstream, plocation, false, 0) == EC_NONE && spstream->Open() == EC_NONE) {
            BSFixedString Name;
            FUN_141b41d40(&Name, apNameText);
            ID nameid(FUN_141b41fe0(&Name));
            Manager* pmanager = DAT_145c05fe8;
            if (FUN_140bc0830(pmanager->MemoryFileNames, Name) && pmanager->MemoryFiles.Install(nameid, Name, spstream)) {
                StreamPtr spmemoryStream;
                if (pmanager->MemoryFiles.CreateStream(nameid, spmemoryStream) == EC_NONE &&
                    spmemoryStream->Open() == EC_NONE) {
                    spstream->Close();
                    spstream.swap(spmemoryStream);
                }
            }
            unsigned magic = 0;
            unsigned __int64 nread = 0;
            if (spstream->Read(&magic, sizeof(magic), nread) == EC_NONE) {
                if (magic == 0x58445442) {
                    DataReader::DataLoader dloader;
                    if (dloader.FillBuffer(spstream) == EC_NONE) {
                        Header hdr;
                        if (dloader.GetDataInline(spstream, &hdr, sizeof(hdr)) == EC_NONE && hdr.uiVersion <= 1) {
                            dloader.InitialPosition = dloader.Position;
                            if (hdr.uiStringTableOffset && hdr.uiStringTableOffset < spstream->uiTotalSize) {
                                DataReader::StringLoader sloader(spstream, hdr.uiStringTableOffset, hdr.uiFileCount);
                                RegisteredEvent ev(apNameText, hdr.uiType, hdr.uiFileCount,
                                    DataReader(spstream, &dloader, &sloader, hdr.uiFileCount));
                                FUN_141b79d80(pmanager->RegisteredEventSource, ev);
                                if (apCB) {
                                    BSStaticStringT<260> dir;
                                    BSStaticStringT<260> file;
                                    sloader.Reset(spstream);
                                    for (unsigned i = 0; i < sloader.TotalStrings; ++i) {
                                        FilePathUtilities::SplitPath(sloader.CurrentString, dir, file);
                                        apCB->FoundStream(dir.c_str(), file.c_str(), ID(sloader.CurrentString));
                                        sloader.LoadNext(spstream);
                                    }
                                }
                            } else {
                                RegisteredEvent ev(apNameText, hdr.uiType, hdr.uiFileCount,
                                    DataReader(spstream, &dloader, 0, hdr.uiFileCount));
                                FUN_141b79d80(pmanager->RegisteredEventSource, ev);
                            }
                        }
                    }
                } else if (magic == 0x415342) {
                    pmanager->RegisterBSA(spstream, nameid, apCB);
                    FUN_141b79780(pmanager->ArchiveRegisteredEventSource, ArchiveRegisteredEvent(apNameText, spstream));
                }
            }
            FUN_141b41e60(&Name);
        }
    }
}

}  // namespace Archive2
}  // namespace BSResource
}   // namespace f4m_141b6f6c0
