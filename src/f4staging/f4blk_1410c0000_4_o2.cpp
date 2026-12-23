// src/f4staging/f4blk_1410c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x1410c4040
namespace f4m_1410c4040 {
extern "C" float FUN_141b12ec0();

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef float (*VFunc)(void* self);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
};

// src: reasoned name — compares the object's value with the global one.
int FUN_1410c4040(Self* self, Object* object)
{
    float a = ((VFunc*)*(void***)object)[10](object);
    float b = FUN_141b12ec0();
    return a >= b;
}
}   // namespace f4m_1410c4040

// @f4 0x1410c4080
namespace f4m_1410c4080 {
struct Match
{
    uint64_t unknown000;
};

struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual Match* unknown048();
};

struct Object : ObjectBase
{
    uint8_t unknown008[0x18];
    uint32_t unknown020;
};

Match* FUN_140871640(Object* object);

bool FUN_1410c4080(Object* object)
{
    bool result = true;
    Match* other = FUN_140871640(object);
    Match* match = object->unknown048();
    if (match->unknown000 != other->unknown000)
        result = false;
    if (object->unknown020 != 2)
        result = false;
    return result;
}
}   // namespace f4m_1410c4080

// @f4 0x1410c40e0
namespace f4m_1410c40e0 {
// src: PC_PDB_2019 0x1410c40e0 (declaration types; members are read and written at byte offsets)

class CombatBehaviorTreeNode1410c40e0 {
public:
    uint8_t unk00[0x10];
    BSTArrayHeapAllocator childAllocator;  // 10
    BSTArrayBase children;                 // 20: child count
};

class CombatBehaviorThread {
public:
    enum { kAscending = 1 };

    void Ascend();
    void Descend(uint32_t childIndex);

    uint8_t unk000[0x138];
    CombatBehaviorTreeNode1410c40e0* currentNode;  // 138
    uint8_t unk140[0x148 - 0x140];
    uint32_t state;  // 148
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the combat behavior thread running on this thread

class CombatBehaviorLoop {
public:
    void Update();

    uint32_t childIndex;  // 00
};

void CombatBehaviorLoop::Update()
{
    if (DAT_146a8c8f0->state == CombatBehaviorThread::kAscending) {
        DAT_146a8c8f0->Ascend();
        return;
    }
    ++childIndex;
    uint32_t childCount = DAT_146a8c8f0->currentNode->children.size;
    if (childCount && childIndex >= childCount) {
        childIndex %= childCount;
    }
    DAT_146a8c8f0->Descend(childIndex);
}
}   // namespace f4m_1410c40e0

// @f4 0x1410c4150
namespace f4m_1410c4150 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* block, int mode);
void FUN_1410c7810(void* item);
void FUN_141b10fc0(void* allocator);
void FUN_141b11250(void* array);

struct Array_1410c4150
{
    void** data;       
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t size;     
    uint32_t unk14;
};

void FUN_1410c4150(Array_1410c4150* array)
{
    for (uint32_t i = 0; i < array->size; ++i)
    {
        void* item = array->data[i];
        if (item)
        {
            FUN_1410c7810(item);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, item, 0);
        }
    }

    if (array->data)
    {
        ((BSTArrayHeapAllocator*)array)->Deallocate();
        array->size = 0;
    }

    FUN_141b10fc0(&array->size);
    FUN_141b11250(array);
}
}   // namespace f4m_1410c4150

