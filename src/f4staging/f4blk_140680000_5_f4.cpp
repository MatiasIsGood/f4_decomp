// src/f4staging/f4blk_140680000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1406851f0
namespace f4m_1406851f0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x1406851f0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void ProcessClone(NiCloningProcess&);long refs;unsigned fC;};class __declspec(align(16)) NiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;};class __declspec(align(16)) NiMatrix3{public:float rows[3][4];};class BSFaceGenNiNode:public NiNode{public:NiMatrix3 BaseRotation;void*spAnimationData;float fLastTime;unsigned short usFlags;void*SourceModel;BSFaceGenNiNode();void CopyMembers(BSFaceGenNiNode*,NiCloningProcess&);virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* BSFaceGenNiNode::CreateClone(NiCloningProcess&arCloneData){Tag tag(0x4d);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(BSFaceGenNiNode),0x10,true);BSFaceGenNiNode*result=memory?new(memory)BSFaceGenNiNode:0;CopyMembers(result,arCloneData);ProcessClone(arCloneData);return result;}
}   // namespace f4m_1406851f0

// @f4 0x140685720
namespace f4m_140685720 {
class BSFixedString;
class BSTriShape;
class NiAVObject;

class ScrapHeap
{
public:
    void* Allocate(size_t bytes, size_t alignment);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    // Key and mapped value are constructed only for occupied buckets.
    uintptr_t storage[2];
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits { typedef Allocator AllocatorType; };

template <class Entry> class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* heap;
    Entry* entries;
};

template <class Traits> class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const void* sentinel;
    typename Traits::AllocatorType allocator;
};

extern "C" const uint32_t DAT_1437341e0;

template <class Key, class Value> class BSTScrapHashMap
{
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<Entry>, 8> Traits;

    class Table : public BSTScatterTableBase<Traits>
    {
    public:
        explicit Table(unsigned int minimumCapacity)
        {
            const unsigned int bucketCount = RoundCapacity(minimumCapacity);
            this->capacity = bucketCount;
            this->sentinel = &DAT_1437341e0;
            this->freeCount = bucketCount;
            this->freeIndex = bucketCount;
        }

        void Allocate(ScrapHeap* heap)
        {
            this->allocator.heap = heap;
            Entry* entries = static_cast<Entry*>(heap->Allocate(this->capacity * sizeof(Entry), 16));
            this->allocator.entries = entries;
            if (entries)
                ClearLinks(entries, this->capacity);
        }

    private:
        static unsigned int RoundCapacity(unsigned int minimumCapacity)
        {
            unsigned int bucketCount = 1;
            unsigned int bits = 31;
            while (bucketCount < minimumCapacity && bits--)
                bucketCount *= 2;
            return bucketCount;
        }

        static void ClearLinks(Entry* entries, unsigned int count)
        {
            for (; count; --count, ++entries)
                entries->next = 0;
        }
    };

    uintptr_t hashMapState;
    Table table;

public:
    explicit BSTScrapHashMap(unsigned int minimumCapacity) : table(minimumCapacity) {}
    void Allocate(ScrapHeap* heap) { table.Allocate(heap); }
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsSegmentedTriShape();
    virtual BSTriShape* IsBSTriShape();
};

class NiNode : public NiAVObject
{
private:
    unsigned char sceneState[0x120];

protected:
    NiAVObject** children;
    unsigned short childCapacity;
    unsigned short childCount;
};

class BSFaceGenNiNode : public NiNode
{
public:
    virtual void FixSkinInstances(NiNode* skeleton, bool update);
    void FixSkinInstances(NiNode* skeleton, BSTriShape* shape, BSTScrapHashMap<BSFixedString, NiAVObject*>& bones, bool update);
};

// src: PC_PDB_2019 0x140685720
void BSFaceGenNiNode::FixSkinInstances(NiNode* skeleton, bool update)
{
    if (skeleton) {
        BSTScrapHashMap<BSFixedString, NiAVObject*> bones(128);
        bones.Allocate(MemoryManager::GetSingleton().GetThreadScrapHeap());
        for (unsigned int i = 0; i < childCount; ++i) {
            NiAVObject* child = children[i];
            if (child) {
                BSTriShape* shape = child->IsBSTriShape();
                if (shape)
                    FixSkinInstances(skeleton, shape, bones, update);
            }
        }
    }
}
}   // namespace f4m_140685720
