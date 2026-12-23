// src/f4staging/f4blk_141af0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTEventSink.h"

// @f4 0x141afb020
namespace f4m_141afb020 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

class ScopedAudioMemoryContext {
    unsigned previous;
public:
    ScopedAudioMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x2f; }
    ~ScopedAudioMemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSResource {
struct ID { unsigned file, extension, directory; };
}

class BSXAudio2DataSrc {
public:
    BSXAudio2DataSrc();
    virtual ~BSXAudio2DataSrc();
    bool DoStartAsyncOpen(const BSResource::ID& id);
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddRef() { _InterlockedIncrement(&refCount); }
    void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
private:
    long refCount;
    char data[0xe0 - 0xc];
};

class BSGameSound {
public:
    virtual bool StartAsyncOpen();
protected:
    bool OpenResult(bool success);
    char pad08[0x40];
    BSResource::ID resourceID;
    char pad54[0x14];
    BSXAudio2DataSrc* source;
    char pad70[0x28];
    volatile unsigned state;
    enum { Opening = 1, Async = 2 };
};

class BSXAudio2GameSound : public BSGameSound {
public:
    virtual bool StartAsyncOpen();
};

// src: PC_PDB_2019 0x141afb020
bool BSXAudio2GameSound::StartAsyncOpen()
{
    ScopedAudioMemoryContext context;
    BSXAudio2DataSrc* created = new BSXAudio2DataSrc;
    BSXAudio2DataSrc* previous = source;
    if (created != previous) {
        if (created) created->AddRef();
        source = created;
        if (previous) previous->Release();
    }
    if (source && source->DoStartAsyncOpen(resourceID)) {
        // Q14: Update both bits in a snapshot, then publish the state once.
        unsigned next = state;
        next |= Opening;
        next |= Async;
        state = next;
        return true;
    }
    OpenResult(false);
    return false;
}
}   // namespace f4m_141afb020

// @f4 0x141afb1f0
namespace f4m_141afb1f0 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Entry{virtual void Destroy(unsigned);long count;Entry* FUN_141af5b10();bool FUN_141af6b90(void*);};
struct Loader{virtual void Slot0();virtual int Load(void*,void**);};struct Manager{char fields[0x1d8];Loader* loader;};Manager* FUN_141ac9a70();
struct Object{char fields[0x48];char path[0x20];Entry* entry;void FUN_141aeeaf0(bool);void FUN_141afb1f0();};
void Object::FUN_141afb1f0(){Context context(0x2f);bool success=false;void* resource=0;Manager* manager=FUN_141ac9a70();if(manager->loader&&manager->loader->Load(path,&resource)==0){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Entry* created=0;Entry* memory=(Entry*)DAT_1438cc980.FUN_141b0efd0(0xe0,0,false);if(memory)created=memory->FUN_141af5b10();Entry* old=entry;if(created!=old){if(created)_InterlockedIncrement(&created->count);entry=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}success=entry->FUN_141af6b90(resource);}FUN_141aeeaf0(success);}
}   // namespace f4m_141afb1f0

// @f4 0x141afb310
namespace f4m_141afb310 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct IXAudio2SourceVoice;
struct IXAudio2VoiceCallback {
  virtual void OnVoiceProcessingPassStart(unsigned) = 0;
};

struct BSXAudio2StreamEvent;
struct tWAVEFORMATEX {
  unsigned short wFormatTag, nChannels;
};

struct WaveData {
  char header[12];
  unsigned uiFlags;
  char resource[16];
  tWAVEFORMATEX Format;
  bool IsStreaming() const { return (uiFlags >> 25) & 1; }
};

class BSXAudio2StreamState {};

