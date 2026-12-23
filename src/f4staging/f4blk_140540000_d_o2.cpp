// src/f4staging/f4blk_140540000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14054d030
namespace f4m_14054d030 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c972f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054d030(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c972f8;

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
}   // namespace f4m_14054d030

// @f4 0x14054d080
namespace f4m_14054d080 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c972f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054d080(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c972f8;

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
}   // namespace f4m_14054d080

// @f4 0x14054d0d0
namespace f4m_14054d0d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c972f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054d0d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c972f8;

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
}   // namespace f4m_14054d0d0

// @f4 0x14054d120
namespace f4m_14054d120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054d120(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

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
}   // namespace f4m_14054d120

// @f4 0x14054d170
namespace f4m_14054d170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c972f8[];
extern unsigned char DAT_142ca23c8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_14054d170(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ca23c8;
    FUN_141b41e60(&apArg1->m10, apArg2);
    if (apArg1->m8 != 0)
    {
        Object2* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c972f8;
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
}   // namespace f4m_14054d170

// @f4 0x14054d200
namespace f4m_14054d200 {
struct StringBufObject_14054d200
{
    void** vtable; 
};

extern "C" void* DAT_142c9c088[];
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

extern "C" void FUN_140554600(StringBufObject_14054d200* object);
void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);
extern "C" __declspec(dllimport) void DAT_142c175e8(void* object);

StringBufObject_14054d200* FUN_14054d200(StringBufObject_14054d200* object, int flags)
{
    object->vtable = DAT_142c9c088;
    FUN_140554600(object);
    DAT_142c175e8(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_14054d200

// @f4 0x14054d270
namespace f4m_14054d270 {
// src: PC_PDB_2019 0x14054d270
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::`scalar deleting destructor'

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_14054ab30(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR_142c17650;
}
void FUN_141b0f450(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall stringstream_scalar_deleting_destructor(void* self, unsigned int flags)
{
    char* base = (char*)self - 0x98;
    FUN_14054ab30(base + 0x98);
    ((void (__stdcall*)(void*))PTR_142c17650)(base + 0x98);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(base, false);
    }
    return base;
}
}   // namespace f4m_14054d270

// @f4 0x14054d2f0
namespace f4m_14054d2f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14054d2f0(void* apArg1, int apArg2)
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
}   // namespace f4m_14054d2f0

// @f4 0x14054d350
namespace f4m_14054d350 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x6f8];
	NiRefObject* p700;
};
extern void* DAT_142c9bf88[];
void FUN_14054f690(Object* apThis);
void FUN_141bb91c0(Object* apThis);

Object* FUN_14054d350(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c9bf88;
	FUN_14054f690(apThis);
	if (NiRefObject* p700 = apThis->p700)
	{
		if (_InterlockedDecrement(&p700->m_uiRefCount) == 0)
			p700->DeleteThis();
	}
	FUN_141bb91c0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14054d350

// @f4 0x14054d3d0
namespace f4m_14054d3d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1412b9340(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d3d0(void* object, uint32_t flags)
{
    FUN_1412b9340(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d3d0

// @f4 0x14054d430
namespace f4m_14054d430 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14081e2e0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d430(void* object, uint32_t flags)
{
    FUN_14081e2e0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d430

// @f4 0x14054d490
namespace f4m_14054d490 {
// src: PC_PDB_2019 0x14054d490

class BSFixedString
{
public:
    ~BSFixedString() throw();
};

class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits
    {
        struct CArgs;
    };
}

namespace BSResource
{
    struct EntryBase
    {
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);
        char m_pad[24];
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<BSAnimationDBData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        char m_pad[0x22700];
        EntryQueue<EntryType> m_queues[32];
        unsigned int m_queueIndex;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimDB;
typedef BSResource::Entry<BSAnimationDBData*,
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimDB>::CArgs> AnimEntry;

struct HandleEntry
{
    AnimEntry* Handle;
    BSFixedString Name;
    unsigned int NextBusy;
};

class MemoryManager
{
    friend void* FUN_14054d490(HandleEntry* apThis, unsigned int auiFlags);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
public:
    void Deallocate(void* apMem, bool abArg);
};

extern "C" AnimDB* DAT_1438ccfd0;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

void* FUN_14054d490(HandleEntry* apThis, unsigned int auiFlags)
{
    HandleEntry* self = apThis;

    self->Name.~BSFixedString();

    AnimEntry* entry = self->Handle;
    if (entry) {
        AnimDB* db = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            struct { unsigned int b : 32; } v;
            v.b = db->m_queueIndex;
            v.b += 0x1f;
            v.b &= 0x1f;
            db->m_queues[v.b].Push(entry);
        }
    }

    if (auiFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_14054d490

// @f4 0x14054d540
namespace f4m_14054d540 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142050260(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { FUN_142050260(this); }

	void* FUN_14054d540(unsigned int flags);
};

void* IUIMessageData::FUN_14054d540(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14054d540

// @f4 0x14054d5a0
namespace f4m_14054d5a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9c130;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054d5a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9c130;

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
}   // namespace f4m_14054d5a0

// @f4 0x14054d5f0
namespace f4m_14054d5f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9c130;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054d5f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9c130;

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
}   // namespace f4m_14054d5f0

// @f4 0x14054d640
namespace f4m_14054d640 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14054aeb0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d640(void* object, uint32_t flags)
{
    FUN_14054aeb0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d640

// @f4 0x14054d6a0
namespace f4m_14054d6a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14054af30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d6a0(void* object, uint32_t flags)
{
    FUN_14054af30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d6a0

// @f4 0x14054d700
namespace f4m_14054d700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14054afd0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d700(void* object, uint32_t flags)
{
    FUN_14054afd0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d700

// @f4 0x14054d760
namespace f4m_14054d760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1400eaa30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d760(void* object, uint32_t flags)
{
    FUN_1400eaa30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d760

// @f4 0x14054d7c0
namespace f4m_14054d7c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1426f0960(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14054d7c0(void* object, uint32_t flags)
{
    FUN_1426f0960(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14054d7c0

// @f4 0x14054d850
namespace f4m_14054d850 {
void FUN_1426ed160(void*);

void* FUN_14054d850(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426ed160(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14054d850

// @f4 0x14054d890
namespace f4m_14054d890 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int FUN_14054d890(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_14054d890

// @f4 0x14054d8f0
namespace f4m_14054d8f0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_14054d8f0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14054d8f0

// @f4 0x14054d950
namespace f4m_14054d950 {
// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleActorBSUntypedPointerHandle215 {
    BSPointerHandleActorBSUntypedPointerHandle215(const BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSPointerHandleActorBSUntypedPointerHandle215&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::Add(BSPointerHandleActorBSUntypedPointerHandle215&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleActorBSUntypedPointerHandle215));
    new (&static_cast<BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleActorBSUntypedPointerHandle215(static_cast<BSPointerHandleActorBSUntypedPointerHandle215&&>(item));
    return index;
}
}   // namespace f4m_14054d950

// @f4 0x14054d9b0
namespace f4m_14054d9b0 {
// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleActorBSUntypedPointerHandle215 {
    BSPointerHandleActorBSUntypedPointerHandle215(const BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPointerHandleActorBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::Add(const BSPointerHandleActorBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleActorBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleActorBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_14054d9b0

// @f4 0x14054da10
namespace f4m_14054da10 {
struct SceneObject
{
    void* dispatch;
    void* owner;
    void* parent;
    void* properties;
    void* controller;
    volatile long referenceCount;
};

struct ObjectPointer
{
    SceneObject* object;

    ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        SceneObject* retained = source.object;
        if (retained)
            _InterlockedIncrement(&retained->referenceCount);
        object = retained;
    }
};

class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    ObjectPointer* entries;
    uint32_t capacity;
};

struct AllocatorFunctorVTable;
extern const AllocatorFunctorVTable DAT_142c49db8;

struct ScrapAllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    BSScrapArrayAllocator* allocator;
};
uint32_t FUN_141b10d80(uint32_t* size, ScrapAllocatorFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);

struct ObjectArray : BSScrapArrayAllocator
{
    uint32_t size;
    uint32_t FUN_14054da10(const ObjectPointer& source);
};

uint32_t ObjectArray::FUN_14054da10(const ObjectPointer& source)
{
    ScrapAllocatorFunctor allocator = { &DAT_142c49db8, this };
    uint32_t index = FUN_141b10d80(&size, &allocator, capacity, sizeof(ObjectPointer));
    if (index != UINT32_MAX)
    {
        ObjectPointer* slot = entries + index;
        if (slot)
            new (slot) ObjectPointer(source);
    }
    return index;
}
}   // namespace f4m_14054da10

// @f4 0x14054da80
namespace f4m_14054da80 {
// The inline-or-heap block of a BSTSmallArray: bit 31 of the capacity word says the items live in the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

// An owning pointer that hands its object over when moved.
struct OwnedPointer {
    OwnedPointer(OwnedPointer& other) : object(other.Release()) {}

    void* Release()
    {
        void* released = object;
        object = 0;
        return released;
    }

    void* object;
};

struct OwnedPointerSmallArray : BSTSmallArrayHeapAllocator<0x200>, BSTArrayBase {
    OwnedPointer* GetData() { return (capacity & 0x80000000) ? reinterpret_cast<OwnedPointer*>(local) : static_cast<OwnedPointer*>(heap); }

    uint32_t FUN_14054da80(OwnedPointer& item);
};

// Appends an item, taking its object over, and returns the new item's index.
uint32_t OwnedPointerSmallArray::FUN_14054da80(OwnedPointer& item)
{
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(OwnedPointer));
    new (GetData() + index) OwnedPointer(item);
    return index;
}
}   // namespace f4m_14054da80

// @f4 0x14054db00
namespace f4m_14054db00 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_1426f0fb0(void*, void*);

struct Functor_14054db00 {
    void* vftable;
    void* allocator;
};

struct Elem_14054db00 {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Obj_14054db00 {
    uint64_t m_o0;
    Elem_14054db00* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t FUN_14054db00(Obj_14054db00* self, void* src) {
    Functor_14054db00 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = self;
    uint32_t idx = FUN_141b10d80(self->m_o18, &functor, self->m_o10, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_14054db00* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o0 = 0;
            *(uint32_t*)&elem->m_o0 = 0;
            elem->m_o8 = 0;
            FUN_1426f0fb0(elem, src);
        }
    }
    return idx;
}
}   // namespace f4m_14054db00

// @f4 0x14054dba0
namespace f4m_14054dba0 {
struct BSTriShape;  // BSTriShape
class ScrapHeap;

// BSTArray<BSTriShape*, BSScrapArrayAllocator>
struct BSTriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace f4m_14054dba0

// @f4 0x14054dbe0
namespace f4m_14054dbe0 {
struct Anonymous_namespace_ForceReloadLoadingTask;  // `anonymous_namespace'::ForceReloadLoadingTask
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ForceReloadLoadingTask*, BSScrapArrayAllocator>
struct Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_ForceReloadLoadingTask*));
}
}   // namespace f4m_14054dbe0

