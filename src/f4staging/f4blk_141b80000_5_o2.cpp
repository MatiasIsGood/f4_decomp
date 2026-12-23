// src/f4staging/f4blk_141b80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b85140
namespace f4m_141b85140 {
// src: PC_PDB_2019 0x141b85140 (LooseFileAsyncChild copy constructor in BSResource/BSResourceLooseFiles.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class BSEventFlag;

// src: PC_PDB_2019 (BSSystemFileAsyncFunctor)
class BSSystemFileAsyncFunctor
{
public:
    // The request the functor carries.
    struct Request
    {
        void* pBuffer;              // 0x00
        unsigned __int64 uiBytes;   // 0x08
        unsigned __int64 uiOffset;  // 0x10
        const void* pFile;          // 0x18
    };

    BSSystemFileAsyncFunctor() : uiState(0), kRequest() {}
    virtual ~BSSystemFileAsyncFunctor();
    virtual void Execute() = 0;

    volatile unsigned int uiState;     // 0x08
    unsigned int uiRequestingThread;   // 0x0c
    Request kRequest;                  // 0x10
};

namespace BSSystemFileStreamer
{
// src: PC_PDB_2019 (BSTAtomicValue<unsigned int>)
struct AtomicUInt
{
    ~AtomicUInt() {}
    AtomicUInt() : uiValue(0) {}

    volatile unsigned int uiValue;
};

// src: PC_PDB_2019 (BSSystemFileStreamer::AsyncParams)
struct AsyncParams
{
    AsyncParams() : pEventFlag(0), uiRead(0), uiPriority(0), uiSignalsToWait(0), bCache(false) {}

    BSEventFlag* pEventFlag;           // 0x00
    unsigned __int64 uiRead;           // 0x08
    AtomicUInt kSignal;                // 0x10
    unsigned int uiPriority;           // 0x14
    unsigned int uiSignalsToWait;      // 0x18
    bool bCache;                       // 0x1c
};

// src: PC_PDB_2019 (BSSystemFileStreamer::ID)
struct ID
{
    ID(const ID& arRhs) : uiID(arRhs.uiID) {}
    ~ID();

    unsigned int uiID;
};
}

namespace BSResource
{
// src: PC_PDB_2019 (BSResource::StreamBase): the top bits of the flags count references
class StreamBase
{
public:
    StreamBase(const StreamBase& arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & 1) {}
    virtual ~StreamBase();

    void IncRef()
    {
        unsigned int uiOld = uiFlags;
        unsigned int uiExpected;
        do
        {
            uiExpected = uiOld;
            uiOld = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiExpected + 0x1000, uiExpected);
        } while (uiOld != uiExpected);
    }

    unsigned int uiTotalSize;   // 0x08
    unsigned int uiFlags;       // 0x0c
};

// src: PC_PDB_2019 (BSResource::AsyncStream)
class AsyncStream : public StreamBase
{
public:
    struct PacketAlignedBuffer;

    AsyncStream(const AsyncStream& arRhs) : StreamBase(arRhs), uiMinPacketSize(arRhs.uiMinPacketSize) {}
    virtual ~AsyncStream();

    unsigned int uiMinPacketSize;   // 0x10
};

namespace
{
// The asynchronous reads of a loose file.
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        FunctorType() : uiTransferred(0) {}
        virtual void Execute();

        unsigned __int64 uiTransferred;   // 0x30
    };

    // A new reader of the same file: shares only the path id.
    explicit LooseFileAsyncBase(const LooseFileAsyncBase* apOther)
        : PathID(apOther->PathID), pCurrentBuffer(0), bUseStreamer(false)
    {
    }

    FunctorType Functor;                                  // 0x00
    BSSystemFileStreamer::AsyncParams Params;             // 0x38
    BSSystemFileStreamer::ID PathID;                      // 0x58
    AsyncStream::PacketAlignedBuffer* pCurrentBuffer;     // 0x60
    bool bUseStreamer;                                    // 0x68
};

