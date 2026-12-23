// src/f4staging/f4blk_141af0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstring>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <xaudio2.h>

// @f4 0x141afc0a0
namespace f4m_141afc0a0 {
bool FUN_141afc0a0(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x23c) != 0xffffffffu;
}
}   // namespace f4m_141afc0a0

// @f4 0x141afc0c0
namespace f4m_141afc0c0 {
// src: PC_PDB_2019 0x141afc0c0
// Computes the current playback sample position of an XAudio2 game sound, wrapping for looping sounds.


struct XAUDIO2_VOICE_STATE
{
    void* pCurrentBufferContext;
    uint32_t BuffersQueued;
    uint8_t SamplesPlayedBytes[8];
    uint32_t pad14;

    uint64_t GetSamplesPlayed() const
    {
        uint64_t value;
        memcpy(&value, SamplesPlayedBytes, sizeof(value));
        return value;
    }
};

class IXAudio2SourceVoice
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18();
    virtual void GetState(XAUDIO2_VOICE_STATE* pVoiceState);
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetTotalSamples() const;
};

extern void FUN_141af6cd0(BSXAudio2DataSrc* apSrc, unsigned int& auiLoopStart, unsigned int& auiLoopEnd);

struct SoundFlags
{
    uint32_t lowBits : 11;
    uint32_t bLooping : 1;
    uint32_t bEnvelopeLoop : 1;
    uint32_t bRegionLoop : 1;
    uint32_t highBits : 18;
};

class BSXAudio2GameSound
{
public:
    uint8_t pad000[0x68];
    BSXAudio2DataSrc* pDataSrc;
    uint8_t pad070[0x24];
    SoundFlags kFlags;
    uint32_t uiStateFlags;
    uint8_t pad09c[0x184];
    IXAudio2SourceVoice* pSourceVoice;
    uint8_t pad228[0x10];
    int iNetSamplesAtStart;
    int iSeekSampleOffset;

    unsigned int GetCurrentPlaybackSamples() const;
};

unsigned int BSXAudio2GameSound::GetCurrentPlaybackSamples() const
{
    uint64_t uiSamples = 0;
    if (iSeekSampleOffset != -1)
    {
        uiSamples = iSeekSampleOffset;
    }
    else if (pSourceVoice)
    {
        XAUDIO2_VOICE_STATE state;
        pSourceVoice->GetState(&state);
        uiSamples = state.GetSamplesPlayed() - iNetSamplesAtStart;
        if (kFlags.bRegionLoop || kFlags.bEnvelopeLoop)
        {
            if ((static_cast<uint8_t>(uiStateFlags >> 12) & 1) == 0)
            {
                unsigned int uiloopStart;
                unsigned int uiloopEnd;
                FUN_141af6cd0(pDataSrc, uiloopStart, uiloopEnd);
                if (uiSamples > uiloopEnd)
                {
                    uiSamples = uiloopStart + (uiSamples - uiloopStart) % (uiloopEnd - uiloopStart);
                }
            }
        }
        else if (kFlags.bLooping)
        {
            uiSamples %= pDataSrc->GetTotalSamples();
        }
    }
    return static_cast<unsigned int>(uiSamples);
}
}   // namespace f4m_141afc0c0

// @f4 0x141afc1b0
namespace f4m_141afc1b0 {
unsigned int FUN_141afc0c0(void* voice);
unsigned int FUN_141af6eb0(void* format, unsigned int samples);

struct Voice_141afc1b0 {
    char unk000[0x68];
    void* format;      // 68
    char unk070[0x1b0];
    void* source;      // 220
};

// src: reasoned; FUN_141afc0c0's value converted through the format (FUN_141af6eb0), or 0 without a source. Name unknown.
unsigned int FUN_141afc1b0(Voice_141afc1b0* voice)
{
    if (voice->source) {
        void* format = voice->format;
        return FUN_141af6eb0(format, FUN_141afc0c0(voice));
    }
    return 0;
}
}   // namespace f4m_141afc1b0

