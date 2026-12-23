// src/f4staging/f4blk_141b80000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b85410
namespace f4m_141b85410 {
// Source: disassembly of 0x141b85410 (and the sibling constructors 0x141b85350, 0x141b85510) + PDB class layouts
// (LooseFileStream, LooseFileStreamBase, Stream, StreamBase, BSSystemFile, BSSystemFileStreamer::ID) and PDB function
// facts (parameter names); callee names from the symbol map.

// src: Windows SDK _FILETIME (two 32-bit halves)
struct _FILETIME {
    unsigned long dwLowDateTime;    // 0x0
    unsigned long dwHighDateTime;   // 0x4
};

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet); methods by
// their symbol-map names
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 BSSystemFile (16 bytes)
class BSSystemFile {
public:
    BSSystemFile();
    ~BSSystemFile();

    uint32_t uiFlags;   // 0x0
    void* hFile;        // 0x8
};

namespace BSSystemFileStreamer {
// src: PC_PDB_2019 BSSystemFileStreamer::ID (4 bytes)
struct ID {
    // src: reasoned (a new ID is invalid)
    ID() : uiID(0xFFFFFFFF) {}

    uint32_t uiID;   // 0x0
};
}

namespace BSResource {
class Location;

// src: PC_PDB_2019 BSResource::StreamBase (16 bytes, vtable)
class StreamBase {
public:
    // src: reasoned (size and the writable flag)
    StreamBase(unsigned int auiTotalSize, bool abWritable) : uiTotalSize(auiTotalSize), uiFlags(abWritable ? 1 : 0) {}
    virtual ~StreamBase();

    unsigned int uiTotalSize;   // 0x08
    unsigned int uiFlags;       // 0x0c
};

// src: PC_PDB_2019 BSResource::Stream (16 bytes, base StreamBase)
class Stream : public StreamBase {
public:
    Stream(unsigned int auiTotalSize, bool abWritable) : StreamBase(auiTotalSize, abWritable) {}   // src: reasoned
};

namespace {
struct LooseFileSBTraits;   // src: PC_PDB_2019 type name of pBuffer
template <class Traits>
class StreamBuffer;

// src: PC_PDB_2019 BSResource::(anonymous)::LooseFileStreamBase (48 bytes); body as 0x141b85510
class LooseFileStreamBase {
public:
    LooseFileStreamBase(const BSFixedString& aPrefix, const BSFixedString& aDirName, const BSFixedString& aFileName)
        : Prefix(aPrefix), DirName(aDirName), FileName(aFileName)
    {
    }

    BSFixedString Prefix;               // 0x00
    BSFixedString DirName;              // 0x08
    BSFixedString FileName;             // 0x10
    BSSystemFile File;                  // 0x18
    BSSystemFileStreamer::ID PathID;    // 0x28
};

// src: PC_PDB_2019 BSResource::(anonymous)::LooseFileStream (96 bytes: LooseFileStreamBase at 0x10, Stream at 0)
class LooseFileStream : public LooseFileStreamBase, public Stream {
public:
    LooseFileStream(const BSFixedString& aPrefix, const BSFixedString& aDirName, const BSFixedString& aFileName,
                    unsigned int auiTotalSize, bool abWritable, Location* apLocation);

    _FILETIME ModifyTime;                       // 0x40
    Location* pLocation;                        // 0x48
    uint64_t uiFilePos;                         // 0x50
    StreamBuffer<LooseFileSBTraits>* pBuffer;   // 0x58
};

// src: PC_PDB_2019 0x141b85410 (params aPrefix, aDirName, aFileName, auiTotalSize, abWritable, apLocation)
LooseFileStream::LooseFileStream(const BSFixedString& aPrefix, const BSFixedString& aDirName,
                                 const BSFixedString& aFileName, unsigned int auiTotalSize, bool abWritable,
                                 Location* apLocation)
    : LooseFileStreamBase(aPrefix, aDirName, aFileName), Stream(auiTotalSize, abWritable), pLocation(apLocation),
      uiFilePos(0), pBuffer(0)
{
    memset(&ModifyTime, 0, sizeof(ModifyTime));   // Q14: zeroed in the body after pLocation (stores keep the game's order)
}

}
}
}   // namespace f4m_141b85410

// @f4 0x141b85830
namespace f4m_141b85830 {
struct BSFixedString
{
    ~BSFixedString();
    const char* data;
};

class BSSystemFile
{
public:
    BSSystemFile();
    BSSystemFile& operator=(BSSystemFile&& aRhs);
    ~BSSystemFile();

    uint64_t uiFlags;
    void* pHandle;
};

namespace BSSystemFileStreamer
{
    struct ID
    {
        ~ID();
        uint64_t uiValue;
    };
}

namespace BSResource
{
    class StreamBase
    {
    public:
        virtual ~StreamBase() {}

        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };

    class Stream : public StreamBase
    {
    };

    namespace
    {
        struct LooseFileStreamBase
        {
            ~LooseFileStreamBase()
            {
                kFile = BSSystemFile();
            }

            BSFixedString kPrefix;
            BSFixedString kDirName;
            BSFixedString kFileName;
            BSSystemFile kFile;
            BSSystemFileStreamer::ID kStreamID;
        };

        class LooseFileStream : public LooseFileStreamBase, public Stream
        {
        public:
            virtual ~LooseFileStream();
            void FUN_141b85cd0();
        };

        // src: PC_PDB_2019 0x141b85830
        LooseFileStream::~LooseFileStream()
        {
            FUN_141b85cd0();
        }
    }
}
}   // namespace f4m_141b85830

