// src/f4staging/f4blk_140660000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdlib>
#include <stdint.h>
#include <string.h>
#include <atomic>

// @f4 0x140668040
namespace f4m_140668040 {
extern const float DAT_142c5fa44;
extern const float DAT_1437334b8;

class LipSynchAnim
{
public:
    float GetDuration() const { return frameCount * DAT_142c5fa44; }

private:
    unsigned int frameCount;
};

namespace LipSynchAnimDB
{
struct DBTraits;
}

namespace BSResource
{
struct EntryBase
{
    enum State
    {
        kStateMask = 0x70000000,
        kLoaded = 0x30000000,
        kInUse = 0x40000000
    };

    bool IsReady() const
    {
        unsigned int state = control & kStateMask;
        return state == kLoaded || state == kInUse;
    }

    unsigned char resourceID[0xC];
    unsigned int control;
    unsigned char cacheLinks[0x10];
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase*);
};

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template <class Data, class Args>
class Entry : public EntryBase
{
public:
    Data data;
};

template <class EntryT>
class EntryQueue
{
public:
    void Push(EntryT*);

private:
    void* queueStorage[3];
};

template <class EntryT, unsigned int Buckets>
class EntryBucketQueue
{
public:
    void Push(EntryT* entry, unsigned int offset)
    {
        offset += currentBucket;
        queues[offset & (Buckets - 1)].Push(entry);
    }

private:
    EntryQueue<EntryT> queues[Buckets];
    volatile unsigned int currentBucket;
};

template <class Traits>
class EntryDB;

typedef EntryDB<LipSynchAnimDB::DBTraits> LipEntryDB;
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, LipEntryDB>::CArgs> LipEntry;
extern LipEntryDB* DAT_1458d0790;

template <class Traits>
class EntryDB
{
public:
    static EntryDB* GetSingleton() { return DAT_1458d0790; }

    unsigned char resourceCache[0x2700];
    EntryBucketQueue<LipEntry, 2> releaseQueue;
};

template <class EntryT, class DB>
class RHandleType
{
public:
    bool IsReady() const { return entry && entry->IsReady(); }
    EntryT* entry;
};
}

class BSSoundHandle
{
public:
    BSSoundHandle() { Reset(); }

    void Reset()
    {
        soundID = -1;
        hasCachedState = false;
        playbackState = 0;
    }
    bool IsPlaying() const;

private:
    unsigned int soundID;
    bool hasCachedState;
    unsigned char playbackState;
};

extern "C" bool FUN_141ac81f0(const BSSoundHandle*);

class BSFixedString
{
private:
    const char* data;
};

namespace FaceEmotionalIdles
{
struct InstanceData
{
    unsigned int handle;
    unsigned char instanceState[0x18];
};

enum TransitionRequestResult { kTransitionSucceeded };
TransitionRequestResult TransitionToState(const BSFixedString&, const InstanceData&, float);
}

class BSFaceGenAnimationData
{
protected:
    void ReleaseLipHandleIfFinished();

private:
    enum LipState
    {
        kDialogue = 1,
        kFadingOut,
        kIdle
    };

    typedef BSResource::RHandleType<BSResource::LipEntry, BSResource::LipEntryDB> LipHandle;
    unsigned char animationData[0x2A0];
    float lipTime;
    FaceEmotionalIdles::InstanceData emotionalIdle;
    LipHandle lipAnim;
    BSSoundHandle lipSound;
    BSFixedString emotionalExpression;
    unsigned char eyeTrackingState[8];
    LipState lipState;
};

// src: PC_PDB_2019 0x140668040
void BSFaceGenAnimationData::ReleaseLipHandleIfFinished()
{
    if (lipAnim.IsReady() && !lipSound.IsPlaying() && !FUN_141ac81f0(&lipSound)) {
        if (!(lipAnim.entry->data->GetDuration() >= lipTime)) {
            BSResource::LipEntry* entry = lipAnim.entry;
            if (entry) {
                lipAnim.entry = 0;
                BSResource::LipEntryDB* db = BSResource::LipEntryDB::GetSingleton();
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                    db->releaseQueue.Push(entry, 1);
                }
            }
            lipSound.Reset();
            lipState = kFadingOut;
            FaceEmotionalIdles::TransitionToState(emotionalExpression, emotionalIdle, DAT_1437334b8);
        }
    }
}
}   // namespace f4m_140668040

