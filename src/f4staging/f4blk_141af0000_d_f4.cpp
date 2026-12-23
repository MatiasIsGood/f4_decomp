// src/f4staging/f4blk_141af0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141afd0b0
namespace f4m_141afd0b0 {
struct IXAudio2MasteringVoice;
struct IXAudio2Voice;

struct IXAudio2SourceVoice
{
    virtual void GetVoiceDetails(void* apDetails);
    virtual long SetOutputVoices(const void* apSendList);
    virtual long SetEffectChain(const void* apEffectChain);
    virtual long EnableEffect(uint32_t auiEffectIndex, uint32_t auiOperationSet);
    virtual long DisableEffect(uint32_t auiEffectIndex, uint32_t auiOperationSet);
    virtual void GetEffectState(uint32_t auiEffectIndex, int* apEnabled);
    virtual long SetEffectParameters(uint32_t auiEffectIndex, const void* apParameters, uint32_t auiParametersByteSize, uint32_t auiOperationSet);
    virtual long GetEffectParameters(uint32_t auiEffectIndex, void* apParameters, uint32_t auiParametersByteSize);
    virtual long SetFilterParameters(const void* apParameters, uint32_t auiOperationSet);
    virtual void GetFilterParameters(void* apParameters);
    virtual long SetOutputFilterParameters(IXAudio2Voice* apDestinationVoice, const void* apParameters, uint32_t auiOperationSet);
    virtual void GetOutputFilterParameters(IXAudio2Voice* apDestinationVoice, void* apParameters);
    virtual long SetVolume(float afVolume, uint32_t auiOperationSet);
    virtual void GetVolume(float* apVolume);
    virtual long SetChannelVolumes(uint32_t auiChannels, const float* apVolumes, uint32_t auiOperationSet);
    virtual void GetChannelVolumes(uint32_t auiChannels, float* apVolumes);
    virtual long SetOutputMatrix(IXAudio2MasteringVoice* apDestinationVoice, uint32_t auiSourceChannels, uint32_t auiDestinationChannels, const float* apLevelMatrix, uint32_t auiOperationSet);
};

class BSXAudio2Audio
{
public:
    IXAudio2MasteringVoice* QMasteringVoice(bool abNoFilter) const;
    uint32_t QChannelMask() const;
    void FUN_141af1460(IXAudio2SourceVoice* apVoice, uint16_t auiChannels, float afLevel, uint8_t aucReverb, bool abNoFilter);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, uint32_t auiChannels, uint32_t auiMonitor, float afLevel, bool abNoFilter);
};

extern BSXAudio2Audio* DAT_145b0d738;
extern float* DAT_145b0d710;
extern float* DAT_145b0d718;

struct BSSpeakerPosition
{
    float fData[8];
};

void FUN_141afdc60(const BSSpeakerPosition& arPosition, uint32_t auiChannelMask, float* apLevels);

class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual bool ReservedSlot01();
    virtual bool QUsesSpatialization() const;
    virtual void GetSpeakerPosition(uint32_t auiChannels, uint32_t auiChannel, BSSpeakerPosition& arPosition) const;
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual float QReverbLevel() const;
    virtual bool QHasMonitor(uint32_t auiMonitor) const;
};

namespace BSAudioMonitor
{
    struct Request
    {
        float fLevel;
        uint16_t usID;
        uint16_t usPad;
    };
}

template <class T, int N>
class BSTSmallArray
{
public:
    uint32_t uiCapacity;
    uint32_t uiPad04;
    union
    {
        T* pHeap;
        T Local[N];
    };
    uint32_t uiSize;

    T* GetData() { return (uiCapacity & 0x80000000) ? Local : pHeap; }
    T* begin() { return !uiSize ? 0 : GetData(); }
    T* end() { return !uiSize ? 0 : GetData() + uiSize; }
};

struct tWAVEFORMATEX
{
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};

