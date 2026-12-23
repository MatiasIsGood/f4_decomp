// src/f4staging/f4blk_1409e0000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1409ebba0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409ebba0 {
#define BSTARRAY_SPECIAL_MEMBERS

class NiAVObject;
class BSExtraData;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// TESForm::GetFormByNumericID (non-virtual static, not yet declared in TESForm.h)
TESForm* FUN_140152c90(unsigned int auiFormID);

template <class A, class B>
struct BSTTuple {
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    int32_t iWriterThread;
    int32_t iLock;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    void* pHead;
    void* pTail;
    void* pPresence;
};

class ExtraDataList {
public:
    void* pVTable;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

namespace BGSMod {
    namespace Attachment {
        class Mod : public TESForm {};
    }
}

class BGSObjectInstanceExtra {
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucAttachIndex, unsigned char aucRank, bool abRemoveRankZero);
};

class BSHandleRefObject : public NiRefObject {};

struct OBJ_REFR {
    NiPoint3 Angle;
    float fAnglePad;
    NiPoint3 Location;
    float fLocationPad;
    void* pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefrVirtual4A();
    virtual void RefrVirtual4B();
    virtual void RefrVirtual4C();
    virtual void RefrVirtual4D();
    virtual void RefrVirtual4E();
    virtual void RefrVirtual4F();
    virtual void RefrVirtual50();
    virtual void RefrVirtual51();
    virtual void RefrVirtual52();
    virtual void RefrVirtual53();
    virtual void RefrVirtual54();
    virtual void RefrVirtual55();
    virtual void RefrVirtual56();
    virtual void RefrVirtual57();
    virtual void RefrVirtual58();
    virtual void RefrVirtual59();
    virtual void RefrVirtual5A();
    virtual void RefrVirtual5B();
    virtual void RefrVirtual5C();
    virtual void RefrVirtual5D();
    virtual void RefrVirtual5E();
    virtual void RefrVirtual5F();
    virtual void RefrVirtual60();
    virtual void RefrVirtual61();
    virtual void RefrVirtual62();
    virtual void RefrVirtual63();
    virtual void RefrVirtual64();
    virtual void RefrVirtual65();
    virtual void RefrVirtual66();
    virtual void RefrVirtual67();
    virtual void RefrVirtual68();
    virtual void RefrVirtual69();
    virtual void RefrVirtual6A();
    virtual void RefrVirtual6B();
    virtual void RefrVirtual6C();
    virtual void RefrVirtual6D();
    virtual void RefrVirtual6E();
    virtual void RefrVirtual6F();
    virtual void RefrVirtual70();
    virtual void RefrVirtual71();
    virtual void RefrVirtual72();
    virtual void RefrVirtual73();
    virtual void RefrVirtual74();
    virtual void RefrVirtual75();
    virtual void RefrVirtual76();
    virtual void SetChanged(unsigned int auiFlags);
    virtual void RefrVirtual78();
    virtual void RefrVirtual79();
    virtual void RefrVirtual7A();
    virtual void RefrVirtual7B();
    virtual void RefrVirtual7C();
    virtual void RefrVirtual7D();
    virtual void RefrVirtual7E();
    virtual void RefrVirtual7F();
    virtual void RefrVirtual80();
    virtual void RefrVirtual81();
    virtual void RefrVirtual82();
    virtual void RefrVirtual83();
    virtual void RefrVirtual84();
    virtual void RefrVirtual85();
    virtual void RefrVirtual86();
    virtual void RefrVirtual87();
    virtual void RefrVirtual88();
    virtual void RefrVirtual89();
    virtual void RefrVirtual8A();
    virtual void RefrVirtual8B();
    virtual NiAVObject* Get3D() const;

