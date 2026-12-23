// src/f4staging/f4blk_142480000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x1424835a0
namespace f4m_1424835a0 {
// Forward declarations of callees
void __fastcall FUN_14245f8e0(void* png_ptr, const char* message);
void __fastcall FUN_14247e5d0(void* row_info, char* row_buf);
void __fastcall FUN_14247e680(void* row_info, char* row_buf);
void __fastcall FUN_14247e6c0(void* row_info, unsigned char* row_buf);
void __fastcall FUN_14247e730(void* row_info, unsigned char* row_buf, unsigned int swap);
void __fastcall FUN_14247e8e0(void* row_info, char* row_buf);
void __fastcall FUN_142482e40(void* row_info, unsigned char* row_buf, unsigned char sig_bits);
void __fastcall FUN_142482fc0(void* row_info, unsigned char* row_buf, void* shift_ptr);
void __fastcall FUN_142483280(void* row_info, unsigned char* row_buf);
void __fastcall FUN_1424833d0(void* row_info, char* row_buf);

extern const char DAT_14302d580[];

// libpng png_struct (minimal fields we access)
struct png_struct_def {
    char pad_0[0x140];           // 0x000 - 0x13F
    void* vtable_fn;             // offset 0x140 (320) - function pointer
    char pad_148[0x10];          // 0x148 - 0x157
    unsigned int flags;          // offset 0x158 (344)
    unsigned int flags_0x15c;    // offset 0x15c (348)
    char pad_160[0xC0];          // 0x160 - 0x21F
    __int64 row_number;          // offset 0x220 (544)
    char pad_228[0x47];          // 0x228 - 0x26E
    unsigned char filler_value;  // offset 0x26f (623)
    unsigned char sig_bits;      // offset 0x270 (624)
    char pad_271[0x84];          // 0x271 - 0x2F4
    char shift_data[1];          // offset 0x2f5 (757)
};

// libpng png_row_info (minimal - we only pass it by pointer)
struct png_row_info_def {
    // fields not accessed directly here
};

void __fastcall FUN_1424835a0(png_struct_def* png_ptr, png_row_info_def* row_info)
{
    if (png_ptr != nullptr) {
        if ((png_ptr->flags_0x15c & 0x100000) != 0) {
            __int64 v4 = (__int64)png_ptr->vtable_fn;
            if (v4 != 0) {
                ((void(__fastcall*)(__int64, png_row_info_def*, __int64))v4)(
                    (__int64)png_ptr, row_info, png_ptr->row_number + 1LL);
            }
        }
        if ((png_ptr->flags_0x15c & 0x8000) != 0) {
            if ((png_ptr->filler_value & 5) != 0) {
                FUN_14245f8e0(png_ptr, DAT_14302d580);
                png_ptr->flags_0x15c &= ~0x8000u;
            }
            else {
                unsigned int v8 = png_ptr->flags >> 7;
                v8 = ~v8;
                v8 &= 1;
                FUN_14247e730(row_info, (unsigned char*)(png_ptr->row_number + 1LL), v8);
            }
        }
        if ((png_ptr->flags_0x15c & 0x10000) != 0) {
            FUN_14247e6c0(row_info, (unsigned char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 4) != 0) {
            FUN_142482e40(row_info, (unsigned char*)(png_ptr->row_number + 1LL), png_ptr->sig_bits);
        }
        if ((png_ptr->flags_0x15c & 0x10) != 0) {
            FUN_14247e680(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 8) != 0) {
            FUN_142482fc0(row_info, (unsigned char*)(png_ptr->row_number + 1LL), &png_ptr->shift_data);
        }
        if ((png_ptr->flags_0x15c & 0x20000) != 0) {
            FUN_142483280(row_info, (unsigned char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 0x80000) != 0) {
            FUN_1424833d0(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 1) != 0) {
            FUN_14247e8e0(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 0x20) != 0) {
            FUN_14247e5d0(row_info, (char*)(png_ptr->row_number + 1LL));
        }
    }
}
}   // namespace f4m_1424835a0

// @f4 0x142483730
namespace f4m_142483730 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned char u18;
};



Object* FUN_142483730(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->u8 = auiArg1;
	apThis->u10 = auiArg3;
	apThis->u0 = (unsigned int)auiArg4;
	apThis->u18 = (unsigned char)auiArg2;
	return apThis;
}
}   // namespace f4m_142483730

