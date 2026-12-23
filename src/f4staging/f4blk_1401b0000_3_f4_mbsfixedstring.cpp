// src/f4staging/f4blk_1401b0000_3_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x1401b3520
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1401b3520 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInitial);
}

template<class T> __forceinline void Swap(T& a, T& b) { T t = a; a = b; b = t; }
namespace BGSLocalizedStrings {
    struct ScrapStringBuffer {
        ScrapStringBuffer() : Offset(0) {}
        ScrapStringBuffer(uint64_t auiSize) : Buffer(auiSize, 8), Offset(0) {}
        ScrapStringBuffer(uint64_t auiSize, const char* apText) : Buffer(auiSize, 8), Offset(0) { strcpy_s(static_cast<char*>(Buffer.pPtr), auiSize, apText); }
        ScrapStringBuffer& operator=(ScrapStringBuffer&& arRHS) {
            Swap(arRHS.Buffer.pPtr, Buffer.pPtr);
            Offset = arRHS.Offset;
            return *this;
        }
        char* GetString() { return static_cast<char*>(Buffer.pPtr) + Offset; }
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned __int64 Offset;
    };
}

class TESFile {
public:
    int m_lastError;
    TESFile* pThreadSafeParent;
    char cPad10[0x60];
    char m_Filename[260];
};

namespace {
class StringFileInfo {
public:
    StringFileInfo(const char* apFilename, const char* apExt, bool abStoreStringBlock);
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(unsigned int auiID);
    char cData[0x38];
};
}

struct NoOpPreviousValueFunctor {};

struct StringFileEntry {
    BSFixedString kKey;
    StringFileInfo* pValue;
    StringFileEntry* pNext;
};

struct StringFileTable {
    bool FUN_1401b5060(StringFileEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, StringFileInfo* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_1401b7760();

    static unsigned int Hash(const BSFixedString& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }

    bool GetAt(const BSFixedString& arKey, StringFileInfo*& arValue) const {
        unsigned int uiHash = Hash(arKey);
        StringFileEntry* pResult = 0;
        if (pEntries) {
            StringFileEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey.pData == arKey.pData) { pResult = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pResult != 0;
        if (bFound) { arValue = pResult->pValue; return true; }
        return bFound;
    }

    void SetAt(const BSFixedString& arKey, StringFileInfo* apValue) {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_1401b5060(pEntries, uiHash, arKey, apValue, kFunctor))
            FUN_1401b7760();
    }

    unsigned int uiPad0;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    StringFileEntry* pSentinel;
    void* pPad18;
    StringFileEntry* pEntries;
};

extern StringFileTable DAT_1436d9568;
extern const char* DAT_1436d9510;
extern bool DAT_1436d95c8;
extern const char DAT_142c4bb83[1];

template<class T> __forceinline T Id(T v) { return v; }
__forceinline StringFileInfo* CreateAt(void* pMemory, const BSFixedString& arName) {
    bool bFlag = DAT_1436d95c8;
    return ::new (pMemory) StringFileInfo(arName.QString(), DAT_1436d9510, bFlag);
}
class BGSLocalizedStringDL {
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(const TESFile& arFile) const;
public:
    unsigned int uiID;
};

// src: PC_PDB_2019 0x1401b3520
BGSLocalizedStrings::ScrapStringBuffer BGSLocalizedStringDL::ResolveID(const TESFile& arFile) const
{
    MemoryContextScope kScope(0x61);
    BGSLocalizedStrings::ScrapStringBuffer kResult;
    if (!uiID) {
        BGSLocalizedStrings::ScrapStringBuffer kEmpty(1);
        strcpy_s(kEmpty.GetString(), 1, DAT_142c4bb83);
        kResult = static_cast<BGSLocalizedStrings::ScrapStringBuffer&&>(kEmpty);
    } else {
        BSFixedString filename(arFile.m_Filename);
        StringFileInfo* info;
        bool bFound = DAT_1436d9568.GetAt(filename, info);
        if (!bFound || !info) {
            void* pMemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            StringFileInfo* pNew;
            DAT_1436d9568.SetAt(filename, pMemory ? (pNew = CreateAt(pMemory, filename)) + 0 : (pNew = 0) + 0);
            info = pNew;
        }
        if (uiID & 1) kResult = info->ResolveID(uiID); else kResult = info->ResolveID(uiID);
    }
    return kResult;
}
}   // namespace f4m_1401b3520
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
