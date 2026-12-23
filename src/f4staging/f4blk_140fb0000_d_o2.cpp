// src/f4staging/f4blk_140fb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140fbd1c0
namespace f4m_140fbd1c0 {
// FUN_140fbd1c0: reports whether an array of 32-bit values contains a_item.

struct UIntArray
{
    bool FUN_140fbd1c0(const uint32_t& a_item) const;

    uint32_t* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool UIntArray::FUN_140fbd1c0(const uint32_t& a_item) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == a_item) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace f4m_140fbd1c0

// @f4 0x140fbd220
namespace f4m_140fbd220 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140fbd220(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140fbd220

// @f4 0x140fbd280
namespace f4m_140fbd280 {
// src: RTTI
class BGSHazard : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSHazard; returns whether the read worked.
bool FUN_140fbd280(Reader* reader, BGSHazard** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSHazard*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140fbd280

// @f4 0x140fbd400
namespace f4m_140fbd400 {
// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t DAT_1438cce04;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void FUN_140c5ee30(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
bool FUN_140fbd400(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = DAT_1438cce04;
        else
            FUN_140c5ee30(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == DAT_1438cce04) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace f4m_140fbd400

// @f4 0x140fbd460
namespace f4m_140fbd460 {
// src: PC_PDB_2019 0x140fbd460

class Hazard;
class HandleManager;

template <int N, int M>
class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

struct RefObj {
    void** m_vtable;             // +0x00
    volatile long m_refCount;    // +0x08
};

class Hazard {
public:
    uint8_t pad0[0x20];
    RefObj m_refObj;             // +0x20
    uint8_t pad1[0x118 - 0x30];
    int m_118;                   // +0x118
    float m_11c;                 // +0x11c
    uint8_t pad2[0x130 - 0x120];
    void* m_130;                 // +0x130
    uint8_t pad3[0x148 - 0x138];
    unsigned int m_148;          // +0x148
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseHazard(Hazard* p) throw() {
    RefObj* rc = (RefObj*)((char*)p + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        typedef void (*ReleaseFn)(RefObj*) throw();
        ((ReleaseFn)rc->m_vtable[1])(rc);
    }
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOut) throw();
};

struct HolderTarget {
    int m_0;                     // +0x00
};

struct Holder {
    void* m_0;                   // +0x00
    uint8_t pad0[0x38 - 0x08];
    HolderTarget* m_38;          // +0x38
};

class CheckHazardLimitVisitor {
public:
    Holder* m_holder;            // +0x00
    Hazard* m_bestHazard;        // +0x08
    int m_count;                 // +0x10
};

int FUN_140fbd460(CheckHazardLimitVisitor* self,
                  BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& ahHazard)
{
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(ahHazard, sphazard);

    Hazard* hazard = sphazard.m_pObject;
    if (hazard) {
        Holder* holder = self->m_holder;
        HolderTarget* target = holder->m_38;
        if (target &&
            target->m_0 == hazard->m_118 &&
            hazard->m_130 == holder->m_0) {
            bool bit = ((hazard->m_148 >> 3) & 1) != 0;
            if (!bit) {
                Hazard* best = self->m_bestHazard;
                ++self->m_count;
                if (!best || hazard->m_11c > best->m_11c)
                    self->m_bestHazard = hazard;
            }
        }
        releaseHazard(hazard);
    }
    return 1;
}
}   // namespace f4m_140fbd460

// @f4 0x140fbd760
namespace f4m_140fbd760 {
struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct BGSHazard;
struct Hazard;

struct BSPointerHandle_Hazard
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer_Hazard
{
    Hazard* m_pObject;
};

struct BSPointerHandle_Actor
{
    unsigned int iBits;
};

struct ActorCause
{
    BSPointerHandle_Actor hActor;  // +0x00
};

struct SpawnData
{
    BGSHazard* pHazard;      // +0x00
    void* pCell;             // +0x08
    NiPoint3 Location;       // +0x10
    NiPoint3 ImpactNormal;   // +0x1c
    NiPoint3 ForwardVector;  // +0x28
    char pad_34[4];          // +0x34
    ActorCause* pActorCause; // +0x38
};

struct Hazard
{
    char pad_00[0x20];                  // +0x00
    NiRefObject BSHandleRefObject;      // +0x20
    char pad_30[0xA0];                  // +0x30
    NiPoint3 data_Location;             // +0xd0
    char pad_dc[0x3C];                  // +0xdc
    BSPointerHandle_Actor hOwnerActor;  // +0x118
    char pad_11c[0xC];                  // +0x11c
    float fRadius;                      // +0x128
    char pad_12c[4];                    // +0x12c
    BGSHazard* pHazard;                 // +0x130
};

struct RadiusCheckVisitor
{
    const SpawnData* pSpawnData;  // +0x00
    bool bResult;                 // +0x08
};

extern float DAT_14372a8d8;
extern float DAT_14372e048;

// BSPointerHandleManagerInterface<Hazard,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void FUN_140c5f0e0(const BSPointerHandle_Hazard* handle, BSPointerHandleSmartPointer_Hazard* spRef);

int FUN_140fbd760(RadiusCheckVisitor* visitor, const BSPointerHandle_Hazard* ahHazard)
{
    BSPointerHandleSmartPointer_Hazard spHazard;
    int result = 1;

    spHazard.m_pObject = nullptr;
    FUN_140c5f0e0(ahHazard, &spHazard);
    Hazard* hazard = spHazard.m_pObject;
    if (hazard != nullptr)
    {
        const SpawnData* spawn = visitor->pSpawnData;
        ActorCause* cause = spawn->pActorCause;
        if (cause != nullptr
            && hazard->hOwnerActor.iBits == cause->hActor.iBits
            && hazard->pHazard == spawn->pHazard)
        {
            float dx = spawn->Location.x - hazard->data_Location.x;
            float threshold =
                (DAT_14372a8d8 * hazard->fRadius) * (DAT_14372a8d8 * hazard->fRadius) * DAT_14372e048;
            float dy = spawn->Location.y - hazard->data_Location.y;
            float dz = spawn->Location.z - hazard->data_Location.z;
            float distSquared = (dy * dy + dx * dx) + dz * dz;
            if (!(distSquared >= threshold))
            {
                visitor->bResult = true;
                result = 0;
            }
        }

        NiRefObject* refObj = &hazard->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace f4m_140fbd760

// @f4 0x140fbd8a0
namespace f4m_140fbd8a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Hazard;

void FUN_140fbb430(Hazard* object);  // Hazard's destructor

// src: RTTI (slot 0 of Hazard's vtable, .?AVHazard@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Hazard* object, unsigned int flags)
{
    FUN_140fbb430(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fbd8a0

// @f4 0x140fbd900
namespace f4m_140fbd900 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_140fbd900(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_140fbd900

// @f4 0x140fbd960
namespace f4m_140fbd960 {
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);

struct RefObj_140fbd960 {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~RefObj_140fbd960();
    virtual void Destroy();
};

struct PoolEntry_140fbd960 {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    RefObj_140fbd960* obj;
};

struct Handle_140fbd960 {
    uint32_t value;
    void Release();
};

extern "C" uint32_t DAT_1438cd020;
extern "C" volatile uint32_t DAT_1438cd024;
extern "C" uint64_t DAT_1438cd028;
extern "C" PoolEntry_140fbd960 DAT_1438cd030[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle_140fbd960::Release() {
    if (value != 0) {
        FUN_141b109b0(&DAT_1438cd028);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry_140fbd960* entry = &DAT_1438cd030[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            RefObj_140fbd960* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (DAT_1438cd024 == 0xffffffffu) {
                DAT_1438cd020 = idx;
            } else {
                DAT_1438cd030[DAT_1438cd024].next = idx;
            }
            entry->next = idx;
            DAT_1438cd024 = idx;
        }
        value = 0;
        FUN_141b10c00(&DAT_1438cd028);
    }
}
}   // namespace f4m_140fbd960

// @f4 0x140fbda60
namespace f4m_140fbda60 {
struct FUN_140fbda60_Data
{
    uint8_t  unk00[0x14];
    uint32_t flags; // 0x14
};

// Reasoned: whether any of the mask's flags are set in this object's data.
struct FUN_140fbda60_Object
{
    FUN_140fbda60_Data* FUN_1402eea60();
    bool FUN_140fbda60(uint32_t mask);
};

bool FUN_140fbda60_Object::FUN_140fbda60(uint32_t mask)
{
    return (FUN_1402eea60()->flags & mask) != 0;
}
}   // namespace f4m_140fbda60

// @f4 0x140fbda90
namespace f4m_140fbda90 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140fbda90

// @f4 0x140fbdc00
namespace f4m_140fbdc00 {
void FUN_140fbdc00(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}
}   // namespace f4m_140fbdc00

// @f4 0x140fbdd80
namespace f4m_140fbdd80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fbdd80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbdd80

// @f4 0x140fbddd0
namespace f4m_140fbddd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fbddd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbddd0

// @f4 0x140fbde20
namespace f4m_140fbde20 {
struct TimerBlock;
struct TrackedObject;

void FUN_141d95f20(TrackedObject* object);
void FUN_1402f7b50(TimerBlock* block, void* first, void* second);
void FUN_140fbdf70(TrackedObject* object);

// Reference to another object by pointer and ID.
struct ObjectRef
{
    void* object;
    uint32_t id;

    void Clear()
    {
        object = 0;
        id = 0;
    }
};

// Pair of links with a count between them.
struct LinkPair
{
    void* first;
    uint64_t count;
    void* second;

    void Clear()
    {
        first = 0;
        second = 0;
    }
};

struct TrackedObject
{
    uint8_t base[0x40];
    ObjectRef target;    // 0x40
    void* source;        // 0x50
    uint8_t timer[0x20]; // 0x58
    LinkPair links;      // 0x78
    uint8_t pad90[0x38];
    int32_t index;       // 0xc8

    TrackedObject* FUN_140fbde20();
};

// Constructs the object: base part, cleared references, the timer, no index, then the shared reset.
TrackedObject* TrackedObject::FUN_140fbde20()
{
    FUN_141d95f20(this);
    target.Clear();
    source = 0;
    FUN_1402f7b50((TimerBlock*)timer, 0, 0);
    links.Clear();
    index = -1;
    FUN_140fbdf70(this);
    return this;
}
}   // namespace f4m_140fbde20

// @f4 0x140fbde80
namespace f4m_140fbde80 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    unsigned char m58; // +0x58
    uint8_t pad59[0x1f];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
    uint8_t pad90[0x38];
    unsigned int mc8; // +0xc8
};

void FUN_1402f7b50(void*, int, int);
void FUN_140fbfde0(void*, void*);
void FUN_141d95f20(void*, void*);

void* FUN_140fbde80(Object* apArg1, void* apArg2)
{
    FUN_141d95f20(apArg1, apArg2);
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m50 = 0;
    FUN_1402f7b50(&apArg1->m58, 0, 0);
    apArg1->m78 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->mc8 = 0xffffffff;
    FUN_140fbfde0(apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_140fbde80

// @f4 0x140fbdef0
namespace f4m_140fbdef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
    uint8_t pad38[0x18];
    Object4* m50; // +0x50
    uint8_t pad58[0x8];
    Object3* m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_140155450(Object2*);
void FUN_1402bfcd0(void*);

void FUN_140fbdef0(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m88;
    if (sub->m0 != 0)
    {
        FUN_140155450(sub);
    }
    FUN_1402bfcd0(apArg1->m78);
    if (apArg1->m60 != 0)
    {
        Object3* value4 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object4* value6 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object5* value8 = apArg1->m30;
        long count2 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count2 == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace f4m_140fbdef0

// @f4 0x140fbdf70
namespace f4m_140fbdf70 {
struct RefObject_140fbdf70
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle_140fbdf70
{
    ~Handle_140fbdf70() throw()
    {
        RefObject_140fbdf70* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject_140fbdf70* object;    // 0x08
};

void FUN_1402f7b50(Handle_140fbdf70* out, void* a, void* b) throw();
void FUN_1402f7c20(void* out, const Handle_140fbdf70& handle) throw();
void FUN_1402bfcd0(void* p) throw();
void FUN_140155450(void* p) throw();

struct Thing_140fbdf70
{
    char pad00[0x58];
    char field58[0x10];
    void* p68;                      // 0x68
    void* p70;                      // 0x70
    void* p78;                      // 0x78
    void* p80;                      // 0x80
    char field88[0x8];              // 0x88
    void* p90;                      // 0x90
    void* p98;                      // 0x98
    void* pa0;                      // 0xa0
    void* pa8;                      // 0xa8
    float fb0;                      // 0xb0
    float fb4;                      // 0xb4
    uint64_t pb8;                   // 0xb8
    uint64_t pc0;                   // 0xc0
    char padc8[4];
    uint32_t pcc;                   // 0xcc
    int32_t pd0;                    // 0xd0

    void FUN_140fbdf70();
};

void Thing_140fbdf70::FUN_140fbdf70()
{
    pd0 = -1;
    p90 = 0;
    p98 = 0;
    pa0 = 0;
    pa8 = 0;
    {
        Handle_140fbdf70 h;
        FUN_1402f7b50(&h, 0, 0);
        FUN_1402f7c20(&field58, h);
    }
    void** q = &p68;
    q[0] = 0;
    q[1] = 0;
    void* p = p78;
    if (p)
    {
        p78 = 0;
        FUN_1402bfcd0(p);
    }
    p80 = 0;
    FUN_140155450(&field88);
    pb8 = 0;
    pcc = 0;
    pc0 = 0x3f800000;
    fb4 = 1.0f;
    fb0 = 1.0f;
}
}   // namespace f4m_140fbdf70