// @f4 0x142483750
namespace f4m_142483750 {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned __int64 u24;
	unsigned __int64 u2c;
	unsigned short u34;
};
#pragma pack(pop)
extern void* DAT_14302d5d8[];

Object* FUN_142483750(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u24 = 0x3f800000;
	apThis->pVtable = DAT_14302d5d8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u2c = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_142483750

// @f4 0x142483790
namespace f4m_142483790 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_14302d5d8[];
extern void* DAT_14302d5c0[];
unsigned __int64 FUN_142483910();
unsigned __int64 FUN_141ac9a70();
void FUN_141acd050(unsigned __int64, unsigned int, Object*);

void FUN_142483790(Object* apThis)
{
	apThis->pVtable = DAT_14302d5d8;
	unsigned __int64 r0 = FUN_142483910();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141ac9a70();
	FUN_141acd050(r1, 0, apThis);
	apThis->pVtable = DAT_14302d5c0;
}
}   // namespace f4m_142483790

// @f4 0x1424837d0
namespace f4m_1424837d0 {
struct ProcessingSessionService
{
    virtual void Slot0();
    virtual void BeginFirst();
    virtual void EndFirst();
    virtual void BeginSecond();
    virtual void EndSecond();
};

extern ProcessingSessionService* DAT_146593be8;
extern bool FUN_142485200(void* processor, void* options);
extern bool FUN_142485310(void* processor, bool first, bool second);
extern void FUN_142483910(void* processor);

struct SessionProcessor
{
    bool RunWithSessions(void* options);
};

// src: reasoned name; runs a processor with optional paired sessions and reports input completion.
bool SessionProcessor::RunWithSessions(void* options)
{
    void* processor = this;
    char* state = static_cast<char*>(processor);

    *reinterpret_cast<unsigned int*>(state + 0x30) = 1;
    *reinterpret_cast<bool*>(state + 0x34) = true;
    bool initialized = FUN_142485200(processor, options);
    *reinterpret_cast<bool*>(state + 0x34) = false;
    if (initialized) {

    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x10)
        DAT_146593be8->BeginFirst();
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x20)
        DAT_146593be8->BeginSecond();
    while (FUN_142485310(processor, (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 2) != 0, (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 8) != 0)) {
    }

    void* input = *reinterpret_cast<void**>(state + 8);
    unsigned int size = *reinterpret_cast<unsigned int*>(
        static_cast<char*>(input) + 8);
    bool complete = *reinterpret_cast<unsigned int*>(state + 0x18) >= size;
    FUN_142483910(processor);
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x10)
        DAT_146593be8->EndFirst();
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x20)
        DAT_146593be8->EndSecond();
    initialized = complete;
    }
    return initialized;
}
}   // namespace f4m_1424837d0

// @f4 0x1424838b0
namespace f4m_1424838b0 {
extern "C" bool FUN_142485200(void* self);

struct Cls_1424838b0 {
    uint8_t unk00[0x30];
    uint32_t field30;
    uint8_t field34;
    uint8_t field35;
};

struct Cls_1424838b0_arg {
    uint8_t unk00[0x18];
    uint8_t field18;
};

extern "C" bool FUN_1424838b0(Cls_1424838b0* self, Cls_1424838b0_arg* arg)
{
    self->field34 = 1;
    bool result = FUN_142485200(self);
    self->field34 = 0;
    if (!result) {
        return false;
    }
    uint8_t v = arg->field18;
    self->field30 = 2;
    self->field35 = (v >> 1) & 1;
    return true;
}
}   // namespace f4m_1424838b0

