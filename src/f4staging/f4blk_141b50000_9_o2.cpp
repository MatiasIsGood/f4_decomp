// src/f4staging/f4blk_141b50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b59020
namespace f4m_141b59020 {
namespace BSStorageDefs {
    enum ErrorCode { Success, EndOfStream };
}

class BSStorage {
public:
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* const aucBytes) const = 0;
private:
    unsigned char storageState[24];
};

class BSMemStorage : public BSStorage {
public:
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* const aucBytes) const;
private:
    unsigned __int64 uiBufferSize;
    mutable unsigned __int64 uiCurrentPos;
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 0x141b59020
BSStorageDefs::ErrorCode BSMemStorage::Read(unsigned __int64 auiNumBytes, unsigned char* const aucBytes) const
{
    BSStorageDefs::ErrorCode result = BSStorageDefs::Success;
    if (uiCurrentPos + auiNumBytes > uiBufferSize) {
        result = BSStorageDefs::EndOfStream;
    } else {
        memcpy_s(aucBytes, auiNumBytes, pBuffer + uiCurrentPos, auiNumBytes);
        uiCurrentPos += auiNumBytes;
    }
    return result;
}
}   // namespace f4m_141b59020

// @f4 0x141b59080
namespace f4m_141b59080 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    void* m28;
    void* volatile m30;
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void*, rsize_t, const void*, rsize_t);

int FUN_141b59080(Object* apArg1, unsigned __int64 apArg2, const unsigned char* apArg3)
{
    uintptr_t pos = (uintptr_t)apArg1->m28;
    if (pos + apArg2 > (uintptr_t)apArg1->m20)
    {
        return 1;
    }
    memcpy_s((uint8_t*)apArg1->m30 + pos, apArg2, apArg3, apArg2);
    (*(uintptr_t*)&apArg1->m28) += apArg2;
    return 0;
}
}   // namespace f4m_141b59080

// @f4 0x141b590e0
namespace f4m_141b590e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_141b590e0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141b590e0

// @f4 0x141b590f0
namespace f4m_141b590f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_141b590f0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_141b590f0

// @f4 0x141b59100
namespace f4m_141b59100 {
// src: PC_PDB_2019 0x141b59100
// virtual BSStorageDefs::ErrorCode BSCounterStorage::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const
// (BSSystem/BSMemStorage.cpp): moves the counted position inside [0, uiBufferSize).

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0,
        kInvalidSeek = 1   // reasoned name
    };

    // src: PC_PDB_2019 (values follow the C stdio origins)
    enum SeekMode
    {
        kSeekBegin = 0,
        kSeekCurrent = 1,
        kSeekEnd = 2
    };
}

// src: PC_PDB_2019 (BSStorage, reduced)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const = 0;

    unsigned int uiRefCount;    // 08
    void* pStreamBuffer;        // 10
    bool bUseStreamBuffer;      // 18
};

// src: PC_PDB_2019 (BSCounterStorage: counts bytes without storing them)
class BSCounterStorage : public BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;

    unsigned __int64 uiBufferSize;          // 20
    mutable unsigned __int64 uiCurrentPos;  // 28
};

BSStorageDefs::ErrorCode BSCounterStorage::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const
{
    BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
    switch (aeSeekMode) {
    case BSStorageDefs::kSeekBegin:
        if (aiOffset < 0 || (unsigned __int64)aiOffset >= uiBufferSize)
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos = aiOffset;
        break;
    case BSStorageDefs::kSeekCurrent:
        if ((aiOffset < 0 && (unsigned __int64)-aiOffset > uiCurrentPos) || (aiOffset > 0 && uiCurrentPos + aiOffset >= uiBufferSize))
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos += aiOffset;
        break;
    case BSStorageDefs::kSeekEnd:
        if (aiOffset > 0 || (unsigned __int64)-aiOffset >= uiBufferSize)
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos = uiBufferSize + aiOffset;
        break;
    }
    return eResult;
}
}   // namespace f4m_141b59100