// A second reader of an open asynchronous loose-file stream; keeps the stream it came from alive.
class LooseFileAsyncChild : public LooseFileAsyncBase, public AsyncStream
{
public:
    LooseFileAsyncChild(const LooseFileAsyncChild& arRhs);
    virtual ~LooseFileAsyncChild();

    AsyncStream* pParent;   // 0x88
};

LooseFileAsyncChild::LooseFileAsyncChild(const LooseFileAsyncChild& arRhs)
    : LooseFileAsyncBase(&arRhs), AsyncStream(arRhs), pParent(arRhs.pParent)
{
    if (arRhs.pParent)
        arRhs.pParent->IncRef();
}
}
}
}   // namespace f4m_141b85140

// @f4 0x141b85220
namespace f4m_141b85220 {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source);

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019, symbol map
class BSSystemFile
{
public:
    BSSystemFile();

private:
    HANDLE fileHandle;
    void* fileState;
};

// src: RTTI, base and loose-file completion dispatch tables
struct AsyncFunctorDispatch;
extern "C" const AsyncFunctorDispatch DAT_142e0f590;
extern "C" const AsyncFunctorDispatch DAT_142e13b00;

// src: RTTI
class BSSystemFileAsyncFunctor
{
public:
    void InitializeCompletion()
    {
        completionDispatch = &DAT_142e0f590;
        result = 0;
        memset(&overlapped, 0, sizeof(overlapped));
        completionEvent = 0;
    }

protected:
    const AsyncFunctorDispatch* completionDispatch;

private:
    volatile unsigned int result; // src: reasoned from asynchronous completion and waiting
    OVERLAPPED overlapped;
    HANDLE completionEvent;
};

namespace BSResource
{
// src: PC_PDB_2019, class layout
class Location
{
public:
    virtual ~Location();
    virtual void Mount();
    virtual void Unmount();
    virtual void CreateStream();
    virtual void CreateAsyncStream();
    virtual void TraversePrefix();
    virtual void GetInfo();
    virtual void GetName();
    virtual void GetNameForFile();
    virtual void DeleteFile();
    virtual void RenameFile();
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;

private:
    bool bMounted;
};

// src: RTTI, async stream and loose-file stream dispatch tables
struct StreamDispatch;
extern "C" const StreamDispatch DAT_142e13668;
extern "C" const StreamDispatch DAT_142e13b88;

// src: RTTI and stream size and access fields
class AsyncStream
{
protected:
    void Initialize(bool writable, Location* location)
    {
        flags = writable ? 1u : 0u;
        dispatch = &DAT_142e13668;
        minimumAsyncPacketSize = location->DoGetMinimumAsyncPacketSize();
    }

    const StreamDispatch* dispatch;
    unsigned int totalSize;
    unsigned int flags;
    unsigned int minimumAsyncPacketSize;
};

namespace
{
// src: RTTI
struct LooseFileStreamBase
{
    LooseFileStreamBase(const BSFixedString& prefix, const BSFixedString& directory, const BSFixedString& filename)
        : prefix(prefix), directory(directory), filename(filename), file(), fileIndex(-1)
    {}

    BSFixedString prefix;
    BSFixedString directory;
    BSFixedString filename;
    BSSystemFile file;
    int fileIndex;
};

// src: RTTI
struct LooseFileAsyncBase
{
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        void Initialize()
        {
            InitializeCompletion();
            completionDispatch = &DAT_142e13b00;
        }
    };

#pragma pack(push, 4)
    struct TransferProgress
    {
        uint64_t transferredBytes;
    };
#pragma pack(pop)

    void InitializeRequests(const int& fileIndex)
    {
        pendingRequest = 0;
        requestBuffer = 0;
        requestSize = 0;
        progress.transferredBytes = 0;
        pending = false;
        requestFileIndex = fileIndex;
    }

