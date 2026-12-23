// src/f4staging/f4blk_1403f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "ENUM_FORM_ID.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403fe2f0
namespace f4m_1403fe2f0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESForm;
class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    // Drops a reference; returns the count left.
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData: BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool FUN_1401a6c20(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1,
};

// Finds the equipped instance of an object, or of a form type worn on a body part.  src: PC_PDB_2019 (FindEquippedObjectFunctor; layout from its use)
class FindEquippedObjectFunctor
{
public:
    FindEquippedObjectFunctor(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) : pObject(0), eBodyPart(aeBodyPart), eFormType(aeFormType), Instance(0, 0) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObject;
    BIPED_OBJECT eBodyPart;
    ENUM_FORM_ID eFormType;
    BGSObjectInstance Instance;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const;

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The equipped instance of a form type worn on the body part (an empty instance if there is none).
// src: PC_PDB_2019 0x1403fe2f0
BGSObjectInstance TESObjectREFR::GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const
{
    FindEquippedObjectFunctor findIt(aeBodyPart, aeFormType);
    const BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).FUN_1401a6c20(0) && findIt(*it) != BSContainer::Continue)
                break;
        }
    }
    return findIt.Instance;
}
}   // namespace f4m_1403fe2f0

// @f4 0x1403fe3f0
namespace f4m_1403fe3f0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESForm;
class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    // Drops a reference; returns the count left.
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData: BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool FUN_1401a6c20(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

// Finds the equipped instance of an object.  src: PC_PDB_2019 (FindEquippedObjectFunctor; layout from its use)
class FindEquippedObjectFunctor
{
public:
    explicit FindEquippedObjectFunctor(TESBoundObject* apObject) : pObject(apObject), iStackIndex(-1), uiCount(0), Instance(0, 0) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObject;
    int iStackIndex;
    unsigned int uiCount;
    BGSObjectInstance Instance;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    BGSObjectInstance GetEquippedObject(TESBoundObject* apObject) const;

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The equipped instance of the object in the reference's inventory (an empty instance if it is not equipped).
// src: PC_PDB_2019 0x1403fe3f0
BGSObjectInstance TESObjectREFR::GetEquippedObject(TESBoundObject* apObject) const
{
    FindEquippedObjectFunctor findIt(apObject);
    const BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).FUN_1401a6c20(0) && findIt(*it) != BSContainer::Continue)
                break;
        }
    }
    return findIt.Instance;
}
}   // namespace f4m_1403fe3f0

// @f4 0x1403fe600
namespace f4m_1403fe600 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;
class TESBoundObject;

// Unequips every worn stack of an item from the reference.  src: PC_PDB_2019 (CompletelyRemoveWornFunctor)
class CompletelyRemoveWornFunctor
{
public:
    TESObjectREFR* pRef;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    template <class F>
    void Unequip(F& arFunctor);

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    void SetCachedWeightDirty();

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    virtual void RemoveAllObjectsWorn();

    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// Takes off everything the reference wears.
// src: PC_PDB_2019 0x1403fe600
void TESObjectREFR::RemoveAllObjectsWorn()
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        CompletelyRemoveWornFunctor completelyRemoveWorn = { this };
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                (*it).Unequip(completelyRemoveWorn);
        }
        pInventoryList->SetCachedWeightDirty();
    }
}
}   // namespace f4m_1403fe600

