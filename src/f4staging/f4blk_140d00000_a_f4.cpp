// src/f4staging/f4blk_140d00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140d0a110
namespace f4m_140d0a110 {
// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int DAT_146a8c9c0;

// MemoryManager's singleton storage and its init fence (data_names: cbuffer, uiinitFence).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

// The save/load manager; only the flag read here is used.
struct SaveLoadState_140d0a110
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
    bool unk3C;
};
extern SaveLoadState_140d0a110* DAT_145a735c8;

class BGSSaveLoadBuffer
{
public:
    void AllocateBuffer(unsigned int auiSize);

    char* pBuffer;  // 00
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void ExpandBuffer(unsigned int auiMinSize);

    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14
};

enum MEM_CONTEXT
{
    MC_SAVELOAD_140d0a110 = 0x58
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

inline MemoryManager& GetMemoryManager_140d0a110()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x140d0a110
void BGSSaveGameBuffer::ExpandBuffer(unsigned int auiMinSize)
{
    if (auiMinSize > iBufferSize)
    {
        AutoMemContext context(MC_SAVELOAD_140d0a110, true, 0, 0);

        unsigned int uiOldSize = iBufferSize;
        BGSSaveLoadBuffer kOldBuffer = Buffer;
        if (uiOldSize < auiMinSize)
        {
            unsigned int uiNewSize = uiOldSize;
            do
            {
                unsigned int uiGrowth;
                if (uiNewSize > 0x4000)
                    uiGrowth = 0x4000;
                else
                    uiGrowth = (uiNewSize < 0x400) ? 0x400 : uiNewSize;
                uiNewSize += uiGrowth;
            } while (uiNewSize < auiMinSize);
            iBufferSize = uiNewSize;
        }

        if (!DAT_145a735c8->unk3C)
        {
            Buffer.AllocateBuffer(iBufferSize);
            if (kOldBuffer.pBuffer)
                memcpy(Buffer.pBuffer, kOldBuffer.pBuffer, uiOldSize);
            GetMemoryManager_140d0a110().Deallocate(kOldBuffer.pBuffer, false);
        }
    }
}
}   // namespace f4m_140d0a110

// @f4 0x140d0abd0
namespace f4m_140d0abd0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initFence);
};

enum SIZE_TYPE : unsigned int {};
unsigned int LoadGameSizeFromBuffer(char* source, unsigned int& size, SIZE_TYPE sizeType);

namespace BGSSaveLoadUtilities {
bool DecompressBuffer(void* source, unsigned int sourceSize, void* destination, unsigned int destinationSize,
    bool resetDictionary);
}

class ScrapHeap;

class BGSSaveLoadScrapBuffer {
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};

class BGSLoadGameBuffer {
public:
    void CopyBuffer(const char* source, unsigned int size);
    void SetBufferSize(unsigned int size);

    void* GetBuffer() { return Buffer.pBuffer; }

protected:
    virtual ~BGSLoadGameBuffer();
    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
    void SetFormVersion(unsigned char version) { formVersion = version; }

private:
    unsigned char formState[0x23];
    unsigned char formVersion;
};

class BGSUnloadedFormBuffer {
    char* buffer;

public:
    void FillLoadFormBuffer(BGSLoadFormBuffer& loadBuffer);
};

// src: PC_PDB_2019 0x140d0abd0
void BGSUnloadedFormBuffer::FillLoadFormBuffer(BGSLoadFormBuffer& loadBuffer)
{
    const unsigned int saveLoadContext = 0x58;
    MemoryContext context(saveLoadContext);
    char* source = buffer;
    loadBuffer.SetFormVersion(static_cast<unsigned char>(source[1]));
    const SIZE_TYPE sizeType = static_cast<SIZE_TYPE>(static_cast<unsigned char>(source[0]) >> 6);
    source += 2;

    unsigned int storedSize = 0;
    source += LoadGameSizeFromBuffer(source, storedSize, sizeType);
    unsigned int expandedSize = 0;
    source += LoadGameSizeFromBuffer(source, expandedSize, sizeType);
    if (storedSize) {
        if (!expandedSize) {
            loadBuffer.CopyBuffer(source, storedSize);
        } else {
            loadBuffer.SetBufferSize(expandedSize);
            BGSSaveLoadUtilities::DecompressBuffer(source, storedSize, loadBuffer.GetBuffer(), expandedSize, false);
        }
    }

    char* allocation = buffer;
    MemoryManager::GetSingleton()->Deallocate(allocation, false);
    buffer = 0;
}
}   // namespace f4m_140d0abd0

// @f4 0x140d0aef0
namespace f4m_140d0aef0 {
enum SIZE_TYPE
{
	SIZE_TYPE_BYTE = 0,
	SIZE_TYPE_SHORT = 1,
	SIZE_TYPE_INT = 2
};

unsigned int LoadGameSizeFromBuffer(char* apBuffer, unsigned int& arSize, SIZE_TYPE aeSizeType);

namespace BGSSaveLoadUtilities
{
	bool DecompressBuffer(void* apSource, unsigned int auiSourceSize, void* apDest, unsigned int auiDestSize, bool abErrorOnFailure);
}

namespace MemoryManager
{
	class AutoScrapBuffer
	{
	public:
		AutoScrapBuffer(unsigned __int64 aSize, unsigned __int64 aAlignment);
		~AutoScrapBuffer();

		void* GetPtr() const { return pData; }

		void* pData;
	};
}

class BGSUnloadedFormBuffer
{
public:
	bool CheckBuffer() const;

	char* pBuffer;
};

// src: PC_PDB_2019 0x140d0aef0
bool BGSUnloadedFormBuffer::CheckBuffer() const
{
	bool result = true;
	char* buffer = pBuffer;
	if (buffer)
	{
		// The first header byte holds the width of the size fields in its top two bits.
		const SIZE_TYPE sizeType = static_cast<SIZE_TYPE>(static_cast<unsigned char>(*buffer) >> 6);
		buffer += 2;
		unsigned int compressedSize = 0;
		unsigned int uncompressedSize = 0;
		buffer += LoadGameSizeFromBuffer(buffer, compressedSize, sizeType);
		buffer += LoadGameSizeFromBuffer(buffer, uncompressedSize, sizeType);
		if (uncompressedSize)
		{
			MemoryManager::AutoScrapBuffer scrap(uncompressedSize, 8);
			result = BGSSaveLoadUtilities::DecompressBuffer(buffer, compressedSize, scrap.GetPtr(), uncompressedSize, false);
		}
	}
	return result;
}
}   // namespace f4m_140d0aef0
