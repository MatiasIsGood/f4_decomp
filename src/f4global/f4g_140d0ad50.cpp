#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// src: PC_PDB_2019 0x140d0ad50 (function name and the parameter and local compressedBuffer names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and parameter names, layouts and template
// arguments of the stand-in types; the template parameter name BufferSize and the cursor and size locals'
// names are ours)

// src: PDB 1.10.155 (enumeration, the enumerators)
enum SIZE_TYPE
{
    SIZE_CHAR = 0,
    SIZE_SHORT = 1,
    SIZE_INT = 2,
    SIZE_COUNT = 3
};

// src: PDB 1.10.155 (enumeration)
enum ENUM_FORM_ID
{
};

// src: PC_PDB_2019 0x140cd9e20 (the function and its parameter)
SIZE_TYPE GetSizeTypeForSize(unsigned int aiSize);
// src: PC_PDB_2019 0x140cd9e40 (the function and its parameter)
unsigned int GetSizeTypeSize(SIZE_TYPE aeSizeType);
// src: PC_PDB_2019 0x140cd9ed0 (the function and its parameters)
void SaveGameSizeToBuffer(char* apBuffer, unsigned int aiSize, SIZE_TYPE aeSizeType);

// src: PDB 1.10.155 (the class, the destructor and virtual slots 1 to 3, the size, 0x8)
class IMemoryStoreBase
{
public:
    IMemoryStoreBase();

    virtual ~IMemoryStoreBase();
    virtual unsigned __int64 Size(const void* apMem) const = 0;
    virtual void GetMemoryStats(struct MemoryStats* apStats) = 0;
    virtual bool ContainsBlockImpl(const void* apMem) const = 0;
};

// src: PDB 1.10.155 (the base, the destructor and virtual slots 4 to 6, the size, 0x8)
class IMemoryStore : public IMemoryStoreBase
{
public:
    IMemoryStore();

    virtual ~IMemoryStore();
    virtual void* AllocateAlignImpl(unsigned __int64 aSize, unsigned int aAlignment) = 0;
    virtual void DeallocateAlignImpl(void*& apMem) = 0;
    virtual void* TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
};

// src: PDB 1.10.155 (the base, the destructor and its overrides, Allocate and Deallocate with their parameters,
// the static members, members at their offsets, the size, 0x90)
class ScrapHeap : public IMemoryStore
{
public:
    struct Block;
    struct FreeBlock;
    struct FreeTreeNode;

    ScrapHeap(unsigned __int64 aReserveSize, unsigned __int64 aMinCommit);

    virtual ~ScrapHeap();
    virtual unsigned __int64 Size(const void* apMem) const;
    virtual void GetMemoryStats(struct MemoryStats* apStats);
    virtual bool ContainsBlockImpl(const void* apBlock) const;
    virtual void* AllocateAlignImpl(unsigned __int64 aSize, unsigned int aAlignment);
    virtual void DeallocateAlignImpl(void*& apBlock);

    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
    void Deallocate(void* apMem);

    static const unsigned __int64 BlockAlignC;
    static const unsigned __int64 BlockMinSizeC;
    static const unsigned __int64 MaxSmallBlockSizeC;
    static const unsigned __int64 MaxSmallBlockC;
    static const unsigned __int64 PhysPageSizeC;

    ScrapHeap::FreeBlock* pSmallBlockA[6];   // 08
    ScrapHeap::FreeTreeNode* pFreeList;       // 38
    ScrapHeap::Block* pLastBlock;             // 40
    void* pBaseAddress;                       // 48
    char* pEndAddress;                        // 50
    char* pCommitEnd;                         // 58
    unsigned __int64 ReserveSize;             // 60
    unsigned __int64 MinCommit;               // 68
    unsigned __int64 TotalAllocated;          // 70
    unsigned int KeepPagesRequest;            // 78
    unsigned int TotalFreeBlocks;             // 7c
    unsigned int FreeSmallBlocks;             // 80
    unsigned int TotalAllocatedBlocks;        // 84
    unsigned int PMPBarrier;                  // 88
};

