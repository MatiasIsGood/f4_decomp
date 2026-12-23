// src/f4staging/f4blk_141af0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141afb760
#pragma push_macro("X3DAUDIO_PI")
namespace f4m_141afb760 {
// BSXAudio2GameSound::UpdateEmitterPosition, virtual slot 12 of BSGameSound
// src: PC_PDB_2019 0x141afb760

// ---- X3DAudio / XAudio2 declarations (x3daudio1_7, xaudio2_7) ----

#pragma pack(push, 1)
struct X3DAUDIO_VECTOR
{
    float x;
    float y;
    float z;
};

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
};

struct X3DAUDIO_EMITTER
{
    void* pCone;
    X3DAUDIO_VECTOR OrientFront;
    X3DAUDIO_VECTOR OrientTop;
    X3DAUDIO_VECTOR Position;
    X3DAUDIO_VECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    unsigned int ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    void* pVolumeCurve;
    void* pLfeCurve;
    void* pLpfCurve;
    void* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};

struct X3DAUDIO_LISTENER
{
    void* pCone;
    X3DAUDIO_VECTOR OrientFront;
    X3DAUDIO_VECTOR OrientTop;
    X3DAUDIO_VECTOR Position;
    X3DAUDIO_VECTOR Velocity;
};

struct X3DAUDIO_HANDLE
{
    unsigned char Instance[20];
};

#pragma pack(pop)
#define X3DAUDIO_PI 3.141592654f

enum
{
    X3DAUDIO_CALCULATE_MATRIX = 0x01,
    X3DAUDIO_CALCULATE_DELAY = 0x02,
    X3DAUDIO_CALCULATE_LPF_DIRECT = 0x04,
    X3DAUDIO_CALCULATE_LPF_REVERB = 0x08,
    X3DAUDIO_CALCULATE_REVERB = 0x10,
    X3DAUDIO_CALCULATE_DOPPLER = 0x20
};

extern "C" __declspec(dllimport) void X3DAudioCalculate(const X3DAUDIO_HANDLE* pInstance,
                                                       const X3DAUDIO_LISTENER* pListener,
                                                       const X3DAUDIO_EMITTER* pEmitter,
                                                       unsigned int Flags,
                                                       X3DAUDIO_DSP_SETTINGS* pDSPSettings);

enum XAUDIO2_FILTER_TYPE
{
    LowPassFilter,
    BandPassFilter,
    HighPassFilter,
    NotchFilter
};

struct XAUDIO2_FILTER_PARAMETERS
{
    XAUDIO2_FILTER_TYPE Type;
    float Frequency;
    float OneOverQ;
};

class IXAudio2Voice
{
public:
    virtual void GetVoiceDetails(void* pVoiceDetails) = 0;
    virtual void SetOutputVoices(const void* pSendList) = 0;
    virtual void SetEffectChain(const void* pEffectChain) = 0;
    virtual void EnableEffect(unsigned int EffectIndex, unsigned int OperationSet) = 0;
    virtual void DisableEffect(unsigned int EffectIndex, unsigned int OperationSet) = 0;
    virtual void GetEffectState(unsigned int EffectIndex, int* pEnabled) = 0;
    virtual void SetEffectParameters(unsigned int EffectIndex, const void* pParameters,
                                     unsigned int ParametersByteSize, unsigned int OperationSet) = 0;
    virtual void GetEffectParameters(unsigned int EffectIndex, void* pParameters,
                                     unsigned int ParametersByteSize) = 0;
    virtual void SetFilterParameters(const void* pFilterParameters, unsigned int OperationSet) = 0;
    virtual void GetFilterParameters(void* pFilterParameters) = 0;
    virtual void SetOutputFilterParameters(IXAudio2Voice* pDestinationVoice,
                                           const XAUDIO2_FILTER_PARAMETERS* pFilterParameters,
                                           unsigned int OperationSet) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice* pDestinationVoice,
                                           XAUDIO2_FILTER_PARAMETERS* pFilterParameters) = 0;
    virtual void SetVolume(float Volume, unsigned int OperationSet) = 0;
    virtual void GetVolume(float* pVolume) = 0;
    virtual void SetChannelVolumes(unsigned int Channels, const float* pVolumes,
                                   unsigned int OperationSet) = 0;
    virtual void GetChannelVolumes(unsigned int Channels, float* pVolumes) = 0;
    virtual void SetOutputMatrix(IXAudio2Voice* pDestinationVoice, unsigned int SourceChannels,
                                 unsigned int DestinationChannels, const float* pLevelMatrix,
                                 unsigned int OperationSet) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice* pDestinationVoice, unsigned int SourceChannels,
                                 unsigned int DestinationChannels, float* pLevelMatrix) = 0;
    virtual void DestroyVoice() = 0;
};

