// src/f4staging/f4blk_1400f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x1400fd050
namespace f4m_1400fd050 {
// src: PDB 1.10.155
struct TESObjectCELL {
    unsigned char pad0[0x44];
    unsigned char cCellState;
};

// src: PDB 1.10.155
struct GridCell {
    TESObjectCELL* pCell;
};

struct GridCellArray;
struct TESWorldSpace;

// src: PDB 1.10.155
struct TES {
    unsigned char pad0[0x18];
    GridCellArray* pGridCellA;
    unsigned char pad20[0x38];
    TESObjectCELL* pInteriorCell;
    unsigned char pad60[0x78];
    TESWorldSpace* pWorldSpace;

    void UpdateFadeNodesForAttachedCells();
};

extern unsigned DAT_1436d9b50;       // uGridsToLoad
extern unsigned __int64 DAT_1458cf080;

// src: PDB 1.10.155 GridCellArray::Get
extern GridCell* FUN_1401d2d00(GridCellArray* pGridCellArray, int iX, int iY);
// src: PDB 1.10.155 TESObjectCELL::UpdateFadeNodes
extern void FUN_1403b6160(TESObjectCELL* pCell);
// src: PDB 1.10.155 TESWorldSpace::GetSkyCell
extern TESObjectCELL* FUN_1404968a0(TESWorldSpace* pWorldSpace);

// src: PDB 1.10.155
void TES::UpdateFadeNodesForAttachedCells() {
    if (DAT_1458cf080 != 0) {
        TESObjectCELL* pCell = this->pInteriorCell;
        if (pCell != nullptr && pCell->cCellState == 8)
            FUN_1403b6160(pCell);

        unsigned int uGrids = DAT_1436d9b50;
        for (unsigned int i = 0; i < uGrids; ++i) {
            unsigned int j = 0;
            if (uGrids != 0) {
                do {
                    GridCell* pGridCell = FUN_1401d2d00(this->pGridCellA, i, j);
                    TESObjectCELL* pGridCellRef = pGridCell->pCell;
                    if (pGridCellRef != nullptr && pGridCellRef->cCellState == 8)
                        FUN_1403b6160(pGridCellRef);
                    uGrids = DAT_1436d9b50;
                    ++j;
                } while (j < uGrids);
            }
        }

        TESWorldSpace* pWorldSpace = this->pWorldSpace;
        if (pWorldSpace != nullptr) {
            TESObjectCELL* pSkyCell = FUN_1404968a0(pWorldSpace);
            if (pSkyCell != nullptr && pSkyCell->cCellState == 8)
                FUN_1403b6160(pSkyCell);
        }
    }
}
}   // namespace f4m_1400fd050

// @f4 0x1400fd350
namespace f4m_1400fd350 {
class DispatchInterface1400fd350_28 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_1400fd350(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface1400fd350_28*>(value1)->Invoke(1);
    return;
}
}   // namespace f4m_1400fd350

// @f4 0x1400fd740
namespace f4m_1400fd740 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1400fd740_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1400fd740_32 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_1400fd740(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x110);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x110) = 0;
        const uint32_t atomicValue361 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value131)->value));
        if (!(atomicValue361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1400fd740_32*>(value131)->Invoke(1);
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    if (!(value521 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x100) = 0;
        const uint32_t atomicValue751 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue751 != 0)) {
            const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface1400fd740_54*>(value521)->Invoke();
        }
    }
}
}   // namespace f4m_1400fd740

// @f4 0x1400fd940
namespace f4m_1400fd940 {
class DispatchInterface1400fd940_28 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_1400fd940(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x108);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface1400fd940_28*>(value1)->Invoke(1);
    return;
}
}   // namespace f4m_1400fd940

