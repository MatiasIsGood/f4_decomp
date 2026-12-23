// src/f4staging/f4blk_141710000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141713780
namespace f4m_141713780 {
// src: PC_PDB_2019 0x141713780
// A BSFixedString owns a string-table entry released by the engine's destructor.
class BSFixedString {
public:
    ~BSFixedString();
};

// Havok reference-counted objects keep a 16-bit count and a 16-bit flag word together.
class hkbAnimationBindingWithTriggers {
public:
    void** vftable;
    unsigned short refCount;
    unsigned short flags;
};

struct BSTSmartPointerHavokRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key Key;
    Value Value;
    ~BSTScatterTableDefaultKVStorage();
};

// The storage releases its value before the string key is destroyed.
template <class Key, class Value>
BSTScatterTableDefaultKVStorage<Key, Value>::~BSTScatterTableDefaultKVStorage()
{
    hkbAnimationBindingWithTriggers* value = (hkbAnimationBindingWithTriggers*)this->Value.ptr;
    if (value && value->flags) {
        unsigned long current, updated;
        do {
            current = *(unsigned long*)&value->refCount;
            updated = current ^ (((unsigned short)(current - 1) ^ current) & 0xfffful);
        } while (_InterlockedCompareExchange((long*)&value->refCount, (long)updated, (long)current) != (long)current);
        if ((unsigned short)updated == 0)
            ((void(__fastcall**)(hkbAnimationBindingWithTriggers*))value->vftable)[3](value);
    }
}

template struct BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> >;
}   // namespace f4m_141713780

// @f4 0x141713af0
namespace f4m_141713af0 {
// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData: deleted through its virtual destructor when the
// reference count at +0x30 drops to zero)
class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    long& RefCount() { return *(long*)((char*)this + 0x30); }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&RefCount());
        if (count == 0)
            delete this;
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x141713af0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64>;
}   // namespace f4m_141713af0

// @f4 0x141713d30
namespace f4m_141713d30 {
class hkbAnimationBindingWithTriggers;
class hkbStateMachine;
class hkbBehaviorGraph;
class BShkbGlobalTransitionData : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    template<class T> static void Release(T* pointer) { pointer->removeReference(); }
};
template<class T,class RefPolicy> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if(pointer) RefPolicy::Release(pointer); }
    T* pointer;
};
typedef BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount> AnimationPointer;
void FUN_1417160d0(const BSFixedString&,const AnimationPointer&);
struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key,class Value,class Storage> struct BSTScatterTableEntry {};
template<class Entry> struct BSTScatterTableHeapAllocator {};
template<class Key,class Value,class Storage,class Hash,class Allocator,unsigned int Alignment> struct BSTScatterTableTraits {};
template<class Key,class Value> struct ScatterTraitsFor {
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableTraits<Key,Value,Storage,BSTScatterTableDefaultHashPolicy<Key>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key,Value,Storage> >,8> Type;
};
template<class Traits> class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
    unsigned char tableState[40];
private:
    template<class F> void KillTable(F& callback,bool freeMemory);
};
typedef ScatterTraitsFor<BSFixedString,AnimationPointer>::Type AnimationTraits;
template<> inline BSTScatterTableBase<AnimationTraits>::~BSTScatterTableBase() { KillTable(FUN_1417160d0,true); }
template<class Key,class Value> struct ScatterStorage : BSTScatterTableBase<typename ScatterTraitsFor<Key,Value>::Type> {};
template<class Key,class Value> struct BehaviorMap {
    unsigned char traits[8];
    ScatterStorage<Key,Value> table;
};
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Bytes]; } storage;
};
void FUN_141b10fc0(BSTArrayBase*);
struct LoadedBehavior;
template<class T,class Allocator> class BSTArray : public Allocator {
public:
    void Clear(bool freeMemory);
    ~BSTArray() { Clear(true); FUN_141b10fc0(&base); }
    BSTArrayBase base;
};
struct SharedBehaviorGraphData {
    ~SharedBehaviorGraphData();
    BehaviorMap<BSFixedString,AnimationPointer> AnimationBindingMap;
    BehaviorMap<BSFixedString,int> mNameToEventID,mNameToVariableID,mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> > LoadedSubBehaviorA;
    BehaviorMap<unsigned short,hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData,BSTSmartPointerHavokRefCount> spGlobalTransitionData;
};
// src: PC_PDB_2019 0x141713d30
SharedBehaviorGraphData::~SharedBehaviorGraphData() {}
}   // namespace f4m_141713d30