    FunctorType completionFunctor;
    void* pendingRequest;
    void* requestBuffer;
    unsigned int requestSize;
    TransferProgress progress;
    bool pending;
    int requestFileIndex;
    struct RequestCancellation
    {
        void Reset()
        {
            context = 0;
            requested = false;
        }

        void* context;
        bool requested;
    };

    RequestCancellation cancellation;
};

class LooseFileAsyncStream : public AsyncStream, private LooseFileStreamBase, private LooseFileAsyncBase
{
public:
    LooseFileAsyncStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
        const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable, Location* apLocation);

private:
    unsigned int streamOffset;
};

// src: PC_PDB_2019 0x141b85220
LooseFileAsyncStream::LooseFileAsyncStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
    const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable, Location* apLocation)
    : LooseFileStreamBase(aPrefix, aDirName, aFileName)
{
    completionFunctor.Initialize();
    InitializeRequests(fileIndex);
    const unsigned int size = auiTotalSize;
    cancellation.Reset();
    totalSize = size;
    Initialize(abWritable, apLocation);
    streamOffset = 0;
    dispatch = &DAT_142e13b88;
}
}
}
}   // namespace f4m_141b85220

// @f4 0x141b85350
namespace f4m_141b85350 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs) throw();
    ~BSFixedString();
    void* pData;
};

class BSSystemFile
{
public:
    BSSystemFile() throw();
    ~BSSystemFile();
    uint64_t hFile;
    uint32_t uiFlags;
};

namespace BSResource
{
    class Location;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual int DoClone(StreamBase*& arOut) const = 0;
        StreamBase(const StreamBase& arRhs) : uiTotalSize(arRhs.uiTotalSize), uiFlags(arRhs.uiFlags & 1) {}
        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    namespace
    {
        // The file's identity: its names and the open handle.
        struct LooseFileData
        {
            LooseFileData(const LooseFileData& arRhs) : Prefix(arRhs.Prefix), Name(arRhs.Name), Extension(arRhs.Extension), uiOffset(arRhs.uiOffset) {}
            BSFixedString Prefix;
            BSFixedString Name;
            BSFixedString Extension;
            BSSystemFile File;
            uint32_t uiOffset;
        };

        class LooseFileStream : public LooseFileData, public StreamBase
        {
        public:
            LooseFileStream(const LooseFileStream& arRhs);
            virtual ~LooseFileStream();
            virtual int DoClone(StreamBase*& arOut) const;

            uint64_t uiStart;
            uint64_t uiSize;
            void* pBuffer;
            uint64_t uiPos;
        };

// src: PC_PDB_2019 0x141b85350
        LooseFileStream::LooseFileStream(const LooseFileStream& arRhs) : LooseFileData(arRhs), StreamBase(arRhs), uiStart(arRhs.uiStart), uiSize(arRhs.uiSize), pBuffer(0), uiPos(0) {}
    }
}
}   // namespace f4m_141b85350

// @f4 0x141b854c0
namespace f4m_141b854c0 {
extern "C" void FUN_141b41d70(void* dst, void* src);
extern "C" void FUN_141b473a0(void* dst);

struct Cls_141b854c0 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" Cls_141b854c0* FUN_141b854c0(Cls_141b854c0* self, Cls_141b854c0* other)
{
    uint8_t* d = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(other);
    FUN_141b41d70(d, s);
    FUN_141b41d70(d + 8, s + 8);
    FUN_141b41d70(d + 0x10, s + 0x10);
    FUN_141b473a0(d + 0x18);
    self->unk28 = other->unk28;
    return self;
}
}   // namespace f4m_141b854c0

