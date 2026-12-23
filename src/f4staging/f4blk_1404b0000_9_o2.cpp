// src/f4staging/f4blk_1404b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x1404b9350
namespace f4m_1404b9350 {
namespace BSResource {
    struct FileID {
        uint32_t uiFile;
        uint32_t uiExt;
    };
    struct ID : FileID {
        uint32_t uiDir;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    // The game keeps QBuffer on BSTArrayHeapAllocator (out-of-line copy 0x140011fe0); the shared header lacks it.
    void* QBuffer() { return data; }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
};

class BSSoundHandle {
public:
    uint32_t GetPlaybackPosition() const;
    void Seek(uint64_t position);
    uint32_t iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

bool FUN_141ac81f0(const BSSoundHandle* handle); // BSSoundHandle::GetSoundType
void FUN_1404b98a0(BSSoundHandle* track, BSSoundHandle* finale); // DoCrossFade
namespace BSAudioUtil { uint32_t SecondsToMilliseconds(float seconds); }

class BSIMusicTrack {
protected:
    enum Status { Playing = 1, Finishing = 3, Finished = 4 }; // inferred labels
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void DoFinish(bool immediate, float fade);
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual Status GetStatus() const; // inferred name
    Status eStatus;
};

class TESCondition;
class BGSMusicTrack : public BSIMusicTrack {
    TESCondition* pConditions; // inferred from InitItem and LoadConditions
};

class BGSMusicSingleTrack : public BGSMusicTrack {
    virtual void DoUpdate();
    struct LoopData {
        float fStart; // inferred names
        float fEnd;
    };
    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    BSTArray<float> CuePointsA;
    uint32_t uiNextCuePoint;
    uint32_t uiLoopsRemaining;
    uint32_t uiLastKnownPlaybackPosition;
    LoopData* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

// src: PC_PDB_2019 0x1404b9350
void BGSMusicSingleTrack::DoUpdate()
{
    uint32_t position = hTrackHandle.GetPlaybackPosition();
    if ((GetStatus() == Playing || GetStatus() == Finishing) &&
        !FUN_141ac81f0(&hTrackHandle) && !FUN_141ac81f0(&hFinaleHandle)) {
        eStatus = Finished;
        uiNextCuePoint = 0;
        uiLastKnownPlaybackPosition = 0;
        return;
    }

    if (GetStatus() == Finishing) {
        uint32_t lastCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[CuePointsA.QSize() - 1]);
        if (lastCue > uiLastKnownPlaybackPosition) {
            uint32_t nextCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[uiNextCuePoint]);
            if (position >= nextCue || nextCue - position < 50) {
                if (CuePointsA.QSize() && FinaleID.uiFile)
                    FUN_1404b98a0(&hTrackHandle, &hFinaleHandle);
                else
                    hTrackHandle.Seek(lastCue);
                uiLastKnownPlaybackPosition = lastCue;
            } else {
                uiLastKnownPlaybackPosition = position;
            }
        }
    } else if (GetStatus() == Playing && uiLoopsRemaining && pLoopData &&
               uiLastKnownPlaybackPosition != hTrackHandle.GetPlaybackPosition()) {
        uint32_t end = BSAudioUtil::SecondsToMilliseconds(pLoopData->fEnd);
        if (position >= end || end - position < 50) {
            hTrackHandle.Seek(BSAudioUtil::SecondsToMilliseconds(pLoopData->fStart));
            --uiLoopsRemaining;
            uiLastKnownPlaybackPosition = position;
        }
    }
}
}   // namespace f4m_1404b9350

// @f4 0x1404b94d0
namespace f4m_1404b94d0 {
struct AudioManager;
struct MusicRoute { void* dispatch; };

struct SoundHandle
{
    uint32_t id;
    uint16_t flags;
};

struct MusicFade
{
    float start;
    float end;
    uint32_t duration;
};

struct AudioOutput
{
    uint8_t routingState[0x30];
    MusicRoute musicRoute;
};

struct GameAudio
{
    uint8_t playbackState[0x600];
    AudioOutput* output;
};

struct MusicTrack
{
    void* dispatch;
    uint32_t state;
    uint8_t baseTrackState[0xc];
    const char* soundPath;
    const char* alternatePath;
    const char* outroPath;
    void* cueTimes;
    uint32_t cueCapacity;
    uint32_t cueCount;
    uint32_t cueIndex;
    uint32_t cueFlags;
    uint32_t fadeFlags;
    uint32_t fadeDuration;
    uint32_t lastUpdate;
    MusicFade* fade;
    SoundHandle sound;
    SoundHandle alternateSound;
};

bool FUN_141ac81f0(SoundHandle*);
AudioManager* FUN_141ac9a70();
void FUN_141aca3d0(AudioManager*, SoundHandle*, const char* const*, uint32_t, uint8_t, void*);
GameAudio* FUN_14006b2a0();
void FUN_141ac8310(SoundHandle*, MusicRoute*, uint16_t);
void FUN_141ac8040(SoundHandle*);

void FUN_1404b94d0(MusicTrack* track)
{
    if (!FUN_141ac81f0(&track->sound))
    {
        FUN_141aca3d0(FUN_141ac9a70(), &track->sound, &track->soundPath, 0xb2, 0x40, 0);
        AudioOutput* output = FUN_14006b2a0()->output;
        FUN_141ac8310(&track->sound, output ? &output->musicRoute : 0, 1000);
    }

    const MusicFade* fade = track->fade;
    if (fade && fade->end > fade->start && fade->end > 0.0f)
        track->fadeDuration = fade->duration;

    FUN_141ac8040(&track->sound);
    track->state = 1;
}
}   // namespace f4m_1404b94d0

// @f4 0x1404b9590
namespace f4m_1404b9590 {
// Sets a track value's setting.
// src: reasoned name
extern "C" void FUN_141ac8a60(void* value, uint16_t setting);

// Resets a track value.
// src: reasoned name
extern "C" void FUN_141ac80d0(void* value);

// A music track: vtable, a state word and two values at 0x60 and 0x68.
// src: RTTI (BGSMusicSingleTrack)
class Track {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual int32_t GetKind(int32_t argument);  // 0x40