// @f4 0x1400fd980
namespace f4m_1400fd980 {
// src: PC_PDB_2019 0x1400fd980

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" unsigned int DAT_1458d0a20;
extern "C" unsigned char DAT_1458d09e4;

extern "C" void* DAT_143727b00;
extern "C" void* DAT_143727b18;
extern "C" void* DAT_14372b550;
extern "C" void* DAT_143727b48;
extern "C" void* DAT_143727b90;
extern "C" void* DAT_143727b60;
extern "C" void* DAT_143727ae8;

extern "C" void* DAT_1458d09e8;
extern "C" void* DAT_1458d09f0;
extern "C" void* DAT_1458d09f8;
extern "C" void* DAT_1458d0a00;
extern "C" void* DAT_1458d0a08;
extern "C" void* DAT_1458d0a10;
extern "C" void* DAT_1458d0a18;

struct NiAVObject;
struct NiNode;

template <class T>
struct NiPointerLocal
{
    T* ptr;
};

struct DBTraitsArgsType
{
    unsigned char flags;
};

enum BSResourceErrorCode
{
    BSRESOURCE_ERROR_OK = 0
};

struct RefObject
{
    void* vtable;
    volatile long refCount;
};

struct QueryContext
{
    NiPointerLocal<NiNode> spparticle;
    unsigned char flags;
};

extern "C" int FUN_141c8e0c0(const char* path, RefObject*& out, const QueryContext& args);
extern "C" void FUN_1400fdaf0(void* self, NiAVObject* object);

class TES
{
public:
    void SetupTemporaryParticleCache();
};

// src: PC_PDB_2019 0x1400fd980
void TES::SetupTemporaryParticleCache()
{
    typedef struct { unsigned int v; } Saved;

    if (DAT_1458d09e4)
        return;

    Saved saved;
    saved.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5c;

    unsigned int flags = DAT_1458d0a20;
    DAT_1458d09e4 = 1;

    RefObject* found = 0;

    if (!(flags & 1))
    {
        flags |= 1;
        DAT_1458d0a20 = flags;
        DAT_1458d09e8 = DAT_143727b00;
        DAT_1458d09f0 = DAT_143727b18;
        DAT_1458d09f8 = DAT_14372b550;
        DAT_1458d0a00 = DAT_143727b48;
        DAT_1458d0a08 = DAT_143727b90;
        DAT_1458d0a10 = DAT_143727b60;
        DAT_1458d0a18 = DAT_143727ae8;
    }

    QueryContext context;
    context.spparticle.ptr = 0;

    void** entries = &DAT_1458d09e8;
    for (long long i = 7; i != 0; --i)
    {
        context.spparticle.ptr = 0;
        context.flags = (context.flags & 0xed) | 0x2d;
        if (FUN_141c8e0c0((const char*)*entries, found, context) == BSRESOURCE_ERROR_OK)
            FUN_1400fdaf0(this, (NiAVObject*)found);
        ++entries;
    }

    RefObject* particle = found;
    if (particle)
    {
        long r = _InterlockedDecrement(&particle->refCount);
        if (!r)
        {
            void** vt = (void**)particle->vtable;
            ((void (__fastcall*)(RefObject*))vt[1])(particle);
        }
    }

    DAT_146a8c9c0 = saved.v;
}
}   // namespace f4m_1400fd980

// @f4 0x1400fdcc0
namespace f4m_1400fdcc0 {
int FUN_1400fdcc0(int64_t self, int64_t key, int64_t* outSlot)
{
    int64_t* cursor;
    int64_t step;
    int64_t* elemPtr;
    int index;
    int result;

    cursor = (int64_t*)*outSlot;
    if (cursor != (int64_t*)0) {
        *outSlot = 0;
        ((NiRefObject*)cursor)->DecRefCount();
    }
    result = 0;
    cursor = *(int64_t**)(self + 0x118);
    while (cursor != (int64_t*)0) {
        if (*cursor == key) {
            result = 1;
            index = 0;
            cursor = (int64_t*)cursor[1];
            if (cursor != (int64_t*)0) {
                step = 0;
                elemPtr = cursor;
                do {
                    if ((*elemPtr != 0) && (*(int64_t*)(*elemPtr + 0x28) == 0)) {
                        elemPtr = (int64_t*)*outSlot;
                        cursor = (int64_t*)cursor[index];
                        if (elemPtr != cursor) {
                            if (cursor != (int64_t*)0) {
                                ((NiRefObject*)cursor)->IncRefCount();
                            }
                            *outSlot = (int64_t)cursor;
                            if (elemPtr != (int64_t*)0) {
                                ((NiRefObject*)elemPtr)->DecRefCount();
                            }
                        }
                        result = 2;
                        break;
                    }
                    step = step + 1;
                    index = index + 1;
                    elemPtr = elemPtr + 1;
                } while (step < 3);
            }
            break;
        }
        cursor = (int64_t*)cursor[2];
    }
    return result;
}
}   // namespace f4m_1400fdcc0

// @f4 0x1400fdd90
namespace f4m_1400fdd90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400fdd90
{
    explicit ScopedMemoryContext_1400fdd90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400fdd90() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

struct Node_1400fdd90
{
    char pad00[0x10];
    Node_1400fdd90* next;       // 0x10
};

struct Owner_1400fdd90
{
    char pad00[0x118];
    Node_1400fdd90* head;       // 0x118
};

void FUN_140106830(Node_1400fdd90* node) throw();

void FUN_1400fdd90(Owner_1400fdd90* self)
{
    ScopedMemoryContext_1400fdd90 scope(0x5c);
    Node_1400fdd90* node = self->head;
    while (node)
    {
        Node_1400fdd90* next = node->next;
        FUN_140106830(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
        node = next;
    }
    self->head = 0;
}
}   // namespace f4m_1400fdd90

// @f4 0x1400fde60
namespace f4m_1400fde60 {
struct Obj {
    char m_pad[0xca];
    unsigned char m_value;
};

void FUN_1400fde60(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1400fde60

// @f4 0x1400fde70
namespace f4m_1400fde70 {
struct Object {
    void* FUN_1400fde70();
    uint8_t pad0[0x128];
    void* ptr;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, size_t, int, bool) throw();
void* FUN_14074d9b0(void*) throw();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = val;
    }
    ~ScopedTracker() {
        DAT_146a8c9c0 = old;
    }
};

void* Object::FUN_1400fde70()
{
    if (!ptr)
    {
        ScopedTracker tracker(0x49);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* p = FUN_141b0efd0(DAT_1438cc980, 0x108, 0, false);
        if (p)
        {
            p = FUN_14074d9b0(p);
        }
        ptr = p;
    }
    return ptr;
}
}   // namespace f4m_1400fde70