// @f4 0x141b59180
namespace f4m_141b59180 {
class BSCounterStorage;

unsigned int FUN_141b59180(const BSCounterStorage*)
{
    return 0x2u;
}
}   // namespace f4m_141b59180

// @f4 0x141b59190
namespace f4m_141b59190 {
// FUN_141b59190: 24 bytes, BSCounterStorage, virtual function slot 5.
// Adds an amount to the running total and raises the recorded maximum when the
// total catches up with it.  src: RTTI (BSCounterStorage, virtual function slot 5).

struct BSCounterStorage {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Add(uint64_t amount);

    char     pad18[0x18];
    uint64_t m_max;    // 0x20
    uint64_t m_total;  // 0x28
};

int BSCounterStorage::Add(uint64_t amount)
{
    m_total += amount;
    if (m_total >= m_max)
        m_max = m_total + 1;
    return 0;
}
}   // namespace f4m_141b59190

// @f4 0x141b59380
namespace f4m_141b59380 {
// BSBTreeFile::PageFile destructor  // src: PDB 1.10.155

struct BSSystemFile {
    unsigned int uiFlags;
    void* hFile;
};

struct PageFile {
    BSSystemFile File;
    unsigned int uiOwnerCount;
    unsigned int uiPhysicalSize;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
    bool bValid;
};

struct Params {
    unsigned int uiMagic;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
};

enum ErrorCode { EC_NONE = 0 };

extern ErrorCode FUN_141b47a60(PageFile* file, long long offset, int origin, long long* transferred);
extern ErrorCode FUN_141b47920(PageFile* file, const Params* params, unsigned int size, long long* transferred);
extern void FUN_141b46fa0(PageFile* file);

void FUN_141b59380(PageFile* thisPtr)
{
    if (thisPtr->bValid) {
        Params params;
        params.uiMagic = 0x9A6EF17E;
        params.uiLogicalSize = thisPtr->uiLogicalSize;
        params.uiPageSize = thisPtr->uiPageSize;
        params.uiPageShift = thisPtr->uiPageShift;
        long long transferred;
        ErrorCode status = FUN_141b47a60(thisPtr, 0, 0, &transferred);
        thisPtr->File.uiFlags = (thisPtr->File.uiFlags & 0x80000000) | status;
        if (status == EC_NONE) {
            ErrorCode writeStatus = FUN_141b47920(thisPtr, &params, 16, &transferred);
            thisPtr->File.uiFlags = (thisPtr->File.uiFlags & 0x80000000) | writeStatus;
        }
    }
    FUN_141b46fa0(thisPtr);
}
}   // namespace f4m_141b59380

// @f4 0x141b59470
namespace f4m_141b59470 {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		kErrorNone = 0,
		kErrorInvalidOffset = 6
	};

	ErrorCode ReadAt(void* apDest, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned __int64& arRead) const
	{
		ErrorCode eError = DoReadAt(apDest, auiSize, auiOffset, arRead);
		uiState = (uiState & 0x80000000) | eError;
		return eError;
	}

private:
	ErrorCode DoReadAt(void* apDest, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned __int64& arRead) const;

	mutable unsigned int uiState; // the last error in the low 31 bits, a flag in bit 31
	void* hFile;
};

namespace BSBTreeFile
{
	class PageFile
	{
	public:
		BSSystemFile::ErrorCode Read(void* apDest, unsigned __int64 auiPageIndex);

		BSSystemFile File;
		unsigned int uiOwnerCount;
		unsigned int uiPhysicalSize;
		unsigned int uiLogicalSize;
		unsigned int uiPageSize;
		unsigned int uiPageShift;
		bool bValid;
	};

