// src/f4staging/f4blk_141af0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141af40f0
namespace f4m_141af40f0 {
// The input/output buffer description of an audio processing object.
struct ProcessBuffer
{
    const float* buffer;
    uint32_t flags;
    uint32_t validFrameCount;
};

// src: RTTI (MonitorAPO, an audio processing object; slot 10 of its vtable is Process)
struct MonitorAPO
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    int32_t unk24;
    int32_t unk28;
    int32_t unk2C;
    uint32_t channelCount;
    float peak;
    float decay;

    void FUN_141af40f0(uint32_t inputCount, const ProcessBuffer* inputs, uint32_t outputCount, ProcessBuffer* outputs,
                       int32_t enabled);
};

// Tracks the peak magnitude of the valid input samples; the stored peak falls off
// by the decay factor and drops to zero once it is under 0.001.
void MonitorAPO::FUN_141af40f0(uint32_t inputCount, const ProcessBuffer* inputs, uint32_t outputCount,
                               ProcessBuffer* outputs, int32_t enabled)
{
    float current = 0.0f;
    if (enabled && inputCount && inputs && inputs->flags == 1)
    {
        const float* samples = inputs->buffer;
        uint32_t sampleCount = inputs->validFrameCount * channelCount;
        for (uint32_t i = 0; i < sampleCount; ++i)
        {
            float magnitude = fabsf(*samples);
            current = current > magnitude ? current : magnitude;
            ++samples;
        }
    }
    float decayed = decay * peak;
    if (!(decayed >= 0.001f))
        decayed = 0.0f;
    peak = current > decayed ? current : decayed;
}
}   // namespace f4m_141af40f0

// @f4 0x141af4560
namespace f4m_141af4560 {
// src: PC_PDB_2019 0x141af4560

struct XAUDIO2FX_REVERB_PARAMETERS {
	float WetDryMix;
	unsigned int ReflectionsDelay;
	unsigned char ReverbDelay;
	unsigned char RearDelay;
	unsigned char PositionLeft;
	unsigned char PositionRight;
	unsigned char PositionMatrixLeft;
	unsigned char PositionMatrixRight;
	unsigned char EarlyDiffusion;
	unsigned char LateDiffusion;
	unsigned char LowEQGain;
	unsigned char LowEQCutoff;
	unsigned char HighEQGain;
	unsigned char HighEQCutoff;
	float RoomFilterFreq;
	float RoomFilterMain;
	float RoomFilterHF;
	float ReflectionsGain;
	float ReverbGain;
	float DecayTime;
	float Density;
	float RoomSize;
	int DisableLateField;
};

struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS {
	float WetDryMix;
	int Room;
	int RoomHF;
	float RoomRolloffFactor;
	float DecayTime;
	float DecayHFRatio;
	int Reflections;
	float ReflectionsDelay;
	int Reverb;
	float ReverbDelay;
	float Diffusion;
	float Density;
	float HFReference;
};

void ReverbConvertI3DL2ToNative(const XAUDIO2FX_REVERB_I3DL2_PARAMETERS* pI3DL2, XAUDIO2FX_REVERB_PARAMETERS* pNative)
{
	float reflectionsDelay;
	float reverbDelay;

	pNative->RearDelay = 5;
	pNative->PositionLeft = 6;
	pNative->PositionRight = 6;
	pNative->PositionMatrixLeft = 27;
	pNative->PositionMatrixRight = 27;
	pNative->RoomSize = 100.0f;
	pNative->LowEQCutoff = 4;
	pNative->HighEQCutoff = 6;

	pNative->RoomFilterMain = (float)pI3DL2->Room / 100.0f;
	pNative->RoomFilterHF = (float)pI3DL2->RoomHF / 100.0f;

	if (pI3DL2->DecayHFRatio >= 1.0f) {
		int index = (int)(-4.0f * log10f(pI3DL2->DecayHFRatio));
		if (index < -8)
			index = -8;
		pNative->LowEQGain = (unsigned char)((index < 0) ? index + 8 : 8);
		pNative->HighEQGain = 8;
		pNative->DecayTime = pI3DL2->DecayTime * pI3DL2->DecayHFRatio;
	} else {
		int index = (int)(4.0f * log10f(pI3DL2->DecayHFRatio));
		if (index < -8)
			index = -8;
		pNative->LowEQGain = 8;
		pNative->HighEQGain = (unsigned char)((index < 0) ? index + 8 : 8);
		pNative->DecayTime = pI3DL2->DecayTime;
	}

	reflectionsDelay = pI3DL2->ReflectionsDelay * 1000.0f;
	if (reflectionsDelay >= 300.0f)
		reflectionsDelay = 299.0f;
	else if (reflectionsDelay <= 1.0f)
		reflectionsDelay = 1.0f;
	pNative->ReflectionsDelay = (unsigned int)reflectionsDelay;

	reverbDelay = pI3DL2->ReverbDelay * 1000.0f;
	if (reverbDelay >= 85.0f)
		reverbDelay = 84.0f;
	pNative->ReverbDelay = (unsigned char)reverbDelay;

	pNative->ReflectionsGain = (float)pI3DL2->Reflections / 100.0f;
	pNative->ReverbGain = (float)pI3DL2->Reverb / 100.0f;
	pNative->EarlyDiffusion = (unsigned char)(15.0f * pI3DL2->Diffusion / 100.0f);
	pNative->LateDiffusion = pNative->EarlyDiffusion;
	pNative->Density = pI3DL2->Density;
	pNative->RoomFilterFreq = pI3DL2->HFReference;
	pNative->WetDryMix = pI3DL2->WetDryMix;
}
}   // namespace f4m_141af4560