// @f4 0x14054dc20
namespace f4m_14054dc20 {
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>
class ScrapHeap;

// BSTArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace f4m_14054dc20

// @f4 0x14054dc60
namespace f4m_14054dc60 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_14054dc60

// @f4 0x14054dca0
namespace f4m_14054dca0 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceActorHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager>>
class ScrapHeap;

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager>>, BSScrapArrayAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceActorHandleManagerArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceActorHandleManagerArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager>>) */);
}
}   // namespace f4m_14054dca0

// @f4 0x14054dce0
namespace f4m_14054dce0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x200>, public BSTArrayBase {
public:
    uint32_t FUN_14054dce0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14054dce0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14054dce0

// @f4 0x14054dd20
namespace f4m_14054dd20 {
struct BSScript_Variable;  // BSScript::Variable
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_VariableArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_14054dd20

// @f4 0x14054dd60
namespace f4m_14054dd60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14054dd60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14054dd60

// @f4 0x14054df20
namespace f4m_14054df20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14054df20(bool enable);
};

void NiCamera::FUN_14054df20(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14054df20

// @f4 0x14054df50
namespace f4m_14054df50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14054df50(bool enable);
};

void NiCamera::FUN_14054df50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14054df50

// @f4 0x14054df80
namespace f4m_14054df80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14054df80(bool enable);
};

void NiCamera::FUN_14054df80(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14054df80