	// src: PC_PDB_2019 0x141b59470 (BSSystem/BSTBTreeFile.cpp)
	BSSystemFile::ErrorCode PageFile::Read(void* apDest, unsigned __int64 auiPageIndex)
	{
		unsigned __int64 ult = 0;
		const unsigned __int64 uiOffset = auiPageIndex << uiPageShift;
		if (uiOffset && uiOffset < uiPhysicalSize)
			return File.ReadAt(apDest, uiPageSize, uiOffset, ult);
		return BSSystemFile::kErrorInvalidOffset;
	}
}
}   // namespace f4m_141b59470

// @f4 0x141b594d0
namespace f4m_141b594d0 {
// src: PC_PDB_2019 0x141b594d0 (BSBTreeFile::PageFile::Write in BSSystem/BSTBTreeFile.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4,
        BSSF_MEMORY_ERROR = 5,
        BSSF_INVALID_PARAM = 6
    };

    enum SeekMode
    {
        BSSF_SEEK_SET = 0,
        BSSF_SEEK_CUR = 1,
        BSSF_SEEK_END = 2
    };

    // Seeks and keeps the result as the file's last error.
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos)
    {
        ErrorCode eError = DoSeek(aiOffset, aeMode, auiPos);
        uiFlags &= 0x80000000;
        uiFlags |= eError;
        return eError;
    }

    // Writes and keeps the result as the file's last error.
    ErrorCode Write(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten)
    {
        ErrorCode eError = DoWrite(apBuffer, auiBytes, auiWritten);
        uiFlags &= 0x80000000;
        uiFlags |= eError;
        return eError;
    }

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
};

namespace BSBTreeFile
{
// src: PC_PDB_2019 (BSBTreeFile::PageFile)
class PageFile
{
public:
    BSSystemFile::ErrorCode Write(const void* apSrc, unsigned __int64 auiPageIndex);

    BSSystemFile File;            // 0x00
    unsigned int uiOwnerCount;    // 0x10
    unsigned int uiPhysicalSize;  // 0x14
    unsigned int uiLogicalSize;   // 0x18
    unsigned int uiPageSize;      // 0x1c
    unsigned int uiPageShift;     // 0x20
    bool bValid;                  // 0x24
};

// Writes one page at its place in the file; page 0 and pages past the logical end are refused.
BSSystemFile::ErrorCode PageFile::Write(const void* apSrc, unsigned __int64 auiPageIndex)
{
    unsigned __int64 ult = 0;
    BSSystemFile::ErrorCode eError = BSSystemFile::BSSF_INVALID_PARAM;
    unsigned __int64 uiOffset = auiPageIndex << uiPageShift;
    if (uiOffset && uiOffset < uiLogicalSize)
    {
        eError = File.Seek(uiOffset, BSSystemFile::BSSF_SEEK_SET, ult);
        if (eError == BSSystemFile::BSSF_NONE && ult == uiOffset)
        {
            eError = File.Write(apSrc, uiPageSize, ult);
            if (uiOffset + uiPageSize > uiPhysicalSize)
                uiPhysicalSize = (unsigned int)(uiOffset + uiPageSize);
        }
    }
    return eError;
}
}
}   // namespace f4m_141b594d0

// @f4 0x141b59590
namespace f4m_141b59590 {
// Reasoned: the power-of-two capacity for 1.5 times the count (at most 2^31).
uint32_t FUN_141b59590(uint32_t count)
{
    uint32_t wanted = (count * 3) >> 1;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < wanted && steps-- != 0)
        size += size;
    return size;
}
}   // namespace f4m_141b59590

// @f4 0x141b595c0
namespace f4m_141b595c0 {
uint64_t * FUN_141b595c0(uint64_t *argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4,uint32_t argument5)
{
  uint64_t *value1;
  uint64_t value2;
  int64_t value3;

  value3 = 0;
  argument1[2] = argument2;
  argument1[3] = argument4;
  *(uint32_t *)(argument1 + 4) = argument3;
  *argument1 = 0;
  argument1[1] = 0;
  *(uint64_t *)((int64_t)argument1 + 0x24) = 0;
  if (argument5 != 0) {
    value2 = (uint64_t)argument5;
    do {
      value1 = (uint64_t *)(argument1[3] + value3);
      value3 = value3 + 0x18;
      *value1 = *argument1;
      *argument1 = (uint64_t)value1;
      value2 = value2 - 1;
    } while (value2 != 0);
    memset((void *)(argument1[2]), (int)(0), (size_t)((uint64_t)argument3 << 3));
  }
  return argument1;
}
}   // namespace f4m_141b595c0