    int32_t state;        // 0x08
    uint8_t pad0c[0x54];  // 0x0c
    uint8_t value60[8];   // 0x60
    uint8_t value68[8];   // 0x68
};

// Applies the track's playback settings according to its kind.
// src: RTTI (BGSMusicSingleTrack, virtual function slot 3)
void BGSMusicSingleTrack_ApplySettings(Track* self, int32_t argument)
{
    if (self->GetKind(argument) == 3) {
        self->state = 4;
        FUN_141ac8a60(self->value60, 0x1f4);
        FUN_141ac8a60(self->value68, 0x1f4);
    } else {
        self->state = 2;
        FUN_141ac80d0(self->value60);
    }
}
}   // namespace f4m_1404b9590

// @f4 0x1404b95f0
namespace f4m_1404b95f0 {
namespace BSResource {
struct ID {
    unsigned int file;
    unsigned int ext;
    unsigned int dir;
};
}

class BSISoundCategory {
public:
    unsigned int categoryID;
};

class BSSoundHandle {
public:
    unsigned int soundID;
    unsigned int soundState;
    unsigned int GetPlaybackPosition() const;
    bool FadeOutAndRelease(unsigned short fadeMs);
    void SetSoundCategory(const BSISoundCategory* category, unsigned short fadeMs);
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& handle, const BSResource::ID& id, unsigned int flags, unsigned char type, const char* name);
};

class BGSDefaultObjectManager {
public:
    char pad[0x600];
    struct Entry {
        char pad[0x30];
        BSISoundCategory category;
    }* musicCategory;
};

namespace BSAudioUtil {
unsigned int SecondsToMilliseconds(float seconds);
unsigned short ClampFadeTimeSeconds(float seconds);
}

BSAudioManager* FUN_141ac9a70();
BGSDefaultObjectManager* FUN_14006b2a0();
struct FloatArray;
unsigned int FUN_1404b9800(FloatArray* cuePoints, float position);
extern const float DAT_1436ef9ac;

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    float& operator[](unsigned int index) { return static_cast<float*>(data)[index]; }
};

