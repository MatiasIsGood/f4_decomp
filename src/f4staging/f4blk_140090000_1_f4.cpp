// src/f4staging/f4blk_140090000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140091220
namespace f4m_140091220 {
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

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_OcclusionPlaneRefData = 0x72
};

class OcclusionPlaneLinkedRefData;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ExtraOcclusionPlaneRefData : public BSExtraData {
public:
    ExtraOcclusionPlaneRefData() : BSExtraData(kExtraData_OcclusionPlaneRefData) {}
    virtual ~ExtraOcclusionPlaneRefData();

    void Clear();

    OcclusionPlaneLinkedRefData* pData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* apData);
};

// src: PC_PDB_2019 0x140091220
void ExtraDataList::SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* apData)
{
    ScopedMemoryContext context(94);
    if (apData) {
        ExtraOcclusionPlaneRefData* pExtra = static_cast<ExtraOcclusionPlaneRefData*>(FUN_1400436a0(this, kExtraData_OcclusionPlaneRefData));
        if (pExtra) {
            pExtra->Clear();
        } else {
            pExtra = new ExtraOcclusionPlaneRefData();
            AddExtra(pExtra);
        }
        pExtra->pData = apData;
    } else {
        RemoveExtra(kExtraData_OcclusionPlaneRefData);
    }
}
}   // namespace f4m_140091220

// @f4 0x140091380
namespace f4m_140091380 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectREFR;
class BSMultiBoundRoom;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid reference handle

// src: PC_PDB_2019 (BSExtraData; the portal-linked rooms' handles at 0x18)
struct BSExtraData
{
    void* pVTable;
    BSExtraData* pNext;
    char cType[8];
    unsigned int* pLinkedRefs;   // 0x18 ExtraPortalRefData
};

// src: PC_PDB_2019 (BSPortal: the two rooms at 0x130 and 0x138)
class BSPortal
{
public:
    char cPortalData[0x130];
    BSMultiBoundRoom* pRooms[2];   // 0x130
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType) throw();
    unsigned int* FUN_1400a2800() throw();   // (anonymous namespace)::GetOrCreatePortalLinkedRefData
    BSPortal* GetPortal() throw();
    BSPointerHandle<TESObjectREFR> FUN_1400919e0() throw();   // ExtraDataList::GetMasterRoom (the map files it under another name)
    BSMultiBoundRoom* GetRoom() throw();

    void SetPortalLinkedRoomRef(int aiWhich, BSPointerHandle<TESObjectREFR> ahRef);
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100
};

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// Links one side of the portal to the room of a reference (through its master room reference when it has one).
// src: PC_PDB_2019 0x140091380
void ExtraDataList::SetPortalLinkedRoomRef(int aiWhich, BSPointerHandle<TESObjectREFR> ahRef)
{
    ScopedMemoryContext kContext(0x5e);
    unsigned int* pLinkedRefs;
    if (ahRef.kHandle.uiBits != DAT_1438cce04.kHandle.uiBits)
        pLinkedRefs = FUN_1400a2800();
    else
    {
        BSExtraData* pData = GetByType(0x73);
        pLinkedRefs = pData ? pData->pLinkedRefs : 0;
    }
    if (pLinkedRefs)
        pLinkedRefs[aiWhich] = ahRef.kHandle.uiBits;
    BSPortal* pPortal = GetPortal();
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    BSPointerHandle<TESObjectREFR> hmasterRoom = spref ? BSPointerHandle<TESObjectREFR>(spref->pExtraList->FUN_1400919e0()) : DAT_1438cce04;
    if (!hmasterRoom.kHandle.uiBits)
        hmasterRoom = ahRef;
    NiPointer<TESObjectREFR> spmasterRoomRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hmasterRoom, spmasterRoomRef);
    BSMultiBoundRoom* pRoom = spmasterRoomRef ? spmasterRoomRef->pExtraList->GetRoom() : 0;
    if (pPortal)
    {
        if (aiWhich == 0)
            pPortal->pRooms[0] = pRoom;
        else if (aiWhich == 1)
            pPortal->pRooms[1] = pRoom;
    }
}
}   // namespace f4m_140091380

