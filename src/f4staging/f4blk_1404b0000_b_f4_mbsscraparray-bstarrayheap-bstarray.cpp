// src/f4staging/f4blk_1404b0000_b_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1404bb430
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404bb430 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1404bb430 BGSMusicType::DoPlay

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* p) : pItem(p) {}
        ~iterator() {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& aRhs) const { return pItem != aRhs.pItem; }
        T* pItem;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* data() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return data()[auiIndex]; }

    int Find(const T& aValue)
    {
        int iIndex = -1;
        uint32_t i = 0;
        if (i < size) {
            T* pItem = data();
            do {
                if (iIndex != -1)
                    break;
                if (*pItem == aValue)
                    iIndex = i;
                ++pItem;
            } while (++i < size);
        }
        return iIndex;
    }
    iterator begin() { return !size ? 0 : data(); }
    iterator end() { return !size ? 0 : data() + size; }

    __forceinline void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1) {
            if (Allocator::QBuffer())
                size = 0;
        } else {
            MoveItems(Allocator::QBuffer(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    __forceinline iterator erase(iterator aIt)
    {
        uint32_t uiIndex = (uint32_t)(aIt.pItem - data());
        RemoveAt(uiIndex);
        return !size ? 0 : data() + uiIndex;
    }

    __forceinline void push_back(const T& aValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* p = data() + uiIndex;
            if (p)
                *p = aValue;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void DoApplyDuckingAttenuation();
    virtual void DoClearDucking();
    virtual bool TestCanPlay() const;
};

namespace BGSMusicUtil {
bool QualifyTracks(const BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>& arTracks, BSScrapArray<unsigned int>& arIndices, bool abFlag, unsigned int auiIndex);
bool PickRandomTrack(unsigned int& auiIndex, const BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>& arTracks, bool abAvoidRepeat, unsigned int auiLast);
}

class BSIMusicType {
public:
    virtual ~BSIMusicType();
    virtual void DoPlay();

    bool GetCycleTracks() const { return (uFlags >> 2) & 1; }

    uint32_t uFlags;
    uint8_t cPriority;
    uint8_t cPad0D;
    uint16_t sDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrTrackIndex;
    BSTArray<unsigned int> TrackHistory;
    BSTArray<BSIMusicTrack*> Tracks;
    uint32_t eTypeStatus;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad1B;
    uint32_t uiPad1C;
};

class BGSMusicType : public TESForm, public BSIMusicType {
private:
    virtual void DoPlay();
};

void BGSMusicType::DoPlay()
{
    BSScrapArray<unsigned int> candidateIndexA;
    if (eTypeStatus == 2) {
        if (uiCurrTrackIndex < Tracks.size)
            Tracks[uiCurrTrackIndex]->DoPlay();
        eTypeStatus = 1;
        return;
    }
    if (GetCycleTracks()) {
        bool bFound = false;
        if (BGSMusicUtil::QualifyTracks(Tracks, candidateIndexA, false, 0xFFFFFFFF)) {
            BSTArray<unsigned int>::iterator it = TrackHistory.begin();
            while (it != TrackHistory.end() && !bFound) {
                if (candidateIndexA.Find(*it) != -1) {
                    uiCurrTrackIndex = *it;
                    it = TrackHistory.erase(it);
                    TrackHistory.push_back(uiCurrTrackIndex);
                    bFound = true;
                } else {
                    ++it;
                }
            }
            if (bFound) {
                if (uiCurrTrackIndex < Tracks.size)
                    Tracks[uiCurrTrackIndex]->DoPlay();
                eTypeStatus = 1;
                return;
            }
        }
        eTypeStatus = 4;
        return;
    }
    if (BGSMusicUtil::PickRandomTrack(uiCurrTrackIndex, Tracks, Tracks.size > 1, uiCurrTrackIndex)
        || (uiCurrTrackIndex < Tracks.size && Tracks[uiCurrTrackIndex]->TestCanPlay())) {
        if (uiCurrTrackIndex < Tracks.size)
            Tracks[uiCurrTrackIndex]->DoPlay();
        eTypeStatus = 1;
    } else {
        eTypeStatus = 4;
    }
}
}   // namespace f4m_1404bb430
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
