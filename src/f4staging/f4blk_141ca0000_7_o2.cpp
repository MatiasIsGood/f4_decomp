// src/f4staging/f4blk_141ca0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>

// @f4 0x141ca70e0
namespace f4m_141ca70e0 {
struct TaggedRBNode_141ca70e0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141ca70e0* left;
    TaggedRBNode_141ca70e0* right;
    TaggedRBNode_141ca70e0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141ca70e0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141ca70e0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141ca70e0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_141ca55e0(TaggedRBNode_141ca70e0** rootPtr, TaggedRBNode_141ca70e0*& x, TaggedRBNode_141ca70e0*& xParent);
extern bool FUN_141ca5720(TaggedRBNode_141ca70e0** rootPtr, TaggedRBNode_141ca70e0*& x, TaggedRBNode_141ca70e0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141ca70e0(TaggedRBNode_141ca70e0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141ca70e0** rootPtr = node->rootPtr;
    TaggedRBNode_141ca70e0* x;
    TaggedRBNode_141ca70e0* xParent;
    TaggedRBNode_141ca70e0* y = node;
    TaggedRBNode_141ca70e0* cx;
    TaggedRBNode_141ca70e0* cp;

    TaggedRBNode_141ca70e0* left = node->left;
    TaggedRBNode_141ca70e0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141ca70e0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141ca55e0(rootPtr, x, xParent);
            } else {
                done = FUN_141ca5720(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141ca70e0

// @f4 0x141ca7280
namespace f4m_141ca7280 {
// Element type for this array of task-cycle event sinks.
template <class EventType>
class BSTEventSink;

class BSTaskManagerTaskCycleComleteEvent;

// Layout for BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>.
// The allocator block is at offset 0x00, the base element count at 0x10.
// src: PDB 1.10.155 class layout
struct BSTArray_EventSinkPtr {
    BSTArrayHeapAllocator allocator; // offset 0x00
    BSTArrayBase base;               // offset 0x10
};

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent> *, BSTArrayHeapAllocator>::RemoveFast
// src: PDB 1.10.155
void FUN_141ca7280(BSTArray_EventSinkPtr *array,
                   unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int auiCount = aiHowMany;

    if (array->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = array->base.size - aiIndex - aiHowMany;

    array->base.MoveItems(array->allocator.data, aiIndex, array->base.size - auiCount, auiCount, 8u);
    array->base.size -= aiHowMany;
}
}   // namespace f4m_141ca7280

// @f4 0x141ca72e0
namespace f4m_141ca72e0 {
void FUN_141ca72e0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ca72e0

// @f4 0x141ca79d0
namespace f4m_141ca79d0 {
// src: PC_PDB_2019 0x141ca79d0

class IOTask;

typedef volatile long LongAtomic;

struct IOTaskQueue
{
    IOTask* m_data[512];                // 0x0000
    unsigned char m_pad1000[0x80];      // 0x1000
    volatile unsigned int m_start;      // 0x1080
    unsigned char m_pad1084[0x7c];      // 0x1084
    volatile unsigned int m_fetched;    // 0x1100
    unsigned char m_pad1104[0x7c];      // 0x1104
    volatile unsigned int m_end;        // 0x1180
};

bool FUN_141ca79d0(IOTaskQueue* self, IOTask* apElement)
{
    unsigned int end = self->m_end;
    unsigned int newEnd = end + 1;

    for (;;)
    {
        if (((self->m_start ^ newEnd) & 0x1ff) == 0)
            return false;

        if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_end, (long)newEnd, (long)end) == end)
            break;

        end = self->m_end;
        newEnd = end + 1;
    }

    self->m_data[end & 0x1ff] = apElement;
    _mm_mfence();

    unsigned int fetched = self->m_fetched;
    if (self->m_data[fetched & 0x1ff] != 0)
    {
        do
        {
            if (self->m_fetched == self->m_end)
                break;
            if ((unsigned int)_InterlockedCompareExchange((LongAtomic*)&self->m_fetched, (long)(fetched + 1), (long)fetched) != fetched)
                break;
            fetched = self->m_fetched;
        } while (self->m_data[fetched & 0x1ff] != 0);
    }

    return true;
}
}   // namespace f4m_141ca79d0

// @f4 0x141ca7a90
namespace f4m_141ca7a90 {
struct WorkerCompletionFlag {
  volatile bool ready;
};

// src: reasoned wait for a worker completion flag with bounded active yielding.
void WaitForWorkerCompletion(const void *worker) {
  const uint8_t *data = static_cast<const uint8_t *>(worker);
  uint32_t attempts = 0;
  while (!reinterpret_cast<const WorkerCompletionFlag *>(data + 0xC8)->ready) {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
}
}   // namespace f4m_141ca7a90

// @f4 0x141ca7d00
namespace f4m_141ca7d00 {
struct Obj {
    char m_pad_0x0[0x50];
    char* m_value;
};

int FUN_141ca7d00(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x38) : 0; }
}   // namespace f4m_141ca7d00

// @f4 0x141ca7d20
namespace f4m_141ca7d20 {
struct QueuedChildren
{
    volatile unsigned int completed;
    unsigned int reserved[13];
    volatile unsigned int total;
};
class QueuedFile
{
public:
    unsigned __int64 reserved[10];
    QueuedChildren* pChildren;
    bool GetAllChildrenFinished() const;
};

// src: PC_PDB_2019 0x141ca7d20
bool QueuedFile::GetAllChildrenFinished() const
{
    QueuedChildren* children = pChildren;
    if (children)
    {
        unsigned int total = children->total;
        unsigned int completed = children->completed;
        return static_cast<unsigned char>(total == completed);
    }
    return true;
}
}   // namespace f4m_141ca7d20

// @f4 0x141ca7d40
namespace f4m_141ca7d40 {
// An object whose state is shared: other code claims and releases it while users are still reading
// it, so the state word is written by operations that must not lose an update. Only that one word
// is looked at here.
struct SharedState {
    uint8_t unknown00[0x58];   // +0x00  the rest of the object, untouched here
    volatile uint32_t state;   // +0x58  the state itself, changed while readers are looking
};

// Whether the object is currently in the one state this question is about. The state takes more
// than one value; anything else, including a change that lands between the read and the answer,
// counts as no.
bool FUN_141ca7d40(SharedState* self)
{
    return self->state == 1;
}
}   // namespace f4m_141ca7d40

// @f4 0x141ca7d50
namespace f4m_141ca7d50 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x141ca7d50 (QueuedFile, fields read only)
struct QueuedFile_141ca7d50 {
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();
    virtual void Slot10();  // src: reasoned
    uint8_t pad[0x58 - 8];             // src: reasoned
    volatile long uiState;             // src: PC_PDB_2019 0x141ca7d50
    void FUN_141ca7d50();
};

void FUN_141ca7db0(QueuedFile_141ca7d50* file);  // src: PC_PDB_2019 QueuedFile::CheckFinished

// src: PC_PDB_2019 0x141ca7d50 (QueuedFile::QueueMe)
void QueuedFile_141ca7d50::FUN_141ca7d50() {
    long current = uiState;
    for (;;) {
        long expected;
        switch (current) {
        case 0:
            expected = 0;
            break;
        case 1:
            expected = 1;
            break;
        default:
            return;
        }
        long previous = _InterlockedCompareExchange(&uiState, 2, expected);
        if (previous == expected) {
            break;
        }
        current = previous;
    }
    Slot10();
    uiState = 3;
    FUN_141ca7db0(this);
}
}   // namespace f4m_141ca7d50

// @f4 0x141ca7db0
namespace f4m_141ca7db0 {
enum MEM_CONTEXT {
    MEM_CONTEXT_DEFAULT = 0
};

class IOTask {
public:
    virtual ~IOTask() throw();
    virtual void V1() throw();
    virtual void V2() throw();
    virtual void V3() throw();
    virtual void V4() throw();
    virtual void V5() throw();
    virtual void V6() throw();
    virtual void V7() throw();
    virtual void V8() throw();
    virtual void V9() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual void V12() throw();

    void IncRefCount() throw() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() throw() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            delete this;
        }
    }

    char pad08[0x28];
    volatile long m_uiRefCount;
    long m_iState;
    char pad38[0x08];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) throw() : m_pObject(p) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* p) throw() {
        if (m_pObject != p) {
            if (p) p->IncRefCount();
            T* old = m_pObject;
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }

    T* m_pObject;
};

struct QueuedChildren {
    volatile long lFinishedCount;
    char pad04[0x34];
    uint32_t uiCount;
};

class QueuedFile : public IOTask {
public:
    uint32_t GetChildCount() const throw() {
        return pChildren ? pChildren->uiCount : 0;
    }
    bool GetAllChildrenFinished() const throw() {
        return !pChildren || GetChildCount() == (uint32_t)pChildren->lFinishedCount;
    }
    void CheckFinished() throw();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile long lState;
};

// src: PC_PDB_2019 0x141ca7db0
void QueuedFile::CheckFinished() throw()
{
    uint32_t uistateWitness = (uint32_t)lState;
    while (GetAllChildrenFinished()) {
        switch (uistateWitness) {
        case 0:
            if (_InterlockedCompareExchange(&lState, 5, 0) != 0)
                return;
            uistateWitness = (uint32_t)lState;
            break;
        case 1:
        case 2:
        case 4:
        case 6:
            return;
        case 3:
            if (_InterlockedCompareExchange(&lState, 4, 3) != 3)
                return;
            V11();
            uistateWitness = 5;
            lState = 5;
            break;
        case 5:
            if (m_iState < 4)
                return;
            if (_InterlockedCompareExchange(&lState, 6, 5) != 5)
                return;
            V12();
            if (spParent) {
                NiPointer<QueuedFile> spThis(this);
                QueuedFile* pParent = spParent;
                _InterlockedIncrement(&pParent->pChildren->lFinishedCount);
                pParent->CheckFinished();
                spParent = 0;
            }
            return;
        }
    }
}
}   // namespace f4m_141ca7db0