// @f4 0x140091550
namespace f4m_140091550 {
// src: PC_PDB_2019 (reference handle types and base class).
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value; // src: reasoned from handle comparisons.
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->value = other.value;
        return *this;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// src: PC_PDB_2019 (room data and extra data class names).
class RoomRefData {
public:
    BSSimpleList<ObjectRefHandle> linkedPortals;
    BSSimpleList<ObjectRefHandle> linkedRooms;
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next; // src: reasoned from the extra data list structure.
    unsigned short flags;
    unsigned char type;
};

class ExtraRoomRefData : public BSExtraData {
public:
    RoomRefData* roomData; // src: reasoned from the linked room lookup.
};

// src: PC_PDB_2019 (extra data lookup and room link interface).
class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    void AddRoomLinkedRoomRef(ObjectRefHandle ahRef);
};

class MemoryManager;
extern MemoryManager DAT_1438cc980; // src: PC_PDB_2019 (cbuffer).
extern unsigned int DAT_1438cce00; // src: PC_PDB_2019 (uiinitFence).
extern unsigned int DAT_1438cce04;

// src: PC_PDB_2019 (allocator and initialization routines).
class MemoryManager {
public:
    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initFence);
};

extern "C" RoomRefData* FUN_1400a28f0(ExtraDataList* extraData);

// src: PC_PDB_2019 (memory context guard).
enum MEM_CONTEXT { kRoomLinkMemoryContext = 94 }; // src: reasoned from the room link allocation.

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context, bool = false, const char* = nullptr, int = 0)
        : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x140091550
void ExtraDataList::AddRoomLinkedRoomRef(ObjectRefHandle ahRef)
{
    AutoMemContext memoryContext(kRoomLinkMemoryContext);

    RoomRefData* roomData;
    if (ahRef.value != DAT_1438cce04) {
        roomData = FUN_1400a28f0(this);
    } else {
        const unsigned char roomRefDataType = 0x77;
        ExtraRoomRefData* extra = static_cast<ExtraRoomRefData*>(GetExtraData(roomRefDataType));
        roomData = extra ? extra->roomData : nullptr;
    }

    if (roomData) {
        typedef BSSimpleList<ObjectRefHandle> RoomLink;
        bool alreadyLinked = false;
        for (const RoomLink* entry = &roomData->linkedRooms; entry; entry = entry->m_pkNext) {
            if (entry->m_item.value == ahRef.value) {
                alreadyLinked = true;
                break;
            }
        }

        if (!alreadyLinked && ahRef.value != 0) {
            RoomLink* rooms = &roomData->linkedRooms;
            if (rooms->m_item.value == 0) {
                rooms->m_item = ahRef;
            } else {
                RoomLink* next = static_cast<RoomLink*>(MemoryManager::Instance().Allocate(sizeof(RoomLink), 0, false));
                if (next) {
                    new (next) RoomLink;
                    next->m_item = rooms->m_item;
                    next->m_pkNext = nullptr;
                } else {
                    next = nullptr;
                }
                next->m_pkNext = rooms->m_pkNext;
                rooms->m_pkNext = next;
                rooms->m_item = ahRef;
            }
        }
    }
}
}   // namespace f4m_140091550

// @f4 0x140091840
namespace f4m_140091840 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // MemoryManager init fence (2 = initialised)

// src: PC_PDB_2019 (class and member names)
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
    class ScrapHeap* GetThreadScrapHeap();

    // Temporary scrap-heap allocation released when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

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

// Read-locking policy for BSAutoLock.  src: PC_PDB_2019 (BSAutoReadLockPolicy)
template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// Write-locking policy for BSAutoLock.  src: PC_PDB_2019 (BSAutoWriteLockPolicy)
template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_RoomRefData = 0x77
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

