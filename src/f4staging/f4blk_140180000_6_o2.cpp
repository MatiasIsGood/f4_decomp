// src/f4staging/f4blk_140180000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <cstring>
#include "BSTArray.h"

// @f4 0x1401860a0
namespace f4m_1401860a0 {
// A reference-counted object; the count sits after the vtable pointer.  src: reasoned name
class RefObject {
public:
    virtual void Destroy();     // vtable +0
    virtual void Release();     // vtable +8
    volatile long refCount;     // +0x08
};

// A screen-space decal effect.  src: reasoned name
struct ScreenSpaceDecal {
    void* vtable;           // +0x00
    char pad08[0x30];
    RefObject* payload;     // +0x38
};

// The decal vtable.  src: RTTI
extern "C" char DAT_142c5b508[];

// The decal manager.  src: reasoned name
extern "C" void* DAT_146721b70;

extern "C" void FUN_14280fb60(void* manager, RefObject* payload);
extern "C" void FUN_14072e5f0(void* self);

// Releases the decal's payload and then destroys the base object.
void FUN_1401860a0(ScreenSpaceDecal* self)
{
    RefObject* payload = self->payload;
    self->vtable = DAT_142c5b508;
    if (payload != NULL)
        FUN_14280fb60(DAT_146721b70, payload);

    RefObject* current = self->payload;
    if (current != NULL) {
        long count = _InterlockedDecrement(&current->refCount);
        if (count == 0)
            current->Release();
    }

    FUN_14072e5f0(self);
}
}   // namespace f4m_1401860a0