// @f4 0x141ca7ee0
namespace f4m_141ca7ee0 {
// Does nothing (an empty override or callback).
void FUN_141ca7ee0()
{
}
}   // namespace f4m_141ca7ee0

// @f4 0x141ca7ef0
namespace f4m_141ca7ef0 {
void FUN_141ca7db0();

void FUN_141ca7ef0(void)
{
    FUN_141ca7db0();
    return;
}
}   // namespace f4m_141ca7ef0

// @f4 0x141ca7f00
namespace f4m_141ca7f00 {
typedef uint64_t code_t(...);


extern uint64_t DAT_145fff088;
void FUN_141ca3340(uint64_t, uint64_t, int) throw();
void FUN_141ca7f00(int64_t a1,uint32_t a2)
{
  int64_t * __restrict pl3;
  uint64_t u6;
  int64_t l4;
  uint32_t u1;
  int64_t l2;
  int32_t l5;
  
  if ((*(int64_t *)(a1 + 0x50) != 0) && (u1 = *(uint32_t *)(*(int64_t *)(a1 + 0x50) + 0x38), 0 != u1)) {
    u6 = (uint64_t)u1;
    l5 = 0;
    do {
      l2 = *(int64_t *)(0x50 + a1);
      l4 = 0x10 + l2;
      if ((*(uint32_t *)(l2 + 8) & 0x80000000) == 0) {
        l4 = *(int64_t *)(0x10 + (*(int64_t *)(a1 + 0x50)));
      }
      pl3 = *(int64_t **)(l4 + l5);
      if (pl3 != (int64_t *)0x0) {
        (**(code_t **)(*pl3 + 0x38))(pl3,a2);
      }
      l5 = l5 + 8;
      u6 = u6 - 1;
    } while (u6);
  }
  FUN_141ca3340(DAT_145fff088,a1,a2);
  return;
}
}   // namespace f4m_141ca7f00

