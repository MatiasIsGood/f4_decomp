// src/f4staging/f4blk_141610000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14161c1b0
namespace f4m_14161c1b0 {
class hkbContext;
class hkbStateMachine;
struct ContourID;
extern void FUN_1414a5bd0(ContourID *) throw();
struct ContourID {
  unsigned __int64 value;
  ContourID() { FUN_1414a5bd0(this); }
};
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41d70(BSFixedString *, const BSFixedString &) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern unsigned FUN_141b42170(const BSFixedString *) throw();
struct ContourName : BSFixedString {
  ContourName() { FUN_141b41ca0(this); }
  ContourName(const ContourName &rhs) { FUN_141b41d70(this, rhs); }
  ~ContourName() { FUN_141b41e60(this); }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned localBuffer : 1;
  union {
    void *heap;
    unsigned char local[N];
  };
  void *buffer() { return localBuffer ? local : heap; }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return static_cast<T *>(this->buffer()); }
  T *begin() { return size ? data() : 0; }
  unsigned Add(const T &) throw();
  bool Insert(unsigned, const T &) throw();
  bool Insert(T *position, const T &value) {
    return Insert(static_cast<unsigned>(position - data()), value);
  }
  void Clear() {
    if (data()) {
      unsigned count = size;
      T *first = data();
      for (unsigned i = 0; i < count; ++i)
        first[i].~T();
      size = 0;
    }
  }
};
struct BSMovementDataChangedEvent {};
template <class E> class BSTEventSource {
public:
  void Notify(const E &) throw();
};
class BShkbAnimationGraph {
public:
  struct PushedSpeedContourInfo {
    ContourID stateMachine;
    ContourName name;
    bool active;
    bool operator!=(const PushedSpeedContourInfo &rhs) const {
      return stateMachine.value != rhs.stateMachine.value ||
             name.pData != rhs.name.pData;
    }
    PushedSpeedContourInfo() : active(true) {}
  };
  char graphBase[0xc0];
  BSTEventSource<BSMovementDataChangedEvent> movementEvents;
  char characterState[0x328 - 0xc1];
  BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
      SpeedContourQueueA;
  char graphState[0x3c3 - 0x350];
  bool bIsInLoad;
  void PushSpeedContour(const hkbContext &arContextC,
                        const hkbStateMachine &arStateMachineC);

private:
  bool RemoveStateMachineFromContourQueue(const hkbContext &,
                                          const hkbStateMachine &,
                                          PushedSpeedContourInfo &) throw();
};

// src: PC_PDB_2019 0x14161c1b0
void BShkbAnimationGraph::PushSpeedContour(
    const hkbContext &arContextC, const hkbStateMachine &arStateMachineC) {
  PushedSpeedContourInfo currentContour(SpeedContourQueueA.size
                                            ? SpeedContourQueueA.data()[0]
                                            : PushedSpeedContourInfo());
  PushedSpeedContourInfo contourInfo;
  if (RemoveStateMachineFromContourQueue(arContextC, arStateMachineC,
                                         contourInfo)) {
    if (SpeedContourQueueA.size == 1 && !SpeedContourQueueA.data()[0].active)
      SpeedContourQueueA.Clear();
    if (!SpeedContourQueueA.size)
      SpeedContourQueueA.Add(contourInfo);
    else
      SpeedContourQueueA.Insert(SpeedContourQueueA.begin(), contourInfo);
    if (!currentContour.stateMachine.value ||
        !FUN_141b42170(&currentContour.name) ||
        currentContour != SpeedContourQueueA.data()[0]) {
      if (!bIsInLoad) {
        BSMovementDataChangedEvent event;
        movementEvents.Notify(event);
      }
    }
  }
}
}   // namespace f4m_14161c1b0

// @f4 0x14161ca50
namespace f4m_14161ca50 {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton {
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& graph);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

struct hkbContext {
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();
    uint8_t unk000[0x60];
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

class hkbCharacter {
public:
    uint8_t unk000[0x8];
};

struct PhysicsWorld14161ca50 {
    uint8_t unk000[0x30];
    hkbPhysicsInterface* physicsInterface;
};

struct BehaviorGraph14161ca50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void update(hkbContext* context, float deltaTime);
};

class BShkbAnimationGraph {
public:
    uint8_t unk000[0x1c8];
    hkbCharacter character;
    uint8_t unk1d0[0x188];
    BSSpinLock swapDataLock;
    uint8_t unk360[0x18];
    BehaviorGraph14161ca50* behaviorGraph;
    uint8_t unk380[0x38];
    PhysicsWorld14161ca50* physicsWorld;
    uint8_t unk3c0[0xa];
    bool queuedRelink;
    uint8_t unk3cb[5];

