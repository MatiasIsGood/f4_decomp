// src/f4staging/f4blk_141c10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c19030
namespace f4m_141c19030 {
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

// Two reference-counted pointers; FUN_141c19030 releases both, the second first.
struct PointerPair_141c19030
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141c19030();
};

void PointerPair_141c19030::FUN_141c19030()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141c19030

// @f4 0x141c19090
namespace f4m_141c19090 {
uint64_t FUN_141b41e60(uint64_t);

extern unsigned char DAT_142e1c958[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_141c19090(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = reinterpret_cast<uintptr_t>(DAT_142e1c958);
    FUN_141b41e60((arg1 + 0x18));
    FUN_141b41e60(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_141c19090

// @f4 0x141c190d0
namespace f4m_141c190d0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c190d0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c190d0

// @f4 0x141c19110
namespace f4m_141c19110 {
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
RefCell42a* FUN_141c19110(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c19110

// @f4 0x141c19150
namespace f4m_141c19150 {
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
RefCell42a* FUN_141c19150(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c19150

// @f4 0x141c19190
namespace f4m_141c19190 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c19190(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c19190

// @f4 0x141c191d0
namespace f4m_141c191d0 {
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
RefCell42a* FUN_141c191d0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c191d0

// @f4 0x141c19210
namespace f4m_141c19210 {
// A reference-counted engine object: its virtual table comes first and its
// reference count sits at +0x08.  src: RTTI (NiRefObject)
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// Takes the reference held by rhs, releasing the one held before.
// src: reasoned name
NiPointer* NiPointer_Assign(NiPointer* self, const NiPointer* rhs)
{
    NiRefObject* object = rhs->object;
    NiRefObject* old = self->object;
    if (old != object) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        self->object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    return self;
}
}   // namespace f4m_141c19210

// @f4 0x141c19250
namespace f4m_141c19250 {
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
RefCell42a* FUN_141c19250(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c19250

// @f4 0x141c19290
namespace f4m_141c19290 {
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
RefCell42a* FUN_141c19290(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c19290

// @f4 0x141c192d0
namespace f4m_141c192d0 {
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
RefCell42a* FUN_141c192d0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c192d0

// @f4 0x141c19310
namespace f4m_141c19310 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_141c19310
{
    virtual ~NiRefObject_141c19310();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct NiPointer_141c19310
{
    NiPointer_141c19310& FUN_141c19310(const NiPointer_141c19310& other);

    NiRefObject_141c19310* object;
};

// Assignment: takes a reference to the other object and releases the current one.
NiPointer_141c19310& NiPointer_141c19310::FUN_141c19310(const NiPointer_141c19310& other)
{
    NiRefObject_141c19310* previous = object;
    NiRefObject_141c19310* next = other.object;
    if (previous != next)
    {
        if (next)
        {
            _InterlockedIncrement(&next->refCount);
        }
        object = next;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        {
            previous->DeleteThis();
        }
    }
    return *this;
}
}   // namespace f4m_141c19310

// @f4 0x141c19350
namespace f4m_141c19350 {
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
RefCell42a* FUN_141c19350(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c19350

// @f4 0x141c19390
namespace f4m_141c19390 {
void FUN_141b41ed0(void*, void*);

void* FUN_141c19390(void* apArg1, void* apArg2)
{
    FUN_141b41ed0(apArg1, apArg2);
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 8));
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x10),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x10));
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x18));
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x20));
    return apArg1;
}
}   // namespace f4m_141c19390

// @f4 0x141c193f0
namespace f4m_141c193f0 {
// src: PC_PDB_2019 0x141c193f0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141c193f0(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != t0)) {
        if ((t0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self) = v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x8);
    t4 = *(uint64_t*)(a1 + 0x8);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x8) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    *(uint8_t*)(self + 0x18) = (uint8_t)*(uint8_t*)(a1 + 0x18);
    *(uint8_t*)(self + 0x19) = (uint8_t)*(uint8_t*)(a1 + 0x19);
    return self;
}
}   // namespace f4m_141c193f0

// @f4 0x141c195b0
namespace f4m_141c195b0 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_141c195b0(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c195b0

// @f4 0x141c19900
namespace f4m_141c19900 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41ca0(void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_141c19eb0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_141c19900(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
            if ((DAT_1458d4178 & 1) == 0)
            {
                DAT_1458d4178 = DAT_1458d4178 | 1;
                FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
                FUN_142936bcc(FUN_142b57d10);
                if ((DAT_1458d4178 & 1) == 0)
                {
                    DAT_1458d4178 = DAT_1458d4178 | 1;
                    FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
                    FUN_142936bcc(FUN_142b57d10);
                    if ((DAT_1458d4178 & 1) == 0)
                    {
                        DAT_1458d4178 = DAT_1458d4178 | 1;
                        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
                        FUN_142936bcc(FUN_142b57d10);
                    }
                }
            }
        }
    }
    FUN_141b41ca0(apArg1);
    FUN_141b41ca0(&apArg1->m8);
    FUN_141b41ca0(&apArg1->m10);
    FUN_141b41ca0(&apArg1->m18);
    FUN_141b41ca0(&apArg1->m20);
    FUN_141c19eb0(apArg1);
    FUN_141b41ed0(apArg1, DAT_1458d4170);
    FUN_141b41ed0(&apArg1->m8, DAT_1458d4170);
    FUN_141b41ed0(&apArg1->m10, DAT_1458d4170);
    FUN_141b41ed0(&apArg1->m18, DAT_1458d4170);
    FUN_141b41ed0(&apArg1->m20, DAT_1458d4170);
}
}   // namespace f4m_141c19900

// @f4 0x141c19ac0
namespace f4m_141c19ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c12f40(void*, int);

void* FUN_141c19ac0(void* apArg1, int apArg2)
{
    FUN_141c12f40(apArg1, apArg2);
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
}   // namespace f4m_141c19ac0

// @f4 0x141c19b20
namespace f4m_141c19b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c1c560(void*, int);

void* FUN_141c19b20(void* apArg1, int apArg2)
{
    FUN_141c1c560(apArg1, apArg2);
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
}   // namespace f4m_141c19b20

// @f4 0x141c19b80
namespace f4m_141c19b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e1c958[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_141c19b80(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1c958;
    FUN_141b41e60(&apArg1->m18);
    FUN_141b41e60(&apArg1->m10);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141c19b80

// @f4 0x141c19c70
namespace f4m_141c19c70 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void FUN_141c11b10(Object* object, uint32_t count, uint16_t capacity);
void FUN_141c118e0(Object* object, uint32_t count, void* source);

uint32_t FUN_141c19c70(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        FUN_141c11b10(object, count + object->unknown016, capacity);
    FUN_141c118e0(object, count, source);
    return count;
}
}   // namespace f4m_141c19c70

// @f4 0x141c19cc0
namespace f4m_141c19cc0 {
struct IntArray_141c19cc0
{
    uint32_t* data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t size;          // 0x0c

    void FUN_141c1a300(uint32_t newCapacity);
    void FUN_141c19cc0(const uint32_t* value);
};

void IntArray_141c19cc0::FUN_141c19cc0(const uint32_t* value)
{
    if (size == capacity)
        FUN_141c1a300(capacity ? capacity * 2 : 1);
    data[size] = *value;
    ++size;
}
}   // namespace f4m_141c19cc0

// @f4 0x141c19d10
namespace f4m_141c19d10 {
// A growing array of eight-byte values.  src: reasoned name
struct GrowArray
{
    void* m_pData;             // +0x00
    unsigned int m_uiCapacity; // +0x08
    unsigned int m_uiSize;     // +0x0C
};

// Grows the array's block to the requested capacity.  src: reasoned name
void FUN_141c1a390(GrowArray* self, unsigned int aCapacity);

// Appends a copy of one value, growing the block when it is full.
// src: reasoned name
void FUN_141c19d10(GrowArray* self, unsigned long long* aValue)
{
    unsigned int capacity = self->m_uiCapacity;
    if (self->m_uiSize == capacity)
    {
        FUN_141c1a390(self, capacity ? capacity * 2 : 1);
    }
    ((unsigned long long*)self->m_pData)[self->m_uiSize] = *aValue;
    ++self->m_uiSize;
}
}   // namespace f4m_141c19d10

// @f4 0x141c19db0
namespace f4m_141c19db0 {
class NiControllerSequence;

template <class T>
class NiTMallocInterface
{
public:
    static void * Allocate(unsigned int uiSize);
    static void Deallocate(void * pvMem);
};

template <class T, class ALLOC>
class NiTSet
{
public:
    unsigned int FindIndex(T const & element) const;
    void AddUnique(T const & element);

protected:
    void Realloc(unsigned int uiNewSize);

    T * m_pkArray;
    unsigned int m_uiSize;
    unsigned int m_uiCount;
};

template <class T, class ALLOC>
unsigned int NiTSet<T, ALLOC>::FindIndex(T const & element) const
{
    for (unsigned int i = 0; i < m_uiCount; i++)
    {
        if (m_pkArray[i] == element)
        {
            return i;
        }
    }
    return (unsigned int)-1;
}

template <class T, class ALLOC>
void NiTSet<T, ALLOC>::AddUnique(T const & element)
{
    if (FindIndex(element) == (unsigned int)-1)
    {
        if (m_uiCount == m_uiSize)
        {
            Realloc(m_uiSize ? m_uiSize * 2 : 1);
        }
        m_pkArray[m_uiCount++] = element;
    }
}

// src: PC_PDB_2019 0x141c19db0
template void NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *> >::AddUnique(
    NiControllerSequence * const & element);
}   // namespace f4m_141c19db0

// @f4 0x141c19e20
namespace f4m_141c19e20 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Five names that must all be resolved.
struct NameSet
{
    FixedString names[5];

    bool FUN_141c19e20();
};

bool FUN_141b42020(FixedString* name, bool create);

// True when every one of the five names resolves.
bool NameSet::FUN_141c19e20()
{
    return FUN_141b42020(&names[0], false) && FUN_141b42020(&names[1], false) && FUN_141b42020(&names[2], false) &&
           FUN_141b42020(&names[3], false) && FUN_141b42020(&names[4], false);
}
}   // namespace f4m_141c19e20

// @f4 0x141c19eb0
namespace f4m_141c19eb0 {
struct BSFixedString_141c19eb0 {
    const char* data;
};

struct Target_141c19eb0 {
    BSFixedString_141c19eb0 field0;
    BSFixedString_141c19eb0 field8;
    BSFixedString_141c19eb0 field10;
    BSFixedString_141c19eb0 field18;
    BSFixedString_141c19eb0 field20;
};

BSFixedString_141c19eb0* FUN_141b41d40(BSFixedString_141c19eb0* self, const char* text);
void FUN_141b41e60(BSFixedString_141c19eb0* self);
void FUN_141b41fc0(void* target, const BSFixedString_141c19eb0* value);

void FUN_141c19eb0(Target_141c19eb0* target)
{
    BSFixedString_141c19eb0 temp;
    FUN_141b41fc0(target, FUN_141b41d40(&temp, 0));
    FUN_141b41e60(&temp);

    FUN_141b41fc0(&target->field8, FUN_141b41d40(&temp, 0));
    FUN_141b41e60(&temp);

    FUN_141b41fc0(&target->field10, FUN_141b41d40(&temp, 0));
    FUN_141b41e60(&temp);

    FUN_141b41fc0(&target->field18, FUN_141b41d40(&temp, 0));
    FUN_141b41e60(&temp);

    FUN_141b41fc0(&target->field20, FUN_141b41d40(&temp, 0));
    FUN_141b41e60(&temp);
}
}   // namespace f4m_141c19eb0

// @f4 0x141c19f70
namespace f4m_141c19f70 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c19f70_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141c19f70_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint8_t DAT_142e1ee78;

uint32_t FUN_141c19f70(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c19f70_25*>(value131)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value401 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value401)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface141c19f70_42*>(value401)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    const uint8_t value771 = DAT_142e1ee78;
    *reinterpret_cast<uint8_t*>(arg1 + 0x19) = 0xff;
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value771));
    return static_cast<uint32_t>(value771);
}
}   // namespace f4m_141c19f70
