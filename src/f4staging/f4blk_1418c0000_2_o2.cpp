// src/f4staging/f4blk_1418c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c2060
namespace f4m_1418c2060 {
struct ItemArray_1418c2060 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    int count;
};

void FUN_14187e680(void* item);

void FUN_1418c2060(ItemArray_1418c2060* array)
{
    int count = array->count;
    for (int i = 0; i < count; ++i) {
        FUN_14187e680(array->items[i]);
    }
}
}   // namespace f4m_1418c2060

// @f4 0x1418c20b0
namespace f4m_1418c20b0 {
void FUN_14187e9c0(void* item, int arg);

struct Container_1418c20b0 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    void** items;               
    int count;                  
};

void FUN_1418c20b0(Container_1418c20b0* container)
{
    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        FUN_14187e9c0(container->items[i], 0);
    }
}
}   // namespace f4m_1418c20b0

// @f4 0x1418c2100
namespace f4m_1418c2100 {
struct PtrArray_1418c2100 {
    void** data;        
    uint32_t size;      
    uint32_t capacity;  
};

struct PtrArrayOwner_1418c2100 {
    uint8_t unk00[0x30];
    PtrArray_1418c2100 array;  
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, PtrArray_1418c2100* array, uint32_t allocatorTag);

void FUN_1418c2100(PtrArrayOwner_1418c2100* owner, void* value)
{
    PtrArray_1418c2100* array = &owner->array;

    if (array->size == (array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace f4m_1418c2100

// @f4 0x1418c21c0
namespace f4m_1418c21c0 {
struct Obj_1418c21c0
{
    char pad[48];
    char f;
    void* FUN_1418c21c0();
};

void* Obj_1418c21c0::FUN_1418c21c0()
{
    return &f;
}
}   // namespace f4m_1418c21c0

// @f4 0x1418c21d0
namespace f4m_1418c21d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];  // "Et"
extern const char DAT_142dcfe58[];  // "TthkbWorld::step"
extern unsigned DAT_145b02f18;

struct hkJobQueue;
struct hkThreadPool;

class hkbWorld  // src: PC_PDB_2019 0x1418c21d0
{
public:
    virtual void step(float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool);  // src: PC_PDB_2019 0x1418c21d0
};

extern "C" {
void FUN_1418c22b0(hkbWorld* world, float deltaTime);                              // hkbWorld::stepSingleThreaded
void FUN_1418c2540(hkbWorld* world, float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool);  // hkbWorld::stepMultithreaded
}

void hkbWorld::step(float deltaTime, hkJobQueue* jobQueue, hkThreadPool* threadPool)  // src: PC_PDB_2019 0x1418c21d0
{
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(DAT_145b02f18);
    unsigned __int64* cur = (unsigned __int64*)pValue[1];
    if ((unsigned __int64)cur < pValue[3])
    {
        *cur = (unsigned __int64)DAT_142dcfe58;
        unsigned __int64 cycle = __rdtsc();
        unsigned __int64* next = cur + 2;
        *((unsigned int*)next - 2) = (unsigned int)cycle;
        pValue[1] = (unsigned __int64)next;
    }

    if (jobQueue != nullptr && threadPool != nullptr)
        FUN_1418c2540(this, deltaTime, jobQueue, threadPool);
    else
        FUN_1418c22b0(this, deltaTime);

    pValue = (unsigned __int64*)TlsGetValue(DAT_145b02f18);
    cur = (unsigned __int64*)pValue[1];
    if ((unsigned __int64)cur < pValue[3])
    {
        *cur = (unsigned __int64)DAT_142c630d0;
        unsigned __int64 cycle = __rdtsc();
        unsigned __int64* next = cur + 2;
        *((unsigned int*)next - 2) = (unsigned int)cycle;
        pValue[1] = (unsigned __int64)next;
    }
}
}   // namespace f4m_1418c21d0

// @f4 0x1418c22b0
namespace f4m_1418c22b0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) throw() {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() throw() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

class hkbCharacter;
class hkbBehaviorGraph;

class hkbContext {
public:
    char m_data[0x60];
};

class hkbGeneratorOutput {
public:
    char m_data[0x10];
};

class hkbBehaviorGraph {
public:
    void generate(const hkbContext &context, hkbGeneratorOutput &output, bool setCharacterPose, float timeOffset,
                  bool doUpdateActiveNodesFirst);
};

class hkbWorldListener {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void postGenerateCallback(hkbCharacter *character, float deltaTime);
};

class hkbPhysicsInterface {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void postStep();
};

struct hkbGenerateWorkingData {
    char m_pad[0x10];
    hkbBehaviorGraph *m_behavior;
    char m_pad2[0x60 - 0x18];
};

struct hkbStepWorkingData {
    hkbContext *m_contexts;
    hkbGeneratorOutput *m_generatorOutputs;
    hkbGenerateWorkingData *m_generateWorkingData;
    hkInt32 m_numCharacters;
    hkReal m_deltaTime;
};

class hkbWorld : public hkReferencedObject {
public:
    void stepSingleThreaded(hkReal deltaTime);

protected:
    void allocateWorkingData(hkReal deltaTime);
    void deallocateWorkingData();
    void updateAllCharacters(hkReal deltaTime);
    void applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                             int numCharacters);
    void copyPoseToCharacters(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                              int numCharacters);
    void transferSharedEvents();

public:
    hkArray<hkRefPtr<hkReferencedObject> > m_sceneModifiers;
    hkArray<hkbCharacter *> m_characters;
    hkArray<hkbWorldListener *> m_listeners;
    char m_pad[0xf8 - 0x40];
    hkbPhysicsInterface *m_physicsInterface;
    hkbStepWorkingData *m_workingData;
    char m_pad2[0x12c - 0x108];
    hkReal m_deltaTime;
    hkUint8 m_simulationState;
};

// src: PC_PDB_2019 0x1418c22b0
void hkbWorld::stepSingleThreaded(hkReal deltaTime) {
    if (m_simulationState != 1 && m_simulationState != 3) {
        m_deltaTime = deltaTime;
        hkMonitorStream::getInstance().timer("TtstepSt");
        allocateWorkingData(deltaTime);
        updateAllCharacters(deltaTime);
        for (int i = 0; i < m_workingData->m_numCharacters; i++) {
            m_workingData->m_generateWorkingData[i].m_behavior->generate(
                m_workingData->m_contexts[i], m_workingData->m_generatorOutputs[i], false, 0.0f, false);
        }
        applySceneModifiers(m_workingData->m_contexts, m_workingData->m_generatorOutputs,
                            m_workingData->m_deltaTime, m_workingData->m_numCharacters);
        copyPoseToCharacters(m_workingData->m_contexts, m_workingData->m_generatorOutputs, deltaTime,
                             m_workingData->m_numCharacters);
        transferSharedEvents();
        deallocateWorkingData();
        if (m_simulationState == 2)
            m_simulationState = 1;
        if (m_physicsInterface)
            m_physicsInterface->postStep();
        hkMonitorStream::getInstance().timer(DAT_142c630d0);
    }
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); i++) {
        for (int j = 0; j < m_characters.getSize(); j++)
            m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_1418c22b0

// @f4 0x1418c2540
namespace f4m_1418c2540 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x12c];
    float m12c;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object3
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

