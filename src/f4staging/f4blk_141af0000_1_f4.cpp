// src/f4staging/f4blk_141af0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x141af1030
namespace f4m_141af1030 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;

struct ScopedMemoryContext_141af1030
{
    explicit ScopedMemoryContext_141af1030(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141af1030() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void* AllocateChecked(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return Allocate(size, 0, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned* state) throw();
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };
}

class BSGameSound
{
public:
    virtual ~BSGameSound();
    char pad08[0xc0];
};

class BSNullImplGameSound : public BSGameSound
{
public:
    BSNullImplGameSound(const BSResource::ID& arFile);
};

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual void Slot01();
    virtual void Slot02();
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

class BSNullImplAudio : public BSAudio
{
public:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

// src: PC_PDB_2019 0x141af1030
BSGameSound* BSNullImplAudio::GetGameSound(const BSResource::ID& arFile)
{
    ScopedMemoryContext_141af1030 scope(0x2f);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->AllocateChecked(0xd8);
    return memory ? new (memory) BSNullImplGameSound(arFile) : 0;
}
}   // namespace f4m_141af1030

// @f4 0x141af10e0
namespace f4m_141af10e0 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

// src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

// src: PC_PDB_2019 0x141af10e0
class BSGameSound {
public:
    virtual void VSlot00();         // src: reasoned
    virtual ~BSGameSound();         // src: reasoned
};

// src: PC_PDB_2019 0x141af10e0
class BSAudio {
public:
    virtual void VSlot00();         // src: reasoned
};

// src: PC_PDB_2019 0x141af10e0
class BSNullImplAudio : public BSAudio {
public:
    virtual void ReleaseGameSound(BSGameSound* apSound);
};

// src: PC_PDB_2019 0x141af10e0
void BSNullImplAudio::ReleaseGameSound(BSGameSound* apSound) {
    MemoryContextScope context(0x2f);
    delete apSound;
}
}   // namespace f4m_141af10e0

// @f4 0x141af1160
namespace f4m_141af1160 {
extern "C" {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

} // namespace BSResource

class BSGameSound {
public:
    virtual ~BSGameSound();
    uint8_t Pad08[192];
};

class BSXAudio2GameSound : public BSGameSound {
public:
    BSXAudio2GameSound(const BSResource::ID& arFile);
    uint8_t PadC8[0x248 - 200];
};

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Slot1();
    virtual void Slot2();
    uint8_t Pad08[16];
};

class BSXAudio2Audio : public BSAudio {
protected:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);

private:
    unsigned char X3DInstance[20];
};

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) {
        uiOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }
};

// src: PC_PDB_2019 0x141af1160
BSGameSound* BSXAudio2Audio::GetGameSound(const BSResource::ID& arFile) {
    AutoMemContext context(0x2F);
    void* mem = MemoryManager::GetSingleton()->Allocate(sizeof(BSXAudio2GameSound), 0, false);
    if (mem) {
        return new (mem) BSXAudio2GameSound(arFile);
    }
    return 0;
}
}   // namespace f4m_141af1160

// @f4 0x141af1210
namespace f4m_141af1210 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141af1210
{
    explicit ScopedMemoryContext_141af1210(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141af1210() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Object_141af1210
{
    virtual void v0();
    virtual void* Delete(uint32_t flags);
};

struct Audio_141af1210
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void FUN_141af1210(Object_141af1210* object);
};

void Audio_141af1210::FUN_141af1210(Object_141af1210* object)
{
    ScopedMemoryContext_141af1210 scope(0x2f);
    if (object)
        object->Delete(1);
}
}   // namespace f4m_141af1210

// @f4 0x141af13c0
namespace f4m_141af13c0 {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int)
        : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2Audio {
public:
    void ReleaseSourceVoice(IXAudio2SourceVoice* voice);
};

// src: PC_PDB_2019 0x141af13c0
void BSXAudio2Audio::ReleaseSourceVoice(IXAudio2SourceVoice* voice)
{
    AutoMemContext context(kAudioContext, false, __FILE__, __LINE__);
    if (voice)
        voice->DestroyVoice();
}
}   // namespace f4m_141af13c0

// @f4 0x141af14d0
namespace f4m_141af14d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kAudioContext = 46 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2AudioListener {
public:
    BSXAudio2AudioListener();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char baseState[0x48];

public:
    X3DAUDIO_LISTENER listener;
};

class BSXAudio2GameSound {
public:
    static void SetupDefaultOutputMatrices();
};

struct MasteringDevice {
    char deviceState[0x128];
    unsigned int channelMask;
    unsigned int channelCount;
};

class BSXAudio2Audio {
public:
    virtual bool Init();

private:
    BSXAudio2AudioListener* listener;
    unsigned int channelCount;
    bool initialized;
    __declspec(align(4)) X3DAUDIO_HANDLE audio3D;
};

