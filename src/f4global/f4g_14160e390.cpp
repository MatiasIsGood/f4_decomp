#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include "BSTArray.h"
#include "MemoryManager.h"
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
class AnimationClipDataSingleton;
extern AnimationClipDataSingleton* DAT_1458d0770;
struct SingletonRegistration : BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
    ~SingletonRegistration() { DAT_1458d0770 = 0; }
};
// Both sink base destructors restore the base vtable inline.
template <class E> inline BSTEventSink<E>::~BSTEventSink() {}
template <class E> struct EventDispatcher
{
    char state[16];
    BSTEventSource<E> source;
};
extern EventDispatcher<AnimationDataSetupEvent>* DAT_1458cec78;
extern EventDispatcher<AnimationDataCleanupEvent>* DAT_1458cec80;
extern void FUN_14002fce0(BSTEventSource<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*);
extern void FUN_14002fb40(BSTEventSource<AnimationDataCleanupEvent>*,
                          BSTEventSink<AnimationDataCleanupEvent>*);
// Each free checks the initialization fence inline before calling Deallocate.
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
inline void FreeAnimationMemory(void* data)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(data, false);
}
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};
struct LoadedGraphData
{
    ~LoadedGraphData();
};
class BoundAnimationData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCount> class BSTSmartPointer;
typedef BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> BoundAnimationPtr;
extern void FUN_140cfacb0(const BSFixedString&, const BSFixedString&);
extern void FUN_141619620(const BSFixedString&, BoundAnimationData* const&);
struct SubgraphClipData;
template <class K, class V> struct ClipTable;
extern void FUN_141616730(ClipTable<SubgraphIdentifier, SubgraphClipData*>*);
extern void FUN_1416167f0(ClipTable<BSFixedString, BoundAnimationData*>*);
extern void FUN_1416168c0(ClipTable<BSFixedString, const LoadedGraphData*>*);
extern void FUN_141618190(BSTArray<BoundAnimationPtr, BSTArrayHeapAllocator>*, bool);
struct ReleaseEntry
{
    static __forceinline void apply(const BSFixedString& key, BSFixedString& value)
    {
        FUN_140cfacb0(key, value);
    }
    static __forceinline void apply(const BSFixedString& key, BoundAnimationData*& value)
    {
        FUN_141619620(key, value);
    }
    static __forceinline void apply(const BSFixedString&, const LoadedGraphData*& value)
    {
        if (value)
        {
            const LoadedGraphData* old = value;
            old->~LoadedGraphData();
            FreeAnimationMemory(const_cast<LoadedGraphData*>(old));
        }
    }
    static __forceinline void apply(const SubgraphIdentifier&, SubgraphClipData*& value);
};
template <class K, class V> struct ClipTable
{
    struct Entry
    {
        K key;
        V value;
        Entry* next;
    };
    unsigned allocatorState, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline void erase(Entry* item, unsigned n)
    {
        while (n--)
        {
            if (item->next)
            {
                ReleaseEntry::apply(item->key, item->value);
                item->next = 0;
                item->~Entry();
            }
            ++item;
        }
    }
    __forceinline void clear(bool freeMemory = false)
    {
        if (entries)
        {
            erase(entries, capacity);
            if (freeMemory)
            {
                FreeAnimationMemory(entries);
                entries = 0;
                capacity = 0;
            }
        }
        else
        {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }
};
template <class K, class V> struct ClipMap
{
    void* hashPolicy;
    ClipTable<K, V> table;
};
struct SubgraphClipData
{
    BSFixedString RootBehaviorName;
    ClipMap<BSFixedString, BSFixedString> mAnimationToAnimationFilepath;
    struct BoundArray : BSTArray<BoundAnimationPtr, BSTArrayHeapAllocator>
    {
        ~BoundArray() { FUN_141618190(this, true); }
    } spBoundAnimHolderA;
    __forceinline void releaseMembers()
    {
        spBoundAnimHolderA.~BoundArray();
        mAnimationToAnimationFilepath.table.clear(true);
        RootBehaviorName.~BSFixedString();
    }
};
__forceinline void ReleaseEntry::apply(const SubgraphIdentifier&, SubgraphClipData*& value)
{
    if (value)
    {
        SubgraphClipData* p = value;
        p->releaseMembers();
        FreeAnimationMemory(p);
    }
}
class AnimationClipDataSingleton : public SingletonRegistration,
                                   public BSTEventSink<AnimationDataSetupEvent>,
                                   public BSTEventSink<AnimationDataCleanupEvent>
{
    ClipMap<BSFixedString, const LoadedGraphData*> mClipGeneratorData;
    ClipMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;
    ClipMap<SubgraphIdentifier, SubgraphClipData*> mSubgraphData;

  public:
    virtual ~AnimationClipDataSingleton();
    virtual int ProcessEvent(const AnimationDataSetupEvent&, void*);
    virtual int ProcessEvent(const AnimationDataCleanupEvent&, void*);
};
// src: PC_PDB_2019 0x14160e390
AnimationClipDataSingleton::~AnimationClipDataSingleton()
{
    if (DAT_1458cec78)
        FUN_14002fce0(&DAT_1458cec78->source, this);
    if (DAT_1458cec80)
        FUN_14002fb40(&DAT_1458cec80->source, this);
    mClipGeneratorData.table.clear();
    mSubgraphData.table.clear();
    mAnimationOffsetData.table.clear();
    FUN_141616730(&mSubgraphData.table);
    FUN_1416167f0(&mAnimationOffsetData.table);
    FUN_1416168c0(&mClipGeneratorData.table);
}