// @f4 0x1403fe8d0
namespace f4m_1403fe8d0 {
class TESBoundObject;
class BGSKeyword;
class TESObjectREFR;
class BGSInventoryItem;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfn_1();
    virtual void vfn_2();
    virtual void vfn_3();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual void vfn_71();
    virtual void vfn_72();
    virtual void vfn_73();
    virtual void vfn_74();
    virtual void vfn_75();
    virtual void vfn_76();
    virtual void vfn_77();
    virtual void vfn_78();
    virtual void vfn_79();
    virtual void vfn_80();
    virtual void vfn_81();
    virtual void vfn_82();
    virtual void vfn_83();
    virtual void vfn_84();
    virtual void vfn_85();
    virtual void vfn_86();
    virtual void vfn_87();
    virtual void vfn_88();
    virtual void vfn_89();
    virtual void vfn_90();
    virtual void vfn_91();
    virtual void vfn_92();
    virtual void vfn_93();
    virtual void vfn_94();
    virtual void vfn_95();
    virtual void vfn_96();
    virtual void vfn_97();
    virtual void vfn_98();
    virtual void vfn_99();
    virtual void vfn_100();
    virtual void vfn_101();
    virtual void vfn_102();
    virtual void vfn_103();
    virtual void vfn_104();
    virtual void vfn_105();
    virtual void vfn_106();
    virtual void vfn_107();
    virtual void vfn_108();
    virtual void vfn_109();
    virtual void vfn_110();
    virtual void vfn_111();
    virtual void vfn_112();
    virtual void vfn_113();
    virtual void vfn_114();
    virtual void vfn_115();
    virtual void vfn_116();
    virtual void vfn_117();
    virtual void vfn_118();
    virtual void vfn_119();
    virtual void vfn_120();
    virtual void vfn_121();
    virtual void vfn_122();
    virtual void vfn_123();
    virtual void vfn_124();
    virtual void vfn_125();
    virtual void vfn_126();
    virtual void vfn_127();
    virtual void vfn_128();
    virtual void vfn_129();
    virtual void vfn_130();
    virtual void vfn_131();
    virtual void vfn_132();
    virtual void vfn_133();
    virtual void vfn_134();
    virtual void vfn_135();
    virtual void vfn_136();
    virtual void vfn_137();
    virtual void vfn_138();
    virtual void vfn_139();
    virtual void vfn_140();
    virtual void vfn_141();
    virtual void vfn_142();
    virtual void vfn_143();
    virtual void vfn_144();
    virtual void vfn_145();
    virtual void vfn_146();
    virtual void vfn_147();
    virtual void vfn_148();
    virtual void vfn_149();
    virtual void vfn_150();
    virtual void vfn_151();
    virtual void vfn_152();
    virtual void vfn_153();
    virtual void vfn_154();
    virtual void vfn_155();
    virtual void vfn_156();
    virtual void vfn_157();
    virtual void vfn_158();
    virtual void vfn_159();
    virtual void vfn_160();
    virtual void vfn_161();
    virtual void vfn_162();
    virtual void vfn_163();
    virtual void vfn_164();
    virtual void vfn_165();
    virtual void vfn_166();
    virtual void InitInventoryIfRequired(void* a_container);
    uint8_t pad08[0x08];
    union {
        uint32_t formFlags;
        struct {
            uint32_t padFlags0 : 5;
            uint32_t bDeleted : 1;
        };
    };
    uint8_t pad14[0x06];
    uint8_t formType;
    uint8_t pad1B[0x05];
    bool IsDeleted() const { return (formFlags & 0x20) != 0; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    uint32_t pad0C;
};

template <typename T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            BSHandleRefObject* refObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(m_pObject) + 0x20);
            if ((_InterlockedDecrement(&refObj->uiRefCount) & 0x3FF) == 0) {
                refObj->DeleteThis();
            }
        }
    }
};

class ExtraDataList {
public:
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& a_out, const TESBoundObject* a_filter);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiThreadID;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
    uint32_t pad14;

    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    bool HasData() const { return pData != 0; }
    void Deallocate();
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t pad04;
    union {
        void* pData;
        uint8_t local[16];
    };

    bool HasData() const { return bLocal || pData != 0; }
    void Deallocate();
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() {
        uiCapacity = 0;
        bLocal = 1;
    }
};

extern "C" void FUN_141b10d00(BSTArrayBase* self);
extern "C" void FUN_141b10fc0(BSTArrayBase* self);

template <typename T, typename Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        FUN_141b10d00(this);
    }

    ~BSTArray() {
        if (Allocator::HasData()) {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    template <typename U, typename OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& a_dest) const;
};

