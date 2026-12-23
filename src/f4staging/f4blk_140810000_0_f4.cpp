// src/f4staging/f4blk_140810000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x1408102b0
namespace f4m_1408102b0 {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  void Set(float vx, float vy, float vz, float vw) {
    x = vx;
    y = vy;
    z = vz;
    w = vw;
  }
  NiPoint4 &operator=(const NiPoint4 &r) {
    Set(r.x, r.y, r.z, r.w);
    return *this;
  }
};
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class BSTransformDeltaEvent {
public:
  NiTransform delta;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };
class BSReadWriteLock {
public:
  unsigned writer, state;
};
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);
class ReadGuard {
  BSReadWriteLock *lock;

public:
  ReadGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b10930(lock); }
  ~ReadGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
class AIProcess;
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern bool FUN_14000ab60(unsigned &, TESObjectREFR *&);
extern void FUN_140e483f0(AIProcess *, const NiPoint3 &, float);
extern float DAT_145b5b6d0;
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
  bool Contains(T value) const {
    for (unsigned i = 0; i < size; ++i)
      if (entries()[i] == value)
        return true;
    return false;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  SceneArray<BSTEventSource<BSTransformDeltaEvent> *> DeltaTransformSourceA;
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[8];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char timingAndSceneState[104];
  long uiProcessEventsLockCount;

private:
  virtual BSEventNotifyControl
  ProcessEvent(const BSTransformDeltaEvent &,
               BSTEventSource<BSTransformDeltaEvent> *);
};
extern void FUN_14080dda0(BGSSynchronizedAnimationInstance *);
// src: PC_PDB_2019 0x1408102b0
BSEventNotifyControl BGSSynchronizedAnimationInstance::ProcessEvent(
    const BSTransformDeltaEvent &arEvt,
    BSTEventSource<BSTransformDeltaEvent> *apSource) {
  bool moveActors = false;
  {
    ReadGuard guard(CharacterALock);
    CharacterData *current = CurSceneCharactersA.begin();
    CharacterData *end = CurSceneCharactersA.end();
    for (; current != end; ++current) {
      CharacterData &character = *current;
      if (character.DeltaTransformSourceA.Contains(apSource)) {
        character.UpdateDelta = arEvt.delta;
        if (static_cast<unsigned>(_InterlockedIncrement(
                &uiProcessEventsLockCount)) == CurSceneCharactersA.size)
          moveActors = true;
        TESObjectREFR *resolved = 0;
        FUN_14000ab60(character.hRefr, resolved);
        RefPtr owner;
        owner.ref = resolved;
        TESObjectREFR *spref = owner.ref;
        if (spref) {
          Actor *actor =
              spref->formType == 65 ? static_cast<Actor *>(spref) : 0;
          if (actor && actor->currentProcess)
            FUN_140e483f0(actor->currentProcess, arEvt.delta.translate,
                          DAT_145b5b6d0);
        }
      }
    }
  }
  if (moveActors)
    FUN_14080dda0(this);
  return Continue;
}
}   // namespace f4m_1408102b0

