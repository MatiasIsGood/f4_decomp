// src/f4staging/f4blk_141b50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b5f200
namespace f4m_141b5f200 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// zlib's stream, as its public header declares it (zlib 1.2.7).  src: zlib.h
struct internal_state;
struct z_stream_s {
    const unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    const char* msg;
    internal_state* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};
// zlib's inflateInit_ and inflateEnd, called by placeholder (the shared symbol map does not bind them).
// src: modding community (Buffout 4 PDB names)
int FUN_141b58820(z_stream_s* strm, const char* version, int stream_size);
int FUN_141b586a0(z_stream_s* strm);

// A stream of bytes.  src: PC_PDB_2019 (class name); virtual order src: reasoned
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    // src: PC_PDB_2019 (bound name of the override)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
    // Reads bytes and moves the position on.  src: reasoned
    unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }
    unsigned __int64 uiAbsoluteCurrentPos;   // +08
};
class Archive;
// A file inside an archive.  src: PC_PDB_2019 (class name); layout src: reasoned
class ArchiveFile : public NiBinaryStream {
protected:
    // src: PC_PDB_2019 (bound name)
    ArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
    uint8_t pad10[0x1b0];
};
// The largest read buffer.  src: reasoned
extern unsigned __int64 DAT_145c051d0;
// A block from the game's heap.  src: reasoned
inline void* HeapAllocate(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
// A zlib stream with its inflate state in the same block.  src: reasoned
struct ArchiveInflateStream {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    z_stream_s kStream;
    uint8_t kState[0x1be8];
};

// A compressed file inside an archive.  src: PC_PDB_2019 (class name, field names and types)
class CompressedArchiveFile : public ArchiveFile {
protected:
    // src: PC_PDB_2019 (bound name)
    CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
private:
    // src: PC_PDB_2019 (bound name)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    void* pZStream;                              // +1C0
    char* pUncompressedBuffer;                   // +1C8
    unsigned __int64 uiUncompressedFileSize;     // +1D0
    unsigned __int64 uiUncompressedBufferSize;   // +1D8
    unsigned __int64 uiUncompressedBufferPos;    // +1E0
    unsigned __int64 uiUncompressedBufferReadSize;   // +1E8
};

// Reads the uncompressed size, starts an inflate stream and makes the read buffer; frees the stream when zlib
// refuses it.  src: PC_PDB_2019 0x141b5f200
CompressedArchiveFile::CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset,
    unsigned __int64 auiSize, unsigned __int64 auiFlags) : ArchiveFile(apName, apArchive, aiOffset, auiSize, auiFlags),
    pZStream(0), pUncompressedBuffer(0), uiUncompressedFileSize(0), uiUncompressedBufferSize(0),
    uiUncompressedBufferPos(0), uiUncompressedBufferReadSize(0)
{
    Read(&uiUncompressedFileSize, 8);
    ArchiveInflateStream* pBlock = new ArchiveInflateStream;
    pZStream = &pBlock->kStream;
    static_cast<z_stream_s*>(pZStream)->zalloc = 0;
    static_cast<z_stream_s*>(pZStream)->zfree = 0;
    static_cast<z_stream_s*>(pZStream)->opaque = 0;
    static_cast<z_stream_s*>(pZStream)->avail_in = 0;
    static_cast<z_stream_s*>(pZStream)->next_in = 0;
    static_cast<z_stream_s*>(pZStream)->state = reinterpret_cast<internal_state*>(pBlock->kState);
    if (FUN_141b58820(static_cast<z_stream_s*>(pZStream), "1.2.7", sizeof(z_stream_s)) != 0) {
        FUN_141b586a0(static_cast<z_stream_s*>(pZStream));
        delete static_cast<ArchiveInflateStream*>(pZStream);
        pZStream = 0;
    } else {
        unsigned __int64 uiSize = uiUncompressedFileSize;
        uiUncompressedBufferSize = uiSize < DAT_145c051d0 ? uiSize : DAT_145c051d0;
        pUncompressedBuffer = static_cast<char*>(HeapAllocate(uiUncompressedBufferSize));
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
    }
}
}   // namespace f4m_141b5f200
