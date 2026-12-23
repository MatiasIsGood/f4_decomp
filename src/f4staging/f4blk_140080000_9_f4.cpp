// src/f4staging/f4blk_140080000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1400894f0
namespace f4m_1400894f0 {
class BGSMessage;
class TESQuest;
class TESBoundObject;
class BGSObjectInstanceExtra;
class TBO_InstanceData;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pObject;
    RefCount* pRefCount;
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    uint32_t flags;
    uint32_t reserved;
    uint16_t type;
    uint8_t typeIndex;
    uint8_t padding[5];
};

// Restores the thread's allocation context when this scope ends.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context)
        : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

class BGSObjectInstanceExtra : public BSExtraData {};

class ExtraTextData : public BSExtraData {
public:
    uint8_t reservedText[8];
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
};

class ExtraTextDisplayData : public BSExtraData {
public:
    uint8_t reservedDisplay[8];
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> instanceData;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* UnlinkExtra(uint8_t type);

    BSSimpleList<BSExtraData*> extraList;
    uint32_t count;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    BSSpinLock lock;
};

template <>
struct BSAutoLockDefaultPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& lock) { lock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& lock) { lock.UnlockWrite(); }
};

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    void ClearMatchingTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, TESBoundObject* apObject);
    void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra* apInstanceExtra,
        TESBoundObject* apObject,
        const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& aInstanceData);

    BaseExtraList Extra;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x1400894f0
void ExtraDataList::ClearMatchingTextData(BGSMessage* apDisplayNameText,
    TESQuest* apOwnerQuest, TESBoundObject* apObject)
{
    ScopedMemoryContext context(0x5e);

    ExtraTextData* pTextData = static_cast<ExtraTextData*>(GetExtraData(0x99));
    if (pTextData && pTextData->pDisplayNameText == apDisplayNameText &&
        pTextData->pOwnerQuest == apOwnerQuest) {
        {
            BSAutoLock<BSReadWriteLock> lock(ExtraRWLock);
            BSExtraData* pRemoved = Extra.UnlinkExtra(pTextData->typeIndex);
            if (pRemoved)
                delete pRemoved;
        }

        if (apObject) {
            BGSObjectInstanceExtra* pInstanceExtra =
                static_cast<BGSObjectInstanceExtra*>(Extra.GetExtraData(0x35));
            ExtraTextDisplayData* pDisplayData =
                static_cast<ExtraTextDisplayData*>(Extra.GetExtraData(0xba));
            if (pInstanceExtra && pDisplayData)
                SetDisplayNameFromInstanceData(pInstanceExtra, apObject, pDisplayData->instanceData);
        }
    }
}
}   // namespace f4m_1400894f0

// @f4 0x140089910
namespace f4m_140089910 {
// src: PC_PDB_2019 0x140089910

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class TESForm {
public:
    char pad[0x20];
};

class TESObjectCELL : public TESForm {
public:
    char padCell[0xd0];
};

class BSExtraData {
public:
    virtual ~BSExtraData() throw();
    BSExtraData* next;     // +0x08
    uint16_t flags;        // +0x10
    uint8_t type;          // +0x12
    uint8_t pad13[5];      // +0x13
};

class ExtraLargeRefOwnerCells : public BSExtraData {
public:
    void RemoveOwner(TESForm* apForm) throw();

    BSTArrayHeapAllocator alloc; // +0x18
    BSTArrayBase base;           // +0x28
};

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t threadID;
    uint32_t lockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType) throw();
    BSExtraData* pData;
    char pad[0x10];
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
    void RemoveLargeRefOwnerCell(TESObjectCELL* apCell);

    BaseExtraList ExtraData;     // +0x08
    BSReadWriteLock ExtraRWLock; // +0x20
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

void ExtraDataList::RemoveLargeRefOwnerCell(TESObjectCELL* apCell)
{
    AutoAllocContext ctx(0x5e);
    if (apCell) {
        ExtraLargeRefOwnerCells* extra = static_cast<ExtraLargeRefOwnerCells*>(GetExtraData(0xa5));
        if (extra) {
            extra->RemoveOwner(apCell);
            if (extra->base.size == 0) {
                BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ExtraRWLock);
                delete ExtraData.UnlinkExtra(extra->type);
            }
        }
    }
}
}   // namespace f4m_140089910

// @f4 0x1400899e0
namespace f4m_1400899e0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_Keywords = 0x0c
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class BGSKeyword;

// src: PC_PDB_2019 (class name)
class ExtraKeywords : public BSExtraData {
public:
    ExtraKeywords();
    virtual ~ExtraKeywords();

    void AddOverride(const BGSKeyword& arKeyword, bool aKeywordAdded);

