// src/f4staging/f4blk_141ac0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141acb3e0
namespace f4m_141acb3e0 {
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  unsigned __int64 payload[5];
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
};
extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned DAT_146a8c9c0;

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
  char rest[0x20c - 0x28];
  unsigned uiStateFlags;
  void FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
              unsigned auiFollowUpAction);
};

// src: PC_PDB_2019 0x141acb3e0
void BSAudioManager::FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
                            unsigned auiFollowUpAction) {
  unsigned uiPacked = (ausTargetAttenuation << 16) | ausMilliseconds;
  float fFollowUp = static_cast<float>(auiFollowUpAction);
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(DAT_145b0d300);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(DAT_145b0d300);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      msg->payload[1] = 0;
      msg->payload[0] = uiPacked;
      for (unsigned i = 2; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = auiID;
      msg->type = 0x12;
      msg->position.x = fFollowUp;
      msg->position.y = 0.0f;
      msg->position.z = 0.0f;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
}
}   // namespace f4m_141acb3e0

// @f4 0x141acb730
namespace f4m_141acb730 {
class BSReadWriteLock { unsigned int lockState[2];public: void LockForRead();void UnlockRead(); };
template<class T> struct ReadLockPolicy {
 static void Lock(T& lock) { lock.LockForRead(); }
 static void Unlock(T& lock) { lock.UnlockRead(); }
};
extern BSReadWriteLock DAT_145b0d280;
namespace BSCRC32 { void GenerateCRC(unsigned int&,unsigned int,unsigned int); }
class BSSoundInfo { unsigned char soundState[37];public: bool bIsPaused; };
template<class Key,class Value> class BSTDefaultScatterTable {};
template<class Key,class Value,template<class,class>class Table=BSTDefaultScatterTable> class BSTHashMap {
 unsigned char policyState[12];
 unsigned int uiSize,uiFree,uiLastFree;
public:
 struct Entry { Key key;Value value;Entry* next; };
 struct Iterator { const Entry* pEntry; explicit Iterator(const Entry* entry):pEntry(entry) {} };
 Entry* pTerminator;
 void* allocatorState;
 Entry* pTable;
 Iterator Find(const Key& key) const {
  unsigned int hash;
  BSCRC32::GenerateCRC(hash,key,0);
  if(pTable) {
   Entry* entry=pTable+(hash&(uiSize-1));
   if(entry && entry->next) {
    do {
     if(entry->key==key) return Iterator(entry);
     entry=entry->next;
    } while(entry && entry!=pTerminator);
   }
  }
  return Iterator(0);
 }
};
class BSAudioManager {
 unsigned char audioState[88];
 BSTHashMap<unsigned int,BSSoundInfo*> SoundStateMap;
protected: unsigned int GetMultisoundMasterID(unsigned int) const;
public: bool IsPaused(unsigned int) const;
};
// src: PC_PDB_2019 0x141acb730
bool BSAudioManager::IsPaused(unsigned int auiSoundID) const {
 unsigned int masterID=GetMultisoundMasterID(auiSoundID);
 BSAutoLock<BSReadWriteLock,ReadLockPolicy> lock(DAT_145b0d280);
 BSTHashMap<unsigned int,BSSoundInfo*>::Iterator iterator=SoundStateMap.Find(masterID);
 const BSTHashMap<unsigned int,BSSoundInfo*>::Entry* entry=iterator.pEntry;
 if(!entry || !entry->value || !entry->value->bIsPaused) return false;
 return true;
}
}   // namespace f4m_141acb730

// @f4 0x141acb890
namespace f4m_141acb890 {
class BSISoundCategory;
class NiAVObject;

namespace BSISoundCategoryUtils {
enum FadeType : unsigned int;
}

extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

namespace {
const unsigned int kAudioMessageMemoryCategory = 0x2e;
const unsigned int kCategoryFadeMessage = 0x2f;
const unsigned int kAudioReady = 1;

class AudioMessageMemoryContext {
public:
    explicit AudioMessageMemoryContext(unsigned int category) : previousCategory(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = category;
    }

    ~AudioMessageMemoryContext() { DAT_146a8c9c0 = previousCategory; }

private:
    unsigned int previousCategory;
};
}

class BSSoundMessage {
public:
    void SetCategoryFade(const BSISoundCategory* fadeCategory, unsigned short fadeDuration,
                         unsigned short fadeDelay, float fadeType)
    {
        payload.Set(fadeDuration, fadeCategory);
        target = 0;
        callback = 0;
        callbackData = 0;
        type = kCategoryFadeMessage;
        delay = fadeDelay;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[0] = fadeType;
    }

private:
    struct CategoryPayload {
        uint64_t duration;
        const BSISoundCategory* category;