class BSXAudio2DataSrc : public BSXAudio2StreamState {
public:
  // Allocation can return null. Construction runs only on success.
  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  char streamData[0x98];
  BSXAudio2DataSrc(WaveData *source, bool useLoop);
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> {
public:
  BSXAudio2StreamState *pPtr;
  const BSTSmartPointer &operator=(BSXAudio2StreamState *);
};

struct MatrixCoefficient {
  float value;
  static void *operator new[](size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
#pragma pack(push, 1)
struct X3DAUDIO_DSP_SETTINGS {
  MatrixCoefficient *pMatrixCoefficients;
  float *pDelayTimes;
  unsigned SrcChannelCount, DstChannelCount;
  char settings[32];
};

struct X3DAUDIO_EMITTER {
  char orientation[64];
  unsigned ChannelCount;
  char channelData[60];
};
#pragma pack(pop)
class BSXAudio2Audio {
public:
  char outputState[16];
  unsigned uiChannelCount;
};
extern BSXAudio2Audio *DAT_145b0d738;
// The monitor array is passed by address in the third argument.
extern IXAudio2SourceVoice *FUN_141af1380(BSXAudio2Audio *, const tWAVEFORMATEX *, const void *,
                                          IXAudio2VoiceCallback *, bool, unsigned char, bool);
extern void FUN_141af7620(BSXAudio2StreamState *, BSTEventSink<BSXAudio2StreamEvent> *);
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned int GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  virtual bool HandleExternalOpen();
  virtual bool Prepare();
  virtual void Copy(BSGameSound *, bool);
  virtual void UpdateEmitterPosition();
  virtual bool Update();
  virtual void DoApplyFrequency();
  virtual void Seek(unsigned int);
  virtual void WaitForSyncedSeek();
  virtual void SeekForClone(BSGameSound const &);
  virtual void PlayImpl();
  virtual void PauseImpl();
  virtual void StopImpl(bool);
  virtual void StartSyncedPlaybackImpl(BSGameSound &);
  virtual void StopSyncedPlaybackImpl(BSGameSound &);
  virtual void SetVolumeImpl();
  virtual void RecalcAttenuationCurveImpl();
  virtual void DoApplyEffectChain();
  char MonitorsA[0x28];
  char positionData[0x68 - 0x30];
  WaveData *spSource;
  char categoryData[0x94 - 0x70];
  unsigned uiSoundTypeFlags, uiStateFlags;
  char volumeData[0xc0 - 0x9c];
  unsigned char ucReverbIndex;

protected:
  bool OpenResult(bool);
  bool ShouldLoop() const {
    return (uiSoundTypeFlags & (1u << 11)) || (uiSoundTypeFlags & (1u << 13)) ||
           (uiSoundTypeFlags & (1u << 12));
  }
};

class BSXAudio2GameSound : public BSGameSound,
                           public IXAudio2VoiceCallback,
                           public BSTEventSink<BSXAudio2StreamEvent> {
public:
  char Curve[12];
  char pCurvePointsA[96];
  X3DAUDIO_DSP_SETTINGS DSPSettings;
  X3DAUDIO_EMITTER Emitter;
  char Cone[0x220 - 0x1fc];
  IXAudio2SourceVoice *pSourceVoice;
  BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState;
  virtual bool Prepare();
};

// src: PC_PDB_2019 0x141afb310
bool BSXAudio2GameSound::Prepare() {
  MemoryContext scope(47);
  DSPSettings.SrcChannelCount = spSource->Format.nChannels;
  DSPSettings.DstChannelCount = DAT_145b0d738->uiChannelCount;
  DSPSettings.pMatrixCoefficients =
      new MatrixCoefficient[DSPSettings.SrcChannelCount * DSPSettings.DstChannelCount];
  Emitter.ChannelCount = DSPSettings.SrcChannelCount;

  const tWAVEFORMATEX *format = &spSource->Format;
  const unsigned &soundFlags = uiSoundTypeFlags;
  IXAudio2VoiceCallback *callback = spSource->IsStreaming() ? this : 0;
  pSourceVoice = FUN_141af1380(DAT_145b0d738, format, MonitorsA, callback, ((soundFlags >> 5) & 1) != 0,
                               ucReverbIndex, ((soundFlags >> 15) & 1) != 0);
  if (!pSourceVoice) {
    OpenResult(false);
    return false;
  }

  if (spSource->IsStreaming() && !spStreamState.pPtr) {
    spStreamState = new BSXAudio2DataSrc(spSource, ShouldLoop());
    FUN_141af7620(spStreamState.pPtr, this);
    uiStateFlags |= 0x40000;
  }

  OutputModelChangedImpl();
  DoApplyEffectChain();
  uiStateFlags |= 0x10;
  return true;
}
}   // namespace f4m_141afb310
