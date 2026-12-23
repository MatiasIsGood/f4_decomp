// src/f4staging/f4blk_142860000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1428600e0
namespace f4m_1428600e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void FUN_1428600e0(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace f4m_1428600e0

// @f4 0x142860190
namespace f4m_142860190 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue_142860190
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace {
// src: PC_PDB_2019 0x142860190
void FUN_142860190(BSTAtomicValue_142860190<volatile long>& aCtrl, BSSafeSleep& aSleeper)
{
    while (aCtrl.CompareExchange(0, static_cast<long>(0x80000000)) != 0)
        aSleeper.DoSleep();
}
}
}   // namespace f4m_142860190

// @f4 0x142860210
namespace f4m_142860210 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// src: PC_PDB_2019 0x142860210
struct BSSafeSleep { unsigned int uiCounter; };
template <class T> struct BSTAtomicValue {
  volatile long value;
  bool CompareExchange(const volatile unsigned int& aExpected, const volatile unsigned int& aNew) {
    return (unsigned int)_InterlockedCompareExchange(&value, (long)aNew, (long)aExpected) == 1u;
  }
};

bool FUN_142860210(BSTAtomicValue<unsigned int volatile>& aCtrl, BSSafeSleep& aSleeper)
{
  bool ok = aCtrl.CompareExchange(1u, 0x80000000u);
  if (!ok) {
    _InterlockedDecrement(&aCtrl.value);
    if (aSleeper.uiCounter < 10000) {
      aSleeper.uiCounter++;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
  return ok;
}
}   // namespace f4m_142860210

// @f4 0x142860300
namespace f4m_142860300 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_146723a28;
extern char DAT_1430982e0[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1428dccb0(unsigned __int64, void*);
void FUN_1428dce00(unsigned __int64, unsigned __int64);

void FUN_142860300(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = FUN_1428dccb0(r1, DAT_1430982e0);
	v0 = r2;
	}
	DAT_146723a28 = v0;
	FUN_1428dce00(v0, auiArg0);
}
}   // namespace f4m_142860300

// @f4 0x142860370
namespace f4m_142860370 {
extern void* DAT_146723a28;
void FUN_1428dd060(void*);

void FUN_142860370()
{
    FUN_1428dd060(DAT_146723a28);
}
}   // namespace f4m_142860370

// @f4 0x142860390
namespace f4m_142860390 {
extern void* DAT_146723a28;
void FUN_1428dd060(void*);

void FUN_142860390()
{
    FUN_1428dd060(DAT_146723a28);
}
}   // namespace f4m_142860390

// @f4 0x1428603b0
namespace f4m_1428603b0 {
// Does nothing (an empty override or callback).
void FUN_1428603b0()
{
}
}   // namespace f4m_1428603b0

// @f4 0x1428603c0
namespace f4m_1428603c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428603c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428603c0

// @f4 0x1428603d0
namespace f4m_1428603d0 {
struct DeferredObject;
struct DeferredWorkTable;

struct WorkPool
{
    DeferredWorkTable* GetDeferredWork()
    {
        return reinterpret_cast<DeferredWorkTable*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }
};

struct WorkSubmission
{
    uint32_t key;
};

extern WorkPool* DAT_1458d0800;
void FUN_14010d0b0(DeferredWorkTable* table, DeferredObject* object, uint32_t key);

bool FUN_1428603d0(const WorkSubmission* submission, DeferredObject* const* objectReference)
{
    DeferredObject* object = *objectReference;
    if (object)
        FUN_14010d0b0(DAT_1458d0800->GetDeferredWork(), object, submission->key);

    return false;
}
}   // namespace f4m_1428603d0