// @f4 0x142483910
namespace f4m_142483910 {
extern "C" __declspec(dllimport) int __stdcall BinkClose(void* bink);
extern "C" void* DAT_146593be8;

struct Cls_142483910 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint16_t unk34;
};

extern "C" void FUN_142483910(Cls_142483910* self)
{
    if (self->unk08 != nullptr) {
        BinkClose(self->unk08);
        self->unk08 = nullptr;
    }
    if (self->unk10 != nullptr) {
        void* mgr = DAT_146593be8;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, self->unk10);
        self->unk10 = nullptr;
    }
    self->unk08 = nullptr;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    self->unk20 = 1;
    self->unk24 = 0x3f800000U;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk30 = 0;
    self->unk34 = 0;
}
}   // namespace f4m_142483910

// @f4 0x1424839f0
namespace f4m_1424839f0 {
class Movie // src: PC_PDB_2019
{
    static void AppendSuffixToFilename(char* const apPath, size_t aPathSize, const char* const apSuffix);
};

// src: PC_PDB_2019 0x1424839f0
// Inserts the suffix in front of the extension; a path without an extension gets it at its end.
void Movie::AppendSuffixToFilename(char* const apPath, size_t aPathSize, const char* const apSuffix)
{
    const size_t pathLength = strlen(apPath);
    const size_t suffixLength = strlen(apSuffix);

    char* pExtension = apPath + pathLength;
    while (*pExtension != '.' && pExtension != apPath)
        --pExtension;
    if (pExtension == apPath)
        pExtension = apPath + pathLength;

    // Q14: the lambda is chosen for the bytes. With the two calls written directly in the
    // function, the offset of the position in the buffer is computed once and kept across
    // the first call; the game computes it again for the second call.
    auto insertSuffix = [&](char* apWhere)
    {
        memmove_s(apWhere + suffixLength, aPathSize - (apWhere - apPath) - suffixLength, apWhere, strlen(apWhere) + 1);
        memcpy_s(apWhere, aPathSize - (apWhere - apPath), apSuffix, suffixLength);
    };
    insertSuffix(pExtension);
}
}   // namespace f4m_1424839f0

// @f4 0x142483ac0
namespace f4m_142483ac0 {
// Sets the Bink sound track list.  src: symbol (__imp_BinkSetSoundTrack)
extern "C" __declspec(dllimport) void BinkSetSoundTrack(unsigned int aCount, unsigned int* aTracks);

// Marks the audio state and installs the single track.
// src: reasoned name
void FUN_142483ac0(unsigned int aTrack, unsigned int* aFlags)
{
    *aFlags |= 0x4000;
    unsigned int track = aTrack;
    BinkSetSoundTrack(1, &track);
}
}   // namespace f4m_142483ac0

// @f4 0x142483af0
namespace f4m_142483af0 {
struct FUN_142483af0_Settings
{
    uint8_t unk00[0x51];
    bool    alternate; // 0x51
};

struct FUN_142483af0_Info
{
    uint64_t unk00;
    uint32_t value; // 0x08
};

extern FUN_142483af0_Settings* DAT_146593be8;
extern FUN_142483af0_Info DAT_1438a30d0;
extern FUN_142483af0_Info DAT_1438a3088;

// Reasoned: the value of the alternate or the normal info.
uint32_t FUN_142483af0()
{
    const FUN_142483af0_Info& info = DAT_146593be8->alternate ? DAT_1438a30d0 : DAT_1438a3088;
    return info.value;
}
}   // namespace f4m_142483af0

// @f4 0x142483b20
namespace f4m_142483b20 {
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, uint32_t track, int32_t volume);

extern const float DAT_142c5bf7c; // volume scale

float FUN_141aee060(float volume);

