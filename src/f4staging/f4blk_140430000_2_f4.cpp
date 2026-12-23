// src/f4staging/f4blk_140430000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140432ab0
namespace f4m_140432ab0 {
// src: PC_PDB_2019 0x140432ab0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);

    unsigned char unknown0[0x58];
};

class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Deactivate();   // vtable +0xa0

    unsigned char unknown8[0x8];
    BSTEventSource<BSActiveGraphIfInactiveEvent> kActiveGraphSource;   // 0x10
    BSTEventSource<BSAnimationGraphEvent> kAnimationGraphSource;       // 0x68
};

// The reference whose graphs are released; its event sinks sit at 0x30 and 0x38.
class AnimationGraphOwnerBase {
public:
    virtual ~AnimationGraphOwnerBase();

    unsigned char unknown8[0x28];
};

class AnimationGraphOwner : public AnimationGraphOwnerBase, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent> {
};

// The lambda's closure: the owner, captured by value.
struct ReleaseGraphFunctor {
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspGraph) const
    {
        aspGraph->kActiveGraphSource.UnregisterSink(pOwner);
        aspGraph->kAnimationGraphSource.UnregisterSink(pOwner);
        aspGraph->Deactivate();
    }

    AnimationGraphOwner* pOwner;
};

// BSTSmallArray<T, 1>: one item stored inline until it grows.
template <class T>
class BSTSmallArray1 {
public:
    const T* QData() const { return (uiCapacity & 0x80000000) ? reinterpret_cast<const T*>(&pHeap) : reinterpret_cast<const T*>(pHeap); }

    uint32_t uiCapacity;
    void* pHeap;
    uint32_t uiSize;
};

class BSAnimationGraphManager {
public:
    void FUN_140432ab0(const ReleaseGraphFunctor& arFunctorC) const;

    unsigned char unknown0[0x40];
    BSTSmallArray1<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> > spGraphA;   // 0x40
    unsigned char unknown58[0x70];
    mutable BSSpinLock slUpdateLock;   // 0xc8
};

void BSAnimationGraphManager::FUN_140432ab0(const ReleaseGraphFunctor& arFunctorC) const
{
    MemoryContextScope Context(0x73);
    BSAutoLock<BSSpinLock> Lock(slUpdateLock);
    for (uint32_t i = 0; i < spGraphA.uiSize; ++i) {
        const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& spGraph = spGraphA.QData()[i];
        if (spGraph.pPtr) {
            arFunctorC(spGraph);
        }
    }
}
}   // namespace f4m_140432ab0

// @f4 0x140432bf0
namespace f4m_140432bf0 {
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->uiRefCount)) {
            delete p;
        }
    }
    T* pObject;
};

class IAnimationStreamRead {
public:
    virtual ~IAnimationStreamRead();
};
class AnimationStreamLoadGame : public IAnimationStreamRead {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(void*);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

struct BIPOBJECT {
    char pad00[0x40];
    IAnimationGraphManagerHolder* pGraphHolder;
    char pad48[0x58 - 0x48];
};

namespace {
struct LoadBipedObjectsFunctor {
    AnimationStreamLoadGame& rLoadGameStream;
    bool operator()(const BIPOBJECT& arObject) const
    {
        IAnimationGraphManagerHolder* pHolder = arObject.pGraphHolder;
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (pHolder) {
            pHolder->GetAnimationGraphManagerImpl(spManager);
        }
        IAnimationGraphManagerHolder::LoadAnimationGraphManager(rLoadGameStream, spManager);
        return true;
    }
};
}

class BipedAnim {
public:
    enum { BIP_COUNT = 44 };
    volatile long uiRefCount;
    void* pRoot;
    BIPOBJECT object[BIP_COUNT];
    template <class T> void ForEachBipedObject(const T& visitor) const;
};

// src: PC_PDB_2019 0x140432bf0
template <>
void BipedAnim::ForEachBipedObject<LoadBipedObjectsFunctor>(const LoadBipedObjectsFunctor& visitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < BIP_COUNT && bContinue; ++i) bContinue = visitor(object[i]);
}
}   // namespace f4m_140432bf0

// @f4 0x140432c70
namespace f4m_140432c70 {
// src: PC_PDB_2019 0x140432c70

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->uiRefCount)) {
            delete p;
        }
    }
    T* pObject;
};

class IAnimationStreamWrite {
public:
    virtual ~IAnimationStreamWrite();
};
class AnimationStreamSaveGame : public IAnimationStreamWrite {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(void*);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    static bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arspManager, bool abFlag);
};

struct BIPOBJECT {
    char pad00[0x40];
    IAnimationGraphManagerHolder* pGraphHolder;
    char pad48[0x58 - 0x48];
};

struct SaveBipedObjectsFunctor {
    AnimationStreamSaveGame& rSaveGameStream;
    bool operator()(const BIPOBJECT& arObject) const
    {
        IAnimationGraphManagerHolder* pHolder = arObject.pGraphHolder;
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (pHolder) {
            pHolder->GetAnimationGraphManagerImpl(spManager);
        }
        IAnimationGraphManagerHolder::SaveAnimationGraphManager(rSaveGameStream, spManager, true);
        return true;
    }
};

class BipedAnim {
public:
    enum { BIP_COUNT = 44 };
    volatile long uiRefCount;
    void* pRoot;
    BIPOBJECT object[BIP_COUNT];
    template <class T> void ForEachBipedObject(const T& visitor) const;
};

template <>
void BipedAnim::ForEachBipedObject<SaveBipedObjectsFunctor>(const SaveBipedObjectsFunctor& visitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < BIP_COUNT && bContinue; ++i) bContinue = visitor(object[i]);
}
}   // namespace f4m_140432c70