// @f4 0x140668170
namespace f4m_140668170 {
static float interpolate(float from, float to, float fraction) {
  return from + (to - from) * fraction;
}
static float clampedBlinkWeight(float value, float maxValue) {
  float limited = maxValue;
  if (value <= maxValue)
    limited = value;
  return limited > 0.0f ? limited : 0.0f;
}
struct FaceAnimationManager {
  char state[0x34f0];
  bool enabled;
};
extern FaceAnimationManager *DAT_1458d0880;
extern bool DAT_14373300c;
extern bool DAT_143733470;                 // bAllowBlinksDuringSpeech
extern float DAT_143733368, DAT_143733380; // fBlinkDownTime and fBlinkUpTime
extern float DAT_143733398, DAT_1437333b0; // fBlinkDelayMin and fBlinkDelayMax
extern float DAT_1437333e0;                // fFGBlinkClosedValue
extern float DAT_1459de790,
    DAT_1459de794; // inverse closing and opening durations
extern unsigned DAT_1437333f8,
    DAT_143733410; // left and right eye morph indices
extern float FUN_141b12e50(float minimum, float maximum);
struct FaceDialogue {
  unsigned state[3];
  unsigned flags;
};
struct BSFaceGenAnimationData {
  char controller[0x18];
  float morphs[164];
  enum BlinkState { Waiting, Closing, Opening, Reset, Forced } blinkState;
  float blinkTimer, openValue;
  char state[12];
  FaceDialogue *dialogue;
  char modes[19];
  bool forceClosed;
  void setMorph(unsigned index, float weight) {
    morphs[index] = !(0.0f <= weight) ? 0.0f : weight;
  }
  void FUN_1406683c0(float fraction);
};
// src: settings fBlinkDownTime, fBlinkUpTime, bAllowBlinksDuringSpeech
void FUN_140668170(BSFaceGenAnimationData *face, float delta) {
  if (delta > 0.0f && DAT_1458d0880->enabled && DAT_14373300c) {
    float timer = face->blinkTimer;
    switch (face->blinkState) {
    case BSFaceGenAnimationData::Waiting:
      if (face->dialogue) {
        unsigned state = face->dialogue->flags & 0x70000000;
        if ((state == 0x30000000 || state == 0x40000000) && !DAT_143733470)
          break;
      }
      if (timer > delta)
        timer -= delta;
      else {
        face->blinkState = BSFaceGenAnimationData::Closing;
        timer = DAT_143733368;
      }
      {
        float maxValue = DAT_1437333e0;
        float value = interpolate(face->openValue, maxValue, 0.0f);
        float weight = clampedBlinkWeight(value, maxValue);
        face->setMorph(DAT_1437333f8, weight);
        face->setMorph(DAT_143733410, weight);
      }
      break;
    case BSFaceGenAnimationData::Closing: {
      float amount = 1.0f;
      if (timer > delta) {
        timer -= delta;
        amount -= DAT_1459de790 * timer;
      } else {
        timer = DAT_143733380;
        face->blinkState = BSFaceGenAnimationData::Opening;
      }
      {
        float maxValue = DAT_1437333e0;
        float value = interpolate(face->openValue, maxValue, amount);
        float weight = clampedBlinkWeight(value, maxValue);
        face->setMorph(DAT_1437333f8, weight);
        face->setMorph(DAT_143733410, weight);
      }
      break;
    }
    case BSFaceGenAnimationData::Opening: {
      float amount = 0.0f;
      if (timer > delta) {
        timer -= delta;
        amount = DAT_1459de794 * timer;
      } else {
        timer = FUN_141b12e50(DAT_143733398, DAT_1437333b0);
        face->blinkState = BSFaceGenAnimationData::Waiting;
      }
      face->FUN_1406683c0(amount);
      break;
    }
    case BSFaceGenAnimationData::Reset:
      timer = FUN_141b12e50(DAT_143733398, DAT_1437333b0);
      face->blinkState = BSFaceGenAnimationData::Waiting;
      break;
    case BSFaceGenAnimationData::Forced:
      if (face->forceClosed) {
        float amount = 1.0f;
        if (timer > delta) {
          timer -= delta;
          amount -= DAT_1459de790 * timer;
        }
        face->FUN_1406683c0(amount);
      } else {
        timer = DAT_143733380;
        face->blinkState = BSFaceGenAnimationData::Opening;
      }
      break;
    }
    face->blinkTimer = timer;
  }
}
}   // namespace f4m_140668170