namespace BGSSaveLoadUtilities
{
    // src: PC_PDB_2019 0x140cff640 (the function and its parameters)
    unsigned int CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer,
                                unsigned int auiOutputBufferSize);

    // src: PDB 1.10.155 (the class template, the constructor, the destructor, the conversion and their
    // parameters, members at their offsets, the size, 0x1008 at 4096)
    template <unsigned int BufferSize>
    class ScrapBuffer
    {
    public:
        ScrapBuffer(unsigned int auiSize)
        {
            if (auiSize > BufferSize)
                pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 8));
            else
                pBuffer = InternalBuffer;
        }
        ~ScrapBuffer()
        {
            if (pBuffer != InternalBuffer)
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
        }

        operator char*() { return pBuffer; }

        char InternalBuffer[BufferSize];   // 00
        char* pBuffer;                       // 1000 at 4096
    };
}

// src: PDB 1.10.155 (the struct, the constructor, SetFormType and SetSizeType with their parameters, the
// other methods, the member, the size, 0x1)
struct BGSSaveLoadFormInfo
{
    BGSSaveLoadFormInfo();

    ENUM_FORM_ID GetFormType();
    void SetFormType(ENUM_FORM_ID aeFormType);
    SIZE_TYPE GetSizeType() const;
    void SetSizeType(SIZE_TYPE aeSizeType)
    {
        cData &= 0x3F;
        cData |= static_cast<unsigned char>(aeSizeType << 6);
    }
    static void InitSaveGameFormTypes();

    unsigned char cData;   // 00
};

// src: PDB 1.10.155 (the class, the constructor, AllocateBuffer and the other methods with their parameters,
// the member, the size, 0x8)
class BGSSaveLoadBuffer
{
public:
    BGSSaveLoadBuffer();

    void CopyBuffer(const char* apBuffer, unsigned int auiSize);
    void AllocateBuffer(unsigned int auiSize);
    void DeleteBuffer();
    void ReleaseBuffer();
    bool QEmpty() const;

    char* pBuffer;   // 00
};

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (the class, the member, the size, 0x8)
class BGSUnloadedFormBuffer
{
public:
    void Initialize(BGSSaveFormBuffer* apBuffer);
    void Initialize(char* apBuffer, unsigned int auiBufferSize, ENUM_FORM_ID aeFormType, unsigned char aucVersion);

    BGSSaveLoadBuffer Buffer;   // 00
};

void BGSUnloadedFormBuffer::Initialize(char* apBuffer, unsigned int auiBufferSize, ENUM_FORM_ID aeFormType,
                                       unsigned char aucVersion)
{
    SIZE_TYPE eSizeType = GetSizeTypeForSize(auiBufferSize);
    unsigned int uiSizeTypeSize = GetSizeTypeSize(eSizeType);
    BGSSaveLoadUtilities::ScrapBuffer<4096> compressedBuffer(auiBufferSize);
    unsigned int uiCompressedSize =
        BGSSaveLoadUtilities::CompressBuffer(apBuffer, auiBufferSize, compressedBuffer, auiBufferSize);
    unsigned int uiDataSize = uiCompressedSize ? uiCompressedSize : auiBufferSize;

    Buffer.AllocateBuffer(2 * uiSizeTypeSize + 2 + uiDataSize);

    char* pBufferCursor = Buffer.pBuffer;
    // Saved form header: form info byte (form type + size type), then the form version byte.
    struct Header { BGSSaveLoadFormInfo kInfo; unsigned char ucVersion; };
    Header* pHeader = reinterpret_cast<Header*>(pBufferCursor);
    pHeader->ucVersion = aucVersion;
    pHeader->kInfo.SetSizeType(eSizeType);
    pHeader->kInfo.SetFormType(aeFormType);
    pBufferCursor += 2;
    SaveGameSizeToBuffer(pBufferCursor, uiDataSize, eSizeType);
    pBufferCursor += uiSizeTypeSize;
    SaveGameSizeToBuffer(pBufferCursor, uiCompressedSize ? auiBufferSize : 0, eSizeType);
    pBufferCursor += uiSizeTypeSize;
    memcpy(pBufferCursor, uiCompressedSize ? static_cast<char*>(compressedBuffer) : apBuffer, uiDataSize);
}
