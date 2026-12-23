#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPointer.h"

enum IO_TASK_PRIORITY { IO_PRIORITY_DEFAULT };
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"

class TESBoundObject : public TESForm {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
class TESObjectCELL;
class QueuedFile;
class IOManager;
// The member returns its handle through storage supplied after the object pointer.
extern Handle *FUN_140411410(TESObjectREFR *, Handle *);
extern void *FUN_1400030d0(size_t);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct ReferenceVTable {
    void *formMethods[0x4b];
    void (*PreModelLoaderQueueing)(TESObjectREFR *);
    void *referenceMethods[0xb6 - 0x4c];
    void *(*IsProjectile)(TESObjectREFR *);
};
static inline ReferenceVTable *ReferenceMethods(TESObjectREFR *ref) {
    return *reinterpret_cast<ReferenceVTable **>(ref);
}
struct MainState {
    char runtimeData[0x360];
    unsigned flags;
    bool TestBit(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct UIState {
    char menuData[0x1e0];
    unsigned numPausesGame;
};
extern TESObjectREFR *DAT_1459d6fd0;
extern IOManager *DAT_145fff088;
extern UIState *DAT_1458d0898;
extern MainState *DAT_145a73360;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class QueuedFile {
public:
    virtual ~QueuedFile();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void SetPriority(IO_TASK_PRIORITY);
    char taskState[7];
    unsigned char priority;
    char queueState[0x20];
    long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long remaining = _InterlockedDecrement(&refCount);
        if (!remaining)
            delete this;
    }
    // Allocation can return null, in which case construction is skipped.
    static void *operator new(size_t size) throw() { return FUN_1400030d0(size); }
};
class QueuedReference : public QueuedFile {
    char referenceData[0x2f0];
};
class QueuedTree : public QueuedReference {};
class QueuedCharacter : public QueuedReference {
    void *characterData;
};
class QueuedPlayer : public QueuedCharacter {
    void *playerData;

public:
    QueuedPlayer(IO_TASK_PRIORITY);
};
// The constructor receives a pointer to a separate handle copy in the second argument.
extern QueuedReference *FUN_1400e0f40(void *, Handle *, IO_TASK_PRIORITY);
static inline QueuedReference *CreateQueuedReference(const Handle &key, const IO_TASK_PRIORITY &priority) {
    void *storage = FUN_1400030d0(sizeof(QueuedReference));
    if (!storage)
        return 0;
    Handle copy = key;
    return FUN_1400e0f40(storage, &copy, priority);
}
// The constructor receives a pointer to a separate handle copy in the second argument.
extern QueuedTree *FUN_1400e5a30(void *, Handle *, IO_TASK_PRIORITY);
static inline QueuedTree *CreateQueuedTree(const Handle &key, const IO_TASK_PRIORITY &priority) {
    void *storage = FUN_1400030d0(sizeof(QueuedTree));
    if (!storage)
        return 0;
    Handle copy = key;
    return FUN_1400e5a30(storage, &copy, priority);
}
// The constructor receives a pointer to a separate handle copy in the second argument.
extern QueuedCharacter *FUN_1400e5f90(void *, Handle *, IO_TASK_PRIORITY);
static inline QueuedCharacter *CreateQueuedCharacter(const Handle &key, const IO_TASK_PRIORITY &priority) {
    void *storage = FUN_1400030d0(sizeof(QueuedCharacter));
    if (!storage)
        return 0;
    Handle copy = key;
    return FUN_1400e5f90(storage, &copy, priority);
}
extern bool FUN_1403b34c0(TESObjectCELL const *self, class TESObjectREFR const &arRef);
extern void FUN_140403460(TESObjectREFR *self, IO_TASK_PRIORITY &aerPriority);
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
struct QueueTable;
struct QueueEntry;
typedef NiPointer<QueuedReference> QueuedPointer;
struct NoOpPreviousValueFunctor {};
extern bool FUN_1400e8d80(QueueTable *, QueueEntry *, unsigned, const Handle &, const QueuedPointer &,
                          NoOpPreviousValueFunctor &);
extern void FUN_1400f1100(void *self);
extern unsigned int FUN_141ca4150(IOManager const *self);
extern void FUN_141ca7d50(QueuedFile *self);
extern void FUN_1403c2150(TESObjectCELL *self);
extern bool FUN_1403f6d20(TESObjectREFR const *self);
extern void FUN_1403c21f0(TESObjectCELL *self);
extern bool FUN_1403f4c90(TESObjectREFR const *self);
extern void FUN_1403c2290(TESObjectCELL *self, class TESObjectREFR *apRef);
struct WriteLock {
    BSReadWriteLock *lock;
    WriteLock(BSReadWriteLock &l) : lock(&l) { lock->LockForWrite(); }
    ~WriteLock() {
        if (lock)
            lock->UnlockWrite();
    }
};
struct QueueEntry {
    Handle key;
    QueuedPointer value;
    QueueEntry *next;
    QueueEntry(QueueEntry *chain, const Handle &aKey, const QueuedPointer &aValue)
        : key(aKey), value(aValue), next(chain) {}
};
struct QueueTable {
    unsigned flags, capacity, freeCount, lastFree;
    QueueEntry *sentinel;
    void *allocator;
    QueueEntry *entries;
    __forceinline QueueEntry *Find(const Handle &key) {
        unsigned hash;
        FUN_141b107a0(hash, key.iBits, 0);
        QueueEntry *match = 0;
        if (entries) {
            QueueEntry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.iBits == key.iBits) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
    __forceinline bool GetAt(const Handle &key, QueuedPointer &value) {
        QueueEntry *entry = Find(key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }
    __forceinline void SetAt(const Handle &key, const QueuedPointer &value) {
        unsigned hash;
        FUN_141b107a0(hash, key.iBits, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!FUN_1400e8d80(this, entries, hashValue, key, value, handler))
            FUN_1400f1100(this);
    }
};
extern QueueEntry *FUN_1400eed40(QueueTable *, QueueEntry *);

// SetAt receives the table kernel as its first argument and the value handler last.
// @f4-second-body 0x1400e8d80
bool FUN_1400e8d80(QueueTable *self, QueueEntry *apTable, unsigned auiHashValue, const Handle &aKey,
                   const QueuedPointer &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {

        QueueEntry *target = &apTable[auiHashValue & (self->capacity - 1)];
        if (!target->next) {
            new (target) QueueEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            QueueEntry *entry = target;
            do {
                if (entry->key.iBits == aKey.iBits) {
                    entry->value = aValue;
                    inserted = true;
                    break;
                }
                entry = entry->next;
            } while (entry != self->sentinel);
            if (!inserted) {
                QueueEntry *fresh = FUN_1400eed40(self, apTable);
                if (fresh) {
                    unsigned hash;
                    FUN_141b107a0(hash, target->key.iBits, 0);
                    QueueEntry *home = &apTable[hash & (self->capacity - 1)];
                    if (target == home) {
                        new (fresh) QueueEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) QueueEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
struct QueueMap {
    void *mapState;
    QueueTable kernel;
};
class ModelLoader {
    void *singletonState;
    QueueMap QueuedReferences, DelayedQueue;
    BSReadWriteLock LockReferences;

public:
    void QueueReference(TESObjectREFR *, IO_TASK_PRIORITY, bool);
};

// src: PC_PDB_2019 0x1400e3d80
void ModelLoader::QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority,
                                 bool abAllowQueueReferenceQueuing) {
    Handle ahRef;
    FUN_140411410(apRef, &ahRef);
    if (DAT_145a73360->TestBit(1) && !DAT_145a73360->TestBit(3))
        return;
    if (ReferenceMethods(apRef)->IsProjectile(apRef))
        return;
    if (apRef->pParentCell)
        FUN_1403b34c0(apRef->pParentCell, *apRef);
    ReferenceMethods(apRef)->PreModelLoaderQueueing(apRef);
    FUN_140403460(apRef, aePriority);
    WriteLock guard(LockReferences);
    QueuedPointer spqueuedReference;
    if (QueuedReferences.kernel.GetAt(ahRef, spqueuedReference)) {
        if (spqueuedReference->priority != aePriority)
            spqueuedReference->SetPriority(aePriority);
    } else {
        MemoryContext queueContext(0x64);
        if (apRef == DAT_1459d6fd0) {
            MemoryContext playerContext(0x66);
            spqueuedReference = new QueuedPlayer(aePriority);
        } else {
            int formType = apRef->data.pObjectReference->cFormType;
            switch (formType) {
                case 0x28: {
                    MemoryContext treeContext(0x23);
                    spqueuedReference = CreateQueuedTree(ahRef, aePriority);
                    break;
                }
                case 0x2d: {
                    MemoryContext characterContext(0x65);
                    spqueuedReference = CreateQueuedCharacter(ahRef, aePriority);
                    break;
                }
                default:
                    spqueuedReference = CreateQueuedReference(ahRef, aePriority);
                    break;
            }
            QueuedReferences.kernel.SetAt(ahRef, spqueuedReference);
        }
        apRef->eModelState = 1;
        bool delay = false;
        if (abAllowQueueReferenceQueuing) {
            unsigned thread = GetCurrentThreadId();
            delay = (thread != FUN_141ca4150(DAT_145fff088) || (apRef->cFormType == 0x41 ? apRef : 0)) &&
                    !(DAT_1458d0898->numPausesGame > 0);
        }
        if (delay)
            DelayedQueue.kernel.SetAt(ahRef, spqueuedReference);
        else
            FUN_141ca7d50(spqueuedReference);
        if (apRef->pParentCell) {
            FUN_1403c2150(apRef->pParentCell);
            if (FUN_1403f6d20(apRef))
                FUN_1403c21f0(apRef->pParentCell);
            if (FUN_1403f4c90(apRef))
                FUN_1403c2290(apRef->pParentCell, apRef);
        }
    }
}
