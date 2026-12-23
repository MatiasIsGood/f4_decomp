// src/f4staging/f4blk_141ed0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ed71e0
namespace f4m_141ed71e0 {
extern void FUN_1416550a0(void* dst, const void* src, int bytes);
struct hkbGeneratorSyncInfo {
    struct SyncPoint { int m_id; float m_time; };
    struct ActiveInterval { SyncPoint m_syncPoints[2]; float m_fraction; };
    SyncPoint m_syncPoints[16];
    float m_duration, m_localTime, m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;

    void copyFrom(const hkbGeneratorSyncInfo& from) {
        FUN_1416550a0(this, &from, sizeof(*this));
        m_isMirrored = false;
    }
};
struct hkbGeneratorPartitionInfo {
    unsigned m_boneMask[8], m_partitionMask;
    short m_numBones, m_numMaxPartitions;
};
class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    hkQsTransformf m_worldFromModel, m_motion;
    hkArray<hkQsTransformf> m_pose, m_additivePose;
    hkArray<float> m_boneWeights;
    float m_toGeneratorDuration;
    hkBool m_isFromGeneratorActive, m_gotPose, m_gotAdditivePose;
};
class hkbExtrapolatingTransitionEffect : public hkReferencedObject {
public:
    char transitionState[304];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    hkQsTransformf m_worldFromModel, m_motion;
    hkArray<hkQsTransformf> m_pose, m_additivePose;
    hkArray<float> m_boneWeights;
    float m_toGeneratorDuration;
    hkBool m_isFromGeneratorActive, m_gotPose, m_gotAdditivePose;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
};

// src: PC_PDB_2019 0x141ed71e0
void hkbExtrapolatingTransitionEffect::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbExtrapolatingTransitionEffectInternalState& state = static_cast<const hkbExtrapolatingTransitionEffectInternalState&>(internalStateIn);
    m_fromGeneratorSyncInfo.copyFrom(state.m_fromGeneratorSyncInfo);
    m_fromGeneratorPartitionInfo = state.m_fromGeneratorPartitionInfo;
    m_worldFromModel = state.m_worldFromModel;
    m_motion = state.m_motion;
    m_pose = state.m_pose;
    m_additivePose = state.m_additivePose;
    m_boneWeights = state.m_boneWeights;
    m_toGeneratorDuration = state.m_toGeneratorDuration;
    m_isFromGeneratorActive = state.m_isFromGeneratorActive;
    m_gotPose = state.m_gotPose;
    m_gotAdditivePose = state.m_gotAdditivePose;
}
}   // namespace f4m_141ed71e0

// @f4 0x141ed75e0
namespace f4m_141ed75e0 {
extern uint8_t DAT_142e51770[];
extern void FUN_141872490(uint64_t);
extern void FUN_1418bba60(uint64_t);

uint64_t * FUN_141ed75e0(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e51770);
  FUN_1418bba60((uint64_t)(argument1 + 2));
  FUN_141872490((uint64_t)(argument1 + 0x17));
  *(uint32_t *)((int64_t)argument1 + 0x14c) = 0x80000000;
  argument1[0x28] = 0;
  *(uint32_t *)(argument1 + 0x29) = 0;
  argument1[0x2a] = 0;
  *(uint32_t *)(argument1 + 0x2b) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x15c) = 0x80000000;
  argument1[0x2c] = 0;
  *(uint32_t *)(argument1 + 0x2d) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x16c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141ed75e0