struct BGSMusicTrack {
    virtual ~BGSMusicTrack();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int GetStatus();
    unsigned int state;
    unsigned int reserved;
    unsigned int priority;
    unsigned int flags;
};

struct BGSMusicSingleTrack : BGSMusicTrack {
    void DoFinish(bool abImmediate, float afFadeTime);

    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    FloatArray CuePointsA;
    unsigned int uiNextCuePoint;
    unsigned int uiLoopsRemaining;
    unsigned int uiLastKnownPlaybackPosition;
    void* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

// src: PC_PDB_2019 0x1404b95f0
void BGSMusicSingleTrack::DoFinish(bool abImmediate, float afFadeTime)
{
    if (!abImmediate && GetStatus() != 2 && CuePointsA.size != 0) {
        state = 3;
        uiLastKnownPlaybackPosition = hTrackHandle.GetPlaybackPosition();
        unsigned int count = CuePointsA.size;
        float* items = static_cast<float*>(CuePointsA.data);
        unsigned int endMs = BSAudioUtil::SecondsToMilliseconds(items[count - 1]);
        unsigned int position = uiLastKnownPlaybackPosition;
        uiNextCuePoint = FUN_1404b9800(&CuePointsA, position * DAT_1436ef9ac);
        if (CuePointsA.size != 0 && FinaleID.file != 0 && endMs > position) {
            BSAudioManager* audio = FUN_141ac9a70();
            audio->GetSoundHandleByFile(hFinaleHandle, FinaleID, 0xb2, 0x40, 0);
            BGSDefaultObjectManager* mgr = FUN_14006b2a0();
            BGSDefaultObjectManager::Entry* entry = mgr->musicCategory;
            hFinaleHandle.SetSoundCategory(entry ? &entry->category : 0, 1000);
        }
        return;
    }
    state = 4;
    unsigned int fadeMs = 500;
    hTrackHandle.FadeOutAndRelease(abImmediate ? fadeMs : BSAudioUtil::ClampFadeTimeSeconds(afFadeTime));
    if (!abImmediate)
        fadeMs = BSAudioUtil::ClampFadeTimeSeconds(afFadeTime);
    hFinaleHandle.FadeOutAndRelease(fadeMs);
}
}   // namespace f4m_1404b95f0

// @f4 0x1404b9750
namespace f4m_1404b9750 {
// Sets the track's ducking: its sound fades to the ducking level over the ducking time setting, clamped to milliseconds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_1436ef9c0;   // the ducking time setting, in seconds

uint16_t FUN_141aedee0(float seconds);   // a fade time in milliseconds, clamped

// src: CommonLibF4 BSSoundHandle.h
class BSSoundHandle
{
public:
    bool FUN_141ac8980(uint16_t volume, uint16_t milliseconds);   // fades the sound

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSingleTrack); the sound handle field is named in our own words
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void FUN_1404b9750(uint16_t ducking);   // DoSetDuckingAttenuation (src: CommonLibF4 FormComponents.h, BSIMusicTrack slot 09)

    unsigned char unknown010[0x50];
    BSSoundHandle soundHandle;   // 060
};

void BGSMusicSingleTrack::FUN_1404b9750(uint16_t ducking)
{
    soundHandle.FUN_141ac8980(ducking, FUN_141aedee0(DAT_1436ef9c0));
}
}   // namespace f4m_1404b9750

// @f4 0x1404b9790
namespace f4m_1404b9790 {
extern float DAT_1436ef9d8;
uint16_t FUN_141aedee0(float v);
void FUN_141ac8980(void* self, uint32_t a, uint32_t b);

struct BGSMusicSingleTrack
{
    char pad[0x60];
    char member[8];

