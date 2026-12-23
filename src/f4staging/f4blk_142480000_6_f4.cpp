// src/f4staging/f4blk_142480000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142486d60
namespace f4m_142486d60 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142486d60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Files the allocations of a scope under a memory context.
struct Unknown142486d60ContextScope {
    Unknown142486d60ContextScope(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown142486d60ContextScope() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

class BSIMusicType;

// An event of the music manager.  src: f4decomp_symbols.json (BSMusicEvent)
struct BSMusicEvent;

// A receiver of events of type T.  src: f4decomp_symbols.json (BSTEventSink)
template <class T>
class BSTEventSink;

// A sender of events of type T.  src: f4decomp_symbols.json (BSTEventSource)
template <class T>
class BSTEventSource {
public:
    // src: f4decomp_symbols.json (BSTEventSource<BSMusicEvent>::RegisterSink)
    void RegisterSink(BSTEventSink<T>* apSink);
};

// The music types waiting to play, kept in priority order.
class Unknown142486d60MusicArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves the music type at an index to its place in the priority order.
void FUN_142488380(Unknown142486d60MusicArray* apArray, uint32_t auiIndex);

extern BSIMusicType* DAT_146593c70;
extern Unknown142486d60MusicArray DAT_146593c88;
extern BSTEventSource<BSMusicEvent> DAT_146593ca0;
extern BSIMusicType DAT_1438a3180;
extern BSTEventSink<BSMusicEvent> DAT_1438a31d0;

namespace BSMusicManager {
    void InitSDM();
}

// Starts the music manager with the default music type queued.  src: f4decomp_symbols.json (BSMusicManager::InitSDM)
void BSMusicManager::InitSDM()
{
    Unknown142486d60ContextScope context(0x31);
    Unknown142486d60Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_146593c88;
    uint32_t index = DAT_146593c88.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), DAT_146593c88.capacity, sizeof(BSIMusicType*));
    functor.vtable = DAT_142c496c8;
    if (index != (uint32_t)-1) {
        BSIMusicType** slot = static_cast<BSIMusicType**>(DAT_146593c88.data) + index;
        if (slot) {
            *slot = &DAT_1438a3180;
        }
        FUN_142488380(&DAT_146593c88, index);
    }
    DAT_146593c70 = &DAT_1438a3180;
    DAT_146593ca0.RegisterSink(&DAT_1438a31d0);
}

}   // namespace f4m_142486d60