// @f4 0x141ed7660
namespace f4m_141ed7660 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed7660(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed7660

// @f4 0x141ed7a00
namespace f4m_141ed7a00 {
struct Source_141ed7a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct Result_141ed7a00
{
    void* data;
    uint32_t count;
};

Result_141ed7a00* FUN_141726400(void* object);
void FUN_141fcbdb0(void* dest, void* data, uint32_t count);

void FUN_141ed7a00(void* dest, Source_141ed7a00** source)
{
    void* object = (*source)->unk58;
    if (object)
    {
        Result_141ed7a00* result = FUN_141726400(object);
        FUN_141fcbdb0(dest, result->data, result->count);
    }
}
}   // namespace f4m_141ed7a00

// @f4 0x141ed7a40
namespace f4m_141ed7a40 {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void FUN_14164a090(void *, const hkbEvent &);
class hkbFootIkDriver;
struct LegArray {
  void *m_data;
  int m_size;
};
extern const LegArray &FUN_141726400(hkbFootIkDriver *self);
class hkbCharacter {
public:
  char m_characterData[0x58];
  hkbFootIkDriver *m_footIkDriver;
  char m_pad[0x20];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
class hkbFootIkControlsModifier : public hkbModifier {
public:
  struct Leg {
    char pad[0x10];
    hkbEventProperty m_ungroundedEvent;
    float m_verticalError;
    hkBool m_hitSomething;
    hkBool m_isPlantedMS;
    char pad2[10];
    __forceinline bool shouldSend() const { return m_isPlantedMS && !m_hitSomething && m_ungroundedEvent.m_id != -1; }
  };
  char m_controlPad[8];
  char m_controlData[0x50];
  hkArray<Leg> m_legs;
  virtual void update(const hkbContext &, float);
};
extern void FUN_141fcbdb0(hkbFootIkControlsModifier &mod, void *internalLegData, int numInternalLegData);

static __forceinline void sendEventProperty(const hkbContext &context, hkbEventQueue *queue, const hkbNode *node, const hkbEventProperty &prop)
{
  hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
  hkbBehaviorGraph *root = context.root();
  hkbNode *sender = root->getNodeTemplate(node);
  hkbEvent event = {prop.m_id, prop.m_payload, sender};
  if (map)
    event.m_id = map->getExternalId(prop.m_id);
  FUN_14164a090(queue, event);
}

// src: PC_PDB_2019 0x141ed7a40
void hkbFootIkControlsModifier::update(const hkbContext &context, float timestep)
{
  hkbFootIkDriver *driver = context.m_character->m_footIkDriver;
  if (driver) {
    const LegArray &legs = FUN_141726400(driver);
    FUN_141fcbdb0(*this, legs.m_data, legs.m_size);
  }
  hkbEventQueue *queue = context.events();
  const int numLegs = m_legs.getSize();
  for (int i = 0; i < numLegs; ++i) {
    Leg *leg = &m_legs[i];
    if (leg->shouldSend())
      sendEventProperty(context, queue, this, leg->m_ungroundedEvent);
  }
}
}   // namespace f4m_141ed7a40

// @f4 0x141ed7b60
namespace f4m_141ed7b60 {
extern "C" unsigned long DAT_145b02f18;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;

        void setTime() { m_time = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->setTime();
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;

class hkbFootIkDriver {
public:
    struct InternalLegData;
};

// hkbFootIkDriver's internal leg data accessor.
const hkArray<hkbFootIkDriver::InternalLegData>& FUN_141726400(const hkbFootIkDriver* driver);

class hkbCharacter : public hkReferencedObject {
public:
    const hkbFootIkDriver* getFootIkDriver() const { return m_footIkDriver; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
};

class hkbContext {
public:
    const hkbCharacter& getCharacter() const { return *m_character; }

private:
    hkbCharacter* m_character;
};

class hkbFootIkControlsModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);
};

class hkbFootIkControlsModifierUtils {
public:
    static void modifyInternal(hkbFootIkControlsModifier& modifier, hkbGeneratorOutput& output,
                               const hkbFootIkDriver::InternalLegData* legData, int numLegs);
};

// src: PC_PDB_2019 0x141ed7b60
void hkbFootIkControlsModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    hkMonitorStream::getInstance().addTimerCommand("TtFootIkControlsModifier");

    const hkbFootIkDriver::InternalLegData* legData = nullptr;
    int numLegs = 0;
    if (const hkbFootIkDriver* driver = context.getCharacter().getFootIkDriver()) {
        legData = FUN_141726400(driver).begin();
        numLegs = FUN_141726400(driver).getSize();
    }
    hkbFootIkControlsModifierUtils::modifyInternal(*this, output, legData, numLegs);

    hkMonitorStream::getInstance().addTimerCommand("Et");
}
}   // namespace f4m_141ed7b60

// @f4 0x141ed7c40
namespace f4m_141ed7c40 {
// src: PC_PDB_2019 0x141ed7c40 hkbFootIkControlsModifier::hkbFootIkControlsModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
struct hkQuaternionf { __m128 q; };
extern const __declspec(align(16)) hkQuaternionf DAT_143828650;
class __declspec(align(16)) hkbFootIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbFootIkControlsModifier();
  char pad3[0x78];        // 0x58..0xd0
  hkQuaternionf m_alignWithGroundRotation; // 0xd0
  hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbFootIkControlsModifier::hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  _mm_store_ps((float*)&m_alignWithGroundRotation, _mm_load_ps((const float*)&DAT_143828650));
  if (f.m_finishing) m_flagByte = 0x4c;
}
}   // namespace f4m_141ed7c40

// @f4 0x141ed7cd0
namespace f4m_141ed7cd0 {
// src: PC_PDB_2019 0x141ed7cd0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141ed7cd0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_141ed7cd0
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141ed7cd0()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141ed7cd0
{
	char m_pad[0x18];
	RefHolder_141ed7cd0 m_ref;
	char m_tail[0x10];
};

template void hkArrayUtil::destruct<Elem_141ed7cd0>(Elem_141ed7cd0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141ed7cd0

// @f4 0x141ed7e40
namespace f4m_141ed7e40 {
// src: PC_PDB_2019 0x141ed7e40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141ed7e40
{
	char m_head[24];
	hkReferencedObject* m_ref;
	char m_tail[16];

	~Elem_141ed7e40()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ed7e40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141ed7e40, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141ed7e40