    void FUN_1404b9790();
};

void BGSMusicSingleTrack::FUN_1404b9790()
{
    uint16_t v = FUN_141aedee0(DAT_1436ef9d8);
    FUN_141ac8980(member, 0, v);
}
}   // namespace f4m_1404b9790

// @f4 0x1404b97c0
namespace f4m_1404b97c0 {
// The track's duration in seconds: its sound's duration (in milliseconds) scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_1436ef9ac;   // milliseconds to seconds

// src: CommonLibF4 BSSoundHandle.h
class BSSoundHandle
{
public:
    uint64_t FUN_141ac8600() const;   // the sound's duration in milliseconds

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSingleTrack); the sound handle field is named in our own words
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    float FUN_1404b97c0() const;   // GetDurationImpl (src: CommonLibF4 FormComponents.h, BSIMusicTrack slot 05)

    unsigned char unknown010[0x50];
    BSSoundHandle soundHandle;   // 060
};

float BGSMusicSingleTrack::FUN_1404b97c0() const
{
    return static_cast<float>(soundHandle.FUN_141ac8600()) * DAT_1436ef9ac;
}
}   // namespace f4m_1404b97c0

// @f4 0x1404b9800
namespace f4m_1404b9800 {
struct FloatSamples
{
    float* values;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

uint32_t FUN_1404b9800(const FloatSamples* samples, float threshold)
{
    uint32_t result = 0;
    bool found = false;
    uint32_t index = 0;
    for (; index < samples->count; ++index)
    {
        if (found)
        {
            break;
        }
        if (!(threshold >= samples->values[index]))
        {
            result = index;
            found = true;
        }
    }
    return result;
}
}   // namespace f4m_1404b9800

// @f4 0x1404b98a0
namespace f4m_1404b98a0 {
extern float DAT_1436ef9f0;
extern float DAT_1436efa08;

void FUN_141ac89f0(void*, uint32_t);
void FUN_141ac8a60(void*, uint32_t);
uint16_t FUN_141aedee0(float);

void FUN_1404b98a0(void* object, void* object2)
{
    FUN_141ac8a60(object, FUN_141aedee0(DAT_1436efa08));
    FUN_141ac89f0(object2, FUN_141aedee0(DAT_1436ef9f0));
}
}   // namespace f4m_1404b98a0

// @f4 0x1404b9a00
namespace f4m_1404b9a00 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1404b98f0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1404b9a00(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1404b98f0(range, items, low, high);
        if (split != 0) {
            FUN_1404b9a00(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1404b9a00

// @f4 0x1404b9aa0
namespace f4m_1404b9aa0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1404b98f0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1404b9a00(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1404b9aa0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1404b98f0(list, key, 0, last);
            if (found != 0) {
                FUN_1404b9a00(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1404b9a00(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1404b9aa0

// @f4 0x1404b9b20
namespace f4m_1404b9b20 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void FUN_1404b9b20();
};

uint32_t FUN_1404b98f0(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_1404b9a00(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_1404b98f0(array, compare, 0, high);
            if (0 < pivot)
                FUN_1404b9a00(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_1404b9a00(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_1404b9b20()
{
    SortAll(this, &Less());
}
}   // namespace f4m_1404b9b20

// @f4 0x1404b9ba0
namespace f4m_1404b9ba0 {
extern const void* DAT_142c90ef0[]; // base music track factory vtable
extern const void* DAT_142c90f10[]; // single-track creator vtable

struct MusicTrackFactory
{
    const void** vtable;
};

struct MusicFactoryTable {};

struct MusicFactoryRegistry
{
    uint64_t lock;
    MusicFactoryTable table;
};

MusicFactoryRegistry* FUN_1404b8250();
void FUN_1404b87a0(MusicFactoryTable* table, const uint32_t* type, MusicTrackFactory* const* factory);

MusicTrackFactory* FUN_1404b9ba0(MusicTrackFactory* factory, const uint32_t* type)
{
    factory->vtable = DAT_142c90ef0;
    MusicTrackFactory* registration = factory;
    FUN_1404b87a0(&FUN_1404b8250()->table, type, &registration);
    factory->vtable = DAT_142c90f10;
    return factory;
}
}   // namespace f4m_1404b9ba0

// @f4 0x1404b9bf0
namespace f4m_1404b9bf0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90ef0;

void* FUN_1404b8250();
void FUN_1404b87a0(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): registers the creator under its key with the BSIMusicTrack factory manager.
const void** AutoRegisterFactory_BGSMusicSingleTrack(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c90ef0;
    const void* self = creator;
    FUN_1404b87a0(static_cast<char*>(FUN_1404b8250()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1404b9bf0

// @f4 0x1404b9c40
namespace f4m_1404b9c40 {
struct UInt32HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* elements);
bool FUN_141b10d50(BSTArrayBase* elements, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t elementSize);

// src: reasoned name from initializing, reserving, and setting the size of a four-byte array.
UInt32HeapArray* InitializeUInt32HeapArray(UInt32HeapArray* array, uint32_t reserve, uint32_t size)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->elements);

    array->elements.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t capacity = reserve > size ? reserve : size;
    if (FUN_141b10d50(&array->elements, allocator, capacity, sizeof(uint32_t)) && size) {
        array->elements.size = size;
    }
    return array;
}
}   // namespace f4m_1404b9c40

// @f4 0x1404b9cf0
namespace f4m_1404b9cf0 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_1404b9cf0(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "music\\");
	return apThis;
}
}   // namespace f4m_1404b9cf0

// @f4 0x1404b9d80
namespace f4m_1404b9d80 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSMusicSingleTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicSingleTrack_BSTCreateFactoryManager_unsignedint_BSIMusicTrack_8_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b9d80

// @f4 0x1404b9dd0
namespace f4m_1404b9dd0 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterFactory_BSTDerivedCreator_BGSMusicSingleTrack_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b9dd0

// @f4 0x1404b9e20
namespace f4m_1404b9e20 {
struct MemoryManager;
struct MusicTrackCreator
{
    const void* vtable;
};

extern const void* DAT_142c90cc8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

MusicTrackCreator* FUN_1404b9e20(MusicTrackCreator* creator, unsigned int deleteFlags)
{
    creator->vtable = DAT_142c90cc8;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1404b9e20

// @f4 0x1404b9e70
namespace f4m_1404b9e70 {
// FUN_1404b9e70: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class BGSMusicSingleTrack
{
public:
    virtual BGSMusicSingleTrack* FUN_1404b9e70(unsigned int a_flags);

    void FUN_1404b8ef0();
};

BGSMusicSingleTrack* BGSMusicSingleTrack::FUN_1404b9e70(unsigned int a_flags)
{
    FUN_1404b8ef0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1404b9e70

// @f4 0x1404b9ed0
namespace f4m_1404b9ed0 {
struct MemoryManager;
struct BGSMusicSingleTrack;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSMusicSingleTrack* FUN_1404b8e30(void* storage);

BGSMusicSingleTrack* FUN_1404b9ed0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x70, 0, false);
    return storage ? FUN_1404b8e30(storage) : 0;
}
}   // namespace f4m_1404b9ed0

// @f4 0x1404b9f20
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
namespace f4m_1404b9f20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};
#endif

void FUN_1404b9f20(void*, BSIMusicTrack* product)
{
    delete product;
}
}   // namespace f4m_1404b9f20
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b9f40
namespace f4m_1404b9f40 {
extern int DAT_1459d9b80;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404b9f40()
{
    if (DAT_1459d9b80 == 0)
    {
        FUN_141b10470(&DAT_1459d9b80, "BGSMusicSingleTrack", 0, 0);
    }
    return DAT_1459d9b80;
}
}   // namespace f4m_1404b9f40

// @f4 0x1404b9f80
namespace f4m_1404b9f80 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1404b9f80(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1404b9f80(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_1404b9f80

// @f4 0x1404b9fc0
namespace f4m_1404b9fc0 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_1404b9fc0
