// src/f4staging/f4blk_140e80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140e8c030
namespace f4m_140e8c030 {
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b111f0(uint64_t);

void FUN_140e8c030(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0xed0;
    uint32_t loopValue2 = 0x9d;
    for (;;) {
        loopValue1 = (loopValue1 - 0x18);
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value361 == static_cast<uint64_t>(0))) {
            FUN_141b111f0(loopValue1);
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x10) = 0;
        }
        FUN_141b10fc0(loopValue1 + 0x10);
        FUN_141b11250(loopValue1);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
}
}   // namespace f4m_140e8c030

// @f4 0x140e8c090
namespace f4m_140e8c090 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +8 and +0x10; FUN_140e8c090 releases them last to first.
struct PointersAt08_140e8c090
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void FUN_140e8c090();
};

void PointersAt08_140e8c090::FUN_140e8c090()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140e8c090

// @f4 0x140e8c0e0
namespace f4m_140e8c0e0 {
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

    void FUN_140e8c0e0();
};

void FUN_141b96670(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_140e8c0e0()
{
    array.Destroy();
    FUN_141b96670(this);
}
}   // namespace f4m_140e8c0e0

// @f4 0x140e8c170
namespace f4m_140e8c170 {
extern "C" {
    void FUN_141b114b0(void* param);
    void FUN_141b10fc0(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void FUN_140e8c170(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        FUN_141b114b0(sub_obj);
        sub_obj->field_18 = 0;
    }

    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_140e8c170

// @f4 0x140e8c1e0
namespace f4m_140e8c1e0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140e8c1e0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140e8c1e0 {
    RefCounted140e8c1e0* object;

    SmartPointer140e8c1e0* FUN_140e8c1e0(const SmartPointer140e8c1e0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140e8c1e0* SmartPointer140e8c1e0::FUN_140e8c1e0(const SmartPointer140e8c1e0& other)
{
    RefCounted140e8c1e0* newObject = other.object;
    RefCounted140e8c1e0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140e8c1e0

// @f4 0x140e8c220
namespace f4m_140e8c220 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140e8c220(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140e8c220(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140e8c220

// @f4 0x140e8c260
namespace f4m_140e8c260 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140e8c260 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140e8c260 {
    RefCounted140e8c260* object;

    SmartPointer140e8c260* FUN_140e8c260(const SmartPointer140e8c260& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140e8c260* SmartPointer140e8c260::FUN_140e8c260(const SmartPointer140e8c260& other)
{
    RefCounted140e8c260* newObject = other.object;
    RefCounted140e8c260* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140e8c260

// @f4 0x140e8c2a0
namespace f4m_140e8c2a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e8c2a0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e8c2a0

// @f4 0x140e8c2e0
namespace f4m_140e8c2e0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e8c2e0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e8c2e0

// @f4 0x140e8c320
namespace f4m_140e8c320 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140e8c320(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140e8c320

// @f4 0x140e8c360
namespace f4m_140e8c360 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e8c360(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e8c360

// @f4 0x140e8c3a0
namespace f4m_140e8c3a0 {
void FUN_140fbfde0(void* apThis);

void* FUN_140e8c3a0(void* apThis)
{
	FUN_140fbfde0(apThis);
	return apThis;
}
}   // namespace f4m_140e8c3a0

// @f4 0x140e8c610
namespace f4m_140e8c610 {
// BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::operator*
// src: PC_PDB_2019 0x140e8c610
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

extern char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)DAT_1438cc980;
}

enum IO_TASK_PRIORITY {};
class QueuedFile;

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles
{
public:
    TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent) throw();
    virtual ~TESModelAndAnimationHandles();
    char pad08[0x28];
    volatile long iRefCount; // +0x30
    char pad34[0xac];
};
}

template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                _InterlockedIncrement(&apPtr->iRefCount);
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T& operator*() const { return *pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

template <class T> class BSAutoQueuedResourceCollection
{
public:
    virtual ~BSAutoQueuedResourceCollection();
    T& operator*();
    BSTSmartPointer<T> spResource;  // +0x08
    QueuedFile* pParent;            // +0x10
    IO_TASK_PRIORITY ePriority;     // +0x18
};

template <> AnimationSystemUtils::TESModelAndAnimationHandles& BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::operator*()
{
    if (!spResource)
    {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(AnimationSystemUtils::TESModelAndAnimationHandles), 0, false);
        spResource = new (pMemory) AnimationSystemUtils::TESModelAndAnimationHandles(ePriority, pParent);
    }
    return *spResource;
}
}   // namespace f4m_140e8c610

// @f4 0x140e8c810
namespace f4m_140e8c810 {
struct Result_140e8c810
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void* Get();    // 0x20
};

struct Obj_140e8c810
{
    char pad[0x115];
    uint8_t slot;           // 0x115
};

struct Table_140e8c810
{
    char pad[0x120];
    void* entries[1];       // 0x120
};

bool FUN_14055d030(Obj_140e8c810* obj);
void* FUN_141b41fe0(Obj_140e8c810* obj);
Result_140e8c810* FUN_141c93980(void* ctx, Obj_140e8c810* obj, bool a, bool b);

struct Owner_140e8c810
{
    Table_140e8c810* table;     // 0x00
    void* ctx;                  // 0x08

    bool FUN_140e8c810(Obj_140e8c810* obj);
};

bool Owner_140e8c810::FUN_140e8c810(Obj_140e8c810* obj)
{
    void* value;
    Result_140e8c810* r;
    if (FUN_14055d030(obj) && FUN_141b41fe0(obj) && (r = FUN_141c93980(ctx, obj, true, true)) != 0)
        value = r->Get();
    else
        value = 0;
    table->entries[obj->slot] = value;
    return true;
}
}   // namespace f4m_140e8c810

// @f4 0x140e8c900
namespace f4m_140e8c900 {
extern "C" void FUN_140af0a00(void* self, uint32_t unused, void* r8, void* r9);
extern "C" void* DAT_145a66b78;
extern "C" void* DAT_145a66b84;

extern "C" int32_t FUN_140e8c900(void** self, void** other)
{
    if (*other == *self) {
        FUN_140af0a00(other, 0, &DAT_145a66b78, &DAT_145a66b84);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140e8c900

// @f4 0x140e8c940
namespace f4m_140e8c940 {
extern void FUN_1416afe80(void* member);
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag);
extern void FUN_141b0f2e0(void* pool, void* block, int flags);

struct OwnedMember140e8 {
    void* vtable;
    char member[8];
};

// src: reasoned name (scalar deleting destructor: destroys the member at +8, then frees to the heap pool)
OwnedMember140e8* FUN_140e8c940(OwnedMember140e8* obj, unsigned int flags)
{
    FUN_1416afe80(obj->member);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
    }
    return obj;
}
}   // namespace f4m_140e8c940

// @f4 0x140e8c9a0
namespace f4m_140e8c9a0 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_140e8c9a0 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct Object_140e8c9a0 {
    ItemArray_140e8c9a0 arrays[158];
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* manager, int* state);

void* FUN_140e8c9a0(Object_140e8c9a0* object, uint32_t flags)
{
    ItemArray_140e8c9a0* array = object->arrays + 158;
    for (int i = 157; i >= 0; --i) {
        (--array)->Destroy();
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140e8c9a0

// @f4 0x140e8ca50
namespace f4m_140e8ca50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408422e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e8ca50(void* apArg1, int apArg2)
{
    FUN_1408422e0(apArg1, apArg2);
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
}   // namespace f4m_140e8ca50

// @f4 0x140e8cab0
namespace f4m_140e8cab0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e8cab0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140e8cab0

// @f4 0x140e8cb40
namespace f4m_140e8cb40 {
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
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);
void* FUN_141b96670(Object*);

Object* FUN_140e8cb40(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        FUN_141b111f0(&apArg1->m18, apArg2);
        apArg1->m28 = 0;
    }
    FUN_141b10fc0(&apArg1->m28);
    FUN_141b11250(&apArg1->m18);
    FUN_141b96670(apArg1);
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
}   // namespace f4m_140e8cb40

// @f4 0x140e8cbd0
namespace f4m_140e8cbd0 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140e8cbd0 {
public:
    void* vtbl;         // +0x00

    Cls140e8cbd0* FUN_140e8cbd0(int flags);
};

Cls140e8cbd0* Cls140e8cbd0::FUN_140e8cbd0(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e8cbd0

// @f4 0x140e8cc30
namespace f4m_140e8cc30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class EquippedWeaponData;

void FUN_140e6ec90(EquippedWeaponData* object);  // EquippedWeaponData's destructor

// src: RTTI (slot 0 of EquippedWeaponData's vtable, .?AVEquippedWeaponData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EquippedWeaponData* object, unsigned int flags)
{
    FUN_140e6ec90(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e8cc30

// @f4 0x140e8cc90
namespace f4m_140e8cc90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e8cc90(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m30) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace f4m_140e8cc90

// @f4 0x140e8cd00
namespace f4m_140e8cd00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140e8cd00(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140e8cd00

// @f4 0x140e8cd80
namespace f4m_140e8cd80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140e8cd80(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140e8cd80

// @f4 0x140e8cde0
namespace f4m_140e8cde0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140e8cde0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140e8cde0

// @f4 0x140e8ce40
namespace f4m_140e8ce40 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int FUN_140e8ce40(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = 0;
	v1->u0 = apArg1->u0;
	v1->u8 = apArg1->u8;
	}
	}
	return r0;
}
}   // namespace f4m_140e8ce40

// @f4 0x140e8ceb0
namespace f4m_140e8ceb0 {
class Actor
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    unsigned char m_pad_0000[0x28];         // +0x00
    long m_refCount;                        // +0x28
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;                           // +0x00
};

class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x140e8ceb0
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pNew = &((T*)data)[index];
        if (pNew)
        {
            pNew->m_pObject = aValue.m_pObject;
            auto pObject = aValue.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            pNew->m_pObject = pObject;
        }
    }
    return index;
}

template class BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>;
}   // namespace f4m_140e8ceb0

// @f4 0x140e8cf20
namespace f4m_140e8cf20 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140e8e6e0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140e8cf20(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140e8e6e0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140e8cf20

// @f4 0x140e8cf50
namespace f4m_140e8cf50 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140e8e800(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140e8cf50(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140e8e800(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140e8cf50

// @f4 0x140e8cf80
namespace f4m_140e8cf80 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140e8cf80(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140e8cf80

// @f4 0x140e8cfc0
namespace f4m_140e8cfc0 {
struct BSClothExtraData;  // BSClothExtraData

// BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>
struct BSClothExtraDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSClothExtraDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSClothExtraData*));
}
}   // namespace f4m_140e8cfc0
