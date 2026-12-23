// src/f4staging/f4blk_140400000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x14040ecd0
namespace f4m_14040ecd0 {
// src: PC_PDB_2019 0x14040ecd0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int QRefCount() const { return m_uiRefCount & 0x3FF; }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (pObject) {
                _InterlockedIncrement(&pObject->m_uiRefCount);
            }
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char aeType);

    void* pHead;
    void* pTail;
    void* pFlags;
};

class TESObjectREFR;
class NiAVObject;

enum EXTRA_DATA_TYPE { EXTRA_DROPPED_ITEM = 0x90 };

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetItemDropper() const;
    void RemoveDroppedItem(BSPointerHandle<TESObjectREFR> ahItem);

    bool RemoveByType(unsigned char aeType) {
        BSAutoWriteLock kLock(&ExtraRWLock);
        return BaseExtra.RemoveExtra(aeType);
    }

    void* pUnknown00;
    BaseExtraList BaseExtra;       // 0x08
    BSReadWriteLock ExtraRWLock;   // 0x20
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;  // the null handle

// Looks up the reference a handle names; the handle is evaluated before the smart pointer is built.
inline NiPointer<TESObjectREFR> GetRefByHandle(const BSPointerHandle<TESObjectREFR>& ahHandle) {
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spRef);
    return spRef;
}

class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void SetDelete(bool abSet);   // 40
    virtual void SetAltered(bool abSet);  // 41
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);  // 136

    void* pSourceFiles;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void MarkAsPickedUp();

    BSPointerHandle<TESObjectREFR> GetHandle() {
        if (QRefCount() == 0) {
            return DAT_1438cce04;
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    ExtraDataList* spExtraList;  // 0x100
};

// Clears the dropped-item link to whoever dropped this reference, then marks it deleted and altered and drops its 3D.
void TESObjectREFR::MarkAsPickedUp() {
    NiPointer<TESObjectREFR> spdropper = GetRefByHandle(spExtraList->GetItemDropper());
    if (spdropper) {
        spdropper->spExtraList->RemoveDroppedItem(GetHandle());
        spdropper = nullptr;
    }
    spExtraList->RemoveByType(EXTRA_DROPPED_ITEM);
    SetDelete(true);
    SetAltered(true);
    Set3D(nullptr, true);
}
}   // namespace f4m_14040ecd0

// @f4 0x14040ef00
namespace f4m_14040ef00 {
class BSReadWriteLock {
public:
    void FUN_141b10930();
    void FUN_141b10bf0();
    uint64_t data;
};

struct AutoReadLock {
    __forceinline explicit AutoReadLock(BSReadWriteLock* lock) : lock(lock) {
        lock->FUN_141b10930();
    }
    __forceinline ~AutoReadLock() {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }
    BSReadWriteLock* lock;
};

struct ExtraData {
    uint8_t unk00[0x18];
    uint8_t valueA[0xc];
    uint8_t valueB[4];
};

struct BaseExtraList {
    ExtraData* FUN_140080680(uint8_t type) const;
    uint64_t head;
};

struct ExtraDataList {
    uint64_t unk00;
    BaseExtraList base;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

struct Reference {
    void FUN_14040bd70(void* value);
    void FUN_14040c060(void* value);
    void FUN_14040ef00();

    uint8_t unk000[0x100];
    ExtraDataList* extraList;
};

// Applies the reference's type-0xe extra data.
void Reference::FUN_14040ef00() {
    ExtraDataList* list = extraList;
    ExtraData* extra;
    {
        AutoReadLock locker(&list->lock);
        extra = list->base.FUN_140080680(0xe);
    }
    if (extra) {
        FUN_14040bd70(extra->valueB);
        FUN_14040c060(extra->valueA);
    }
}
}   // namespace f4m_14040ef00

// @f4 0x14040ef80
namespace f4m_14040ef80 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Entry30 {
    uint8_t unk00[0x18];
    NiPoint3 pt18;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj040ef80 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern Entry30* FUN_140080680(void* sub, uint8_t idx);

// src: PC_PDB_2019 0x14040ef80
void fn_14040ef80(Obj040ef80* self, NiPoint3* outPt) {
    Inner100* inner = self->inner100;
    Entry30* entry;
    {
        ScopedReadLock guard(&inner->lock20);
        entry = FUN_140080680(inner->sub8, 0xe);
    }
    if (entry) {
        outPt->x = entry->pt18.x;
        outPt->y = entry->pt18.y;
        outPt->z = entry->pt18.z;
    }
}
}   // namespace f4m_14040ef80