// @f4 0x142860460
namespace f4m_142860460 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142860460(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142860460

// @f4 0x142860480
namespace f4m_142860480 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142860480(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142860480

// @f4 0x1428604b0
namespace f4m_1428604b0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_146723a30;
extern char DAT_1430982f0[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1428dccb0(unsigned __int64, void*);
void FUN_1428dce00(unsigned __int64, unsigned __int64);

void FUN_1428604b0(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = FUN_1428dccb0(r1, DAT_1430982f0);
	v0 = r2;
	}
	DAT_146723a30 = v0;
	FUN_1428dce00(v0, auiArg0);
}
}   // namespace f4m_1428604b0

// @f4 0x142860520
namespace f4m_142860520 {
extern void* DAT_146723a30;
void FUN_1428dd060(void*);

void FUN_142860520()
{
    FUN_1428dd060(DAT_146723a30);
}
}   // namespace f4m_142860520

// @f4 0x142860540
namespace f4m_142860540 {
extern void* DAT_146723a30;
void FUN_1428dd060(void*);

void FUN_142860540()
{
    FUN_1428dd060(DAT_146723a30);
}
}   // namespace f4m_142860540

// @f4 0x142860560
namespace f4m_142860560 {
// Does nothing (an empty override or callback).
void FUN_142860560()
{
}
}   // namespace f4m_142860560

// @f4 0x142860570
namespace f4m_142860570 {
// mov byte ptr [rip -> DAT_146723a40], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_146723a40; }

void FUN_142860570(char v)
{
    DAT_146723a40 = v;
}
}   // namespace f4m_142860570

// @f4 0x142860580
namespace f4m_142860580 {
extern uint8_t DAT_146723a40;

uint32_t FUN_142860580()
{
    return DAT_146723a40;
}
}   // namespace f4m_142860580

// @f4 0x142860590
namespace f4m_142860590 {
extern uint32_t DAT_146723a44;

bool FUN_142860590()
{
    return DAT_146723a44 == 1;
}
}   // namespace f4m_142860590

// @f4 0x1428605b0
namespace f4m_1428605b0 {
extern uint32_t DAT_146723a44;

bool FUN_1428605b0()
{
    return DAT_146723a44 == 2;
}
}   // namespace f4m_1428605b0

// @f4 0x1428605d0
namespace f4m_1428605d0 {
extern int32_t DAT_146723a44;

// True when the global at 0x146723a44 is zero.
bool FUN_1428605d0()
{
    return DAT_146723a44 == 0;
}
}   // namespace f4m_1428605d0

// @f4 0x1428605f0
namespace f4m_1428605f0 {
// src: PC_PDB_2019 0x1428605f0
// BSMTAManager::GetHasAlphaGroup (BSShader/BSMTAManager.cpp): without deferred registration a geometry group has
// alpha geometry when it holds anything; otherwise look for a queued object registration into that group.

class BSBatchRenderer
{
public:
    // src: PC_PDB_2019 (BSBatchRenderer::GeometryGroup, reduced)
    class GeometryGroup
    {
    public:
        BSBatchRenderer* pBatchRenderer;    // 00
        void* PassList[2];                  // 08
        float fDepth;                       // 18
        unsigned int uiCount;               // 1C
        unsigned char ucFlags;              // 20
        unsigned char ucGroup;              // 21
    };
};

class BSGeometry;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

namespace BSMTAManager
{
    // src: PC_PDB_2019 (BSMTAManager::RegisterObjectTask: BSTArray<...>::Add<BSGeometry*, int, GeometryGroup*, bool>)
    class RegisterObjectTask
    {
    public:
        BSGeometry* pGeometry;                              // 00
        int iGroup;                                         // 08
        BSBatchRenderer::GeometryGroup* pGeometryGroup;     // 10
        bool bAlpha;                                        // 18
        void* pResults[3];                                  // 20
    };

    bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup);
}

extern int DAT_146723a44;
extern BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator> DAT_146723a68;

bool BSMTAManager::GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup)
{
    bool bFound = false;
    if (!DAT_146723a44)
    {
        bFound = apAlphaGroup->uiCount > 0;
    }
    else
    {
        for (uint32_t i = 0; i < DAT_146723a68.GetSize() && !bFound; ++i)
            bFound = DAT_146723a68[i].pGeometryGroup == apAlphaGroup;
    }
    return bFound;
}
}   // namespace f4m_1428605f0

