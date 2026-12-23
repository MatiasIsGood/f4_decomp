// src/f4staging/f4blk_1406b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1406b9000
namespace f4m_1406b9000 {
struct IProcedureTreeItem;  // IProcedureTreeItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1406b9000();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IProcedureTreeItemPtrArray::FUN_1406b9000()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1406b9000

// @f4 0x1406b9040
namespace f4m_1406b9040 {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1406b9040();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::FUN_1406b9040()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1406b9040

// @f4 0x1406b93e0
namespace f4m_1406b93e0 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_1406b93e0 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void FUN_1406bf110(Entry_1406b93e0* entry, uint64_t* out);

struct Map_1406b93e0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[769];
    Entry_1406b93e0* items;

    void FUN_1406b93e0();
};

void Map_1406b93e0::FUN_1406b93e0() {
    Entry_1406b93e0* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    FUN_1406bf110(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_1406b93e0

// @f4 0x1406b9480
namespace f4m_1406b9480 {
struct NamedScatterEntry;

// One slot of the table: a BSFixedString key, its value and the chain link.
struct NamedScatterEntry {
    const char* key;
    void* value;
    NamedScatterEntry* next;
};

// A scatter table keyed by BSFixedString whose slots live in a fixed inline buffer.
struct NamedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    char storage[0x308];
    NamedScatterEntry* entries;
};

void FUN_1406bf120(NamedScatterEntry* entry, void** value);
void FUN_141b41e60(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void FUN_1406b9480(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                FUN_1406bf120(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
        table->lastFree = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1406b9480

// @f4 0x1406b9620
namespace f4m_1406b9620 {
// Object with the vtable pointer at 0 and a stored member at 0x8.
struct ImplObject {
    void* vtable;
    char storage_0008;
};

extern char DAT_142cef788;
extern char DAT_142cef648;
void FUN_14072aa20(void* storage);

// Destroys the stored member, then leaves the object with the base vtable.
void FUN_1406b9620(ImplObject* object) {
    object->vtable = &DAT_142cef788;
    FUN_14072aa20(&object->storage_0008);
    object->vtable = &DAT_142cef648;
}
}   // namespace f4m_1406b9620

// @f4 0x1406b9650
namespace f4m_1406b9650 {
extern "C" void* FUN_1406bf130();
extern "C" void* FUN_1406beae0(void* self, void* arg);
extern "C" void* DAT_142cef8c8;
extern "C" void* DAT_142c49808;

struct Cls_1406b9650 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_1406b9650(Cls_1406b9650* self)
{
    void* rsi = self->unk08;
    self->vtable = &DAT_142cef8c8;
    if (rsi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rsi);
        void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[5])(rsi);
        void* rax = FUN_1406bf130();
        void* result = FUN_1406beae0(rax, rbx);
        if (result != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(result);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(result, rsi);
        }
    }
    self->unk08 = nullptr;
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_1406b9650

// @f4 0x1406b96e0
namespace f4m_1406b96e0 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void FUN_1406b96e0();
};

void FUN_1406b9650(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_1406b96e0()
{
    array.Destroy();
    FUN_1406b9650(this);
}
}   // namespace f4m_1406b96e0

// @f4 0x1406b9870
namespace f4m_1406b9870 {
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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationInteriorCell_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9870

// @f4 0x1406b98c0
namespace f4m_1406b98c0 {
// IBSTCreator<IAIWorldLocation> vftable, addressed directly (checker compares resolved addresses).
extern char DAT_142cf0570;

extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1406b98c0 {
public:
    void* vtbl;         // +0x00

    Cls1406b98c0* FUN_1406b98c0(int flags);
};

Cls1406b98c0* Cls1406b98c0::FUN_1406b98c0(int flags)
{
    vtbl = &DAT_142cf0570;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1406b98c0

// @f4 0x1406b9910
namespace f4m_1406b9910 {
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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationPrimitive_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9910

// @f4 0x1406b9960
namespace f4m_1406b9960 {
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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationRefRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9960

// @f4 0x1406b99b0
namespace f4m_1406b99b0 {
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
//   AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureAcquireExecState_BGSProcedureTreeExecStateFactory_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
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
}   // namespace f4m_1406b99b0

// @f4 0x1406b9a00
namespace f4m_1406b9a00 {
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
//   AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9a00

// @f4 0x1406b9a50
namespace f4m_1406b9a50 {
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
//   AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureDialogueActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9a50

// @f4 0x1406b9aa0
namespace f4m_1406b9aa0 {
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
//   AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureDialogueExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9aa0

// @f4 0x1406b9af0
namespace f4m_1406b9af0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

class IProcedureTreeExecState;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

class ProcedureTreeExecStateCreator : public IBSTCreator<IProcedureTreeExecState>
{
public:
    virtual ~ProcedureTreeExecStateCreator() {}
    virtual IProcedureTreeExecState* Create() { return 0; }
};

ProcedureTreeExecStateCreator* FUN_1406b9af0(ProcedureTreeExecStateCreator* creator, unsigned int flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406b9af0

// @f4 0x1406b9b40
namespace f4m_1406b9b40 {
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

// src: reasoned name (an exec-state creator scalar deleting destructor; the base IBSTCreator destructor is inline)
IBSTCreator<IProcedureTreeExecState>* FUN_1406b9b40(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9b40

// @f4 0x1406b9b90
namespace f4m_1406b9b90 {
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
//   AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureEscortExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9b90

// @f4 0x1406b9be0
namespace f4m_1406b9be0 {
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
//   AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFindExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9be0

// @f4 0x1406b9c30
namespace f4m_1406b9c30 {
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
//   AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFleeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9c30

// @f4 0x1406b9c80
namespace f4m_1406b9c80 {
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
//   AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFlightGrabExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9c80

// @f4 0x1406b9cd0
namespace f4m_1406b9cd0 {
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
//   AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFollowExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9cd0

// @f4 0x1406b9d20
namespace f4m_1406b9d20 {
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
//   AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureGuardExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9d20

// @f4 0x1406b9d70
namespace f4m_1406b9d70 {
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
//   AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureHeadtrackExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9d70

// @f4 0x1406b9dc0
namespace f4m_1406b9dc0 {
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
//   AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureHoldPositionExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9dc0

// @f4 0x1406b9e10
namespace f4m_1406b9e10 {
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

// src: RTTI (AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* HoverExecStateCreator_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9e10

// @f4 0x1406b9e60
namespace f4m_1406b9e60 {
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
//   AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureKeepAnEyeOnExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9e60

// @f4 0x1406b9eb0
namespace f4m_1406b9eb0 {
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
//   AutoRegisterCreator<BGSProcedureLockUnlockExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureLockUnlockExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9eb0

// @f4 0x1406b9f00
namespace f4m_1406b9f00 {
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
//   AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureOrbitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9f00

// @f4 0x1406b9f50
namespace f4m_1406b9f50 {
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
//   AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedurePatrolExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9f50

// @f4 0x1406b9fa0
namespace f4m_1406b9fa0 {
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
//   AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedurePlayIdleExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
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
}   // namespace f4m_1406b9fa0

// @f4 0x1406b9ff0
namespace f4m_1406b9ff0 {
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
void* FUN_1406b9ff0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406b9ff0
