// src/f4staging/f4blk_142480000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424840d0
namespace f4m_1424840d0 {
struct Movie;
struct BinkMovieStoppedPlayingEvent
{
    uint8_t value;
};

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a68660;
extern "C" uint8_t* DAT_145a68650;

extern "C" bool FUN_142485310(Movie* movie, bool a, bool b);
extern "C" void* FUN_140ba20c0(void* buffer, void* source);
extern "C" void FUN_142484c60(void* eventSource, void* event);
extern "C" void FUN_1424841c0(void* player);

struct Movie
{
    uint8_t pad[0x30];
    int field30;
};

class MoviePlayer
{
public:
    virtual void vf0();
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    void* pPausedMovie;
    void* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    uint8_t pad31[7];
    void* fpThreadLoadCallback;
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    uint8_t pad48[8];
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;

    bool Update();
};

// Saves the thread's allocation-context word around the update.
struct AutoMovieContext
{
    unsigned int previous;
    AutoMovieContext() { previous = DAT_146a8c9c0; DAT_146a8c9c0 = 0x46; }
    ~AutoMovieContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x1424840d0
bool MoviePlayer::Update()
{
    AutoMovieContext context;
    bool result = false;

    Movie* movie = this->pCurrentMovie;
    if (movie != 0 && movie->field30 != 0)
    {
        result = FUN_142485310(movie, this->Loop, this->bLetterBoxedSequence);
        if (!result)
        {
            BinkMovieStoppedPlayingEvent event;
            memset(&event, 0, sizeof(event));
            uint8_t* source = DAT_145a68650;
            if (source == 0)
            {
                source = (uint8_t*)FUN_140ba20c0(&DAT_145a68660, DAT_1458cec18 + 0x10);
                DAT_145a68650 = source;
            }
            FUN_142484c60(source + 0x10, &event);
            this->bStopSequence = true;
            FUN_1424841c0(this);
        }
    }

    return result;
}
}   // namespace f4m_1424840d0

// @f4 0x1424841c0
namespace f4m_1424841c0 {
struct BinkMovie;

struct MovieSlot
{
    void** dispatch;
    BinkMovie* movie;
};

struct MoviePlayer
{
    void* dispatch;
    void* playbackContext;
    void* movieName;
    MovieSlot* playing;
    MovieSlot* queued;
};

extern "C" __declspec(dllimport) void BinkPause(BinkMovie* movie, int32_t pause);

void FUN_1424841c0(MoviePlayer* player)
{
    MovieSlot* playing = player->playing;
    if (playing)
    {
        typedef void (*ReleaseMovie)(MovieSlot*, uint32_t);
        reinterpret_cast<ReleaseMovie>(playing->dispatch[0])(playing, 1);
        player->playing = 0;
    }
    if (!player->playing)
    {
        MovieSlot* queued = player->queued;
        if (queued)
        {
            player->playing = queued;
            player->queued = 0;
            BinkPause(queued->movie, 0);
        }
    }
}
}   // namespace f4m_1424841c0

// @f4 0x142484220
namespace f4m_142484220 {
class DispatchInterface142484220_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_142484220(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface142484220_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x30) = 0;
    return;
}
}   // namespace f4m_142484220

// @f4 0x142484260
namespace f4m_142484260 {
extern "C" __declspec(dllimport) int BinkPause(void* bink, int pause);

// A Bink movie slot: the Bink handle sits after a leading field.
struct BinkMovieSlot
{
    void* unk00;
    void* bink;    // 0x08
};

// Owner of the current and previous Bink movie slots.
struct BinkMovieOwner
{
    char  unk00[0x18];
    BinkMovieSlot* current;   // 0x18
    BinkMovieSlot* previous;  // 0x20
};

void FUN_142484260(BinkMovieOwner* self)
{
    if (self->current)
    {
        BinkPause(self->current->bink, 1);

        BinkMovieSlot* old = self->current;
        self->current = 0;
        self->previous = old;
    }
}
}   // namespace f4m_142484260

// @f4 0x142484530
namespace f4m_142484530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

void FUN_142484530(UnkObject* self) {
    self->unk41 = 1;
}
}   // namespace f4m_142484530