struct WaveData
{
    void* pVTable;
    uint32_t uiRefCount;
    uint32_t uiStateFlags;
    uint8_t pad10[0x10];
    tWAVEFORMATEX Format;
};

class BSGameSound
{
public:
    virtual ~BSGameSound();

    void SetVolume(float afVolume);
    bool QNoFilter() const { return ((uiSoundTypeFlags >> 15) & 1) != 0; }

    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    float vBeamEnd[3];
    float BackupPosition[3];
    uint32_t File[4];
    void* QueuedMessages[2];
    WaveData* pSource;
    const void* pCategory;
    BSISoundOutputModel* pOutputModel;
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

struct IXAudio2VoiceCallback
{
    void* pVTable;
};

struct BSXAudio2StreamEvent;

template <class T>
struct BSTEventSink
{
    void* pVTable;
};

struct X3DAUDIO_DISTANCE_CURVE_POINT
{
    float Distance;
    float DSPSetting;
};

#pragma pack(push, 1)
struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    uint32_t SrcChannelCount;
    uint32_t DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};
#pragma pack(pop)

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
private:
    virtual void OutputModelChangedImpl();

public:
    uint32_t Curve[3];
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    uint8_t Emitter[0x80];
    uint8_t Cone[0x24];
    IXAudio2SourceVoice* pSourceVoice;
    void* spStreamState;
};

// src: PC_PDB_2019 0x141afd0b0
void BSXAudio2GameSound::OutputModelChangedImpl()
{
    if (!pSourceVoice)
        return;

    if (pOutputModel && pOutputModel->QUsesSpatialization())
    {
        MemoryManager::AutoScrapBuffer buffer(DSPSettings.DstChannelCount * sizeof(float), 8);
        float* pLevels = (float*)buffer.pPtr;
        for (uint32_t i = 0; i < DSPSettings.SrcChannelCount; ++i)
        {
            BSSpeakerPosition position;
            pOutputModel->GetSpeakerPosition(DSPSettings.SrcChannelCount, i, position);
            FUN_141afdc60(position, DAT_145b0d738->QChannelMask(), pLevels);
            for (uint32_t j = 0; j < DSPSettings.DstChannelCount; ++j)
                DSPSettings.pMatrixCoefficients[DSPSettings.SrcChannelCount * j + i] = pLevels[j];
        }
        pSourceVoice->SetOutputMatrix(DAT_145b0d738->QMasteringVoice(QNoFilter()), DSPSettings.SrcChannelCount,
            DSPSettings.DstChannelCount, DSPSettings.pMatrixCoefficients, 0);
    }
    else
    {
        pSourceVoice->SetOutputMatrix(DAT_145b0d738->QMasteringVoice(QNoFilter()), DSPSettings.SrcChannelCount,
            DSPSettings.DstChannelCount, DSPSettings.SrcChannelCount == 2 ? DAT_145b0d718 : DAT_145b0d710, 0);
    }

    if (pOutputModel)
    {
        float levelA = pOutputModel->QReverbLevel();
        DAT_145b0d738->FUN_141af1460(pSourceVoice, pSource->Format.nChannels, levelA, ucReverbIndex, QNoFilter());
        for (BSAudioMonitor::Request* it = MonitorsA.begin(), *e = MonitorsA.end(); it != e; ++it)
        {
            uint32_t uiID = it->usID;
            DAT_145b0d738->SetMonitorSendOnVoice(pSourceVoice, DSPSettings.SrcChannelCount, uiID,
                pOutputModel->QHasMonitor(uiID) ? it->fLevel : 0.0f, QNoFilter());
        }
    }

    SetVolume(fCurrentVolume);
}
}   // namespace f4m_141afd0b0

// @f4 0x141afd390
namespace f4m_141afd390 {
class ScrapHeap;

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

private:
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

public:
    struct Iterator {
        T* item;
        Page* page;

