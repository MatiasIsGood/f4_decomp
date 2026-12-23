// src/f4staging/f4blk_1404b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404b8e30
namespace f4m_1404b8e30 {
// Constructor of a music track that plays a single sound, with its list of cue points.

void FUN_141b10fd0(BSTArrayHeapAllocator& allocator);
void FUN_141b10d00(BSTArrayBase& base);
void FUN_141b10d50(BSTArrayBase& base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

struct TrackIndex {
    uint32_t index;
    uint16_t flags;
};

struct CueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Pair {
    void* a;
    void* b;
    Pair() : a(0), b(0) {}
};

class BGSMusicTrack {
public:
    BGSMusicTrack();
    virtual ~BGSMusicTrack();
    void* unk08;
    void* unk10;
};

class BGSMusicSingleTrack : public BGSMusicTrack {
public:
    BGSMusicSingleTrack();
    virtual ~BGSMusicSingleTrack();

    Pair unk18;
    void* unk28;
    CueArray cues;
    void* unk48;
    uint32_t unk50;
    void* unk58;
    TrackIndex first;
    TrackIndex second;
};

static inline void Reset(TrackIndex* t)
{
    t->flags = 0;
    t->index = 0xffffffff;
}

// src: RTTI (class name and vtable)
BGSMusicSingleTrack::BGSMusicSingleTrack()
{
    unk28 = 0;
    CueArray* c = &cues;
    FUN_141b10fd0(c->allocator);
    FUN_141b10d00(c->base);
    c->base.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&c->allocator);
    FUN_141b10d50(c->base, &functor, 0, 4);
    unk48 = 0;
    unk50 = 0;
    unk58 = 0;
    Reset(&first);
    Reset(&second);
}
}   // namespace f4m_1404b8e30
