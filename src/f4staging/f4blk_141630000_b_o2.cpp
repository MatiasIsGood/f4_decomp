// src/f4staging/f4blk_141630000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x14163b040
namespace f4m_14163b040 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint8_t state[0x18];
};

struct HandleOwner : HandleState
{
    void* owner;

    HandleOwner* FUN_14163b040(uint32_t deleteFlags);
};

void FUN_141b41e60(HandleState* state);

HandleOwner* HandleOwner::FUN_14163b040(uint32_t deleteFlags)
{
    owner = 0;
    FUN_141b41e60(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14163b040

// @f4 0x14163b0a0
namespace f4m_14163b0a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    void* m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_14163b0a0(Object* apArg1, int apArg2)
{
    apArg1->m28 = 0;
    FUN_141b41e60(&apArg1->m8);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_14163b0a0

// @f4 0x14163b110
namespace f4m_14163b110 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(Object*, int);

void* FUN_14163b110(Object* apArg1, int apArg2)
{
    apArg1->ma0 = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b110

// @f4 0x14163b170
namespace f4m_14163b170 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14163b170 {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" Cls_14163b170* FUN_14163b170(Cls_14163b170* self, uint32_t flags)
{
    self->ptr70 = nullptr;
    FUN_141b41e60(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14163b170

// @f4 0x14163b1d0
namespace f4m_14163b1d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b1d0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b1d0

// @f4 0x14163b230
namespace f4m_14163b230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b230(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b230

// @f4 0x14163b290
namespace f4m_14163b290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14163b290(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b290

// @f4 0x14163b300
namespace f4m_14163b300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b300(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b300

// @f4 0x14163b360
namespace f4m_14163b360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b360(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b360

// @f4 0x14163b3c0
namespace f4m_14163b3c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);
void FUN_141b0f450(uint64_t* manager, int* state);

struct MemoryManager {
    void Deallocate(void* memory, bool aligned);
};

struct BSFixedString {
    ~BSFixedString();
    void* unk00;                      
};

struct Array_14163b3c0 {
    void* unk00;                      
    BSTArrayHeapAllocator allocator;  
    BSTArrayBase base;                

    void Destroy()
    {
        if (allocator.data) {
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct Object_14163b3c0 {
    BSFixedString string;             
    uint64_t unk08;                   
    uint64_t unk10;                   
    Array_14163b3c0 array2;           
    Array_14163b3c0 array1;           

    void* FUN_14163b3c0(uint32_t flags);
};

void* Object_14163b3c0::FUN_14163b3c0(uint32_t flags)
{
    array1.Destroy();
    array2.Destroy();
    string.~BSFixedString();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14163b3c0

// @f4 0x14163b470
namespace f4m_14163b470 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14163b470(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b470

// @f4 0x14163b4e0
namespace f4m_14163b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b4e0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b4e0

// @f4 0x14163b540
namespace f4m_14163b540 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14163b540(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b540

// @f4 0x14163b5b0
namespace f4m_14163b5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b5b0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b5b0

// @f4 0x14163b610
namespace f4m_14163b610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163b610(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163b610

// @f4 0x14163b670
namespace f4m_14163b670 {
class Shared_14163b670
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((uint16_t)desired == 0)
				Destroy();
		}
	}
};

struct Handle_14163b670
{
	Shared_14163b670* ptr;

	Handle_14163b670* FUN_14163b670();
};

Handle_14163b670* Handle_14163b670::FUN_14163b670()
{
	if (ptr)
		ptr->Release();
	ptr = 0;
	return this;
}
}   // namespace f4m_14163b670

// @f4 0x14163b6e0
namespace f4m_14163b6e0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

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
struct hkRefPtr_14163b6e0 {
    hkRefPtr_14163b6e0& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_14163b6e0& hkRefPtr_14163b6e0::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_14163b6e0

// @f4 0x14163b750
namespace f4m_14163b750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* FUN_14163b750(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::FUN_14163b750(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163b750

// @f4 0x14163b7a0
namespace f4m_14163b7a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14163b7a0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163b7a0

// @f4 0x14163b810
namespace f4m_14163b810 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSIRagdollDriver, vtable slot 0 is its scalar deleting destructor)
class BSIRagdollDriver
{
public:
	virtual ~BSIRagdollDriver() {}

	void* FUN_14163b810(unsigned int flags);
};

void* BSIRagdollDriver::FUN_14163b810(unsigned int flags)
{
	this->BSIRagdollDriver::~BSIRagdollDriver();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163b810

// @f4 0x14163b860
namespace f4m_14163b860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14161bb00(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_14163b860(void* apArg1, int apArg2)
{
    FUN_14161bb00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14163b860

// @f4 0x14163b8c0
namespace f4m_14163b8c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* FUN_14163b8c0(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::FUN_14163b8c0(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163b8c0

// @f4 0x14163b910
namespace f4m_14163b910 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Heap object with nothing to tear down.
struct PlainHeapObject
{
    PlainHeapObject* FUN_14163b910(uint32_t flags);
};

// Deleting destructor: frees the object when asked to.
PlainHeapObject* PlainHeapObject::FUN_14163b910(uint32_t flags)
{
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14163b910

// @f4 0x14163b960
namespace f4m_14163b960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141638540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14163b960(void* apArg1, int apArg2)
{
    FUN_141638540(apArg1, apArg2);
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
}   // namespace f4m_14163b960

// @f4 0x14163b9c0
namespace f4m_14163b9c0 {
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
struct Heap { virtual void v0(); virtual void v1(); virtual void Free(void*, unsigned __int64); };
struct TlsBlock { char pad[0x58]; Heap* heap; };
extern DWORD DAT_145b02960;
struct Holder {
    Res* res; void* other;
    Holder* FUN_14163b9c0(unsigned int flags);
};
Holder* Holder::FUN_14163b9c0(unsigned int flags) {
    Res* r = res;
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
    res = 0;
    if (flags & 1) {
        ((TlsBlock*)TlsGetValue(DAT_145b02960))->heap->Free(this, 0x10);
    }
    return this;
}
}   // namespace f4m_14163b9c0

// @f4 0x14163ba50
namespace f4m_14163ba50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_14163ba50(void* p, uint32_t flags) {
    FUN_1414b01c0(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace f4m_14163ba50

// @f4 0x14163baa0
namespace f4m_14163baa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163baa0(void* apArg1, int apArg2)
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
}   // namespace f4m_14163baa0

// @f4 0x14163bb00
namespace f4m_14163bb00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_14163bb00(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m30);
    FUN_141b41e60(&apArg1->m28);
    FUN_141b41e60(&apArg1->m18);
    FUN_141b41e60(&apArg1->m8);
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
}   // namespace f4m_14163bb00

// @f4 0x14163bb80
namespace f4m_14163bb80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14163bb80(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163bb80

// @f4 0x14163bbf0
namespace f4m_14163bbf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163bbf0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163bbf0

// @f4 0x14163bc50
namespace f4m_14163bc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416a5670(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14163bc50(void* apArg1, int apArg2)
{
    FUN_1416a5670(apArg1, apArg2);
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
}   // namespace f4m_14163bc50

// @f4 0x14163bcb0
namespace f4m_14163bcb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (bhkIWorldStepListener, vtable slot 0 is its scalar deleting destructor)
class bhkIWorldStepListener
{
public:
	virtual ~bhkIWorldStepListener() {}

	void* FUN_14163bcb0(unsigned int flags);
};

void* bhkIWorldStepListener::FUN_14163bcb0(unsigned int flags)
{
	this->bhkIWorldStepListener::~bhkIWorldStepListener();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163bcb0

// @f4 0x14163bd00
namespace f4m_14163bd00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14163bd00(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163bd00

// @f4 0x14163bd60
namespace f4m_14163bd60 {
extern uint32_t DAT_145b02960;

void FUN_1414b01c0();

struct Reporter_14163bd60 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_14163bd60 {
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    void* unk48;    
    void* unk50;    
    Reporter_14163bd60* reporter;    
};

void* FUN_14163bd60(void* object, uint32_t flags)
{
    FUN_1414b01c0();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_14163bd60* data = (ThreadData_14163bd60*)TlsGetValue(DAT_145b02960);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_14163bd60

// @f4 0x14163bdb0
namespace f4m_14163bdb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14163bdb0(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_14163bdb0

// @f4 0x14163be00
namespace f4m_14163be00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416388a0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14163be00(hkObj* self, uint32_t flags) {
    FUN_1416388a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163be00

// @f4 0x14163be60
namespace f4m_14163be60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141878640(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14163be60(hkObj* self, uint32_t flags) {
    FUN_141878640(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163be60

// @f4 0x14163bec0
namespace f4m_14163bec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14163bec0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14163bec0

// @f4 0x14163bf20
namespace f4m_14163bf20 {
extern uint32_t DAT_145b02960;

struct TlsBlock_14163bf20
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Object_14163bf20
{
    void* unk00;
    uint8_t unk08;
};

void FUN_1414aea50(void* context, void* value);

Object_14163bf20* FUN_14163bf20(Object_14163bf20* object, int flags)
{
    if (object->unk08)
    {
        void* value = object->unk00;
        TlsBlock_14163bf20* tls = (TlsBlock_14163bf20*)TlsGetValue(DAT_145b02960);
        FUN_1414aea50(tls->unk58, value);
    }

    if (flags & 1)
    {
        TlsBlock_14163bf20* tls = (TlsBlock_14163bf20*)TlsGetValue(DAT_145b02960);
        void** vtable = *(void***)tls->unk58;
        ((void (*)(void*, Object_14163bf20*, int))vtable[2])(tls->unk58, object, 0x10);
    }

    return object;
}
}   // namespace f4m_14163bf20

// @f4 0x14163bf90
namespace f4m_14163bf90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_14163bf90(Object* apArg1, int apArg2)
{
    FUN_1414b01c0(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_14163bf90