typedef BSSimpleList<ObjectRefHandle> RefHandleList;
typedef void (*RefHandleListFunc)(RefHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<TESObjectREFR>>::Remove (bound in the shared symbol map)
void FUN_1400b4530(RefHandleList* apList, const ObjectRefHandle& arItem, RefHandleListFunc apFunc, void* apArg);

// src: PC_PDB_2019 (class and field names)
struct RoomRefData {
    RefHandleList PortalList;
    RefHandleList RoomList;
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraRoomRefData : public BSExtraData {
public:
    RoomRefData* pData;
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pPresenceBits;
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void RemoveRoomLinkedRoomRef(ObjectRefHandle ahRef);

    uint64_t uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140091840
void ExtraDataList::RemoveRoomLinkedRoomRef(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    ExtraRoomRefData* pExtra = static_cast<ExtraRoomRefData*>(FUN_1400436a0(this, kExtraData_RoomRefData));
    if (pExtra) {
        RoomRefData* pData = pExtra->pData;
        if (pData) {
            RefHandleList& kRooms = pData->RoomList;
            FUN_1400b4530(&kRooms, ahRef, nullptr, nullptr);
            if (!kRooms.m_pkNext && !kRooms.m_item.uiHandle) {
                BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
                BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
                if (pRemoved) {
                    delete pRemoved;
                }
            }
        }
    }
}
}   // namespace f4m_140091840

// @f4 0x140091af0
namespace f4m_140091af0 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
};

class BGSLightingTemplate;

// src: PC_PDB_2019 (ROOM_REF_DATA, the room data an ExtraRoomRefData owns; reasoned field names)
struct ROOM_REF_DATA
{
    ROOM_REF_DATA()
        : iRoomCount(0), pRooms(0), iPortalCount(0), pPortals(0), bInitialized(false), pLightingTemplate(0), pOcclusion(0)
    {
    }

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    unsigned int iRoomCount;                    // 00
    void* pRooms;                               // 08
    unsigned int iPortalCount;                  // 10
    void* pPortals;                             // 18
    bool bInitialized;                          // 20
    BGSLightingTemplate* pLightingTemplate;     // 28
    void* pOcclusion;                           // 30
};

// src: PC_PDB_2019 (ExtraRoomRefData)
class ExtraRoomRefData : public BSExtraData
{
public:
    ExtraRoomRefData();

    char unk08[0x10];       // 08 (BSExtraData fields)
    ROOM_REF_DATA* pData;   // 18
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kRoomRefData = 0x77
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetRoomLightingTemplate(BGSLightingTemplate* apLightingTemplate);

    BSExtraData* AddExtra(BSExtraData* apExtra);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x140091af0 (Shared/ExtraData/ExtraDataList.cpp)
// Sets the lighting template of the reference's room data, adding the room extra data if needed.
void ExtraDataList::SetRoomLightingTemplate(BGSLightingTemplate* apLightingTemplate)
{
    MemoryContextScope scope(0x5e);
    if (apLightingTemplate)
    {
        ExtraRoomRefData* pExtra = (ExtraRoomRefData*)FUN_1400436a0(this, kRoomRefData);
        if (!pExtra)
        {
            pExtra = new ExtraRoomRefData;
            pExtra->pData = new ROOM_REF_DATA;
            AddExtra(pExtra);
        }
        pExtra->pData->pLightingTemplate = apLightingTemplate;
    }
}
}   // namespace f4m_140091af0

// @f4 0x140091c30
namespace f4m_140091c30 {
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

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_RoomRefData = 0x77
};

class TESImageSpace;
class BGSLightingTemplate;

// A room marker's data: linked rooms, flags and the room's image space.  Reasoned layout.
struct RoomRefData {
    RoomRefData() :
        uiUnk00(0), pUnk08(nullptr), uiUnk10(0), pUnk18(nullptr), bUnk20(false), pUnk28(nullptr), pImageSpace(nullptr)
    {
    }

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    uint32_t uiUnk00;
    void* pUnk08;
    uint32_t uiUnk10;
    void* pUnk18;
    bool bUnk20;
    void* pUnk28;
    TESImageSpace* pImageSpace;
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name and constructor).  Reasoned field.
class ExtraRoomRefData : public BSExtraData {
public:
    ExtraRoomRefData();
    virtual ~ExtraRoomRefData();

    RoomRefData* pData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetRoomImageSpace(TESImageSpace* apImageSpace);
};

// src: PC_PDB_2019 0x140091c30
void ExtraDataList::SetRoomImageSpace(TESImageSpace* apImageSpace)
{
    ScopedMemoryContext context(94);
    if (apImageSpace) {
        ExtraRoomRefData* pExtra = static_cast<ExtraRoomRefData*>(FUN_1400436a0(this, kExtraData_RoomRefData));
        if (!pExtra) {
            pExtra = new ExtraRoomRefData();
            pExtra->pData = new RoomRefData();
            AddExtra(pExtra);
        }
        pExtra->pData->pImageSpace = apImageSpace;
    }
}
}   // namespace f4m_140091c30

