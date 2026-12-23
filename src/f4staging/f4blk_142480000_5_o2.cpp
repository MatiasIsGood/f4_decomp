// src/f4staging/f4blk_142480000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <sys/stat.h>
#include "BSTEventSink.h"

// @f4 0x142485000
namespace f4m_142485000 {
// src: Bink SDK (bink.h)
struct BINK;
struct BINKTEXTURESET;
extern "C" __declspec(dllimport) BINK* __stdcall BinkOpen(const char* name, unsigned int flags);

enum
{
    BINKPRELOADALL = 0x00002000,
    BINKNOTHREADEDIO = 0x08000000
};

// The movie player singleton behind DAT_146593be8 (src: RTTI vtables and BGSMoviePlayer::Create, which stores the
// object there). MoviePlayer is the interface; BGSMoviePlayer implements the pure slots. The slot and member names
// below are reasoned from how this function uses them.
class MoviePlayer
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Lock();
    virtual void Unlock();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual DWORD GetThreadID();

    bool IsRunning() const
    {
        if (!hThread)
        {
            return false;
        }
        DWORD exitCode;
        GetExitCodeThread(hThread, &exitCode);
        return exitCode == STILL_ACTIVE;
    }
    void Wake()
    {
        ReleaseSemaphore(hSemaphore, 1, NULL);
        bWoken = true;
    }

    void* unk08;
    HANDLE hThread; // 0x10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HANDLE hSemaphore; // 0x48
    bool bWoken;       // 0x50
};

extern MoviePlayer* DAT_146593be8;

namespace BSAudioUtil
{
struct MasterVolumeChangedEvent;
}

class Movie : public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
{
public:
    enum PLAYING_STATE
    {
        PLAYING_STATE_NONE = 0
    };

    // Bits of PlaybackSettings::Options that OpenBink reads (names reasoned from use).
    enum
    {
        OPTION_PRELOAD_IF_SMALL = 0x04,
        OPTION_PRELOAD_ALWAYS = 0x40
    };

    struct PlaybackSettings
    {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    bool OpenBink(const PlaybackSettings& arSettings);

private:
    static void AppendSuffixToFilename(char* const apFilename, unsigned __int64 auiSize, const char* const apSuffix);
    static void SelectSoundTrack(unsigned int auiTrack, unsigned int& aruiOpenFlags);
    static int GetPreloadSizeLimit();
    void SetupAudioHandler(unsigned int auiTrack);

    BINK* pBink;
    BINKTEXTURESET* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    PLAYING_STATE ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;
};

// Where the game's movies are.
static const char* const pVideoDirectory = "Data\\Video\\";

// src: PC_PDB_2019 0x142485000
bool Movie::OpenBink(const PlaybackSettings& arSettings)
{
    char localizedVideoPath[MAX_PATH] = "";
    char defaultVideoPath[MAX_PATH] = "";

    strcpy(defaultVideoPath, pVideoDirectory);
    strcat_s(defaultVideoPath, MAX_PATH, arSettings.pFilename);
    if (arSettings.pSuffix)
    {
        strcpy(localizedVideoPath, defaultVideoPath);
        AppendSuffixToFilename(localizedVideoPath, MAX_PATH, arSettings.pSuffix);
    }

    // The localized file wins when it exists; it carries its speech on track 1.
    unsigned int uiaudioTrack = arSettings.PreferredAudioTrack;
    struct stat stats;
    const char* pvideoPath = NULL;
    if (stat(localizedVideoPath, &stats) != -1)
    {
        pvideoPath = localizedVideoPath;
        uiaudioTrack = 1;
    }
    else if (stat(defaultVideoPath, &stats) != -1)
    {
        pvideoPath = defaultVideoPath;
    }

    if (pvideoPath)
    {
        unsigned int uibinkOpenFlags = 0;
        if (arSettings.Options & (OPTION_PRELOAD_IF_SMALL | OPTION_PRELOAD_ALWAYS))
        {
            if (stats.st_size <= GetPreloadSizeLimit() || (arSettings.Options & OPTION_PRELOAD_ALWAYS))
            {
                uibinkOpenFlags |= BINKPRELOADALL;
            }
        }
        SelectSoundTrack(uiaudioTrack, uibinkOpenFlags);
        // Off the player's own thread, Bink must not start its background reader.
        DWORD currentThread = GetCurrentThreadId();
        if (currentThread != DAT_146593be8->GetThreadID())
        {
            uibinkOpenFlags |= BINKNOTHREADEDIO;
        }

        DAT_146593be8->Lock();
        pBink = BinkOpen(pvideoPath, uibinkOpenFlags);
        if (!pBink)
        {
            ePlayingState = PLAYING_STATE_NONE;
        }
        else
        {
            SetupAudioHandler(uiaudioTrack);
        }
        if (DAT_146593be8->IsRunning())
        {
            DAT_146593be8->Wake();
        }
        DAT_146593be8->Unlock();
    }

    return pBink != NULL;
}
}   // namespace f4m_142485000