// @f4 0x141afc1f0
namespace f4m_141afc1f0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The data source of a streamed sound.  src: PC_PDB_2019 (BSXAudio2DataSrc)
class BSXAudio2DataSrc {
public:
    // One packet of streamed sound data.  src: PC_PDB_2019 (BSXAudio2DataSrc::StreamPacket)
    struct StreamPacket {
        uint32_t uiRefCount;
        uint32_t uiPlaybackBufferUtilization;
        uint32_t uiDataOffset;
        uint32_t uiFlags;
    };
};

// Sent by the stream thread about a packet.  src: PC_PDB_2019 (BSXAudio2StreamEvent)
struct BSXAudio2StreamEvent {
    // The real value names are not known.
    enum EventType {
        EVENT_TYPE_1 = 1,
        EVENT_TYPE_2 = 2
    };

    BSXAudio2DataSrc::StreamPacket& rPacket;
    EventType eType;
};

// The stream state of a streamed sound.  src: PC_PDB_2019 (BSXAudio2StreamState)
class BSXAudio2StreamState {
public:
    uint32_t GetActivePacketCount() const;  // src: PC_PDB_2019 0x141af7460
};

// An intrusive smart pointer.  src: PC_PDB_2019 (BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// A playing sound.  src: PC_PDB_2019 (BSGameSound, 200 bytes)
class BSGameSound {
public:
    virtual ~BSGameSound();

    // BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA, not modelled yet.
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t File;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* spSource;
    const void* pCategory;
    const void* pOutputModel;
    const void* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;
    uint32_t uiSourceID;
    uint32_t uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    uint16_t usStaticAttenuation;
    uint16_t usSystemAttenuation;
    uint16_t usDistanceAttenuation;
    uint16_t usFaderAttenuation;
    uint8_t ucFreqBase;
    uint8_t ucFreqVariance;
    uint8_t ucPriority;
    uint8_t ucMaxDistCoeff;
    uint8_t ucReverbIndex;
};

// The XAudio2 voice callback interface.  src: PC_PDB_2019 (IXAudio2VoiceCallback)
class IXAudio2VoiceCallback {
public:
    virtual void OnVoiceProcessingPassStart(uint32_t bytesRequired);
};

// A sound played through XAudio2.  src: PC_PDB_2019 (BSXAudio2GameSound, 584 bytes)
class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const BSXAudio2StreamEvent& arEvent, BSTEventSource<BSXAudio2StreamEvent>*);

private:
    void SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket& rPacket);  // src: PC_PDB_2019 0x141afc730

public:
    // The X3DAudio curve, DSP settings, emitter and cone (packed structures) are not modelled yet.
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    void* pSourceVoice;
    BSTSmartPointer<BSXAudio2StreamState> spStreamState;
    uint64_t uiLastPositionUpdate;
    int iNetSamplesAtStart;
    int iSeekSampleOffset;
    uint32_t uiPacketsSubmitted;
    uint16_t usPacketsInQueue;
};

// src: PC_PDB_2019 0x141afc1f0
BSEventNotifyControl BSXAudio2GameSound::ProcessEvent(const BSXAudio2StreamEvent& arEvent, BSTEventSource<BSXAudio2StreamEvent>*)
{
    BSEventNotifyControl result = BSEventNotify_Continue;
    switch (arEvent.eType) {
    case BSXAudio2StreamEvent::EVENT_TYPE_1:
        if (iSeekSampleOffset != -1) {
            result = BSEventNotify_Stop;
        }
        SubmitStreamPacket(arEvent.rPacket);
        break;
    case BSXAudio2StreamEvent::EVENT_TYPE_2:
        if (arEvent.rPacket.uiFlags & 1) {
            uiStateFlags &= ~0x1080u;
        } else {
            spStreamState->GetActivePacketCount();
        }
        break;
    }
    return result;
}
}   // namespace f4m_141afc1f0