// @f4 0x142484540
namespace f4m_142484540 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct FUN_142484540_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint8_t* unk18;
};

extern "C" void FUN_142484540(FUN_142484540_Struct* self)
{
    while (self->unk10 != nullptr) {
        uint8_t* p = self->unk18;
        if (p != nullptr && p[0x34] == 0) {
            break;
        }
        Sleep(1);
    }
}
}   // namespace f4m_142484540

// @f4 0x142484580
namespace f4m_142484580 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual uint32_t unknown048();
    virtual uint32_t unknown050();
};

float FUN_142484580(Object* object, uint32_t firstCount, uint32_t secondCount, bool useFirst)
{
    if (useFirst)
        return (float)object->unknown048() / (float)firstCount;
    return (float)object->unknown050() / (float)secondCount;
}
}   // namespace f4m_142484580

// @f4 0x1424845d0
namespace f4m_1424845d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual unsigned int V9();
};



float FUN_1424845d0(Object* apThis, float afArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	if ((unsigned char)auiArg3)
	{
	return 0.0f;
	}
	unsigned int r0 = apThis->V9();
	return ((float)((__int64)((unsigned __int64)((unsigned int)r0))) - ((float)((__int64)((unsigned __int64)((unsigned int)auiArg2))) * afArg1)) * 0.5f;
}
}   // namespace f4m_1424845d0

// @f4 0x142484630
namespace f4m_142484630 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual unsigned int V10();
};



float FUN_142484630(Object* apThis, float afArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	if (!(unsigned char)auiArg3)
	{
	return 0.0f;
	}
	unsigned int r0 = apThis->V10();
	return ((float)((__int64)((unsigned __int64)((unsigned int)r0))) - ((float)((__int64)((unsigned __int64)((unsigned int)auiArg2))) * afArg1)) * 0.5f;
}
}   // namespace f4m_142484630

// @f4 0x1424846d0
namespace f4m_1424846d0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const unsigned char DAT_14302d5d8[];
extern void* DAT_146593be8;

extern void FUN_141b0f450(void* buffer, void* flag);
extern void* FUN_141b0efd0(void* pool, unsigned size, unsigned alignment, bool aligned);
extern void FUN_142485000(void* movie, void* settings);

union SettingValue
{
    unsigned int track;
    unsigned char option;
    __int64 all;
};

struct PlaybackSettings
{
    __int64 preferredAudioTrackAndPad;
    const char* pFilename;
    const char* pSuffix;
    __int64 optionsAndPad;
};

struct Movie
{
    virtual void ProcessEvent();
    void* pBink;
    void* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    unsigned int ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;

    __forceinline Movie();
};

__forceinline Movie::Movie()
{
    pBink = nullptr;
    pTextureSet = nullptr;
    uiFrameCount = 0;
    uiNumFramesSkipped = 0;
    PreferredAudioTrack = 1;
    fScale = 1.0f;
    fXCoordOffset = 0.0f;
    fYCoordOffset = 0.0f;
    ePlayingState = 0;
    bLoading = false;
    Loop = false;
}

struct MoviePlayer
{
    void* vftable;
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    void* pCurrentMovie;
    void* pPausedMovie;
    void* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)();

    static unsigned long MovieLoadingThread(void* apFileName);
};

// src: PC_PDB_2019 0x1424846d0
unsigned long MoviePlayer::MovieLoadingThread(void* apFileName)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Movie* movie = (Movie*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (movie)
        movie->Movie::Movie();
    else
        movie = nullptr;

    PlaybackSettings settings;
    SettingValue values[4];
    values[0].track = 1;
    __int64 trackValue = values[0].all;
    values[3].option = 117;
    settings.preferredAudioTrackAndPad = trackValue;
    __int64 optionValue = values[3].all;
    settings.pFilename = (const char*)apFileName;
    settings.pSuffix = nullptr;
    settings.optionsAndPad = optionValue;
    FUN_142485000(movie, &settings);

    MoviePlayer* player = (MoviePlayer*)DAT_146593be8;
    player->pThreadLoadedMovie = movie;
    player->hMovieLoadingThreadHandle = nullptr;
    player->bUseThreadLoadedMovie = (movie != nullptr);
    player->fpThreadLoadCallback();
    player->fpThreadLoadCallback = nullptr;
    return 0;
}
}   // namespace f4m_1424846d0

