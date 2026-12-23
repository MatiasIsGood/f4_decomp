// src/f4staging/f4blk_141b20000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>

// @f4 0x141b261c0
namespace f4m_141b261c0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

extern void FUN_1400244d0(BSSpinLock* self, const char* id) throw();
template <class T>
struct BSAutoLockThrowFreePolicy {
    static void Lock(T& lock) throw() { FUN_1400244d0(&lock, 0); }
    static void Unlock(T& lock) throw() { lock.Unlock(); }
};

extern unsigned int FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void Add(const T& item) throw() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned index = FUN_141b10d80(this, functor, this->capacity, sizeof(T));
        if (index != -1)
            new (&(*this)[index]) T(item);
    }
};

namespace Rumble {
enum RUMBLE_TYPE { RUMBLE_TYPE_SMALL = 1 };
enum RUMBLE_PATTERN {};
void AddPatternRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime, RUMBLE_PATTERN aeRumblePattern, unsigned int auiPeriod);
}

namespace {
struct Pattern {
    float fIntensity;
    float fTime;
    Rumble::RUMBLE_PATTERN ePattern;
    unsigned int uiPeriod;
    unsigned int uiElapsed;
};
}

extern BSSpinLock DAT_145b5be50;
extern BSTArray<Pattern, BSTArrayHeapAllocator> DAT_145b5be20, DAT_145b5be38;

// src: PC_PDB_2019 0x141b261c0
void Rumble::AddPatternRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime, RUMBLE_PATTERN aeRumblePattern, unsigned int auiPeriod)
{
    MemoryContextScope scope(0x56);
    BSAutoLock<BSSpinLock, BSAutoLockThrowFreePolicy> lock(DAT_145b5be50);
    Pattern ptemp;
    ptemp.fIntensity = afIntensity;
    ptemp.fTime = afTime * 1000.0f;
    ptemp.uiElapsed = 0;
    ptemp.ePattern = aeRumblePattern;
    ptemp.uiPeriod = auiPeriod ? auiPeriod : (unsigned int)floorf(ptemp.fTime);
    if (aeType == RUMBLE_TYPE_SMALL)
        DAT_145b5be38.Add(ptemp);
    else
        DAT_145b5be20.Add(ptemp);
}
}   // namespace f4m_141b261c0

// @f4 0x141b26a10
namespace f4m_141b26a10 {
struct RumbleEffect {
    float strength;
    float duration;
    unsigned pattern;
    unsigned period;
    unsigned elapsed;
};

struct RumbleEffects : BSTArrayHeapAllocator, BSTArrayBase {
    RumbleEffect* entries() const { return static_cast<RumbleEffect*>(data); }
    RumbleEffect* begin() const { if (!size) return 0; return entries(); }
};

void FUN_141b26a10(const float& deltaTime, float& output, RumbleEffects& effects) {
    for (RumbleEffect* effect = effects.begin();;) {
        RumbleEffect* end = !effects.size ? 0 : effects.entries() + effects.size;
        if (effect == end)
            break;
        float half = effect->period * 0.5f;
        float phase = static_cast<float>(effect->elapsed % effect->period);
        float strength;
        switch (effect->pattern) {
        case 1:
            strength = phase > half ? effect->strength : 0.0f;
            break;
        case 2:
            if (effect->elapsed < half)
                strength = phase / half * effect->strength;
            else
                strength = (1.0f - (phase - half) / half) * effect->strength;
            break;
        case 3:
            if (phase < half)
                strength = phase / half * effect->strength;
            else
                strength = (phase - half) / half * effect->strength;
            break;
        default:
            strength = effect->strength;
        }
        output = output > strength ? output : strength;
        effect->elapsed += static_cast<unsigned>(floor(deltaTime * 1000.0f));
        if (effect->elapsed > effect->duration) {
            unsigned index = static_cast<unsigned>(effect - effects.entries());
            unsigned remaining = effects.size - index - 1;
            unsigned moved = remaining < 1u ? remaining : 1u;
            effects.MoveItems(effects.data, index, effects.size - moved, moved, sizeof(RumbleEffect));
            --effects.size;
            effect = !effects.size ? 0 : effects.entries() + index;
        } else {
            ++effect;
        }
    }
}
}   // namespace f4m_141b26a10
