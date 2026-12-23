// src/f4staging/f4blk_1406b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406ba040
namespace f4m_1406ba040 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureSandboxExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba040

// @f4 0x1406ba090
namespace f4m_1406ba090 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureSayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba090

// @f4 0x1406ba0e0
namespace f4m_1406ba0e0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* SitSleepExecStateCreator_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba0e0

// @f4 0x1406ba130
namespace f4m_1406ba130 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureStayAwayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba130

// @f4 0x1406ba180
namespace f4m_1406ba180 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTravelExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba180

// @f4 0x1406ba1d0
namespace f4m_1406ba1d0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba1d0

// @f4 0x1406ba220
namespace f4m_1406ba220 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeRandom_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba220

// @f4 0x1406ba270
namespace f4m_1406ba270 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeRandomExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba270

// @f4 0x1406ba2c0
namespace f4m_1406ba2c0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeSequence_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba2c0

// @f4 0x1406ba310
namespace f4m_1406ba310 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeSequenceExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba310

// @f4 0x1406ba360
namespace f4m_1406ba360 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeSimultaneous_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba360

// @f4 0x1406ba3b0
namespace f4m_1406ba3b0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeSimultaneousExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba3b0

// @f4 0x1406ba400
namespace f4m_1406ba400 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeStacked_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba400

// @f4 0x1406ba450
namespace f4m_1406ba450 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeStackedExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba450

// @f4 0x1406ba4a0
namespace f4m_1406ba4a0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureUseIdleMarkerExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba4a0

// @f4 0x1406ba4f0
namespace f4m_1406ba4f0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142cf0968;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VIProcedureTreeExecState@@@@6B@ - IBSTCreatorDestructor
    // block through the shared pool when the low bit of the flag asks for it.
    void *IBSTCreatorDestructor_IProcedureTreeExecState(unsigned char flag);
};

void *CreatorStub::IBSTCreatorDestructor_IProcedureTreeExecState(unsigned char flag)
{
    *(void **)this = &DAT_142cf0968;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1406ba4f0

// @f4 0x1406ba540
namespace f4m_1406ba540 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureUseWeaponExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba540

// @f4 0x1406ba590
namespace f4m_1406ba590 {
struct ProcedureStateCreator
{
    const void* dispatch;

    ProcedureStateCreator* FUN_1406ba590(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf0968[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

ProcedureStateCreator* ProcedureStateCreator::FUN_1406ba590(uint32_t flags)
{
    dispatch = DAT_142cf0968;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ba590

// @f4 0x1406ba5e0
namespace f4m_1406ba5e0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureWanderExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba5e0

// @f4 0x1406ba630
namespace f4m_1406ba630 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142cf0570;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VIAIWorldLocation@@@@6B@ - IBSTCreatorDestructor
    // block through the shared pool when the low bit of the flag asks for it.
    void *IBSTCreatorDestructor_IAIWorldLocation(unsigned char flag);
};

void *CreatorStub::IBSTCreatorDestructor_IAIWorldLocation(unsigned char flag)
{
    *(void **)this = &DAT_142cf0570;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1406ba630

// @f4 0x1406ba680
namespace f4m_1406ba680 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterFactory_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* object, uint32_t flags)
{
    object->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba680

// @f4 0x1406ba6d0
namespace f4m_1406ba6d0 {
class IAIWorldLocation;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct WorldLocationCreator : IBSTCreator<IAIWorldLocation>
{
    WorldLocationCreator* FUN_1406ba6d0(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

WorldLocationCreator* WorldLocationCreator::FUN_1406ba6d0(uint32_t deletionFlags)
{
    IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ba6d0

// @f4 0x1406ba720
namespace f4m_1406ba720 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterFactory_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* object, uint32_t flags)
{
    object->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba720

// @f4 0x1406ba770
namespace f4m_1406ba770 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class IProcedureTreeExecState;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the acquire procedure execution state (BSTDerivedCreator, RTTI).
class AcquireExecStateCreator : public IBSTCreator<IProcedureTreeExecState>
{
public:
    IProcedureTreeExecState* Create();

    AcquireExecStateCreator* FUN_1406ba770(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
AcquireExecStateCreator* AcquireExecStateCreator::FUN_1406ba770(uint32_t flags)
{
    this->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406ba770

// @f4 0x1406ba7c0
namespace f4m_1406ba7c0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureActivateExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba7c0

// @f4 0x1406ba810
namespace f4m_1406ba810 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDialogueActivateExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba810

// @f4 0x1406ba860
namespace f4m_1406ba860 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDialogueExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba860

// @f4 0x1406ba8b0
namespace f4m_1406ba8b0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDoneExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba8b0

// @f4 0x1406ba900
namespace f4m_1406ba900 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureEatExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba900

// @f4 0x1406ba950
namespace f4m_1406ba950 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureEscortExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba950

// @f4 0x1406ba9a0
namespace f4m_1406ba9a0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFindExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba9a0

// @f4 0x1406ba9f0
namespace f4m_1406ba9f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406ba9f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406ba9f0

// @f4 0x1406baa40
namespace f4m_1406baa40 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFlightGrabExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406baa40

// @f4 0x1406baa90
namespace f4m_1406baa90 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFollowExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406baa90

// @f4 0x1406baae0
namespace f4m_1406baae0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureGuardExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406baae0

// @f4 0x1406bab30
namespace f4m_1406bab30 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureHeadtrackExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bab30

// @f4 0x1406bab80
namespace f4m_1406bab80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bab80(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bab80

// @f4 0x1406babd0
namespace f4m_1406babd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406babd0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406babd0

// @f4 0x1406bac20
namespace f4m_1406bac20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bac20(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bac20

// @f4 0x1406bac70
namespace f4m_1406bac70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bac70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bac70

// @f4 0x1406bacc0
namespace f4m_1406bacc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bacc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bacc0

// @f4 0x1406bad10
namespace f4m_1406bad10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bad10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bad10

// @f4 0x1406bad60
namespace f4m_1406bad60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bad60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bad60

// @f4 0x1406badb0
namespace f4m_1406badb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406badb0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406badb0

// @f4 0x1406bae00
namespace f4m_1406bae00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bae00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bae00

// @f4 0x1406bae50
namespace f4m_1406bae50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bae50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_1406bae50

// @f4 0x1406baea0
namespace f4m_1406baea0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406baea0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_1406baea0

// @f4 0x1406baef0
namespace f4m_1406baef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406baef0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_1406baef0

// @f4 0x1406baf40
namespace f4m_1406baf40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406baf40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_1406baf40

// @f4 0x1406baf90
namespace f4m_1406baf90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0738;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406baf90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0738;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_1406baf90

// @f4 0x1406bafe0
namespace f4m_1406bafe0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0738;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bafe0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0738;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_1406bafe0