extern int DAT_145b02f18;
extern unsigned char DAT_142dba830[];
extern unsigned char DAT_142dcfe90[];
extern unsigned char DAT_142dcfeb0[];
extern unsigned char DAT_142dcfeb8[];
extern unsigned char DAT_142dcfec8[];
extern unsigned char DAT_142dcfed8[];
extern void* DAT_142c175d0[];

void FUN_1418c2730(Object*, float);
unsigned char FUN_1418c2790(Object*, void*);
void FUN_1418efc60(void*, unsigned char);

void FUN_1418c2540(Object* apArg1, float apArg2, void* apArg3, Object4* apArg4)
{
    Object2* tls;
    Object3* entry;
    uint64_t stamp;
    unsigned char more;

    apArg1->m12c = apArg2;

    tls = (Object2*)((void* (*)(int))DAT_142c175d0[0])(DAT_145b02f18);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = (void*)DAT_142dcfe90;
        entry->m10 = (void*)DAT_142dcfeb0;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x18);
    }

    FUN_1418c2730(apArg1, apArg2);

    tls = (Object2*)((void* (*)(int))DAT_142c175d0[0])(DAT_145b02f18);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = (void*)DAT_142dcfeb8;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }

    int count = 0;
    more = FUN_1418c2790(apArg1, apArg3);
    if (more != 0)
    {
        void* stage2 = (void*)DAT_142dcfec8;
        void* stage3 = (void*)DAT_142dcfed8;
        do
        {
            apArg4->vf4(apArg3, 15);
            FUN_1418efc60(apArg3, 1);
            apArg4->vf7();
            count = count + 1;
            if (count == 1)
            {
                tls = (Object2*)((void* (*)(int))DAT_142c175d0[0])(DAT_145b02f18);
                entry = tls->m8;
                if ((void*)entry < (void*)tls->m18)
                {
                    entry->m0 = stage2;
                    stamp = __rdtsc();
                    entry->m8 = (int)stamp;
                    tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
                }
            }
            else if (count == 2)
            {
                tls = (Object2*)((void* (*)(int))DAT_142c175d0[0])(DAT_145b02f18);
                entry = tls->m8;
                if ((void*)entry < (void*)tls->m18)
                {
                    entry->m0 = stage3;
                    stamp = __rdtsc();
                    entry->m8 = (int)stamp;
                    tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
                }
            }
            more = FUN_1418c2790(apArg1, apArg3);
        } while (more != 0);
    }

    tls = (Object2*)((void* (*)(int))DAT_142c175d0[0])(DAT_145b02f18);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        entry->m0 = DAT_142dba830;
        stamp = __rdtsc();
        entry->m8 = (int)stamp;
        tls->m8 = (Object3*)((uint8_t*)entry + 0x10);
    }
}
}   // namespace f4m_1418c2540