struct IXAudio2SourceVoice : public IXAudio2Voice
{
};

struct IXAudio2MasteringVoice : public IXAudio2Voice
{
};

// ---- the sound output model and its attenuation curve ----

struct BSTObjectArenaAttenuationCurve;

struct BSIAttenuationCharacteristics
{
    virtual ~BSIAttenuationCharacteristics();
    virtual float GetMaxDistance();
    virtual void GetAttenCurve(BSTObjectArenaAttenuationCurve* pAttenCurve);
    virtual float GetVolumeFromDistance(float afDistance);
};

struct BSISoundOutputModel
{
    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF();
    virtual bool DoGetHasSpeakerBias();
    virtual bool DoGetSpeakerBias(unsigned int uiSrcChannel, unsigned int uiDstChannel,
                                  float (*pafSpeakerBias)[8]);
    virtual bool DoGetAttenuatesWithDistance();
    virtual bool DoGetUseDoppler();
    virtual bool DoGetUseSoSDelay();
    virtual bool DoGetAudibility(float afDistance);
    virtual unsigned int DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* DoGetAttenuation();
    virtual float DoGetReverbSendLevel();
    virtual bool DoGetSupportsMonitor(unsigned int uiMonitorID);
};

// ---- the sound being played: BSGameSound and the XAudio2 implementation ----
struct BSAudioMonitorRequest
{
    float fSendLevel;
    unsigned short usMonitorID;
};

// BSTSmallArray<BSAudioMonitor::Request,3>: the allocator (capacity, top bit set while the inline buffer is
// in use, and the buffer of three items) followed by the item count
struct BSAudioMonitorRequestArray
{
    unsigned int uiAllocSize;
    union
    {
        unsigned char InternalA[24];
        void* pExternal;
    } Buffer;
    unsigned int iSize;

    BSAudioMonitorRequest* QBuffer()
    {
        if (uiAllocSize & 0x80000000)
            return reinterpret_cast<BSAudioMonitorRequest*>(Buffer.InternalA);
        return static_cast<BSAudioMonitorRequest*>(Buffer.pExternal);
    }
    BSAudioMonitorRequest* begin()
    {
        if (iSize == 0)
            return 0;
        return QBuffer();
    }
    BSAudioMonitorRequest* end()
    {
        if (iSize == 0)
            return 0;
        return QBuffer() + iSize;
    }
};

struct BSAudioDataSrcBase
{
    void** __vftable;
    unsigned int uiFlags;
};

// BSAudioDataSrc<BSXAudio2DataSrc> on top of the reference-counted base
struct BSAudioDataSrc : BSAudioDataSrcBase
{
    void* spAsyncStream;
    void* pExtPayload;
};

struct RiffAudioFormat
{
    unsigned short wFormatTag;
    unsigned short nChannels;
};

struct BSXAudio2DataSrc : BSAudioDataSrc
{
    RiffAudioFormat XA2Format;
};

// The sound objects are 4-byte aligned: their members leave no room for 8-byte padding.
#pragma pack(push, 4)

class BSGameSound
{
public:
    BSAudioMonitorRequestArray MonitorsA;
    unsigned char pad_30[0x38];
    BSXAudio2DataSrc* spSource;
    void* pCategory;
    BSISoundOutputModel* pOutputModel;
    unsigned char pad_80[0x14];
    unsigned int uiSoundTypeLow : 15;
    unsigned int bProtected : 1;
    unsigned int uiSoundTypeHigh : 16;
    unsigned int uiStateFlags;
    unsigned char pad_9C[0x8];
    float fCurrentVolume;
    float fDistanceToListener;
    unsigned char pad_AC[0xC];
    unsigned short usDistanceAttenuation;
    unsigned char pad_BA[0x6];
    unsigned char ucReverbIndex;

    virtual void UpdateEmitterPosition();

    bool Is3DSound() const;
    bool Is2DRadiusSound() const;
    float GetMaxDistance() const;
    void SetVolume(float afNewVolume);

protected:
    float CalcEffectiveDistance(const NiPoint3& arActualPosition, NiPoint3& arEffectivePosition) const;
    void Set2DAttenuation();
};

class BSXAudio2Audio
{
public:
    void** __vftable;
    X3DAUDIO_LISTENER* pListener;
    unsigned int uiOutputChannels;
    bool bInitialized;
    unsigned char pad_15[3];
    X3DAUDIO_HANDLE X3DInstance;

    IXAudio2MasteringVoice* QMasteringVoice(bool aProtected) const;
    void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, unsigned int auiInChannels, unsigned int auiMonitorID,
                               float afSendLevel, bool aProtected);
};

