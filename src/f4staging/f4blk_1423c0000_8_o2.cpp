// src/f4staging/f4blk_1423c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1423c8080
namespace f4m_1423c8080 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423c8080(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423c8080

// @f4 0x1423c80f0
namespace f4m_1423c80f0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423c80f0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423c80f0

// @f4 0x1423c8160
namespace f4m_1423c8160 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423c8160(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423c8160

// @f4 0x1423c81d0
namespace f4m_1423c81d0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423c81d0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423c81d0

// @f4 0x1423c8240
namespace f4m_1423c8240 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423c8240(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423c8240

// @f4 0x1423c82b0
namespace f4m_1423c82b0 {
namespace Scaleform
{
	typedef uintptr_t UPInt;

	template <class T>
	class Pickable
	{
	public:
		T* GetPtr() const { return pV; }

		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// Garbage-collected object; the low 22 bits of RefCount count references.
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void Release()
				{
					if ((RefCount & 0x3FFFFF) == 0)
						return;
					--RefCount;
					ReleaseInternal();
				}

			private:
				void ReleaseInternal() const;

			public:
				void* unk00;
				void* unk08;
				void* unk10;
				void* unk18;
				uint32_t RefCount;  // 20
			};

			namespace Instances
			{
				namespace fl_geom
				{
					class Vector3D : public RefCountBaseGC<328>
					{
					};
				}
			}

			// Strong pointer; an odd value is a tagged pointer that holds no reference.
			template <class T>
			class SPtr
			{
			public:
				SPtr& operator=(Pickable<T> v);

				SPtr& Pick(Pickable<T> v)
				{
					if (v.GetPtr() != pObject)
					{
						Release();
						pObject = v.GetPtr();
					}
					return *this;
				}

				void Release()
				{
					if (pObject)
					{
						if (reinterpret_cast<UPInt>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
						else
							pObject->Release();
					}
				}

				T* pObject;
			};

			// src: PC_PDB_2019 0x1423c82b0
			template <>
			SPtr<Instances::fl_geom::Vector3D>& SPtr<Instances::fl_geom::Vector3D>::operator=(Pickable<Instances::fl_geom::Vector3D> v)
			{
				return Pick(v);
			}
		}
	}
}
}   // namespace f4m_1423c82b0

// @f4 0x1423c8430
namespace f4m_1423c8430 {
void FUN_1422d09a0(void* apThis);

void* FUN_1423c8430(void* apThis)
{
	FUN_1422d09a0(apThis);
	return apThis;
}
}   // namespace f4m_1423c8430

// @f4 0x1423c8490
namespace f4m_1423c8490 {
uint64_t FUN_142122d60(uint64_t, uint64_t, uint32_t);
uint64_t FUN_142123c50(uint64_t, uint64_t, uint64_t);
class DispatchInterface1423c8490_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_1423c8490(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(value101 + 0x20);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult311 = FUN_142122d60(reinterpret_cast<uintptr_t>(&outputValue1), value231, value191);
    FUN_142123c50(arg2, arg1, callResult311);
    const uint64_t value501 = outputValue1;
    const uint32_t atomicValue591 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value501 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue591 != 0)) {
        const uint64_t value651 = DAT_146577eb0;
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value651);
        reinterpret_cast<DispatchInterface1423c8490_4b*>(value651)->Invoke((value501 & 0xfffffffffffffffcULL));
    }
    return arg1;
}
}   // namespace f4m_1423c8490

// @f4 0x1423c84f0
namespace f4m_1423c84f0 {
// FUN_1423c84f0: deleting destructor: drops the tagged value reference (a tagged pointer just
// loses its tag bit's extra count; an object loses one reference and is checked for release),
// runs the base teardown and frees the object through the global heap when asked.

struct TaggedTarget
{
    void FUN_1420c6790();

    unsigned char pad00[0x20];
    unsigned int refBits;
};

struct GlobalHeap
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Free(void* a_block);
};

extern GlobalHeap* DAT_146577eb0;

struct TaggedHolder
{
    TaggedHolder* FUN_1423c84f0(unsigned int a_flags);
    void FUN_14206e3c0();

    unsigned char pad00[0xc8];
    unsigned long long tagged;
};

