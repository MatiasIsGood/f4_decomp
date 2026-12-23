// src/f4staging/f4blk_140090000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140099210
namespace f4m_140099210 {
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct GrassInfo {
    uint8_t unk00[0x20];
};

class ExtraCellGrassData : public BSExtraData
{
public:
    ExtraCellGrassData();
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}

    GrassInfo info;         // +0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void FUN_140042fa0(BSExtraData* data) throw();
};

GrassInfo* FUN_140099210(ExtraDataList* list, bool create)
{
    ExtraCellGrassData* data = (ExtraCellGrassData*)list->GetByType(0xa7);
    if (!data) {
        if (create) {
            void* block = HeapAllocate(0x38);
            if (block)
                data = new (block) ExtraCellGrassData();
            else
                data = 0;
            list->FUN_140042fa0(data);
        }
        if (!data)
            return 0;
    }
    return &data->info;
}
}   // namespace f4m_140099210

// @f4 0x140099350
namespace f4m_140099350 {
typedef uint64_t vfunc_t(...);

class BSExtraData;
class ExtraDataList;
class MemoryManager;
void FUN_140099350(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    BSExtraData * AddExtra(BSExtraData *);
    BSExtraData * GetExtraData(unsigned char) const;
};
class MemoryManager {
    friend void FUN_140099350(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1400c3bc0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_28(uint8_t * v1, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v3))(v3,1);
    }
    return count;
}

void FUN_140099350(uint8_t *self,uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x20);
    v4 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xa7)));
    if (v4 == (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x38, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v4 = (uint8_t *)FUN_1400c3bc0(this_00);
        }
        else {
            v4 = (uint8_t *)0x0;
        }
        ((ExtraDataList *)(self))->AddExtra((BSExtraData *)(v4));
    }
    v3 = *(uint8_t **)(v4 + 0x30);
    if (v3 != a1) {
        if (a1 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(a1 + 0x30));
        }
        *(uint8_t **)(v4 + 0x30) = a1;
        if (v3 != (uint8_t *)0x0) {
            v1 = v3 + 0x30;
            decref_28(v1, v3);
        }
    }
    return;
}
}   // namespace f4m_140099350

// @f4 0x140099440
namespace f4m_140099440 {
struct VObj {
    virtual void DeleteThis(int a) = 0;
};

extern "C" void* FUN_1400436a0(void*, uint8_t);

struct TaskPtr {
    VObj* p;

    TaskPtr(VObj* q) {
        if (q)
            _InterlockedIncrement((long*)((char*)q + 0x30));
        p = q;
    }
    TaskPtr(const TaskPtr& o) : p(o.p) {
        if (p)
            _InterlockedIncrement((long*)((char*)p + 0x30));
    }
    ~TaskPtr() {
        VObj* q = p;
        if (q) {
            long n = _InterlockedDecrement((long*)((char*)q + 0x30));
            if (n == 0)
                q->DeleteThis(1);
        }
    }
    TaskPtr& operator=(const TaskPtr& o) {
        VObj* old = p;
        if (old != o.p) {
            if (o.p)
                _InterlockedIncrement((long*)((char*)o.p + 0x30));
            p = o.p;
            if (old) {
                long n = _InterlockedDecrement((long*)((char*)old + 0x30));
                if (n == 0)
                    old->DeleteThis(1);
            }
        }
        return *this;
    }
};

void FUN_140099440(void* self, TaskPtr& arTask)
{
    void* extra = FUN_1400436a0(self, 0xa7);
    arTask = extra ? TaskPtr(*(VObj**)((char*)extra + 0x30)) : TaskPtr((VObj*)0);
}
}   // namespace f4m_140099440