// @f4 0x141afc4f0
namespace f4m_141afc4f0 {
extern unsigned int DAT_1438cce00;
extern unsigned __int64 DAT_145b0d710;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_145b0d718;
void FUN_141b0f450(void*, void*);

void FUN_141afc4f0()
{
	unsigned __int64 v0 = DAT_145b0d710;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	unsigned __int64 v1 = DAT_145b0d718;
	DAT_145b0d710 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	DAT_145b0d718 = 0;
}
}   // namespace f4m_141afc4f0

// @f4 0x141afca80
namespace f4m_141afca80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x94];
    int m94;
    unsigned int m98;
    uint8_t pad9c[0x184];
    void* m220;
    Object2* m228;
    uint8_t pad230[0x14];
    unsigned short m244;
};

struct Object2
{
    uint8_t pad0[0x97];
    unsigned char m97;
};

void FUN_141afbd70(Object*, unsigned int);
unsigned int FUN_141afc0c0(Object*);
void FUN_141afc590(Object*);
int FUN_141afdac0(Object*, unsigned int);

void FUN_141afca80(Object* apArg1)
{
    unsigned int flags;
    unsigned int flags2;
    unsigned int sample;
    Object2* stream;

    if (apArg1->m220 == 0)
        return;

    flags = apArg1->m98;
    if (((uint8_t)(flags >> 10) & 1) != 0)
        return;

    if (((apArg1->m94 & 0x2000) != 0 || (apArg1->m94 & 0x1000) != 0) &&
        ((uint8_t)(flags >> 12) & 1) != 0 &&
        ((uint8_t)(flags >> 9) & 1) == 0)
    {
        (&apArg1->m98)[0] = flags & ~0x1000u;
        FUN_141afbd70(apArg1, 0);
        return;
    }

    if (((uint8_t)(flags >> 7) & 1) != 0)
        return;

    if (apArg1->m244 == 0)
        FUN_141afc590(apArg1);

    if (((uint8_t)(apArg1->m98 >> 9) & 1) != 0)
        sample = FUN_141afc0c0(apArg1);
    else
        sample = 0;

    if (FUN_141afdac0(apArg1, sample) < 0)
        return;

    flags2 = apArg1->m98;
    stream = apArg1->m228;
    flags2 |= 0x80u;
    (&apArg1->m98)[0] = flags2;
    flags2 &= ~0x200u;
    (&apArg1->m98)[0] = flags2;

    if (stream == 0)
        return;

    if (((uint8_t)(flags2 >> 18) & 1) == 0)
        return;

    stream->m97 = 0;
}
}   // namespace f4m_141afca80

// @f4 0x141afcb70
namespace f4m_141afcb70 {
// The source voice a game sound drives.  // src: PDB 1.10.155
class IXAudio2SourceVoice
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual int Stop(unsigned int flags, unsigned int operationSet);
};

// State bits of a game sound.  // src: PDB 1.10.155
enum SOUND_STATE_FLAG : unsigned int
{
    GSF_PLAYING = 0x80,
    GSF_PAUSED = 0x200,
    GSF_DECAY = 0x1000
};

struct SOUND_STATE_BITS
{
    unsigned int opening : 1;       // GSF_OPENING
    unsigned int asyncOpening : 1;  // GSF_ASYNC_OPENING
    unsigned int opened : 1;        // GSF_OPENED
    unsigned int valid : 1;         // GSF_VALID
    unsigned int prepared : 1;      // GSF_PREPARED
    unsigned int positionSet : 1;   // GSF_POSITION_SET
    unsigned int beamPointSet : 1;  // GSF_BEAM_POINT_SET
    unsigned int playing : 1;       // GSF_PLAYING
    unsigned int hasPlayed : 1;     // GSF_HAS_PLAYED
    unsigned int paused : 1;        // GSF_PAUSED
    unsigned int finished : 1;      // GSF_FINISHED
    unsigned int fading : 1;        // GSF_FADING
    unsigned int decay : 1;         // GSF_DECAY
    unsigned int unused : 19;
};