// @f4 0x1410c4200
namespace f4m_1410c4200 {
class CombatBehavior;
class CombatBehaviorThread;
void FUN_1410c4200(uint8_t *self);
class CombatBehavior {
    friend void FUN_1410c4200(uint8_t *self);
protected:
    CombatBehaviorThread * CreateChildThread(unsigned int, bool) const;
};

extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
extern __declspec(thread) int64_t DAT_146a8c8f0;

void FUN_1410bfd60(uint8_t *, uint8_t *);
uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool FUN_141b10f40(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

void FUN_1410c4200(uint8_t *self)
{
    uint32_t *v1;
    uint64_t *v2;
    int64_t v3;
    uint32_t v4;
    uint8_t *v5;
    uint32_t v6;
    struct { uint8_t **f0; uint8_t *f1; } m_s38;

    v3 = *(int64_t *)(DAT_146a8c8f0 + 0x138);
    v6 = *(int *)(self + 0x10) + *(int *)(v3 + 0x20);
    if (v6 > *(uint32_t *)(self + 8)) {
        m_s38.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s38.f1 = self;
        FUN_141b10f40((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0,*(uint32_t *)(self + 8), v6,8);
    }
    for (v6 = 0; v6 < *(uint32_t *)(v3 + 0x20); v6 = v6 + 1) {
        v5 = ((uint8_t *)(((CombatBehavior *)((uint8_t *)self))->CreateChildThread(v6, false)));
        m_s38.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s38.f1 = self;
        v4 = FUN_141b10d80((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0, acc_8_1((uint8_t *)(self)),8);
        m_s38.f0 = (uint8_t **)(&DAT_142c496c8);
        if ((v4 != 0xffffffff) && (v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)v4 * 8), v2 != (uint64_t *)0x0)) {
            *v2 = (uint64_t)(v5);
        }
    }
    v3 = DAT_146a8c8f0;
    FUN_1410bfd60(*(uint8_t **)(v3 + 0x158), (uint8_t *)self);
    v1 = (uint32_t *)(v3 + 0x150);
    *v1 = *v1 | 1;
    return;
}
}   // namespace f4m_1410c4200

// @f4 0x1410c4330
namespace f4m_1410c4330 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

class CombatBehaviorThread {
public:
  ~CombatBehaviorThread();
  void SetFailed(bool abFailed);
  void Ascend();
  void Abort();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
  char pad000[0x138];
  void *pCurrentNode;
  char pad140[0x8];
  int eStatus;
  char pad14c[0x4];
  unsigned uiFlags;
};

extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const { return empty() ? 0 : entries(); }
  T *end() const { return empty() ? 0 : entries() + size; }
  T &operator[](unsigned i) const { return entries()[i]; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> struct CombatFlagsT {
  T flags;
  void Set(T f) { flags |= f; }
};

class CombatBehaviorNode {};

class CombatBehaviorParallel : public CombatBehaviorNode {
public:
  void Update();
  BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4330
void CombatBehaviorParallel::Update() {
  for (CombatBehaviorThread **it = ChildThreadArray.begin();
       it != ChildThreadArray.end();) {
    CombatBehaviorThread *pThread = *it;
    if (!pThread->pCurrentNode) {
      if (pThread->eStatus == 1)
        DAT_146a8c8f0->SetFailed(true);
      delete pThread;
      it = ChildThreadArray.erase(it);
    } else {
      ++it;
    }
  }
  if (ChildThreadArray.empty()) {
    DAT_146a8c8f0->Ascend();
  } else {
    if (Flags.flags >= 0 &&
        (DAT_146a8c8f0->eStatus == 1 || !(Flags.flags & 1))) {
      Flags.Set(0x80000000);
      for (int i = ChildThreadArray.size - 1; i >= 0; --i)
        ChildThreadArray[i]->Abort();
    }
    DAT_146a8c8f0->uiFlags |= 1;
  }
}
}   // namespace f4m_1410c4330

// @f4 0x1410c4520
namespace f4m_1410c4520 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

class CombatBehaviorThread {
public:
  ~CombatBehaviorThread();
  void Ascend();
  void Abort();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
  char pad000[0x138];
  void *pCurrentNode;
  char pad140[0x8];
  int eStatus;
  char pad14c[0x4];
  unsigned uiFlags;
};

extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const { return empty() ? 0 : entries(); }
  T *end() const { return empty() ? 0 : entries() + size; }
  T &operator[](unsigned i) const { return entries()[i]; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> struct CombatFlagsT {
  T flags;
  void Set(T f) { flags |= f; }
};

class CombatBehaviorNode {};

class CombatBehaviorParallel : public CombatBehaviorNode {
public:
  void Abort();
  BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4520
void CombatBehaviorParallel::Abort() {
  for (CombatBehaviorThread **it = ChildThreadArray.begin();
       it != ChildThreadArray.end();) {
    CombatBehaviorThread *pThread = *it;
    if (!pThread->pCurrentNode) {
      delete pThread;
      it = ChildThreadArray.erase(it);
    } else {
      ++it;
    }
  }
  if (ChildThreadArray.empty()) {
    DAT_146a8c8f0->Ascend();
  } else if (Flags.flags >= 0) {
    Flags.Set(0x80000000);
    for (int i = ChildThreadArray.size - 1; i >= 0; --i)
      ChildThreadArray[i]->Abort();
    DAT_146a8c8f0->uiFlags |= 1;
  }
}
}   // namespace f4m_1410c4520

// @f4 0x1410c46d0
namespace f4m_1410c46d0 {
// CombatBehaviorParallel::SaveGame — reconstructed from the target's layout.

class BGSSaveFormBuffer {
};

class BGSSaveGameBuffer : public BGSSaveFormBuffer {
public:
    void SaveVariableSizedValue(unsigned int value);
};

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;
};

class CombatBehaviorThread {
public:
    static void Save(BGSSaveFormBuffer* buffer, CombatBehaviorThread* thread);
};

class CombatBehaviorParallel {
public:
    CombatBehaviorThread** threads;
    unsigned __int64 field08;
    unsigned int count;
    unsigned int field14;
    CombatFlagsT<int> flags;

    void FUN_1410c46d0(BGSSaveGameBuffer* buffer);
};

void CombatBehaviorParallel::FUN_1410c46d0(BGSSaveGameBuffer* buffer) {
    flags.SaveGame(buffer);
    unsigned int n = this ? count : 0;
    buffer->SaveVariableSizedValue(n);
    for (unsigned int i = 0; i < n; ++i) {
        CombatBehaviorThread::Save(buffer, threads[i]);
    }
}
}   // namespace f4m_1410c46d0

// @f4 0x1410c4750
namespace f4m_1410c4750 {
class CombatBehaviorController;
class CombatBehaviorTreeNode;

// src: PC_PDB_2019 0x140d06dc0
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
};

// src: PC_PDB_2019 0x1410c4750
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x1408ab020
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

private:
    T flags;  // src: reasoned from the flag value type
};

// src: PC_PDB_2019 0x1410c7710
class CombatBehaviorThread
{
public:
    CombatBehaviorThread(CombatBehaviorController* controller, CombatBehaviorThread* parent) throw();  // Q14: The constructor runs without an exception cleanup.

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void Descend(const CombatBehaviorTreeNode* node);
    static void Load(BGSLoadFormBuffer* buffer, CombatBehaviorThread* thread);

