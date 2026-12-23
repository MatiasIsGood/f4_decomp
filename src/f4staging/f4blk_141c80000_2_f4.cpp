// src/f4staging/f4blk_141c80000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141c82f00
namespace f4m_141c82f00 {
// src: PC_PDB_2019 0x141c82f00

namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    FileID(const FileID& a) : uiFile(a.uiFile), uiExt(a.uiExt) {}
};
struct ID : public FileID {
    uint32_t uiDir;
    ID() : FileID(), uiDir(0) {}
    ID(const ID& a) : FileID(a), uiDir(a.uiDir) {}
};
}

class BSSystemFile {
public:
    enum ErrorCode { kErrNone = 0 };
    ErrorCode Read(void* apBuf, uint64_t auiBytes, uint64_t& aruiRead) {
        ErrorCode e = DoRead(apBuf, auiBytes, aruiRead);
        uiFlags = (uiFlags & 0x80000000u) | static_cast<uint32_t>(e);
        return e;
    }
    bool IsGood() const { return (uiFlags & 0x3fffffffu) == 0; }
private:
    ErrorCode DoRead(void* apBuf, uint64_t auiBytes, uint64_t& aruiRead) const;
public:
    uint32_t uiFlags;
};

namespace BSSHA1 {
class Value {
public:
    Value() {
        memset(cHash, 0, sizeof(cHash));
    }
    Value(const void* apData, uint64_t auiSize);
    Value& operator=(const Value& arOther) {
        memcpy_s(cHash, sizeof(cHash), arOther.cHash, sizeof(cHash));
        return *this;
    }
    uint8_t cHash[0x14];
};
}

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMem) const;
};

template <class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    BSTObjectArena()
        : pHead(0), ppTailNext(&pHead), pCurPage(0), pFreePages(0), pNextFree(0), pFirst(0), uiCount(0) {}
    void* pHead;
    void** ppTailNext;
    void* pCurPage;
    void* pFreePages;
    T* pNextFree;
    T* pFirst;
    uint32_t uiCount;
};

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, uint32_t Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry kEntries[20];
        Node* pChildren[21];
        uint32_t uiNumEntries;
        uint8_t cPad[0x34];
    };

    struct EntryAccum {
        Entry kEntry;
        Node* pRight;
        EntryAccum() : kEntry(), pRight(0) {}
    };

    struct ExtractValueFunctor {
        Value* pOut;
        explicit ExtractValueFunctor(Value* apOut) : pOut(apOut) {}
    };

    struct NoOpFunctor {};

    template <class F>
    struct PreviousValueInvokedDetect {
        F* pInner;
        uint32_t uiDelta;
        explicit PreviousValueInvokedDetect(F* apInner) : pInner(apInner), uiDelta(1) {}
    };

private:
    template <class F>
    static bool Search(const Node* apNode, const Key& arKey, F& arFunc);

    template <class F>
    bool InsertEntry(Node* apNode, uint32_t& aruiSplit, EntryAccum& arAccum, const Key& arKey, const Value& arVal, F& arFunc, bool abReplace);

public:
    BSTBTreePolicy() : uiCount(0), uiCapacity(20), pRoot(0), pFreeNodes(0) {
        Node* pNew = static_cast<Node*>(Alloc::Allocate(sizeof(Node)));
        pNew->uiNumEntries = 0;
        pNew->pChildren[0] = 0;
        pRoot = pNew;
    }

    bool FindImpl(const Key& arKey, Value& arOut) const {
        ExtractValueFunctor kFunc(&arOut);
        bool bRes = false;
        if (pRoot) {
            bRes = Search(pRoot, arKey, kFunc);
        }
        return bRes;
    }

    bool Find(const Key& arKey, Value& arOut) const {
        return FindImpl(arKey, arOut);
    }

    Node* AllocNode() {
        Node* pNew;
        if (pFreeNodes) {
            pNew = pFreeNodes;
            pFreeNodes = pFreeNodes->pChildren[0];
        } else {
            pNew = static_cast<Node*>(Alloc::Allocate(sizeof(Node)));
            uiCapacity += 20;
        }
        return pNew;
    }

    Node* NewNode() {
        Node* pNew = AllocNode();
        pNew->pChildren[0] = 0;
        pNew->uiNumEntries = 0;
        return pNew;
    }

    template <class F>
    __forceinline void InsertEntryAtRoot(Node*& arpRoot, const Key& arKey, const Value& arVal, F& arFunc, bool abReplace) {
        Node* pOldRoot = arpRoot;
        EntryAccum kAccum;
        uint32_t uiSplit = 0;
        PreviousValueInvokedDetect<F> kDetect(&arFunc);
        InsertEntry(pOldRoot, uiSplit, kAccum, arKey, arVal, kDetect, abReplace);
        if (uiSplit != 0) {
            Node* pNewRoot = NewNode();
            pNewRoot->uiNumEntries = 1;
            pNewRoot->pChildren[0] = pOldRoot;
            pNewRoot->kEntries[0] = kAccum.kEntry;
            pNewRoot->pChildren[1] = kAccum.pRight;
            arpRoot = pNewRoot;
        }
        uiCount += kDetect.uiDelta;
    }

    template <class F>
    __forceinline void InsertEntryAtRoot(const Key& arKey, const Value& arVal, F& arFunc, bool abReplace) {
        if (!pRoot) {
            Node* pNew = AllocNode();
            pNew->uiNumEntries = 0;
            pRoot = pNew;
            pNew->pChildren[0] = 0;
        }
        InsertEntryAtRoot(pRoot, arKey, arVal, arFunc, abReplace);
    }

    __forceinline void Insert(const Key& arKey, const Value& arVal, bool abReplace = false) {
        NoOpFunctor kNoOp;
        InsertEntryAtRoot(arKey, arVal, kNoOp, abReplace);
    }

    uint32_t uiCount;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeNodes;
};

