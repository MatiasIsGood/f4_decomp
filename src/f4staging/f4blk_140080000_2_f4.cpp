// src/f4staging/f4blk_140080000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140082240
namespace f4m_140082240 {
// src: PC_PDB_2019 0x140082240 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policies)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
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
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the read-lock and write-lock policies of the shared header's
// BSAutoLock
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (members, the destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (members; the size, 0x18)
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods; the size, 0x28). The lock
// is locked through a const list as well, so it is mutable.
class ExtraDataList
{
public:
    void RemoveAllCopyableExtra(bool abDelete);
    void AddExtraCopy(BSExtraData* apCopy);
    void CopyList(const ExtraDataList* apCopy);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// Makes this list a copy of another (in the game's extra data memory context, with the other list locked for reading
// and this one for writing): the copyable extra data are removed first, then a copy of each of the other list's extra
// data is added. The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::CopyList(const ExtraDataList* apCopy)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> copyLock(apCopy->ExtraRWLock);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    RemoveAllCopyableExtra(true);
    if (apCopy)
    {
        for (BSExtraData* pExtra = apCopy->ExtraData.pHead; pExtra; pExtra = pExtra->pNext)
            AddExtraCopy(pExtra);
    }
}
}   // namespace f4m_140082240

// @f4 0x140082310
namespace f4m_140082310 {
// src: PC_PDB_2019 0x140082310
// ExtraDataList::DuplicateExtraListForContainer (Shared/ExtraData/ExtraDataList.cpp): copies into this list the extra
// data of apCopy that an item keeps when it moves into a container, holding apCopy's lock for reading and this list's
// lock for writing, with the extra-data memory context set.

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    uint8_t GetType() const { return cType; }

    void* pVtable;             // 00
    BSExtraData* pNext;        // 08
    uint16_t usFlags;          // 10
    uint8_t cType;             // 12
};

// src: PC_PDB_2019 (BaseExtraList, reduced)
class BaseExtraList
{
public:
    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pFlags;           // 10
};

// src: PC_PDB_2019 (ExtraDataList, 40 bytes)
class ExtraDataList
{
public:
    enum
    {
        kMemoryContextExtraData = 0x5E
    };

    void AddExtraCopy(BSExtraData* apExtra);
    void DuplicateExtraListForContainer(ExtraDataList* apCopy);

    volatile uint32_t uiRefCount;     // 00 BSIntrusiveRefCounted
    BaseExtraList ExtraData;          // 08
    BSReadWriteLock ExtraRWLock;      // 20
};

void ExtraDataList::DuplicateExtraListForContainer(ExtraDataList* apCopy)
{
    BSAutoReadLock readLock(&apCopy->ExtraRWLock);
    BSAutoWriteLock writeLock(&ExtraRWLock);
    MemoryContextScope memoryContext(kMemoryContextExtraData);
    for (BSExtraData* pExtra = apCopy->ExtraData.pHead; pExtra; pExtra = pExtra->pNext)
    {
        switch (pExtra->GetType())
        {
        case 0x0C:
        case 0x1C:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x27:
        case 0x28:
        case 0x2E:
        case 0x2F:
        case 0x35:
        case 0x3D:
        case 0x3E:
        case 0x46:
        case 0x49:
        case 0x88:
        case 0x8E:
        case 0x96:
        case 0x99:
        case 0x9B:
        case 0x9F:
        case 0xC9:
            AddExtraCopy(pExtra);
            break;
        default:
            break;
        }
    }
}
}   // namespace f4m_140082310

// @f4 0x140082610
namespace f4m_140082610 {
// src: PC_PDB_2019 0x140082610 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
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
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_FLAGS = 0xa0
};