// @f4 0x141b59630
namespace f4m_141b59630 {
// Does nothing (an empty override or callback).
void FUN_141b59630()
{
}
}   // namespace f4m_141b59630

// @f4 0x141b59640
namespace f4m_141b59640 {
namespace BSBTreeFile {
struct PageInfo {
  enum { kActive = 0x20000000u, kOnLRU = 0x40000000u, kDirty = 0x80000000u };
  PageInfo *pLeft;
  PageInfo *pRight;
  unsigned uiFlags;
  unsigned uiData;
};
}
extern char DAT_143846d84; // Deleted slot marker

namespace BSBTreeFile {
class PageInfoTable {
public:
  PageInfo *pAvail;
  PageInfo *pLRU;
  PageInfo **ppTable;
  PageInfo *pInfoA;
  unsigned uiTableSize;
  unsigned uiActiveCount;
  unsigned uiDirtyOnLRU;

  void RemoveFromLRU(PageInfo *apInfo) {
    PageInfo *pRight = apInfo->pRight;
    if (pRight == apInfo) {
      pLRU = 0;
    } else {
      if (pLRU == apInfo)
        pLRU = pRight;
      pRight->pLeft = apInfo->pLeft;
      apInfo->pLeft->pRight = pRight;
    }
    apInfo->uiFlags &= ~PageInfo::kOnLRU;
    apInfo->pRight = 0;
    apInfo->pLeft = 0;
    uiDirtyOnLRU -= apInfo->uiFlags >> 31;
  }

  bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex,
                   unsigned __int64 &aruiCached, unsigned __int64 auiToAcquireIfCached);

private:
  PageInfo *GetPage(unsigned __int64 &aruiDirtyIndex) {
    PageInfo *pNew = pAvail;
    if (pNew) {
      pAvail = pNew->pLeft;
      pNew->pLeft = 0;
      aruiDirtyIndex = 0;
    } else {
      pNew = PopLRU();
      if (pNew)
        aruiDirtyIndex = (pNew->uiFlags & PageInfo::kDirty) ? pNew->uiData : 0;
    }
    return pNew;
  }

  PageInfo *PopLRU();
};

// src: PC_PDB_2019 0x141b59640
bool PageInfoTable::AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex,
                                unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached,
                                unsigned __int64 auiToAcquireIfCached) {
  PageInfo *pInfo = 0;
  const unsigned invalidIndex = ~0u;
  unsigned freeIndex = invalidIndex;
  unsigned count = uiTableSize;
  const unsigned mask = uiTableSize - 1;
  unsigned index = static_cast<unsigned>(auiPageIndex) & mask;
  bool bDone = false;
  bool bSuccess = false;

  do {
    PageInfo *const &pEntry = ppTable[index];
    if (!pEntry) {
      if (freeIndex == invalidIndex)
        freeIndex = index;
      bDone = true;
    } else if (pEntry == reinterpret_cast<PageInfo *>(&DAT_143846d84)) {
      if (freeIndex == invalidIndex)
        freeIndex = index;
    } else if (pEntry->uiData == auiPageIndex) {
      pInfo = pEntry;
      if (pInfo->uiFlags & PageInfo::kOnLRU) {
        RemoveFromLRU(pInfo);
        pInfo->uiFlags |= 1;
      } else {
        pInfo->uiFlags += static_cast<unsigned>(auiToAcquireIfCached);
      }
      bSuccess = true;
      aruiCached = 1;
      aruiDirtyIndex = 0;
      bDone = bSuccess;
    }
    index = (index * 5 + 1) & mask;
  } while (--count && !bDone);

  if (!pInfo) {
    pInfo = GetPage(aruiDirtyIndex);
    if (pInfo) {
      pInfo->uiFlags = PageInfo::kActive | 1;
      pInfo->uiData = static_cast<unsigned>(auiPageIndex);
      ppTable[freeIndex] = pInfo;
      ++uiActiveCount;
      aruiCached = 0;
      bSuccess = true;
    }
  }

  arpPage = pInfo;
  return bSuccess;
}
}
}   // namespace f4m_141b59640