// @f4 0x140668430
namespace f4m_140668430 {
class BSFaceGenAnimationData {
public:
    BSFaceGenAnimationData();
    unsigned char storage[744];
};

extern "C" unsigned int DAT_1459de7f8;
extern "C" unsigned int DAT_1458d4178;
extern "C" char DAT_1459de7f0[8];
extern "C" char DAT_1458d4170[8];
extern "C" char DAT_142cea420[];
extern "C" char DAT_142ce9c58[];
extern "C" char DAT_142bb6e90[];
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142b57d10[];
extern "C" char* DAT_143733488;
extern "C" float DAT_143733398;
extern "C" float DAT_1437333b0;
extern "C" float DAT_1437334b8;

extern "C" void FUN_141b41d40(void*, const char*);
extern "C" void FUN_141b41ca0(void*);
extern "C" void FUN_141b41e70(void*, const char*);
extern "C" void FUN_141b41ed0(void*, const void*);
extern "C" void FUN_141b96610(void*, const void*);
extern "C" void FUN_142936bcc(void*);
extern "C" void FUN_1409c1030(void*);
extern "C" int FUN_1409c10b0(void*);
extern "C" int FUN_1409c10e0(const void*, const void*, float);
extern "C" float FUN_141b12e50(float, float);
struct VolView68430 { volatile uint64_t value; };
extern "C" void* FUN_142936d38(void*, int, unsigned __int64);

// src: PC_PDB_2019 0x140668430

BSFaceGenAnimationData::BSFaceGenAnimationData()
{
    if (!(DAT_1459de7f8 & 1)) {
        DAT_1459de7f8 |= 1;
        FUN_141b41d40(&DAT_1459de7f0, DAT_142cea420);
        FUN_142936bcc(&DAT_142bb6e90);
    }
    FUN_141b96610(this, &DAT_1459de7f0);
    uint64_t z = 0;
    (*(uintptr_t*)((char*)this + 0)) = (uintptr_t)DAT_142ce9c58;
    (*(uint32_t*)((char*)this + 0x2a0)) = 0;
    FUN_1409c1030((char*)this + 0x2a4);
    ((uint32_t*)((char*)this + 0x2a8))[0] = 0;
    (*(uint64_t*)((char*)this + 0x2b0)) = z;
    (*(uint32_t*)((char*)this + 0x2b8)) = 0;
    uint64_t observed = ((VolView68430*)((char*)this + 0x2b4))->value;
    (void)observed;
    ((uint64_t*)((char*)this + 0x2c0))[0] = z;
    (*(uint32_t*)((char*)this + 0x2c8)) = 0xffffffff;
    (*(uint16_t*)((char*)this + 0x2cc)) = 0;
    FUN_141b41ca0((char*)this + 0x2d0);
    ((uint64_t*)((char*)this + 0x2d8))[0] = 0;
    ((uint32_t*)((char*)this + 0x2e0))[0] = 3;
    FUN_142936d38((char*)this + 0xf0, 0, 0xd8);
    FUN_142936d38((char*)this + 0x18, 0, 0xd8);
    FUN_142936d38((char*)this + 0x1c8, 0, 0xd8);
    float blink = FUN_141b12e50(DAT_143733398, DAT_1437333b0);
    (*(float*)((char*)this + 0x2ac)) = blink;
    FUN_1409c10b0((char*)this + 0x2a4);
    FUN_141b41e70((char*)this + 0x2d0, DAT_143733488);
    if (FUN_1409c10e0((char*)this + 0x2d0, (char*)this + 0x2a4, DAT_1437334b8) != 0) {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        FUN_141b41ed0((char*)this + 0x2d0, &DAT_1458d4170);
    }
}
}   // namespace f4m_140668430

// @f4 0x1406685f0
namespace f4m_1406685f0 {
// src: RTTI vtable ??_7BSFaceGenAnimationData@@6B@
extern const void* DAT_142ce9c58[];

struct FaceGenResource;

// Locked list of resources waiting to be released.
struct ResourceReleaseQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The two release queues the resource manager alternates between.
struct ResourceReleaseQueues
{
    ResourceReleaseQueue queues[2];  // 00
    uint32_t current;                // 30
};

struct ResourceManager
{
    ResourceReleaseQueues& ReleaseQueues() { return *reinterpret_cast<ResourceReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x2700); }
};