extern "C" HMODULE DAT_145b0d6a8;
extern "C" MasteringDevice* DAT_145b0d6c0;
extern "C" BSXAudio2Audio* DAT_145b0d738;
extern "C" X3DAUDIO_LISTENER* DAT_145b0d740;
extern "C" bool FUN_141af1fe0();

// src: PC_PDB_2019 0x141af14d0
bool BSXAudio2Audio::Init()
{
    AutoMemContext context(kAudioContext);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (!DAT_145b0d6a8)
        DAT_145b0d6a8 = LoadLibraryA("XAudio2_7.dll");

    const bool success = FUN_141af1fe0();
    if (success) {
        channelCount = DAT_145b0d6c0->channelCount;
        X3DAudioInitialize(DAT_145b0d6c0->channelMask, 24041.564453125f, audio3D);
        initialized = true;
        BSXAudio2AudioListener* newListener = new BSXAudio2AudioListener;
        listener = newListener;
        DAT_145b0d738 = this;
        DAT_145b0d740 = &newListener->listener;
        BSXAudio2GameSound::SetupDefaultOutputMatrices();
    }
    return success;
}
}   // namespace f4m_141af14d0

// @f4 0x141af1600
namespace f4m_141af1600 {
extern "C" {
    __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);
    __declspec(dllimport) void __stdcall CoUninitialize();
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSAutoMemContext {
    uint32_t prev;
    BSAutoMemContext(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext() {
        DAT_146a8c9c0 = prev;
    }
};

struct IXAudio2Stub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void StopEngine() = 0;
};

struct IXAudio2VoiceStub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14(int) = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void DestroyVoice() = 0;
};

struct BSXAudio2Graph {
    void* vftable;
    IXAudio2Stub* pXAudio2;
};

extern void FUN_141af2d80(BSXAudio2Graph*, uint32_t);

struct BSXAudio2Monitor {
    IXAudio2VoiceStub* pVoice0;
    IXAudio2VoiceStub* pVoice1;
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heap;
        T inlineData[N];
    };
    uint32_t size;

    T* data() {
        if (!size) {
            return 0;
        }
        return (capacity & 0x80000000) ? inlineData : heap;
    }
    T* begin() {
        return data();
    }
    T* end() {
        return !size ? 0 : data() + size;
    }
};

extern BSTSmallArray<BSXAudio2Monitor, 8> DAT_143842870;
extern BSTSmallArray<BSXAudio2Monitor, 8> DAT_143842900;
extern void* DAT_145b0d6a8;
extern BSXAudio2Graph* DAT_145b0d6c0;
extern BSXAudio2Graph* DAT_145b0d6c8;

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Slot1();
    virtual void Shutdown();

    uint8_t pad08[0x0C];
    bool bInitialized;
    uint8_t pad15[3];
};

class BSXAudio2Audio : public BSAudio {
public:
    virtual void Shutdown();

    uint8_t X3DInstance[20];
    uint8_t pad2C[4];
};

