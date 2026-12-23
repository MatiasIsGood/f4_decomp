// src/f4staging/f4blk_141af0000_d_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <math.h>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141afd890
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141afd890 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global array allocation over its memory manager.
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141afd890 (function name and the parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and parameter names, the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

typedef long HRESULT;

class BSXAudio2Audio;
class BSXAudio2DataSrc;
class BSXAudio2StreamState;
class BSGameSound;
class BSISoundOutputModel;
struct BSXAudio2StreamEvent;
struct IXAudio2SourceVoice;
struct X3DAUDIO_LISTENER;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x1400fccb0)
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

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr and the assignment of a pointer); src:
// PC_PDB_2019 0x141affab0 (the assignment over BSXAudio2StreamState)
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members)
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

struct _GUID
{
    unsigned int Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: PDB 1.10.155 (struct WAVEFORMATEXTENSIBLE: the members at their offsets and the size, 0x28)
struct WAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    union
    {
        unsigned short wValidBitsPerSample;
        unsigned short wSamplesPerBlock;
        unsigned short wReserved;
    } Samples;
    unsigned long dwChannelMask;
    _GUID SubFormat;
};

// src: PDB 1.10.155 (struct XMA2WAVEFORMATEX: the members at their offsets and the size, 0x34)
struct XMA2WAVEFORMATEX
{
    tWAVEFORMATEX wfx;
    unsigned short NumStreams;
    unsigned long ChannelMask;
    unsigned long SamplesEncoded;
    unsigned long BytesPerBlock;
    unsigned long PlayBegin;
    unsigned long PlayLength;
    unsigned long LoopBegin;
    unsigned long LoopLength;
    unsigned char LoopCount;
    unsigned char EncoderVersion;
    unsigned short BlockCount;
};

namespace RiffFile
{
    // src: PDB 1.10.155 (union XAudio2CompatibleFormat: its members and the size, 0x34)
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155 (struct RiffMetaData: the members at their offsets and the size, 0x40)
    struct RiffMetaData
    {
        XAudio2CompatibleFormat& rFormatData;
        unsigned char unknown008[0x18];
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

// src: PDB 1.10.155 (enumeration BSAudioDataSrcBase::SourceFlags)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    enum SourceFlags
    {
        SAMPLE = 0x1000000,
        STREAM = 0x2000000,
        CONTAINS_INTERIOR_LOOP = 0x4000000
    };

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    bool QIsStream() const { return (uiFlags & STREAM) != 0; }

    unsigned int uiFlags; // c
};

// src: PDB 1.10.155 (class BSAudioMonitor and its nested Request)
class BSAudioMonitor
{
public:
    class Request
    {
    public:
        Request();
        Request(unsigned int, float);

        float fSendLevel;
        unsigned short usMonitorID;
        unsigned short unknown006;
    };
};

// src: PDB 1.10.155 (class template BSTSmallArray over its array base; the size of this instance, 0x28, comes from
// the heap allocator core and the array base the PDB lists for it)
template <class T, unsigned int ItemCount> class BSTSmallArray
{
public:
    BSTSmallArray();
    ~BSTSmallArray();

    unsigned char unknown000[0x28];
};

template <class TEvent> class BSTEventSource;

// src: PDB 1.10.155 (the event sink: the virtual destructor and ProcessEvent)
template <class TEvent> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const TEvent& arEvent, BSTEventSource<TEvent>* apSource) = 0;
};

// src: PDB 1.10.155 (class template BSAudioDataSrc over BSAudioDataSrcBase; the size, 0x20)
template <class T> class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (class BSXAudio2DataSrc over BSAudioDataSrc<BSXAudio2DataSrc>; its members at their offsets and
// the size, 0xe0)
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    struct StreamPacket : public BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization; // 04
        unsigned int uiDataOffset;                // 08
        unsigned int uiFlags;                     // 0c
        unsigned int uiReleasesQueued;            // 10
        unsigned int uiSubmitOrdinal;             // 14
        unsigned int pDPDSPackets[70];            // 18
        unsigned char pPlaybackBuffer[65536];     // 130
        unsigned char unknown10130[0x28];         // 10130 (the packet aligned buffer)
    };

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    const RiffFile::XAudio2CompatibleFormat& QFormat() const { return XA2Format; }
    unsigned int QSourceChannels() const { return XA2Format.WavFmt.Format.nChannels; }

    RiffFile::XAudio2CompatibleFormat XA2Format; // 20
    RiffFile::RiffMetaData RiffData;             // 58
    unsigned char unknown098[0x28];              // 98 (the packet aligned buffer)
    unsigned int* pDPDSArray;                    // c0
    unsigned char unknown0c8[0x10];              // c8 (the lead sound buffer)
    unsigned int eAsyncState;                    // d8
    unsigned int unknown0dc;
};