// A playing Bink movie.
struct Movie_142483b20
{
    int FUN_142483b20(const float* volume);

    void*    unk00;
    void*    bink;  // 0x08
    uint8_t  unk10[0x10];
    uint32_t track; // 0x20
};

// Sets the movie's track volume from a 0..1 value.
int Movie_142483b20::FUN_142483b20(const float* volume)
{
    BinkSetVolume(bink, track, (int32_t)(FUN_141aee060(*volume) * DAT_142c5bf7c));
    return 0;
}
}   // namespace f4m_142483b20

// @f4 0x142483b60
namespace f4m_142483b60 {
struct BinkMovie;
struct MovieAudio;

extern "C" __declspec(dllimport) void BinkSetVolume(BinkMovie*, uint32_t track, int32_t volume);

struct AudioSettings {
    uint8_t otherSettings[0x210];
    float movieVolume;
};

AudioSettings* FUN_141ac9a70();
void FUN_141acd050(AudioSettings*, bool, MovieAudio*);
float FUN_141aee060(float);

struct MovieAudio {
    const void* dispatch;
    BinkMovie* movie;
    uint64_t playbackState[2];
    uint32_t track;

    void FUN_142483b60(uint32_t trackIndex);
};

void MovieAudio::FUN_142483b60(uint32_t trackIndex)
{
    track = trackIndex;
    FUN_141acd050(FUN_141ac9a70(), true, this);
    const float volume = FUN_141aee060(FUN_141ac9a70()->movieVolume);
    return BinkSetVolume(movie, track, static_cast<int32_t>(volume * 32768.0f));
}
}   // namespace f4m_142483b60

// @f4 0x142483bc0
namespace f4m_142483bc0 {
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, unsigned long trackID, long volume);

extern float DAT_142c5bf7c; // the Bink volume scale (32768)

float FUN_141aee060(float volume); // the curved volume

// src: reasoned (a Bink movie player)
struct BinkPlayer_142483bc0
{
    void FUN_142483bc0(float volume);

    uint64_t unk00;
    void*    bink;    // 0x08
    uint8_t  unk10[0x10];
    uint32_t trackID; // 0x20
};

// Sets the movie's sound track volume.
void BinkPlayer_142483bc0::FUN_142483bc0(float volume)
{
    BinkSetVolume(bink, trackID, (long)(FUN_141aee060(volume) * DAT_142c5bf7c));
}
}   // namespace f4m_142483bc0

// @f4 0x142483c00
namespace f4m_142483c00 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
    const char* name);

// Two flags that start cleared.  src: reasoned
struct PlayFlags {
    PlayFlags() : skippable(false), done(false) {}

    bool skippable;
    bool done;
};

// Plays the full-screen videos.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MoviePlayer {
public:
    MoviePlayer();

    virtual ~MoviePlayer();
    void* movie;
    void* texture;
    void* sound;
    void* file;
    void* callback;
    bool playing;
    void* name;
    void* thread;
    void* semaphore;
    PlayFlags flags;
};

// src: modding community (Buffout 4 PDB)
MoviePlayer::MoviePlayer() : movie(0), texture(0), sound(0), file(0), callback(0), playing(false), name(0), thread(0), semaphore(CreateSemaphoreA(0, 0, 1, 0))
{
}
}   // namespace f4m_142483c00

// @f4 0x142483c60
namespace f4m_142483c60 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle); // src: kernel32 import

extern void* DAT_14302d5f8[]; // ??_7MoviePlayer@@6B@

// src: RTTI
class MoviePlayer
{
public:
    void FUN_142483c60(); // destructor

    void**  vtable; // 0x00
    uint8_t unk08[0x40];
    void*   handle; // 0x48
};

void MoviePlayer::FUN_142483c60()
{
    vtable = DAT_14302d5f8;
    CloseHandle(handle);
}
}   // namespace f4m_142483c60
