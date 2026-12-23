// src/f4staging/f4blk_140800000_d_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include <new>
#include <string.h>

// @f4 0x14080d560
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14080d560 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTObjectArenaScrapAllocBase;
class ScrapHeap;
// The arena calls the allocator base constructor and destructor with only the base pointer.
extern void FUN_141b13830(BSTObjectArenaScrapAllocBase*);
extern void FUN_141b13890(BSTObjectArenaScrapAllocBase*);
// The heap receiver precedes the size and alignment on allocation and the page on release.
extern void* FUN_141b13f70(ScrapHeap*, size_t, size_t);
extern void FUN_141b14580(ScrapHeap*, void*);
struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase() { FUN_141b13890(this); }
    BSTObjectArenaScrapAllocBase() { FUN_141b13830(this); }
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena : public Allocator {
  public:
    struct Page {
        char buffer[sizeof(T) * PageSize];
        Page* pNext;
    };

    struct const_iterator {
        const T* pPos;
        const Page* pPage;

        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        const_iterator(const const_iterator& aRhs) : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

        const T* operator->() const { return pPos; }
        bool operator!=(const const_iterator& aRhs) const { return pPos != aRhs.pPos; }
        const_iterator& operator++() {
            ++pPos;
            if (reinterpret_cast<const char*>(pPos) >= pPage->buffer + sizeof(pPage->buffer)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<const T*>(pPage);
            }
            return *this;
        }
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    __forceinline ~BSTObjectArena() {
        while (Size) {
            pCurrHeadPos->~T();
            if (reinterpret_cast<char*>(++pCurrHeadPos) >= pHead->buffer + sizeof(pHead->buffer))
                releaseHead();
            --Size;
        }
        while (pHead)
            releaseHead();
        ppTail = &pHead;
        pCurr = 0;
        pCurrHeadPos = pCurrAddPos = 0;
        while (pAvail) {
            Page* next = pAvail->pNext;
            FUN_141b14580(pScrapHeap, pAvail);
            pAvail = next;
        }
    }
    void releaseHead() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrHeadPos = pCurrAddPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else
            pCurrHeadPos = reinterpret_cast<T*>(next);
        FUN_141b14580(pScrapHeap, pHead);
        pHead = next;
    }

    unsigned size() const { return Size; }

    const_iterator end() const {
        const T* pPos = pCurrAddPos;
        if (pCurr && reinterpret_cast<const char*>(pCurrAddPos) >= pCurr->buffer + sizeof(pCurr->buffer) &&
            pCurr->pNext)
            pPos = reinterpret_cast<const T*>(pCurr->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    __forceinline void push_back(const T& arItem) {
        if (!pCurr || reinterpret_cast<char*>(pCurrAddPos) == pCurr->buffer + sizeof(pCurr->buffer)) {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(FUN_141b13f70(pScrapHeap, sizeof(Page), 0x10));
            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            pCurr = pPage;
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<T*>(pPage);
            pCurrAddPos = reinterpret_cast<T*>(pPage);
        }
        ++Size;
        T* pItem = pCurrAddPos++;
        if (pItem)
            new (pItem) T(arItem);
    }

  private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned Size;
};

class BSTransformDeltaEvent;
struct SourceArray : BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> {
    ~SourceArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct ReadLock {
    BSReadWriteLock* lock;
    ReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
    ~ReadLock() {
        if (lock)
            lock->UnlockRead();
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = static_cast<TESObjectREFR*>(nullptr);
        }
    } else {
        spSmartPointerOut = static_cast<TESObjectREFR*>(nullptr);
    }
    return spSmartPointerOut != nullptr;
}

struct CharacterData {
    NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
    BSFixedString sEventName;
    ObjectRefHandle hRefr;
    SourceArray DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup;
    // The state enum is saved as one four-byte element.
    unsigned CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
    CharacterData(const CharacterData&);
};

class BGSSaveLoadBuffer {
  public:
    char* pBuffer;
};

class BGSSaveGameBuffer {
  public:
    virtual ~BGSSaveGameBuffer();
    BGSSaveLoadBuffer Buffer;
    unsigned iBufferSize, iBufferPosition;

  protected:
    void ExpandBuffer(unsigned);

  public:
    void SaveFormID(const TESForm*, unsigned);
    void SaveString(const char*, unsigned);
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);
    template <class T> void SaveData(const T* values, unsigned bytes = sizeof(T), unsigned flags = 0) {
        if (bytes == sizeof(T))
            Write(*values);
        else
            SaveDataEndian(values, bytes, sizeof(T), flags);
    }
    template <class T> void Write(T value) {
        unsigned next = iBufferPosition + sizeof(T);
        if (next > iBufferSize)
            ExpandBuffer(next);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = value;
        iBufferPosition = next;
    }
};

struct SceneArray
    : BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> {

    struct const_iterator {
        const CharacterData* pos;
        const_iterator(const CharacterData* value) : pos(value) {}
        const CharacterData& operator*() const { return *pos; }
        bool operator!=(const const_iterator& rhs) const { return pos != rhs.pos; }
        const_iterator& operator++() {
            ++pos;
            return *this;
        }
    };
    const_iterator begin() const { return !size ? 0 : static_cast<const CharacterData*>(pBuffer); }
    const_iterator end() const { return !size ? 0 : static_cast<const CharacterData*>(pBuffer) + size; }
};
class BGSSynchronizedAnimationInstance : public BSIntrusiveRefCounted,
                                         public BSTEventSink<BSTransformDeltaEvent> {
  public:
    SceneArray CurSceneCharactersA;
    BSTArray<ObjectRefHandle, BSTSmallArrayHeapAllocator<8>> AllSceneCharactersA;
    mutable BSReadWriteLock CharacterALock;
    CharacterData* pLeadCharacter;
    NiTransform LeadOffsetMS;
    float fSceneLocalTimeOffset, fTotalSyncTime;
    unsigned uiFramesSinceProcessed, uiNumCharactersInScene, uiCurrentNumCharactersInScene;
    unsigned uiCharacterUpdated;
    unsigned __int64 uiStartTime;
    unsigned uiProcessEventsLockCount;
    void SaveGame(BGSSaveGameBuffer*) const;
};

// src: PC_PDB_2019 0x14080d560
void BGSSynchronizedAnimationInstance::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fSceneLocalTimeOffset);
    apSaveGameBuffer->SaveData(&uiCurrentNumCharactersInScene);

    ReadLock guard(CharacterALock);
    BSTObjectArena<CharacterData, BSTObjectArenaScrapAlloc, 32> savedRefA;
    for (auto& character : CurSceneCharactersA) {
        ObjectRefHandle href = character.hRefr;
        NiPointer<TESObjectREFR> spref;
        FUN_14000ab60(href, spref);
        if (spref) {
            unsigned index = 0, found = ~0u;
            for (auto it = savedRefA.begin(), last = savedRefA.end(); it != last; ++index, ++it) {
                if (it->hRefr == href) {
                    found = index;
                    break;
                }
            }
            if (found == ~0u)
                savedRefA.push_back(character);
        }
    }

    unsigned uinumSavedRef = savedRefA.size();
    apSaveGameBuffer->SaveData(&uinumSavedRef);

    for (auto it = savedRefA.begin(), last = savedRefA.end(); it != last; ++it) {
        ObjectRefHandle href = it->hRefr;
        NiPointer<TESObjectREFR> spref;
        FUN_14000ab60(href, spref);
        apSaveGameBuffer->SaveFormID(spref, 0);
        char eventName[260];
        strcpy_s(eventName, sizeof(eventName), it->sEventName.QString());
        apSaveGameBuffer->SaveString(eventName, 0);
        apSaveGameBuffer->SaveData(&it->bForcedTo3rdPerson);
    }

    for (auto it = savedRefA.begin(), last = savedRefA.end(); it != last; ++it) {
        apSaveGameBuffer->SaveDataEndian(&it->CharacterStateType, 4, 4, 0);
    }
}
}   // namespace f4m_14080d560
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
