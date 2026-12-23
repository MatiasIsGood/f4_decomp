// src/f4staging/f4blk_140d20000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x140d2d210
namespace f4m_140d2d210 {
// src: PC_PDB_2019 0x140d2d210
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};
class NiAVObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() { if (_InterlockedDecrement(&refCount) == 0) DeleteThis(); }
};
struct Queue_140d2d210 { uint8_t pad[8]; };
void FUN_140d2d210(Queue_140d2d210* self, NiAVObject* const* aItem)
{
    MemoryContextScope scope(0x56);
    NiAVObject* p = *aItem;
    if (p) p->IncRef();
    if (p) p->DecRef();
}
}   // namespace f4m_140d2d210

// @f4 0x140d2d270
namespace f4m_140d2d270 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t DAT_146a8c9c0;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140d2d270(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x73);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 1));
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace f4m_140d2d270

// @f4 0x140d2d3d0
namespace f4m_140d2d3d0 {
// src: PC_PDB_2019 0x140d2d3d0
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};
class BSCloneReserver {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() { if (_InterlockedDecrement(&refCount) == 0) DeleteThis(); }
};
struct Queue_140d2d3d0 { uint8_t pad[8]; };
void FUN_140d2d3d0(Queue_140d2d3d0* self, BSCloneReserver* const* aItem)
{
    MemoryContextScope scope(0x56);
    BSCloneReserver* p = *aItem;
    if (p) p->IncRef();
    if (p) p->DecRef();
}
}   // namespace f4m_140d2d3d0

// @f4 0x140d2d540
namespace f4m_140d2d540 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t DAT_146a8c9c0;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140d2d540(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x56);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 6));
        v1 = (int *)(v3 + 6);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace f4m_140d2d540

// @f4 0x140d2d5a0
namespace f4m_140d2d5a0 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
char FUN_140d2d160(int64_t, uint32_t *);
void FUN_140d33ac0(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140d2d5a0(int64_t a1,uint64_t a2)
{
    char v2;
    uint32_t home_8 [2];

    home_8[0] = 0;
    MemoryContextScope ctx0(0x56);
    v2 = (char)((*(vfunc_t *)**(uint64_t **)(a1 + 0xe80)) ((uint64_t *)(a1 + 0xe80),a2,home_8));
    if (v2 != '\0') {
        v2 = FUN_140d2d160(a1 + 0xe00,home_8);
        if (v2 == '\0') {
            FUN_140d33ac0((uint8_t *)(a1 + 0x80), (uint8_t *)home_8);
        }
    }
    return;
}
}   // namespace f4m_140d2d5a0

// @f4 0x140d2d630
namespace f4m_140d2d630 {
class RefObject_140d2d630 {
public:
    virtual ~RefObject_140d2d630();
    virtual void DeleteThis();
    long m_uiRefCount;
};

template <class T>
class NiPointer_140d2d630 {
public:
    NiPointer_140d2d630() : m_pObject(0) {}
    ~NiPointer_140d2d630()
    {
        T* pObject = m_pObject;
        if (pObject) {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }
    T* m_pObject;
};

class Source_140d2d630 {
public:
    virtual void Get(void* apArg, NiPointer_140d2d630<RefObject_140d2d630>& arResult);
};

struct ContextGuard_140d2d630 {
    ContextGuard_140d2d630(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ContextGuard_140d2d630() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct Owner_140d2d630 {
    unsigned char pad000[0x800];
    Source_140d2d630 source;
};

// src: PC_PDB_2019 0x140d2d630
void FUN_140d2d630(Owner_140d2d630* apOwner, void* apArg)
{
    ContextGuard_140d2d630 guard(0x56);
    NiPointer_140d2d630<RefObject_140d2d630> spResult;
    apOwner->source.Get(apArg, spResult);
}
}   // namespace f4m_140d2d630
