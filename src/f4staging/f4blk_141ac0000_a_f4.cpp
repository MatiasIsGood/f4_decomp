// src/f4staging/f4blk_141ac0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141aca3d0
namespace f4m_141aca3d0 {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class NiAVObject;
class NiPoint3;
class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_PLAY_FILE = 0x16
};

class BSGameSound_141aca3d0 {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
    uint8_t unk98[0x26];
    uint8_t ucPriority;
};

class SoundFactory_141aca3d0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual BSGameSound_141aca3d0* Create(const BSResource::ID& arFile);
};

class RenderCommandList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    RenderCommandList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString);
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" volatile long DAT_145b0d218;
extern "C" SoundFactory_141aca3d0* DAT_145b0d210;
extern "C" uint8_t DAT_145b0d280[];
extern "C" BSSpinLock DAT_145b0d300;
extern "C" NiPoint3 DAT_145c08da0;
extern "C" void FUN_141ad53c0(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext_141aca3d0 {
    explicit AutoMemContext_141aca3d0(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_141aca3d0() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca3d0
void BSAudioManager::GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString) {
    AutoMemContext_141aca3d0 ctx(0x2f);
    arHandle.uiSoundID = 0xffffffffu;
    arHandle.bAssumeSuccess = false;
    arHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&DAT_145b0d218, 1) + 1);
    BSGameSound_141aca3d0* sound = DAT_145b0d210->Create(arFile);
    sound->ucPriority = aucPriority;
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arHandle = tmp;
    FUN_141ad53c0(id, auiUsageFlags, DAT_145b0d280, SoundStateMap);
    uint32_t soundID = sound->uiID;
    if (uiStateFlags & 1) {
        DAT_145b0d300.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_PLAY_FILE, soundID, 0, sound, 0, DAT_145c08da0);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141aca3d0

// @f4 0x141aca5d0
namespace f4m_141aca5d0 {
struct BSAudioManager;

struct BSSoundHandle
{
    uint32_t iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

struct BSISoundDescriptor
{
    struct ExtraResolutionData
    {
        uint32_t uiTypeID;
        unsigned char pad04[4];
        void* pPayload;
    };

    struct Resolution;

    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& resolution, float distance, ExtraResolutionData* data) const = 0;
    virtual void FUN_10() const = 0;
    virtual void FUN_18() const = 0;
    virtual bool IsMultisound() const = 0;
};

struct SoundResourceID
{
    uint32_t file;
    uint32_t directory;
    uint32_t extension;
};

struct SmallArrayStorage
{
    uint32_t capacity : 31;
    uint32_t localStorage : 1;
    uint32_t allocationSize;
    void* allocation;
    uint64_t inlineItems[2];
};

void FUN_141b6f0e0(SoundResourceID* id, const char* path);
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11be0(SmallArrayStorage* allocator);

struct BSISoundDescriptor::Resolution
{
    SoundResourceID resource;
    uint32_t playbackFlags;
    uint32_t volume;
    uint32_t frequency;
    uint64_t distanceRange;
    __m128i outputCharacteristics;
    SmallArrayStorage storage;
    BSTArrayBase array;

    void Init(const char* path)
    {
        FUN_141b6f0e0(&resource, path);
        storage.capacity = 0;
        playbackFlags = 0;
        volume = 0;
        frequency = 0;
        distanceRange = 0;
        outputCharacteristics = _mm_setzero_si128();
        storage.localStorage = 1;
        FUN_141b10d00(&array);
    }

    void Clear()
    {
        if (storage.localStorage || storage.allocation)
        {
            FUN_141b11be0(&storage);
            array.size = 0;
        }
        FUN_141b10fc0(&array);
    }
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct AutoCtx { unsigned int prev; AutoCtx() : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x2f; } ~AutoCtx() { DAT_146a8c9c0 = prev; } };
void FUN_142b57d10();
extern "C" int FUN_142936bcc(void (*func)());
void FUN_141b41d40(BSFixedString* string, const char* text);
const char* FUN_141b41fe0(const BSFixedString* string);
bool FUN_141ad2fa0(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                   float distance, uint32_t flags, BSISoundDescriptor::ExtraResolutionData* data);
bool FUN_141aca790(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor::Resolution& resolution, uint32_t flags);

struct BSAudioManager
{
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                        unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 0x141aca5d0
bool BSAudioManager::GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                                    unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    AutoCtx ctx;
    bool res = false;

    unsigned int initFlags = DAT_1458d4178;
    if ((initFlags & 1) == 0)
    {
        DAT_1458d4178 = initFlags | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    BSISoundDescriptor::Resolution resolution;
    resolution.Init(FUN_141b41fe0(&DAT_1458d4170));

    arHandle.iSoundID = static_cast<uint32_t>(-1);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(&arHandle) + 4) = 0;

    if (arDescriptor.IsMultisound())
    {
        res = FUN_141ad2fa0(this, arHandle, arDescriptor, afDistance, auiUsageFlags, apData);
    }
    else if (arDescriptor.Resolve(resolution, afDistance, apData))
    {
        res = FUN_141aca790(this, arHandle, resolution, auiUsageFlags);
    }

    resolution.Clear();
    return res;
}
}   // namespace f4m_141aca5d0

// @f4 0x141aca860
namespace f4m_141aca860 {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class NiAVObject;
class NiPoint3;
class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_SYNCED = 0x17
};

class BSGameSound_141aca860 {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
};

class SoundFactory_141aca860 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual BSGameSound_141aca860* Create(const BSResource::ID& arFile);
};