// @f4 0x142485200
namespace f4m_142485200 {
// src: PC_PDB_2019 0x142485200
//
// Opens the Bink video described by the playback settings and rebuilds the
// scaling and offset values used to draw it.

struct BINKTEXTURESET;

class MoviePlayer
{
public:
    float CalculateScale(unsigned int uiWidth, unsigned int uiHeight, bool abFullscreen);
    float CalculateXOffset(float fScale, unsigned int uiWidth, bool abFullscreen);
    float CalculateYOffset(float fScale, unsigned int uiHeight, bool abFullscreen);
};

extern MoviePlayer* DAT_146593be8;

BINKTEXTURESET* Open_RAD_3D_image_pow2(unsigned int uiWidth, unsigned int uiHeight,
    unsigned int uiChannels, unsigned int uiFlags, float fScale, float fXOffset, float fYOffset);

class Movie
{
public:
    struct PlaybackSettings
    {
        char m_pad00[0x18];
        unsigned char m_uiReserved : 3;   // +0x18 bits 0..2
        unsigned char m_bFullscreen : 1;  // +0x18 bit 3
    };

    class BinkData
    {
    public:
        unsigned int m_uiWidth;    // +0x00
        unsigned int m_uiHeight;   // +0x04
    };

    bool LoadBink(PlaybackSettings const& arSettings);
    bool OpenBink(PlaybackSettings const& arSettings);

    char m_pad00[8];
    BinkData* m_pBinkData;             // +0x08
    BINKTEXTURESET* m_pTextureSet;     // +0x10
    char m_pad18[0x0c];
    float m_fScale;                    // +0x24
    float m_fXOffset;                  // +0x28
    float m_fYOffset;                  // +0x2c
    int m_iUnknown30;                  // +0x30
};

bool Movie::LoadBink(PlaybackSettings const& arSettings)
{
    if (this->m_pBinkData == 0)
    {
        if (!this->OpenBink(arSettings))
            return false;
    }

    this->m_fScale = DAT_146593be8->CalculateScale(
        this->m_pBinkData->m_uiWidth, this->m_pBinkData->m_uiHeight, arSettings.m_bFullscreen);
    this->m_fXOffset = DAT_146593be8->CalculateXOffset(
        this->m_fScale, this->m_pBinkData->m_uiWidth, arSettings.m_bFullscreen);
    this->m_fYOffset = DAT_146593be8->CalculateYOffset(
        this->m_fScale, this->m_pBinkData->m_uiHeight, arSettings.m_bFullscreen);

    this->m_pTextureSet = Open_RAD_3D_image_pow2(
        this->m_pBinkData->m_uiWidth, this->m_pBinkData->m_uiHeight, 4, 0x100,
        this->m_fScale, this->m_fXOffset, this->m_fYOffset);

    if (this->m_pTextureSet == 0)
    {
        this->m_iUnknown30 = 0;
        return false;
    }

    return true;
}
}   // namespace f4m_142485200

