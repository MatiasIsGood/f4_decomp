// src/f4staging/f4blk_1406b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406bc040
namespace f4m_1406bc040 {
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
//   BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedurePatrolExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc040

// @f4 0x1406bc090
namespace f4m_1406bc090 {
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
//   BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedurePlayIdleExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc090

// @f4 0x1406bc0e0
namespace f4m_1406bc0e0 {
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
//   BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureRangeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc0e0

// @f4 0x1406bc130
namespace f4m_1406bc130 {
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
//   BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureSandboxExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc130

// @f4 0x1406bc180
namespace f4m_1406bc180 {
class IProcedureTreeExecState;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1406bc180(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedureTreeExecState>;
}   // namespace f4m_1406bc180

// @f4 0x1406bc1d0
namespace f4m_1406bc1d0 {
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
//   BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureSitSleepExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc1d0

// @f4 0x1406bc220
namespace f4m_1406bc220 {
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
//   BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureStayAwayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc220

// @f4 0x1406bc270
namespace f4m_1406bc270 {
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
//   BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTravelExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc270

// @f4 0x1406bc2c0
namespace f4m_1406bc2c0 {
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
//   BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc2c0

// @f4 0x1406bc310
namespace f4m_1406bc310 {
struct CreatorDispatch;
struct MemoryManager;

extern const CreatorDispatch DAT_142cf0738;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct RandomProcedureCreator {
    const CreatorDispatch* dispatch;

    RandomProcedureCreator* FUN_1406bc310(uint32_t destructionFlags);
};

RandomProcedureCreator* RandomProcedureCreator::FUN_1406bc310(uint32_t destructionFlags)
{
    dispatch = &DAT_142cf0738;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bc310

// @f4 0x1406bc360
namespace f4m_1406bc360 {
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
//   BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeRandomExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc360

// @f4 0x1406bc3b0
namespace f4m_1406bc3b0 {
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
//   BSTDerivedCreator<BGSProcedureTreeSequence, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeSequence_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc3b0

// @f4 0x1406bc400
namespace f4m_1406bc400 {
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
//   BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeSequenceExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc400

// @f4 0x1406bc450
namespace f4m_1406bc450 {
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
//   BSTDerivedCreator<BGSProcedureTreeSimultaneous, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeSimultaneous_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc450

// @f4 0x1406bc4a0
namespace f4m_1406bc4a0 {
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
//   BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeSimultaneousExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc4a0

// @f4 0x1406bc4f0
namespace f4m_1406bc4f0 {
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
//   BSTDerivedCreator<BGSProcedureTreeStacked, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeStacked_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc4f0

// @f4 0x1406bc540
namespace f4m_1406bc540 {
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
//   BSTDerivedCreator<BGSProcedureTreeStackedExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeStackedExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc540

// @f4 0x1406bc590
namespace f4m_1406bc590 {
class IProcedureTreeExecState;

// The creator interface for one product type.  src: RTTI
template <class T>
struct IBSTCreator {
    const void* const* vtable;
};

struct HeapManager;

extern const void* DAT_142cf0968[];
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

// Scalar deleting destructor of an exec-state creator: resets the vtable to the interface and frees the object when asked.
IBSTCreator<IProcedureTreeExecState>* FUN_1406bc590(IBSTCreator<IProcedureTreeExecState>* creator, unsigned int flags)
{
    creator->vtable = DAT_142cf0968;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406bc590

// @f4 0x1406bc5e0
namespace f4m_1406bc5e0 {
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
//   BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureUseMagicExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc5e0

// @f4 0x1406bc630
namespace f4m_1406bc630 {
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
//   BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureUseWeaponExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc630

// @f4 0x1406bc680
namespace f4m_1406bc680 {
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
//   BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureWaitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc680

// @f4 0x1406bc6d0
namespace f4m_1406bc6d0 {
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
//   BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureWanderExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc6d0

// @f4 0x1406bc720
namespace f4m_1406bc720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1406bc720(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bc720

// @f4 0x1406bc780
namespace f4m_1406bc780 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_141b0f450(char* buffer, unsigned* fence);
extern "C" void FUN_141b0f2e0(char* buffer, void* block, bool freeIt);

struct ProcedureItemCreatorEntry
{
	void* Key;
	void* Value;
	ProcedureItemCreatorEntry* pNext;
};

// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor' // src: PDB 1.10.155
ProcedureItemCreatorEntry* FUN_1406bc780(ProcedureItemCreatorEntry* entry, int flags)
{
	entry->pNext = nullptr;
	FUN_141b41e60(entry);
	if (flags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0((char*)DAT_1438cc980, entry, false);
	}
	return entry;
}
}   // namespace f4m_1406bc780

// @f4 0x1406bc7e0
namespace f4m_1406bc7e0 {
class IAIWorldLocation;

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

// src: RTTI (IBSTCreator<IAIWorldLocation> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IAIWorldLocation>* IBSTCreator_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc7e0

// @f4 0x1406bc830
namespace f4m_1406bc830 {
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

// src: RTTI (IBSTCreator<IProcedureTreeExecState> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* IBSTCreator_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406bc830

// @f4 0x1406bc880
namespace f4m_1406bc880 {
// MemoryManager globals and functions // src: PDB 1.10.155
extern const void * const DAT_142cf0738;
extern void *DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void *FUN_141b0f450(void *a1, void *a2);
void *FUN_141b0f2e0(void *a1, void *a2, int a3);

struct IBSTCreator_IProcedureTreeItem {
    const void *vftable;
};

void *FUN_1406bc880(IBSTCreator_IProcedureTreeItem *thisPtr, int a2)
{
    thisPtr->vftable = &DAT_142cf0738;
    if (a2 & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_1406bc880

// @f4 0x1406bc8d0
namespace f4m_1406bc8d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406c8460(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406bc8d0(void* object, uint32_t flags)
{
    FUN_1406c8460(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bc8d0

// @f4 0x1406bc930
namespace f4m_1406bc930 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bc930(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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
}   // namespace f4m_1406bc930

// @f4 0x1406bc980
namespace f4m_1406bc980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406cbf20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bc980(void* apArg1, int apArg2)
{
    FUN_1406cbf20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bc980

// @f4 0x1406bc9e0
namespace f4m_1406bc9e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406d2820(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bc9e0(void* apArg1, int apArg2)
{
    FUN_1406d2820(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bc9e0

// @f4 0x1406bca40
namespace f4m_1406bca40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct PackageData
{
    PackageData* FUN_1406bca40(uint32_t deletionFlags);
};

void FUN_1406e4170(PackageData* data);

PackageData* PackageData::FUN_1406bca40(uint32_t deletionFlags)
{
    FUN_1406e4170(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bca40

// @f4 0x1406bcaa0
namespace f4m_1406bcaa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406e74e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bcaa0(void* apArg1, int apArg2)
{
    FUN_1406e74e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcaa0

// @f4 0x1406bcb00
namespace f4m_1406bcb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406fe230(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bcb00(void* apArg1, int apArg2)
{
    FUN_1406fe230(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcb00

// @f4 0x1406bcb60
namespace f4m_1406bcb60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140705ef0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bcb60(void* apArg1, int apArg2)
{
    FUN_140705ef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcb60

// @f4 0x1406bcbc0
namespace f4m_1406bcbc0 {
extern const void* const DAT_142cef788[];
void FUN_14072aa20(void* subobject);
extern const void* const DAT_142cef648[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSProcedureTreeConditionalItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSProcedureTreeConditionalItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cef788;
    FUN_14072aa20(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = DAT_142cef648;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1406bcbc0

// @f4 0x1406bcc30
namespace f4m_1406bcc30 {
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

// Execution state of a one-child procedure tree node (BGSProcedureTreeOneChildExecState).
struct ProcedureTreeOneChildExecState
{
    ProcedureTreeOneChildExecState* FUN_1406bcc30(uint32_t flags);
};

void FUN_1406b9650(ProcedureTreeOneChildExecState* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ProcedureTreeOneChildExecState* ProcedureTreeOneChildExecState::FUN_1406bcc30(uint32_t flags)
{
    FUN_1406b9650(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406bcc30

// @f4 0x1406bcc90
namespace f4m_1406bcc90 {
struct MemoryManager;

class BGSProcedureTreeRandom
{
public:
    BGSProcedureTreeRandom* FUN_1406bcc90(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140705ef0(BGSProcedureTreeRandom* tree);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BGSProcedureTreeRandom* BGSProcedureTreeRandom::FUN_1406bcc90(uint32_t deletionFlags)
{
    FUN_140705ef0(this);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bcc90

// @f4 0x1406bccf0
namespace f4m_1406bccf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1406b9650(Object*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1406bccf0(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        FUN_141b111f0(&apArg1->m18, apArg2);
        apArg1->m28 = 0;
    }
    FUN_141b10fc0(&apArg1->m28);
    FUN_141b11250(&apArg1->m18);
    FUN_1406b9650(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bccf0

// @f4 0x1406bcd80
namespace f4m_1406bcd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140705ef0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bcd80(void* apArg1, int apArg2)
{
    FUN_140705ef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcd80

// @f4 0x1406bcde0
namespace f4m_1406bcde0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406b9650(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bcde0(void* apArg1, int apArg2)
{
    FUN_1406b9650(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcde0

// @f4 0x1406bce40
namespace f4m_1406bce40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140705ef0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bce40(void* apArg1, int apArg2)
{
    FUN_140705ef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bce40

// @f4 0x1406bcea0
namespace f4m_1406bcea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cefeb8[];
extern unsigned char DAT_1438cc980[];
void* FUN_1406bf810(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_1406bcea0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cefeb8;
    FUN_1406bf810(apArg1, apArg2);
    if (apArg1->m8 != 0)
    {
        FUN_141b111f0(&apArg1->m8);
        apArg1->m18 = 0;
    }
    FUN_141b10fc0(&apArg1->m18);
    FUN_141b11250(&apArg1->m8);
    apArg1->m0 = DAT_142c49808;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcea0

// @f4 0x1406bcf40
namespace f4m_1406bcf40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140705ef0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bcf40(void* apArg1, int apArg2)
{
    FUN_140705ef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bcf40

// @f4 0x1406bcfa0
namespace f4m_1406bcfa0 {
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

class BGSProcedureTreeStackedExecState
{
public:
    BGSProcedureTreeStackedExecState* FUN_1406bcfa0(uint32_t flags);
};

void FUN_1406b9650(BGSProcedureTreeStackedExecState* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSProcedureTreeStackedExecState* BGSProcedureTreeStackedExecState::FUN_1406bcfa0(uint32_t flags)
{
    FUN_1406b9650(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406bcfa0
