// src/f4staging/f4blk_1426e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426e3bc0
namespace f4m_1426e3bc0 {
// BSScript::ObjectBindPolicy::BindObject  // src: PDB 1.10.155
// Binds a script object through the VM bind interface while the thread's
// binding context marker is set, then lets the policy post the new handle.

extern __declspec(thread) int DAT_146a8c9c0;  // per-thread context marker at .tls + 0x9c0

// Saves the thread's context marker and sets a new one for the scope.
struct MarkerScope {  // src: reasoned
    int saved;
    MarkerScope(int aiTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aiTag; }
};

struct IVMObjectBindInterface {  // BSScript::IVMObjectBindInterface  // src: PDB 1.10.155
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void BindObject(const void* apObj, unsigned __int64 auiCObjHandle, bool abUnused);
};

struct ObjectBindPolicy {  // BSScript::ObjectBindPolicy  // src: PDB 1.10.155
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void PostBindObject(unsigned __int64 auiCObjHandle);
    unsigned __int64 uiUnused08;              // +0x08
    IVMObjectBindInterface* pBindInterface;   // +0x10
};

void FUN_1426e3bc0(ObjectBindPolicy* pPolicy, const void* apObj, unsigned __int64 auiCObjHandle)
{
    MarkerScope scope(22);

    if (pPolicy->pBindInterface != nullptr) {
        pPolicy->pBindInterface->BindObject(apObj, auiCObjHandle, false);
        pPolicy->PostBindObject(auiCObjHandle);
    }

    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_1426e3bc0

// @f4 0x1426e3ca0
namespace f4m_1426e3ca0 {
// Thread-local state value; saved, set to 0x16 for the duration of the call, then restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct Handler_1426e3ca0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08(void** item);
};

struct Owner_1426e3ca0
{
    void* unk00;
    void* unk08;
    Handler_1426e3ca0* handler;   // 0x10
};

// Forwards a non-null item to the owner's handler with the thread-local state temporarily set to 0x16.
void FUN_1426e3ca0(Owner_1426e3ca0* owner, void** item)
{
    if (*item && owner->handler)
    {
        int saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x16;
        owner->handler->Unk08(item);
        DAT_146a8c9c0 = saved;
    }
}
}   // namespace f4m_1426e3ca0