// @f4 0x142485310
namespace f4m_142485310 {
struct BINK {
    uint32_t width;
    uint32_t height;
    uint32_t frames;    // 0x08
};

extern "C" __declspec(dllimport) int32_t BinkWait(BINK* bink);
extern "C" __declspec(dllimport) void BinkNextFrame(BINK* bink);
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

struct NiColorA {
    NiColorA(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
    float r, g, b, a;
};

extern float DAT_1438c50f8, DAT_1438c50fc, DAT_1438c5100, DAT_1438c5104;   // movie clear color
extern char DAT_146541f91;
extern char DAT_146541ef0;

struct Renderer_1461e0900;
struct RenderPipeline;
extern Renderer_1461e0900 DAT_1461e0900;
extern RenderPipeline DAT_14384fd30;

void FUN_141d0b390(Renderer_1461e0900* renderer);
void FUN_141d0b3b0(Renderer_1461e0900* renderer);
void FUN_141d0b760(Renderer_1461e0900* renderer);
void FUN_141d0b420(Renderer_1461e0900* renderer, uint32_t flags);
void FUN_141d0b670(Renderer_1461e0900* renderer);
void FUN_141d21ab0(void* target, const NiColorA* color, float depth, float stencil);
void FUN_141d318b0(RenderPipeline*, unsigned, int, unsigned);
void FUN_141d31940(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void FUN_141d31b20(RenderPipeline*);

class MovieTexture_1424865c0;
int32_t FUN_142486970(BINK* bink, MovieTexture_1424865c0* texture, bool copyAll);
void FUN_1424865c0(MovieTexture_1424865c0* texture);

class Main_146593be8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual bool IsRenderTargetBound();

    char pad08[0x41 - 0x08];
    bool quitting;              // 0x41
};

extern Main_146593be8* DAT_146593be8;

class BinkMoviePlayer_142485310 {
public:
    bool FUN_142485310(bool forceContinue, bool skipClear);

    void* vtable;
    BINK* bink;                 // 0x08
    MovieTexture_1424865c0* texture;    // 0x10
    uint32_t frameCount;        // 0x18
    uint32_t skippedFrames;     // 0x1c
    char pad20[0x30 - 0x20];
    uint32_t state;             // 0x30
};

bool BinkMoviePlayer_142485310::FUN_142485310(bool forceContinue, bool skipClear) {
    bool result = DAT_146593be8->quitting == false;
    if (result) {
        FUN_141d0b390(&DAT_1461e0900);
        bool frameReady = BinkWait(bink) == 0;
        if (frameReady) {
            int32_t skipped = FUN_142486970(bink, texture, true);
            if (skipped)
                skippedFrames += skipped;
            BinkNextFrame(bink);
            frameCount += skipped + 1;
        }
        if (state == 2 || frameReady) {
            if (!skipClear && DAT_146541f91) {
                NiColorA color(DAT_1438c50f8, DAT_1438c50fc, DAT_1438c5100, DAT_1438c5104);
                FUN_141d21ab0(&DAT_146541ef0, &color, 0.0f, 1.0f);
            }
            FUN_141d318b0(&DAT_14384fd30, 0, 0, 0);
            FUN_141d31940(&DAT_14384fd30, 1, 0, 0, false);
            FUN_141d31b20(&DAT_14384fd30);
            FUN_141d0b760(&DAT_1461e0900);
            bool bindTarget = DAT_146593be8->IsRenderTargetBound() == false;
            if (bindTarget)
                FUN_141d0b420(&DAT_1461e0900, 0);
            FUN_1424865c0(texture);
            if (bindTarget)
                FUN_141d0b670(&DAT_1461e0900);
        }
        FUN_141d0b3b0(&DAT_1461e0900);
        result = frameCount < bink->frames || forceContinue;
        if (state != 2)
            Sleep(1);
    }
    return result;
}
}   // namespace f4m_142485310

// @f4 0x1424854f0
namespace f4m_1424854f0 {
void FUN_1424862c0();

void FUN_1424854f0(void)
{
    FUN_1424862c0();
    return;
}
}   // namespace f4m_1424854f0

// @f4 0x142485500
namespace f4m_142485500 {
// src: Bink imports (declared by hand)
extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(uint64_t param);
extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* open, uint64_t param);

// Reasoned: selects DirectSound for Bink when asked.
void FUN_142485500(void* unused, bool enable)
{
    if (enable)
        BinkSetSoundSystem(BinkOpenDirectSound, 0);
}
}   // namespace f4m_142485500

// @f4 0x142485520
namespace f4m_142485520 {
extern unsigned char DAT_1461e0900[];
extern void* DAT_146593bf0;
extern void* DAT_146593bf8;

void FUN_141d10860(void*, void*);
void FUN_141d10f10(void*, void*);

void FUN_142485520()
{
    if (DAT_146593bf0 != 0) {
        FUN_141d10860(DAT_1461e0900, DAT_146593bf0);
    }
    if (DAT_146593bf8 != 0) {
        FUN_141d10f10(DAT_1461e0900, DAT_146593bf8);
    }
}
}   // namespace f4m_142485520

