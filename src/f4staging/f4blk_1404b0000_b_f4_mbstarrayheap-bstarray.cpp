// src/f4staging/f4blk_1404b0000_b_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include <utility>
#include <algorithm>

// @f4 0x1404bb2b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404bb2b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1404bb2b0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TAllocator) are ours; bytes no
// member names are gaps named by their offset)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_MUSIC = 0x31
};

// Thread-local memory context at TLS offset 0x9c0 with no shared-map name (src: PDB 1.10.155)
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (class AutoMemContext: constructor, destructor, Enter, Leave, iOldMemContext)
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

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x141b12c80
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PDB 1.10.155 (class BSIMusicTrack and its nested enumeration MUSIC_STATUS)
class BSIMusicTrack
{
public:
    enum MUSIC_STATUS
    {
        MS_INACTIVE = 0,
        MS_PLAYING = 1,
        MS_PAUSED = 2,
        MS_FINISHING = 3,
        MS_FINISHED = 4
    };

    virtual ~BSIMusicTrack();
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool abImmediate, float afFadeTime) = 0;
    virtual float GetDurationImpl() const = 0;
    virtual unsigned int GetType() const = 0;
    virtual bool TestCanPlay() const;
    virtual MUSIC_STATUS GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();

    MUSIC_STATUS eTrackStatus;  // 08
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: operator[], QBuffer, QAllocSize,
// AddUninitialized, Add and SetAllocSize with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    void* QBuffer() { return TAllocator::QBuffer(); }
    const void* QBuffer() const { return TAllocator::QBuffer(); }
    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    bool SetAllocSize(unsigned int auiNewAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), auiNewAllocSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (the free function template Shuffle over a BSTArray, named and with its parameter arArray as the PDB's instances of it have them; the body is ours)
template <class T, class TAllocator>
void Shuffle(BSTArray<T, TAllocator>& arArray)
{
    if (arArray.size > 1)
    {
        for (unsigned int uiIndex = arArray.size - 1; uiIndex > 0; --uiIndex)
        {
            const unsigned int uiSwapIndex = BSRandom::UnsignedInt(uiIndex + 1);
            T& rItem = arArray[uiIndex];
            T& rSwapItem = arArray[uiSwapIndex];
            std::swap(rItem, rSwapItem);
        }
    }
}

// src: PDB 1.10.155 (class, the destructor, virtual slots 0 to 6, flag and status accessors with their bodies,
// members at their offsets, static members, the size, 0x50)
class BSIMusicType
{
public:
    BSIMusicType();

    virtual ~BSIMusicType();
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool abImmediate) = 0;
    virtual void DoApplyDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();
    virtual void DoPrepare();

    bool GetFlag(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    unsigned int GetFlags() const { return uiFlags; }
    bool QCycleTracks() const { return GetFlag(MST_CYCLE_TRACKS); }
    bool QUseTrackOrder() const { return GetFlag(MST_USE_TRACK_ORDER); }
    void SetTypeStatus(BSIMusicTrack::MUSIC_STATUS aeNewStatus) { eTypeStatus = aeNewStatus; }

    static const unsigned int MST_PLAYS_ONCE = 1;
    static const unsigned int MST_ABRUPT_TRANSITION = 2;
    static const unsigned int MST_CYCLE_TRACKS = 4;
    static const unsigned int MST_USE_TRACK_ORDER = 8;
    static const unsigned int MST_REMOVAL_QUEUED = 16;
    static const unsigned int MST_PLAYS_OVER = 32;
    static const unsigned int MST_DOESNT_QUEUE = 64;
    static const unsigned char MusicPriorityHighestC;
    static const unsigned char MusicPriorityDefaultC;
    static const unsigned char MusicPriorityLowestC;

    unsigned int uiFlags;        // 08
    unsigned char ucPriority;    // 0c
    unsigned char ucPadding;     // 0d
    unsigned short usDucksOtherMusicBy;  // 0e
    float fFadeTime;             // 10
    unsigned int uiCurrentTrackIndex;  // 14
    BSTArray<unsigned int, BSTArrayHeapAllocator> TrackHistoryA;              // 18
    BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator> TracksA;                  // 30
    BSIMusicTrack::MUSIC_STATUS eTypeStatus;                                  // 48
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides, static members, members at their
// offsets, the size, 0x78)
class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    BGSMusicType();

    virtual ~BGSMusicType();
    virtual void DoUpdate();
private:
    virtual void DoPlay();
    virtual void DoPrepare();
public:
    virtual void DoPause();
private:
    virtual void DoFinish(bool abImmediate);
public:
    virtual void DoApplyDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();

    static const unsigned int uiTypeID;

    BSFixedString cFormEditorID;  // 70
};

// src: PC_PDB_2019 0x1404bb2b0
void BGSMusicType::DoPrepare()
{
    AutoMemContext memContext(MC_AUDIO_MUSIC, false, __FILE__, __LINE__);

    SetTypeStatus(BSIMusicTrack::MS_INACTIVE);

    if (!QCycleTracks()) return;
    if (TrackHistoryA.size != 0) return;

    unsigned int uiNewAllocSize = TracksA.size;
    if (TrackHistoryA.QAllocSize() > uiNewAllocSize) uiNewAllocSize = TrackHistoryA.QAllocSize();
    TrackHistoryA.SetAllocSize(uiNewAllocSize);

    for (unsigned int uiTrackIndex = 0; uiTrackIndex < TracksA.size; ++uiTrackIndex)
    {
        TrackHistoryA.Add(uiTrackIndex);
    }

    if (!QUseTrackOrder()) Shuffle(TrackHistoryA);
}
}   // namespace f4m_1404bb2b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