// @f4 0x1424847c0
namespace f4m_1424847c0 {
// src: PC_PDB_2019 0x1424847c0 (MoviePlayer::MovieLoadingThreadWithSettings, BSMovie/MoviePlayer.cpp)
// Loading-thread entry point: creates a Movie, opens the Bink file described by the settings, hands the movie to the
// player and runs (then clears) the load callback.

extern unsigned int DAT_1438cce00;      // MemoryManager::uiinitFence
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitFence);   // MemoryManager::UpdateInitState

// src: PC_PDB_2019 (Movie, reduced; field names reasoned from the constructor defaults)
class Movie
{
public:
    // src: PC_PDB_2019 (Movie::PlaybackSettings)
    struct PlaybackSettings
    {
        unsigned int uiID;          // 00
        const char* pFileName;      // 08
        void* pUserData;            // 10
        unsigned char ucFlags;      // 18
    };

    Movie()
        : pBink(0), pTexture(0), pSound(0), iPlayCount(1), fVolume(1.0f), uiFrame(0), uiFrameCount(0), uiLoops(0),
          bPlaying(false), bPaused(false)
    {
    }
    virtual ~Movie();

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory);

    bool OpenBink(const PlaybackSettings& arSettings);

    void* pBink;            // 08
    void* pTexture;         // 10
    void* pSound;           // 18
    int iPlayCount;         // 20
    float fVolume;          // 24
    unsigned int uiFrame;   // 28
    unsigned int uiFrameCount;  // 2c
    unsigned int uiLoops;   // 30
    bool bPlaying;          // 34
    bool bPaused;           // 35
};

// src: PC_PDB_2019 (MoviePlayer)
class MoviePlayer
{
public:
    virtual ~MoviePlayer();

    static unsigned long MovieLoadingThreadWithSettings(void* apSettings);

    void* hMovieLoadingThreadHandle;    // 08
    void* hSequenceThreadHandle;        // 10
    Movie* pCurrentMovie;               // 18
    Movie* pPausedMovie;                // 20
    Movie* pThreadLoadedMovie;          // 28
    bool bUseThreadLoadedMovie;         // 30
    void (*fpThreadLoadCallback)();     // 38
};

extern MoviePlayer* DAT_146593be8;      // MoviePlayer singleton

unsigned long MoviePlayer::MovieLoadingThreadWithSettings(void* apSettings)
{
    const Movie::PlaybackSettings* pSettings = (const Movie::PlaybackSettings*)apSettings;
    Movie* pMovie = new Movie;
    Movie::PlaybackSettings settings = {};
    settings.ucFlags = pSettings->ucFlags;
    settings.uiID = pSettings->uiID;
    settings.pFileName = pSettings->pFileName;
    settings.pUserData = pSettings->pUserData;
    settings.ucFlags |= 0x75;
    pMovie->OpenBink(settings);
    MoviePlayer* pPlayer = DAT_146593be8;
    pPlayer->pThreadLoadedMovie = pMovie;
    pPlayer->hMovieLoadingThreadHandle = 0;
    pPlayer->bUseThreadLoadedMovie = pMovie != 0;
    pPlayer->fpThreadLoadCallback();
    pPlayer->fpThreadLoadCallback = 0;
    return 0;
}
}   // namespace f4m_1424847c0

// @f4 0x1424848c0
namespace f4m_1424848c0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* source;
    bool hasSource;
    uint8_t unknown031[0x7];
    void (*callback)(Object* object);
};

void FUN_1424848c0(Object* object, void* source)
{
    object->source = source;
    object->hasSource = source != nullptr;
    object->unknown008 = 0;
    object->callback(object);
    object->callback = nullptr;
}
}   // namespace f4m_1424848c0

