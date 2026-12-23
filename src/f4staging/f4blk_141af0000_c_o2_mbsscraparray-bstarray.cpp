// src/f4staging/f4blk_141af0000_c_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x141afcd90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141afcd90 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  struct iterator {
    T *pos;
    explicit iterator(T *p) : pos(p) {}
    T &operator*() const { return *pos; }
    bool operator!=(const iterator &rhs) const { return pos != rhs.pos; }
    iterator &operator++() {
      ++pos;
      return *this;
    }
  };
  iterator begin() { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class BSXAudio2DataSrc {
public:
  struct StreamPacket {
    unsigned uiReferences, uiSize, uiOffset;
  };
  char resource[12];
  unsigned uiFlags;
  bool IsStreaming() const { return (uiFlags >> 25) & 1; }
  void AlignForFormat(unsigned &, bool) const throw();
  unsigned GetTotalSamples() const throw();
  unsigned GetDataOffsetForSample(unsigned) const throw();
  unsigned GetSampleIndexForDataOffset(unsigned) const throw();
};
struct BSXAudio2StreamEvent;
template <class T> struct BSTEventSink {
  virtual ~BSTEventSink();
};
struct IXAudio2VoiceCallback {
  virtual void OnVoiceProcessingPassStart(unsigned) = 0;
};
class BSXAudio2StreamState {
public:
  void GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket *> &) const
      throw();
};
extern void FUN_141af7620(BSXAudio2StreamState *,
                          BSTEventSink<BSXAudio2StreamEvent> *) throw();
struct XAUDIO2_BUFFER;
struct XAUDIO2_BUFFER_WMA;
struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails(void *) = 0;
  virtual long __stdcall SetOutputVoices(const void *) = 0;
  virtual long __stdcall SetEffectChain(const void *) = 0;
  virtual long __stdcall EnableEffect(unsigned, unsigned) = 0;
  virtual long __stdcall DisableEffect(unsigned, unsigned) = 0;
  virtual void __stdcall GetEffectState(unsigned, int *) = 0;
  virtual long __stdcall SetEffectParameters(unsigned, const void *, unsigned,
                                             unsigned) = 0;
  virtual long __stdcall GetEffectParameters(unsigned, void *, unsigned) = 0;
  virtual long __stdcall SetFilterParameters(const void *, unsigned) = 0;
  virtual void __stdcall GetFilterParameters(void *) = 0;
  virtual long __stdcall SetOutputFilterParameters(void *, const void *,
                                                   unsigned) = 0;
  virtual void __stdcall GetOutputFilterParameters(void *, void *) = 0;
  virtual long __stdcall SetVolume(float, unsigned) = 0;
  virtual void __stdcall GetVolume(float *) = 0;
  virtual long __stdcall SetChannelVolumes(unsigned, const float *,
                                           unsigned) = 0;
  virtual void __stdcall GetChannelVolumes(unsigned, float *) = 0;
  virtual long __stdcall SetOutputMatrix(void *, unsigned, unsigned,
                                         const float *, unsigned) = 0;
  virtual void __stdcall GetOutputMatrix(void *, unsigned, unsigned,
                                         float *) = 0;
  virtual void __stdcall DestroyVoice() = 0;
  virtual long __stdcall Start(unsigned, unsigned) = 0;
  virtual long __stdcall Stop(unsigned, unsigned) = 0;
  virtual long __stdcall
  SubmitSourceBuffer(const XAUDIO2_BUFFER *pBuffer,
                     const XAUDIO2_BUFFER_WMA *pBufferWMA) = 0;
  virtual long FlushSourceBuffers() = 0;
};