// src: PDB 1.10.155 (class template BSTEventSource; the size of this instance, 0x58, and its members at their offsets)
template <class TEvent> class BSTEventSource
{
public:
    BSTEventSource();
    ~BSTEventSource();

    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (class BSXAudio2StreamState over its intrusive base and the event source; its members at their
// offsets and the size, 0x98)
class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent>
{
public:
    // src: PC_PDB_2019 0x141af7180 (the constructor and its parameters)
    BSXAudio2StreamState(BSXAudio2DataSrc& arDataSrc, bool abIsLooping);
    ~BSXAudio2StreamState();

    // BSXAudio2StreamState::RegisterForStreamEvents (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_141af7620(BSTEventSink<BSXAudio2StreamEvent>* apSink);

    BSXAudio2DataSrc::StreamPacket* pStreamPacketA[3]; // 60 (declared through the nested type below)
    BSXAudio2DataSrc& rDataSrc;                        // 78
    unsigned int uiCurrentDataOffset;                  // 80
    int iDesiredDataOffset;                            // 84
    unsigned int uiLoopStartDataOffset;                // 88
    unsigned int uiLoopEndDataOffset;                  // 8c
    unsigned int uiSubmitOrdinal;                    // 90
    unsigned char LoopState;                           // 94
    char cActivePacketIndex;                           // 95
    bool bResetQueued;                                 // 96
    bool bStopped;                                     // 97
};

// src: PDB 1.10.155 (struct IXAudio2VoiceCallback: virtual slots 0 to 6; the size, 0x8)
struct IXAudio2VoiceCallback
{
    virtual void OnVoiceProcessingPassStart(unsigned int) = 0;
    virtual void OnVoiceProcessingPassEnd() = 0;
    virtual void OnStreamEnd() = 0;
    virtual void OnBufferStart(void*) = 0;
    virtual void OnBufferEnd(void*) = 0;
    virtual void OnLoopEnd(void*) = 0;
    virtual void OnVoiceError(void*, HRESULT) = 0;
};

// src: PDB 1.10.155 (struct X3DAUDIO_DISTANCE_CURVE_POINT and X3DAUDIO_DISTANCE_CURVE: their members and sizes)
struct X3DAUDIO_DISTANCE_CURVE_POINT
{
    float Distance;
    float DSPSetting;
};

#pragma pack(push, 1)
struct X3DAUDIO_DISTANCE_CURVE
{
    X3DAUDIO_DISTANCE_CURVE_POINT* pPoints;
    unsigned int PointCount;
};
#pragma pack(pop)

#pragma pack(push, 1)
// src: PDB 1.10.155 (struct X3DAUDIO_DSP_SETTINGS: its members at their offsets and the size, 0x38)
struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    unsigned int SrcChannelCount;
    unsigned int DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};

struct X3DAUDIO_CONE
{
    float InnerAngle;
    float OuterAngle;
    float InnerVolume;
    float OuterVolume;
    float InnerLPF;
    float OuterLPF;
    float InnerReverb;
    float OuterReverb;
};

struct _D3DVECTOR
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (struct X3DAUDIO_EMITTER: its members at their offsets and the size, 0x80)
struct X3DAUDIO_EMITTER
{
    X3DAUDIO_CONE* pCone;
    _D3DVECTOR OrientFront;
    _D3DVECTOR OrientTop;
    _D3DVECTOR Position;
    _D3DVECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    unsigned int ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLFECurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFDirectCurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFReverbCurve;
    X3DAUDIO_DISTANCE_CURVE* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};
#pragma pack(pop)


// src: PDB 1.10.155 (struct X3DAUDIO_LISTENER: its members and the size, 0x38)
struct X3DAUDIO_LISTENER
{
    _D3DVECTOR OrientFront;
    _D3DVECTOR OrientTop;
    _D3DVECTOR Position;
    _D3DVECTOR Velocity;
    X3DAUDIO_CONE* pCone;
};

// src: PDB 1.10.155 (class BSISoundOutputModel: virtual slots 0 to 15 and GetUseDoppler; the size, 0x8)
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(unsigned int, float (&)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float) const = 0;
    virtual unsigned int DoGetSupportedInputChannels() const = 0;
    virtual const void* DoGetAttenuation() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
    virtual bool DoGetSupportsMonitor(unsigned int) const = 0;
    virtual unsigned short DoGetStaticAttenuation() const = 0;
    virtual const void* DoGetEffectChain() const = 0;
    virtual const char* DoGetDebugID() const = 0;
    virtual bool DoGetTryPlayThroughController() const = 0;

    bool GetUseDoppler() const { return DoGetUseDoppler(); }
};

