// src/f4staging/f4blk_1416a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1416a4190
namespace f4m_1416a4190 {
// src: PC_PDB_2019 0x1416a4190

class hknpMaterialLibrary : public hkReferencedObject {};
class hknpMotionPropertiesLibrary : public hkReferencedObject {};
class hknpBodyQualityLibrary : public hkReferencedObject {};
class hknpBroadPhaseConfig : public hkReferencedObject {};
class hknpCollisionFilter : public hkReferencedObject {};
class hknpShapeTagCodec : public hkReferencedObject {};

class hknpWorldCinfo {
public:
  void operator=(const hknpWorldCinfo& other);

  char pad00[0x38];
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;                  // 0x38
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;  // 0x40
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;                // 0x48
  char pad50[0xa0 - 0x50];
  hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;                // 0xA0
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;                  // 0xA8
  hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;                      // 0xB0
  char padb8[0x100 - 0xb8];
};

void hknpWorldCinfo::operator=(const hknpWorldCinfo& other) {
  m_materialLibrary = other.m_materialLibrary;
  m_motionPropertiesLibrary = other.m_motionPropertiesLibrary;
  m_qualityLibrary = other.m_qualityLibrary;
  m_broadPhaseConfig = other.m_broadPhaseConfig;
  m_collisionFilter = other.m_collisionFilter;
  m_shapeTagCodec = other.m_shapeTagCodec;
  hkString::memCpy16(this, &other, sizeof(hknpWorldCinfo) >> 4);
}
}   // namespace f4m_1416a4190

// @f4 0x1416a44e0
namespace f4m_1416a44e0 {
struct hknpWorldCinfo {
    __m128 kPad00[8];
    __m128 kBroadPhaseMin;
    __m128 kBroadPhaseMax;

    void setBroadPhaseSize(float afSide);
};

// src: PC_PDB_2019 0x1416a44e0
void hknpWorldCinfo::setBroadPhaseSize(float afSide)
{
    float fHalf = afSide * 0.5f;
    float fNegHalf = -fHalf;
    kBroadPhaseMin = _mm_setr_ps(fNegHalf, fNegHalf, fNegHalf, 0.0f);
    kBroadPhaseMax = _mm_setr_ps(fHalf, fHalf, fHalf, 0.0f);
}
}   // namespace f4m_1416a44e0

// @f4 0x1416a4540
namespace f4m_1416a4540 {
struct QualitySettings_1416a4540
{
    uint8_t unk00[0xc4];
    float unkC4;    
    float unkC8;    
    int32_t unkCC;  
};

void FUN_1416a4540(QualitySettings_1416a4540* settings, int level)
{
    switch (level - 1)
    {
    case 0:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 2;
        return;
    case 1:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 2;
        return;
    case 2:
        settings->unkCC = 2;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    case 3:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 4;
        return;
    case 4:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 4;
        return;
    case 5:
        settings->unkCC = 4;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    case 6:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 8;
        return;
    case 7:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 8;
        return;
    case 8:
        settings->unkCC = 8;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    }
}
}   // namespace f4m_1416a4540

// @f4 0x1416a4680
namespace f4m_1416a4680 {
void* FUN_1416a4680(void* value)
{
    return value;
}
}   // namespace f4m_1416a4680

// @f4 0x1416a4690
namespace f4m_1416a4690 {
void* FUN_1416a4690(void* value)
{
    return value;
}
}   // namespace f4m_1416a4690

// @f4 0x1416a46a0
namespace f4m_1416a46a0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1416a46a0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1416a46a0

// @f4 0x1416a46b0
namespace f4m_1416a46b0 {
void* FUN_1416a46b0(void* value)
{
    return value;
}
}   // namespace f4m_1416a46b0

// @f4 0x1416a46c0
namespace f4m_1416a46c0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1416a46c0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1416a46c0

// @f4 0x1416a46d0
namespace f4m_1416a46d0 {
void* FUN_1416a46d0(void* value)
{
    return value;
}
}   // namespace f4m_1416a46d0

