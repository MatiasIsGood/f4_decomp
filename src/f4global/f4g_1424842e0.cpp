#include "MemoryManager.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern bool DAT_1438a3078;

class Movie {
public:
    struct PlaybackSettings {
        unsigned PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
        static PlaybackSettings Create(const char* apFilename, unsigned char aOptions = 0x30,
                                       const char* apSuffix = 0, unsigned aPreferredAudioTrack = 1) {
            PlaybackSettings settings = { aPreferredAudioTrack, apFilename, apSuffix, aOptions };
            return settings;
        }
    };
};
inline void* operator new[](size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
inline void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
struct MovieMemoryContext {
    unsigned previous;
    MovieMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 70; }
    ~MovieMemoryContext() { DAT_146a8c9c0 = previous; }
};
struct BSSemaphore { void* handle; };
class MoviePlayer {
public:
    virtual ~MoviePlayer();
    virtual void MuteAudio();
    virtual void UnmuteAudio();
    virtual void PauseMusic();
    virtual void UnPauseMusic();
    virtual void ResumeAudioThread();
    virtual void SuspendAudioThread();
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual unsigned GetScreenWidth();
    virtual unsigned GetScreenHeight();
    virtual bool IsRendererInsideFrame();
    virtual void QueueResourceDeletion();
    virtual unsigned GetMainThreadID();

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)();
    bool bWaitingForSequenceToEnd, bStopSequence, bLetterBoxedSequence, Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled, StreamingInstallComplete;

    bool Play(const Movie::PlaybackSettings&, bool);
    void PlaySequence(char* apString) throw();
};

// src: PC_PDB_2019 0x1424842e0
void MoviePlayer::PlaySequence(char* apString) throw()
{
    MovieMemoryContext context;
    LockRenderer();
    char* sequence = new char[strlen(apString) + 1];
    char* dest = sequence;
    const char* src = apString;
    char ch;
    do {
        ch = *src++;
        *dest++ = ch;
    } while (ch);
    char* ptokContext = 0;
    char* token = strtok_s(sequence, ",", &ptokContext);
    Movie::PlaybackSettings settings = Movie::PlaybackSettings::Create(token);
    bBinkOpenSignaled = false;
    settings.Options |= 1;
    if (DAT_1438a3078)
        settings.Options |= 4;
    else
        settings.Options &= ~4;
    if (bLetterBoxedSequence)
        settings.Options |= 8;
    else
        settings.Options &= ~8;
    while (token) {
        if (!bStopSequence) {
            const char* extension = settings.pFilename + strlen(settings.pFilename) - 3;
            if (!_stricmp(extension, "bik") || !_stricmp(extension, "bk2"))
                Play(settings, false);
        }
        settings.pFilename = token = strtok_s(0, ",", &ptokContext);
    }
    delete[] sequence;
    bStopSequence = false;
    if (!bWaitingForSequenceToEnd)
        hSequenceThreadHandle = 0;
    unsigned long currentThread = GetCurrentThreadId();
    if (currentThread != GetMainThreadID() && !bBinkOpenSignaled) {
        ReleaseSemaphore(OpenBinkSema.handle, 1, 0);
        bBinkOpenSignaled = true;
    }
    UnlockRenderer();
}