struct BGSInventoryItemLayout {
    TESBoundObject* object;
};

struct BGSInventoryList {
    uint8_t pad00[0x58];
    uint8_t data[0x20];
    BSReadWriteLock rwLock;
};

struct RemoveItemData {
    BSTArray<uint32_t, BSTSmallArrayHeapAllocator<16> > stackIDs;
    TESBoundObject* object;
    int32_t count;
    int32_t reason;
    TESObjectREFR* moveToRef;
    void* unk38;
    void* unk40;
};

struct LambdaCapture {
    BGSKeyword** apIgnoreKeyword;
    BGSInventoryItemLayout** pbestItem;
    int32_t* ibestVal;
    BSTArray<uint32_t, BSScrapArrayAllocator>* bestStackIDA;
};

extern "C" void* FUN_140154b60(TESForm* form, uint32_t componentId);
extern "C" void FUN_14041c010(void* invArray, LambdaCapture* lambda);

class Actor {
public:
    void* vtable;
};

class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xC0];
    TESForm* baseObject;
    uint8_t padE8[0x10];
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;

    TESBoundObject* RemoveMostValuableItem(TESObjectREFR* apOtherContainer, bool abOwner, BGSKeyword* apIgnoreKeyword, bool abDog);
};

// src: PC_PDB_2019 0x1403fe8d0
TESBoundObject* TESObjectREFR::RemoveMostValuableItem(TESObjectREFR* apOtherContainer, bool abOwner, BGSKeyword* apIgnoreKeyword, bool abDog) {
    TESBoundObject* pResult = 0;
    NiPointer<TESObjectREFR> spdroppedWeapon;
    spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);

    if (apOtherContainer) {
        TESObjectREFR* pActor = (apOtherContainer->formType == 0x41) ? apOtherContainer : 0;
        if (spdroppedWeapon.m_pObject && !spdroppedWeapon.m_pObject->IsDeleted() && pActor && !abDog) {
            typedef void (*PickUpObjectFn)(TESObjectREFR*, TESObjectREFR*, int32_t, bool);
            (*reinterpret_cast<PickUpObjectFn**>(pActor))[0x760 / 8](pActor, spdroppedWeapon.m_pObject, 1, true);
        }
    }

    if (this == apOtherContainer) {
        return 0;
    }
    if (!pInventoryList) {
        TESForm* pBase = baseObject;
        if (pBase) {
            void* pContainer = FUN_140154b60(pBase, 0x544E4343);
            if (pContainer) {
                InitInventoryIfRequired(pContainer);
            }
        }
    }
    if (!pInventoryList) {
        return 0;
    }
    {
        {
            BGSInventoryItemLayout* pbestItem = 0;
            BSTArray<uint32_t, BSScrapArrayAllocator> bestStackIDA;
            int32_t ibestVal = 0;
            {
                BGSInventoryList* pInv = pInventoryList;
                LambdaCapture capture;
                capture.apIgnoreKeyword = &apIgnoreKeyword;
                capture.pbestItem = &pbestItem;
                capture.ibestVal = &ibestVal;
                capture.bestStackIDA = &bestStackIDA;
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pInv->rwLock);
                FUN_14041c010(pInv->data, &capture);
            }

            if (pbestItem) {
                pResult = pbestItem->object;
                RemoveItemData rem;
                rem.object = pResult;
                rem.count = 0x7FFFFFFF;
                rem.moveToRef = apOtherContainer;
                rem.unk38 = 0;
                rem.unk40 = 0;
                rem.reason = abOwner ? 1 : 0;
                bestStackIDA.CopyTo(rem.stackIDs);
                uint32_t handle;
                typedef void (*RemoveItemFn)(TESObjectREFR*, uint32_t*, RemoveItemData*);
                (*reinterpret_cast<RemoveItemFn**>(this))[0x368 / 8](this, &handle, &rem);
            }
        }
    }

    return pResult;
}
}   // namespace f4m_1403fe8d0