    char pad18[0x38 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddKeywordOverride(const BGSKeyword& arKeyword, bool aKeywordAdded);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400899e0
void ExtraDataList::AddKeywordOverride(const BGSKeyword& arKeyword, bool aKeywordAdded)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraKeywords* pExtra = static_cast<ExtraKeywords*>(ExtraData.GetByType(kExtraData_Keywords));
    if (!pExtra) {
        pExtra = new ExtraKeywords();
        ExtraData.AddExtra(pExtra);
    }
    pExtra->AddOverride(arKeyword, aKeywordAdded);
}
}   // namespace f4m_1400899e0

// @f4 0x140089b00
namespace f4m_140089b00 {
class BGSKeyword; // src: PC_PDB_2019 0x140089b00

// src: PC_PDB_2019 0x140089b00
class BSIntrusiveRefCounted {
protected:
    uint32_t refCount; // src: reasoned name
};

// src: PC_PDB_2019 0x140089b00
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread; // src: reasoned name
    uint32_t lockCount; // src: reasoned name
};

// src: PC_PDB_2019 (write-lock policy symbols)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next; // src: reasoned name
    uint16_t flags; // src: reasoned name
    uint8_t type; // src: reasoned name
};

// src: RTTI
class ExtraKeywords : public BSExtraData {
public:
    enum { TYPE = 0xC }; // src: reasoned name

    void RemoveOverride(const BGSKeyword& arKeyword); // src: PC_PDB_2019 0x1400c5120

    BSTArrayHeapAllocator overrideStorage; // src: reasoned name
    BSTArrayBase overrides; // src: reasoned name
};

// src: reasoned name
struct ExtraPresence {
    uint8_t firstTypes;
    uint8_t nextTypes;

    bool HasKeywords() const { // src: reasoned name
        uint8_t bits = nextTypes;
        bits >>= ExtraKeywords::TYPE % 8;
        bits &= 1;
        return bits != 0;
    }
};

// src: PC_PDB_2019 0x140089b00
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type); // src: PC_PDB_2019 0x140080530

    ExtraKeywords* GetKeywordData() const { // src: reasoned name
        ExtraKeywords* keywords = nullptr;
        for (BSExtraData* extra = HasKeywords() ? head : nullptr; extra && !keywords; extra = extra->next) {
            if (extra->type == ExtraKeywords::TYPE) {
                keywords = static_cast<ExtraKeywords*>(extra);
            }
        }
        return keywords;
    }

    bool HasKeywords() const { // src: reasoned name
        if (presence) {
            return presence->HasKeywords();
        }
        return false;
    }

    BSExtraData* head; // src: reasoned name
    BSExtraData** tail; // src: reasoned name
    ExtraPresence* presence; // src: reasoned name
};

// src: PC_PDB_2019 0x140089b00
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    void RemoveKeywordOverride(const BGSKeyword& arKeyword);

private:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140089b00
void ExtraDataList::RemoveKeywordOverride(const BGSKeyword& arKeyword) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ExtraRWLock);
    ExtraKeywords* keywords = ExtraData.GetKeywordData();
    if (keywords) {
        keywords->RemoveOverride(arKeyword);
        if (keywords->overrides.size == 0) {
            delete ExtraData.UnlinkExtra(keywords->type);
        }
    }
}
}   // namespace f4m_140089b00

// @f4 0x140089bc0
namespace f4m_140089bc0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESForm;
class BGSKeyword;

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;  // +0x08
    uint16_t unk10;
    uint8_t type;        // +0x12
};

class ExtraKeywords : public BSExtraData
{
public:
    bool GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;
};

struct PresenceBitfield
{
    uint8_t bits[0x18];

    bool HasType(uint32_t type) const { return (bits[type >> 3] >> (type & 7)) & 1; }
};

class BaseExtraList
{
public:
    bool HasType(uint32_t type) const
    {
        if (!pPresence)
            return false;
        return pPresence->HasType(type);
    }
    BSExtraData* GetByType(uint32_t type) const
    {
        BSExtraData* found = 0;
        if (HasType(type))
        {
            for (BSExtraData* data = pHead; data && !found; data = data->pNext)
            {
                if (data->type == type)
                    found = data;
            }
        }
        return found;
    }

    BSExtraData* pHead;           // +0x00
    BSExtraData** ppTail;         // +0x08
    PresenceBitfield* pPresence;  // +0x10
};

class BSIntrusiveRefCounted
{
public:
    volatile uint32_t uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool GetKeywordOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;

    BaseExtraList ExtraData;                  // +0x08
    mutable BSReadWriteLock ExtraRWLock;      // +0x20
};

// src: PC_PDB_2019 0x140089bc0
bool ExtraDataList::GetKeywordOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
    const ExtraKeywords* keywords = static_cast<const ExtraKeywords*>(ExtraData.GetByType(0xC));
    bool result = keywords && keywords->GetOverride(arKeyword, arKeywordAdded);
    return result;
}
}   // namespace f4m_140089bc0

// @f4 0x140089c70
namespace f4m_140089c70 {
class BGSKeyword;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>: the read-lock policy of the scoped guard).
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 (class BSIntrusiveRefCounted, 4 bytes: the reference count).
class BSIntrusiveRefCounted
{
public:
	volatile uint32_t uiRefCount;
};

