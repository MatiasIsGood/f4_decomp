// src/f4staging/f4blk_140eb0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x140ebf810
#pragma push_macro("CH")
namespace f4m_140ebf810 {
class Actor;
class MemoryManager;

extern bool FUN_140dbb9d0(void *self, void *arChannelA);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int FUN_140ec9db0(void *self, void *aP0);
extern unsigned int FUN_140ec9cd0(void *self, void *aP0);
extern unsigned int FUN_140ec9d40(void *self, void *aP0);
extern unsigned int FUN_140ec9b10(void *self, void *aP0);
extern unsigned int FUN_140ec9c60(void *self, void *aP0);
extern unsigned int FUN_140ec9bf0(void *self, void *aP0);
extern unsigned int FUN_140ec9aa0(void *self, void *aP0);
extern unsigned int FUN_140ec9a30(void *self, void *aP0);
extern unsigned int FUN_140ec9b80(void *self, void *aP0);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class BSFixedString {
public:
    BSFixedString(const char *s);
    BSFixedString(const BSFixedString &o);
    ~BSFixedString();
    const char *data;
};

struct BSTSmartPointerIntrusiveRefCount {
    BSTSmartPointerIntrusiveRefCount() : refCount(0) {}
    uint32_t refCount;
};

class BSAnimationGraphChannel : public BSTSmartPointerIntrusiveRefCount {
public:
    BSAnimationGraphChannel(const BSFixedString &n) : name(n), field18(0) {}
    virtual ~BSAnimationGraphChannel();
    static void *operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0((MemoryManager *)DAT_1438cc980, size, 0, false);
    }
    BSFixedString name;
    uint32_t field18;
};

template <class A, class T> class PlayerPitchDeltaSmoothedChannel {
public:
    PlayerPitchDeltaSmoothedChannel();
    virtual ~PlayerPitchDeltaSmoothedChannel();
    char pad[0x18];
};
template <class A, class T> class PlayerDirectionSmoothedChannel {
public:
    PlayerDirectionSmoothedChannel();
    float pad[2];
};
template <class A, class T> class PlayerFirstSpeedSmoothedChannel {
public:
    PlayerFirstSpeedSmoothedChannel();
    virtual ~PlayerFirstSpeedSmoothedChannel();
    char pad[0x20];
};
template <class A, class T> class PlayerControllerXSumChannel {
public:
    PlayerControllerXSumChannel();
    float pad[2];
};
template <class A, class T> class PlayerControllerYSumChannel {
public:
    PlayerControllerYSumChannel();
    float pad[2];
};
template <class A, class T> class PlayerControllerYSmoothedChannel {
public:
    PlayerControllerYSmoothedChannel();
    virtual ~PlayerControllerYSmoothedChannel();
    char pad[0x18];
};
template <class A, class T> class PlayerControllerXSmoothedChannel {
public:
    PlayerControllerXSmoothedChannel();
    virtual ~PlayerControllerXSmoothedChannel();
    char pad[0x18];
};
template <class A, class T> class PlayerControllerXRawChannel {};
template <class A, class T> class PlayerControllerYRawChannel {};

template <class A, class T, template <class, class> class Impl>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Impl<A, T> {
public:
    __forceinline BSTAnimationGraphDataChannel(const BSFixedString &n, A *o) : BSAnimationGraphChannel(n), owner(o) { field18 = 0; }
    A *owner;
};

#define CH(Impl) BSTAnimationGraphDataChannel<Actor, float, Impl>

bool FUN_140ebf810(void *self, void *arChannelA) {
    char *base = (char *)self;
    if (FUN_140dbb9d0(self, arChannelA)) {
    FUN_140ec9db0(arChannelA, new CH(PlayerPitchDeltaSmoothedChannel)(BSFixedString("PitchDeltaSmoothed"), (Actor *)(base - 0x48)));
    FUN_140ec9cd0(arChannelA, new CH(PlayerDirectionSmoothedChannel)(BSFixedString("DirectionSmoothed"), (Actor *)(base - 0x48)));
    FUN_140ec9d40(arChannelA, new CH(PlayerFirstSpeedSmoothedChannel)(BSFixedString("FirstPersonSpeedSmoothed"), (Actor *)(base - 0x48)));
    FUN_140ec9b10(arChannelA, new CH(PlayerControllerXSumChannel)(BSFixedString("fControllerXSum"), (Actor *)(base - 0x48)));
    FUN_140ec9c60(arChannelA, new CH(PlayerControllerYSumChannel)(BSFixedString("fControllerYSum"), (Actor *)(base - 0x48)));
    FUN_140ec9bf0(arChannelA, new CH(PlayerControllerYSmoothedChannel)(BSFixedString("fControllerYSmoothed"), (Actor *)(base - 0x48)));
    FUN_140ec9aa0(arChannelA, new CH(PlayerControllerXSmoothedChannel)(BSFixedString("fControllerXSmoothed"), (Actor *)(base - 0x48)));
    FUN_140ec9a30(arChannelA, new CH(PlayerControllerXRawChannel)(BSFixedString("fControllerXRaw"), (Actor *)(base - 0x48)));
    FUN_140ec9b80(arChannelA, new CH(PlayerControllerYRawChannel)(BSFixedString("fControllerYRaw"), (Actor *)(base - 0x48)));
    return true;
    }
    return false;
}
}   // namespace f4m_140ebf810
#pragma pop_macro("CH")