// @f4 0x141ca7f90
namespace f4m_141ca7f90 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

enum BS_TASK_STATE { BS_TASK_STATE_DUMMY };

class IOTask
{
public:
    virtual ~IOTask();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (AtomicDecrement(&refCount) == 0)
            delete this;
    }

    char pad[0x28];
    volatile long refCount;     // 0x30
    volatile long eState;       // 0x34
    char pad2[8];
};

class QueuedFile;

struct QueuedChildren
{
    uint64_t pad0;
    uint32_t capacity;              // 0x08 (top bit: local storage)
    uint32_t pad1;
    union
    {
        QueuedFile** heap;          // 0x10
        QueuedFile* local[5];
    };
    uint32_t size;                  // 0x38

    QueuedFile* const* Data() const
    {
        if (capacity & 0x80000000)
            return local;
        return heap;
    }
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
    void CancelTask(IOTask* apTask, void* apTaskOwner);
};

extern IOManager* DAT_145fff088;

class QueuedFile : public IOTask
{
public:
    uint32_t eContext;              // 0x40
    QueuedFile* spParent;           // 0x48
    QueuedChildren* pChildren;      // 0x50
    volatile uint32_t uiState;      // 0x58

    virtual void Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner);
};

// src: PC_PDB_2019 0x141ca7f90
void QueuedFile::Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner)
{
    IncRef();
    QueuedFile* parent = spParent;
    if (!apTaskOwner || parent == apTaskOwner)
    {
        if (parent)
        {
            spParent = 0;
            parent->DecRef();
        }
    }
    if (spParent)
    {
        if (aePreviousState == 1)
            DAT_145fff088->AddTask(this);
        else
            _InterlockedCompareExchange(&eState, aePreviousState, eState);
    }
    else if (pChildren)
    {
        uint32_t count = pChildren->size;
        for (uint32_t i = 0; i < count; ++i)
        {
            QueuedFile* child = (QueuedFile*)pChildren->Data()[i];
            if (child)
                DAT_145fff088->CancelTask(child, this);
        }
    }
    DecRef();
}
}   // namespace f4m_141ca7f90
