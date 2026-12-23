// src/f4staging/f4blk_141d60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"

// @f4 0x141d6c590
namespace f4m_141d6c590 {
// hclBSWorld::AddClothInstances: adds every cloth instance the world does not hold yet, under the world's write lock.

class hclClothInstance;

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

class hclWorld : public hkReferencedObject
{
public:
    void addClothInstance(hclClothInstance* apInstance);

    hkArray<hclClothInstance*> m_clothInstances;     // 10
};

class hclBSWorld : public hclWorld
{
public:
    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);

    BSReadWriteLock& QWorldLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0xa0); }
};

// src: PC_PDB_2019 0x141d6c590
void hclBSWorld::AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(QWorldLock());
    typedef BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::const_iterator It;
    for (It it = arClothInstanceA.begin(), itEnd = arClothInstanceA.end(); it != itEnd; ++it)
    {
        hclClothInstance* pInstance = *it;
        if (m_clothInstances.indexOf(pInstance) == -1)
            addClothInstance(pInstance);
    }
}
}   // namespace f4m_141d6c590

// @f4 0x141d6c840
namespace f4m_141d6c840 {
struct hknpBodyId {
    int value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
    unsigned char accessState[64];
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned char collisionAndMotionData[76];
};
namespace hknpActivationBehavior {
enum Enum : int;
}
class hknpWorld : public hkReferencedObject {
  public:
    hknpWorld *bodyManagerWorld;
    class hknpMotionManager *bodyManagerMotions;
    hkArray<hknpBody> m_bodies;
    unsigned char managersAndSimulation[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                          hknpActivationBehavior::Enum activationBehavior);
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity, const hkVector4f &angularVelocity);
    void setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f &position,
                         hknpActivationBehavior::Enum activationBehavior);

    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess access(m_threadSafetyCheck);
        hkBool32 valid = id.value != 0x7fffffff &&
                         static_cast<unsigned>(id.value) < static_cast<unsigned>(m_bodies.getCapacity()) &&
                         (m_bodies[id.value].m_flags & 3) != 0;
        return valid;
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    void *m_userData;
    BSReadWriteLock WorldLock;
    static void ProcessDeferredCommands();
};

