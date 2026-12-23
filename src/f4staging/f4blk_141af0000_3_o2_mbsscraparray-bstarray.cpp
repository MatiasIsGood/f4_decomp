// src/f4staging/f4blk_141af0000_3_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x141af3ed0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141af3ed0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct IXAudio2SourceVoice;
struct IXAudio2Voice;

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR {
  unsigned Flags;
  IXAudio2Voice *pOutputVoice;
};
struct XAUDIO2_VOICE_SENDS {
  unsigned SendCount;
  XAUDIO2_SEND_DESCRIPTOR *pSends;
};
#pragma pack(pop)

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void Resize(unsigned count) {
    size = 0;
    if (InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T))) {
      if (count)
        size = count;
    }
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class BSAudioMonitor {
public:
  class Request {
  public:
    float fSendLevel;
    unsigned short usMonitorID;
    unsigned short flags;
  };
};
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T *heap;
    T local[N];
  } storage;
  unsigned size;
  const T *data() const { return capacity & 0x80000000u ? storage.local : storage.heap; }
  struct Iterator {
    const T *item;
    Iterator(const T *p) : item(p) {}
    const T &operator*() const { return *item; }
    Iterator &operator++() {
      ++item;
      return *this;
    }
    bool operator!=(const T *end) const { return item != end; }
  };
  Iterator begin() const {
    if (!size)
      return 0;
    return data();
  }
  const T *end() const {
    if (!size)
      return 0;
    return data() + size;
  }
};

struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails();
  virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *);
  virtual void SetEffectChain();
  virtual void EnableEffect();
  virtual void DisableEffect();
  virtual void GetEffectState();
  virtual void SetEffectParameters();
  virtual void GetEffectParameters();
  virtual void SetFilterParameters();
  virtual void GetFilterParameters();
  virtual void SetOutputFilterParameters();
  virtual void GetOutputFilterParameters();
  virtual void SetVolume();
  virtual void GetVolume();
  virtual void SetChannelVolumes();
  virtual void GetChannelVolumes();
  virtual long SetOutputMatrix(IXAudio2Voice *, unsigned, unsigned, const float *, unsigned);
  virtual void GetOutputMatrix(IXAudio2Voice *, unsigned, unsigned, float *);
};
namespace {
class BSXAudio2Graph {
public:
  void *graphInterface, *audio;
  IXAudio2Voice *masterVoice;
  char graphState[0x114];
  unsigned masterChannels;
  unsigned short graphFlags;
  bool monitorsEnabled;

private:
  void BuildSendList(BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> &,
                     const BSTSmallArray<BSAudioMonitor::Request, 3> &, unsigned char);

public:
  void SetReverbSendOnVoice(IXAudio2SourceVoice *, unsigned, float, unsigned char);
  void SetMonitorSendOnVoice(IXAudio2SourceVoice *, unsigned, unsigned, float);
  void PatchVoiceToReverbIndex(IXAudio2SourceVoice *, unsigned,
                               const BSTSmallArray<BSAudioMonitor::Request, 3> &, unsigned char,
                               float) throw();
};
}
// src: PC_PDB_2019 0x141af3ed0
void BSXAudio2Graph::PatchVoiceToReverbIndex(IXAudio2SourceVoice *apVoice, unsigned auiSrcChannels,
                                             const BSTSmallArray<BSAudioMonitor::Request, 3> &arMonitorsA,
                                             unsigned char aucDesiredReverb, float afReverbLevel) throw() {
  if (apVoice) {
    unsigned count = auiSrcChannels * masterChannels;
    BSScrapArray<float> masterMatrix;
    masterMatrix.Resize(count);
    apVoice->GetOutputMatrix(masterVoice, auiSrcChannels, masterChannels,
                             static_cast<float *>(masterMatrix.data));
    BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> sendsA;
    BuildSendList(sendsA, arMonitorsA, aucDesiredReverb);
    XAUDIO2_VOICE_SENDS sendList = {sendsA.size, static_cast<XAUDIO2_SEND_DESCRIPTOR *>(sendsA.data)};
    apVoice->SetOutputVoices(&sendList);
    apVoice->SetOutputMatrix(masterVoice, auiSrcChannels, masterChannels,
                             static_cast<float *>(masterMatrix.data), 0);
    SetReverbSendOnVoice(apVoice, auiSrcChannels, afReverbLevel, aucDesiredReverb);
    if (monitorsEnabled) {
      auto it = arMonitorsA.begin();
      const auto *end = arMonitorsA.end();
      for (; it != end; ++it) {
        const auto &monitor = *it;
        SetMonitorSendOnVoice(apVoice, auiSrcChannels, monitor.usMonitorID, monitor.fSendLevel);
      }
    }
  }
}
}   // namespace f4m_141af3ed0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