// src: PC_PDB_2019 0x141af1600
void BSXAudio2Audio::Shutdown() {
    BSAutoMemContext memCtx(0x2E);

    if (DAT_145b0d6c0 && DAT_145b0d6c0->pXAudio2) {
        DAT_145b0d6c0->pXAudio2->StopEngine();
    }
    if (DAT_145b0d6c8 && DAT_145b0d6c8->pXAudio2) {
        DAT_145b0d6c8->pXAudio2->StopEngine();
    }

    for (BSXAudio2Monitor* it = DAT_143842870.begin(), *end = DAT_143842870.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    for (BSXAudio2Monitor* it = DAT_143842900.begin(), *end = DAT_143842900.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    if (DAT_145b0d6c0) {
        BSXAudio2Graph* p = DAT_145b0d6c0;
        DAT_145b0d6c0 = 0;
        FUN_141af2d80(p, 1);
    }
    if (DAT_145b0d6c8) {
        BSXAudio2Graph* p = DAT_145b0d6c8;
        DAT_145b0d6c8 = 0;
        FUN_141af2d80(p, 1);
    }

    if (DAT_145b0d6a8) {
        FreeLibrary(DAT_145b0d6a8);
        DAT_145b0d6a8 = 0;
    }

    CoUninitialize();
    bInitialized = false;
}
}   // namespace f4m_141af1600

// @f4 0x141af1880
namespace f4m_141af1880 {
struct MonitorAPO {
  struct Methods {
    void *operations[14];
    void (*destroy)(MonitorAPO *, unsigned);
  } *methods;
  char state[40];
  __int64 accumulated;
  unsigned samples;
  float decay;
};
struct Voice {
  struct Methods {
    void *ops[16];
    long (*setOutputMatrix)(Voice *, Voice *, unsigned, unsigned, const float *,
                            unsigned);
  } *methods;
};
struct Monitor {
  MonitorAPO *effect;
  Voice *voice;
};
struct EffectDescriptor {
  MonitorAPO *effect;
  int enabled;
  unsigned channels;
};
struct EffectChain {
  unsigned count;
  // The audio API places the descriptor pointer immediately after the count.
  unsigned char effectDescriptors[sizeof(EffectDescriptor *)];
  EffectChain(unsigned n, EffectDescriptor *descriptors) : count(n) {
    memcpy(effectDescriptors, &descriptors, sizeof(descriptors));
  }
};
struct Engine {
  struct Methods {
    void *ops[9];
    long (*createSubmixVoice)(Engine *, Voice **, unsigned, unsigned, unsigned,
                              unsigned, void *, const EffectChain *);
  } *methods;
};
struct Backend {
  void *context;
  Engine *engine;
};
extern Backend *DAT_145b0d6c0;
extern BSSpinLock DAT_145b0d6b8;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142c49db8[], DAT_142d19240[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
extern MonitorAPO *FUN_141af27c0(void *, float);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned);
struct BSScrapArrayAllocator {
  void *pool;
  float *data;
  unsigned capacity;
  void Deallocate();
};
struct Functor {
  const void *table;
  void *allocator;
};
struct ScrapFloats : BSScrapArrayAllocator, BSTArrayBase {
  explicit ScrapFloats(unsigned count) {
    pool = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(static_cast<BSTArrayBase *>(this));
    size = 0;
    Functor reserve = {DAT_142c49db8,
                       static_cast<BSScrapArrayAllocator *>(this)};
    if (FUN_141b10d50(static_cast<BSTArrayBase *>(this), &reserve, count,
                      sizeof(float)) &&
        count)
      size = count;
    memset(data, 0, count * sizeof(float));
  }
  ~ScrapFloats() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(static_cast<BSTArrayBase *>(this));
  }
};
struct MonitorArray {
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    Monitor *allocated;
    Monitor local[8];
  };
  BSTArrayBase base;
  Monitor *data() { return isLocal ? local : allocated; }
};
extern MonitorArray DAT_143842900, DAT_143842870;
class BSXAudio2Audio {
public:
  virtual unsigned CreateMonitor(float afDecayHalflife);
  char format[8];
  unsigned channels;
  unsigned speakerMask;
  unsigned char X3DInstance[20];
};

// src: PC_PDB_2019 0x141af1880
unsigned BSXAudio2Audio::CreateMonitor(float afDecayHalflife) {
  unsigned index = ~0u;
  BSAutoLock<BSSpinLock> lock(DAT_145b0d6b8);
  bool created = true;
  Monitor newMonitor;
  if (DAT_143842900.base.size) {
    newMonitor = DAT_143842900.data()[0];
    MonitorAPO *monitor = newMonitor.effect;
    monitor->accumulated = 0;
    monitor->samples = 0;
    monitor->decay = afDecayHalflife > 0.001f ? afDecayHalflife : 0.001f;
    const unsigned size = DAT_143842900.base.size;
    unsigned last = size - 1;
    unsigned move = last < 1 ? last : 1;
    unsigned source = size - move;
    DAT_143842900.base.MoveItems(DAT_143842900.data(), 0, source, move,
                                 sizeof(Monitor));
    --DAT_143842900.base.size;
  } else {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void *storage = FUN_141b0efd0(DAT_1438cc980, sizeof(MonitorAPO), 0, false);
    newMonitor.effect = storage ? FUN_141af27c0(storage, afDecayHalflife) : 0;
    EffectDescriptor effectsA = {newMonitor.effect, 1, 1};
    EffectChain effectChain(1, &effectsA);
    Engine *engine = DAT_145b0d6c0->engine;
    if (engine->methods->createSubmixVoice(engine, &newMonitor.voice, 1, 48000,
                                           0, ~0u, 0, &effectChain) < 0) {
      if (newMonitor.effect)
        newMonitor.effect->methods->destroy(newMonitor.effect, 1);
      created = false;
    }
  }
  if (created) {
    ScrapFloats outputMatrix(channels);
    newMonitor.voice->methods->setOutputMatrix(newMonitor.voice, 0, 1, channels,
                                               outputMatrix.data, 0);
    for (unsigned i = 0; i < DAT_143842870.base.size && index == ~0u; ++i) {
      if (!DAT_143842870.data()[i].effect) {
        DAT_143842870.data()[i] = newMonitor;
        index = i;
      }
    }
    if (index > DAT_143842870.base.size) {
      Functor functor = {DAT_142d19240, &DAT_143842870};
      index = DAT_143842870.base.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          DAT_143842870.capacity, sizeof(Monitor));
      if (index != ~0u) {
        Monitor *dest = DAT_143842870.data() + index;
        if (dest)
          *dest = newMonitor;
      }
    }
  }
  return index;
}
}   // namespace f4m_141af1880