// @f4 0x142484900
namespace f4m_142484900 {
// src: reasoned name. Stops the Bink movie queue: deletes the current movie; when another is queued it becomes the
// current one and is un-paused (BinkPause(bink, 0)), and that one is deleted in turn, until none is left.

extern "C" __declspec(dllimport) int BinkPause(void* bink, int pause);

class BinkMovie
{
public:
    virtual ~BinkMovie();

    void* bink;   // 08
};

class BinkMovieQueue
{
public:
    void Clear();

    char unk00[0x18];
    BinkMovie* current;   // 18
    BinkMovie* next;      // 20
};

void BinkMovieQueue::Clear()
{
    while (current) {
        if (current) {
            delete current;
            current = 0;
        }
        if (next) {
            current = next;
            next = 0;
            BinkPause(current->bink, 0);
        }
    }
}
}   // namespace f4m_142484900

// @f4 0x142484980
namespace f4m_142484980 {
// src: reasoned name. Allocation hook of the audio code (BSAudio neighbours): takes a 32-bit size and allocates it
// from the MemoryManager under memory context 0x46.

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state) throw();

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void* AudioMemoryAllocate(uint32_t size)
{
    MemoryContextScope scope(0x46);
    return GetMemoryManager().Allocate(size, 0, false);
}
}   // namespace f4m_142484980

// @f4 0x142484a00
namespace f4m_142484a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void BinkFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142484a00

// @f4 0x142484a40
namespace f4m_142484a40 {
struct Manager142484a40 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source142484a40 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager142484a40* DAT_145a68650;
extern Source142484a40* DAT_1458cec18;
extern char DAT_145a68660[];
Manager142484a40* FUN_140ba20c0(void* storage, void* source);
void FUN_142484c60(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_142484a40(void* item)
{
    Manager142484a40* manager = DAT_145a68650;
    if (manager == NULL)
    {
        manager = FUN_140ba20c0(DAT_145a68660, DAT_1458cec18->data);
        DAT_145a68650 = manager;
    }
    FUN_142484c60(manager->items, item);
}
}   // namespace f4m_142484a40

// @f4 0x142484b20
namespace f4m_142484b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioUtil {
    struct MasterVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMasterVolumeChangedEvent@BSAudioUtil@@@@)
template <>
class BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142484b20

// @f4 0x142484b70
namespace f4m_142484b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_14302d5c0[];
extern unsigned char DAT_14302d5d8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141ac9a70();
void* FUN_141acd050(void*, int, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142483910(Object*, int);

void* FUN_142484b70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302d5d8;
    FUN_142483910(apArg1, apArg2);
    void* result2 = FUN_141ac9a70();
    FUN_141acd050(result2, 0, apArg1);
    apArg1->m0 = DAT_14302d5c0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142484b70

// @f4 0x142484bf0
namespace f4m_142484bf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_14302d5f8[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_142484bf0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302d5f8;
    CloseHandle(apArg1->m48);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142484bf0

// @f4 0x142484c60
namespace f4m_142484c60 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142484c60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown142484c60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent142484c60;
class Unknown142484c60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink142484c60 {
public:
    virtual ~UnknownSink142484c60();
    virtual int ProcessEvent(const UnknownEvent142484c60* event, Unknown142484c60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown142484c60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink142484c60*> sinks;
    BSTArray<UnknownSink142484c60*> pendingRegisters;
    BSTArray<UnknownSink142484c60*> pendingUnregisters;
    int8_t notifying;

    void FUN_142484c60(const UnknownEvent142484c60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown142484c60::FUN_142484c60(const UnknownEvent142484c60* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_142484c60

// @f4 0x142484f70
namespace f4m_142484f70 {
// The object whose semaphore is released.  src: reasoned name
struct Object
{
    uint8_t pad000[0x48];
    void*   semaphore;   // +0x48
    uint8_t released;    // +0x50
};

// ReleaseSemaphore from the delay-loaded kernel import.  src: reasoned name
extern "C" int (*DAT_142c17400)(void* semaphore, int32_t count, int32_t* previous);

// Releases one count and records that the object was released.  src: reasoned name
void FUN_142484f70(Object* self)
{
    DAT_142c17400(self->semaphore, 1, NULL);
    self->released = 1;
}
}   // namespace f4m_142484f70