// @f4 0x140810500
namespace f4m_140810500 {
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
template<class T>class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Buffer>class BSTSDMTraits {public:typedef T value_type;};
template<class Traits>class BSTSingletonSDMBase:public Traits,public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T,template<class>class Op>class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {
public:BSTSingletonSDM(){DAT_1459d7608=static_cast<T*>(this);}
};
struct AnimationDataSetupEvent;struct AnimationDataCleanupEvent;
template<class E>class BSTEventSink {public:virtual ~BSTEventSink();};
template<class E>class BSTEventSource {
public:unsigned char eventSourceState[88];void RegisterSink(BSTEventSink<E>*);
};
class BSTGlobalEvent {
public:
    class KillSDMEventSource {};
    template<class E>class EventSource {
    public:EventSource(KillSDMEventSource*);unsigned char eventHeader[16];BSTEventSource<E> source;
    };
    unsigned char globalState[16];KillSDMEventSource killSource;
};
template<>class BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> {
public:EventSource(void*);unsigned char eventHeader[16];BSTEventSource<AnimationDataCleanupEvent> source;
};
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;
extern unsigned char DAT_1458cec90[],DAT_1458ced00[];
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class Allocator>class ArrayAllocatorInit:public Allocator {public:ArrayAllocatorInit(){FUN_141b10fd0(this);}};
class ArrayCountInit:public BSTArrayBase {public:ArrayCountInit(){FUN_141b10d00(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorInit<Allocator>,public ArrayCountInit {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class BGSSynchronizedAnimationInstance;
class BSReadWriteLock {public:unsigned int uiWriterThread;volatile unsigned int uiLock;BSReadWriteLock();};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
class BGSSynchronizedAnimationManager:public BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    virtual ~BGSSynchronizedAnimationManager();
    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance>,BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;int AtomicSyncLock;InitializedSpinLock InternalsLock;
    BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810500
BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager() {
    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* setup=DAT_1458cec78;
    if(!setup) {
        setup=new(DAT_1458cec90)BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&DAT_1458cec18->killSource);
        DAT_1458cec78=setup;
    }
    setup->source.RegisterSink(this);
    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* cleanup=DAT_1458cec80;
    if(!cleanup) {
        cleanup=new(DAT_1458ced00)BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&DAT_1458cec18->killSource);
        DAT_1458cec80=cleanup;
    }
    cleanup->source.RegisterSink(this);
}
}   // namespace f4m_140810500

// @f4 0x140810600
namespace f4m_140810600 {
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {};
};
extern char *DAT_1458cec78, *DAT_1458cec80;
extern void FUN_14002fce0(void *, void *), FUN_14002fb40(void *, void *);
extern void FUN_141b10fc0(BSTArrayBase *),
    FUN_141b11250(BSTArrayHeapAllocator *);
struct Instance {
  virtual ~Instance();
  volatile long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
};
struct InstancePtr {
  Instance *ptr;
  void Reset() {
    Instance *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~InstancePtr() {
    Instance *old = ptr;
    if (old)
      old->Release();
  }
};
struct IteratorBase {
  ~IteratorBase() {}
};
struct ArrayIterator : IteratorBase {
  InstancePtr *p;
  InstancePtr &operator*() const { return *p; }
  bool operator!=(const ArrayIterator &other) const { return p != other.p; }
  void operator++() { ++p; }
  explicit ArrayIterator(InstancePtr *q) : p(q) {}
};
struct Instances : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator begin() {
    InstancePtr *p = 0;
    if (size)
      p = static_cast<InstancePtr *>(data);
    return ArrayIterator(p);
  }
  ArrayIterator end() {
    return ArrayIterator(!size ? 0 : static_cast<InstancePtr *>(data) + size);
  }
  ~Instances() {
    Clear();
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  void Clear() {
    InstancePtr *p = static_cast<InstancePtr *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~InstancePtr();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
extern Instances DAT_145a588b8;
struct SubgraphIdentifier {
  unsigned __int64 value;
};
class SyncData;
extern void FUN_14081a5a0(const SubgraphIdentifier &, SyncData *const &);
struct SyncEntry {
  SubgraphIdentifier key;
  SyncData *value;
  SyncEntry *next;
};
struct Scene {
  char arena[0x40];
  char table[40];
};
extern void FUN_140817810(void *), FUN_140819340(void *, bool);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *),
    FUN_141b0f2e0(void *, void *, bool);
inline void freeStorage(void *p) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(DAT_1438cc980, p, false);
}
struct SceneEntry {
  unsigned __int64 key;
  Scene *value;
  SceneEntry *next;
};
extern unsigned DAT_14374bb7c, DAT_14374bb80, DAT_14374bb84, DAT_14374bbac;
struct FreeSlots {
  unsigned count, index;
};
extern FreeSlots DAT_14374bbb0;
extern SyncEntry *DAT_14374bb98;
extern SceneEntry *DAT_14374bbc8;
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
struct Singleton {
  ~Singleton() { DAT_1459d7608 = 0; }
};
class BGSSynchronizedAnimationManager
    : public Singleton,
      public BSTEventSink<AnimationDataSetupEvent>,
      public BSTEventSink<AnimationDataCleanupEvent> {
public:
  void *singleton;
  Instances CurrentSynchAnimA;
  virtual ~BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810600
BGSSynchronizedAnimationManager::~BGSSynchronizedAnimationManager() {
  if (DAT_1458cec78)
    FUN_14002fce0(DAT_1458cec78 + 16,
                  static_cast<BSTEventSink<AnimationDataSetupEvent> *>(this));
  if (DAT_1458cec80)
    FUN_14002fb40(DAT_1458cec80 + 16,
                  static_cast<BSTEventSink<AnimationDataCleanupEvent> *>(this));
  for (auto &p : CurrentSynchAnimA)
    p.Reset();
  CurrentSynchAnimA.Clear();
  DAT_145a588b8.Clear();
  SyncEntry *sync = DAT_14374bb98;
  if (sync) {
    for (unsigned n = DAT_14374bb7c; n; ++sync) {
      --n;
      if (sync->next) {
        FUN_14081a5a0(sync->key, sync->value);
        sync->next = 0;
      }
    }
  } else
    DAT_14374bb7c = 0;
  DAT_14374bb80 = DAT_14374bb7c;
  DAT_14374bb84 = DAT_14374bb7c;
  SceneEntry *entry = DAT_14374bbc8;
  if (entry) {
    for (unsigned n = DAT_14374bbac; n; ++entry) {
      --n;
      if (entry->next) {
        Scene *scene = entry->value;
        if (scene) {
          FUN_140817810(scene->table);
          FUN_140819340(scene, true);
          freeStorage(scene);
        }
        entry->next = 0;
      }
    }
    freeStorage(DAT_14374bbc8);
    DAT_14374bbc8 = 0;
  }
  DAT_14374bbac = 0;
  DAT_14374bbb0.count = DAT_14374bbb0.index = 0;
}
}   // namespace f4m_140810600