// @f4 0x142485570
namespace f4m_142485570 {
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void* handle, uint32_t* exitCode);

struct FUN_142485570_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* threadHandle;
};

extern "C" bool FUN_142485570(FUN_142485570_Struct* self)
{
    void* handle = self->threadHandle;
    if (handle == nullptr) {
        return false;
    }
    uint32_t exitCode;
    GetExitCodeThread(handle, &exitCode);
    return exitCode == 0x103;
}
}   // namespace f4m_142485570

// @f4 0x1424855b0
namespace f4m_1424855b0 {
extern void *DAT_146593be8;
void FUN_1424842e0(void *manager, void *object);

int FUN_1424855b0(void *object)
{
    FUN_1424842e0(DAT_146593be8, object);
    return 0;
}
}   // namespace f4m_1424855b0

// @f4 0x1424855d0
namespace f4m_1424855d0 {
extern void* DAT_142c174b8;
extern void* DAT_142c173e0;
extern void* DAT_142c172a8;
extern int DAT_1438a30a8;
extern char DAT_14302dc60;

void FUN_141b15970(unsigned long, char const*);
void FUN_1424856b0(void*, int);
unsigned long FUN_1424855b0(void*);

class MoviePlayer
{
public:
    uint8_t pad0[0x10];
    void* hSequenceThreadHandle;
    uint8_t pad18[0x2a];
    bool bLetterBoxedSequence;
    uint8_t pad43[5];
    void* OpenBinkSema;

    void StartSequence(char const* apString, bool abLetterBoxed, int aiSequencePriority);
};

// src: PC_PDB_2019 0x1424855d0
void MoviePlayer::StartSequence(char const* apString, bool abLetterBoxed, int aiSequencePriority)
{
    unsigned long isequenceThreadID;
    bool letterBoxed = abLetterBoxed;
    int priority = aiSequencePriority;
    MoviePlayer* player = this;
    char const* sequenceName = apString;

    player->hSequenceThreadHandle = ((void* (__stdcall*)(void*, void*, unsigned long (*)(void*), void*, unsigned long, unsigned long*))DAT_142c174b8)(nullptr, nullptr, FUN_1424855b0, (void*)sequenceName, 4, &isequenceThreadID);
    FUN_141b15970(isequenceThreadID, &DAT_14302dc60);
    player->bLetterBoxedSequence = letterBoxed;

    int threadPriority = DAT_1438a30a8;
    if (priority == -1)
    {
        FUN_1424856b0(player, threadPriority);
    }
    else
    {
        FUN_1424856b0(player, priority);
    }

    ((unsigned long (__stdcall*)(void*))DAT_142c173e0)(player->hSequenceThreadHandle);
    isequenceThreadID = 0;
    ((unsigned long (__stdcall*)(void*, unsigned long))DAT_142c172a8)(player->OpenBinkSema, 0xFFFFFFFF);
}
}   // namespace f4m_1424855d0

// @f4 0x142485670
namespace f4m_142485670 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);

struct FUN_142485670_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

extern "C" void FUN_142485670(FUN_142485670_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        self->unk40 = 1;
        WaitForSingleObject(handle, 0xFFFFFFFF);
        self->handle = nullptr;
        self->unk40 = 0;
    }
}
}   // namespace f4m_142485670

// @f4 0x1424856b0
namespace f4m_1424856b0 {
class Movie;
class BSSemaphore {
public:
    void* hSemaphore;
};

class MoviePlayer {
public:
    virtual ~MoviePlayer();

    void SetSequenceThreadPriority(int aiPriority);

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void* fpThreadLoadCallback;
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;
};

// src: PC_PDB_2019 0x1424856b0
void MoviePlayer::SetSequenceThreadPriority(int aiPriority) {
    int iThreadPriority;
    switch (aiPriority) {
    case 0:
        iThreadPriority = THREAD_PRIORITY_LOWEST;
        break;
    case 1:
        iThreadPriority = THREAD_PRIORITY_BELOW_NORMAL;
        break;
    case 2:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    case 3:
        iThreadPriority = THREAD_PRIORITY_ABOVE_NORMAL;
        break;
    case 4:
        iThreadPriority = THREAD_PRIORITY_HIGHEST;
        break;
    case 5:
        iThreadPriority = THREAD_PRIORITY_TIME_CRITICAL;
        break;
    default:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    }
    iCurrentSequenceThreadPriority = aiPriority;
    SetThreadPriority(hSequenceThreadHandle, iThreadPriority);
}
}   // namespace f4m_1424856b0