// @f4 0x141b85510
namespace f4m_141b85510 {
extern "C" void FUN_141b41d70(void* self, void* src);
extern "C" void FUN_141b473a0(void* self);

struct Cls_141b85510 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" Cls_141b85510* FUN_141b85510(Cls_141b85510* self, void* a2, void* a3, void* a4)
{
    FUN_141b41d70(self, a2);
    FUN_141b41d70(&self->unk08, a3);
    FUN_141b41d70(&self->unk10, a4);
    FUN_141b473a0(&self->unk18);
    self->unk28 = 0xFFFFFFFFU;
    return self;
}
}   // namespace f4m_141b85510

// @f4 0x141b85570
namespace f4m_141b85570 {
struct PathString;

struct LooseFileInfo {
    char path[0x104];
    uint32_t field104;
    void* firstSlot;
    void* secondSlot;
};

const char* FUN_141b41fe0(const PathString* source);
uint32_t FUN_141b42170(const PathString* source);
void FUN_141b87af0(void* target, char* tail, void** first, void** second);

LooseFileInfo* FUN_141b85570(LooseFileInfo* self, const PathString* source, void* target)
{
    self->firstSlot = target;
    self->secondSlot = target;
    strcpy_s(self->path, sizeof(self->path), FUN_141b41fe0(source));
    size_t length = FUN_141b42170(source);
    FUN_141b87af0(target, self->path + length, &self->firstSlot, &self->secondSlot);
    return self;
}
}   // namespace f4m_141b85570

// @f4 0x141b85600
namespace f4m_141b85600 {
uint64_t FUN_141b87af0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b85600(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = arg2;
    FUN_141b87af0(arg2, arg1, arg1 + 0x108, arg1 + 0x110);
    return arg1;
}
}   // namespace f4m_141b85600

// @f4 0x141b85680
namespace f4m_141b85680 {
void FUN_141b48800(void*);
void FUN_141b86b10(void*);

void FUN_141b85680(void* apArg1)
{
    FUN_141b86b10(apArg1);
    FUN_141b48800(apArg1);
}
}   // namespace f4m_141b85680

// @f4 0x141b856b0
namespace f4m_141b856b0 {
struct Member38
{
	char data[0x20];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
	Member58 k58;
};
void FUN_141b48800(void* apThis);
void FUN_141b48720(void* apThis);
extern void* DAT_142e13b00[];
void FUN_141b47090(Object* apThis);

void FUN_141b856b0(Object* apThis)
{
	FUN_141b48800(&apThis->k58);
	FUN_141b48720(&apThis->k38);
	apThis->pVtable = DAT_142e13b00;
	FUN_141b47090(apThis);
}
}   // namespace f4m_141b856b0

// @f4 0x141b856f0
namespace f4m_141b856f0 {
// src: PC_PDB_2019
class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor() throw();

private:
    void* operation;
    void* completionEvent;
    void* buffer;
    uint64_t offset;
    uint64_t size;
    uint64_t bytesTransferred;
};

// src: PC_PDB_2019
namespace BSSystemFileStreamer
{
struct AsyncParams
{
    void Wait() const volatile throw();

    ~AsyncParams() throw()
    {
        Wait();
    }

    void* request;
    void* eventFlag;
    uint64_t offset;
    uint64_t size;
};

struct ID
{
    ~ID() throw();

    uint64_t fileKey;
    uint64_t directoryKey;
    const char* path;
};
}

// src: RTTI
namespace BSResource
{
class StreamBase
{
public:
    virtual ~StreamBase() throw() {}

    // src: reference count occupies the upper bits of the stream flags
    void DecRef() throw()
    {
        const long refCountStep = 0x1000;
        const unsigned long refCountMask = 0xfffff000;
        long previous = flags;
        long expected;
        long remaining;
        do {
            expected = previous;
            remaining = previous - refCountStep;
            previous = _InterlockedCompareExchange(&flags, remaining, expected);
        } while (previous != expected);

        if ((remaining & refCountMask) == 0)
            delete this;
    }

private:
    uint32_t totalSize;
    long flags;
};

class AsyncStream : public StreamBase
{
public:
    virtual ~AsyncStream() throw() {}

private:
    void* location;
};

namespace
{
// src: the leading dispatch slot in a polymorphic object
struct VirtualDispatch
{
    const void* const* vtable;
};

extern "C" const void* const DAT_142e13b18; // src: RTTI, LooseFileAsyncChild
extern "C" const void* const DAT_142e13b00; // src: RTTI, FunctorType

struct LooseFileAsyncBase
{
    ~LooseFileAsyncBase() throw() {}

    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        virtual ~FunctorType() throw()
        {
            reinterpret_cast<VirtualDispatch*>(this)->vtable = &DAT_142e13b00;
        }
    };