union SOUND_STATE
{
    unsigned int uiStateFlags;
    SOUND_STATE_BITS bits;
};

class BSXAudio2GameSound
{
public:
    void FUN_141afcb70();

private:
    unsigned char pad00[0x98];
    SOUND_STATE state;
    unsigned char pad9c[0x220 - 0x9c];
    IXAudio2SourceVoice* pSourceVoice;
};

// Pauses the source voice and marks the sound paused.  // src: PDB 1.10.155
void BSXAudio2GameSound::FUN_141afcb70()
{
    IXAudio2SourceVoice* voice = this->pSourceVoice;
    if (voice != nullptr)
    {
        unsigned int state = this->state.uiStateFlags;
        if (((unsigned char)(state >> 12) & 1) == 0 &&
            ((unsigned char)(state >> 9) & 1) == 0 &&
            voice->Stop(0, 0) >= 0)
        {
            unsigned int newState = this->state.uiStateFlags;
            newState |= GSF_PAUSED;
            this->state.uiStateFlags = newState;
            newState &= ~GSF_PLAYING;
            this->state.uiStateFlags = newState;
        }
    }
}
}   // namespace f4m_141afcb70

// @f4 0x141afcbd0
namespace f4m_141afcbd0 {
// The game uses XAudio2 2.7, whose GetState takes no flags argument.
struct IXAudio2SourceVoice27 : IXAudio2Voice {
    virtual HRESULT Start(UINT32 flags = 0, UINT32 operationSet = 0) = 0;
    virtual HRESULT Stop(UINT32 flags = 0, UINT32 operationSet = 0) = 0;
    virtual HRESULT SubmitSourceBuffer(const XAUDIO2_BUFFER* buffer, const XAUDIO2_BUFFER_WMA* wmaBuffer) = 0;
    virtual HRESULT FlushSourceBuffers() = 0;
    virtual HRESULT Discontinuity() = 0;
    virtual HRESULT ExitLoop(UINT32 operationSet = 0) = 0;
    virtual void GetState(XAUDIO2_VOICE_STATE* state) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class Ranged141af6cd0 {
public:
    void GetRange(uint32_t& begin, uint32_t& end);
};

class BSXAudio2DataSrc : public Ranged141af6cd0 {
public:
    uint32_t GetTotalSamples() const;

    unsigned char header[0x60];
    BSTArray<uint32_t> seekTable;
};

class BSXAudio2StreamState {
public:
    unsigned char streamData[0x94];
    uint8_t loopExitRequest;
    uint8_t streamStatus;
    bool paused;
    bool stopped;
};

class BSGameSound {
protected:
    static uint32_t CalcEnvFastSeekSample(uint32_t current, uint32_t total, uint32_t loopBegin, uint32_t loopEnd,
                                         const BSTArray<uint32_t>& seekTable, const char* path);