// src: PDB 1.10.155 (class BSAudioManager: QInstance and GetListenerPosition, the two instances this unit calls)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& FUN_141ac9a70();
    // BSAudioManager::GetListenerPosition (src: PDB 1.10.155): the shared map has no name at this address.
    const NiPoint3& FUN_141acceb0() const;
};

// BSXAudio2GameSound::pXAudioListener (src: PDB 1.10.155), a static the shared map does not name, read through
// its address
extern X3DAUDIO_LISTENER* DAT_145b0d740;

// fSecondsPerMillisecondC (src: PDB 1.10.155), a constant the shared map does not name, read through its address
extern const float DAT_143842eb4;

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: PDB 1.10.155 (class BSAudio: its members at their offsets and the size, 0x18)
class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool Init();
    virtual void Shutdown();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual unsigned int unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();

    unsigned char unknown008[0x8];
    unsigned int uiOutputChannels; // 10
    bool bInitialized;             // 14
    unsigned char unknown015[0x3];
};

// src: PDB 1.10.155 (class BSXAudio2Audio over BSAudio; the size, 0x30)
class BSXAudio2Audio : public BSAudio
{
public:
    // src: PC_PDB_2019 0x141af1380 (GetCompatableSourceVoice and its parameters)
    IXAudio2SourceVoice* GetCompatableSourceVoice(const tWAVEFORMATEX* apFormat,
                                                  const BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitorsA,
                                                  IXAudio2VoiceCallback* apCallbackInterface, bool abMusicVoice,
                                                  unsigned char aucDesiredReverb, bool aProtected);

    unsigned char X3DInstance[20]; // 18
};

// BSXAudio2GameSound::pAudioImplementation (src: PDB 1.10.155), a static the shared map does not name, read through
// its address
extern BSXAudio2Audio* DAT_145b0d738;

// src: PDB 1.10.155 (class BSGameSound: virtual slots 0 to 28, the flag accessors the code uses, its members at
// their offsets and the size, 0xc8; untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual bool IsSeeking() const = 0;
    virtual unsigned int GetCurrentPlaybackPosition() const = 0;
    virtual bool PriorityTest(BSGameSound* apToCompare) const;
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound* apToCopy, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound&) = 0;
    virtual void PlayImpl() = 0;
    virtual void PauseImpl() = 0;
    virtual void StopImpl(bool) = 0;
    virtual void StartSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void StopSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void SetVolumeImpl() = 0;
    virtual void RecalcAttenuationCurveImpl() = 0;
    virtual void DoApplyEffectChain() = 0;
    virtual void DoApplyReverbIndex() = 0;
    virtual void SetEmitterPositionImpl(const NiPoint3&) = 0;
    virtual void GetEmitterPositionImpl(NiPoint3&) const = 0;

    bool IsMusic() const { return (uiSoundTypeFlags >> 5) & 1; }
    bool QProtectedOutput() const { return (uiSoundTypeFlags >> 15) & 1; }
    bool IsLoopingSound() const
    {
        return ((uiSoundTypeFlags >> 11) & 1) || ((uiSoundTypeFlags >> 13) & 1) || ((uiSoundTypeFlags >> 12) & 1);
    }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    unsigned char GetReverbIndex() const { return ucReverbIndex; }

protected:
    // src: PC_PDB_2019 0x141aeeaf0 (OpenResult and its parameter)
    bool OpenResult(bool abResult);