// @f4 0x1428608f0
namespace f4m_1428608f0 {
extern uint64_t DAT_146723a50;
extern unsigned char DAT_146723b48[];
extern __declspec(thread) uint64_t DAT_146a8d550;
extern uint32_t DAT_146723a44;

void FUN_1428608f0(uint64_t arg1)
{
    DAT_146723a50 = arg1;
    DAT_146a8d550 = reinterpret_cast<uintptr_t>(DAT_146723b48);
    DAT_146723a44 = 1;
}
}   // namespace f4m_1428608f0

// @f4 0x142860930
namespace f4m_142860930 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct HandleSlot {
    void* handle;
    uint8_t pad08[0x30];
};

struct Worker {
    uint8_t pad00[0x30];
    void* handle;
};

extern uint32_t DAT_146723a44;
extern void* DAT_146723a48;
extern void** DAT_146723a80;
extern uint32_t DAT_146723a90;
extern Worker DAT_146723aa0[3];
extern HandleSlot DAT_146723ad0[3];
extern uint8_t DAT_146723b48[];
extern uint8_t DAT_1461e0900[];

void FUN_141d23a20(void* item);
void FUN_141b503d0(void* pool, void (*job)(), Worker* worker, int flag);
void FUN_141b50500(void* pool, int a, int b);
void FUN_141b50520(void* pool);
void FUN_142860fa0();
void FUN_142860ca0(void* data);
bool FUN_141d0b400(void* data);
void FUN_141d0b410(void* data);
void FUN_142860db0();
void FUN_142860ec0();

void FUN_142860930()
{
    DAT_146723a44 = 2;
    for (uint32_t i = 0; i < DAT_146723a90; ++i)
        FUN_141d23a20(DAT_146723a80[i]);
    Worker* worker = DAT_146723aa0;
    for (size_t n = 3; n; --n) {
        FUN_141b503d0(DAT_146723a48, FUN_142860fa0, worker, 0);
        ++worker;
    }
    FUN_141b50500(DAT_146723a48, 0, 0);
    FUN_142860ca0(DAT_146723b48);
    bool locked = FUN_141d0b400(DAT_1461e0900);
    HandleSlot* slot = DAT_146723ad0;
    for (size_t n = 3; n; --n) {
        WaitForSingleObjectEx(slot->handle, 0xffffffff, 0);
        ++slot;
    }
    FUN_141b50520(DAT_146723a48);
    if (locked)
        FUN_141d0b410(DAT_1461e0900);
    DAT_146723a44 = 3;
    FUN_142860db0();
    FUN_142860ec0();
    DAT_146723a44 = 0;
}
}   // namespace f4m_142860930

// @f4 0x142860a60
namespace f4m_142860a60 {
class BSGeometry {
public:
    struct RendererData {
        unsigned char rendererState[8];
        unsigned int refCount;
    };

    unsigned char geometryState[0x140];
    RendererData* rendererData;
    unsigned char registrationState[0x11];
    bool registered;
};

class BSBatchRenderer {
public:
    class GeometryGroup;
};

namespace BSMTAManager {
class RegisterObjectTask;
void RegisterObject(BSGeometry* geometry);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }

    void Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* element = static_cast<T*>(data) + index;
            if (element)
                new (element) T(value);
        }
    }

    template <class A, class B, class C, class D>
    unsigned int Add(A first, B second, C third, D fourth);
};

extern BSTArray<BSGeometry*> DAT_146723a80;
extern BSTArray<BSMTAManager::RegisterObjectTask> DAT_146723a68;
extern __declspec(thread) bool DAT_146a8d560;
extern __declspec(thread) int DAT_146a8d564;
extern __declspec(thread) BSBatchRenderer::GeometryGroup* DAT_146a8d568;