        Iterator(T* item, Page* page) : item(item), page(page) {}

        void operator++()
        {
            ++item;
            if (item >= page->items + PageSize) {
                page = page->next;
                if (page) {
                    item = page->items;
                }
            }
        }

        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }
        const T& operator*() const { return *item; }
    };

    BSTObjectArena() : head(nullptr), insertLink(&head), tail(nullptr), spare(nullptr),
                       writeCursor(nullptr), readCursor(nullptr), count(0)
    {}
    ~BSTObjectArena();

    Iterator end() const
    {
        T* item = writeCursor;
        if (tail && item >= tail->items + PageSize && tail->next) {
            item = tail->next->items;
        }
        return Iterator(item, nullptr);
    }

    Iterator begin() const
    {
        return readCursor == writeCursor ? end() : Iterator(head ? readCursor : nullptr, head);
    }

    uint32_t size() const { return count; }

private:
    Page* head;
    Page** insertLink;
    Page* tail;
    Page* spare;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

class BSISoundOutputModel {
public:
    struct BSAttenuationCurvePoint {
        float distance;
        float gain;
    };

    typedef BSTObjectArena<BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32> AttenuationCurve;

    struct BSIAttenuationCharacteristics {
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const = 0;
        virtual void GetAttenuationCurve(AttenuationCurve& curve) const = 0;
    };

    virtual ~BSISoundOutputModel();
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetAttenuatesInMenu() const = 0;
    virtual bool DoGetUsesSubmix() const = 0;
    virtual bool HasAttenuation() const = 0;
    virtual bool DoGetUsesReverb() const = 0;
    virtual bool DoGetUsesSpeakerBias() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual bool DoGetUsesHRTF() const = 0;
    virtual const BSIAttenuationCharacteristics* GetAttenuationCharacteristics() const = 0;
};

class BSGameSound {
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual void UpdateSourceData();
    virtual bool IsReady() const;
    virtual void Unload();
    virtual void Init();
    virtual bool StartAsyncOpen();
    virtual bool IsLoading() const;
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void Copy(BSGameSound* sound, bool copyPlayback);
    virtual void UpdateEmitterPosition();

protected:
    unsigned char soundData[0x70];
    const BSISoundOutputModel* outputModel;
    unsigned char channelData[0x58];
    BSISoundOutputModel::BSAttenuationCurvePoint* attenuationCurve;
    uint32_t attenuationPointCount;
};

class BSXAudio2GameSound : public BSGameSound {
private:
    virtual void RecalcAttenuationCurveImpl();
    unsigned char emitterData[0x10c];
    float maxAttenuationDistance;
};

// src: PC_PDB_2019 0x141afd390
void BSXAudio2GameSound::RecalcAttenuationCurveImpl()
{
    if (outputModel && outputModel->HasAttenuation()) {
        const BSISoundOutputModel::BSIAttenuationCharacteristics* attenuation =
            outputModel->GetAttenuationCharacteristics();
        BSISoundOutputModel::AttenuationCurve points;
        attenuation->GetAttenuationCurve(points);
        const float maxDistance = attenuation->GetMaxDistance();
        maxAttenuationDistance = maxDistance;
        attenuationPointCount = points.size();

        uint32_t index = 0;
        for (const auto& point : points) {
            float distance = point.distance * (1.0f / maxDistance);
            if (distance > 0.0f) {
                if (distance >= 1.0f) {
                    distance = 1.0f;
                }
            } else {
                distance = 0.0f;
            }
            attenuationCurve[index].distance = distance;
            attenuationCurve[index].gain = point.gain;
            ++index;
        }

        UpdateEmitterPosition();
    }
}
}   // namespace f4m_141afd390

