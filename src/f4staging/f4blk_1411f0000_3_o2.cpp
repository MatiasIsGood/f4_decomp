// src/f4staging/f4blk_1411f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1411f3040
namespace f4m_1411f3040 {
// FUN_1411f3040: scalar deleting destructor for
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64>
// // src: PDB 1.10.155

extern const unsigned char DAT_142c69d18[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f2e0(void* a1, void* a2, bool a3);
extern "C" void FUN_141b0f450(void* a1, unsigned* a2);

struct PathingFactoryHolder
{
    const unsigned char* vftable; // 0x0
};

PathingFactoryHolder* FUN_1411f3040(PathingFactoryHolder* thisPtr, char flags)
{
    thisPtr->vftable = DAT_142c69d18;
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1411f3040

// @f4 0x1411f3090
namespace f4m_1411f3090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411f3090(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::FUN_1411f3090(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f3090

// @f4 0x1411f30e0
namespace f4m_1411f30e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411f30e0(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::FUN_1411f30e0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f30e0

// @f4 0x1411f3130
namespace f4m_1411f3130 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathingDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f3130

// @f4 0x1411f3180
namespace f4m_1411f3180 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestAdapter_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f3180

// @f4 0x1411f31d0
namespace f4m_1411f31d0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestMultiGoal_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f31d0

// @f4 0x1411f3220
namespace f4m_1411f3220 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f3220

// @f4 0x1411f3270
namespace f4m_1411f3270 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class SearchAreaCreator : public IBSTCreator<CombatObjectBase>
{
public:
    SearchAreaCreator* FUN_1411f3270(uint32_t deleteFlags);
};

SearchAreaCreator* SearchAreaCreator::FUN_1411f3270(uint32_t deleteFlags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411f3270

// @f4 0x1411f32c0
namespace f4m_1411f32c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f32c0(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1411f32c0

// @f4 0x1411f3320
namespace f4m_1411f3320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f3320(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1411f3320

// @f4 0x1411f3380
namespace f4m_1411f3380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408638f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f3380(void* apArg1, int apArg2)
{
    FUN_1408638f0(apArg1, apArg2);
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
}   // namespace f4m_1411f3380

// @f4 0x1411f33e0
namespace f4m_1411f33e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void FUN_140863bd0(void* apThis);
void FUN_1411e36f0(Object* apThis);

Object* FUN_1411f33e0(Object* apThis, unsigned int auiFlags)
{
	FUN_140863bd0(&apThis->k80);
	FUN_1411e36f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411f33e0

// @f4 0x1411f3450
namespace f4m_1411f3450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411ef1c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f3450(void* apArg1, int apArg2)
{
    FUN_1411ef1c0(apArg1, apArg2);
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
}   // namespace f4m_1411f3450

// @f4 0x1411f34b0
namespace f4m_1411f34b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*, int);

void* FUN_1411f34b0(void* apArg1, int apArg2)
{
    FUN_1424891c0(apArg1, apArg2);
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
}   // namespace f4m_1411f34b0

// @f4 0x1411f3510
namespace f4m_1411f3510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411ed740(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f3510(void* apArg1, int apArg2)
{
    FUN_1411ed740(apArg1, apArg2);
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
}   // namespace f4m_1411f3510

// @f4 0x1411f3570
namespace f4m_1411f3570 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x168];
    Object2* m168; // +0x168
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1411ed740(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1411f3570(Object* apArg1, int apArg2)
{
    if (apArg1->m168 != 0)
    {
        Object2* value = apArg1->m168;
        if (_InterlockedDecrement((long*)&apArg1->m168->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_1411ed740(apArg1);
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
}   // namespace f4m_1411f3570

// @f4 0x1411f35f0
namespace f4m_1411f35f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct PathRequest
{
    void FUN_1411f2810();
    PathRequest* FUN_1411f35f0(uint32_t flags);
};

PathRequest* PathRequest::FUN_1411f35f0(uint32_t flags)
{
    FUN_1411f2810();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411f35f0

// @f4 0x1411f3650
namespace f4m_1411f3650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411ed740(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f3650(void* apArg1, int apArg2)
{
    FUN_1411ed740(apArg1, apArg2);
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
}   // namespace f4m_1411f3650

// @f4 0x1411f36b0
namespace f4m_1411f36b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411f28e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411f36b0(void* apArg1, int apArg2)
{
    FUN_1411f28e0(apArg1, apArg2);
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
}   // namespace f4m_1411f36b0

// @f4 0x1411f3730
namespace f4m_1411f3730 {
struct AllocatorVtable;
extern const AllocatorVtable DAT_142c4a948;
extern const AllocatorVtable DAT_142c496c8;

struct AllocatorFunctor
{
    const AllocatorVtable* dispatch;
    void* allocator;
};

struct EntryCore
{
    uint32_t id;
    uint32_t flags;
    uint32_t type;
    void* owner;
    void* context;
    void* resource;
    uint16_t category;
    uint8_t priority;
    bool enabled;
};

EntryCore* FUN_142488de0(EntryCore* destination, const EntryCore* source);
uint32_t FUN_141b10d80(uint32_t* count, AllocatorFunctor* allocator, uint32_t capacity, uint32_t stride);

struct Entry : EntryCore
{
    uint32_t index;
    uint32_t slot;
    uint32_t frame;
    uint32_t sequence;

    Entry(const Entry& other) throw()
    {
        FUN_142488de0(this, &other);
        index = other.index;
        frame = other.frame;
    }
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_1411f3730(const Entry& entry);
};

uint32_t EntryArray::FUN_1411f3730(const Entry& entry)
{
    AllocatorFunctor allocator = { &DAT_142c4a948, this };
    uint32_t index = FUN_141b10d80(&count, &allocator, capacity, sizeof(Entry));
    allocator.dispatch = &DAT_142c496c8;

    if (index != UINT32_MAX)
        new (entries + index) Entry(entry);
    return index;
}
}   // namespace f4m_1411f3730
