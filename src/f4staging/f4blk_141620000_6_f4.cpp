// src/f4staging/f4blk_141620000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1416268c0
namespace f4m_1416268c0 {
// The per-thread script-operation flag this routine raises (TLS offset 0x9c0).
extern "C" __declspec(thread) uint32_t g_146a8c9c0;

// Saves the thread flag on construction and restores it on destruction.
struct TlsGuard
{
    uint32_t m_uiSaved;
    TlsGuard(uint32_t uiValue) : m_uiSaved(g_146a8c9c0) { g_146a8c9c0 = uiValue; }
    ~TlsGuard() { g_146a8c9c0 = m_uiSaved; }
};

// The 0x58-byte stack block filled by the constructor and released by the
// destructor.  src: reasoned name
struct ScriptStack
{
    uint8_t m_auBytes[0x58];
};

// The handler stored at owner+0x378; only its slot 0x50 and flag byte are used.
// src: reasoned name
struct Handler
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50(ScriptStack* pStack);   // +0x50
    uint8_t m_auGap08[0x1aa - 8];
    uint8_t m_ucFlag1aa;                      // +0x1aa
};

// The extra object stored at owner+0x3b8.  src: reasoned name
struct Extra
{
    uint8_t m_auGap00[0x30];
    void*   m_pField30;   // +0x30
};

// The script owner.  src: reasoned name
struct Owner
{
    uint8_t  m_auGap000[0x1c8];
    uint8_t  m_object1c8[0x378 - 0x1c8];   // +0x1c8
    Handler* m_pHandler378;                // +0x378
    uint8_t  m_auGap380[0x3b8 - 0x380];
    Extra*   m_pExtra3b8;                  // +0x3b8
};

extern "C" void FUN_14161eb00(Owner* self);
extern "C" void FUN_141720530(ScriptStack* pStack, void* pSource, void* pObject, uint32_t uiFlags);
extern "C" void FUN_1417205b0(ScriptStack* pStack);
extern "C" void FUN_14161e580(Owner* self, ScriptStack* pStack, void* pArg);

// Runs the pending script call through the handler, guarded by the thread flag.
// src: reasoned name
bool FUN_1416268c0(Owner* self, void* pArg)
{
    TlsGuard guard(0x73);

    if (self->m_pHandler378 != 0 && self->m_pHandler378->m_ucFlag1aa != 0)
    {
        FUN_14161eb00(self);

        Extra* pExtra = self->m_pExtra3b8;
        void* pObject = pExtra != 0 ? pExtra->m_pField30 : 0;

        ScriptStack stack;
        FUN_141720530(&stack, self->m_object1c8, pObject, 0);

        self->m_pHandler378->v50(&stack);
        FUN_14161e580(self, &stack, pArg);
        FUN_1417205b0(&stack);
    }

    return true;
}
}   // namespace f4m_1416268c0