extern ResourceManager* DAT_1458d0790;

bool FUN_141b6e100(FaceGenResource* resource);
void FUN_140011ed0(ResourceReleaseQueue* queue, FaceGenResource* resource);

struct AnimationHandle
{
    uint32_t id;
    void FUN_1409c1040();
};

struct StringHandle
{
    const char* data;
    void FUN_141b41e60();
};

struct BSFaceGenAnimationData
{
    const void* const* vtable;

    AnimationHandle& Handle() { return *reinterpret_cast<AnimationHandle*>(reinterpret_cast<uint8_t*>(this) + 0x2a4); }
    FaceGenResource*& Resource() { return *reinterpret_cast<FaceGenResource**>(reinterpret_cast<uint8_t*>(this) + 0x2c0); }
    StringHandle& Name() { return *reinterpret_cast<StringHandle*>(reinterpret_cast<uint8_t*>(this) + 0x2d0); }

    void FUN_1406685f0();
};

// Base class destructor.
void FUN_141b96670(BSFaceGenAnimationData* data);

// Destructor body: releases the name, hands the resource to the deferred release queue, frees the handle.
void BSFaceGenAnimationData::FUN_1406685f0()
{
    vtable = DAT_142ce9c58;
    Name().FUN_141b41e60();
    FaceGenResource* resource = Resource();
    if (resource)
    {
        ResourceManager* manager = DAT_1458d0790;
        if (FUN_141b6e100(resource))
        {
            ResourceReleaseQueues& queues = manager->ReleaseQueues();
            uint32_t next = queues.current + 1;
            const uint32_t* nextIndex = &next;
            FUN_140011ed0(&queues.queues[*nextIndex & 1], resource);
        }
    }
    Handle().FUN_1409c1040();
    FUN_141b96670(this);
}
}   // namespace f4m_1406685f0

// @f4 0x140668690
namespace f4m_140668690 {
extern int DAT_1459de7f8;
extern unsigned char DAT_1459de7f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb6e90();

void* FUN_140668690()
{
    if ((DAT_1459de7f8 & 1) == 0)
    {
        DAT_1459de7f8 = DAT_1459de7f8 | 1;
        FUN_141b41d40(DAT_1459de7f0, "FAD");
        FUN_142936bcc(FUN_142bb6e90);
    }
    return DAT_1459de7f0;
}
}   // namespace f4m_140668690

// @f4 0x1406686f0
namespace f4m_1406686f0 {
extern unsigned char DAT_143733360[];
extern unsigned char DAT_143733378[];
extern unsigned char DAT_143733390[];
extern unsigned char DAT_1437333a8[];
extern unsigned char DAT_143733450[];
void FUN_1406694e0();
void FUN_140669560();
void FUN_1406695e0();
void FUN_140669660();
void FUN_141c91bd0(void*, void (*)());

void FUN_1406686f0()
{
    FUN_141c91bd0(DAT_143733360, FUN_140669560);
    FUN_141c91bd0(DAT_143733378, FUN_1406695e0);
    FUN_141c91bd0(DAT_143733450, FUN_140669660);
    FUN_141c91bd0(DAT_143733390, FUN_1406694e0);
    FUN_141c91bd0(DAT_1437333a8, FUN_1406694e0);
}
}   // namespace f4m_1406686f0

// @f4 0x140668760
namespace f4m_140668760 {
// Does nothing (an empty override or callback).
void FUN_140668760()
{
}
}   // namespace f4m_140668760

// @f4 0x140668770
namespace f4m_140668770 {
extern float DAT_143733350;

float FUN_140668770()
{
    return DAT_143733350;
}
}   // namespace f4m_140668770

// @f4 0x140668800
namespace f4m_140668800 {
struct Object;

struct Object
{
	char pad00[0x2a8];
	unsigned int u2a8;
	float f2ac;
};

unsigned __int64 FUN_140668780();

void FUN_140668800(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = FUN_140668780();
	unsigned __int64 v0 = r0;
	apThis->u2a8 = 5;
	apThis->f2ac = afArg1;
}
}   // namespace f4m_140668800