    // src: reasoned from the accessed members and the allocation size
    std::aligned_storage<0x138, 8>::type executionState;
    const CombatBehaviorTreeNode* currentNode;  // src: the node passed to Descend
    std::aligned_storage<0x18, 8>::type nodeState;
    CombatBehaviorController* controller;  // src: constructor parameter type
    std::aligned_storage<0x38, 8>::type threadState;
};

// src: PC_PDB_2019 0x1410c3480
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int count);

    T& operator[](size_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // src: reasoned from its use as the parent thread

class CombatBehaviorParallel
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ChildThreadArray;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4750
void CombatBehaviorParallel::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Flags.LoadGame(apLoadGameBuffer);
    CombatBehaviorThread* parent = DAT_146a8c8f0;
    unsigned int childCount = apLoadGameBuffer->LoadVariableSizedValue();
    ChildThreadArray.SetSize(childCount);

    for (unsigned int childIndex = 0; childIndex < childCount; ++childIndex)
    {
        CombatBehaviorThread*& child = ChildThreadArray[childIndex];
        child = new CombatBehaviorThread(parent->controller, parent);
        child->Descend(parent->currentNode);
        CombatBehaviorThread::Load(apLoadGameBuffer, child);
    }
}
}   // namespace f4m_1410c4750

// @f4 0x1410c4850
namespace f4m_1410c4850 {
class CombatBehavior;
class CombatBehaviorSpawnParallel;
class CombatBehaviorThread;
class CombatBehavior {
    friend class CombatBehaviorSpawnParallel;
protected:
    CombatBehaviorThread * CreateChildThread(unsigned int, bool) const;
};
class CombatBehaviorSpawnParallel {
public:
    void Enter();
};

extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
extern __declspec(thread) int64_t DAT_146a8c8f0;

void FUN_1410bfd60(uint8_t *, uint8_t *);
uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);