namespace BSStaticTriShapeDB {
class Builder {
public:
    struct FileRecord {
        uint32_t uiField0;
        uint32_t uiField4;
        uint32_t uiField8;
        uint32_t uiNumVerts;
        uint32_t uiNumIndices;
    };

    struct DataListElem {
        DataListElem* pNext;
        FileRecord kRec;
        uint32_t uiField1C;
        uint32_t uiDataSize;
    };

    struct DataList {
        DataListElem* pHead;
        uint32_t uiCount;
        DataList() : pHead(0), uiCount(0) {}
        DataList& operator=(const DataList& arOther) {
            pHead = arOther.pHead;
            uiCount = arOther.uiCount;
            return *this;
        }
    };

    struct BTEntry {
        BSSHA1::Value kKey;
        DataList kVal;
        BTEntry() : kKey(), kVal() {}
    };

    struct FileHeader {
        uint32_t uiMagic;
        uint32_t uiCount;
    };

    virtual ~Builder();
    Builder(const BSResource::ID& arID, BSSystemFile&& arFile, bool abFlag);

    BSTObjectArena<DataListElem*, BSTObjectArenaHeapAlloc, 1024> kArena; // 0x08
    uint64_t pad_0040;                                                 // 0x40
    BSTBTreePolicy<BSSHA1::Value, DataList, BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> kTree; // 0x48
    BSResource::ID kID;                                                // 0x60
    uint64_t uiTotalBytes;                                             // 0x70
    uint32_t uiUniqueBytes;                                            // 0x78
    uint32_t uiUniqueCount;                                            // 0x7c
    uint32_t uiTotalCount;                                             // 0x80
    uint32_t uiDataBytes;                                              // 0x84
    bool bFlag88;                                                      // 0x88
    bool bFlag89;                                                      // 0x89
};

Builder::Builder(const BSResource::ID& arID, BSSystemFile&& arFile, bool abFlag)
    : kArena()
    , kTree()
    , kID(arID)
    , uiTotalBytes(0)
    , uiUniqueBytes(0)
    , uiUniqueCount(0)
    , uiTotalCount(0)
    , uiDataBytes(0)
    , bFlag88(abFlag)
    , bFlag89(true)
{
    uint64_t uiBytesRead = 0;
    if (!arFile.IsGood()) {
        return;
    }

    FileHeader kHeader;
    if (arFile.Read(&kHeader, sizeof(kHeader), uiBytesRead) != BSSystemFile::kErrNone) {
        return;
    }
    if (kHeader.uiMagic != 0x67737062u) {
        return;
    }

    DataListElem* pListHead = 0;
    DataListElem** ppListTail = &pListHead;

    uint32_t uiBatchMax = (kHeader.uiCount > 0x4000u) ? 0x4000u : kHeader.uiCount;

    MemoryManager::AutoScrapBuffer kBuf(static_cast<uint64_t>(uiBatchMax) * sizeof(FileRecord), 8);
    uint32_t uiRem = kHeader.uiCount;
    uint32_t uiBatch = (uiRem < uiBatchMax) ? uiRem : uiBatchMax;
    while (uiRem != 0) {
        if (!arFile.IsGood()) {
            break;
        }
        if (arFile.Read(kBuf.pPtr, static_cast<uint64_t>(uiBatch) * sizeof(FileRecord), uiBytesRead) == BSSystemFile::kErrNone) {
            FileRecord* pRecs = static_cast<FileRecord*>(kBuf.pPtr);
            for (uint32_t i = 0; i < uiBatch; ++i) {
                uint32_t uiDataSize = pRecs[i].uiNumIndices * 2u;
                uiDataSize += pRecs[i].uiNumVerts * static_cast<uint32_t>((static_cast<uint64_t>(pRecs[i].uiField4) << 2) & 0x3cull);
                DataListElem* pElem = static_cast<DataListElem*>(MemoryManager::Instance().Allocate(static_cast<uint64_t>(uiDataSize) + 0x28, 0, false));
                pElem->pNext = 0;
                pElem->kRec = pRecs[i];
                pElem->uiField1C = pRecs[0].uiField0;
                pElem->uiDataSize = uiDataSize;
                *ppListTail = pElem;
                ppListTail = &pElem->pNext;
            }
        }
        uiRem -= uiBatch;
        uiBatch = (uiRem < uiBatchMax) ? uiRem : uiBatchMax;
    }

    if (arFile.IsGood()) {
        for (DataListElem* pElem = pListHead; pListHead != 0; pElem = pListHead) {
            if (arFile.Read(pElem + 1, pElem->uiDataSize, uiBytesRead) != BSSystemFile::kErrNone) {
                break;
            }
            BSSHA1::Value kHash(pElem + 1, pElem->uiDataSize);
            pListHead = pElem->pNext;
            DataList kList;
            kTree.Find(kHash, kList);
            pElem->pNext = kList.pHead;
            kList.pHead = pElem;
            kTree.Insert(kHash, kList, false);
            ++uiTotalCount;
            uiUniqueBytes += pElem->uiDataSize;
            uiDataBytes += pElem->uiDataSize;
            ++uiUniqueCount;
            uiTotalBytes += pElem->uiDataSize;
        }
    }
}
}
}   // namespace f4m_141c82f00