// @f4 0x141b59810
namespace f4m_141b59810 {
namespace BSBTreeFile {
struct PageInfo;
}
extern BSBTreeFile::PageInfo DAT_143846d84;
namespace BSBTreeFile {
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};
class PageInfoTable
{
public:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;
    bool FUN_141b59810(PageInfo*& arpPage, unsigned long long auiPageIndex, unsigned long long& aruiDirtyIndex);
private:
    PageInfo* PopLRU();
};
// src: PC_PDB_2019 0x141b59810
bool PageInfoTable::FUN_141b59810(PageInfo*& arpPage, unsigned long long auiPageIndex, unsigned long long& aruiDirtyIndex)
{
    PageInfo* pPage = pAvail;
    if (pPage)
    {
        pAvail = pPage->pLeft;
        pPage->pLeft = 0;
        aruiDirtyIndex = 0;
    }
    else
    {
        pPage = PopLRU();
        if (pPage)
        {
            unsigned int d = (pPage->uiFlags & 0x80000000) ? pPage->uiData : 0;
            aruiDirtyIndex = d;
        }
    }
    bool bResult = false;
    if (pPage)
    {
        unsigned int uiSize = uiTableSize;
        unsigned int uiMask = uiSize - 1;
        unsigned int uiIndex = (unsigned int)auiPageIndex & uiMask;
        do
        {
            PageInfo* pExisting = ppTable[uiIndex];
            if (!pExisting || pExisting == &DAT_143846d84)
            {
                pPage->uiFlags = 0x20000001;
                pPage->uiData = (unsigned int)auiPageIndex;
                ppTable[uiIndex] = pPage;
                ++uiActiveCount;
                bResult = true;
            }
            else
            {
                uiIndex = (uiIndex * 5 + 1) & uiMask;
            }
            --uiSize;
        } while (uiSize && !bResult);
    }
    arpPage = pPage;
    return bResult;
}
}
}   // namespace f4m_141b59810

// @f4 0x141b59900
namespace f4m_141b59900 {
namespace BSBTreeFile
{
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};

class PageInfoTable
{
public:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;

    void ReleaseInfo(PageInfo*& arpPage);
};

// src: PC_PDB_2019 0x141b59900
void PageInfoTable::ReleaseInfo(PageInfo*& arpPage)
{
    unsigned int uiFlags = arpPage->uiFlags - 1;
    if ((uiFlags & 0x0FFFFFFFu) == 0)
    {
        if ((uiFlags & 0x10000000u) != 0)
        {
            arpPage->uiFlags = 0;
            arpPage->pLeft = pAvail;
            pAvail = arpPage;
        }
        else
        {
            if (pLRU)
            {
                arpPage->pRight = pLRU;
                arpPage->pLeft = pLRU->pLeft;
                pLRU->pLeft->pRight = arpPage;
                pLRU->pLeft = arpPage;
            }
            else
            {
                arpPage->pLeft = arpPage->pRight = arpPage;
                pLRU = arpPage;
            }
            uiDirtyOnLRU += (uiFlags >> 31);
            arpPage->uiFlags = uiFlags | 0x40000000u;
        }
        arpPage = 0;
    }
    else
    {
        arpPage->uiFlags = uiFlags;
    }
}
}
}   // namespace f4m_141b59900

