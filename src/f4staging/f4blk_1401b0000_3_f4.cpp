// src/f4staging/f4blk_1401b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>

// @f4 0x1401b3400
namespace f4m_1401b3400 {
extern const char DAT_142c5cf58[];
extern "C" __declspec(thread) int DAT_146a8c9c0;

class TESFile;

// src: PDB 1.10.155
namespace MemoryManager {
struct AutoScrapBuffer {
    char* pPtr;

    AutoScrapBuffer();
    ~AutoScrapBuffer();

    void Swap(AutoScrapBuffer& other)
    {
        char* incoming = other.pPtr;
        other.pPtr = pPtr;
        pPtr = incoming;
    }
};
}

// src: PDB 1.10.155
namespace BGSLocalizedStrings {
struct ScrapStringBuffer {
    MemoryManager::AutoScrapBuffer Buffer;
    size_t Offset;

    ScrapStringBuffer() : Offset(0) {}

    ScrapStringBuffer& operator=(ScrapStringBuffer&& other)
    {
        Buffer.Swap(other.Buffer);
        Offset = other.Offset;
        return *this;
    }

    const char* GetString() const { return Buffer.pPtr + Offset; }
};
}

using BGSLocalizedStrings::ScrapStringBuffer;

bool FUN_140132100(TESFile& file);

namespace {
ScrapStringBuffer FUN_1401b46b0(TESFile& file);
}

class BGSLocalizedStringDL {
public:
    unsigned uiID;

    ScrapStringBuffer GetText(TESFile& arFile) const;

private:
    ScrapStringBuffer ResolveID(const TESFile& arFile) const;
};

struct AllocationTagScope {
    int saved;
    explicit AllocationTagScope(int value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~AllocationTagScope() { DAT_146a8c9c0 = saved; }
};

inline bool HasTagPrefix(const char* text)
{
    bool tagged = false;
    if (text)
        tagged = strncmp(text, DAT_142c5cf58, 4) == 0;
    return tagged;
}

// src: PC_PDB_2019 0x1401b3400
ScrapStringBuffer BGSLocalizedStringDL::GetText(TESFile& arFile) const
{
    AllocationTagScope allocationTag(97);
    ScrapStringBuffer result;
    if (FUN_140132100(arFile)) {
        result = ResolveID(arFile);
    } else {
        result = FUN_1401b46b0(arFile);
        const char* text = result.GetString();
        if (HasTagPrefix(text))
            result.Offset = 13;
    }
    return result;
}
}   // namespace f4m_1401b3400

// @f4 0x1401b37a0
namespace f4m_1401b37a0 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFile;
class TESObjectCELL;
class TESBitArrayFile;

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);

    void* pData;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

// Layout reduced to what this function reaches.
class TESFile
{
public:
    bool GetChunkData(void* apBuffer, uint32_t auiSize);
    bool GetChunkData(char* apBuffer);

    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiCurrentFormType;   // m_currentform
    unsigned int uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned int uiCurrentFormFlags;   // m_currentform
    unsigned int uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2AC;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
};

class BGSLocalizedStringIL
{
public:
    void LoadChunk(TESFile& arFile);

private:
    void ResolveID(const TESFile& arFile, uint32_t auiID);

    BSFixedStringCS StringData;
};

bool FUN_140132100(TESFile* apFile);   // TESFile::QDelocalized

// src: PC_PDB_2019 0x1401b37a0
void BGSLocalizedStringIL::LoadChunk(TESFile& arFile)
{
    MemoryContextScope kContext(0x61);

    if (FUN_140132100(&arFile))
    {
        uint32_t uiid;
        arFile.GetChunkData(&uiid, 4);
        ResolveID(arFile, uiid);
    }
    else if (arFile.m_actualChunkSize)
    {
        MemoryManager::AutoScrapBuffer buf(arFile.m_actualChunkSize, 8);
        char* pString = static_cast<char*>(buf.pBuffer);
        arFile.GetChunkData(pString);
        StringData << pString;
    }
}
}   // namespace f4m_1401b37a0

// @f4 0x1401b3930
namespace f4m_1401b3930 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();

    BSStringPool::Entry* pData;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString) throw();
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs) throw();

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class TESFile
{
public:
    unsigned char pad00[0x70];
    char cFilename[0x104];   // 70
};

