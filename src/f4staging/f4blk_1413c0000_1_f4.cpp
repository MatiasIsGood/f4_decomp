// src/f4staging/f4blk_1413c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1413c1b90
namespace f4m_1413c1b90 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);
};

namespace BSScript {
class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor();
    long uiRefCount;
};

}

template <class T, class P>
class BSTSmartPointer {
public:
    T* ptr;

    BSTSmartPointer(T* p) throw() : ptr(p)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }

    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
};

class GameVM {
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& aspFunctor);
};

extern GameVM* DAT_1458d3308;

namespace FUN_1413c9690 {
GameScript::DelayFunctor* CreatePlayBinkFunctor(void* apMemory, const BSFixedString& arg1, bool arg2, bool arg3, bool arg4, bool arg5, bool arg6, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);
}

// src: PC_PDB_2019 0x1413c1b90
bool FUN_1413c1b90(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1, bool arg2, bool arg3, bool arg4, bool arg5, bool arg6)
{
    void* memory = MemoryManager::GetInstance()->Allocate(0x30, 0, false);
    GameScript::DelayFunctor* functor;
    if (memory)
        functor = FUN_1413c9690::CreatePlayBinkFunctor(memory, arg1, arg2, arg3, arg4, arg5, arg6, apVM, auiStackID);
    else
        functor = 0;
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> spFunctor(functor);
    return DAT_1458d3308->QueuePostRenderCall(spFunctor);
}
}   // namespace f4m_1413c1b90