class RenderCommandList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    RenderCommandList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags);
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" volatile long DAT_145b0d218;
extern "C" SoundFactory_141aca860* DAT_145b0d210;
extern "C" BSResource::ID DAT_145b0d248;
extern "C" uint8_t DAT_145b0d280[];
extern "C" BSSpinLock DAT_145b0d300;
extern "C" NiPoint3 DAT_145c08da0;
extern "C" void FUN_141ad53c0(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext_141aca860 {
    explicit AutoMemContext_141aca860(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_141aca860() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca860
void BSAudioManager::GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags) {
    AutoMemContext_141aca860 ctx(0x2f);
    arOutHandle.uiSoundID = 0xffffffffu;
    arOutHandle.bAssumeSuccess = false;
    arOutHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&DAT_145b0d218, 1) + 1);
    BSGameSound_141aca860* sound = DAT_145b0d210->Create(DAT_145b0d248);
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arOutHandle = tmp;
    FUN_141ad53c0(id, auiUsageFlags, DAT_145b0d280, SoundStateMap);
    uint32_t srcID = arSourceHandle.uiSoundID;
    if (uiStateFlags & 1) {
        DAT_145b0d300.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_SYNCED, srcID, 0, sound, 0, DAT_145c08da0);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141aca860

// @f4 0x141aca9c0
namespace f4m_141aca9c0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  void *payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  void *head;
  void *tail;
  void AddTail(BSSoundMessage *apMsg);
  bool IsEmpty() const { return !head && !tail; }
};
struct SoundMapKernel {
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  void *sentinel;
  void *storage;
  void *entries;
  bool empty() const { return capacity - freeCount == 0; }
};
extern SoundMapKernel DAT_143841af0;
extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern NiPoint3 DAT_145c08da0;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x2e; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  SoundMapKernel SoundMap;
  char rest[0x20c - 0x58];
  unsigned uiStateFlags;
  void KillAll(bool abWait, unsigned __int64 auiTimeout);
};

// src: PC_PDB_2019 0x141aca9c0
void BSAudioManager::KillAll(bool abWait, unsigned __int64 auiTimeout) {
  unsigned uiSpin = 0;
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(DAT_145b0d300);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(DAT_145b0d300);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      for (unsigned i = 0; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = 0;
      msg->type = 26;
      msg->position = DAT_145c08da0;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
  unsigned __int64 uiStart = GetTickCount64();
  if (abWait) {
    while (!SoundMap.empty() || !DAT_143841af0.empty() ||
           (pMessages[0] && !pMessages[0]->IsEmpty()) ||
           (pMessages[1] && !pMessages[1]->IsEmpty())) {
      if (uiSpin < 10000) {
        ++uiSpin;
        Sleep(0);
      } else {
        Sleep(1);
      }
      if (GetTickCount64() - uiStart >= auiTimeout)
        break;
    }
  }
}
}   // namespace f4m_141aca9c0

// @f4 0x141acad90
namespace f4m_141acad90 {
class BSISoundOutputModel;
class NiAVObject;

enum MEM_CONTEXT { kAudioMemory = 0x2E };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

enum SOUND_MSG { kOutputModelFrequency = 0x31 };

class BSSoundMessage {
public:
    void SetFrequencyOverride(const BSISoundOutputModel* model) {
        iData = 0;
        pData = model;
        spData = nullptr;
        pNext = nullptr;
        pPrev = nullptr;
        uiID = 0;
        message = kOutputModelFrequency;
        vector[1] = vector[2] = 0.0f;
    }

    void SetFrequency(float frequency) {
        vector[0] = frequency;
    }

private:
    float vector[3];
    __int64 iData;
    const void* pData;
    NiAVObject* spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    uint32_t uiID;
    SOUND_MSG message;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

extern BSSpinLock DAT_145b0d300;

class BSAudioManager {
public:
    void SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency);

private:

    int32_t writeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    char audioState[0x20C - 0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x141acad90
void BSAudioManager::SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency) {
    if (model && (flags & 1)) {
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudioMemory);
            BSAutoLock<BSSpinLock> freeListLock(DAT_145b0d300);
            message = freeMessages->Pop();
        }
        if (message) {
            message->SetFrequencyOverride(model);
            message->SetFrequency(frequency);
        }
        queues[writeQueue]->AddTail(message);
    }
}
}   // namespace f4m_141acad90
