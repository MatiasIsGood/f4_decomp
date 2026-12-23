// src/f4staging/f4blk_141af0000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x141af3170
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141af3170 {
// src: PC_PDB_2019 0x141af3170 (function name, parameter and local names, array types)
#define BSTARRAY_SPECIAL_MEMBERS

// XAudio2 2.7 layout (DirectX SDK): the game uses the 0x34-byte 2.7 form.
struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS
{
    float WetDryMix;
    int Room, RoomHF;
    float RoomRolloffFactor, DecayTime, DecayHFRatio;
    int Reflections;
    float ReflectionsDelay;
    int Reverb;
    float ReverbDelay, Diffusion, Density, HFReference;
};

// Private copies of the array templates: the shared BSTArray_inst.h does not have these members yet.
namespace AudioArrays
{
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return bLocal ? static_cast<void*>(&kData) : kData.pHeapBuffer; }
    const void* GetData() const { return bLocal ? static_cast<const void*>(&kData) : kData.pHeapBuffer; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->GetData())[index]; }
    const T* begin() const
    {
        if (size == 0)
            return 0;
        return static_cast<const T*>(this->GetData());
    }
    const T* end() const
    {
        if (size == 0)
            return 0;
        return static_cast<const T*>(this->GetData()) + size;
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool SetAllocSize(uint32_t count)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, count, sizeof(T));
    }
    uint32_t AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(data) + index) T(item);
        return index;
    }
};
}

namespace BSAudioMonitor
{
class Request
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint16_t usIndex;       // slot in ActiveMonitorsA (DAT_143842870)
};
}

namespace
{
class MonitorAPO;

struct XAudio2Monitor
{
    MonitorAPO* effect;
    IXAudio2SubmixVoice* voice;
};

struct ReverbEntry
{
    XAUDIO2FX_REVERB_I3DL2_PARAMETERS kUnknownParams00;   // meaning unknown
    XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
    IUnknown* effect;
    IXAudio2SubmixVoice* voice;
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
};

class BSXAudio2Graph : public IXAudio2EngineCallback
{
public:
    void BuildSendList(AudioArrays::BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>& arSendsA,
                       const AudioArrays::BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitors,
                       unsigned char aucDesiredReverb);

    IXAudio2* engine;
    IXAudio2MasteringVoice* masteringVoice;
    ReverbEntry entries[2];
    DWORD channelMask;
    UINT32 channels;
    bool callbacksRegistered;
    bool valid;
    bool monitorEnabled;
};

}

extern AudioArrays::BSTSmallArray<XAudio2Monitor, 8> DAT_143842870;   // ActiveMonitorsA

namespace
{

// Reasoned name: the validity test QMonitorVoice and the game's other monitor users repeat on a slot index.
inline bool QMonitorValid(unsigned int auiIndex)
{
    return DAT_143842870[auiIndex].effect && DAT_143842870[auiIndex].voice;
}

// src: PC_PDB_2019 0x141af4220 (name; body from the kept copy)
inline IXAudio2SubmixVoice* QMonitorVoice(unsigned int auiIndex)
{
    return QMonitorValid(auiIndex) ? DAT_143842870[auiIndex].voice : 0;
}
}

// src: PC_PDB_2019 0x141af3170
void BSXAudio2Graph::BuildSendList(AudioArrays::BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>& arSendsA,
                                   const AudioArrays::BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitors,
                                   unsigned char aucDesiredReverb)
{
    arSendsA.SetAllocSize(arMonitors.size + 2);

    XAUDIO2_SEND_DESCRIPTOR temp;
    temp.Flags = XAUDIO2_SEND_USEFILTER;
    temp.pOutputVoice = masteringVoice;
    arSendsA.Add(temp);

    if (aucDesiredReverb >= 2)
        aucDesiredReverb = 0;
    if (entries[aucDesiredReverb].voice)
    {
        temp.Flags = XAUDIO2_SEND_USEFILTER;
        temp.pOutputVoice = entries[aucDesiredReverb].voice;
        arSendsA.Add(temp);
    }

    if (monitorEnabled)
    {
        temp.Flags = 0;
        for (const BSAudioMonitor::Request* it = arMonitors.begin(), *end = arMonitors.end(); it != end; ++it)
        {
            if (QMonitorValid(it->usIndex))
            {
                temp.pOutputVoice = QMonitorVoice(it->usIndex);
                arSendsA.Add(temp);
            }
        }
    }
}
}   // namespace f4m_141af3170
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