// One entry of an extra data list: a singly linked list node with a type byte.
class BSExtraData
{
public:
	virtual ~BSExtraData();

	BSExtraData* pNext;
	uint16_t usFlags;
	uint8_t ucType;
};

// src: PC_PDB_2019 (class ExtraKeywords: the keyword overrides of a reference).
class ExtraKeywords : public BSExtraData
{
public:
	bool ApplyOverrides(const BGSKeyword& arKeyword, bool aAlreadyFound) const;
};

enum
{
	EXTRA_KEYWORDS = 0x0C,
	EXTRA_PRESENCE_BYTES = 0x1B
};

// src: PC_PDB_2019 (class BaseExtraList, 0x18 bytes: the list head, the tail link and the presence bitfield).
class BaseExtraList
{
public:
	bool HasExtra(uint8_t aType) const
	{
		if (!pPresence)
			return false;
		const uint32_t uiIndex = aType >> 3;
		if (uiIndex >= EXTRA_PRESENCE_BYTES)
			return false;
		return ((pPresence[uiIndex] >> (aType & 7)) & 1) != 0;
	}

	BSExtraData* GetExtraData(uint8_t aType) const
	{
		BSExtraData* pFound = 0;
		if (HasExtra(aType))
		{
			for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
			{
				if (pExtra->ucType == aType)
					pFound = pExtra;
			}
		}
		return pFound;
	}

	BSExtraData* pHead;
	BSExtraData** ppTail;
	uint8_t* pPresence;
};

// src: PC_PDB_2019 (class ExtraDataList, 0x28 bytes: base BSIntrusiveRefCounted, ExtraData at 8, ExtraRWLock at 0x20).
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	bool ApplyKeywordOverrides(const BGSKeyword& arKeyword, bool aAlreadyFound) const;

	BaseExtraList ExtraData;
	mutable BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140089c70
bool ExtraDataList::ApplyKeywordOverrides(const BGSKeyword& arKeyword, bool aAlreadyFound) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
	const ExtraKeywords* pKeywords = static_cast<const ExtraKeywords*>(ExtraData.GetExtraData(EXTRA_KEYWORDS));
	if (pKeywords)
	{
		if (pKeywords->ApplyOverrides(arKeyword, aAlreadyFound))
			return true;
	}
	else if (aAlreadyFound)
	{
		return true;
	}
	return false;
}
}   // namespace f4m_140089c70

// @f4 0x140089dc0
namespace f4m_140089dc0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

enum EXTRA_DATA_TYPE {
    kExtraData_TextDisplayData = 0x99
};

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};

// src: PC_PDB_2019 (class name)
template <class T, int MAX, class Policy>
class BSStringT {
public:
    BSStringT() : pString(nullptr), sLen(0), sMax(0) {}
    ~BSStringT()
    {
        T* pData = pString;
        if (pData) {
            MemoryManager::GetSingleton().Deallocate(pData, false);
        }
    }

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;            // 00
    unsigned short sLen;   // 08
    unsigned short sMax;   // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name).  Reasoned fields.
class ExtraTextDisplayData : public BSExtraData {
public:
    ExtraTextDisplayData();
    virtual ~ExtraTextDisplayData();

    // A name set by the player or a quest wins over a generated one.
    bool HasCustomName() const { return (usFlags & 1) || pDisplayName || pOwnerQuest; }

    char pad18[0x20 - 0x18];
    const char* pDisplayName;  // 20
    void* pOwnerQuest;         // 28
    char pad30[0x48 - 0x30];
};

// ExtraTextDisplayData::SetCustomName (InitializeTextIfEmpty in the symbol map)
void FUN_1400c0b30(ExtraTextDisplayData* apExtra, const char* apName);

class TESBoundObject;
class TBO_InstanceData;

// src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class name)
class BGSObjectInstanceExtra {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apData, BSString& arName);
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra* pinstextra, TESBoundObject* apObject,
                                        const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& spdata);
};

// src: PC_PDB_2019 0x140089dc0
void ExtraDataList::SetDisplayNameFromInstanceData(
    BGSObjectInstanceExtra* pinstextra, TESBoundObject* apObject,
    const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& spdata)
{
    ExtraTextDisplayData* pExtra =
        static_cast<ExtraTextDisplayData*>(FUN_1400436a0(this, kExtraData_TextDisplayData));
    if (pExtra && pExtra->HasCustomName()) {
        return;
    }

    BSString kName;
    if (pinstextra->GenerateName(*apObject, spdata.get(), kName)) {
        if (!pExtra) {
            pExtra = new ExtraTextDisplayData();
            AddExtra(pExtra);
        }
        FUN_1400c0b30(pExtra, kName.c_str());
    } else {
        RemoveExtra(kExtraData_TextDisplayData);
    }
}
}   // namespace f4m_140089dc0