// @f4 0x1418c2730
namespace f4m_1418c2730 {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
    unsigned char m119; // +0x119
};

void FUN_1418c2e00(void*);
void FUN_1418c34d0(void*, float);

void FUN_1418c2730(Object* apArg1, float apArg2)
{
    FUN_1418c2e00(apArg1);
    if (apArg1->m118 != 0)
    {
        apArg1->m119 = 1;
        return;
    }
    FUN_1418c34d0(apArg1, apArg2);
    apArg1->m119 = 2;
}
}   // namespace f4m_1418c2730

// @f4 0x1418c2790
namespace f4m_1418c2790 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};
class hkbCharacter;
class hkbGeneratorOutput;
class hkbContext {
public:
  hkbCharacter *m_character;
  char state[88];
};
struct hkbGenerateWorkingData {
  char state[96];
};
class hkbBehaviorGraph;
class hkbEvent;
class hkbWorldListener {
public:
  virtual ~hkbWorldListener();
  virtual void characterAddedCallback(hkbCharacter *);
  virtual void characterRemovedCallback(hkbCharacter *);
  virtual void characterBehaviorChangedCallback(hkbCharacter *,
                                                hkbBehaviorGraph *);
  virtual void activeNodesChangedCallback(hkbCharacter *);
  virtual void characterActivatedCallback(hkbCharacter *);
  virtual void characterDeactivatedCallback(hkbCharacter *);
  virtual void eventRaisedCallback(hkbCharacter *, const hkbEvent &, bool);
  virtual void postGenerateCallback(hkbCharacter *, float);
};
class hkbPhysicsInterface : public hkReferencedObject {
public:
  virtual class hkbRagdollInterface *
  createRagdollInterface(const class hkbCharacterSetup *,
                         const class hkRootLevelContainer &) const = 0;
  virtual class hkbCharacterController *createCharacterController(
      const struct hkbCharacterControllerSetup &,
      const struct hkbCharacterControllerInstanceSetup &) const = 0;
  virtual class hkbRagdollController *createRagdollController(
      const struct hkbRagdollControllerSetup &,
      const struct hkbRagdollControllerInstanceSetup &) const = 0;
  virtual hkBool isRigidBodyInWorld(void *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned, unsigned) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame();
};
struct __declspec(align(16)) hkbBehaviorJob {
  unsigned char subType, type, spu;
  unsigned short size;
  short threadAffinity;
  void *internal;
  hkbGenerateWorkingData *m_behaviorGenerateData;
  hkbBehaviorJob(unsigned char sub, unsigned short bytes)
      : subType(sub), type(7), spu(2), size(bytes), threadAffinity(-1),
        m_behaviorGenerateData(0) {}
};
struct hkbUpdateCharacterJob : hkbBehaviorJob {
  __declspec(align(16)) hkbCharacter &m_character;
  hkbContext &m_context;
  float m_deltaTime;
  hkbUpdateCharacterJob(hkbCharacter &character, hkbContext &context,
                        float deltaTime)
      : hkbBehaviorJob(2, sizeof(*this)), m_character(character),
        m_context(context), m_deltaTime(deltaTime) {}
};
class hkJobQueue {
public:
  struct JobQueueEntry {};
  enum JobPriority { HIGH, LOW };
  void addJob(JobQueueEntry &, JobPriority);
  void add(hkbBehaviorJob &job) {
    addJob(reinterpret_cast<JobQueueEntry &>(job), LOW);
  }
};
class hkbWorld {
  struct StepWorkingData {
    hkbContext *m_contexts;
    hkbGeneratorOutput *m_generatorOutputs;
    hkbGenerateWorkingData *m_generateWorkingData;
    int m_numCharacters;
    float m_deltaTime;
  };
  char sceneState[32];
  hkArray<hkbCharacter *> m_characters;
  hkArray<hkbWorldListener *> m_listeners;
  char linkersAndAttachments[184];
  hkbPhysicsInterface *m_physicsInterface;
  StepWorkingData *m_workingData;
  char eventState[16];
  hkBool m_enableMultithreadedUpdate;
  signed char m_multithreadingStage;
  hkBool m_isMultithreading;
  char stateAndTiming[21];
  unsigned char m_simulationState;

protected:
  void applySceneModifiers(hkbContext *, hkbGeneratorOutput *, float, int);
  void copyPoseToCharacters(hkbContext *, hkbGeneratorOutput *, float, int);
  void transferSharedEvents();
  void deallocateWorkingData();

public:
  bool getMoreJobsMultithreaded(hkJobQueue &);
};

