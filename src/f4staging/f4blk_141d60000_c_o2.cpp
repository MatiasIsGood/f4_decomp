// src/f4staging/f4blk_141d60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d6c0b0
namespace f4m_141d6c0b0 {
extern "C" {
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
bool __fastcall FUN_141d6a420(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall FUN_141d6bcc0(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x2018];
    void* entries;

    // src: PC_PDB_2019 0x141d6c0b0
    bool SetAtImpl(const uint64_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint64_t* key, const void* val) {
    uint32_t hash;
    uint8_t functor;
    FUN_141b10830(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = FUN_141d6a420(this, entries, h, key, val, &functor);
    while (!ok) {
        FUN_141d6bcc0(this);
        ok = FUN_141d6a420(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace f4m_141d6c0b0

// @f4 0x141d6c1e0
namespace f4m_141d6c1e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall FUN_141b0f450(char*, uint32_t*);
void __fastcall FUN_141b0f2e0(void*, void*, bool);
void __fastcall FUN_141b41e60(void*);
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140241d40(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                FUN_141b41e60(reinterpret_cast<char*>(p) + 0x10);
                FUN_141b41e60(reinterpret_cast<char*>(p) + 0x8);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x141d6c1e0
    bool FUN_141d6c1e0(uint32_t newSize);
};

bool SmartPtrArray::FUN_141d6c1e0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(SmartPtr));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140241d40(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141d6c1e0

// @f4 0x141d6c3c0
namespace f4m_141d6c3c0 {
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
// The source of the copy: a reference-counted pointer and a 32-bit value.
struct PointerWithValueSource6c3c0
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

// A reference-counted pointer at +8 and a 32-bit value at +0x10; FUN_141d6c3c0 copies both from a source, the pointer
// as a counted assignment written out (new reference taken before the old one is dropped).
struct PointerWithValue6c3c0
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	unsigned int           m_value;   // 10

	void FUN_141d6c3c0(const PointerWithValueSource6c3c0& a_source);
};

void PointerWithValue6c3c0::FUN_141d6c3c0(const PointerWithValueSource6c3c0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
}
}   // namespace f4m_141d6c3c0

// @f4 0x141d6c420
namespace f4m_141d6c420 {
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
// The source of the copy: a reference-counted pointer and a 32-bit value.
struct PointerWithValueSource6c420
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

// A reference-counted pointer at +8 and a 32-bit value at +0x10; FUN_141d6c420 copies both from a source, the pointer
// as a counted assignment written out (new reference taken before the old one is dropped).
struct PointerWithValue6c420
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	unsigned int           m_value;   // 10

	void FUN_141d6c420(const PointerWithValueSource6c420& a_source);
};

void PointerWithValue6c420::FUN_141d6c420(const PointerWithValueSource6c420& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
}
}   // namespace f4m_141d6c420

// @f4 0x141d6c480
namespace f4m_141d6c480 {
struct NamedObject;

// Returns the name stored inside object.
inline const char* GetName(const NamedObject* object) {
    return reinterpret_cast<const char*>(object) + 0x80;
}

// True when either name is empty or both name the same thing, ignoring case.
bool FUN_141d6c480(const NamedObject* first, const NamedObject* second) {
    const char* firstName = GetName(first);
    if (*firstName) {
        const char* secondName = GetName(second);
        if (*secondName) {
            return _stricmp(firstName, secondName) == 0;
        }
    }
    return true;
}
}   // namespace f4m_141d6c480

// @f4 0x141d6c650
namespace f4m_141d6c650 {
struct PhysicsObject;

void FUN_141b109b0(BSSpinLock* lock);
void FUN_141b10c00(BSSpinLock* lock);
void FUN_141dcf340(void* registry, PhysicsObject* object);

struct ObjectList
{
    PhysicsObject** objects;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    PhysicsObject* const* Begin() const
    {
        return count == 0 ? 0 : objects;
    }

    PhysicsObject* const* End() const
    {
        return count == 0 ? 0 : objects + count;
    }
};

struct RegisteredObjects
{
    PhysicsObject** objects;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct ObjectRegistry
{
    const void* vtable;
    uint32_t referenceCount;
    uint32_t unk0C;
    RegisteredObjects registered;
    unsigned char pad20[0x80];
    BSSpinLock lock;
};

struct LockContext
{
    BSSpinLock* lock;
};

struct CursorContext
{
    PhysicsObject* const* current;
};

void FUN_141d6c650(ObjectRegistry* registry, const ObjectList& objects)
{
    LockContext lockContext;
    CursorContext cursor;

    lockContext.lock = &registry->lock;
    FUN_141b109b0(lockContext.lock);

    cursor.current = objects.Begin();
    PhysicsObject* const* end = objects.End();
    for (; cursor.current != end; ++cursor.current)
    {
        PhysicsObject* object = *cursor.current;
        int32_t index = -1;
        for (int32_t scan = 0; scan < registry->registered.count; ++scan)
        {
            if (registry->registered.objects[scan] == object)
            {
                index = scan;
                break;
            }
        }
        if (index != -1)
        {
            FUN_141dcf340(registry, object);
        }
    }

    if (lockContext.lock)
    {
        FUN_141b10c00(lockContext.lock);
    }
}
}   // namespace f4m_141d6c650

// @f4 0x141d6c710
namespace f4m_141d6c710 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_141b10bf0(void* self);

extern "C" void FUN_141d6c710(void* self, void** other)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 0xA0;
    if (p != *other) {
        FUN_141b10930(p);
        void* old = *other;
        if (old != nullptr) {
            FUN_141b10bf0(old);
        }
        *other = p;
    }
}
}   // namespace f4m_141d6c710

// @f4 0x141d6c760
namespace f4m_141d6c760 {
// Two per-thread flags that are switched together.
extern __declspec(thread) bool DAT_146a8d538;
extern __declspec(thread) bool DAT_146a8d539;

// Sets both of the calling thread's flags to the given value.
void FUN_141d6c760(bool value)
{
    DAT_146a8d538 = value;
    DAT_146a8d539 = value;
}
}   // namespace f4m_141d6c760

// @f4 0x141d6c790
namespace f4m_141d6c790 {
// The per-thread busy flag.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;
// The per-thread registry index.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8d53c;

// The global registry count.  src: reasoned name
extern "C" int32_t DAT_146542ce0;
// The registry's spin lock.  src: reasoned name
extern "C" BSSpinLock DAT_146542ce8;
// The registry object.  src: reasoned name
extern "C" char DAT_146542cd0;

// Recursive spin lock acquire.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t unused);
// Resizes the registry.  src: reasoned name
extern "C" void FUN_141d7c620(void* container, uint32_t count);

// The saved thread flag.  src: reasoned name
struct TlsState
{
    uint32_t m_saved;   // +0x00
};

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Registers the current thread's index in the global registry.  src: reasoned name
void FUN_141d6c790()
{
    TlsState state;
    state.m_saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x33;

    BSSpinLock* lock = &DAT_146542ce8;
    FUN_1400244d0(lock, 0);

    int32_t index = DAT_146542ce0;
    DAT_146a8d53c = index;
    FUN_141d7c620(&DAT_146542cd0, index + 1);

    if (lock != NULL)
        Unlock(lock);

    DAT_146a8c9c0 = state.m_saved;
}
}   // namespace f4m_141d6c790

// @f4 0x141d6ced0
namespace f4m_141d6ced0 {
extern __declspec(thread) char DAT_146a8d538;

struct hknpBodyId
{
    int m_value;
};

class hknpActivationBehavior
{
public:
    enum Enum
    {
        ACTIVATE = 0,
        DEACTIVATE = 1
    };
};

struct hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class __declspec(align(16)) hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};

class hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 0x141d6ced0
void hknpBSWorld::setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior)
{
    if (!DAT_146a8d538)
    {
        hknpWorld::setBodyTransform(bodyId, transform, activationBehavior);
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0006;
    command.m_size = 0x50;
    command.m_bodyId = bodyId;
    command.m_activationBehavior = activationBehavior;
    command.m_transform = transform;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace f4m_141d6ced0

// @f4 0x141d6cf60
namespace f4m_141d6cf60 {
// src: PC_PDB_2019 0x141d6cf60
// hknpBSWorld::setBodyPosition (BSHavok/bhkWorld.cpp): while the thread defers physics changes the move is queued
// as a set-body-position command, otherwise it goes straight to the world.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hknpActivationBehavior)
struct hknpActivationBehavior
{
    enum Enum
    {
        KEEP_DEACTIVATED,
        ACTIVATE,
        ACTIVATE_NEIGHBORS
    };
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: Havok (hkCommand header: padded size, filter bits, primary and secondary type)
class hkCommand
{
public:
    hkCommand(uint8_t primaryType, uint16_t secondaryType, uint16_t sizeInBytes)
    {
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
        m_sizePaddedTo16 = sizeInBytes;
    }

    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

// src: Havok (hknpApiCommand: primary type 1)
class hknpApiCommand : public hkCommand
{
public:
    hknpApiCommand(uint16_t secondaryType, uint16_t sizeInBytes) : hkCommand(1, secondaryType, sizeInBytes) {}
};

// src: PC_PDB_2019 (hknpSetBodyPositionCommand)
struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    hknpSetBodyPositionCommand(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(7, sizeof(hknpSetBodyPositionCommand))
    {
        m_bodyId = bodyId;
        m_activation = activationBehavior;
        m_position.m_quad = position.m_quad;
    }

    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activation;
    hkVector4f m_position;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

// the thread queues physics changes instead of applying them
extern __declspec(thread) bool DAT_146a8d538;

void hknpBSWorld::setBodyPosition(hknpBodyId bodyId, const hkVector4f& position,
                                  hknpActivationBehavior::Enum activationBehavior)
{
    if (!DAT_146a8d538)
        hknpWorld::setBodyPosition(bodyId, position, activationBehavior);
    else
        DeferredPhysicsWorld::AddCommand(hknpSetBodyPositionCommand(bodyId, position, activationBehavior), this);
}
}   // namespace f4m_141d6cf60

// @f4 0x141d6cfd0
namespace f4m_141d6cfd0 {
struct hknpBodyId
{
    unsigned int m_value;
};

class hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);
};

class hknpBSWorld;

class hknpApiCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
    hknpBodyId m_bodyId;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

extern "C" __declspec(thread) unsigned char DAT_146a8d538;
extern "C" hkVector4f DAT_143828470;
extern "C" hkSimdFloat32 DAT_143828680;

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141d6cfd0
void hknpBSWorld::setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity)
{
    if (DAT_146a8d538 == 0)
    {
        hknpWorld::setBodyVelocity(bodyId, linearVelocity, angularVelocity);
    }
    else
    {
        hknpApiCommand command;
        command.m_sizePaddedTo16 = 48;
        command.m_filterBits = 0;
        command.m_primaryType = 1;
        command.m_secondaryType = 9;
        command.m_bodyId = bodyId;
        command.m_linearVelocity = linearVelocity.m_quad;
        command.m_angularVelocity = angularVelocity.m_quad;
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!linearVelocity.allEqual<3>(DAT_143828470, DAT_143828680) ||
        !angularVelocity.allEqual<3>(DAT_143828470, DAT_143828680))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace f4m_141d6cfd0
