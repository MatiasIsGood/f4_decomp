#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

enum MEM_CONTEXT
{
    MC_GAME_SAVELOAD = 0x58
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
    void Deallocate(void* apMem);
};

class BGSSaveLoadScrapBuffer
{
public:
    char* QBufferPtr() const { return pBuffer; }
    unsigned int QSize() const { return uiSize; }
    void AllocateBuffer(unsigned int auiSize);
    void DeleteBuffer()
    {
        pScrapHeap->Deallocate(pBuffer);
        pBuffer = 0;
        pScrapHeap = 0;
        uiSize = 0;
    }
    void SetBufferSize(unsigned int auiSize)
    {
        if (uiSize < auiSize)
        {
            if (pBuffer)
                DeleteBuffer();
            AllocateBuffer(auiSize);
        }
    }

    char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiSize;
};

class TESForm;
class BSFile;

class BGSSaveLoadFile
{
public:
    unsigned __int64 Read(void* apBuffer, unsigned __int64 aiBytes);

    char pSaveFileName[260];
    BSFile* pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;
};

namespace BGSSaveLoadUtilities
{
    bool DecompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize, bool abPartial);

    template <unsigned int BufferSize>
    class ScrapBuffer
    {
    public:
        ScrapBuffer(unsigned int auiSize)
        {
            if (auiSize > BufferSize)
            {
                // Q14: Widen the byte count before looking up the thread heap.
                const size_t size = auiSize;
                ScrapHeap* pHeap = MemoryManager::Instance().GetThreadScrapHeap();
                pBuffer = static_cast<char*>(pHeap->Allocate(size, 8));
            }
            else
                pBuffer = InternalBuffer;
        }
        ~ScrapBuffer()
        {
            if (pBuffer != InternalBuffer)
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
        }
        operator char*() { return pBuffer; }

        char InternalBuffer[BufferSize];
        char* pBuffer;
    };
}

class BGSChangeFlags { public: int iFlags; };
struct BGSSaveLoadFormInfo { unsigned char cData; };

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSLoadFormData
{
public:
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
public:
    virtual unsigned char GetVersion();
    void LoadDataFromFile(BGSSaveLoadFile* apFile);
};

// src: PC_PDB_2019 0x140d06530
void BGSLoadFormBuffer::LoadDataFromFile(BGSSaveLoadFile* apFile)
{
    AutoMemContext memContext(MC_GAME_SAVELOAD, false, __FILE__, __LINE__);
    unsigned int uiUncomp = this->uiUncompressedSize;
    unsigned int uiData = this->uiDataSize;
    unsigned int uiBufSize = uiUncomp ? uiUncomp : uiData;
    iBufferSize = uiBufSize;
    BGSSaveLoadScrapBuffer& buffer = Buffer;
    if (buffer.QSize() < uiBufSize)
    {
        if (buffer.QBufferPtr())
        {
            buffer.DeleteBuffer();
            // Q14: The inline and heap-backed input paths allocate the same output size.
            // Combining these calls changes register allocation.
            if (uiData > 4096)
                buffer.AllocateBuffer(uiBufSize);
            else
                buffer.AllocateBuffer(uiBufSize);
        }
        else
        {
            buffer.AllocateBuffer(uiBufSize);
        }
    }
    char* pBuffer = Buffer.QBufferPtr();
    if (uiUncomp)
    {
        BGSSaveLoadUtilities::ScrapBuffer<4096> compressedBuffer(uiData);
        apFile->Read(compressedBuffer, uiData);
        BGSSaveLoadUtilities::DecompressBuffer(compressedBuffer, uiData, pBuffer, iBufferSize, false);
    }
    else
    {
        apFile->Read(pBuffer, iBufferSize);
    }
}