// src: PDB 1.10.155 (the flag values this function uses, with their literal values)
enum EXTRA_FLAGS_ENUM
{
    EXTRA_FLAGS_SHOULD_CLEAR_MASK = 13,
    EXTRA_FLAGS_DO_NOT_CLEAR_MASK = 0x20
};

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the write-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (members, the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (member, QFlag and SetFlag with their parameters; the size, 0x20). QFlag and SetFlag as the game's
// own copies show them (0x1400b3ab0, 0x1400b5e30).
class ExtraFlags : public BSExtraData
{
public:
    bool QFlag(EXTRA_FLAGS_ENUM aeFlag) const { return (uiFlags & aeFlag) != 0; }

    void SetFlag(EXTRA_FLAGS_ENUM aeFlag, bool abSet)
    {
        if (abSet)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }

    unsigned int uiFlags;
};

// src: PDB 1.10.155 (members, ClearHasExtra and its parameter; the size, 0x18). ClearHasExtra as the game's own copy
// shows it (0x14007fea0): the type's bit in the flag bytes is cleared.
class BaseExtraList
{
public:
    void ClearHasExtra(unsigned char acType)
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                pFlags[uiIndex] &= ~(1 << (acType & 7));
        }
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, the enumeration, ShouldClearFor,
// ClearListFor and their parameters; the size, 0x28)
class ExtraDataList
{
public:
    enum CLEAR_FOR
    {
        CF_CONTAINER = 0,
        CF_REFERENCE = 1
    };

    static bool ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor);
    void ClearListFor(CLEAR_FOR aeFor);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Takes out of the list (locked for writing, in the game's extra data memory context) every extra data that should be
// cleared for the given use, and the flag data that does not carry the do-not-clear flag; flag data that does has its
// clearable flags dropped and stays. Each removed one has its type's flag cleared, the tail kept right, and is deleted.
// The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::ClearListFor(CLEAR_FOR aeFor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSExtraData** ppLink = &ExtraData.pHead;
    for (BSExtraData* pExtra = *ppLink; pExtra; pExtra = *ppLink)
    {
        ExtraFlags* pFlagData = pExtra->cEtype == EXTRA_FLAGS ? static_cast<ExtraFlags*>(pExtra) : 0;
        if (ShouldClearFor(static_cast<EXTRA_DATA_TYPE>(pExtra->cEtype), aeFor) ||
            (pFlagData && !pFlagData->QFlag(EXTRA_FLAGS_DO_NOT_CLEAR_MASK)))
        {
            if (&pExtra->pNext == ExtraData.ppTail)
                ExtraData.ppTail = ppLink;
            *ppLink = pExtra->pNext;
            ExtraData.ClearHasExtra(pExtra->cEtype);
            delete pExtra;
        }
        else
        {
            if (pFlagData)
                pFlagData->SetFlag(EXTRA_FLAGS_SHOULD_CLEAR_MASK, false);
            ppLink = &pExtra->pNext;
        }
    }
}
}   // namespace f4m_140082610

// @f4 0x140082770
namespace f4m_140082770 {
class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData* apRhs) const;		// vtable +0x08
	virtual bool IsNotEqual(const BSExtraData* apRhs) const;		// vtable +0x10

	// Extras of different types never compare equal.
	bool Compare(const BSExtraData* apRhs) const
	{
		bool bResult = true;
		if (type == apRhs->type)
			bResult = CompareImpl(apRhs);
		return bResult;
	}

	BSExtraData* pNext;		// +0x08
	uint16_t usFlags;		// +0x10
	uint8_t type;			// +0x12
	uint8_t ucPad;			// +0x13
};

class BSIntrusiveRefCounted
{
public:
	volatile uint32_t RefCount;	// +0x00
};

class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiReaderThread;	// +0x00
	uint32_t uiReaderCount;		// +0x04
};

class BSAutoReadLock
{
public:
	BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
	~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

	BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
	BSExtraData* pFirst;		// +0x00
	uint64_t ullUnk08;		// +0x08
	uint64_t ullUnk10;		// +0x10
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	bool CompareList(const ExtraDataList& arCompare, bool (*apQualifyingFn)(const BSExtraData*)) const;
	BSExtraData* GetExtraData(uint8_t aeType) const;

	BaseExtraList ExtraData;			// +0x08
	mutable BSReadWriteLock ExtraRWLock;		// +0x20
};

// The default extra-data filter, which CompareList recognises by address.
extern "C" bool DAT_1400a2330(const BSExtraData* apExtraData);

// src: PC_PDB_2019 0x140082770
bool ExtraDataList::CompareList(const ExtraDataList& arCompare, bool (*apQualifyingFn)(const BSExtraData*)) const
{
	bool bDifferent = (this != &arCompare);
	bool bDefaultFn = (apQualifyingFn == DAT_1400a2330);
	if (bDifferent)
	{
		const ExtraDataList* pThis = this;
		const ExtraDataList* pOther = &arCompare;
		BSAutoReadLock otherLock(&arCompare.ExtraRWLock);
		BSAutoReadLock thisLock(&ExtraRWLock);

		bool bSecondPass = false;
		bDifferent = false;
		for (;;)
		{
			for (const BSExtraData* pData = pThis->ExtraData.pFirst; pData && !bDifferent; pData = pData->pNext)
			{
				if (!apQualifyingFn(pData))
					continue;

				const BSExtraData* pFound = pOther->GetExtraData(pData->type);
				bDifferent = !pFound || (bDefaultFn ? pFound->IsNotEqual(pData) : pFound->Compare(pData));
			}
			if (bSecondPass || bDifferent)
				break;

			// Second pass: the same walk with the two lists exchanged.
			bSecondPass = true;
			const ExtraDataList* pTemp = pOther;
			pOther = pThis;
			pThis = pTemp;
		}
	}
	return bDifferent;
}
}   // namespace f4m_140082770