    FunctorType functor;
    BSSystemFileStreamer::AsyncParams asyncParams;
    BSSystemFileStreamer::ID fileID;
};

class LooseFileAsyncChild : public LooseFileAsyncBase, public AsyncStream
{
public:
    virtual ~LooseFileAsyncChild() throw();

private:
    AsyncStream* parentStream;
};

// src: PC_PDB_2019 0x141b856f0
LooseFileAsyncChild::~LooseFileAsyncChild() throw()
{
    reinterpret_cast<VirtualDispatch*>(this)->vtable = &DAT_142e13b18;
    if (parentStream)
        parentStream->DecRef();
}
}
}
}   // namespace f4m_141b856f0

// @f4 0x141b85780
namespace f4m_141b85780 {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString() throw();

    BSStringPool::Entry* pData;   // 0x0
};

class BSSystemFile
{
public:
    BSSystemFile() throw();
    ~BSSystemFile() throw();
    BSSystemFile& operator=(BSSystemFile&& arFile) throw();

    unsigned char pad00[0x10];
};

class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor() throw();

    unsigned char pad08[0x30];
};

class BSSystemFileStreamer
{
public:
    class ID
    {
    public:
        ~ID() throw();

        unsigned int uiID;
        unsigned int pad04;
    };

    class AsyncParams
    {
    public:
        ~AsyncParams() { Wait(); }
        void Wait() const volatile throw();

        unsigned char pad00[0x20];
    };
};

namespace BSResource
{
class StreamBase
{
public:
    virtual ~StreamBase() {}

    unsigned int uiTotalSize;
    unsigned int uiFlags;
};

class AsyncStream : public StreamBase
{
public:
    virtual ~AsyncStream() {}
};

namespace
{
class LooseFileAsyncBase
{
public:
    class FunctorType : public BSSystemFileAsyncFunctor
    {
    public:
        virtual ~FunctorType() throw() {}
    };

    ~LooseFileAsyncBase()
    {
        kFile = BSSystemFile();
    }

    void* pLocation;                          // 0x10
    BSFixedString kPrefix;                    // 0x18
    BSFixedString kBaseName;                  // 0x20
    BSFixedString kFullName;                  // 0x28
    BSSystemFile kFile;                       // 0x30
    BSSystemFileStreamer::ID kFileID;         // 0x40
};

// src: reasoned layout; the request members are destroyed after the stream base and before LooseFileAsyncBase,
// so they sit in a base declared between the two (name not in the facts)
class LooseFileAsyncRequest
{
public:
    LooseFileAsyncBase::FunctorType kFunctor;     // 0x48
    BSSystemFileStreamer::AsyncParams kParams;    // 0x80
    BSSystemFileStreamer::ID kRequestID;          // 0xa0
};

class LooseFileAsyncStream : public LooseFileAsyncBase, public LooseFileAsyncRequest, public AsyncStream
{
public:
    virtual ~LooseFileAsyncStream();
};

// src: PC_PDB_2019 0x141b85780
LooseFileAsyncStream::~LooseFileAsyncStream()
{
}
}
}
}   // namespace f4m_141b85780

// @f4 0x141b85950
namespace f4m_141b85950 {
// mov qword ptr [rcx + 0x30], r8. // src: reasoned name

void FUN_141b85950(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x30) = a3;
}
}   // namespace f4m_141b85950