// @f4 0x141b599b0
namespace f4m_141b599b0 {
namespace BSBTreeFile
{
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    uint32_t uiFlags;
    uint32_t uiData;
};

class PageInfoTable
{
public:
    void RemoveUnusedDirtyPages(PageInfo const*& arpHead, bool abSort);

private:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    uint32_t uiTableSize;
    uint32_t uiActiveCount;
    uint32_t uiDirtyOnLRU;
};
}

extern unsigned int DAT_143846d84;

// src: PC_PDB_2019 0x141b599b0
void BSBTreeFile::PageInfoTable::RemoveUnusedDirtyPages(PageInfo const*& arpHead, bool abSort)
{
    uint32_t remaining = uiDirtyOnLRU;
    PageInfo* pl = 0;

    if (remaining != 0)
    {
        PageInfo* page = pLRU;
        PageInfo* sentinel = reinterpret_cast<PageInfo*>(&DAT_143846d84);
        do
        {
            PageInfo* next = page->pRight;
            if ((page->uiFlags & 0x40000000u) != 0)
            {
                const uint32_t mask = uiTableSize - 1;
                uint32_t slot = page->uiData & mask;
                bool found = false;
                do
                {
                    if (ppTable[slot] == page)
                    {
                        ppTable[slot] = sentinel;
                        --uiActiveCount;
                        found = true;
                    }
                    slot = (slot * 5 + 1) & mask;
                } while (!found);

                PageInfo* nextNode = page->pRight;
                if (nextNode == page)
                    pLRU = 0;
                else
                {
                    if (pLRU == page)
                        pLRU = nextNode;
                    nextNode->pLeft = page->pLeft;
                    page->pLeft->pRight = nextNode;
                }
                page->uiFlags &= ~0x40000000u;
                page->pLeft = 0;
                page->pRight = 0;
                uiDirtyOnLRU -= page->uiFlags >> 31;
                page->pLeft = pl;
                pl = page;
                page->uiFlags = 0;
                --remaining;
            }
            page = next;
        } while (remaining != 0);

        if (!abSort || pl == 0)
        {
            arpHead = pl;
            return;
        }

        PageInfo* output;

        uint32_t width = 1;
        for (;;)
        {
            PageInfo** tail = &output;
            output = 0;
            uint32_t runPairs = 0;
            while (pl != 0)
            {
                PageInfo* rightRun = pl;

                uint32_t leftCount = 0;
                uint32_t rightCount = width;
                uint32_t steps = width;
                ++runPairs;
                do
                {
                    rightRun = rightRun->pLeft;
                    ++leftCount;
                    --steps;
                } while (steps != 0 && rightRun != 0);

                while (leftCount || (rightCount && rightRun))
                {
                    PageInfo* node;
                    if (!leftCount)
                    {
                        node = rightRun;
                        rightRun = rightRun->pLeft;
                        --rightCount;
                    }
                    else if (!rightCount || !rightRun)
                    {
                        node = pl;
                        pl = pl->pLeft;
                        --leftCount;
                    }
                    else if (pl->uiData < rightRun->uiData)
                    {
                        node = pl;
                        pl = pl->pLeft;
                        --leftCount;
                    }
                    else
                    {
                        node = rightRun;
                        rightRun = rightRun->pLeft;
                        --rightCount;
                    }
                    *tail = node;
                    tail = &node->pLeft;
                }
                pl = rightRun;
            }
            width += width;
            *tail = 0;
            if (runPairs == 1)
                break;
            pl = output;
        }
        arpHead = output;
    }
    else
        arpHead = 0;
}
}   // namespace f4m_141b599b0

// @f4 0x141b59bc0
namespace f4m_141b59bc0 {
struct CacheNode
{
    CacheNode* next;
    CacheNode* previous;
    uint32_t flags;
    uint32_t key;

