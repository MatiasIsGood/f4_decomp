// src/f4staging/f4blk_141380000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141380010
namespace f4m_141380010 {
// src: PC_PDB_2019 0x141380010
// Game/Script/BGSGameVM.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript>>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSScript
{
class BoundScript;
}

// BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>
struct BoundScriptPointer
{
    // BSTSmartPointer's `scalar deleting destructor', called with 0 to destroy the pointer in place.
    void* FUN_141324470(unsigned int uiFlags);

    BSScript::BoundScript* pObject;
};

// A shared array that stores a single element in place.
struct BSTSmallSharedArray_BoundScriptPointer
{
    ~BSTSmallSharedArray_BoundScriptPointer()
    {
        if (uiSize == 1)
            reinterpret_cast<BoundScriptPointer*>(&kData)->FUN_141324470(0);
    }

    unsigned int uiSize;
    union
    {
        BoundScriptPointer* pHeap;
        unsigned __int64 auiLocal[(sizeof(BoundScriptPointer) + 7) / 8];
    } kData;
};

struct BoundScriptEntry
{
    ~BoundScriptEntry() { pNext = 0; }

    unsigned __int64 kKey;
    BSTSmallSharedArray_BoundScriptPointer kValue;
    BoundScriptEntry* pNext;
};

void* FUN_141380010(BoundScriptEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~BoundScriptEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_141380010

// @f4 0x141380080
namespace f4m_141380080 {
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

void* FUN_141380080(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141380080

// @f4 0x1413800f0
namespace f4m_1413800f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTFreeList;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, int T1> class BSTStaticFreeList;

// src: RTTI (.?AV?$BSTFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (.?AV?$BSTStaticFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@$0CAA@@@)
template <>
class BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> : public BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTStaticFreeList() {}
};

// src: RTTI (slot 0 of BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>* object, unsigned int flags)
{
    object->BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>::~BSTStaticFreeList();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1413800f0

// @f4 0x141380140
namespace f4m_141380140 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_06310060 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_06310060* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_06310060* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_06310060* CachedErrorMessageImpl_06310060::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141380140

// @f4 0x1413801b0
namespace f4m_1413801b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_381c7b3e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_381c7b3e* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_381c7b3e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_381c7b3e* CachedErrorMessageImpl_381c7b3e::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413801b0

// @f4 0x141380220
namespace f4m_141380220 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ObjectState
{
    void FUN_141b41e60();
};

struct ObjectWithState
{
    void* dispatchTable;
    void* owner;
    ObjectState state;

    void FUN_14270a140();
};

ObjectWithState* FUN_141380220(ObjectWithState* object, uint32_t deletionFlags)
{
    object->state.FUN_141b41e60();
    object->FUN_14270a140();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141380220

// @f4 0x141380290
namespace f4m_141380290 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_452e3826 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_452e3826* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_452e3826* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_452e3826* CachedErrorMessageImpl_452e3826::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141380290

// @f4 0x141380300
namespace f4m_141380300 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4b1b5559 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4b1b5559* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_4b1b5559* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4b1b5559* CachedErrorMessageImpl_4b1b5559::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141380300

// @f4 0x141380370
namespace f4m_141380370 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_70e12aa8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_70e12aa8* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_70e12aa8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_70e12aa8* CachedErrorMessageImpl_70e12aa8::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141380370

// @f4 0x1413803e0
namespace f4m_1413803e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413803e0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413803e0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413803e0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413803e0* CachedErrorMessageImpl1413803e0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413803e0

// @f4 0x141380450
namespace f4m_141380450 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c44894a3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c44894a3* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_c44894a3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c44894a3* CachedErrorMessageImpl_c44894a3::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141380450

// @f4 0x1413804c0
namespace f4m_1413804c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f4e053b2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f4e053b2* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_f4e053b2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f4e053b2* CachedErrorMessageImpl_f4e053b2::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413804c0

// @f4 0x141380530
namespace f4m_141380530 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141380530(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141380530

// @f4 0x141380580
namespace f4m_141380580 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c972f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141380580(void** self, uint32_t flags) {
    *self = DAT_142c972f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141380580

// @f4 0x1413805d0
namespace f4m_1413805d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVArchiveFoundStreamCB@BSResource@@)
namespace BSResource {
    class ArchiveFoundStreamCB {
    public:
        virtual ~ArchiveFoundStreamCB() {}
    };
}

// src: RTTI (slot 0 of BSResource::ArchiveFoundStreamCB's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::ArchiveFoundStreamCB* object, unsigned int flags)
{
    object->BSResource::ArchiveFoundStreamCB::~ArchiveFoundStreamCB();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1413805d0

// @f4 0x141380620
namespace f4m_141380620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b58ea0(void*, int);

void* FUN_141380620(void* apArg1, int apArg2)
{
    FUN_141b58ea0(apArg1, apArg2);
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
}   // namespace f4m_141380620

// @f4 0x141380680
namespace f4m_141380680 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
};
void FUN_1426f0960(void* apThis);
void FUN_142701ac0(Object* apThis);

Object* FUN_141380680(Object* apThis, unsigned int auiFlags)
{
	FUN_1426f0960(&apThis->k20);
	FUN_142701ac0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141380680

// @f4 0x1413806f0
namespace f4m_1413806f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1426f0960(void*);
void* FUN_142701ac0(void*);

void* FUN_1413806f0(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_1426f0960(&apArg1->m20);
    FUN_142701ac0(apArg1);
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
}   // namespace f4m_1413806f0

// @f4 0x141380770
namespace f4m_141380770 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c51f78[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_141380770(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_141b41e60(&apArg1->m8);
    apArg1->m0 = DAT_142c51f78;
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
}   // namespace f4m_141380770

// @f4 0x1413807f0
namespace f4m_1413807f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_1413807f0(unsigned int flags);
};

void* IMessageBoxCallback::FUN_1413807f0(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1413807f0

// @f4 0x141380840
namespace f4m_141380840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141371810(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141380840(void* apArg1, int apArg2)
{
    FUN_141371810(apArg1, apArg2);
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
}   // namespace f4m_141380840

// @f4 0x1413808a0
namespace f4m_1413808a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x38];
};

struct Member80
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
	Member80 k80;
};
extern void* DAT_142d924a8[];
void FUN_140034fd0(void* apThis);
void FUN_1412e6d20(void* apThis);
void FUN_14137e880(void* apThis);
extern void* DAT_142d92298[];

Object* FUN_1413808a0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d924a8;
	FUN_140034fd0(&apThis->k80);
	FUN_1412e6d20(&apThis->k48);
	FUN_14137e880(&apThis->k18);
	apThis->pVtable = DAT_142d92298;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1413808a0

// @f4 0x141380920
namespace f4m_141380920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fcf30(void*, int);

void* FUN_141380920(void* apArg1, int apArg2)
{
    FUN_1426fcf30(apArg1, apArg2);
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
}   // namespace f4m_141380920

// @f4 0x141380980
namespace f4m_141380980 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUILoader@BSScript@@)
namespace BSScript {
    struct ILoader {
    public:
        virtual ~ILoader() {}
    };
}

// src: RTTI (slot 0 of BSScript::ILoader's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSScript::ILoader* object, unsigned int flags)
{
    object->BSScript::ILoader::~ILoader();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141380980

// @f4 0x1413809d0
namespace f4m_1413809d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUIObjectHandlePolicy@BSScript@@)
namespace BSScript {
    struct IObjectHandlePolicy {
    public:
        virtual ~IObjectHandlePolicy() {}
    };
}

// src: RTTI (slot 0 of BSScript::IObjectHandlePolicy's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSScript::IObjectHandlePolicy* object, unsigned int flags)
{
    object->BSScript::IObjectHandlePolicy::~IObjectHandlePolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1413809d0

// @f4 0x141380a20
namespace f4m_141380a20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142701af0(void*, int);

void* FUN_141380a20(void* apArg1, int apArg2)
{
    FUN_142701af0(apArg1, apArg2);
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
}   // namespace f4m_141380a20

// @f4 0x141380a80
namespace f4m_141380a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fcf70(void*, int);

void* FUN_141380a80(void* apArg1, int apArg2)
{
    FUN_1426fcf70(apArg1, apArg2);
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
}   // namespace f4m_141380a80

// @f4 0x141380ae0
namespace f4m_141380ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142701ac0(void*, int);

void* FUN_141380ae0(void* apArg1, int apArg2)
{
    FUN_142701ac0(apArg1, apArg2);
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
}   // namespace f4m_141380ae0

// @f4 0x141380b40
namespace f4m_141380b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fcf50(void*, int);

void* FUN_141380b40(void* apArg1, int apArg2)
{
    FUN_1426fcf50(apArg1, apArg2);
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
}   // namespace f4m_141380b40

// @f4 0x141380ba0
namespace f4m_141380ba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1426f0960(void*);
void* FUN_142701ac0(void*);

void* FUN_141380ba0(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_1426f0960(&apArg1->m20);
    FUN_142701ac0(apArg1);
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
}   // namespace f4m_141380ba0

// @f4 0x141380c20
namespace f4m_141380c20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426e2180(void*, int);

void* FUN_141380c20(void* apArg1, int apArg2)
{
    FUN_1426e2180(apArg1, apArg2);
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
}   // namespace f4m_141380c20

// @f4 0x141380c80
namespace f4m_141380c80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14137f070(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141380c80(void* apArg1, int apArg2)
{
    FUN_14137f070(apArg1, apArg2);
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
}   // namespace f4m_141380c80

// @f4 0x141380ce0
namespace f4m_141380ce0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142d92988[];
void FUN_14054a210(void* apThis);
extern void* DAT_142d92248[];

Object* FUN_141380ce0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d92988;
	FUN_14054a210(&apThis->k18);
	apThis->pVtable = DAT_142d92248;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141380ce0

// @f4 0x141380d50
namespace f4m_141380d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141380d50(void* apArg1, int apArg2)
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
}   // namespace f4m_141380d50

// @f4 0x141380df0
namespace f4m_141380df0 {
struct ScriptValue;
struct ScriptValueArray;
extern const void* const DAT_142c4a948[];

struct ArrayAllocator
{
    const void* dispatch;
    ScriptValueArray* array;

    explicit ArrayAllocator(ScriptValueArray* owner) : dispatch(DAT_142c4a948), array(owner) {}
};

uint32_t FUN_141b10d80(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

struct ScriptValueArray
{
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_141380df0(ScriptValue* const& value);
};

uint32_t ScriptValueArray::FUN_141380df0(ScriptValue* const& value)
{
    const uint32_t available = capacity;
    ArrayAllocator allocator(this);
    const uint32_t index = FUN_141b10d80(&count, &allocator, available, sizeof(*entries));
    if (index != UINT32_MAX)
        new (entries + index) ScriptValue*(value);
    return index;
}
}   // namespace f4m_141380df0

// @f4 0x141380e50
namespace f4m_141380e50 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkGameScript_StatsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace f4m_141380e50

// @f4 0x141380e90
namespace f4m_141380e90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141380e90(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141380e90

// @f4 0x141380ee0
namespace f4m_141380ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141380ee0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141380ee0

// @f4 0x141380f20
namespace f4m_141380f20 {
struct PageOwner;

struct RecordPage
{
    unsigned char data[0x100];
    unsigned char* next;
};

struct RecordIterator
{
    unsigned char* position;
    PageOwner* owner;
};

struct RecordRange
{
    void* dispatch;
    PageOwner* owner;
    RecordPage* firstPage;
    RecordPage* currentPage;
    unsigned char* first;
    unsigned char* position;
    unsigned char* boundary;

    RecordIterator EndOfPage(unsigned char* position) const
    {
        if (currentPage && position >= reinterpret_cast<const unsigned char*>(&currentPage->next))
        {
            if (currentPage->next)
                position = currentPage->next;
        }
        RecordIterator result = {position, 0};
        return result;
    }

    RecordIterator CurrentEnd(unsigned char* boundary) const
    {
        PageOwner* pageOwner = owner;
        RecordIterator result = {pageOwner ? boundary : 0, pageOwner};
        return result;
    }

    RecordIterator FUN_141380f20() const;
};

RecordIterator RecordRange::FUN_141380f20() const
{
    unsigned char* end = boundary;
    unsigned char* current = position;
    return end == current ? EndOfPage(current) : CurrentEnd(end);
}
}   // namespace f4m_141380f20

// @f4 0x141380fd0
namespace f4m_141380fd0 {
void FUN_141378220();

void FUN_141380fd0(void)
{
    FUN_141378220();
    return;
}
}   // namespace f4m_141380fd0

// @f4 0x141380fe0
namespace f4m_141380fe0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141380fe0
{
    explicit BSAutoLock_141380fe0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141380fe0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// Stand-in for the anonymous-namespace BaseCallbackAdapter (src: RTTI).
class BaseCallbackAdapter_141380fe0
{
public:
    void FUN_141380fe0();

    void* vtable;           // 0x00
    char pad08[0x10 - 0x8];
    BSSpinLock lock;        // 0x10
    uint32_t count;         // 0x18
};

// Virtual slot 1: increments the count under the lock.
void BaseCallbackAdapter_141380fe0::FUN_141380fe0()
{
    BSAutoLock_141380fe0 guard(&lock);
    ++count;
}
}   // namespace f4m_141380fe0