// src: PC_PDB_2019 0x142860a60
void BSMTAManager::RegisterObject(BSGeometry* geometry) {
    if (!geometry->registered) {
        BSGeometry::RendererData* rendererData = geometry->rendererData;
        if (rendererData && rendererData->refCount > 1) {
            const unsigned int count = DAT_146723a80.GetSize();
            unsigned int index = static_cast<unsigned int>(-1);
            for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
                if (DAT_146723a80.GetData()[i]->rendererData == rendererData)
                    index = i;
            }
            if (index == static_cast<unsigned int>(-1))
                DAT_146723a80.Add(geometry);
        }
        DAT_146723a68.Add(geometry, DAT_146a8d564, DAT_146a8d568, DAT_146a8d560);
        geometry->registered = true;
    }
}
}   // namespace f4m_142860a60

// @f4 0x142860b80
namespace f4m_142860b80 {
uint64_t FUN_141b10d80(uint64_t, uint64_t, uint32_t, uint32_t);

extern __declspec(thread) uint64_t DAT_146a8d550;
extern unsigned char DAT_142c4a948[];

uint64_t FUN_142860b80(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value461 = DAT_146a8d550;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(value461 + 0x8);
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    localState1.value2 = value461;
    const uint64_t callResult861 = FUN_141b10d80(value461 + 0x10, reinterpret_cast<uintptr_t>(&localState1), value621, 16);
    if (static_cast<uint32_t>(callResult861) == 0xffffffffu) {
        return callResult861;
    } else {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(value461);
        if (!(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) == 0)) {
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021)) = arg1;
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) + 0x8) = arg2;
        }
        return ((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021);
    }
}
}   // namespace f4m_142860b80

// @f4 0x142860c10
namespace f4m_142860c10 {
// Forward declarations of game types (private types not in shared headers; Q5 flagged but accepted)
struct BSBatchRenderer;
struct BSRenderPass;
struct BSBatchRenderer_GeometryGroup;
enum BSBatchRenderer_GEOMETRY_GROUP_ENUM : unsigned int;

// TLS index for BSMTAManager thread-local block
extern unsigned DAT_1467347b4;

// Thread-local BSMTAManager data at .tls offset 0x1550
// (pointer to the BSTArray; the original adds 0x18 to get the array base)
extern __declspec(thread) void* DAT_146a8d550;

// BSTArray::Add template specialization (callee)
extern "C" void __fastcall FUN_142861160(
    void* arrThis,
    BSBatchRenderer* apBatchRenderer,
    BSRenderPass* apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup* apGeometryGroup,
    bool aAddToFront);

// FUN_142860c10: 73 bytes
// BSMTAManager::DeferRegisterGeometryGroupPass  // src: PDB 1.10.155
void __fastcall FUN_142860c10(
    BSBatchRenderer *apBatchRenderer,
    BSRenderPass *apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup *apGeometryGroup,
    bool aAddToFront)
{
    // Access TLS variable; compiler emits: load _tls_index, load gs:[0x58], index TlsSlots, load variable
    void* p = DAT_146a8d550;
    void* arr = (char*)p + 0x18;

    FUN_142861160(arr, apBatchRenderer, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
}
}   // namespace f4m_142860c10

// @f4 0x142860d70
namespace f4m_142860d70 {
extern void** DAT_146723a80;
extern uint32_t DAT_146723a90;
void FUN_141d23a20(void* entry);

// Runs FUN_141d23a20 on every entry of the array at 0x146723a80.
void FUN_142860d70()
{
    for (uint32_t i = 0; i < DAT_146723a90; ++i) {
        FUN_141d23a20(DAT_146723a80[i]);
    }
}
}   // namespace f4m_142860d70

// @f4 0x142860db0
namespace f4m_142860db0 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};