class BSXAudio2GameSound : public BSGameSound
{
public:
    unsigned char pad_C4[0x80];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    unsigned char pad_16C[0x10];
    X3DAUDIO_EMITTER Emitter;
    unsigned char pad_1F4[0x2C];
    IXAudio2SourceVoice* pSourceVoice;

    virtual void UpdateEmitterPosition();
};

#pragma pack(pop)

// ---- the rest of the audio code and the engine globals this function uses ----

void FUN_141af1460(BSXAudio2Audio* pAudio, IXAudio2SourceVoice* apVoice, unsigned short auiVoiceChannelsC,
                   float afSendLevelC, unsigned char aucDesiredReverb, bool aProtected);


extern BSXAudio2Audio* DAT_145b0d738;
extern X3DAUDIO_LISTENER* DAT_145b0d740;
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

// src: PC_PDB_2019 0x141afb760
void BSXAudio2GameSound::UpdateEmitterPosition()
{
    if ((Is3DSound() || Is2DRadiusSound()) && pSourceVoice && (bool)((uiStateFlags >> 5) & 1))
    {
        float maxDistance = GetMaxDistance();
        NiPoint3 effectivePos;
        effectivePos.x = DAT_145c08da0;
        effectivePos.y = DAT_145c08da4;
        effectivePos.z = DAT_145c08da8;
        NiPoint3 emitterPos;
        emitterPos.x = Emitter.Position.x;
        emitterPos.y = Emitter.Position.z;
        emitterPos.z = Emitter.Position.y;
        float distance = CalcEffectiveDistance(emitterPos, effectivePos);
        fDistanceToListener = distance;

        if (Is3DSound() && DSPSettings.pMatrixCoefficients)
        {
            if (distance >= maxDistance)
            {
                usDistanceAttenuation = 10000;
                SetVolume(fCurrentVolume);
            }
            else
            {
                usDistanceAttenuation = 0;
                SetVolume(fCurrentVolume);
                float dopplerFactor = (&DSPSettings.DopplerFactor)[0]; // Q14: subscript form preserves the original load order.
                X3DAUDIO_VECTOR savedPosition = Emitter.Position;
                Emitter.Position.x = effectivePos.x;
                Emitter.Position.y = effectivePos.z;
                Emitter.Position.z = effectivePos.y;
                X3DAudioCalculate(&DAT_145b0d738->X3DInstance, DAT_145b0d740, &Emitter,
                                  X3DAUDIO_CALCULATE_MATRIX | X3DAUDIO_CALCULATE_LPF_DIRECT
                                      | X3DAUDIO_CALCULATE_LPF_REVERB | X3DAUDIO_CALCULATE_REVERB
                                      | X3DAUDIO_CALCULATE_DOPPLER,
                                  &DSPSettings);
                Emitter.Position = savedPosition;

                pSourceVoice->SetOutputMatrix(DAT_145b0d738->QMasteringVoice(bProtected != 0),
                                              DSPSettings.SrcChannelCount, DSPSettings.DstChannelCount,
                                              DSPSettings.pMatrixCoefficients, 0);

                float fReverbSendLevel = pOutputModel->DoGetReverbSendLevel();
                FUN_141af1460(DAT_145b0d738, pSourceVoice, spSource->XA2Format.nChannels,
                              fReverbSendLevel * DSPSettings.ReverbLevel, ucReverbIndex,
                              bProtected != 0);

                float fMonitorVolume;
                if (MonitorsA.iSize > 0)
                    fMonitorVolume = pOutputModel->DoGetAttenuation()->GetVolumeFromDistance(distance);
                else
                    fMonitorVolume = 0.0f;

                for (BSAudioMonitorRequest& rMonitor : MonitorsA)
                {
                    float fSendLevel;
                    if (pOutputModel->DoGetSupportsMonitor(rMonitor.usMonitorID))
                        fSendLevel = fMonitorVolume * rMonitor.fSendLevel;
                    else
                        fSendLevel = 0.0f;

                    // Q14: the source and explicit flag conversion preserve the order of the monitor argument loads.
                    BSXAudio2DataSrc* pSrc = spSource;
                    unsigned int id = rMonitor.usMonitorID;
                    bool protect;
                    if (bProtected)
                        protect = true;
                    else
                        protect = false;
                    DAT_145b0d738->SetMonitorSendOnVoice(pSourceVoice, pSrc->XA2Format.nChannels,
                                                         id, fSendLevel, protect);
                }

                XAUDIO2_FILTER_PARAMETERS filterParametersDirectC = {
                    LowPassFilter, 2.0f * sinf(X3DAUDIO_PI / 6.0f * DSPSettings.LPFDirectCoefficient), 1.0f};
                pSourceVoice->SetOutputFilterParameters(DAT_145b0d738->QMasteringVoice(bProtected != 0),
                                                        &filterParametersDirectC, 0);

                if (pOutputModel && pOutputModel->DoGetUseDoppler() && dopplerFactor != DSPSettings.DopplerFactor)
                    uiStateFlags |= 0x8000;
            }
        }
        else if (Is2DRadiusSound())
        {
            Set2DAttenuation();
        }

        SetVolume(fCurrentVolume);
    }
}
}   // namespace f4m_141afb760
#pragma pop_macro("X3DAUDIO_PI")