    void FUN_14161ca50(float afDeltaTime);
};

struct TlsGuard {
    uint32_t saved;
    TlsGuard(uint32_t val) : saved(DAT_146a8c9c0) {
        DAT_146a8c9c0 = val;
    }
    ~TlsGuard() {
        DAT_146a8c9c0 = saved;
    }
};

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* l) : lock(l) {
        lock->Lock(0);
    }
    ~SpinLockGuard() {
        if (lock)
            lock->Unlock();
    }
};

void BShkbAnimationGraph::FUN_14161ca50(float afDeltaTime)
{
    TlsGuard guard(0x73);

    hkbContext context(
        &character,
        physicsWorld ? physicsWorld->physicsInterface : 0,
        0);

    {
        SpinLockGuard lock(&swapDataLock);
        behaviorGraph->update(&context, afDeltaTime);
    }

    if (queuedRelink)
    {
        DAT_145a58600->PerformQueuedGlobalTransitionRelink(*this);
        queuedRelink = false;
    }
}
}   // namespace f4m_14161ca50

// @f4 0x14161cb60
namespace f4m_14161cb60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Entry
{
    uint8_t pad0[0x2];
    uint16_t m2;
    uint8_t pad4[0x4];
    int m8;
    uint8_t mc;
};

struct Object4
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x8];
    Entry m10[1];
    uint8_t pad20[0x18];
    int m38;
};

struct Object3
{
    Object4* m0;
    Entry& getTrack(int i) { return m0->m10[i]; }
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30;
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x34];
    short m34;
};

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual unsigned char vf19();
    void FUN_14161cb60();
    uint8_t pad8[0x1c0];
    unsigned char m1c8;
    uint8_t pad1c9[0x2f];
    Object6* m1f8;
    uint8_t pad200[0x40];
    Object5* m240;
    uint8_t pad248[0x58];
    unsigned char m2a0;
    uint8_t pad2a1[0xbf];
    unsigned char m360;
    uint8_t pad361[0x17];
    void* m378;
    uint8_t pad380[0x10];
    Object3* m390;
    uint8_t pad398[0x20];
    Object2* m3b8;
    unsigned short m3c0;
};

void* FUN_14161d3a0(Object*, void*);
void* FUN_14161d9a0(Object*, int, int);
void* FUN_141627e00(void*, int, void*);
void* FUN_141704940(void*, void*, int, void*);
void* FUN_141720530(void*, void*, void*, int) throw();
void* FUN_1417205b0(void*) throw();
void* FUN_14173c880(void*, void*, void*, int, float, unsigned char) throw();

struct hkbContext
{
    uint8_t data[96];
    hkbContext(void* a, void* b, int c) throw() { FUN_141720530(this, a, b, c); }
    ~hkbContext() throw() { FUN_1417205b0(this); }
};

void Object::FUN_14161cb60()
{
    hkbContext context(&m1c8, m3b8 != 0 ? m3b8->m30 : 0, 0);
    if (m390 != 0)
    {
        Object3* value4 = m390;
        for (int i = 0; i < value4->m0->m4; i++)
        {
            value4->getTrack(i).m8 = 0;
            value4->getTrack(i).mc &= 0xfc;
            if ((value4->getTrack(i).mc & 0xc) != 0)
            {
                value4->getTrack(i).m2 = 0;
            }
        }
        FUN_141627e00(m390, m3c0, m240->m20);
        FUN_14173c880(m378, &context, m390, 0, 0.0f, 0);
    }
    m390->m0->m38 = 0x3f800000;
    FUN_14161d3a0(this, m390);
    FUN_14161d9a0(this, m3c0, 0);
    unsigned char result6 = vf19();
    if (result6 == 0 && m3c0 != 0)
    {
        FUN_141704940((uint8_t*)m1f8->m0 + m1f8->m0->m34, &m2a0, m3c0, &m360);
    }
}
}   // namespace f4m_14161cb60
