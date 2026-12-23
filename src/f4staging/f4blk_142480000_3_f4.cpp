// src/f4staging/f4blk_142480000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x142483c80
namespace f4m_142483c80 {
struct BINK;
extern "C" __declspec(dllimport) int BinkPause(BINK* handle, int pause);

extern char DAT_1438cc980[];         // src: PC_PDB_2019, cbuffer
extern unsigned int DAT_1438cce00;   // src: PC_PDB_2019, uiinitFence

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    MEM_CONTEXT_MOVIE = 70 // src: reasoned memory context for movie allocations
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x142485000
class Movie {
public:
    struct PlaybackSettings {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    Movie()
        : pBink(nullptr), pFrameBuffers(nullptr), pAudioBuffer(nullptr), playbackRate(1),
          volume(1.0f), pan(0.0f), frameWidth(0), frameHeight(0), paused(false), loop(false) {}

    virtual ~Movie();
    bool OpenBink(const PlaybackSettings& arSettings);

    BINK* pBink;

private:
    // src: reasoned names from the movie constructor's initial values
    void* pFrameBuffers;
    void* pAudioBuffer;
    unsigned int playbackRate;
    float volume;
    float pan;
    unsigned int frameWidth;
    unsigned int frameHeight;
    bool paused;
    bool loop;
};

// src: PC_PDB_2019 0x142483c80
class MoviePlayer {
public:
    virtual ~MoviePlayer();
    bool Open(const Movie::PlaybackSettings& arSettings);

private:
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
};

// src: PC_PDB_2019 0x142483c80
bool MoviePlayer::Open(const Movie::PlaybackSettings& arSettings) {
    AutoMemContext memoryContext(MEM_CONTEXT_MOVIE);
    void* storage = MemoryManager::Instance().Allocate(sizeof(Movie), 0, false);
    pCurrentMovie = storage ? new (storage) Movie : nullptr;

    const bool opened = pCurrentMovie->OpenBink(arSettings);
    if (!opened) {
        if (pCurrentMovie) {
            delete pCurrentMovie;
            pCurrentMovie = nullptr;
        }
        if (!pCurrentMovie && pPausedMovie) {
            pCurrentMovie = pPausedMovie;
            pPausedMovie = nullptr;
            BinkPause(pCurrentMovie->pBink, 0);
        }
    }

    return opened;
}
}   // namespace f4m_142483c80

// @f4 0x142483db0
namespace f4m_142483db0 {
extern "C" __declspec(dllimport) int BinkPause(void*, int);

class Movie {
public:
    struct PlaybackSettings {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };
    virtual ~Movie();
    bool Play(const PlaybackSettings&);
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
    Movie() : hBink(0), unk10(0), unk18(0), unk20(1), unk24(1.0f),
              unk28(0), unk2c(0), unk30(0), unk34(0) {}
    void* hBink;
    void* unk10;
    void* unk18;
    unsigned int unk20;
    float unk24;
    unsigned int unk28, unk2c, unk30;
    unsigned short unk34;
};

class MoviePlayer {
public:
    virtual ~MoviePlayer();
    bool Play(const Movie::PlaybackSettings& arSettings, bool aAlreadyOpened);
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
};

class ScopedMovieContext {
    unsigned int previous;
public:
    ScopedMovieContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 70; }
    ~ScopedMovieContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x142483db0
bool MoviePlayer::Play(const Movie::PlaybackSettings& arSettings, bool aAlreadyOpened)
{
    ScopedMovieContext context;
    if (!aAlreadyOpened) {
        if (pCurrentMovie) {
            BinkPause(pCurrentMovie->hBink, 1);
            pPausedMovie = pCurrentMovie;
            pCurrentMovie = 0;
        }
        Movie* movie;
        if (bUseThreadLoadedMovie && pThreadLoadedMovie) {
            movie = pThreadLoadedMovie;
            pThreadLoadedMovie = 0;
            bUseThreadLoadedMovie = false;
        } else {
            movie = new Movie;
        }
        pCurrentMovie = movie;
    }
    bool played = pCurrentMovie->Play(arSettings);
    if (pCurrentMovie) {
        delete pCurrentMovie;
        pCurrentMovie = 0;
    }
    if (!pCurrentMovie && pPausedMovie) {
        pCurrentMovie = pPausedMovie;
        pPausedMovie = 0;
        BinkPause(pCurrentMovie->hBink, 0);
    }
    return played;
}
}   // namespace f4m_142483db0
