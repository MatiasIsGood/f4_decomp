// src/f4staging/f4blk_1406c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1406c36c0
namespace f4m_1406c36c0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406c36c0
{
    UnkArray_1406c36c0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406c36c0
{
    UnkList_1406c36c0() { unk18 = false; }

    UnkArray_1406c36c0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406c36c0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureAcquire();
};

BGSProcedureBase* FUN_1406c36c0()
{
    return new BGSProcedureAcquire();
}
}   // namespace f4m_1406c36c0

// @f4 0x1406c3e30
namespace f4m_1406c3e30 {
// src: PC_PDB_2019 0x1406c3e30

extern "C" {
    __declspec(thread) extern uint32_t DAT_1438c99c0;
    __declspec(thread) extern uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

class MemoryManager {
    friend class BGSProcedureActivateExecState;
protected:
    static void UpdateInitState(char* mgr, uint32_t* state);
public:
    void Deallocate(void* ptr, bool aligned);
};

class IAIWorldLocation {
public:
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
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual const uint64_t& vb8(); // +0xb8
};

template <class T>
struct IBSTCreator {};

template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager {
public:
    void* Find(const uint64_t& key);
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSProcedureActivateExecState_Factory_1406c3e30 {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10(IAIWorldLocation* loc);
};

extern void FUN_140d6df30(void* p);
extern void FUN_140435e80(void* p);
extern BGSProcedureActivateExecState_Factory_1406c3e30* FUN_140004370(void* mgr, const uint64_t& key);

class BGSProcedureActivateExecState {
public:
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint8_t unk18[0x18];
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    IAIWorldLocation* unk40; // +0x40
    uint64_t unk48; // +0x48
    void* unk50;    // +0x50
    uint8_t unk58[0x0c];
    uint8_t unk64;  // +0x64

    virtual void RecycleChildren();
};

struct ScopedMemCtx_1406c3e30 {
    uint32_t prev;
    ScopedMemCtx_1406c3e30(uint32_t ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~ScopedMemCtx_1406c3e30() { DAT_146a8c9c0 = prev; }
};

void BGSProcedureActivateExecState::RecycleChildren()
{
    FUN_140d6df30(this ? &unk08 : 0);
    FUN_140435e80(this ? &unk10 : 0);
    {
        ScopedMemCtx_1406c3e30 memCtx(0x70);
        void* p = unk50;
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(p, false);
    }
    IAIWorldLocation* loc = unk40;
    unk30 = 0;
    unk38 = 0;
    unk50 = 0;
    if (loc) {
        const uint64_t& key = loc->vb8();
        typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> FactoryMgrT;
        BGSProcedureActivateExecState_Factory_1406c3e30* fac = FUN_140004370(&BSTSingletonImplicit<FactoryMgrT>::QInstance(), key);
        if (fac) {
            fac->v10(loc);
        }
    }
    unk40 = 0;
    unk64 = 0;
}
}   // namespace f4m_1406c3e30