// @f4 0x141b858b0
namespace f4m_141b858b0 {
// src: PC_PDB_2019 0x141b858b0
// BSResource::(anonymous namespace)::LooseFileStreamBase::~LooseFileStreamBase() (BSResource/BSResourceLooseFiles.cpp):
// closes the file by moving an empty BSSystemFile into it, then destroys the members.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    BSSystemFile();
    ~BSSystemFile();
    BSSystemFile& operator=(BSSystemFile&& arFile);

    uint32_t uiError;      // +00
    uint32_t uiMode;       // +04
    void* hFile;           // +08
};

namespace BSSystemFileStreamer
{
    // src: PC_PDB_2019 (BSSystemFileStreamer::ID)
    struct ID
    {
        ~ID();
        uint8_t ucID;
    };
}

namespace BSResource
{
    namespace
    {
        // src: PC_PDB_2019 (BSResource::LooseFileStreamBase)
        class LooseFileStreamBase
        {
        public:
            ~LooseFileStreamBase();

            BSFixedString strPrefix;            // +00
            BSFixedString strDirName;           // +08
            BSFixedString strFileName;          // +10
            BSSystemFile File;                  // +18
            BSSystemFileStreamer::ID PathID;    // +28
        };

        LooseFileStreamBase::~LooseFileStreamBase()
        {
            File = BSSystemFile();
        }
    }
}
}   // namespace f4m_141b858b0

// @f4 0x141b85bb0
namespace f4m_141b85bb0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's current memory context

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

    unsigned int uiPreviousContext;
};

enum
{
    MEMORY_CONTEXT_FILES = 0xb,
};

namespace BSSystemFileStreamer
{
    // src: PC_PDB_2019 (BSSystemFileStreamer::ID: a streamer file id, -1 when none)
    struct ID
    {
        ID() : uiID(0xffffffff) {}
        ID(const ID& arID) : uiID(arID.uiID) {}
        ~ID();
        // Returns a copy (the copy is made and destroyed after the store).
        ID operator=(const ID& arID)
        {
            uiID = arID.uiID;
            return *this;
        }

        unsigned int uiID;
    };
}

namespace BSResource
{
    namespace ReadBuffer
    {
        void* Allocate(unsigned __int64 auiSize);
    }

    // src: PC_PDB_2019 (the file whose size the stream reads)
    class LooseFile
    {
    public:
        virtual void Unknown00();
        virtual void Unknown08();
        virtual void Unknown10();
        virtual void Unknown18();
        virtual void Unknown20();
        virtual void Unknown28();
        virtual void Unknown30();
        virtual void Unknown38();
        virtual void Unknown40();
        virtual void Unknown48();
        virtual unsigned int GetSize();   // slot 10
    };

    namespace
    {
        class LooseFileStream;

        // src: PC_PDB_2019 (the read buffer of a loose file stream; its data follows it)
        struct Buffer
        {
            Buffer(LooseFileStream& arStream, unsigned int auiSize, unsigned int auiFlags);

            BSSystemFileStreamer::ID kID;   // 0x00
            void* pOwner;                   // 0x08
            void* pData10;                  // 0x10
            void* pData18;                  // 0x18
            void* pData20;                  // 0x20
            unsigned int uiSize;            // 0x28
            char* pData;                    // 0x30
            unsigned int uiMode;            // 0x38
        };

        // src: PC_PDB_2019 (LooseFileStream)
        class LooseFileStream
        {
        public:
            static void CreateBuffer(LooseFileStream& arStream);

            char cData00[0x08];
            unsigned int uiSize;                 // 0x08
            unsigned int uiFlags;                // 0x0c
            char cData10[0x28 - 0x10];
            char cOwner[0x38 - 0x28];            // 0x28
            BSSystemFileStreamer::ID kFileID;    // 0x38
            char cData3C[0x48 - 0x3c];
            LooseFile* pFile;                    // 0x48
            char cData50[0x58 - 0x50];
            Buffer* pBuffer;                     // 0x58
        };

        inline Buffer::Buffer(LooseFileStream& arStream, unsigned int auiSize, unsigned int auiFlags)
            : pOwner(arStream.cOwner), pData10(0), pData18(0), pData20(0), uiSize(auiSize),
              pData(reinterpret_cast<char*>(this) + sizeof(Buffer)), uiMode((static_cast<unsigned char>(auiFlags) & 1) * 2)
        {
        }

        // Allocates the stream's buffer: from the read buffers when the stream may use them, otherwise from the heap
        // with room for the whole file.
        // src: PC_PDB_2019 0x141b85bb0
        void LooseFileStream::CreateBuffer(LooseFileStream& arStream)
        {
            ScopedMemoryContext kContext(MEMORY_CONTEXT_FILES);
            unsigned int uiBufferSize;
            void* pMemory = 0;
            if (arStream.uiFlags & 4)
            {
                uiBufferSize = arStream.uiSize;
                pMemory = ReadBuffer::Allocate(uiBufferSize + 0x40);
            }
            if (!pMemory)
            {
                ScopedMemoryContext kHeapContext(MEMORY_CONTEXT_FILES);
                uiBufferSize = arStream.pFile->GetSize();
                const unsigned __int64 uiAllocSize = uiBufferSize + sizeof(Buffer);   // Q14: 64-bit size local, as the game keeps it
                pMemory = MemoryManager::Instance().Allocate(uiAllocSize, 0, false);
            }
            arStream.pBuffer = static_cast<Buffer*>(pMemory);
            if (pMemory)
                new (pMemory) Buffer(arStream, uiBufferSize, arStream.uiFlags);
            arStream.pBuffer->kID = arStream.kFileID;
        }
    }
}
}   // namespace f4m_141b85bb0
