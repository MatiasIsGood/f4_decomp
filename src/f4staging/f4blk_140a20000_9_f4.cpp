// src/f4staging/f4blk_140a20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a29500
namespace f4m_140a29500 {
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Result event payload: an array of hit indicator results.  src: RTTI (class key)
class DirectionalHitIndicatorResultEvent
{
public:
    ~DirectionalHitIndicatorResultEvent()
    {
        if (results.data)
        {
            results.Deallocate();
            resultCount.size = 0;
        }
        FUN_141b10fc0(&resultCount);
        FUN_141b11250(&results);
    }

    BSTArrayHeapAllocator results;
    BSTArrayBase resultCount;
};

template <class T>
class BSTValueRequestEvent;

// src: RTTI (class key)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// Storage for the most recent value, constructed only while hasValue is set.  src: reasoned name
template <class T>
struct BSTValueEventSlot
{
    ~BSTValueEventSlot()
    {
        if (hasValue)
        {
            reinterpret_cast<T*>(storage)->~T();
            hasValue = false;
        }
    }

    uint64_t storage[(sizeof(T) + 7) / 8];
    bool hasValue;
};

// The request event source the value source registers with.
struct ValueRequestSource
{
    uint8_t unk00;
};

// Owner of the hit indicator request source.
struct HitIndicatorRequestOwner
{
    void* unk00;
    void* unk08;
    ValueRequestSource requests;
};

extern HitIndicatorRequestOwner* DAT_145a60e78;

void FUN_140a2b4a0(ValueRequestSource* source, void* sink);
void FUN_140a2a1a0(void* valueSource);

// src: RTTI (vtable ??_7?$BSTValueEventSource@VDirectionalHitIndicatorResultEvent@@@@6B@)
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    ~BSTValueEventSource();
    int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    BSTValueEventSlot<T> value;
};

// Unregisters from the request source and resets the source; the stored value is destroyed afterwards.
// src: RTTI (vtable ??_7?$BSTValueEventSource@VDirectionalHitIndicatorResultEvent@@@@6B@)
template <>
BSTValueEventSource<DirectionalHitIndicatorResultEvent>::~BSTValueEventSource()
{
    if (DAT_145a60e78)
        FUN_140a2b4a0(&DAT_145a60e78->requests, this);
    FUN_140a2a1a0(this);
}
}   // namespace f4m_140a29500