        void Set(uint64_t fadeDuration, const BSISoundCategory* fadeCategory)
        {
            category = fadeCategory;
            duration = fadeDuration;
        }
    };

    float position[3];
    CategoryPayload payload;
    NiAVObject* target;
    void* callback;
    void* callbackData;
    unsigned int delay;
    unsigned int type;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class BSAudioManager {
public:
    void CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                      unsigned short delay, unsigned short duration);

private:
    int commandListIndex;
    SoundMessageList* commandLists[2];
    SoundMessageStack* freeMessages;
    char unused[0x1ec];
    unsigned int flags;
};

// src: PC_PDB_2019 0x141acb890
void BSAudioManager::CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                                 unsigned short delay, unsigned short duration)
{
    if (!category) {
        return;
    }

    const float messageFadeType = static_cast<float>(fadeType);
    if (flags & kAudioReady) {
        DAT_145b0d300.Lock();
        BSSoundMessage* message;
        {
            AudioMessageMemoryContext memoryContext(kAudioMessageMemoryCategory);
            BSAutoLock<BSSpinLock> freeMessagesLock(DAT_145b0d300);
            message = freeMessages->Pop();
        }

        if (message) {
            message->SetCategoryFade(category, duration, delay, messageFadeType);
        }
        commandLists[commandListIndex]->AddTail(message);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acb890

// @f4 0x141acbda0
namespace f4m_141acbda0 {
extern BSSpinLock DAT_145b0d300;
enum MEM_CONTEXT { kAudio = 0x2e };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class NiAVObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }

private:
    void* vtable;
    volatile long refCount;
};

enum SOUND_MSG { kFadeVolume = 0xe };

class BSSoundMessage {
public:
    NiPoint3 position;
    int64_t value;
    void* data;
    NiAVObject* object;
    BSSoundMessage* next;
    BSSoundMessage* previous;
    unsigned int soundID;
    SOUND_MSG type;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
public:
    void FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                    unsigned short fadeOut);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG type, unsigned int soundID, int64_t value, void* data,
                                   NiAVObject* object, const NiPoint3& position) {
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudio, false, 0, 0);
            BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
            message = freeMessages->Pop();
        }
        if (message) {
            message->data = data;
            int64_t& messageValue = message->value;
            messageValue = value;
            message->object = object;
            if (object) {
                object->IncRefCount();
            }
            message->next = 0;
            message->previous = 0;
            message->soundID = soundID;
            message->type = static_cast<SOUND_MSG>(type & 0x7fffffff);
            float& x = message->position.x;
            float& y = message->position.y;
            float& z = message->position.z;
            x = position.x;
            y = position.y;
            z = position.z;
        }
        return message;
    }

private:
    int activeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    unsigned char reserved[0x1ec];
    unsigned char state;
};

// src: PC_PDB_2019 0x141acbda0
void BSAudioManager::FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                                unsigned short fadeOut) {
    volume = volume > 1.0f ? 1.0f : (volume >= 0.0f ? volume : 0.0f);
    NiPoint3 position;
    position.x = volume;
    position.y = static_cast<float>(fadeIn);
    position.z = static_cast<float>(fadeOut);
    if (state & 1) {
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        queues[activeQueue]->AddTail(AcquireMessage(kFadeVolume, soundID, delay, 0, 0, position));
    }
}
}   // namespace f4m_141acbda0

// @f4 0x141acbf50
namespace f4m_141acbf50 {
struct RenderCommand {
    float x;
    float y;
    float z;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t type;
};

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

struct Target_141acbf50 {
    int32_t index;
    uint32_t pad04;
    RenderCommandList* lists[2];
    void* unk18;
    uint8_t unk20[0x1ec];
    uint32_t flags;

    void Fn();
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" BSSpinLock DAT_145b0d300;
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" RenderCommand* FUN_141aee890(void* a);

struct AutoMemContext_141acbf50 {
    explicit AutoMemContext_141acbf50(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_141acbf50() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

void Target_141acbf50::Fn() {
    if (flags & 1) {
        DAT_145b0d300.Lock();
        RenderCommand* cmd;
        {
            AutoMemContext_141acbf50 ctx(0x2e);
            DAT_145b0d300.Lock();
            cmd = FUN_141aee890(unk18);
            DAT_145b0d300.Unlock();
        }
        if (cmd) {
            cmd->unk10 = 0;
            cmd->unk18 = 0;
            cmd->unk20 = 0;
            cmd->unk28 = 0;
            cmd->unk30 = 0;
            cmd->unk38 = 0;
            cmd->type = 0x11;
            cmd->x = DAT_145c08da0;
            cmd->y = DAT_145c08da4;
            cmd->z = DAT_145c08da8;
        }
        lists[index]->PushBack(cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acbf50