struct hknpApiCommand {
    unsigned header;
    unsigned short secondaryType, dispatchFlags;
};
struct hknpBodyCommand : hknpApiCommand {
    hknpBodyId bodyId;
};
struct hknpSetBodyTransformCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkTransformf transform;
};
struct hknpSetBodyVelocityCommand : hknpBodyCommand {
    hkVector4f linearVelocity, angularVelocity;
};
struct hknpSetBodyMassCommand : hknpBodyCommand {
    float mass;
};
struct hknpSetBodyPositionCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkVector4f position;
};
namespace DeferredPhysicsWorld {
struct hknpBSScaleConvexShapeCommand : hknpBodyCommand {
    hkVector4f scale;
    hkRefPtr<hkReferencedObject> shape;
    unsigned shapeKey;
    void executeCommand(hknpWorld *world) const;
};
template <class T> struct __declspec(align(16)) Command {
    T command;
    hknpBSWorld *world;
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
template <class T, class Allocator> struct Queue : BSTArray<T, Allocator> {
    void *buffer() const { return this->pBuffer; }
    bool empty() const { return size == 0; }
    struct iterator : BSTArrayIteratorBase {
        T *ptr;
        iterator(T *value) : ptr(value) {}
        T &operator*() const { return *ptr; }
        bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
        iterator &operator++() {
            ++ptr;
            return *this;
        }
    };
    iterator begin() const { return empty() ? 0 : static_cast<T *>(buffer()); }
    iterator end() const { return empty() ? 0 : static_cast<T *>(buffer()) + size; }
    __forceinline void clear() {
        if (buffer()) {
            T *item = static_cast<T *>(buffer());
            for (unsigned i = 0, n = size; i < n; ++i)
                item[i].~T();
            size = 0;
        }
    }
};
extern void FUN_141d7bd90(hknpBSWorld *const &, hknpBSWorld *const &);
struct WorldKernel {
    struct Entry {
        hknpBSWorld *key;
        Entry *next;
    };
    unsigned kernelState, capacity, freeCount, freeIndex;
    unsigned char allocator[16];
    Entry *entries;
    struct Iterator {
        Entry *current, *limit;
        bool atEmpty() const { return current < limit && !current->next; }
        __forceinline void skip() {
            while (atEmpty())
                ++current;
        }
        Iterator &operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
        hknpBSWorld *operator*() const { return current->key; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    Iterator begin() const {
        Iterator it = {0, 0};
        if (entries) {
            it.current = entries;
            it.limit = entries + capacity;
            it.skip();
        }
        return it;
    }
    Iterator end() const {
        Entry *limit = entries ? entries + capacity : 0;
        Iterator it = {limit, limit};
        return it;
    }
    void releaseEntries() {
        Entry *entry = entries;
        for (unsigned remaining = capacity; remaining--; ++entry) {
            if (entry->next) {
                FUN_141d7bd90(entry->key, entry->key);
                entry->next = 0;
            }
        }
    }
    void resetFreeList() {
        freeIndex = freeCount = capacity;
    }
};
struct ThreadLocalCommands {
    Queue<Command<hknpSetBodyTransformCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyTransformCmdA;
    Queue<Command<hknpSetBodyVelocityCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyVelocityCmdA;
    Queue<Command<hknpSetBodyMassCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyMassCmdA;
    Queue<Command<hknpSetBodyPositionCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyPosCmdA;
    Queue<Command<hknpBSScaleConvexShapeCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        ScaleCvxShapeCmdA;
    unsigned __int64 tableState;
    WorldKernel CommandPhysicsWorldSet;
};
template <> inline void *Queue<ThreadLocalCommands, BSTArrayHeapAllocator>::buffer() const { return data; }
extern Queue<ThreadLocalCommands, BSTArrayHeapAllocator> DAT_146542cd0;
}
using namespace DeferredPhysicsWorld;

// src: PC_PDB_2019 0x141d6c840
void hknpBSWorld::ProcessDeferredCommands() {
    for (auto &thread : DAT_146542cd0)
        for (auto world : thread.CommandPhysicsWorldSet)
            world->WorldLock.LockForWrite();

    for (auto &thread : DAT_146542cd0) {
        for (auto &item : thread.SetBodyTransformCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyTransform(item.command.bodyId, item.command.transform,
                                             item.command.activationBehavior);
        for (auto &item : thread.SetBodyVelocityCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyVelocity(item.command.bodyId, item.command.linearVelocity,
                                            item.command.angularVelocity);
        for (auto &item : thread.SetBodyMassCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyMass(item.command.bodyId, item.command.mass);
        for (auto &item : thread.SetBodyPosCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyPosition(item.command.bodyId, item.command.position,
                                            item.command.activationBehavior);
        for (auto &item : thread.ScaleCvxShapeCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.command.executeCommand(item.world);
        thread.SetBodyTransformCmdA.clear();
        thread.SetBodyVelocityCmdA.clear();
        thread.SetBodyMassCmdA.clear();
        thread.SetBodyPosCmdA.clear();
        thread.ScaleCvxShapeCmdA.clear();
    }
    auto it = DAT_146542cd0.begin();
    const auto last = DAT_146542cd0.end();
    while (it != last) {
        auto &thread = *it;
        WorldKernel &worlds = thread.CommandPhysicsWorldSet;
        for (auto world : worlds) {
            world->WorldLock.UnlockWrite();
            world->removeReference();
        }
        ThreadLocalCommands *next;
        if (worlds.entries) {
            worlds.releaseEntries();
            next = &thread + 1;
        } else {
            worlds.capacity = 0;
            next = &thread + 1;
        }
        worlds.resetFreeList();
        it = next;
    }
}
}   // namespace f4m_141d6c840