class BGSLocalizedStringFileMgr;
// looks auiID up in the manager's string file and stores the text in arString
void FUN_1401b7e70(BGSLocalizedStringFileMgr* apMgr, unsigned int auiID, BSFixedStringCS& arString) throw();
// constructs the string-file manager for a file in apMemory and returns it
BGSLocalizedStringFileMgr* FUN_1401b5db0(void* apMemory, const char* apFilename, void* apLanguage, bool abFlag) throw();

extern __declspec(thread) int DAT_146a8c9c0;   // the thread's current memory context

// restores the thread's memory context when it leaves scope
class MemoryContextScope
{
public:
    MemoryContextScope(int aiContext) : iprevious(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iprevious; }

    int iprevious;
};

struct FileMgrEntry
{
    BSStringPool::Entry* pKey;          // 00
    BGSLocalizedStringFileMgr* pValue;  // 08
    FileMgrEntry* pNext;                // 10
};

// the BSTHashMap<BSFixedString, BGSLocalizedStringFileMgr*> of string files, keyed by file name
class FileMgrMap
{
public:
    // inserts at the hash; aruiSlot is the hash from the lookup; false when the table must grow first
    bool FUN_1401b5060(FileMgrEntry* apEntries, unsigned int auiCRC, const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& aruiSlot) throw();
    void FUN_1401b7760() throw();   // grows the table

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    // finds arKey and copies its value; uiCRC receives the key's hash
    bool GetAt(const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& uiCRC) const
    {
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        const FileMgrEntry* pfound = 0;
        if (pEntries)
        {
            const FileMgrEntry* pentry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pentry && pentry->pNext)
            {
                do
                {
                    if (pentry->pKey == arKey.pData)
                    {
                        pfound = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        bool bfound = pfound != 0;
        if (bfound)
            arValue = pfound->pValue;
        return bfound;
    }

    void SetAt(const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& uiSlot)
    {
        unsigned int uiCRC = Hash(arKey);
        while (!FUN_1401b5060(pEntries, uiCRC, arKey, arValue, uiSlot))
            FUN_1401b7760();
    }

    unsigned int uiPad00;          // 00
    unsigned int uiCapacity;       // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0C
    FileMgrEntry* pSentinel;       // 10
    unsigned __int64 uiPad18;      // 18
    FileMgrEntry* pEntries;        // 20
};

extern FileMgrMap DAT_1436d9598;
extern unsigned int DAT_1458d0688;      // guard bits of the shared empty string below
extern BSFixedStringCS DAT_1458d0680;   // the shared empty string
extern const char DAT_142c4bb83[];      // ""
void __cdecl FUN_142b543f0();           // destroys DAT_1458d0680 at exit
extern void* DAT_1436d9518;
extern bool DAT_1436d95e0;

class BGSLocalizedStringIL : public BSFixedStringCS
{
private:
    void ResolveID(const TESFile& arFile, unsigned int auiID);
};

// src: PC_PDB_2019 0x1401b3930
void BGSLocalizedStringIL::ResolveID(const TESFile& arFile, unsigned int auiID)
{
    MemoryContextScope kcontext(0x61);
    if (!auiID)
    {
        if (!(DAT_1458d0688 & 1))
        {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit(FUN_142b543f0);
        }
        BSFixedStringCS::operator=(DAT_1458d0680);
    }
    else
    {
        BSFixedString kfilename(arFile.cFilename);
        BGSLocalizedStringFileMgr* pmgr;
        unsigned int uiCRC;
        if (!DAT_1436d9598.GetAt(kfilename, pmgr, uiCRC) || !pmgr)
        {
            void* pmemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            BGSLocalizedStringFileMgr* pnew;
            if (pmemory)
            {
                bool bflag = DAT_1436d95e0;
                pnew = FUN_1401b5db0(pmemory, kfilename.QString(), DAT_1436d9518, bflag);
            }
            else
                pnew = 0;
            pmgr = pnew;
            DAT_1436d9598.SetAt(kfilename, pnew, uiCRC);
        }
        FUN_1401b7e70(pmgr, auiID, *this);
    }
}
}   // namespace f4m_1401b3930