inline uint32_t acc_8_0(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x1410c4850
void CombatBehaviorSpawnParallel::Enter()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t *v1;
    uint64_t *v2;
    int64_t v3;
    uint32_t v4;
    uint8_t *v5;
    uint32_t v6;
    uint32_t v8;
    struct { uint8_t **f0; uint8_t *f1; } m_s38;

    v3 = *(int64_t *)(DAT_146a8c8f0 + 0x138);
    for (v8 = 0; v8 < *(uint32_t *)(self + 0x20); v8 = v8 + 1) {
        for (v6 = 0; v6 < *(uint32_t *)(v3 + 0x20); v6 = v6 + 1) {
            v5 = ((uint8_t *)(((CombatBehavior *)((uint8_t *)self))->CreateChildThread(v6, false)));
            m_s38.f0 = (uint8_t **)(&DAT_142c4a948);
            m_s38.f1 = self;
            v4 = FUN_141b10d80((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0, acc_8_0((uint8_t *)(self)),8);
            m_s38.f0 = (uint8_t **)(&DAT_142c496c8);
            if ((v4 != 0xffffffff) && (v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)v4 * 8), v2 != (uint64_t *)0x0)) {
                *v2 = (uint64_t)(v5);
            }
        }
    }
    v3 = DAT_146a8c8f0;
    FUN_1410bfd60(*(uint8_t **)(v3 + 0x158), (uint8_t *)self);
    v1 = (uint32_t *)(v3 + 0x150);
    *v1 = *v1 | 1;
    return;
}
}   // namespace f4m_1410c4850

// @f4 0x1410c4960
namespace f4m_1410c4960 {
extern "C" void FUN_1410c46d0(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Cls_1410c4960 {
    uint8_t unk00[0x20];
    uint32_t field20;
};

struct Buf_1410c4960 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1410c4960(Cls_1410c4960* self, Buf_1410c4960* buf)
{
    FUN_1410c46d0(self);
    uint32_t value = self->field20;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    *reinterpret_cast<uint32_t*>(buf->data + buf->size) = value;
    buf->size = newSize;
}
}   // namespace f4m_1410c4960

// @f4 0x1410c49c0
namespace f4m_1410c49c0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

void FUN_1410c4750();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1410c49c0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1410c4750();
	FUN_140d06e20(auiArg1, &apThis->k20, 4, 4);
}
}   // namespace f4m_1410c49c0

// @f4 0x1410c4a00
namespace f4m_1410c4a00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
};

extern float DAT_145ac7a08;

Object* FUN_1410c4a00(Object* apThis, float afArg1)
{
	apThis->u0 = 0;
	float v0 = DAT_145ac7a08;
	apThis->f8 = v0;
	apThis->fc = afArg1;
	return apThis;
}
}   // namespace f4m_1410c4a00