// @f4 0x140668840
namespace f4m_140668840 {
// Reference: FNV bsfacegenanimationdata.cpp SetStateFlags. Target mode/blend stores, state bytes and direct helper independently traced.
struct FaceState {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
unsigned __int64 field100;
unsigned __int64 field108;
unsigned __int64 field110;
unsigned __int64 field118;
unsigned __int64 field120;
unsigned __int64 field128;
unsigned __int64 field130;
unsigned __int64 field138;
unsigned __int64 field140;
unsigned __int64 field148;
unsigned __int64 field150;
unsigned __int64 field158;
unsigned __int64 field160;
unsigned __int64 field168;
unsigned __int64 field170;
unsigned __int64 field178;
unsigned __int64 field180;
unsigned __int64 field188;
unsigned __int64 field190;
unsigned __int64 field198;
unsigned __int64 field1a0;
unsigned __int64 field1a8;
unsigned __int64 field1b0;
unsigned __int64 field1b8;
unsigned __int64 field1c0;
unsigned __int64 field1c8;
unsigned __int64 field1d0;
unsigned __int64 field1d8;
unsigned __int64 field1e0;
unsigned __int64 field1e8;
unsigned __int64 field1f0;
unsigned __int64 field1f8;
unsigned __int64 field200;
unsigned __int64 field208;
unsigned __int64 field210;
unsigned __int64 field218;
unsigned __int64 field220;
unsigned __int64 field228;
unsigned __int64 field230;
unsigned __int64 field238;
unsigned __int64 field240;
unsigned __int64 field248;
unsigned __int64 field250;
unsigned __int64 field258;
unsigned __int64 field260;
unsigned __int64 field268;
unsigned __int64 field270;
unsigned __int64 field278;
unsigned __int64 field280;
unsigned __int64 field288;
unsigned __int64 field290;
unsigned __int64 field298;
unsigned __int64 field2a0;
unsigned int mode;float blend;
unsigned __int64 field2b0;
unsigned __int64 field2b8;
unsigned __int64 field2c0;
unsigned __int64 field2c8;
unsigned __int64 field2d0;
bool dirty;unsigned char field2d9,field2da;bool dead;void FUN_140668780(float);void FUN_140668840(bool,bool);};
void FaceState::FUN_140668840(bool state,bool immediate){if(state&&!dead){float value=immediate?0.0f:1.0f;FUN_140668780(value);blend=value;mode=5;dead=state;dirty=true;}else if(!state&&dead){dead=state;mode=0;FUN_140668780(immediate?0.0f:1.0f);dirty=true;}}
}   // namespace f4m_140668840

// @f4 0x140668900
namespace f4m_140668900 {
extern void* DAT_1458e2a30;
extern float DAT_1437334b8;
extern float DAT_1437334a0;

int FUN_1409c10e0(void* arg, void* field, float tolerance);
void FUN_141b41ed0(void* target, void* arg);

struct Owner_140668900
{
    uint8_t unk000[0x2a4];
    uint8_t field2a4;
    uint8_t unk2a5[0x2d0 - 0x2a5];
    uint8_t target2d0;
};

bool FUN_140668900(Owner_140668900* owner, void* arg)
{
    void* global = DAT_1458e2a30;
    float tolerance = DAT_1437334b8;
    if (*(int*)((uint8_t*)global + 0x40) != 0)
        tolerance = DAT_1437334a0;

    int result = FUN_1409c10e0(arg, &owner->field2a4, tolerance);
    if (result == -1)
        return true;
    if (result == 0)
        FUN_141b41ed0(&owner->target2d0, arg);
    else
        return false;
    return true;
}
}   // namespace f4m_140668900

// @f4 0x140668980
namespace f4m_140668980 {
struct Object;

struct Object
{
    uint8_t pad0[0x2a4];
    unsigned char m8; // +0x8
};

void FUN_1409c1690(void*);

void FUN_140668980(Object* apArg1)
{
    FUN_1409c1690(&apArg1->m8);
}
}   // namespace f4m_140668980

