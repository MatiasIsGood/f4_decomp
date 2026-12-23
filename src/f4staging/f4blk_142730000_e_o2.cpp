// src/f4staging/f4blk_142730000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14273e0a0
namespace f4m_14273e0a0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Param_14273e0a0 {
    uint8_t unk00[0x6c];
    uint32_t state6c;
    uint8_t unk70[0x30];
    uint8_t sub_a0[8];
};

struct Obj_14273e0a0 {
    uint8_t unk00[0xbdc4];
    BSSpinLock lock;
    uint8_t unkbdcc[0x1c];
    uint8_t sub_bde8[8];
    uint32_t count_bdf0;
};

extern "C" {
void FUN_14275d2c0(void* a, void* b);
void FUN_14275d340(void* b, Param_14273e0a0* p);
}

void FUN_14273e0a0(Obj_14273e0a0* self, Param_14273e0a0* p) {
    p->state6c = 2;
    LockGuard guard(&self->lock);
    FUN_14275d2c0(p->sub_a0, self->sub_bde8);
    FUN_14275d340(self->sub_bde8, p);
    ++self->count_bdf0;
}
}   // namespace f4m_14273e0a0

// @f4 0x14273e700
namespace f4m_14273e700 {
// src: PC_PDB_2019 0x14273e700

extern "C" {
    extern __declspec(thread) unsigned DAT_146a8c9c0;
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

namespace BSScript {
    class IVirtualMachine {};
    class ErrorLogger {};
    class Stack;

    namespace Internal {
        class VirtualMachine;
        class CodeTasklet {
        public:
            virtual ~CodeTasklet() throw();
            volatile long uiRefCount;
            unsigned char pad0C[0x1C];
            unsigned eResumeReason;
            unsigned char pad2C[0x24];
        };
    }

    class Stack {
    public:
        unsigned char pad00[0x88];
        Internal::CodeTasklet* pOwningTasklet;
    };
}

extern "C" BSScript::Internal::CodeTasklet* FUN_14276e230(
    void* apMem, BSScript::Stack* apStack, BSScript::IVirtualMachine* apVM, BSScript::ErrorLogger* apLogger) throw();

class MemoryManager {
    friend class BSScript::Internal::VirtualMachine;
protected:
    static void UpdateInitState(char* apBuffer, unsigned* apuiInitFence) throw();
public:
    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
};

namespace BSScript {
    namespace Internal {
        class VirtualMachine : public IVirtualMachine {
        public:
            unsigned char pad00[0x80];
            ErrorLogger* pErrorLogger;

            void PushTask(CodeTasklet* apTasklet) throw();
            bool StartScriptExecution(Stack* apStack);
        };
    }
}

struct SavedContext { unsigned value; };
struct TaskRef { BSScript::Internal::CodeTasklet* ptr; };

bool BSScript::Internal::VirtualMachine::StartScriptExecution(BSScript::Stack* apStack) {
    SavedContext saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x13;

    TaskRef task;
    task.ptr = apStack->pOwningTasklet;
    if (task.ptr) {
        _InterlockedIncrement(&task.ptr->uiRefCount);
        task.ptr->eResumeReason = 5;
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
        }
        void* pMem = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(CodeTasklet), 0, false);
        if (pMem) {
            CodeTasklet* pNew = FUN_14276e230(pMem, apStack, this, pErrorLogger);
            if (pNew) {
                _InterlockedIncrement(&pNew->uiRefCount);
                task.ptr = pNew;
            }
        }
        task.ptr->eResumeReason = 2;
    }

    PushTask(task.ptr);
    if (_InterlockedExchangeAdd(&task.ptr->uiRefCount, -1) - 1 == 0) {
        delete task.ptr;
    }

    DAT_146a8c9c0 = saved.value;
    return true;
}
}   // namespace f4m_14273e700