// src: PC_PDB_2019 0x1418c2790
bool hkbWorld::getMoreJobsMultithreaded(hkJobQueue &jobQueue) {
  switch (m_multithreadingStage) {
  case 0:
    m_isMultithreading = false;
    return false;
  case 1:
    m_isMultithreading = true;
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbCharacter &character = *m_workingData->m_contexts[i].m_character;
      hkbUpdateCharacterJob job(character, m_workingData->m_contexts[i],
                                m_workingData->m_deltaTime);
      jobQueue.add(job);
    }
    break;
  case 2:
    m_isMultithreading = true;
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      hkbBehaviorJob job(0, sizeof(hkbBehaviorJob));
      job.m_behaviorGenerateData = &m_workingData->m_generateWorkingData[i];
      jobQueue.add(job);
    }
    break;
  case 3: {
    m_isMultithreading = false;
    float deltaTime = m_workingData->m_deltaTime;
    applySceneModifiers(m_workingData->m_contexts,
                        m_workingData->m_generatorOutputs, deltaTime,
                        m_workingData->m_numCharacters);
    copyPoseToCharacters(m_workingData->m_contexts,
                         m_workingData->m_generatorOutputs, deltaTime,
                         m_workingData->m_numCharacters);
    transferSharedEvents();
    deallocateWorkingData();
    if (m_simulationState == 2)
      m_simulationState = 1;
    if (m_physicsInterface)
      m_physicsInterface->endFrame();
    hkMonitorStream::getInstance().timer("TtpostGenCb");
    for (int i = 0; i < m_listeners.getSize(); ++i)
      for (int j = 0; j < m_characters.getSize(); ++j)
        m_listeners[i]->postGenerateCallback(m_characters[j], deltaTime);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    m_multithreadingStage = 0;
    return false;
  }
  }
  ++m_multithreadingStage;
  return true;
}
}   // namespace f4m_1418c2790

// @f4 0x1418c2ad0
namespace f4m_1418c2ad0 {
// src: PC_PDB_2019 0x1418c2ad0
class __declspec(novtable) hkReferencedObject
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void deleteThisReferencedObject() const throw(); // slot 3

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            do
            {
                old = m_countAndSize;
            } while (_InterlockedCompareExchange(&m_countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&m_countAndSize, updated, old) != old);
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize; // +0x08
        struct
        {
            unsigned short m_referenceCount;  // +0x08
            unsigned short m_memSize;         // +0x0a
        };
    };
};

template <class TYPE> class hkRefPtr
{
public:
    __forceinline void operator=(TYPE* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    operator TYPE*() const { return m_pntr; }
    TYPE* operator->() const { return m_pntr; }
    TYPE* m_pntr;
};

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

class hkbPhysicsInterface : public hkReferencedObject {};

class hkbSceneModifier : public hkReferencedObject
{
public:
    enum { FOOT_IK = 2, HAND_IK = 5 };
};
class hkbFootIkSceneModifier : public hkbSceneModifier
{
public:
    hkbPhysicsInterface* m_physicsInterface; // +0x10
};
class hkbHandIkSceneModifier : public hkbSceneModifier
{
public:
    hkbPhysicsInterface* m_physicsInterface; // +0x10
};

class hkbAttachmentManager
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);
};

