// src/f4staging/f4blk_140ba0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140ba90c0
namespace f4m_140ba90c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Sub {
    virtual void v0();
    virtual void v8();
    virtual bool v10();
};

extern "C" {
    void __fastcall FUN_140ba93f0(void* self);
    void __fastcall FUN_14210eed0(void* self, float dt, uint64_t flags);
    void* __fastcall FUN_14204bfd0();
    void __fastcall FUN_14204cb90(void* q, void* msg, uint32_t type);
    extern float DAT_145b5b6d4;
    extern void* DAT_1458d0ac8;
}

struct PromptMenu_140ba90c0 {
    uint8_t unk0[0x61];
    uint8_t m_61;
    uint8_t unk1[0x9e];
    Sub* m_100;
    float m_108;
    uint8_t unk2[4];
    uint8_t m_110;
    uint8_t unk3[0x27];
    uint8_t m_138;
    uint8_t unk4[7];
    BSSpinLock m_140;

    void AdvanceMovie(float dt, uint64_t flags);
};

// src: PC_PDB_2019 0x140ba90c0
void PromptMenu_140ba90c0::AdvanceMovie(float dt, uint64_t flags) {
    uint8_t changed;
    {
        LockGuard guard(&m_140);
        changed = m_138;
        m_138 = 0;
    }
    if (changed) {
        FUN_140ba93f0(this);
    }
    FUN_14210eed0(this, dt, flags);
    if (m_61) {
        m_108 -= DAT_145b5b6d4;
        if (m_108 < 0.0f) {
            m_108 = 0.0f;
        }
        if (!m_100->v10() || (m_110 && m_108 == 0.0f)) {
            m_110 = 0;
            void* q = DAT_1458d0ac8;
            FUN_14204cb90(q, FUN_14204bfd0(), 3);
        }
    }
}
}   // namespace f4m_140ba90c0

// @f4 0x140ba9360
namespace f4m_140ba9360 {
class BSFixedString;

// src: modding community (UIMessageQueue; FUN_14204cb90 is AddMessage)
class UIMessageQueue {
public:
    void FUN_14204cb90(const BSFixedString& menu, uint32_t type);
};

extern UIMessageQueue* DAT_1458d0ac8;  // the UI message queue (modding community: UIMessageQueue::GetSingleton)

// src: modding community (ButtonEvent: the value at +0x38, the held time at +0x3C; +0x24 marks it handled)
struct PromptButtonEvent {
    uint8_t unk00[0x24];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
    float heldDown;     // 3C
};

// src: reasoned layout from this function: the prompt's callback (slot 1 answers it; +0x24 waits for a release)
class PromptCallback {
public:
    virtual void v00();
    virtual void v01();

    uint8_t unk08[0x1c];
    bool onRelease;   // 24
};

// src: RTTI (.?AVPromptMenu@@); fields from this function
struct PromptMenuView {
    uint8_t unk00[0x51];
    bool active;               // 51
    uint8_t unk52[0x9e];
    PromptCallback* callback;  // F0
};

extern float DAT_143781fa8;            // the hold time a press needs
const BSFixedString& FUN_14204bfd0();  // the prompt menu's name

// src: RTTI (slot 8 of PromptMenu's vtable); the function's name is not known. When active, answers the prompt on a
// long enough press (or on the release, by the callback's +0x24), hides the menu (message 3) and marks the event
// handled.
void FUN_140ba9360(PromptMenuView* menu, PromptButtonEvent* event)
{
    if (!menu->active) {
        return;
    }
    PromptCallback* callback = menu->callback;
    if (callback->onRelease) {
        if (event->value == 0.0f || DAT_143781fa8 > event->heldDown) {
            return;
        }
    } else if (event->value != 0.0f || 0.0f > event->heldDown) {
        return;
    }
    callback->v01();
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(FUN_14204bfd0(), 3);
    event->handled = 2;
}
}   // namespace f4m_140ba9360
