// src/f4staging/f4blk_141b40000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <string.h>

// @f4 0x141b4ed30
namespace f4m_141b4ed30 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

// MemoryManager::UpdateInitState / MemoryManager::Deallocate (src: PC_PDB_2019)
void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Frees a block from the game heap.
inline void MemoryFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

// src: PC_PDB_2019 (FileFinder, BSSystem/FileFinder.cpp)
class FileFinder
{
public:
    ~FileFinder();

    BSTArray<const char*> PathA;   // 00
};

extern FileFinder* DAT_145be8060;   // the current file finder

// src: PC_PDB_2019 0x141b4ed30
// Frees the search paths and unregisters the finder if it is the current one.
FileFinder::~FileFinder()
{
    for (uint32_t i = PathA.size; i != 0;) {
        --i;
        MemoryFree(const_cast<char*>(PathA[i]));
        PathA.RemoveFast(i);
    }
    if (DAT_145be8060 == this)
        DAT_145be8060 = 0;
}
}   // namespace f4m_141b4ed30

// @f4 0x141b4ee20
namespace f4m_141b4ee20 {
// src: Gamebryo NiBinaryStream (virtual operator bool at slot 1)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 (NiFile::NiFile 0x141b3e7e0, NiFile::~NiFile 0x141b3e8f0)
class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READWRITE = 3
    };

    NiFile(const char* apcName, OpenMode aeMode, unsigned __int64 auiBufferSize);
    virtual ~NiFile();
    virtual operator bool() const;

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned int m_uiFlags;
    void* m_hFile;
    OpenMode m_eMode;
    bool m_bGood;
};

// src: PC_PDB_2019 (FileFinder, 24 bytes)
class FileFinder
{
public:
    enum FILE_LOCATION
    {
        NOTFOUND = 0,
        HARDDRIVE = 1,
        ARCHIVE = 2,
        CACHE = 3
    };

    static bool AccessFile(const char* apName, NiFile::OpenMode aeMode);

    // src: PC_PDB_2019 FileFinder::Exist; this body compiles byte-identical to its kept copy 0x141b4f6e0
    FILE_LOCATION Exist(const char* apName, char* apFullPath, unsigned int auiLocation, unsigned int auiFlags)
    {
        if (apName && *apName)
        {
            if (auiFlags == 0xFFFFFFFF)
                auiFlags = 0xFFFF;
            if (apName[1] == ':')
                auiLocation |= 5;
            else if (apName[0] == '.' && apName[1] == '\\')
            {
                auiLocation |= 4;
                apName += 2;
            }
            char acFullPath[260];
            if (*apName == '\\')
                strcpy_s(acFullPath, sizeof(acFullPath), apName + 1);
            else
                strcpy_s(acFullPath, sizeof(acFullPath), apName);
            FILE_LOCATION eLocation = LookForFile(acFullPath, auiLocation, auiFlags);
            if (eLocation == NOTFOUND)
            {
                if (apFullPath)
                    *apFullPath = '\0';
            }
            else if (apFullPath)
                strcpy_s(apFullPath, sizeof(acFullPath), acFullPath);
            return eLocation;
        }
        return NOTFOUND;
    }

protected:
    FILE_LOCATION LookForFile(char* apName, unsigned int auiLocation, unsigned int auiFlags);

    BSTArray<const char*, BSTArrayHeapAllocator> PathA;
};

// src: reasoned name (the FileFinder instance)
extern FileFinder* DAT_145be8060;

// src: PC_PDB_2019 0x141b4ee20
bool FileFinder::AccessFile(const char* apName, NiFile::OpenMode aeMode)
{
    bool bResult; // Q14: one exit; with a return in each branch the not-found result gets its own zero register
    if (aeMode == NiFile::READ_ONLY)
    {
        FileFinder* pFinder = DAT_145be8060;
        FILE_LOCATION eLocation = NOTFOUND;
        if (pFinder)
            eLocation = pFinder->Exist(apName, 0, 0, 0xFFFFFFFF);
        bResult = eLocation != NOTFOUND;
    }
    else
    {
        NiFile tempFile(apName, aeMode, 0);
        bResult = tempFile;
    }
    return bResult;
}
}   // namespace f4m_141b4ee20