TaggedHolder* TaggedHolder::FUN_1423c84f0(unsigned int a_flags)
{
    unsigned long long value = tagged;
    if (value) {
        if (value & 1) {
            tagged = value - 1;
        } else {
            TaggedTarget* target = reinterpret_cast<TaggedTarget*>(value);
            unsigned int bits = target->refBits;
            if (bits & 0x3fffff) {
                target->refBits = bits - 1;
                target->FUN_1420c6790();
            }
        }
    }
    FUN_14206e3c0();
    if (a_flags & 1) {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_1423c84f0

// @f4 0x1423c8560
namespace f4m_1423c8560 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8560(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8560

// @f4 0x1423c85a0
namespace f4m_1423c85a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c85a0(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c85a0

// @f4 0x1423c85e0
namespace f4m_1423c85e0 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void FUN_1420c6790(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    FUN_1420c6790(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* DAT_146577eb0;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* FUN_1423c85e0(unsigned deleteFlags);
};

void FUN_14206e3c0(ScriptObject* object);

ScriptObject* ScriptObject::FUN_1423c85e0(unsigned deleteFlags)
{
    retainedObject.Release();
    FUN_14206e3c0(this);
    if (deleteFlags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_1423c85e0

// @f4 0x1423c8650
namespace f4m_1423c8650 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8650(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8650

// @f4 0x1423c8690
namespace f4m_1423c8690 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c8690(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8690

// @f4 0x1423c86d0
namespace f4m_1423c86d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423c86d0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c86d0

// @f4 0x1423c8740
namespace f4m_1423c8740 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8740(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8740

// @f4 0x1423c8780
namespace f4m_1423c8780 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c8780(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8780

// @f4 0x1423c87c0
namespace f4m_1423c87c0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423c87c0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c87c0

// @f4 0x1423c8830
namespace f4m_1423c8830 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8830(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8830

// @f4 0x1423c8870
namespace f4m_1423c8870 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c8870(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8870

// @f4 0x1423c88b0
namespace f4m_1423c88b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423c88b0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c88b0

// @f4 0x1423c8920
namespace f4m_1423c8920 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423c8920(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8920

// @f4 0x1423c8960
namespace f4m_1423c8960 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8960(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8960

// @f4 0x1423c89a0
namespace f4m_1423c89a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c89a0(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c89a0

// @f4 0x1423c89e0
namespace f4m_1423c89e0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423c89e0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c89e0

// @f4 0x1423c8a50
namespace f4m_1423c8a50 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8a50(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8a50

// @f4 0x1423c8a90
namespace f4m_1423c8a90 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c8a90(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8a90

// @f4 0x1423c8ad0
namespace f4m_1423c8ad0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423c8ad0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8ad0

// @f4 0x1423c8b40
namespace f4m_1423c8b40 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8b40(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8b40

// @f4 0x1423c8b80
namespace f4m_1423c8b80 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c8b80(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8b80

// @f4 0x1423c8bc0
namespace f4m_1423c8bc0 {
// Reference-counted pool entry: the low 22 bits of refCount hold the count.
struct PoolEntry {
    void* vtable;
    PoolEntry* next;
    void* data;
    uint64_t hash;
    uint32_t refCount;
};

// Heap interface reached through the global memory manager.
struct ScrapHeap {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Deallocate(void* block);
};

struct FUN_1423c8bc0_Owner {
    uint8_t base[0xc8];
    PoolEntry* entry;
};

extern ScrapHeap* DAT_146577eb0;
void FUN_1420c6790(PoolEntry* entry);
void FUN_14206e3c0(FUN_1423c8bc0_Owner* object);

// Scalar deleting destructor: drops the entry reference, runs the base destructor and frees the object on request.
FUN_1423c8bc0_Owner* FUN_1423c8bc0(FUN_1423c8bc0_Owner* object, uint32_t flags)
{
    PoolEntry* entry = object->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            object->entry = (PoolEntry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            FUN_1420c6790(entry);
        }
    }
    FUN_14206e3c0(object);
    if (flags & 1) {
        DAT_146577eb0->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_1423c8bc0

// @f4 0x1423c8c30
namespace f4m_1423c8c30 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_1423c7f00(void* apThis);

void* FUN_1423c8c30(void* apThis, unsigned int auiFlags)
{
	FUN_1423c7f00(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8c30

// @f4 0x1423c8c70
namespace f4m_1423c8c70 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8c70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423c8c70

// @f4 0x1423c8cb0
namespace f4m_1423c8cb0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423c8cb0(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8cb0

// @f4 0x1423c8cf0
namespace f4m_1423c8cf0 {
struct Slot_1423c8cf0 {
    uint8_t unk00[0x20];
};

struct Owner_1423c8cf0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
    uint64_t value60;
    uint64_t value68;
    uint64_t value70;
    uint64_t value78;
};

uint8_t* FUN_1420872e0(Slot_1423c8cf0* slot, uint32_t* scratch, uint64_t* value);

void FUN_1423c8cf0(Owner_1423c8cf0* owner, uint32_t count, Slot_1423c8cf0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*FUN_1420872e0(&slots[0], &scratch, &owner->value70) || count <= 1)
        return;
    if (!*FUN_1420872e0(&slots[1], &scratch, &owner->value60) || count <= 2)
        return;
    if (!*FUN_1420872e0(&slots[2], &scratch, &owner->value50) || count <= 3)
        return;
    if (!*FUN_1420872e0(&slots[3], &scratch, &owner->value40) || count <= 4)
        return;
    if (!*FUN_1420872e0(&slots[4], &scratch, &owner->value78) || count <= 5)
        return;
    if (!*FUN_1420872e0(&slots[5], &scratch, &owner->value68) || count <= 6)
        return;
    if (!*FUN_1420872e0(&slots[6], &scratch, &owner->value58) || count <= 7)
        return;
    FUN_1420872e0(&slots[7], &scratch, &owner->value48);
}
}   // namespace f4m_1423c8cf0