    uint32_t GetKey() const
    {
        return (flags & 0x80000000u) ? key : 0;
    }
};

struct NodeCache
{
    CacheNode* freeNodes;
    CacheNode* leastRecent;

    CacheNode* FUN_141b59bc0(size_t& previousKey);
};

CacheNode* FUN_141b59c30(NodeCache* cache);

CacheNode* NodeCache::FUN_141b59bc0(size_t& previousKey)
{
    CacheNode* node = freeNodes;
    if (node)
    {
        freeNodes = node->next;
        node->next = 0;
        previousKey = 0;
    }
    else
    {
        node = FUN_141b59c30(this);
        if (node)
            previousKey = node->GetKey();
    }
    return node;
}
}   // namespace f4m_141b59bc0

// @f4 0x141b59c30
namespace f4m_141b59c30 {
// Cached entry: ring links, state flags (bit 30 queued, bit 31 pinned) and its hash.
struct CacheEntry
{
    CacheEntry* prev;
    CacheEntry* next;  // 0x08
    uint32_t flags;    // 0x10
    uint32_t hash;     // 0x14
};

// Placeholder stored in a hash slot whose entry was removed.
extern uint32_t DAT_143846d84;

// Cache: a ring of queued entries plus an open-addressed table of them.
struct EntryCache
{
    uint64_t unk00;
    CacheEntry* head;       // 0x08
    CacheEntry** slots;     // 0x10
    uint64_t unk18;
    uint32_t capacity;      // 0x20
    uint32_t used;          // 0x24
    uint32_t pinnedCount;   // 0x28

    CacheEntry* FUN_141b59c30();
};

// Takes the entry at the head of the ring out of the table and the ring and returns it (null when empty).
CacheEntry* EntryCache::FUN_141b59c30()
{
    CacheEntry* entry = head;
    if (entry)
    {
        uint32_t mask = capacity - 1;
        uint32_t index = entry->hash & mask;
        bool removed = false;
        do
        {
            if (slots[index] == entry)
            {
                slots[index] = reinterpret_cast<CacheEntry*>(&DAT_143846d84);
                --used;
                removed = true;
            }
            index = (index * 5 + 1) & mask;
        } while (!removed);

        CacheEntry* next = entry->next;
        if (next == entry)
        {
            head = 0;
        }
        else
        {
            if (head == entry)
                head = next;
            next->prev = entry->prev;
            entry->prev->next = next;
        }
        entry->flags &= ~0x40000000u;
        entry->next = 0;
        entry->prev = 0;
        pinnedCount -= entry->flags >> 31;
    }
    return entry;
}
}   // namespace f4m_141b59c30

// @f4 0x141b59d30
namespace f4m_141b59d30 {
// The open-addressed slot table: the slot block at 0x10, the capacity at 0x20
// (a power of two) and the live count at 0x24.  src: reasoned name
struct HashSlotTable {
    unsigned char pad00[0x10];
    void** slots;                    // 0x10
    unsigned char pad18[0x20 - 0x18];
    uint32_t capacity;               // 0x20
    uint32_t count;                  // 0x24
};

// The key object as far as removal needs it: its stored hash at 0x14.
// src: reasoned name
struct HashKey {
    unsigned char pad00[0x14];
    uint32_t hash;                   // 0x14
};

// The vacated-slot marker object.  src: reasoned name (its first dword is
// 0xDEADBEEF and slot pointers are compared by identity)
extern "C" unsigned char DAT_143846d84[];

// Removes the key from the open-addressed table.  src: reasoned name
void FUN_141b59d30(HashSlotTable* self, HashKey* key)
{
    uint32_t mask = self->capacity - 1;
    uint32_t index = key->hash & mask;
    bool removed = false;

    do {
        if (self->slots[index] == key) {
            self->slots[index] = DAT_143846d84;
            --self->count;
            removed = true;
        }

        index = (index * 5 + 1) & mask;
    } while (!removed);
}
}   // namespace f4m_141b59d30

