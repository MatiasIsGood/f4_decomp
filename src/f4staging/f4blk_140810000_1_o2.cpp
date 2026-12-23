// src/f4staging/f4blk_140810000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"

// @f4 0x1408113d0
namespace f4m_1408113d0 {
// src: RTTI
class BSHandleRefObject : public NiRefObject
{
public:
    bool HasReferences() const
    {
        const unsigned int refCountMask = 0x3ff;
        return (GetRefCount() & refCountMask) != 0;
    }
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019, handle types in the CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int DAT_1438cce04;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* reference);

    static ObjectRefHandle GetHandle(T* reference)
    {
        ObjectRefHandle handle;
        if (reference && !reference->HasReferences())
        {
            handle.iHandle = DAT_1438cce04;
        }
        else
        {
            ObjectRefHandle created = CreateHandle(reference);
            handle.iHandle = created.iHandle;
        }
        return handle;
    }
};

// src: PC_PDB_2019 0x14080ce90 and 0x14080fe60
class BGSSynchronizedAnimationInstance
{
public:
    // Q14: These entry points receive an indirect handle copy. Keep the search copy across calls.
    bool FUN_14080ce90(const ObjectRefHandle& character, bool includeTarget);
    void FUN_14080fe60(const ObjectRefHandle& character);
};

// src: PC_PDB_2019, CurrentSynchAnimA element type
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI for ActionInput, reasoned name for the acting reference
class ActionInput
{
public:
    virtual ~ActionInput();

    TESObjectREFR* source;
};

// src: PC_PDB_2019, first base of BGSActionData
class BGSActionData : public ActionInput
{
};

// src: PC_PDB_2019, iterator type and array bases
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() {}
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    void operator++() { ++item; }
    T& operator*() const { return *item; }

    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

// src: PC_PDB_2019, manager bases
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSTSingletonSDMOpStaticBuffer;

template <class T, class SingletonPolicy>
class BSTSingletonSDM
{
    bool initialized;
};

// src: PC_PDB_2019, manager layout
class BGSSynchronizedAnimationManager :
    public BSTEventSink<AnimationDataSetupEvent>,
    public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded);

private:
    typedef BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator> AnimationArray;
    AnimationArray CurrentSynchAnimA;
};

// src: PC_PDB_2019 0x1408113d0
void BGSSynchronizedAnimationManager::PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded)
{
    if (!aTargetEventSucceeded)
    {
        ObjectRefHandle href =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(arData.source);
        AnimationArray::iterator animation = CurrentSynchAnimA.begin(), end = CurrentSynchAnimA.end();
        if (animation != end)
        {
            ObjectRefHandle character(href);
            do
            {
                if ((*animation)->FUN_14080ce90(character, false))
                {
                    // Q14: Refresh the argument copy for SwitchPlayerPerspective.
                    (*animation)->FUN_14080fe60(character = href);
                    break;
                }
                ++animation;
            } while (animation != end);
        }
    }
}
}   // namespace f4m_1408113d0

// @f4 0x140811870
namespace f4m_140811870 {
struct TableLock {
    void FUN_141b10930();
    void FUN_141b10bf0();
};

struct TableLockGuard {
    TableLockGuard(TableLock* l) : lock(l) { lock->FUN_141b10930(); }
    void Release()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }
    TableLock* lock;
};

struct Child {
};

struct Key {
    Key(uint32_t v) : value(v) {}
    uint32_t value;
};

bool FUN_14080ce90(Child* child, const Key& key, bool flag);

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T** ptr;
        iterator(T** p) : ptr(p) {}
        T* operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T**>(data) + size); }
};

class Owner {
public:
    bool FUN_140811870(const uint32_t* wanted);

    uint8_t unk00[0x18];
    PtrArray<Child> children;
    TableLock lock;
};

bool Owner::FUN_140811870(const uint32_t* wanted)
{
    TableLockGuard guard(&lock);
    bool found = false;
    PtrArray<Child>::iterator it = children.begin();
    PtrArray<Child>::iterator last = children.end();
    for (; it != last; ++it) {
        Key key(*wanted);
        found = FUN_14080ce90(*it, key, false);
        if (found)
            break;
    }
    guard.Release();
    return found;
}
}   // namespace f4m_140811870

// @f4 0x140811b00
namespace f4m_140811b00 {
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

struct IDScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t* GetData() const { return static_cast<uint32_t*>(allocator.data); }
};

struct LinkedIDSource
{
    void FUN_140811690(const uint32_t& key, IDScrapArray& results);
    bool FUN_140811b00(const uint32_t& key, const uint32_t& value);
};

bool LinkedIDSource::FUN_140811b00(const uint32_t& key, const uint32_t& value)
{
    IDScrapArray results;
    results.allocator.heap = 0;
    results.allocator.data = 0;
    results.allocator.capacity = 0;
    FUN_141b10d00(&results.base);
    uint32_t id = key;
    FUN_140811690(id, results);
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = results.base.size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
    {
        if (results.GetData()[i] == value)
            index = i;
    }
    bool found = index != 0xFFFFFFFF;
    if (results.allocator.data)
    {
        results.allocator.Deallocate();
        results.base.size = 0;
    }
    FUN_141b10fc0(&results.base);
    return found;
}
}   // namespace f4m_140811b00
