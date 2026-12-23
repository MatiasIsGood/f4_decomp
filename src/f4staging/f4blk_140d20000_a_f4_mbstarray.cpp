// src/f4staging/f4blk_140d20000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d2ae40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d2ae40 {
#define BSTARRAY_SPECIAL_MEMBERS

struct PositionPlayerEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

namespace DeferredDeleter
{
    class QueueStatusEvent;
}

template <class Event>
class BSTEventSource
{
public:
    ~BSTEventSource();

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class IDDQueueCollection;
extern IDDQueueCollection* DAT_145a73d10;

template <class T>
class BSTSingletonExplicit
{
public:
    ~BSTSingletonExplicit()
    {
        DAT_145a73d10 = 0;
    }
};

class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    virtual ~IDDQueueCollection()
    {
        aQueues.Clear();
    }

    BSTArray<void*> aQueues;
};

extern void* DAT_145a73d18;

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM()
    {
        DAT_145a73d18 = 0;
    }

    static void KillSDM(T* apInstance)
    {
        apInstance->T::~T();
    }

    unsigned char unk00;
};

namespace
{
    // src: PC_PDB_2019 0x140d2ae40
    class DDQueueCollection
        : public BSTSingletonSDM<DDQueueCollection>
        , public BSTEventSink<PositionPlayerEvent>
        , public BSTEventSource<DeferredDeleter::QueueStatusEvent>
        , public IDDQueueCollection
    {
    public:
        bool bEnabled;
    };
}

template void BSTSingletonSDM<DDQueueCollection>::KillSDM(DDQueueCollection* apInstance);
}   // namespace f4m_140d2ae40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