// @f4 0x140668da0
namespace f4m_140668da0 {
uint64_t FUN_1409c1070(uint64_t, uint64_t);
uint64_t FUN_141b41ed0(uint64_t, uint64_t);

void FUN_140668da0(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return;
    }
    FUN_1409c1070((arg1 + 0x2a4), (arg2 + 0x2a4));
    FUN_141b41ed0(arg1 + 0x2d0, arg2 + 0x2d0);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2a8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2a8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2ac);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2ac) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2b0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2b0) = value7;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1 + 0xf0), static_cast<size_t>(0xd8), reinterpret_cast<const void*>(arg2 + 0xf0), static_cast<size_t>(0xd8)));
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1 + 0x18), static_cast<size_t>(0xd8), reinterpret_cast<const void*>(arg2 + 0x18), static_cast<size_t>(0xd8)));
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1 + 0x1c8), static_cast<size_t>(0xd8), reinterpret_cast<const void*>(arg2 + 0x1c8), static_cast<size_t>(0xd8)));
    return;
}
}   // namespace f4m_140668da0

// @f4 0x140668e70
namespace f4m_140668e70 {
extern "C" void FUN_140427400(void* self);
extern "C" void FUN_1409c1400(void* a, void* b, float c);
extern "C" void FUN_1409c10e0(void* a, void* b, float c);

struct Cls_140668e70 {
    uint8_t unk00[0x2a0];
    uint32_t unk2a0;
    uint8_t unk2a4[0x1c];
    void* unk2c0;
    uint8_t unk2c8[8];
    uint8_t unk2d0[0x10];
    uint32_t unk2e0;
};

extern "C" void FUN_140668e70(Cls_140668e70* self)
{
    FUN_140427400(&self->unk2c0);
    void* p = self->unk2c0;
    if (p != nullptr) {
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0xc);
        v &= 0x70000000U;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v += 0xd0000000U;
        if ((v & 0xefffffffU) == 0) {
            FUN_1409c1400(&self->unk2d0, &self->unk2a4, 0.5f);
            self->unk2e0 = 1;
            self->unk2a0 = 0;
            return;
        }
    }
    if (self->unk2e0 != 3U) {
        FUN_1409c10e0(&self->unk2d0, &self->unk2a4, 0.1f);
        self->unk2e0 = 2;
    }
}
}   // namespace f4m_140668e70

// @f4 0x140668f30
namespace f4m_140668f30 {
struct BlinkStateOwner_140668f30
{
    uint8_t unk000[0x2a8];
    int32_t blinkState;          
};

extern const char DAT_142cea470[];
extern const char DAT_142cea480[];
extern const char DAT_142cea490[];
extern const char DAT_142cea498[];
extern const char DAT_142cea4b0[];
extern const char DAT_142cea4c0[];

const char* FUN_140668f30(BlinkStateOwner_140668f30* owner)
{
    const char* names[6];
    names[0] = DAT_142cea470;
    names[1] = DAT_142cea480;
    names[2] = DAT_142cea490;
    names[3] = DAT_142cea498;
    names[4] = DAT_142cea4b0;
    names[5] = DAT_142cea4c0;
    return names[owner->blinkState];
}
}   // namespace f4m_140668f30

// @f4 0x140668fa0
namespace f4m_140668fa0 {
extern float DAT_143733458;
extern float DAT_143733500;

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
};

Result* FUN_140668fa0(Result* object, uint64_t first, uint64_t second, uint64_t third, uint32_t value, float number)
{
    object->unknown000 = first;
    object->unknown008 = second;
    object->unknown010 = third;
    object->unknown018 = 0;
    object->unknown020 = value;
    object->unknown024 = number;
    object->unknown028 = DAT_143733458;
    object->unknown02c = DAT_143733500;
    object->unknown030 = 0;
    return object;
}
}   // namespace f4m_140668fa0

// @f4 0x140668ff0
namespace f4m_140668ff0 {
extern float DAT_143733458;
extern float DAT_143733500;

struct FUN_140668ff0_Result
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint32_t field020;
    float field024;
    float field028;
    float field02c;
    uint32_t field030;
};

FUN_140668ff0_Result* FUN_140668ff0(FUN_140668ff0_Result* object, uint64_t value000, uint64_t value008, uint64_t value010, uint32_t value020, float value024, uint64_t value018, uint32_t value030)
{
    object->field000 = value000;
    object->field008 = value008;
    object->field010 = value010;
    object->field018 = value018;
    object->field020 = value020;
    object->field024 = value024;
    object->field028 = DAT_143733458;
    object->field02c = DAT_143733500;
    object->field030 = value030;
    return object;
}
}   // namespace f4m_140668ff0