// @f4 0x141af1c20
namespace f4m_141af1c20 {
namespace {
class XAudio2Monitor {
public:
    void* pSourceVoice;
    void* pCallback;
};
}

// BSTSmallArray<XAudio2Monitor, 8>: the capacity's top bit marks the inline storage.
class XAudio2MonitorArray {
public:
    XAudio2Monitor* GetData() { return bLocal ? reinterpret_cast<XAudio2Monitor*>(acLocal) : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        XAudio2Monitor* pHeap;
        char acLocal[8 * sizeof(XAudio2Monitor)];
    };
    uint32_t uiSize;
};

extern BSSpinLock DAT_145b0d6b8;              // MonitorLock
extern XAudio2MonitorArray DAT_143842870;     // ActiveMonitorsA
extern unsigned char DAT_143842900[];         // InactiveMonitorsA
void FUN_141af2f10(void* apArray, XAudio2Monitor* apMonitor);  // BSTArray<XAudio2Monitor,...>::Add

class BSXAudio2Audio {
public:
    virtual void ReleaseMonitor(uint32_t auiMonitorID);
};

// src: PC_PDB_2019 0x141af1c20
void BSXAudio2Audio::ReleaseMonitor(uint32_t auiMonitorID)
{
    BSAutoLock<BSSpinLock> kLock(DAT_145b0d6b8);
    if (auiMonitorID < DAT_143842870.uiSize) {
        if (DAT_143842870.GetData()[auiMonitorID].pSourceVoice && DAT_143842870.GetData()[auiMonitorID].pCallback) {
            FUN_141af2f10(DAT_143842900, &DAT_143842870.GetData()[auiMonitorID]);
            DAT_143842870.GetData()[auiMonitorID].pSourceVoice = nullptr;
            DAT_143842870.GetData()[auiMonitorID].pCallback = nullptr;
        }
    }
}
}   // namespace f4m_141af1c20

// @f4 0x141af1e60
namespace f4m_141af1e60 {
extern __declspec(align(8)) char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Growth>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::Entry* entries, unsigned int hash, const typename Traits::KeyType& key,
        const typename Traits::ValueType& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        const unsigned int hash = Traits::Hash::Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();
    unsigned char storage[0xd8];
    typename Traits::Entry* entries;
};

template <class Key, class Value, unsigned int Capacity, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
    template <class Entry> struct Allocator;
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, Allocator<Entry>, 8> Traits;
    typedef BSTScatterTableBase<Traits> Table;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int Capacity, template <class> class Singleton = BSTSingletonImplicit>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, Capacity, Singleton>>
{
public:
    typedef Key KeyType;
    typedef Creator CreatorType;
    typedef BSTStaticHashMapBase<Key, const Creator*, Capacity, BSTScatterTableDefaultHashPolicy> CreatorMap;

    void Register(const Key& key, const Creator* creator) { creators.SetAt(key, creator); }

private:
    unsigned __int64 state;
    typename CreatorMap::Table creators;
};

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() = 0;
    virtual Product* Create() const = 0;
    virtual void Destroy(Product* product) const = 0;
};

template <class Derived, class Product>
struct BSTDerivedCreator : IBSTCreator<Product>
{
    Product* Create() const override;
    void Destroy(Product* product) const override;
};

template <class Key, class Product, unsigned int Capacity>
class BSTCreateFactoryManager : public BSTFactoryManager<Key, IBSTCreator<Product>, Capacity>
{
public:
    typedef Product ProductType;
};

template <class Creator, class Factory>
class AutoRegisterFactory : public Creator
{
public:
    explicit AutoRegisterFactory(typename Factory::KeyType& key) { Factory::QInstance().Register(key, this); }
    virtual ~AutoRegisterFactory();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory);
};

template <class Derived, class Factory>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>
{
    explicit AutoRegisterCreator(typename Factory::KeyType& key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>(key)
    {}
};

class BSAudio;
class BSXAudio2Audio
{
public:
    static void InitSDM();
};

typedef BSTCreateFactoryManager<BSFixedString, BSAudio, 4> AudioFactory;
typedef AutoRegisterCreator<BSXAudio2Audio, AudioFactory> AudioRegistration;
extern AudioRegistration* DAT_145b0d6a0;
extern BSFixedString DAT_145b0d6b0;

// src: PC_PDB_2019 0x141af1e60
void BSXAudio2Audio::InitSDM()
{
    DAT_145b0d6a0 = new AudioRegistration(DAT_145b0d6b0);
}
}   // namespace f4m_141af1e60
