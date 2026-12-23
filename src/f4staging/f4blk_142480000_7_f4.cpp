// src/f4staging/f4blk_142480000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142487220
namespace f4m_142487220 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142487220Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Files the allocations of a scope under a memory context.
struct Unknown142487220ContextScope {
    Unknown142487220ContextScope(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown142487220ContextScope() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

class BSIMusicTrack;

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.
class Unknown142487220UintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>.
class Unknown142487220TrackArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A music type.  src: PC_PDB_2019 BSIMusicType
class BSIMusicType {
public:
    // Flag values inferred from the code.
    static const uint32_t MST_REMOVAL_QUEUED = 0x10;
    static const uint32_t MST_DOESNT_QUEUE = 0x40;

    // The order of the virtual functions is inferred from the events that call them.
    virtual ~BSIMusicType();
    virtual void Resume();
    virtual void Pause();
    virtual void Finish(bool abImmediately);
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Restart();

    bool IsRemovalQueued() const { return ((uiFlags >> 4) & 1) != 0; }
    bool DoesntQueue() const { return ((uiFlags >> 6) & 1) != 0; }

    uint32_t uiFlags;
    uint8_t ucPriority;
    uint8_t ucPadding;
    uint16_t usDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrentTrackIndex;
    Unknown142487220UintArray TrackHistoryA;
    Unknown142487220TrackArray TracksA;
    int32_t eTypeStatus;
};

// An event of the music manager.  src: PC_PDB_2019 BSMusicEvent
struct BSMusicEvent {
    enum MUSIC_MESSAGE_TYPE {
        MUSIC_ADD,
        MUSIC_REMOVE,
        MUSIC_REMOVE_IMMEDIATE,
        MUSIC_PAUSE,
        MUSIC_UNPAUSE,
    };

    BSIMusicType* pMusicType;
    const MUSIC_MESSAGE_TYPE eMsgType;
    const char* pDebugMessage;
};

enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,
    BSEventNotifyControl_Stop,
};

template <class T>
class BSTEventSource;

class Unknown142487220MusicArray;

// BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveDown and MoveUp.
// src: PC_PDB_2019 0x142488230, 0x142488380
uint32_t FUN_142488230(Unknown142487220MusicArray* apArray, uint32_t aiIndex);
uint32_t FUN_142488380(Unknown142487220MusicArray* apArray, uint32_t aiIndex);

// The music types waiting to play, kept in priority order: a BSTBinaryHeap<BSIMusicType*>.
class Unknown142487220MusicArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Find(BSIMusicType* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (item == static_cast<BSIMusicType**>(data)[i]) {
                index = i;
            }
        }
        return index;
    }

    BSIMusicType* Top() const
    {
        BSIMusicType* top = nullptr;
        if (size) {
            top = static_cast<BSIMusicType**>(data)[0];
        }
        return top;
    }

    BSIMusicType*& operator[](uint32_t auiIndex) { return static_cast<BSIMusicType**>(data)[auiIndex]; }

    void RemoveAt(uint32_t auiIndex)
    {
        uint32_t last = size - 1;
        if (auiIndex == last) {
            size = last;
        } else {
            BSIMusicType*& item = (*this)[auiIndex];
            BSIMusicType*& lastItem = (*this)[last];
            BSIMusicType* temp = item;
            item = lastItem;
            lastItem = temp;
            --size;
            FUN_142488230(this, auiIndex);
        }
    }
};

extern BSIMusicType* DAT_146593c70;
extern uint32_t DAT_146593c78;
extern BSSpinLock DAT_146593c80;
extern Unknown142487220MusicArray DAT_146593c88;

// The music manager's event sink.  src: PC_PDB_2019 (anonymous namespace)::MusicEventSink
class Unknown142487220 {
public:
    BSEventNotifyControl FUN_142487220(const BSMusicEvent& aEvt, BSTEventSource<BSMusicEvent>* apSource);
};

// Adds, removes, pauses or resumes music types as the events ask.  src: PC_PDB_2019 0x142487220
BSEventNotifyControl Unknown142487220::FUN_142487220(const BSMusicEvent& aEvt, BSTEventSource<BSMusicEvent>* apSource)
{
    BSEventNotifyControl result = BSEventNotifyControl_Continue;
    Unknown142487220ContextScope context(0x31);
    BSAutoLock<BSSpinLock> guard(DAT_146593c80);
    switch (aEvt.eMsgType) {
    case BSMusicEvent::MUSIC_ADD:
        if (aEvt.pMusicType) {
            BSIMusicType* type = aEvt.pMusicType;
            uint32_t index = DAT_146593c88.Find(type);
            if (index != 0xffffffff && type->IsRemovalQueued()) {
                aEvt.pMusicType->uiFlags &= ~BSIMusicType::MST_REMOVAL_QUEUED;
                if (aEvt.pMusicType->eTypeStatus == 3 || aEvt.pMusicType->eTypeStatus == 4) {
                    aEvt.pMusicType->Finish(true);
                    aEvt.pMusicType->Restart();
                }
            } else {
                if (!type->DoesntQueue() || !DAT_146593c88.Top() || type->ucPriority < DAT_146593c88.Top()->ucPriority) {
                    Unknown142487220Functor functor;
                    functor.vtable = DAT_142c4a948;
                    functor.allocator = &DAT_146593c88;
                    uint32_t newIndex = DAT_146593c88.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), DAT_146593c88.capacity, sizeof(BSIMusicType*));
                    functor.vtable = DAT_142c496c8;
                    if (newIndex != 0xffffffff) {
                        BSIMusicType** slot = static_cast<BSIMusicType**>(DAT_146593c88.data) + newIndex;
                        if (slot) {
                            *slot = aEvt.pMusicType;
                        }
                        FUN_142488380(&DAT_146593c88, newIndex);
                    }
                }
            }
        }
        break;
    case BSMusicEvent::MUSIC_REMOVE:
    case BSMusicEvent::MUSIC_REMOVE_IMMEDIATE:
        if (aEvt.pMusicType) {
            if (DAT_146593c70 == aEvt.pMusicType) {
                DAT_146593c70->uiFlags |= BSIMusicType::MST_REMOVAL_QUEUED;
                DAT_146593c70->Finish(aEvt.eMsgType == BSMusicEvent::MUSIC_REMOVE_IMMEDIATE);
            } else {
                aEvt.pMusicType->Finish(true);
                for (uint32_t i = 0; i < DAT_146593c88.size; ++i) {
                    if (DAT_146593c88[i] == aEvt.pMusicType) {
                        DAT_146593c88.RemoveAt(i);
                        i = DAT_146593c88.size;
                    }
                }
            }
        }
        break;
    case BSMusicEvent::MUSIC_PAUSE:
        if (DAT_146593c70 && DAT_146593c78 == 0 && DAT_146593c70->eTypeStatus != 2) {
            DAT_146593c70->Pause();
        }
        ++DAT_146593c78;
        break;
    case BSMusicEvent::MUSIC_UNPAUSE:
        if (DAT_146593c78) {
            --DAT_146593c78;
            if (DAT_146593c70 && DAT_146593c78 == 0 && DAT_146593c70->eTypeStatus == 2) {
                DAT_146593c70->Resume();
            }
        }
        break;
    default:
        result = BSEventNotifyControl_Stop;
        break;
    }
    return result;
}
}   // namespace f4m_142487220