public:
    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA; // 08
    unsigned char unknown030[0x38];
    BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount> spSource; // 68
    const void* pCategory;               // 70
    const BSISoundOutputModel* pOutputModel;   // 78
    const void* pEffectChain;            // 80
    unsigned __int64 uiLastPositionSetTime;   // 88
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (class BSXAudio2GameSound over BSGameSound, IXAudio2VoiceCallback and
// BSTEventSink<BSXAudio2StreamEvent>; its members at their offsets and the size, 0x248)
class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
public:
    virtual ~BSXAudio2GameSound();
    virtual void OutputModelChangedImpl();
    virtual bool IsSeeking() const;
    virtual unsigned int GetCurrentPlaybackPosition() const;
    virtual bool SyncOpen();
    virtual bool StartAsyncOpen();
    virtual bool TestAsyncOpenReady();
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void UpdateEmitterPosition();
    virtual void Seek(unsigned int auiMilliseconds);
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone(const BSGameSound& arSrcSound);
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool abImmediate);
    virtual void StartSyncedPlaybackImpl(BSGameSound& arBossSound);
    virtual void StopSyncedPlaybackImpl(BSGameSound&);
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl(const NiPoint3&);
    virtual void GetEmitterPositionImpl(NiPoint3&) const;

    virtual void OnVoiceProcessingPassStart(unsigned int);
    virtual void OnVoiceProcessingPassEnd();
    virtual void OnStreamEnd();
    virtual void OnBufferStart(void*);
    virtual void OnBufferEnd(void*);
    virtual void OnLoopEnd(void*);
    virtual void OnVoiceError(void*, HRESULT);
    virtual BSEventNotifyControl ProcessEvent(const BSXAudio2StreamEvent& arEvent,
                                              BSTEventSource<BSXAudio2StreamEvent>* apSource);

    BSXAudio2DataSrc* QSrc() { return static_cast<BSXAudio2DataSrc*>(spSource.GetPtr()); }
    const BSXAudio2DataSrc* QSrc() const { return static_cast<const BSXAudio2DataSrc*>(spSource.GetPtr()); }
    bool QStreamDriver() const { return QSrc()->QIsStream() && !spStreamState; }

    X3DAUDIO_DISTANCE_CURVE Curve;                  // d8
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12]; // e4
    X3DAUDIO_DSP_SETTINGS DSPSettings;              // 144
    X3DAUDIO_EMITTER Emitter;                       // 17c
    X3DAUDIO_CONE Cone;                             // 1fc
    IXAudio2SourceVoice* pSourceVoice;              // 220
    BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState; // 228
    unsigned __int64 uiLastPositionUpdate;          // 230
    int iNetSamplesAtStart;                         // 238
    int iSeekSampleOffset;                          // 23c
    unsigned int uiPacketsSubmitted;                // 240
    unsigned short usPacketsInQueue;                // 244
    unsigned short unknown246;
};


// src: PC_PDB_2019 0x141afd890
void BSXAudio2GameSound::SetEmitterPositionImpl(const NiPoint3& arPosition)
{
    unsigned __int64 uiTick = GetTickCount64();
    float fOldPositionX = Emitter.Position.x;
    float fOldPositionY = Emitter.Position.y;
    float fOldPositionZ = Emitter.Position.z;

    float fDistance;
    if ((uiSoundTypeFlags & (1 << 10)) != 0 || ((uiSoundTypeFlags & 2) != 0 && (uiSoundTypeFlags & 4) == 0))
    {
        const X3DAUDIO_LISTENER* pListener = DAT_145b0d740;
        fDistance = 69.99f;
        memcpy(&Emitter.Position, &pListener->Position, sizeof(Emitter.Position));
    }
    else
    {
        Emitter.Position.x = arPosition.x;
        Emitter.Position.y = arPosition.z;
        Emitter.Position.z = arPosition.y;

        fDistance = (arPosition - BSAudioManager::FUN_141ac9a70().FUN_141acceb0()).Length();
    }
    fDistanceToListener = fDistance;

    // Q14: whether a position was already set, kept for the bytes (502 B with it, 497 B without it in the same branch shape; the PDB lists no such local)
    bool bPositionSet = ((uiStateFlags >> 5) & 1) != 0;
    if (!bPositionSet)
    {
        uiStateFlags |= (1 << 5);
        UpdateEmitterPosition();
    }
    else if (pOutputModel && pOutputModel->GetUseDoppler())
    {
        float fElapsedSeconds = (float)(uiTick - uiLastPositionSetTime) * DAT_143842eb4;
        if (fElapsedSeconds > 0.0f)
        {
            NiPoint3 kNewVelocity = NiPoint3(Emitter.Position.x, Emitter.Position.y, Emitter.Position.z) - NiPoint3(fOldPositionX, fOldPositionY, fOldPositionZ);
            kNewVelocity *= 1.0f / fElapsedSeconds;
            kNewVelocity += NiPoint3(Emitter.Velocity.x, Emitter.Velocity.y, Emitter.Velocity.z);
            kNewVelocity *= 0.5f;
            Emitter.Velocity.x = kNewVelocity.x;
            Emitter.Velocity.y = kNewVelocity.y;
            Emitter.Velocity.z = kNewVelocity.z;
        }
    }
    uiLastPositionSetTime = uiTick;
}
}   // namespace f4m_141afd890
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