// @f4 0x141b59d90
namespace f4m_141b59d90 {
// A small record whose first field is a 32-bit value.
struct Record
{
    unsigned int value;
};

// src: reasoned name (assigns the value and returns the record).
Record* FUN_141b59d90(Record* self, unsigned int unused, unsigned int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141b59d90

// @f4 0x141b59da0
namespace f4m_141b59da0 {
// Does nothing (an empty override or callback).
void FUN_141b59da0()
{
}
}   // namespace f4m_141b59da0

// @f4 0x141b59db0
namespace f4m_141b59db0 {
void* FUN_141b59dd0(void* a, void* b, void* c, int* done);

// src: reasoned; sets *done, then forwards everything to FUN_141b59dd0. Name unknown.
void* FUN_141b59db0(void* a, void* b, void* c, int* done)
{
    *done = 1;
    return FUN_141b59dd0(a, b, c, done);
}
}   // namespace f4m_141b59db0

// @f4 0x141b59dd0
namespace f4m_141b59dd0 {
struct MemoryManager;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* apManager, int32_t* apState);
void* FUN_141b0efd0(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AllocationContextScope {
    int32_t iPrevious;

    void Enter(int32_t aiContext) {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }

    void Leave() {
        DAT_146a8c9c0 = iPrevious;
    }
};

struct MemoryPager {
    uint32_t uiPageSize;
};

bool FUN_141b59dd0(MemoryPager* apPager, void*& arpPage, uint64_t& aruiPageIndex) {
    AllocationContextScope kScope;
    kScope.Enter(9);
    MemoryManager* pManager = GetMemoryManager();
    void* pPage = FUN_141b0efd0(pManager, apPager->uiPageSize, 0x80, true);
    arpPage = pPage;
    aruiPageIndex = reinterpret_cast<uint64_t>(pPage);
    kScope.Leave();
    return pPage != 0;
}
}   // namespace f4m_141b59dd0

// @f4 0x141b59e80
namespace f4m_141b59e80 {
struct MemoryManager;
struct HeapAllocator;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t active)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = active;
    }

    void Leave() const { DAT_146a8c9c0 = previous; }
};

inline void FreeAligned(void* allocation)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, allocation, true);
}

void FUN_141b59e80(HeapAllocator*, void* allocation)
{
    AllocationContextScope scope;
    scope.Enter(9);
    FreeAligned(allocation);
    scope.Leave();
}
}   // namespace f4m_141b59e80

// @f4 0x141b59f10
namespace f4m_141b59f10 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

extern "C" int FUN_141b59f10(const char* path, uint8_t flag)
{
    const char* rbx = path;
    if (path[1] == ':') {
        rbx = path + 3;
    }
    if (*rbx == '\\') {
        ++rbx;
    }
    if (_strnicmp(rbx, "data\\", 5) == 0) {
        rbx += 5;
    }
    if (flag != 0) {
        if (_strnicmp(rbx, "textures\\", 9) == 0) {
            rbx += 9;
        }
    }
    return static_cast<int>(rbx - path);
}
}   // namespace f4m_141b59f10

// @f4 0x141b59fa0
namespace f4m_141b59fa0 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl _strlwr_s(char* str, size_t size);

// src: PC_PDB_2019 0x141b59fa0
bool StandardizeTexturePath(char const* apInPath, char* apOutPath, unsigned int aiOutSize)
{
    apOutPath[0] = 0;
    const char* path = apInPath;
    const char* current = apInPath;
    unsigned int outSize = aiOutSize;

    if (apInPath[1] == ':')
        current = apInPath + 3;
    if (*current == '\\')
        ++current;
    if (_strnicmp(current, "data\\", 5) == 0)
        current += 5;

    unsigned int skip = (unsigned int)(current - path);
    strcat_s(apOutPath, outSize, path + skip);
    _strlwr_s(apOutPath, outSize);
    return true;
}
}   // namespace f4m_141b59fa0