// @f4 0x141afbc90
namespace f4m_141afbc90 {
// Largest and smallest frequency ratios passed to the source voice.
extern const float DAT_142c49180;
extern const float DAT_142d02fd0;

// BSGameSound: base frequency of the sound (output model and static modifiers).
float FUN_141aeeec0(void* sound);

// The XAudio2 source voice, declared up to SetFrequencyRatio (IXAudio2SourceVoice slot 26).
class IXAudio2SourceVoice
{
public:
    virtual void GetVoiceDetails(void* details) = 0;
    virtual long SetOutputVoices(const void* sendList) = 0;
    virtual long SetEffectChain(const void* effectChain) = 0;
    virtual long EnableEffect(unsigned int effectIndex, unsigned int operationSet) = 0;
    virtual long DisableEffect(unsigned int effectIndex, unsigned int operationSet) = 0;
    virtual void GetEffectState(unsigned int effectIndex, int* enabled) = 0;
    virtual long SetEffectParameters(unsigned int effectIndex, const void* parameters, unsigned int size, unsigned int operationSet) = 0;
    virtual long GetEffectParameters(unsigned int effectIndex, void* parameters, unsigned int size) = 0;
    virtual long SetFilterParameters(const void* parameters, unsigned int operationSet) = 0;
    virtual void GetFilterParameters(void* parameters) = 0;
    virtual long SetOutputFilterParameters(void* destinationVoice, const void* parameters, unsigned int operationSet) = 0;
    virtual void GetOutputFilterParameters(void* destinationVoice, void* parameters) = 0;
    virtual long SetVolume(float volume, unsigned int operationSet) = 0;
    virtual void GetVolume(float* volume) = 0;
    virtual long SetChannelVolumes(unsigned int channels, const float* volumes, unsigned int operationSet) = 0;
    virtual void GetChannelVolumes(unsigned int channels, float* volumes) = 0;
    virtual long SetOutputMatrix(void* destinationVoice, unsigned int sourceChannels, unsigned int destinationChannels, const float* levelMatrix, unsigned int operationSet) = 0;
    virtual void GetOutputMatrix(void* destinationVoice, unsigned int sourceChannels, unsigned int destinationChannels, float* levelMatrix) = 0;
    virtual void DestroyVoice() = 0;
    virtual long Start(unsigned int flags, unsigned int operationSet) = 0;
    virtual long Stop(unsigned int flags, unsigned int operationSet) = 0;
    virtual long SubmitSourceBuffer(const void* buffer, const void* bufferWMA) = 0;
    virtual long FlushSourceBuffers() = 0;
    virtual long Discontinuity() = 0;
    virtual long ExitLoop(unsigned int operationSet) = 0;
    virtual void GetState(void* voiceState, unsigned int flags) = 0;
    virtual long SetFrequencyRatio(float ratio, unsigned int operationSet) = 0;
};

// Object at +0x78; slot 5 tells whether its doppler/pitch factor applies.
class BSSoundPitchSource
{
public:
    virtual ~BSSoundPitchSource();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual bool IsActive();
};

// src: RTTI (BSXAudio2GameSound vtable slot 14); reasoned name: pushes the frequency ratio to the voice
class BSXAudio2GameSound
{
public:
    virtual void UpdateFrequency();

    uint8_t unk008[0x78 - 0x08];
    BSSoundPitchSource* pitchSource;  // 078
    uint8_t unk080[0xAC - 0x80];
    float frequencyModifier;          // 0AC
    uint8_t unk0B0[0x168 - 0xB0];
    float dopplerFactor;              // 168
    uint8_t unk16C[0x220 - 0x16C];
    IXAudio2SourceVoice* sourceVoice; // 220
};

void BSXAudio2GameSound::UpdateFrequency()
{
    if (sourceVoice)
    {
        float ratio = FUN_141aeeec0(this) * frequencyModifier;
        if (pitchSource && pitchSource->IsActive() && dopplerFactor > 0.0f)
        {
            ratio *= dopplerFactor;
        }
        if (ratio > DAT_142c49180)
        {
            ratio = DAT_142c49180;
        }
        else if (ratio < DAT_142d02fd0)
        {
            ratio = DAT_142d02fd0;
        }
        sourceVoice->SetFrequencyRatio(ratio, 0);
    }
}
}   // namespace f4m_141afbc90
