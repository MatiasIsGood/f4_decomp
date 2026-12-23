#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct CRITICAL_SECTION {
    uint8_t ucData[0x28];
};

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
}

struct AutoMemContext {
    uint32_t uiOldContext;
    AutoMemContext(uint32_t auiContext) {
        uiOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }
};

inline void* operator new(size_t, void* apPtr) { return apPtr; }
void* operator new[](size_t aSize);

class BSHash {
public:
    enum HASHPROCESS {
        HASH_DEFAULT = 0
    };
    BSHash(const char* apString, HASHPROCESS aeProcess = HASH_DEFAULT);
    int32_t WildCardCompare(BSHash& arOther);
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    uint64_t uiHash;
};

void QuickSortHashArray(BSHash** appArray, int32_t aiLow, int32_t aiHigh);

struct ArchiveFileEntry {
    BSHash kHash;
    uint32_t uiOffset;
    uint32_t uiSizeAndFlags;
};

struct ArchiveDirEntry {
    BSHash kHash;
    uint32_t uiFileCount;
    uint32_t pad0c;
    ArchiveFileEntry* pFiles;
};

class Archive {
public:
    uint8_t pad00[0x1e8];
    ArchiveDirEntry* pDirectories;
    uint8_t pad1f0[0x20];
    CRITICAL_SECTION csLock;
    uint8_t ucFlags;

    __declspec(noalias) bool FindDirectory(BSHash& arDirHash, uint64_t& aruiDirIndex, const char* apDebugName); // Q14: same TU (BSArchive.cpp); MSVC C2 intramodule escape analysis sees &uiDirIndex does not escape
    char* GetFileString(uint64_t auiDirIndex, uint64_t auiFileIndex);
};

__forceinline void* AllocMemory(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class ArchiveManager {
public:
    static BSHash** AddArchiveToFileList(
        Archive* apArchive,
        uint32_t auiNumHashes,
        BSHash** appHashArray,
        BSHash& arDirHash,
        BSHash& arFileHash,
        BSSimpleList<const char*>* apFileList,
        const char* apPathPrefix);
};

// src: PC_PDB_2019 0x141b5b8d0
BSHash** ArchiveManager::AddArchiveToFileList(
    Archive* apArchive,
    uint32_t auiNumHashes,
    BSHash** appHashArray,
    BSHash& arDirHash,
    BSHash& arFileHash,
    BSSimpleList<const char*>* apFileList,
    const char* apPathPrefix)
{
    AutoMemContext kMemCtx(9);
    EnterCriticalSection(&apArchive->csLock);

    uint64_t uiDirIndex;
    if (apArchive->FindDirectory(arDirHash, uiDirIndex, 0)) {
        if (!appHashArray && auiNumHashes) {
            appHashArray = new BSHash*[auiNumHashes];
            BSSimpleList<const char*>* pCur = apFileList;
            for (uint32_t i = 0; i < auiNumHashes; ++i) {
                const char* pItem = pCur->m_item;
                appHashArray[i] = new BSHash(pItem, BSHash::HASH_DEFAULT);
                pCur = pCur->m_pkNext;
            }
            QuickSortHashArray(appHashArray, 0, static_cast<int32_t>(auiNumHashes - 1));
        }

        ArchiveDirEntry* pDir = &apArchive->pDirectories[uiDirIndex];
        for (uint64_t i = 0; i < pDir->uiFileCount; ++i) {
            ArchiveFileEntry* pFile = &pDir->pFiles[i];
            bool bA = ((apArchive->ucFlags >> 3) & 1) != 0;
            bool bF = (pFile->uiSizeAndFlags >> 31) != 0;
            if (bA != bF) {
                continue;
            }
            if ((pFile->uiSizeAndFlags & 0x7fffffff) == 0) {
                continue;
            }

            int32_t iCmp = arFileHash.WildCardCompare(pFile->kHash);
            if (iCmp == 0) {
                if (auiNumHashes) {
                    bool bFound = false;
                    uint32_t uiLow = 0;
                    uint32_t uiHigh = auiNumHashes;
                    uint32_t uiHalf;
                    do {
                        uiHalf = (uiHigh - uiLow) >> 1;
                        uint32_t uiMid = uiLow + uiHalf;
                        if (pFile->kHash.uiHash >= appHashArray[uiMid]->uiHash) {
                            if (pFile->kHash.uiHash > appHashArray[uiMid]->uiHash) {
                                uiLow = uiMid;
                            } else {
                                bFound = true;
                                break;
                            }
                        } else {
                            uiHigh = uiMid;
                        }
                    } while (uiHalf);
                    if (bFound) {
                        continue;
                    }
                }

                char* pFileName = apArchive->GetFileString(uiDirIndex, i);
                size_t ulFileLen = strlen(pFileName);
                size_t ulPrefixLen = strlen(apPathPrefix);
                size_t ulTotalLen = ulPrefixLen + 1 + ulFileLen;
                char* pFullPath = static_cast<char*>(MemoryManager::Instance().Allocate(ulTotalLen, 0, false));
                strcpy_s(pFullPath, ulTotalLen, apPathPrefix);
                strcat_s(pFullPath, ulTotalLen, pFileName);
                if (pFullPath) {
                    if (apFileList->m_item) {
                        BSSimpleList<const char*>* pRaw = static_cast<BSSimpleList<const char*>*>(
                            AllocMemory(sizeof(BSSimpleList<const char*>)));
                        BSSimpleList<const char*>* pNode;
                        if (pRaw) {
                            const char* pOldItem = apFileList->m_item;
                            pRaw->m_pkNext = 0;
                            pRaw->m_item = pOldItem;
                            pNode = pRaw;
                        } else {
                            pNode = 0;
                        }
                        pNode->m_pkNext = apFileList->m_pkNext;
                        apFileList->m_pkNext = pNode;
                        apFileList->m_item = pFullPath;
                    } else {
                        apFileList->m_item = pFullPath;
                    }
                }
            } else if (iCmp < 0) {
                break;
            }
        }
    }

    LeaveCriticalSection(&apArchive->csLock);
    return appHashArray;
}