class hkbWorld : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);
    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers; // +0x10
    char pad20[0xf0 - 0x20];
    hkbAttachmentManager* m_attachmentManager;             // +0xf0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;      // +0xf8
};

void hkbWorld::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
    if (m_attachmentManager)
        m_attachmentManager->setPhysicsInterface(physicsInterface);
    if (m_sceneModifiers.getSize() > 0)
    {
        static_cast<hkbFootIkSceneModifier*>((hkbSceneModifier*)m_sceneModifiers[hkbSceneModifier::FOOT_IK])->m_physicsInterface = m_physicsInterface;
        static_cast<hkbHandIkSceneModifier*>((hkbSceneModifier*)m_sceneModifiers[hkbSceneModifier::HAND_IK])->m_physicsInterface = m_physicsInterface;
    }
}
}   // namespace f4m_1418c2ad0

// @f4 0x1418c2d20
namespace f4m_1418c2d20 {
struct SubObject_1418c2d20;

struct Owner_1418c2d20
{
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    void* unk48;                       
    void* unk50;                       
    void* unk58;                       
    void* unk60;                       
    void* unk68;                       
    void* unk70;                       
    void* unk78;                       
    SubObject_1418c2d20* unk80;        
};

struct SubObject_1418c2d20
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
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint64_t unke0;   
    uint64_t unke8;   
    uint64_t unkf0;   
    uint64_t unkf8;   
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint64_t unk130;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1a0;  
    uint8_t unk1a8;   
    uint8_t unk1a9;   
    uint8_t unk1aa;   
    uint8_t enabled;  
};

void FUN_1418b1e00(Owner_1418c2d20* owner);
void FUN_1418b34e0(SubObject_1418c2d20* sub);

void FUN_1418c2d20(void* unused, Owner_1418c2d20* owner)
{
    SubObject_1418c2d20* sub = owner->unk80;
    if (sub != 0 && sub->enabled != 0)
    {
        FUN_1418b1e00(owner);
        FUN_1418b34e0(sub);
    }
}
}   // namespace f4m_1418c2d20

// @f4 0x1418c2d60
namespace f4m_1418c2d60 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_1417c8e30(void*, void*, __int64);

void FUN_1418c2d60(Object* apArg1, void* apArg2)
{
    FUN_1417c8e30(&apArg1->m50, apArg2, -1);
}
}   // namespace f4m_1418c2d60

// @f4 0x1418c2d80
namespace f4m_1418c2d80 {
struct HandleArray_1418c2d80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t* items;     
    int32_t count;       
};

uint64_t FUN_1418c2d80(const HandleArray_1418c2d80* array, int32_t index)
{
    if (index < 0 || index >= array->count)
        return 0;
    return array->items[index] & 0xfffffffffffffffe;
}
}   // namespace f4m_1418c2d80

// @f4 0x1418c2db0
namespace f4m_1418c2db0 {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};
template <class OPS, class A>
class hkCachedHashMap {
public:
    uintptr_t getWithDefault(uintptr_t key, uintptr_t def) const;
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};
class hkbSymbolLinker : public hkReferencedObject {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;   // 10
    uint64_t unk20;
};
class hkbWorld : public hkReferencedObject {
public:
    int getVariableId(const char* name) const;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hkbSymbolLinker m_variableLinker;   // 68
};

// src: PC_PDB_2019 0x1418c2db0
int hkbWorld::getVariableId(const char* name) const {
    return static_cast<int>(m_variableLinker.m_nameToIdMap.getWithDefault(reinterpret_cast<uintptr_t>(name), static_cast<uintptr_t>(-1)));
}
}   // namespace f4m_1418c2db0

// @f4 0x1418c2dd0
namespace f4m_1418c2dd0 {
struct HandleArray_1418c2dd0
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t* items;   
    int32_t count;     
};

uint64_t FUN_1418c2dd0(HandleArray_1418c2dd0* array, int32_t index)
{
    if (index < 0 || index >= array->count)
        return 0;
    return array->items[index] & 0xfffffffffffffffe;
}
}   // namespace f4m_1418c2dd0
