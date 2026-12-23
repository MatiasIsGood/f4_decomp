// src/f4staging/f4blk_1403c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1403c4460
namespace f4m_1403c4460 {
// src: PC_PDB_2019 0x1403c4460

class NiAVObject;
class HandleManager;
class TESObjectREFR;

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ExtraDataList {
public:
    TESObjectREFR* GetMultiBoundRef() const;
    BSSimpleList<RefHandle>* GetRoomLinkedPortalRefList();
    RefHandle GetPortalLinkedRoomRef(int aiIndex);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    char pad08[0x20 - 8];
    BSHandleRefObject kHandle;      // 0x20
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;      // 0x100
    RefHandle GetHandle();
};

template <class T> class NiPointer {
public:
    void Release()
    {
        if (pObject)
            pObject->kHandle.DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const RefHandle& arHandle, NiPointer<T>& arPtr);
};

struct BSTObjectArenaScrapAlloc;

template <class K, class V, class E, class A, int N, int F> class BSTBTreePolicy {
public:
    bool SetAtImpl(const K& arKey, const V& arValue);
};

template <class T> class BSTScrapSet {
public:
    struct Entry;
    class Tree : public BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> {
    public:
        char pad[32];
    };
    bool SetAt(const T& arKey) { return Map.SetAtImpl(arKey, arKey); }
    Tree Map;
};

template <class T> __forceinline bool GetRefSmartPointer(const RefHandle& arHandle, NiPointer<T>& arPtr)
{
    arPtr.pObject = 0;
    return BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, arPtr);
}

class TESObjectCELL {
public:
    bool AttemptNearbyRoomAttach(TESObjectREFR* apRef, NiAVObject* apRef3D, BSTScrapSet<RefHandle>& arMultiboundsExamined, bool& arFoundRoom);
private:
    bool AttachObjectToRoom(TESObjectREFR* apRef, NiAVObject* apRef3D, TESObjectREFR* apRoom, bool& arFoundRoom, bool abFlag);
};

bool TESObjectCELL::AttemptNearbyRoomAttach(TESObjectREFR* apRef, NiAVObject* apRef3D, BSTScrapSet<RefHandle>& arMultiboundsExamined, bool& arFoundRoom)
{
    bool bAttached = false;
    TESObjectREFR* pMultiBound = apRef->pExtraList->GetMultiBoundRef();
    if (pMultiBound) {
        arMultiboundsExamined.SetAt(pMultiBound->GetHandle());
        bAttached = AttachObjectToRoom(apRef, apRef3D, pMultiBound, arFoundRoom, false);
        if (!bAttached) {
            BSSimpleList<RefHandle>* pList = pMultiBound->pExtraList->GetRoomLinkedPortalRefList();
            while (pList) {
                NiPointer<TESObjectREFR> spportalRef;
                GetRefSmartPointer(pList->m_item, spportalRef);
                if (spportalRef) {
                    for (unsigned int i = 0; i < 2 && !bAttached; ++i) {
                        NiPointer<TESObjectREFR> sptestRef;
                        GetRefSmartPointer(spportalRef->pExtraList->GetPortalLinkedRoomRef(i), sptestRef);
                        TESObjectREFR* pTest = sptestRef.pObject;
                        if (pTest) {
                            arMultiboundsExamined.SetAt(pTest->GetHandle());
                            bAttached = AttachObjectToRoom(apRef, apRef3D, pTest, arFoundRoom, bAttached);
                            pTest->kHandle.DecRefCount();
                        }
                    }
                }
                pList = pList->m_pkNext;
                spportalRef.Release();
            }
        }
    }
    return bAttached;
}
}   // namespace f4m_1403c4460

// @f4 0x1403c4670
namespace f4m_1403c4670 {
// src: reasoned (lambda closure passed to the multibound table ForEach)
struct RefMapClosure {
    void* pExamined;
    bool* pForceRoomTest;
    bool* pFindMultibound;
    void** pRef;
    void** pRef3D;
    void* pCell;
    bool* pFound;
    bool* pFoundRoom;
    bool* pMultipleRoomTest;
};

struct CellStub {
    char pad0[0x40];
    unsigned short flags;
    char pad1[0xc8 - 0x42];
    char* pExterior;
    char* pInterior;
};

void FUN_1403cf750(void* table, RefMapClosure* fn);

bool FUN_1403c4670(CellStub* cell, void* apRef, void* apRef3D, bool aFindMultibound, bool aForceRoomTest, bool aMultipleRoomTest, void* arMultiboundsExamined, bool& arFoundRoom) {
    bool foundAttach = false;
    RefMapClosure c;
    c.pExamined = arMultiboundsExamined;
    c.pForceRoomTest = &aForceRoomTest;
    c.pFindMultibound = &aFindMultibound;
    c.pRef = &apRef;
    c.pRef3D = &apRef3D;
    c.pCell = cell;
    c.pFound = &foundAttach;
    c.pFoundRoom = &arFoundRoom;
    c.pMultipleRoomTest = &aMultipleRoomTest;
    char* table;
    if (cell->flags & 1)
        table = cell->pInterior + 0x60;
    else
        table = *(char**)(cell->pExterior + 0x168);
    FUN_1403cf750(table + 8, &c);
    return foundAttach;
}
}   // namespace f4m_1403c4670

// @f4 0x1403c4720
namespace f4m_1403c4720 {
extern unsigned long (__stdcall *DAT_142c175c0)();
extern void (__stdcall *DAT_142c175b8)(unsigned long ms);

class Locker {
public:
    uint8_t pad[0xc0];
    uint32_t owner;
    long count;

    void Lock();
};

void Locker::Lock()
{
    uint32_t tid = DAT_142c175c0();
    if (owner == tid) {
        _InterlockedIncrement(&count);
        return;
    }
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&count, 1, 0) != 0) {
        unsigned long ms;
        if (spins < 10000) {
            ++spins;
            ms = 0;
        } else {
            ms = 1;
        }
        DAT_142c175b8(ms);
    }
    owner = tid;
    _mm_mfence();
}
}   // namespace f4m_1403c4720

// @f4 0x1403c47c0
namespace f4m_1403c47c0 {
class RecursiveLockOwner {
public:
    void ReleaseLock();

    uint8_t pad0[0xc0];
    uint32_t threadID;
    long lockValue;
};

void RecursiveLockOwner::ReleaseLock()
{
    long current = lockValue;
    long next = current - 1;
    if (next == 0) {
        threadID = (uint32_t)next;
        _mm_mfence();
        _InterlockedCompareExchange(&lockValue, next, current);
        return;
    }
    _InterlockedDecrement(&lockValue);
}
}   // namespace f4m_1403c47c0