class BSGameSound {
public:
  virtual void OutputModelChangedImpl() throw();
  virtual ~BSGameSound() throw();
  virtual bool IsSeeking() const throw();
  virtual unsigned int GetCurrentPlaybackPosition() const throw();
  virtual bool PriorityTest(BSGameSound *) const throw();
  virtual bool SyncOpen() throw();
  virtual bool StartAsyncOpen() throw();
  virtual bool TestAsyncOpenReady() throw();
  virtual bool FinishAsyncOpen() throw();
  virtual bool HandleExternalOpen() throw();
  virtual bool Prepare() throw();
  virtual void Copy(BSGameSound *, bool) throw();
  virtual void UpdateEmitterPosition() throw();
  virtual bool Update() throw();
  virtual void DoApplyFrequency() throw();
  virtual void Seek(unsigned int) throw();
  virtual void WaitForSyncedSeek() throw();
  virtual void SeekForClone(BSGameSound const &) throw();
  virtual void PlayImpl() throw();
  virtual void PauseImpl() throw();
  virtual void StopImpl(bool) throw();
  virtual void StartSyncedPlaybackImpl(BSGameSound &) throw();
  virtual void StopSyncedPlaybackImpl(BSGameSound &) throw();
  virtual void SetVolumeImpl() throw();
  virtual void RecalcAttenuationCurveImpl() throw();
  virtual void DoApplyEffectChain() throw();
  char MonitorsA[0x28];
  char positionData[0x68 - 0x30];
  BSXAudio2DataSrc *spSource;
  char categoryData[0x94 - 0x70];
  unsigned uiSoundTypeFlags, uiStateFlags;
  char volumeData[0xc0 - 0x9c];
  unsigned char ucReverbIndex;
  bool OpenResult(bool) throw();
  bool HasTypeFlag(unsigned bit) const {
    return ((uiSoundTypeFlags >> bit) & 1) != 0;
  }
};
class BSXAudio2GameSound : public BSGameSound,
                           public IXAudio2VoiceCallback,
                           public BSTEventSink<BSXAudio2StreamEvent> {
  char spatialAudioData[0x220 - 0xd8];
  IXAudio2SourceVoice *pSourceVoice;
  BSXAudio2StreamState *spStreamState;
  unsigned __int64 uiLastPositionUpdate;
  int iNetSamplesAtStart, iSeekSampleOffset;
  virtual void StartSyncedPlaybackImpl(BSGameSound &) throw();

public:
  unsigned GetCurrentPlaybackSamples() const throw();

private:
  void SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket &) throw();
  void InitialSubmit() throw();
  long StartXAudio2Voice(unsigned) throw();
  void SetState(unsigned bit, bool enabled) {
    const unsigned mask = 1u << bit;
    uiStateFlags = enabled ? uiStateFlags | mask : uiStateFlags & ~mask;
  }
  bool HasStateFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
};
// src: PC_PDB_2019 0x141afcd90
void BSXAudio2GameSound::StartSyncedPlaybackImpl(
    BSGameSound &arBossSound) throw() {
  unsigned uibossPlaybackSamples =
      static_cast<BSXAudio2GameSound &>(arBossSound)
          .GetCurrentPlaybackSamples();
  spSource->AlignForFormat(uibossPlaybackSamples, false);
  unsigned totalSamples = spSource->GetTotalSamples();
  if (totalSamples > 11000 && uibossPlaybackSamples < totalSamples - 11000) {
    iSeekSampleOffset = uibossPlaybackSamples;
    if (spSource->IsStreaming()) {
      bool submit = false;
      unsigned offset = spSource->GetDataOffsetForSample(uibossPlaybackSamples);
      BSScrapArray<BSXAudio2DataSrc::StreamPacket *> activePacketA;
      spStreamState->GetActivePackets(activePacketA);
      if (!activePacketA.empty() && offset < activePacketA[0]->uiOffset) {
        uibossPlaybackSamples =
            spSource->GetSampleIndexForDataOffset(activePacketA[0]->uiOffset);
        spSource->AlignForFormat(uibossPlaybackSamples, false);
        iSeekSampleOffset = uibossPlaybackSamples;
        offset = spSource->GetDataOffsetForSample(uibossPlaybackSamples);
        submit = true;
      }
      for (auto packet : activePacketA) {
        submit = submit || (offset >= packet->uiOffset &&
                            offset < packet->uiOffset + packet->uiSize);
        if (submit)
          SubmitStreamPacket(*packet);
      }
      FUN_141af7620(spStreamState, this);
    } else {
      if (HasStateFlag(7) || HasStateFlag(9)) {
        pSourceVoice->Stop(0, 0);
        pSourceVoice->FlushSourceBuffers();
      }
      InitialSubmit();
      StartXAudio2Voice(uibossPlaybackSamples);
    }
    SetState(7, true);
    SetState(9, false);
  } else {
    SetState(7, false);
    SetState(10, true);
  }
}
}   // namespace f4m_141afcd90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