// @f4 0x142485770
namespace f4m_142485770 {
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void*, size_t, unsigned long (__stdcall *)(void*), void*, unsigned long, unsigned long*);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);

void SetThreadName(unsigned long threadId, const char* const name);

class MoviePlayer
{
public:
    virtual void Slot0();
    void ThreadLoadMovie(const char* apFileName, void (*afpCallback)());
    static unsigned long __stdcall MovieLoadingThread(void* apParam);

    void* hMovieLoadingThreadHandle;    // 0x08
    char pad10[0x38 - 0x10];
    void (*fpThreadLoadCallback)();     // 0x38
};

// src: PC_PDB_2019 0x142485770
void MoviePlayer::ThreadLoadMovie(const char* apFileName, void (*afpCallback)())
{
    unsigned long imovieLoadingThreadID;
    fpThreadLoadCallback = afpCallback;
    hMovieLoadingThreadHandle = CreateThread(0, 0, MovieLoadingThread, (void*)apFileName, 4, &imovieLoadingThreadID);
    SetThreadName(imovieLoadingThreadID, "MovieLoader");
    ResumeThread(hMovieLoadingThreadHandle);
}
}   // namespace f4m_142485770

// @f4 0x1424857d0
namespace f4m_1424857d0 {
extern "C" void* __imp_CreateThread;
extern "C" void* __imp_ResumeThread;
extern "C" const char DAT_14302dc70[];
extern "C" void FUN_141b15970(uint32_t id, const char* name);
extern "C" uint32_t FUN_1424847c0(void* param);

struct Cls_1424857d0 {
    uint8_t unk00[8];
    void* thread;
    uint8_t unk10[0x28];
    void* unk38;
};

extern "C" void FUN_1424857d0(Cls_1424857d0* self, void* param, void* arg)
{
    self->unk38 = arg;
    uint32_t threadId;
    void* h = reinterpret_cast<void*(*)(void*, size_t, void*, void*, uint32_t, uint32_t*)>(__imp_CreateThread)(nullptr, 0, reinterpret_cast<void*>(&FUN_1424847c0), param, 4, &threadId);
    self->thread = h;
    FUN_141b15970(threadId, DAT_14302dc70);
    reinterpret_cast<uint32_t(*)(void*)>(__imp_ResumeThread)(self->thread);
}
}   // namespace f4m_1424857d0

// @f4 0x142485990
namespace f4m_142485990 {
extern unsigned char DAT_14302d710[];
extern unsigned char DAT_14302d990[];
extern unsigned char DAT_1461e0900[];
extern void* DAT_146593bf0;
extern void* DAT_146593bf8;

void* FUN_141d10700(void*, void*, uint32_t, int, uint64_t, int64_t, int64_t);
void* FUN_141d10be0(void*, void*, uint32_t, int, int64_t, int64_t);

void FUN_142485990()
{
    DAT_146593bf0 = FUN_141d10700(DAT_1461e0900, DAT_14302d710, 636, 0, 0xc0300000000fffull, 0, 0);
    DAT_146593bf8 = FUN_141d10be0(DAT_1461e0900, DAT_14302d990, 696, 0, 0, 0);
}
}   // namespace f4m_142485990

// @f4 0x142485a10
namespace f4m_142485a10 {
// Rounds a size up to the next bucket: values up to 2 are kept, then 4, 8, 16, 32, 64, 128, 256, 512, and 1024
// for anything larger.  src: reasoned name
unsigned int RoundUpToBucketSize(unsigned int size)
{
    if (size > 16) {
        if (size > 64) {
            if (size > 128) {
                if (size > 256) {
                    return size > 512 ? 1024 : 512;
                }
                return 256;
            }
            return 128;
        }
        return size > 32 ? 64 : 32;
    }
    if (size > 4) {
        return size > 8 ? 16 : 8;
    }
    return size > 2 ? 4 : size;
}
}   // namespace f4m_142485a10