// @f4 0x1410c4a30
namespace f4m_1410c4a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_1410c7810(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1410c4a30(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        FUN_1410c7810(arg1);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1410c4a30

// @f4 0x1410c4a90
namespace f4m_1410c4a90 {
// src: PDB 1.10.155
struct CombatBehaviorTreeNode;

// src: PDB 1.10.155
struct CombatBehaviorTreeNodeVTable
{
    char pad0[0x50];
    int (__fastcall* isActive)(const CombatBehaviorTreeNode* node);
};

// src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNodeVTable* vtable;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x138];
    CombatBehaviorTreeNode* pCurrentNode;
};

// src: PDB 1.10.155
struct CombatBehaviorDynamicConditionalNode
{
    CombatBehaviorThread* pChildThread;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern CombatBehaviorThread* __fastcall FUN_1410bf070(CombatBehaviorDynamicConditionalNode* self, int childType, bool immediate);
extern void __fastcall FUN_1410c7fd0(CombatBehaviorThread* thread, bool failed);
extern void __fastcall FUN_1410c7be0(CombatBehaviorThread* thread);

void __fastcall FUN_1410c4a90(CombatBehaviorDynamicConditionalNode* self) // src: PDB 1.10.155 (CombatBehaviorDynamicConditionalNode::Enter)
{
    if (DAT_146a8c8f0->pCurrentNode->vtable->isActive(DAT_146a8c8f0->pCurrentNode))
    {
        self->pChildThread = FUN_1410bf070(self, 0, true);
    }
    else
    {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        FUN_1410c7fd0(thread, true);
        FUN_1410c7be0(thread);
    }
}
}   // namespace f4m_1410c4a90

// @f4 0x1410c4b10
namespace f4m_1410c4b10 {
class CombatBehaviorCondition
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int Evaluate();
};

class CombatBehaviorThread
{
public:
    uint8_t m_kPad[0x138];
    CombatBehaviorCondition* pCondition;
    uint8_t m_kPad140[8];
    unsigned int uiState;
    unsigned int uiPad14C;
    unsigned int uiFlags;

    void Ascend();
    void Abort();
    void SetFailed(bool abFailed);
};

extern float DAT_145ac7a08;
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct AITimer
{
    float fStart;
    float fDuration;

    bool HasElapsed() const { return DAT_145ac7a08 - fStart >= fDuration; }

    void Start(float afDuration)
    {
        fStart = DAT_145ac7a08;
        fDuration = afDuration;
    }
};

class CombatBehaviorDynamicConditionalNode
{
public:
    CombatBehaviorThread* pChildThread;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x1410c4b10
void CombatBehaviorDynamicConditionalNode::Update()
{
    if (!pChildThread->pCondition)
    {
        unsigned int uiState = pChildThread->uiState;
        if (uiState - 1 > 1)
        {
            DAT_146a8c8f0->Ascend();
            return;
        }
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    if (UpdateTimer.HasElapsed())
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        if (!pThread->pCondition->Evaluate())
        {
            pChildThread->Abort();
            DAT_146a8c8f0->uiFlags |= 1;
        }
        UpdateTimer.Start(UpdateTimer.fDuration);
    }
}
}   // namespace f4m_1410c4b10

// @f4 0x1410c4c10
namespace f4m_1410c4c10 {
// src: reasoned (stand-in layouts)
class CombatBehaviorThread {
public:
    char pad[0x138];
    void* pChild;
    char pad2[0x150 - 0x140];
    uint32_t uiFlags;
    void Ascend();
    void Abort();
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorDynamicConditionalNode {
public:
    CombatBehaviorThread* pChildThread;
    void Abort();
};

// src: PC_PDB_2019 0x1410c4c10
void CombatBehaviorDynamicConditionalNode::Abort() {
    if (!pChildThread->pChild) {
        DAT_146a8c8f0->Ascend();
    } else {
        pChildThread->Abort();
        DAT_146a8c8f0->uiFlags |= 1;
    }
}
}   // namespace f4m_1410c4c10

// @f4 0x1410c4c80
namespace f4m_1410c4c80 {
extern "C" {
    void FUN_140e8f060(void* param);
    void FUN_1410c8050(void* param1, void* param2);
}

void FUN_1410c4c80(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    FUN_140e8f060((uint8_t*)param_rcx + 0x8);

    void* arg_rdx = *(void**)((uint8_t*)param_rbx);
    FUN_1410c8050(param_rdi, arg_rdx);
}
}   // namespace f4m_1410c4c80

// @f4 0x1410c4cc0
namespace f4m_1410c4cc0 {
struct Object;
struct Type_146a8c8f0;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

struct Type_146a8c8f0
{
	char pad00[0x138];
	unsigned __int64 u138;
	char pad140[0x18];
	unsigned __int64 u158;
};

extern unsigned int DAT_1438cce00;
extern __declspec(thread) Type_146a8c8f0* DAT_146a8c8f0;
extern MemoryManager DAT_1438cc980;
void FUN_140e8f110(void*);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1410c7710(unsigned __int64, unsigned __int64, Type_146a8c8f0*);
void FUN_1410c7c80(unsigned __int64, unsigned __int64);
void FUN_1410c80b0(unsigned __int64, unsigned __int64);

void FUN_1410c4cc0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140e8f110(&apThis->k8);
	Type_146a8c8f0* v0 = (Type_146a8c8f0*)DAT_146a8c8f0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r2;
	if (r2)
	{
	unsigned __int64 r3 = FUN_1410c7710(r2, v0->u158, v0);
	v1 = r3;
	}
	apThis->u0 = v1;
	FUN_1410c7c80(v1, v0->u138);
	FUN_1410c80b0(auiArg1, apThis->u0);
}
}   // namespace f4m_1410c4cc0

// @f4 0x1410c4d80
namespace f4m_1410c4d80 {
struct BaseV48 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void** v48();
};

extern bool FUN_1410bf210(BaseV48* self);
extern void** FUN_140871540();

bool check_v48(BaseV48* self) {
    bool ok = FUN_1410bf210(self);
    if (ok) {
        void** p = FUN_140871540();
        if (*self->v48() != *p) {
            ok = false;
        }
    }
    return ok;
}
}   // namespace f4m_1410c4d80

// @f4 0x1410c4f10
namespace f4m_1410c4f10 {
struct SaveBuffer
{
    void* unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;

    void FUN_140d0a110(uint32_t required);

    template <class T>
    void WriteValue(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            FUN_140d0a110(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }
};

struct SavedState
{
    void FUN_140e8f060(SaveBuffer* buffer);
};

struct SavedBase
{
    uint32_t unk00;

    void FUN_1408ab100(SaveBuffer* buffer);
};

struct SavedValue : SavedBase
{
    float unk04;
    SavedState unk08;

    void FUN_1410c4f10(SaveBuffer* buffer);
};

void SavedValue::FUN_1410c4f10(SaveBuffer* buffer)
{
    FUN_1408ab100(buffer);
    buffer->WriteValue(unk04);
    unk08.FUN_140e8f060(buffer);
}
}   // namespace f4m_1410c4f10

// @f4 0x1410c4f80
namespace f4m_1410c4f80 {
struct Stream_1410c4f80;

void FUN_1408ab020(void* self, Stream_1410c4f80* stream);
void FUN_140d06e20(Stream_1410c4f80* stream, void* data, uint32_t size, uint32_t count);
void FUN_140e8f110(void* self, Stream_1410c4f80* stream);

struct Record_1410c4f80
{
    uint32_t pad00;
    uint32_t value;             // 0x04
    char sub[8];                // 0x08

    void FUN_1410c4f80(Stream_1410c4f80* stream);
};

void Record_1410c4f80::FUN_1410c4f80(Stream_1410c4f80* stream)
{
    FUN_1408ab020(this, stream);
    FUN_140d06e20(stream, &value, 4, 4);
    FUN_140e8f110(sub, stream);
}
}   // namespace f4m_1410c4f80

// @f4 0x1410c4fd0
namespace f4m_1410c4fd0 {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) uint8_t DAT_146a8c8f0[]; }

// The queue advance.  src: traced callee
extern "C" void FUN_1410c7be0(void* p);

// The sub-object's virtual table; slot 10 is the predicate.  src: reasoned name
struct SubVTable {
    void* m_pad000[10];
    int (*m_pMethod10)(void* self);   // +0x50
};

// The sub-object.  src: reasoned name
struct SubObject {
    SubVTable* m_pVTable;   // +0x00
};

// The holder.  src: reasoned name
struct Holder {
    uint8_t m_pad000[0x138];
    SubObject* m_pSub;   // +0x138
};

// Advances the holder's queue when its sub-object predicate passes.  src: reasoned name
void FUN_1410c4fd0()
{
    Holder* h = *(Holder**)DAT_146a8c8f0;

    if (h->m_pSub->m_pVTable->m_pMethod10(h->m_pSub))
        FUN_1410c7be0(*(Holder**)DAT_146a8c8f0);
}
}   // namespace f4m_1410c4fd0