    void* pActiveGraphSinkVtbl;
    void* pAnimGraphSinkVtbl;
    void* pInventorySinkVtbl;
    void* pAnimGraphHolderVtbl;
    void* pKeywordBaseVtbl;
    void* pActorValueOwnerVtbl;
    uint64_t ActorValueEventSource[11];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pExtraCellField;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

template <class Key, class T>
struct BSTScatterTableEntry {
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class T, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    static unsigned int Hash(Key aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    __forceinline Entry* Find(const Key& arKey) const {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries) {
            return 0;
        }
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext) {
            return 0;
        }
        Entry* pResult = 0;
        do {
            if (pEntry->key == arKey) {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    __forceinline bool GetValue(Key aKey, T& arValue) const {
        Entry* pEntry = Find(aKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

extern BSTHashMap<unsigned int, unsigned char, BSTDefaultScatterTable> DAT_143759a60;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() {}
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }
        iterator& operator++() { ++pItem; return *this; }
        iterator& operator--() { --pItem; return *this; }
        iterator operator+(int aiOffset) const { return iterator(pItem + aiOffset); }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    __forceinline iterator begin() { return !size ? 0 : static_cast<T*>(data); }
    __forceinline iterator end() { return !size ? 0 : static_cast<T*>(data) + size; }
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return QData()[auiIndex]; }

    __forceinline iterator insert(iterator aPos, const T& arItem) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pItem - static_cast<T*>(data));
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), data, capacity, uiIndex, sizeof(T))) {
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
            return static_cast<T*>(data) + uiIndex;
        }
        return end();
    }

    __forceinline void RemoveAt(uint32_t auiIndex) {
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    __forceinline iterator erase(iterator aPos) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pItem - static_cast<T*>(data));
        RemoveAt(uiIndex);
        return !size ? 0 : static_cast<T*>(data) + (uiIndex - 1);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIdx;

namespace BuildABot {
    void DetachMod3d(NiAVObject* apRoot, BGSObjectInstanceExtra* apInstanceExtra, const ModAndIdx& arModAndIdx);
    void RemoveInstanceDataEffects(TESObjectREFR& arRobot);

    // src: PC_PDB_2019 0x1409ebba0
    bool SwapMods(TESObjectREFR& arRobot, BSScrapArray<ModAndIdx>& arModAndIdxA, const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arModSwapA) {
        BGSObjectInstanceExtra* pInstanceExtra;
        {
            ExtraDataList* pList = arRobot.spExtraList;
            BSAutoReadLock locker(&pList->kExtraRWLock);
            pInstanceExtra = reinterpret_cast<BGSObjectInstanceExtra*>(pList->kExtraData.GetExtraData(0x35));
        }
        bool bChanged = false;
        for (ModAndIdx* it = arModAndIdxA.begin().pItem; it != arModAndIdxA.end().pItem; ++it) {
            if (it->first) {
                unsigned int uiModID = it->first->iFormID;
                unsigned int uiSwapIndex = 0xFFFFFFFF;
                for (unsigned int i = 0; i < arModSwapA.GetSize() && uiSwapIndex == 0xFFFFFFFF; ++i) {
                    if (uiModID == arModSwapA[i].first) {
                        uiSwapIndex = i;
                    }
                }
                if (uiSwapIndex != 0xFFFFFFFF) {
                    unsigned int uiNewID = arModSwapA[uiSwapIndex].second;
                    bChanged = true;
                    ModAndIdx& rModAndIdx = *it;
                    BGSMod::Attachment::Mod* pNewMod = static_cast<BGSMod::Attachment::Mod*>(FUN_140152c90(uiNewID));
                    pInstanceExtra->RemoveMod(rModAndIdx.first, rModAndIdx.second);
                    DetachMod3d(arRobot.Get3D(), pInstanceExtra, rModAndIdx);
                    if (pNewMod) {
                        unsigned char ucIndex = rModAndIdx.second;
                        DAT_143759a60.GetValue(pNewMod->iFormID, ucIndex);
                        rModAndIdx.first = pNewMod;
                        rModAndIdx.second = ucIndex;
                        pInstanceExtra->AddMod(*pNewMod, ucIndex, 1, false);
                        for (unsigned int j = uiSwapIndex + 1; j < arModSwapA.GetSize() && arModSwapA[j].first == uiModID; ++j) {
                            BGSMod::Attachment::Mod* pExtraMod = static_cast<BGSMod::Attachment::Mod*>(FUN_140152c90(arModSwapA[j].second));
                            if (pExtraMod) {
                                unsigned char ucExtraIndex = rModAndIdx.second;
                                DAT_143759a60.GetValue(pExtraMod->iFormID, ucExtraIndex);
                                pInstanceExtra->AddMod(*pExtraMod, ucExtraIndex, 1, false);
                                it = arModAndIdxA.insert(it + 1, ModAndIdx(pExtraMod, ucExtraIndex)).pItem;
                            }
                        }
                    } else {
                        it = arModAndIdxA.erase(it).pItem;
                    }
                }
            }
        }
        if (bChanged) {
            RemoveInstanceDataEffects(arRobot);
            arRobot.SetChanged(0x33);
        }
        return bChanged;
    }
}
}   // namespace f4m_1409ebba0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