// @f4 0x141afd550
namespace f4m_141afd550 {
struct IUnknown {
  virtual long QueryInterface(const void *, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct XAUDIO2_EFFECT_DESCRIPTOR {
  IUnknown *pEffect;
  int InitialState;
  unsigned OutputChannels;
};
struct XAUDIO2_EFFECT_CHAIN {
  unsigned EffectCount;
  unsigned char pEffectDescriptors[sizeof(XAUDIO2_EFFECT_DESCRIPTOR *)];
  XAUDIO2_EFFECT_CHAIN(unsigned count, XAUDIO2_EFFECT_DESCRIPTOR *effects)
      : EffectCount(count) {
    memcpy(pEffectDescriptors, &effects, sizeof(effects));
  }
};
static_assert(sizeof(XAUDIO2_EFFECT_CHAIN) == 12, "XAudio2 chain layout");
struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails(void *) = 0;
  virtual long SetOutputVoices(const void *) = 0;
  virtual long __stdcall SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
};

struct QueueAllocator {
  void *heap;
  void FUN_141b13830();
  QueueAllocator() { FUN_141b13830(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct EffectQueue : ChunkQueue<IUnknown *> {
  void FUN_141aff7a0();
  ~EffectQueue() { FUN_141aff7a0(); }
};
struct BSIAudioEffect;
struct EffectCollector {
  EffectQueue &queue;
};
struct EffectVisitor {
  struct Methods {
    bool (*visit)(EffectVisitor *, const BSIAudioEffect &);
  };
  const Methods *methods;
  const EffectCollector *const &collector;
};
extern const EffectVisitor::Methods DAT_142e0a068;
struct BSIAudioEffectChain {
  virtual void destroy() = 0;
  virtual void queryType() = 0;
  virtual void countEffects() = 0;
  virtual void visitEffects(EffectVisitor &) const = 0;
};
struct ScrapBuffer {
  XAUDIO2_EFFECT_DESCRIPTOR *data;
  void FUN_141b0ecc0(size_t, unsigned);
  void FUN_141b0ed40();
  ScrapBuffer(size_t bytes, unsigned align) { FUN_141b0ecc0(bytes, align); }
  ~ScrapBuffer() { FUN_141b0ed40(); }
};
struct BSAudioDataSrcBase {
  char metadata[0x22];
  unsigned short channels;
};
struct BSGameSound {
  virtual void DoApplyEffectChain() = 0;
  char soundData[0x60];
  BSAudioDataSrcBase *spSource;
  void *pCategory, *pOutputModel;
  const BSIAudioEffectChain *pEffectChain;
};
class BSXAudio2GameSound : public BSGameSound {
  char mixerState[0x220 - sizeof(BSGameSound)];
  IXAudio2SourceVoice *pSourceVoice;
  virtual void DoApplyEffectChain();
};
// src: PC_PDB_2019 0x141afd550
void BSXAudio2GameSound::DoApplyEffectChain() {
  if (!pSourceVoice)
    return;
  if (!pEffectChain) {
    pSourceVoice->SetEffectChain(0);
  } else {
    EffectQueue effectA;
    {
      EffectCollector collect = {effectA};
      const EffectCollector *reference = &collect;
      EffectVisitor visitor = {&DAT_142e0a068, reference};
      pEffectChain->visitEffects(visitor);
    }
    if (effectA.count) {
      unsigned channels = spSource->channels;
      ScrapBuffer buf(effectA.count * sizeof(XAUDIO2_EFFECT_DESCRIPTOR), 8);
      XAUDIO2_EFFECT_DESCRIPTOR *effects = buf.data;
      unsigned count = 0;
      for (IUnknown *effect : effectA) {
        effects[count].pEffect = effect;
        effects[count].InitialState = true;
        effects[count].OutputChannels = channels;
        ++count;
      }
      XAUDIO2_EFFECT_CHAIN xa2EffectChain(count, effects);
      pSourceVoice->SetEffectChain(&xa2EffectChain);
      for (IUnknown *effect : effectA)
        effect->Release();
    }
  }
}
}   // namespace f4m_141afd550