// @f4 0x140186120
namespace f4m_140186120 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_140186120(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_140186120

// @f4 0x140186140
namespace f4m_140186140 {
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

// Two reference-counted pointers; FUN_140186140 releases both, the second first.
struct PointerPair_140186140
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_140186140();
};

void PointerPair_140186140::FUN_140186140()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140186140

// @f4 0x140186190
namespace f4m_140186190 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140186190(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140186190

// @f4 0x1401861e0
namespace f4m_1401861e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401861e0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1401861e0

// @f4 0x140186250
namespace f4m_140186250 {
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
RefCell42a* FUN_140186250(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140186250

// @f4 0x140186290
namespace f4m_140186290 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140186290(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140186290

// @f4 0x1401862d0
namespace f4m_1401862d0 {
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
RefCell42a* FUN_1401862d0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1401862d0

// @f4 0x140186310
namespace f4m_140186310 {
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
RefCell42a* FUN_140186310(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140186310

// @f4 0x140186350
namespace f4m_140186350 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140186350(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140186350

// @f4 0x140186390
namespace f4m_140186390 {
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
RefCell42a* FUN_140186390(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140186390

// @f4 0x1401863e0
namespace f4m_1401863e0 {
// Four floats held as one 16-byte vector.
struct Quad_1401863e0
{
	__m128 m_value;  // 00

	Quad_1401863e0* FUN_1401863e0(const Quad_1401863e0& a_other);
};

// Copies the other vector and returns this.
Quad_1401863e0* Quad_1401863e0::FUN_1401863e0(const Quad_1401863e0& a_other)
{
	m_value = a_other.m_value;
	return this;
}
}   // namespace f4m_1401863e0

// @f4 0x1401863f0
namespace f4m_1401863f0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject_1401863f0
{
public:
    virtual ~NiRefObject_1401863f0();
    virtual void DeleteThis();

    volatile long refCount;      // 0x08
};

struct Pointer_1401863f0
{
    NiRefObject_1401863f0* object;

    void Assign(NiRefObject_1401863f0* other)
    {
        NiRefObject_1401863f0* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }

    void AssignFrom(const Pointer_1401863f0& src)
    {
        NiRefObject_1401863f0* old = object;
        NiRefObject_1401863f0* other = src.object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
};

struct Pair_1401863f0
{
    Pointer_1401863f0 first;        // 0x00
    Pointer_1401863f0 second;       // 0x08
    uint32_t value;                 // 0x10

    Pair_1401863f0* FUN_1401863f0(const Pair_1401863f0* other);
};

//@@BODY
Pair_1401863f0* Pair_1401863f0::FUN_1401863f0(const Pair_1401863f0* other)
{
    first.Assign(other->first.object);
    second.AssignFrom(other->second);
    value = other->value;
    return this;
}
}   // namespace f4m_1401863f0

// @f4 0x140186630
namespace f4m_140186630 {
void FUN_140189d30(void*, void*);

void* FUN_140186630(void* apArg1, void* apArg2)
{
    FUN_140189d30(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_140186630

// @f4 0x140186690
namespace f4m_140186690 {
// src: Havok hkVector4 (returned through memory)
struct hkVector4_140186690
{
    hkVector4_140186690 FUN_140186690() const; // negated copy
    __m128 quad;
};

hkVector4_140186690 hkVector4_140186690::FUN_140186690() const
{
    hkVector4_140186690 result;
    result.quad = _mm_sub_ps(_mm_setzero_ps(), quad);
    return result;
}
}   // namespace f4m_140186690

// @f4 0x1401866a0
namespace f4m_1401866a0 {
class RefCounted_1401866a0
{
public:
    virtual void v0();
    virtual void Destroy() throw();
    volatile long count;        // 0x08
};

struct RefPtr_1401866a0
{
    RefCounted_1401866a0* value;

    void Reset() throw()
    {
        RefCounted_1401866a0* old = value;
        if (old)
        {
            value = 0;
            if (_InterlockedDecrement(&old->count) == 0)
                old->Destroy();
        }
    }
    ~RefPtr_1401866a0() throw()
    {
        RefCounted_1401866a0* old = value;
        if (old && _InterlockedDecrement(&old->count) == 0)
            old->Destroy();
    }
};

struct Entry_1401866a0
{
    char pad00[0x10];
    RefPtr_1401866a0 ref;       // 0x10
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Owner_1401866a0
{
    int FUN_1401866a0(Entry_1401866a0* entry);
};

int Owner_1401866a0::FUN_1401866a0(Entry_1401866a0* entry)
{
    if (entry)
    {
        entry->ref.Reset();
        entry->~Entry_1401866a0();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(entry, false);
    }
    return 1;
}
}   // namespace f4m_1401866a0

// @f4 0x140186730
namespace f4m_140186730 {
// 0x140186730

class BSFixedString {
public:
    const char* data;
    const char* QString() const;
};

class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject();
};

class IntrusiveObjectPtr {
public:
    IntrusiveSharedObject* ptr;
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* rhs);
};

class DECAL_CREATION_DATA {
public:
    char pad00[0x68];
    IntrusiveObjectPtr target;
    char pad70[0x68];
    unsigned int targetIndex;
};

class BGSDecalManager {
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& data);
};

struct NiRTTI {};
extern NiRTTI DAT_1458d4668;
extern NiRTTI DAT_145a01260;
extern bool DAT_1436d86b8;
extern unsigned int DAT_1436d85e0;
extern BGSDecalManager* DAT_1458d4660;

struct ShaderProp {
    char pad00[0x30];
    uint64_t flags;
};

struct AlphaProp {
    char pad00[0x28];
    uint16_t flags;
    bool GetAlphaTesting() const { return ((flags >> 9) & 1) != 0; }
    bool GetAlphaBlending() const { return (flags & 1) != 0; }
};

class NiAVObject : public IntrusiveSharedObject {
public:
    virtual void v08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    char pad08[8];
    BSFixedString name;
    char pad18[0xF0];
    uint64_t flags;
    char pad110[0x20];
    AlphaProp* alphaProp;
    ShaderProp* shaderProp;
    void* skinInstance;

    bool GetAppCulled() const { return (flags & 1) != 0; }
    bool GetFlag10() const { return ((flags >> 10) & 1) != 0; }
};

struct DecalVisitor {
    DECAL_CREATION_DATA* data;
    unsigned int decalCount;
    unsigned int geomCount;
    bool ignoreLimit;
    bool matchIndex;
};

extern "C" unsigned int FUN_140186730(DecalVisitor* self, NiAVObject* obj) {
    unsigned int result = 0;
    if (obj->GetAppCulled() || obj->GetFlag10() ||
        obj->GetRTTI() == &DAT_1458d4668 || obj->GetRTTI() == &DAT_145a01260) {
        result = 2;
    } else if (obj->IsTriShape() && !obj->IsDynamicTriShape() &&
               std::strncmp(obj->name.QString(), "MeatCuff_", 9) != 0 &&
               std::strncmp(obj->name.QString(), "Stump_", 6) != 0) {
        ++self->geomCount;
        if (self->matchIndex && self->geomCount != self->data->targetIndex) {
            return 0;
        }
        ShaderProp* shader = obj->shaderProp;
        AlphaProp* alpha = obj->alphaProp;
        if (!shader || !(((shader->flags & 0xFFFFFFFFULL) & 0x4000000ULL) > 0)) {
            if (alpha && (alpha->GetAlphaTesting() || alpha->GetAlphaBlending()) && !DAT_1436d86b8) {
                return 0;
            }
            self->data->target = obj;
            if (obj->skinInstance) {
                if (self->decalCount < DAT_1436d85e0 || self->ignoreLimit) {
                    DAT_1458d4660->InitializeSkinnedDecal(*self->data);
                    ++self->decalCount;
                } else {
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140186730

// @f4 0x1401868d0
namespace f4m_1401868d0 {
struct NiNodeVTable_1401868d0 {
    char pad[0x1e8];
    void (*DetachChild_2)(void* aParent, void* aChild);
};

struct NiNode_1401868d0 {
    NiNodeVTable_1401868d0* vtable;
};

struct FadeNodeVTable_1401868d0 {
    char pad[8];
    void (*DeleteThis)(void* aNode);
};

struct BSFadeNode_1401868d0 {
    FadeNodeVTable_1401868d0* vtable;        // 0x00
    long m_uiRefCount;                      // 0x08
    char pad0[0x108 - 0x0C];                // 0x0C
    unsigned __int64 m_uFlags;              // 0x108
};

struct BGSDecalNode_1401868d0 {
    void* vtable;                           // 0x00
    char pad0[0x28 - 0x08];                 // 0x08
    NiNode_1401868d0* m_pkParent;           // 0x28
    char pad1[0x150 - 0x30];                // 0x30
    int m_iDecalSize;                       // 0x150
};

struct NiPointerDecalNode_1401868d0 {
    BGSDecalNode_1401868d0* m_pObject;      // 0x00
};

extern "C" {
    void FUN_14018a920(void* aObject, void* aSecond);
    void* FUN_1427d2570(void* aObject);
    void FUN_1427d26b0(void* aFadeNode, unsigned int aFlags);
}

// FUN_1401868d0  // src: PC_PDB_2019 0x1401868d0
// Removes temporary decals from a node and detaches it from its parent.
int FUN_1401868d0(void* aThis, const NiPointerDecalNode_1401868d0& arNodePtr, bool& arbShouldDelete)
{
    BGSDecalNode_1401868d0* m_pObject = arNodePtr.m_pObject;
    if (m_pObject == nullptr)
        return 1;
    if (m_pObject->m_pkParent != nullptr) {
        FUN_14018a920(m_pObject, nullptr);
        if (arNodePtr.m_pObject->m_iDecalSize != 0)
            return 1;
        BSFadeNode_1401868d0* parentFadeNode = (BSFadeNode_1401868d0*)FUN_1427d2570(arNodePtr.m_pObject);
        if (parentFadeNode != nullptr)
            _InterlockedIncrement(&parentFadeNode->m_uiRefCount);
        NiNode_1401868d0* parent = arNodePtr.m_pObject->m_pkParent;
        parent->vtable->DetachChild_2(parent, arNodePtr.m_pObject);
        if (parentFadeNode != nullptr) {
            parentFadeNode->m_uFlags &= ~0x40000000ULL;
            FUN_1427d26b0(parentFadeNode, 0xFFFFFFFFu);
        }
        arbShouldDelete = true;
        unsigned int newRefCount = 0;
        if (parentFadeNode != nullptr && (newRefCount = _InterlockedDecrement(&parentFadeNode->m_uiRefCount)) == 0) {
            parentFadeNode->vtable->DeleteThis(parentFadeNode);
            return 1;
        }
        return 1;
    }
    arbShouldDelete = true;
    return 1;
}
}   // namespace f4m_1401868d0

// @f4 0x140186990
namespace f4m_140186990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c5afd0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140186990(void** self, uint32_t flags) {
    self[0x2080 / 8] = nullptr;
    self[0] = DAT_142c5afd0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140186990

// @f4 0x1401869f0
namespace f4m_1401869f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5afd0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401869f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5afd0;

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
}   // namespace f4m_1401869f0

// @f4 0x140186a40
namespace f4m_140186a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142c5b700[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072e4d0(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140186a40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c5b700;
    FUN_14072e4d0(2, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_140186a40

// @f4 0x140186ab0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140186ab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140186ab0(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140186ab0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b20
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140186b20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140186b20(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140186b20
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b90
namespace f4m_140186b90 {
extern char DAT_1438cc980[];
extern int DAT_1438cce00;

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void FUN_141b0f2e0(void* pool, void* block, bool aligned);

class BSTempEffectParticle
{
public:
    virtual void DeleteThis0() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

class NiPointer
{
public:
    BSTempEffectParticle* ptr;
};

class BGSDecalEmitter
{
public:
    int iDecalsToEmit;
    bool bFinished;
    void* pDecalImpactData;
    NiPointer spParticleData;
};

// src: PC_PDB_2019 0x140186b90
void* FUN_140186b90(BGSDecalEmitter* obj, unsigned int flags)
{
    BSTempEffectParticle* particle = obj->spParticleData.ptr;
    if (particle) {
        obj->spParticleData.ptr = nullptr;
        long count0 = _InterlockedDecrement(&particle->refCount);
        if (count0 == 0)
            particle->DeleteThis();
    }

    particle = obj->spParticleData.ptr;
    if (particle) {
        if (_InterlockedDecrement(&particle->refCount) == 0)
            particle->DeleteThis();
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_140186b90

// @f4 0x140186c20
namespace f4m_140186c20 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* FUN_140186c20(void* self, uint8_t flags)
{
    *(void**)self = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_140186c20

// @f4 0x140186c80
namespace f4m_140186c80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern long DAT_145c08e70;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&DAT_145c08e70);
    }
};

NiRefObject* FUN_140186c80(NiRefObject* object, unsigned int flags)
{
    object->NiRefObject::~NiRefObject();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_140186c80

// @f4 0x140186ce0
namespace f4m_140186ce0 {
extern "C" {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_146721b70;
extern const void* const DAT_142c5b508[];
}

struct RefCountedHandle_140186ce0
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                            
};

struct Object_140186ce0
{
    const void* const* vtable;                
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint64_t unk18;                           
    uint64_t unk20;                           
    uint64_t unk28;                           
    uint64_t unk30;                           
    RefCountedHandle_140186ce0* effect;       
};

void FUN_14280fb60(void* manager, RefCountedHandle_140186ce0* effect);
void FUN_14072e5f0(Object_140186ce0* object);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

void* FUN_140186ce0(Object_140186ce0* object, uint32_t flags)
{
    RefCountedHandle_140186ce0* effect = object->effect;

    object->vtable = DAT_142c5b508;

    if (effect)
        FUN_14280fb60(DAT_146721b70, effect);

    RefCountedHandle_140186ce0* handle = object->effect;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk08();

    FUN_14072e5f0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140186ce0

// @f4 0x140186d70
namespace f4m_140186d70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5afb8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140186d70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5afb8;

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
}   // namespace f4m_140186d70

// @f4 0x140186dc0
namespace f4m_140186dc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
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

void* FUN_140186dc0(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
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
}   // namespace f4m_140186dc0

// @f4 0x140186eb0
namespace f4m_140186eb0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140186eb0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140186eb0

// @f4 0x140186f10
namespace f4m_140186f10 {
// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DecalArrayAllocatorFunctor {
    const void* vftable;
    void* owner;
};

struct BGSDecalNode { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// NiPointer<BGSDecalNode> keeps its object pointer in the first field. // src: PDB 1.10.155
struct NiPointerDecalNode {
    BGSDecalNode* object;
};

// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DecalNodeArray {
    NiPointerDecalNode* buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

extern const unsigned char DAT_142c4a948[]; // allocator functor vftable

unsigned int FUN_141b10d80(void* base, void* functor, unsigned int allocSize, unsigned int elemSize); // src: PDB 1.10.155

unsigned int FUN_140186f10(DecalNodeArray* array, NiPointerDecalNode* value) // src: PDB 1.10.155
{
    DecalArrayAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    unsigned int index = FUN_141b10d80(&array->base, &functor, array->allocSize, 8u);
    goto checkSlot;
checkSlot:
    if (NiPointerDecalNode* elem = &array->buffer[index]) {
        elem->object = value->object;
        BGSDecalNode* object = value->object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        elem->object = object;
    }
    return index;
}
}   // namespace f4m_140186f10

// @f4 0x140186f80
namespace f4m_140186f80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_140186f80(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_140186f80