// @f4 0x141b85960
namespace f4m_141b85960 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_141b85960(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_141b85960

// @f4 0x141b85970
namespace f4m_141b85970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b48800(void*);
void FUN_141b86b10(void*, int);

void* FUN_141b85970(void* apArg1, int apArg2)
{
    FUN_141b86b10(apArg1, apArg2);
    FUN_141b48800(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b85970

// @f4 0x141b859d0
namespace f4m_141b859d0 {
extern const void* const DAT_142e13b00[];
void FUN_141b47090(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSResourceLooseFileAsyncBaseFunctorType; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceLooseFileAsyncBaseFunctorType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e13b00;
    FUN_141b47090(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141b859d0

// @f4 0x141b85a30
namespace f4m_141b85a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b856f0(void*, int);

void* FUN_141b85a30(void* apArg1, int apArg2)
{
    FUN_141b856f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b85a30

// @f4 0x141b85a90
namespace f4m_141b85a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b85780(void*, int);

void* FUN_141b85a90(void* apArg1, int apArg2)
{
    FUN_141b85780(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b85a90

// @f4 0x141b85af0
namespace f4m_141b85af0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b85830(void*, int);

void* FUN_141b85af0(void* apArg1, int apArg2)
{
    FUN_141b85830(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b85af0

// @f4 0x141b85b80
namespace f4m_141b85b80 {
struct Localm18;
struct Object;

struct Localm18
{
	char pad00[0x10];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

unsigned __int64 FUN_141b473a0(void*);
void FUN_141b47470(void*, unsigned __int64);
void FUN_141b46fa0(void*);

void FUN_141b85b80(Object* apThis)
{
	Localm18 kLocalm18;
	unsigned __int64 r0 = FUN_141b473a0(&kLocalm18);
	FUN_141b47470(&apThis->k18, r0);
	FUN_141b46fa0(&kLocalm18);
}
}   // namespace f4m_141b85b80

// @f4 0x141b85cd0
namespace f4m_141b85cd0 {
extern "C" {
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
    extern __declspec(thread) int DAT_146a8c9c0;

    void FUN_141b86b10(void* pBuffer);
    void FUN_141b48800(void* pBuffer);
    bool FUN_141b8f060(void* pBuffer);
    void FUN_141b8eff0(void* pBuffer);
    void FUN_141b0f450(void* cbuffer, unsigned* uiinitFence);
    void FUN_141b0f2e0(void* cbuffer, void* pBuffer, bool bAligned);
}

struct LooseFileStream {
    char pad00[0x58];
    void* pBuffer;
};

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
};

// BSResource::LooseFileStream::DestroyBuffer  // src: PC_PDB_2019 0x141b85cd0
void FUN_141b85cd0(LooseFileStream* arStream)
{
    if (arStream->pBuffer != nullptr)
    {
        AllocationTagScope scope(11);

        void* pBuffer = arStream->pBuffer;
        FUN_141b86b10(pBuffer);
        FUN_141b48800(pBuffer);

        if (FUN_141b8f060(arStream->pBuffer))
        {
            FUN_141b8eff0(arStream->pBuffer);
        }
        else
        {
            void* block = arStream->pBuffer;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, block, false);
        }

        arStream->pBuffer = nullptr;
        DAT_146a8c9c0 = scope.saved;
    }
}
}   // namespace f4m_141b85cd0

// @f4 0x141b85da0
namespace f4m_141b85da0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

void* FUN_141b84a00(void* memory, void* source);
void FUN_141af8f30(void* target, void* object);

void FUN_141b85da0(void* source, void* target)
{
    ContextSave context(9);
    void* object = HeapAllocate(0x90);
    if (object) {
        object = FUN_141b84a00(object, source);
    }
    FUN_141af8f30(target, object);
    context.Restore();
}
}   // namespace f4m_141b85da0

// @f4 0x141b85e50
namespace f4m_141b85e50 {
// BSResource::`anonymous namespace'::LooseFileStream::DoClone
// src: PC_PDB_2019 0x141b85e50
extern __declspec(thread) unsigned int DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope_141b85e50
{
    MemoryContextScope_141b85e50(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope_141b85e50() { DAT_146a8c9c0 = previous; }
    unsigned int previous;
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

extern char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apPtr) throw();
    T* pPtr;
};

namespace BSResource {

class Stream
{
public:
    virtual ~Stream();
};

namespace {

class LooseFileStream : public Stream
{
public:
    LooseFileStream* FUN_141b85350(const LooseFileStream& arOther) throw(); // copy constructor
    virtual void DoClone(BSTSmartPointer<Stream>& arspStream) const;
    char pad08[0x58];
};

void LooseFileStream::DoClone(BSTSmartPointer<Stream>& arspStream) const
{
    MemoryContextScope_141b85e50 scope(9);
    void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(LooseFileStream), 0, false);
    LooseFileStream* pClone = pMemory ? ((LooseFileStream*)pMemory)->FUN_141b85350(*this) : NULL;
    arspStream = pClone;
}

}
}
}   // namespace f4m_141b85e50

// @f4 0x141b85f00
namespace f4m_141b85f00 {
struct ResourceHandle
{
    uint32_t state;
    uint64_t handle;
};

struct SharedResource
{
    void* dispatch;
    void* owner;
    void* manager;
    uint64_t resourceId;
    uint64_t loadState;
    void* callback;
    ResourceHandle resource;
    uint8_t resourceState[0x78];
    long references;

    void FUN_141b85f00();
};

ResourceHandle* FUN_141b473a0(ResourceHandle* handle);
ResourceHandle* FUN_141b47470(ResourceHandle* destination, ResourceHandle* source);
void FUN_141b46fa0(ResourceHandle* handle);

void SharedResource::FUN_141b85f00()
{
    if (!_InterlockedDecrement(&references))
    {
        ResourceHandle empty;
        FUN_141b47470(&resource, FUN_141b473a0(&empty));
        FUN_141b46fa0(&empty);
    }
}
}   // namespace f4m_141b85f00

// @f4 0x141b85f40
namespace f4m_141b85f40 {
extern "C" void FUN_141b85cd0(void* self);
extern "C" void* FUN_141b473a0(void* self);
extern "C" void FUN_141b47470(void* self, void* other);
extern "C" void FUN_141b46fa0(void* self);

extern "C" void FUN_141b85f40(void* self)
{
    FUN_141b85cd0(self);
    uint8_t tmp[0x10];
    void* result = FUN_141b473a0(tmp);
    FUN_141b47470(reinterpret_cast<uint8_t*>(self) + 0x28, result);
    FUN_141b46fa0(tmp);
}
}   // namespace f4m_141b85f40

// @f4 0x141b85f80
namespace f4m_141b85f80 {
__int64 FUN_141b41fe0(__int64);
__int64 FUN_141b83dd0(__int64, __int64, __int64, __int64, __int64, unsigned char);

__int64 FUN_141b85f80(__int64 obj, __int64 value)
{
    __int64 value6;
    unsigned int value2 = *(int*)((char*)obj + 0xc);
    __int64 value3 = FUN_141b41fe0(obj + 32);
    __int64 value4 = FUN_141b41fe0(obj + 24);
    __int64 value5 = (__int64)&value6;
    unsigned char flag = (unsigned char)((unsigned char)value2 & 1);
    __int64 value7 = *(__int64*)((char*)obj + 0x48);
    return FUN_141b83dd0(value7, value4, value3, value, value5, flag);
}
}   // namespace f4m_141b85f80

// @f4 0x141b85ff0
namespace f4m_141b85ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_141b86c10(void*);

void FUN_141b85ff0(Object* apArg1)
{
    FUN_141b86c10(&apArg1->m18);
}
}   // namespace f4m_141b85ff0
