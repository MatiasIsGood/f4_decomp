// src/f4staging/f4blk_140f90000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140f95530
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f95530 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
  ~BSFixedString();
  const char *QString() const;
  const char *pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }

  unsigned int uiAllocSize : 31;
  unsigned int uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <class T> struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~SmallArray() {
    if (QBuffer()) {
      DestructItems(size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiCount) {
    T *pItem = static_cast<T *>(QBuffer());
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T *begin() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer());
    return pItem;
  }
  T *end() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer()) + size;
    return pItem;
  }
};

class BGSKeyword;

struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
};

struct SubGraphData {
  SubGraphData();

  SubgraphIdentifier Identifier;
  SmallArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SmallArray<BSFixedString> AnimationPathA;
  unsigned int eRole;
  BSFixedString GraphName;
  unsigned int uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};

struct BGSAnimationSubGraphDataSingleton {
  bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                            SubGraphData &arSubgraphData) const;
};

extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned int uiEnd = iBufferPosition + sizeof(T);
    if (uiEnd > iBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + iBufferPosition) = aValue;
    iBufferPosition = uiEnd;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned int auiSize = sizeof(T), unsigned int auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  char *pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSBehaviorRootData {
  void *pad00[2];
  SubgraphIdentifier Identifier;
  void *pad18;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SaveRootDataFunctor {
  BGSSaveGameBuffer *&pBuffer;
  const TESForm *pRace;

  __forceinline BSContainer::ForEachResult operator()(const BGSBehaviorRootData &arData) const {
    SubGraphData data;
    DAT_1458ced70->RetrieveSubGraphData(pRace->iFormID, arData.Identifier, data);
    pBuffer->SaveString(data.GraphName.QString(), 0);
    unsigned int uiCount = data.AnimationPathA.size;
    pBuffer->SaveData(&uiCount);
    for (BSFixedString &path : data.AnimationPathA)
      pBuffer->SaveString(path.QString(), 0);
    pBuffer->SaveData(&data.bFirst);
    return BSContainer::kContinue;
  }
};

struct BehaviorRootArena {
  struct Page {
    char buffer[sizeof(BGSBehaviorRootData) * 32];
    Page *pNext;
  };

  void *pScrapHeap;
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ForEach<lambda_338fdea3...>, as a plain function.
// src: PC_PDB_2019 0x140f95530
BSContainer::ForEachResult FUN_140f95530(const BehaviorRootArena *self, const SaveRootDataFunctor &aFunctor) {
  BehaviorRootArena::Page *pPage = self->pHead;
  unsigned int uiRemaining = self->Size;
  char *pPos = self->pCurrHeadPos;
  char *pPageEnd = pPage->buffer + sizeof(pPage->buffer);
  while (uiRemaining) {
    --uiRemaining;
    if (aFunctor(*reinterpret_cast<BGSBehaviorRootData *>(pPos)) == BSContainer::kStop)
      return BSContainer::kStop;
    pPos += sizeof(BGSBehaviorRootData);
    if (pPos >= pPageEnd) {
      pPage = pPage->pNext;
      if (pPage) {
        pPos = pPage->buffer;
        pPageEnd = pPage->buffer + sizeof(pPage->buffer);
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_140f95530
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f958b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f958b0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
  ~BSFixedString();
  const char *QString() const;
  const char *pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }

  unsigned int uiAllocSize : 31;
  unsigned int uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <class T> struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~SmallArray() {
    if (QBuffer()) {
      DestructItems(size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiCount) {
    T *pItem = static_cast<T *>(QBuffer());
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T *begin() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer());
    return pItem;
  }
  T *end() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer()) + size;
    return pItem;
  }
};

class BGSKeyword;

struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
};

struct SubGraphData {
  SubGraphData();

  SubgraphIdentifier Identifier;
  SmallArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SmallArray<BSFixedString> AnimationPathA;
  unsigned int eRole;
  BSFixedString GraphName;
  unsigned int uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};

struct BGSAnimationSubGraphDataSingleton {
  bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                            SubGraphData &arSubgraphData) const;
};

extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned int uiEnd = iBufferPosition + sizeof(T);
    if (uiEnd > iBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + iBufferPosition) = aValue;
    iBufferPosition = uiEnd;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned int auiSize = sizeof(T), unsigned int auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  char *pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSBehaviorRootData {
  void *pad00[2];
  SubgraphIdentifier Identifier;
  void *pad18;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SaveRootDataFunctor {
  BGSSaveGameBuffer *&pBuffer;
  const TESForm *pRace;

  __forceinline BSContainer::ForEachResult operator()(const BGSBehaviorRootData &arData) const {
    SubGraphData data;
    DAT_1458ced70->RetrieveSubGraphData(pRace->iFormID, arData.Identifier, data);
    unsigned int eRole = data.eRole;
    pBuffer->SaveData(&eRole);
    pBuffer->SaveString(data.GraphName.QString(), 0);
    unsigned int uiCount = data.AnimationPathA.size;
    pBuffer->SaveData(&uiCount);
    for (BSFixedString &path : data.AnimationPathA)
      pBuffer->SaveString(path.QString(), 0);
    pBuffer->SaveData(&data.bFirst);
    return BSContainer::kContinue;
  }
};

struct BehaviorRootArena {
  struct Page {
    char buffer[sizeof(BGSBehaviorRootData) * 32];
    Page *pNext;
  };

  void *pScrapHeap;
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ForEach<lambda_d31be99f...>, as a plain function.
// src: PC_PDB_2019 0x140f958b0
BSContainer::ForEachResult FUN_140f958b0(const BehaviorRootArena *self, const SaveRootDataFunctor &aFunctor) {
  BehaviorRootArena::Page *pPage = self->pHead;
  unsigned int uiRemaining = self->Size;
  char *pPos = self->pCurrHeadPos;
  char *pPageEnd = pPage->buffer + sizeof(pPage->buffer);
  while (uiRemaining) {
    --uiRemaining;
    if (aFunctor(*reinterpret_cast<BGSBehaviorRootData *>(pPos)) == BSContainer::kStop)
      return BSContainer::kStop;
    pPos += sizeof(BGSBehaviorRootData);
    if (pPos >= pPageEnd) {
      pPage = pPage->pNext;
      if (pPage) {
        pPos = pPage->buffer;
        pPageEnd = pPage->buffer + sizeof(pPage->buffer);
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_140f958b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