// @f4 0x140091da0
namespace f4m_140091da0 {
class PortalLinkedRefData;

struct BSExtraData
{
    BSExtraData(unsigned char aType) : unk08(0), unk10(0), type(aType) {}
    virtual ~BSExtraData();

    void* unk08;
    uint16_t unk10;
    unsigned char type;
    uint8_t unk13;
    uint32_t unk14;
};

struct ExtraPortalRefData : public BSExtraData
{
    ExtraPortalRefData() : BSExtraData(0x73), linkedRef(0) {}

    void Clear();

    PortalLinkedRefData* linkedRef;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);
    bool RemoveExtra(unsigned char aType);

    // src: PC_PDB_2019 0x140091da0
    void SetPortalLinkedRefData(PortalLinkedRefData* apData);
};

extern "C" BSExtraData* FUN_140042fa0(ExtraDataList* pList, BSExtraData* apData);

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
protected:
    friend class ExtraDataList;
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct PortalLockGuard
{
    PortalLockGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
    ~PortalLockGuard() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

void ExtraDataList::SetPortalLinkedRefData(PortalLinkedRefData* apData)
{
    PortalLockGuard guard;
    if (apData) {
        ExtraPortalRefData* data = (ExtraPortalRefData*)GetByType(0x73);
        if (data != 0)
            data->Clear();
        else {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            ExtraPortalRefData* fresh = (ExtraPortalRefData*)((MemoryManager*)&DAT_1438cc980)->Allocate(sizeof(ExtraPortalRefData), 0, false);
            ExtraPortalRefData* made = fresh ? new (fresh) ExtraPortalRefData() : 0;
            FUN_140042fa0(this, made);
            data = made;
        }
        data->linkedRef = apData;
    } else {
        RemoveExtra(0x73);
    }
}
}   // namespace f4m_140091da0

// @f4 0x140091ee0
namespace f4m_140091ee0 {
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

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_RoomRefData = 0x77
};

class RoomRefData;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ExtraRoomRefData : public BSExtraData {
public:
    ExtraRoomRefData();
    virtual ~ExtraRoomRefData();

    void Clear();

    RoomRefData* pData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetRoomLinkedRefData(RoomRefData* apData);
};

// src: PC_PDB_2019 0x140091ee0
void ExtraDataList::SetRoomLinkedRefData(RoomRefData* apData)
{
    ScopedMemoryContext context(94);
    if (apData) {
        ExtraRoomRefData* pExtra = static_cast<ExtraRoomRefData*>(FUN_1400436a0(this, kExtraData_RoomRefData));
        if (pExtra) {
            pExtra->Clear();
        } else {
            pExtra = new ExtraRoomRefData();
            AddExtra(pExtra);
        }
        pExtra->pData = apData;
    } else {
        RemoveExtra(kExtraData_RoomRefData);
    }
}
}   // namespace f4m_140091ee0