// @f4 0x1400995b0
namespace f4m_1400995b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1400995b0 {
    explicit MemoryContextScope_1400995b0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1400995b0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class ExtraInteraction;

class MemoryManager {
    friend class ExtraInteraction;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void* Allocate(unsigned __int64 a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern BSSpinLock DAT_1458d0658;

class RefrInteraction;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPtr_1400995b0;

class BSExtraData {};

class ExtraInteraction : public BSExtraData {
public:
    explicit ExtraInteraction(const InteractionPtr_1400995b0& a_interaction);
    void* operator new(size_t a_size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(a_size, 0, false);
    }
    void operator delete(void* a_memory);

    uint8_t unk[0x30];
};

class ExtraDataList {
public:
    BSExtraData* FUN_1400436a0(uint8_t a_type);   // GetByType (the shared map spells its class key differently)
    BSExtraData* AddExtra(BSExtraData* a_extra);
    bool RemoveExtra(uint8_t a_type);
    void SetInteraction(const InteractionPtr_1400995b0& arspInteraction);
};

// src: PC_PDB_2019 0x1400995b0
// Gives the list interaction data (type 0xa9) for the interaction, or removes it when there is none, under the
// extra-data lock with the memory context set to 0x5e.
void ExtraDataList::SetInteraction(const InteractionPtr_1400995b0& arspInteraction)
{
    MemoryContextScope_1400995b0 context(0x5e);
    BSAutoLock<BSSpinLock> guard(DAT_1458d0658);
    if (arspInteraction.ptr) {
        if (!FUN_1400436a0(0xa9)) {
            AddExtra(new ExtraInteraction(arspInteraction));
        }
    } else {
        RemoveExtra(0xa9);
    }
}
}   // namespace f4m_1400995b0

// @f4 0x1400998b0
namespace f4m_1400998b0 {
template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
};

class Actor;

class RefrInteraction {
public:
    uint8_t pad00[0x10];
    BSPointerHandle<Actor> kRider;  // 10
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct IterBase { ~IterBase() {} };
    class Iterator : public IterBase {
    public:
        explicit Iterator(T* apCur = nullptr) : pCur(apCur) {}
        ~Iterator() {}
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        T& operator*() const { return *pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* pCur;
    };

    void Remove(unsigned int auiIndex, unsigned int auiCount);

    Iterator begin() { return Iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data)); }
    Iterator end() { return Iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data) + this->size); }

    Iterator erase(Iterator aIt)
    {
        unsigned int uiIdx = static_cast<unsigned int>(aIt.pCur - static_cast<T*>(this->data));
        Remove(uiIdx, 1);
        if (this->size == 0) {
            return Iterator(nullptr);
        }
        return Iterator(static_cast<T*>(this->data) + uiIdx);
    }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    uint8_t pad00[0x08];
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForWrite();
    }

    ~BSAutoWriteLock()
    {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;    // 08
    uint16_t usFlags;      // 10
    uint8_t ucType;        // 12
};

class ExtraInteraction : public BSExtraData {
public:
    BSTArray<BSTSmartPointer<RefrInteraction>> kInteractions;  // 18
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);
    uint8_t pad00[0x18];
};

extern BSSpinLock DAT_1458d0658;

class ExtraDataList;
BSExtraData* FUN_1400436a0(ExtraDataList* apList, uint8_t aeType);

class ExtraDataList {
public:
    void RemoveInteractionByRider(const BSPointerHandle<Actor>& arRider);

    uint8_t pad00[0x08];
    BaseExtraList kBaseList;  // 08..20
    BSReadWriteLock kLock;    // 20..28
};

void ExtraDataList::RemoveInteractionByRider(const BSPointerHandle<Actor>& arRider)
{
    BSAutoLock<BSSpinLock> kSpinLock(DAT_1458d0658);
    ExtraInteraction* pExtra = static_cast<ExtraInteraction*>(FUN_1400436a0(this, 0xA9));
    if (!pExtra) {
        return;
    }

    typedef BSTArray<BSTSmartPointer<RefrInteraction>> ArrType;
    ArrType::Iterator it = pExtra->kInteractions.begin();
    int iContinue = 1;
    while (it != pExtra->kInteractions.end() && iContinue == 1) {
        bool bMatch = ((*it)->kRider == arRider);
        iContinue = bMatch ? 0 : 1;
        if (bMatch) {
            it = pExtra->kInteractions.erase(it);
        } else {
            ++it;
        }
    }

    if (pExtra->kInteractions.size == 0) {
        BSAutoWriteLock kWriteLock(kLock);
        BSExtraData* pUnlinked = kBaseList.UnlinkExtra(pExtra->ucType);
        if (pUnlinked) {
            delete pUnlinked;
        }
    }
}
}   // namespace f4m_1400998b0