class BSRenderPass;
class BSBatchRenderer {
public:
    class GeometryGroup;
    enum GEOMETRY_GROUP_ENUM { GG_DUMMY };
    void RegisterPass(BSRenderPass* pass);
    void RegisterGeometryGroupPass(BSRenderPass* pass, GEOMETRY_GROUP_ENUM group, GeometryGroup* geom, bool flag);
    char pad[0x159];
    bool deferredFlag;
};
struct PassEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; };
struct GroupEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; BSBatchRenderer::GeometryGroup* geom; BSBatchRenderer::GEOMETRY_GROUP_ENUM group; bool flag; };
struct PassArray_x { PassEntry_x* data; };
struct GroupArray_x { char pad[0x18]; GroupEntry_x* data; };
struct Lists_x { PassEntry_x* passes; char pad[0x10]; GroupEntry_x* groups; };
struct Slot_x {
    BSBatchRenderer* batch;
    char pad[0x20 - 8];
    Lists_x* lists;
    unsigned int passStart;
    unsigned int passCount;
    unsigned int groupStart;
    unsigned int groupCount;
};

extern Slot_x* DAT_146723a68;
extern unsigned int DAT_146723a78;

void FUN_142860db0()
{
    MemoryContextScope scope(0x1e);
    for (unsigned int i = 0; i < DAT_146723a78; ++i) {
        Slot_x* s = &DAT_146723a68[i];
        for (unsigned int j = 0; j < s->passCount; ++j) {
            PassEntry_x* e = &s->lists->passes[s->passStart + j];
            e->renderer->RegisterPass(e->pass);
        }
        for (unsigned int j = 0; j < s->groupCount; ++j) {
            GroupEntry_x* e = &s->lists->groups[s->groupStart + j];
            e->renderer->RegisterGeometryGroupPass(e->pass, e->group, e->geom, e->flag);
        }
        s->batch->deferredFlag = false;
    }
    scope.Restore();
}
}   // namespace f4m_142860db0

// @f4 0x142860ec0
namespace f4m_142860ec0 {
struct ResetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear() {
        if (data) {
            size = 0;
        }
    }
};

struct PassArrays {
    ResetArray first;
    ResetArray second;
    uint64_t unk30;
};

extern ResetArray DAT_146723a50;
extern ResetArray DAT_146723a68;
extern ResetArray DAT_146723a80;
extern PassArrays DAT_146723aa0[3];
extern ResetArray DAT_146723b48;
extern ResetArray DAT_146723b60;
extern __declspec(thread) void* DAT_146a8d550;

namespace BSMTAManager {
// src: PC_PDB_2019 0x142860ec0
void Reset() {
    for (uint32_t i = 0; i < 3; ++i) {
        PassArrays& pass = DAT_146723aa0[i];
        pass.first.Clear();
        pass.second.Clear();
    }
    DAT_146723b48.Clear();
    DAT_146723b60.Clear();
    DAT_146723a50.size = 0;
    DAT_146723a50.data = 0;
    DAT_146723a68.Clear();
    DAT_146723a80.Clear();
    DAT_146a8d550 = 0;
}
}
}   // namespace f4m_142860ec0

// @f4 0x142860f80
namespace f4m_142860f80 {
struct Inner_142860f80 {
    char pad00[8];
    uint32_t count;  // 08
};
struct Object_142860f80 {
    char pad00[0x140];
    Inner_142860f80* inner;  // 140
};

// True when the inner object (+0x140) has more than one entry.
bool FUN_142860f80(Object_142860f80* object)
{
    Inner_142860f80* inner = object->inner;
    if (inner && inner->count > 1) {
        return true;
    }
    return false;
}
}   // namespace f4m_142860f80

// @f4 0x142860fa0
namespace f4m_142860fa0 {
extern __declspec(thread) void* DAT_146a8d550;
struct Object_142860fa0 {
    char pad00[0x30];
    HANDLE done;  // 30
};
void FUN_142860ca0(Object_142860fa0* object);

// Runs FUN_142860ca0 with the object published as this thread's current one, then signals its event.
void FUN_142860fa0(Object_142860fa0* object)
{
    DAT_146a8d550 = object;
    FUN_142860ca0(object);
    DAT_146a8d550 = 0;
    SetEvent(object->done);
}
}   // namespace f4m_142860fa0