// @f4 0x1416a46e0
namespace f4m_1416a46e0 {
void* FUN_1416a46e0(void* value)
{
    return value;
}
}   // namespace f4m_1416a46e0

// @f4 0x1416a46f0
namespace f4m_1416a46f0 {
void* FUN_1416a46f0(void* value)
{
    return value;
}
}   // namespace f4m_1416a46f0

// @f4 0x1416a4700
namespace f4m_1416a4700 {
class hkClass;

class hkReferencedObject1416a4700 {
public:
    virtual ~hkReferencedObject1416a4700();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416a4700 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416a4700 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416a4700(hkReferencedObject1416a4700*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416a4700* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416a4700

// @f4 0x1416a4760
namespace f4m_1416a4760 {
class hkClass;

class hkReferencedObject1416a4760 {
public:
    virtual ~hkReferencedObject1416a4760();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416a4760 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416a4760 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416a4760(hkReferencedObject1416a4760*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416a4760* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416a4760

// @f4 0x1416a47e0
namespace f4m_1416a47e0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1416a47e0(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416a47e0

// @f4 0x1416a4870
namespace f4m_1416a4870 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_1416a4870 {
    RefCountedObject* object;
};

void FUN_1416a4870(RefPtr_1416a4870* self, RefPtr_1416a4870* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_1416a4870

// @f4 0x1416a4910
namespace f4m_1416a4910 {
// Assigns a_object to this counted pointer: adds a reference to the new object and drops one from the old object
// (the count is the low 16 bits of the dword at +0x08, changed atomically; only objects whose upper half is set are
// counted), destroying the old one through virtual 0x18 when its count reaches zero.

class CountedObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Destroy();  // 18

	union
	{
		long countAndFlags;  // 08
		struct
		{
			uint16_t count;  // 08
			uint16_t flags;  // 0A
		};
	};
};

struct CountedPointer
{
	void FUN_1416a4910(CountedObject* a_object);

	CountedObject* ptr;  // 00
};

void CountedPointer::FUN_1416a4910(CountedObject* a_object)
{
	if (a_object && a_object->flags) {
		long expected;
		long desired;
		do {
			expected = a_object->countAndFlags;
			desired = (((expected + 1) ^ expected) & 0xFFFF) ^ expected;
		} while (_InterlockedCompareExchange(&a_object->countAndFlags, desired, expected) != expected);
	}
	CountedObject* old = ptr;
	if (old && old->flags) {
		long expected;
		long desired;
		do {
			expected = old->countAndFlags;
			desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
		} while (_InterlockedCompareExchange(&old->countAndFlags, desired, expected) != expected);
		if ((desired & 0xFFFF) == 0)
			old->Destroy();
	}
	ptr = a_object;
}
}   // namespace f4m_1416a4910

// @f4 0x1416a49a0
namespace f4m_1416a49a0 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void FUN_1416a49a0(const PackedRefPointer& other);
};

// Copies the other pointer, taking a reference on the new object before dropping the old one.
void PackedRefPointer::FUN_1416a49a0(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace f4m_1416a49a0

// @f4 0x1416a4a40
namespace f4m_1416a4a40 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1416a4a40(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416a4a40

// @f4 0x1416a4ad0
namespace f4m_1416a4ad0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1416a4ad0(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416a4ad0

// @f4 0x1416a4b90
namespace f4m_1416a4b90 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And18And28And38And48And58And68And78(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 56) = 0;
    *reinterpret_cast<uint32_t*>(fields + 72) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 104) = 0;
    *reinterpret_cast<uint32_t*>(fields + 120) = 0;
    return fields;
}
}   // namespace f4m_1416a4b90

// @f4 0x1416a4bc0
namespace f4m_1416a4bc0 {
struct Elem_1416a4bc0 { char pad[0x88]; };
void FUN_1416a4b90(Elem_1416a4bc0* self) throw();
void* FUN_1416550c0(void* dst, int value, uint32_t size) throw();

struct Block_1416a4bc0
{
    Elem_1416a4bc0 elems[10];
    uint64_t slots[19];
    uint64_t last;
    uint32_t count;
    char buf[0x20];
};

Block_1416a4bc0* FUN_1416a4bc0(Block_1416a4bc0* self)
{
    Elem_1416a4bc0* e = self->elems;
    for (int i = 9; i >= 0; --i)
        FUN_1416a4b90(e++);
    self->last = 0;
    self->slots[0] = 0;
    self->slots[1] = 0;
    self->slots[2] = 0;
    self->slots[3] = 0;
    self->slots[4] = 0;
    self->slots[5] = 0;
    self->slots[6] = 0;
    self->slots[7] = 0;
    self->slots[8] = 0;
    self->slots[9] = 0;
    self->slots[10] = 0;
    self->slots[11] = 0;
    self->slots[12] = 0;
    self->slots[13] = 0;
    self->slots[14] = 0;
    self->slots[15] = 0;
    self->slots[16] = 0;
    self->slots[17] = 0;
    self->slots[18] = 0;
    self->count = 0;
    FUN_1416550c0(self->buf, 0, 0x20);
    return self;
}
}   // namespace f4m_1416a4bc0

// @f4 0x1416a4cc0
namespace f4m_1416a4cc0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x5e8.  src: reasoned
struct HavokReferenceOwner_1416a4cc0 {
    void ClearReference();

    uint8_t unk000[0x5e8];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner_1416a4cc0::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace f4m_1416a4cc0

// @f4 0x1416a4df0
namespace f4m_1416a4df0 {
class hknpModifier
{
public:
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() const;
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        hknpCollisionFlags m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    void removeModifier(hknpModifier* modifier);

private:
    ModifierEntries m_modifiersPerFunction[10];
};

// src: PC_PDB_2019 0x1416a4df0
void hknpModifierManager::removeModifier(hknpModifier* modifier)
{
    int enabledFunctions = modifier->getEnabledFunctions();
    for (int f = 0; enabledFunctions; f++, enabledFunctions >>= 1)
    {
        if (0 != (enabledFunctions & 1))
        {
            ModifierEntries& entries = m_modifiersPerFunction[f];
            hknpCollisionFlags allFlags;
            allFlags.clear();
            int d = 0;
            for (int i = 0; i < entries.m_numModifiers; i++)
            {
                if (entries.m_entries[i].m_modifier != modifier)
                {
                    allFlags.orWith(entries.m_entries[i].m_enablingFlags.get());
                    entries.m_entries[d++] = entries.m_entries[i];
                }
            }
            entries.m_numModifiers = d;
            entries.m_allEnablingFlags = allFlags;
        }
    }
}
}   // namespace f4m_1416a4df0

// @f4 0x1416a4ea0
namespace f4m_1416a4ea0 {
// src: reasoned layout: eight pointer slots at +0x568
struct Owner_1416a4ea0 {
    char unk000[0x568];
    void* slots[8];  // 568
};

// src: reasoned; stores slot i, breaking into the debugger when i is out of range. Name unknown.
void FUN_1416a4ea0(Owner_1416a4ea0* owner, int i, void* value)
{
    if (i >= 8) {
        __debugbreak();
    }
    owner->slots[i] = value;
}
}   // namespace f4m_1416a4ea0

// @f4 0x1416a4ec0
namespace f4m_1416a4ec0 {
// src: reasoned layout: eight pointer slots at +0x5a8
struct Owner_1416a4ec0 {
    char unk000[0x5a8];
    void* slots[8];  // 5a8
};

// src: reasoned; stores slot i, breaking into the debugger when i is out of range. Name unknown.
void FUN_1416a4ec0(Owner_1416a4ec0* owner, int i, void* value)
{
    if (i >= 8) {
        __debugbreak();
    }
    owner->slots[i] = value;
}
}   // namespace f4m_1416a4ec0

// @f4 0x1416a4ee0
namespace f4m_1416a4ee0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416a4ee0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1416a4ee0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x5e8.  src: reasoned
struct HavokReferenceOwner_1416a4ee0 {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x5e8];
    hkRefPtr_1416a4ee0 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner_1416a4ee0::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace f4m_1416a4ee0