    virtual ~BSGameSound();
    unsigned char soundData[0x60];
    BSXAudio2DataSrc* dataSource;
    unsigned char outputData[0x24];
    enum SoundFlag {
        kEnvelopeLoop = 12,
        kLoop = 13
    };
    enum PlaybackFlag {
        kPlaying = 7,
        kPaused = 9,
        kLeavingLoop = 12,
        kStreaming = 18
    };
    uint32_t soundFlags;
    uint32_t playbackFlags;
};

class BSXAudio2GameSound : public BSGameSound {
public:
    uint32_t GetCurrentPlaybackSamples() const;
    void SeekInSamples(uint32_t sample);

private:
    virtual void StopImpl(bool immediate);
    unsigned char voiceData[0x180];
    IXAudio2SourceVoice27* voice;
    BSXAudio2StreamState* stream;
    unsigned char streamCounters[8];
    int32_t playbackSampleOffset;
};

// src: PC_PDB_2019 0x141afcbd0
void BSXAudio2GameSound::StopImpl(bool immediate)
{
    IXAudio2SourceVoice27* sourceVoice = voice;
    if (!sourceVoice) {
        return;
    }

    if (!immediate &&
        ((soundFlags & (1u << kLoop)) || (soundFlags & (1u << kEnvelopeLoop))) &&
        (static_cast<uint8_t>(playbackFlags >> kPlaying) & 1)) {
        if (static_cast<uint8_t>(playbackFlags >> kLeavingLoop) & 1) {
            return;
        }

        if (static_cast<uint8_t>(soundFlags >> kEnvelopeLoop) & 1) {
            uint32_t loopBegin;
            uint32_t loopEnd;
            dataSource->GetRange(loopBegin, loopEnd);
            uint32_t sample = loopEnd;
            if (dataSource->seekTable.size) {
                sample = CalcEnvFastSeekSample(GetCurrentPlaybackSamples(), dataSource->GetTotalSamples(), loopBegin,
                                               loopEnd, dataSource->seekTable, "");
            }
            SeekInSamples(sample);
        } else {
            XAUDIO2_VOICE_STATE state;
            sourceVoice->GetState(&state);
            playbackSampleOffset = static_cast<uint32_t>(state.SamplesPlayed) - GetCurrentPlaybackSamples();
        }

        uint32_t playback = playbackFlags | (1u << kLeavingLoop);
        playbackFlags = playback;
        BSXAudio2StreamState* streamState = stream;
        if (streamState && (static_cast<uint8_t>(playback >> kStreaming) & 1)) {
            streamState->loopExitRequest = 2;
        } else {
            voice->ExitLoop();
        }
    } else {
        BSXAudio2StreamState* streamState = stream;
        if (streamState && (static_cast<uint8_t>(playbackFlags >> kStreaming) & 1)) {
            streamState->paused = false;
            streamState->stopped = true;
        }
        const uint32_t playback = playbackFlags;
        if (((static_cast<uint8_t>(playback >> kPlaying) & 1) ||
             (static_cast<uint8_t>(playback >> kPaused) & 1)) &&
            SUCCEEDED(voice->Stop())) {
            voice->FlushSourceBuffers();
        }
        playbackFlags &= ~((1u << kPlaying) | (1u << kPaused));
    }
}
}   // namespace f4m_141afcbd0

// @f4 0x141afcfd0
namespace f4m_141afcfd0 {
class IXAudio2SourceVoice_141afcfd0
{
public:
    virtual void s00();
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual void s58();
    virtual void s60();
    virtual void s68();
    virtual void s70();
    virtual void s78();
    virtual void s80();
    virtual void s88();
    virtual void s90();
    virtual void s98();
    virtual int32_t Stop(uint32_t flags, uint32_t operationSet);     // 0xa0
    virtual int32_t Start(uint32_t flags, uint32_t operationSet);    // 0xa8
    virtual int32_t FlushSourceBuffers();                            // 0xb0
};

void FUN_141af7630(void* target, void* argument);

class BSXAudio2GameSound
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void FUN_141afcfd0();       // 0xb0

    char pad08[0x90];
    uint32_t flags;                     // 0x98
    char pad9c[0x34];
    char argument[0x50];                // 0xd0
    char pad120[0x100];
    IXAudio2SourceVoice_141afcfd0* voice;   // 0x220
    void* target;                       // 0x228
};

void BSXAudio2GameSound::FUN_141afcfd0()
{
    uint32_t f = flags;
    f &= ~0x2000u;
    flags = f;
    bool a = (f >> 7) & 1;
    bool b = (f >> 9) & 1;
    if (a || b)
    {
        if (voice->Stop(0, 0) >= 0)
            voice->FlushSourceBuffers();
    }
    flags &= ~0x280u;
    if (target)
        FUN_141af7630(target, argument);
}
}   // namespace f4m_141afcfd0
