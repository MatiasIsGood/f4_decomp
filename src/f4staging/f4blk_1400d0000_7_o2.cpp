// src/f4staging/f4blk_1400d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1400d7030
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7030(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7030
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7080
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7080(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7080
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d70d0
namespace f4m_1400d70d0 {
class ExtraPlayerCrimeList {
public:
    void* FUN_1400d70d0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b8cd0(void* object);

void* ExtraPlayerCrimeList::FUN_1400d70d0(unsigned int flags)
{
    FUN_1400b8cd0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d70d0

// @f4 0x1400d7130
namespace f4m_1400d7130 {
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
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c4bdf0[];

Object* FUN_1400d7130(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d7130

// @f4 0x1400d71a0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d71a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d71a0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d71a0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d71f0
namespace f4m_1400d71f0 {
class ExtraPowerArmorPreload {
public:
    void* FUN_1400d71f0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c5eb0(void* object);

void* ExtraPowerArmorPreload::FUN_1400d71f0(unsigned int flags)
{
    FUN_1400c5eb0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d71f0

// @f4 0x1400d7250
namespace f4m_1400d7250 {
// vftable of BSExtraData.  src: RTTI
extern const void* const DAT_142c4bdf0[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);
// BSTArrayBase and BSTArrayHeapAllocator destructors.
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Stand-in for ExtraPromotedRef: BSExtraData, then a BSTArray of promoting references.
struct ExtraPromotedRef1400d7250 {
    const void* const* vftable;       // 00
    void* next;                       // 08
    char pad10[8];
    BSTArrayHeapAllocator allocator;  // 18
    BSTArrayBase base;                // 28

    ExtraPromotedRef1400d7250* FUN_1400d7250(uint32_t flags);
};

// src: RTTI - ExtraPromotedRef, virtual function slot 0: scalar deleting destructor.
ExtraPromotedRef1400d7250* ExtraPromotedRef1400d7250::FUN_1400d7250(uint32_t flags)
{
    if (allocator.data != NULL)
    {
        allocator.Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
    vftable = DAT_142c4bdf0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7250

// @f4 0x1400d72e0
namespace f4m_1400d72e0 {
class ExtraRaceData {
public:
    void* FUN_1400d72e0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c4ae0(void* object);

void* ExtraRaceData::FUN_1400d72e0(unsigned int flags)
{
    FUN_1400c4ae0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d72e0

// @f4 0x1400d7340
namespace f4m_1400d7340 {
class ExtraRagDollData {
public:
    void* FUN_1400d7340(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b8f70(void* object);

void* ExtraRagDollData::FUN_1400d7340(unsigned int flags)
{
    FUN_1400b8f70(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7340

// @f4 0x1400d73a0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d73a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d73a0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d73a0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d73f0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d73f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d73f0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d73f0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7440
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7440 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7440(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7440
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7490
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7490 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7490(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7490
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d74e0
namespace f4m_1400d74e0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ArrayOwner {
    void* vtable;
    void* field_08;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* FUN_1400d74e0(ArrayOwner* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    FUN_141b10fc0(&extra->arrayBase);
    FUN_141b11250(&extra->array);
    extra->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, extra, 0);
    }
    return extra;
}
}   // namespace f4m_1400d74e0

// @f4 0x1400d7570
namespace f4m_1400d7570 {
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
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53690[];
extern void* DAT_142c4bdf0[];

Object* FUN_1400d7570(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c53690;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d7570

// @f4 0x1400d75f0
namespace f4m_1400d75f0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c538b0[];
    extern char DAT_142c4bdf0[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_1400b2340(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1400d75f0 {
    void* vptr;

    FUN_1400d75f0(int flag);
};

FUN_1400d75f0::FUN_1400d75f0(int flag)
{
    vptr = DAT_142c538b0;
    FUN_1400b2340(this);
    vptr = DAT_142c4bdf0;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1400d75f0

// @f4 0x1400d7660
namespace f4m_1400d7660 {
class ExtraRunOncePacks {
public:
    void* FUN_1400d7660(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b97d0(void* object);

void* ExtraRunOncePacks::FUN_1400d7660(unsigned int flags)
{
    FUN_1400b97d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7660

// @f4 0x1400d76c0
namespace f4m_1400d76c0 {
class ExtraSavedAnimation {
public:
    void* FUN_1400d76c0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bcae0(void* object);

void* ExtraSavedAnimation::FUN_1400d76c0(unsigned int flags)
{
    FUN_1400bcae0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d76c0

// @f4 0x1400d7720
namespace f4m_1400d7720 {
class ExtraSavedHavokData {
public:
    void* FUN_1400d7720(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bcbe0(void* object);

void* ExtraSavedHavokData::FUN_1400d7720(unsigned int flags)
{
    FUN_1400bcbe0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7720

// @f4 0x1400d7780
namespace f4m_1400d7780 {
class ExtraSayToTopicInfo {
public:
    void* FUN_1400d7780(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400be9d0(void* object);

void* ExtraSayToTopicInfo::FUN_1400d7780(unsigned int flags)
{
    FUN_1400be9d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7780

// @f4 0x1400d77e0
namespace f4m_1400d77e0 {
class ExtraSayTopicInfoOnceADay {
public:
    void* FUN_1400d77e0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400be7d0(void* object);

void* ExtraSayTopicInfoOnceADay::FUN_1400d77e0(unsigned int flags)
{
    FUN_1400be7d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d77e0

// @f4 0x1400d7840
namespace f4m_1400d7840 {
// ExtraScriptedAnimDependence deleting destructor: clears and destroys the array, runs the BSExtraData base
// destructor and, when bit 0 of the flags is set, frees the object to the game heap.  src: RTTI (vtable names)

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b10fc0(BSTArrayBase* a_base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator) throw();

struct DependenceArray
{
	void Clear()
	{
		if (allocator.data) {
			allocator.Deallocate();
			base.size = 0;
		}
	}

	void Destroy()
	{
		Clear();
		FUN_141b10fc0(&base);
		FUN_141b11250(&allocator);
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

class BSExtraData  // src: RTTI
{
public:
	virtual ~BSExtraData() {}

	BSExtraData* next;  // 08
	uint64_t unk10;     // 10
};

// Modelled without its BSExtraData base (same layout) so that the base destructor runs as an explicit call after the
// array cleanup, as in the game's code.
class ExtraScriptedAnimDependence  // src: RTTI
{
public:
	virtual ~ExtraScriptedAnimDependence()
	{
		dependents.Destroy();
	}

	ExtraScriptedAnimDependence* FUN_1400d7840(uint32_t a_flags);

	BSExtraData* next;                // 08
	uint64_t unk10;                   // 10
	DependenceArray dependents;       // 18
};

ExtraScriptedAnimDependence* ExtraScriptedAnimDependence::FUN_1400d7840(uint32_t a_flags)
{
	this->ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence();
	reinterpret_cast<BSExtraData*>(this)->BSExtraData::~BSExtraData();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, false);
	}
	return this;
}
}   // namespace f4m_1400d7840

// @f4 0x1400d78e0
namespace f4m_1400d78e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}
};

class ExtraSeed : public BSExtraData
{
};

ExtraSeed* FUN_1400d78e0(ExtraSeed* extra, uint32_t deleteFlags)
{
    extra->BSExtraData::~BSExtraData();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1400d78e0

// @f4 0x1400d7930
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7930(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7930
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7980
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7980(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7980
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d79d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d79d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d79d0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d79d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7a20
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7a20(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7a20
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7a70
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7a70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d7a70(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7a70
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7ac0
namespace f4m_1400d7ac0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b111f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct S : BSExtraData {
    char pad[0x10];
    Arr arr;
};

void* FUN_1400d7ac0(S* self, uint32_t flags)
{
    if (self->arr.data) {
        FUN_141b111f0(&self->arr);
        self->arr.size = 0;
    }
    FUN_141b10fc0(&self->arr.size);
    FUN_141b11250(&self->arr);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400d7ac0

// @f4 0x1400d7b50
namespace f4m_1400d7b50 {
class ExtraWaterData {
public:
    void* FUN_1400d7b50(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c3e80(void* object);

void* ExtraWaterData::FUN_1400d7b50(unsigned int flags)
{
    FUN_1400c3e80(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7b50

// @f4 0x1400d7bb0
namespace f4m_1400d7bb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140723af0(void* object);

void* FUN_1400d7bb0(void* object, unsigned int flags)
{
    FUN_140723af0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7bb0

// @f4 0x1400d7c10
namespace f4m_1400d7c10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1401e3150(void* object);

void* FUN_1400d7c10(void* object, unsigned int flags)
{
    FUN_1401e3150(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7c10

// @f4 0x1400d7cd0
namespace f4m_1400d7cd0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_1400d7cd0(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_1400d7cd0

// @f4 0x1400d7d30
namespace f4m_1400d7d30 {
// src: reasoned name (BSTSmallArray<T*, 40-byte inline buffer>::push_back): appends a copy of the pointer and
// returns its index, or -1 if the block could not grow.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class PointerSmallArray1400d7d30 : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase
{
public:
    uint32_t PushBack(void* const& item);
};

uint32_t PointerSmallArray1400d7d30::PushBack(void* const& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > functor(this);
    uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        void** items = (capacity & 0x80000000) ? (void**)local : (void**)heap;
        new (&items[index]) (void*)(item);
    }
    return index;
}
}   // namespace f4m_1400d7d30

// @f4 0x1400d7db0
namespace f4m_1400d7db0 {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400d7db0(DismemberedLimb* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t DismemberedLimbPtrArray::FUN_1400d7db0(DismemberedLimb* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(DismemberedLimb*));
    if (index != (uint32_t)-1) {
        new (&static_cast<DismemberedLimb**>(data)[index]) DismemberedLimb*(item);
    }
    return index;
}
}   // namespace f4m_1400d7db0

// @f4 0x1400d7e10
namespace f4m_1400d7e10 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1400d7e10(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1400d7e10

// @f4 0x1400d7e70
namespace f4m_1400d7e70 {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

struct ScrapHeap;  // src: PDB 1.10.155

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void* vftable;
};

// BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    KeywordFormArray* allocator;
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_1400d7e70(KeywordFormArray* this_, const IKeywordFormBase** amValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c49db8;
    arFunctor.allocator = this_;
    uint32_t capacity = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), capacity, 8);

    IKeywordFormBase const** slot =
        reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
    if (slot != nullptr)
        *slot = *amValue;
    return index;
}
}   // namespace f4m_1400d7e70

// @f4 0x1400d7ed0
namespace f4m_1400d7ed0 {
// BSTTuple<BGSKeyword*,bool>
struct BSTTupleBGSKeywordBool {
    BSTTupleBGSKeywordBool(const BSTTupleBGSKeywordBool& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSKeywordBool& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordBoolArray::Add(const BSTTupleBGSKeywordBool& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordBool));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordBool*>(data)[index]) BSTTupleBGSKeywordBool(item);
    }
    return index;
}
}   // namespace f4m_1400d7ed0

// @f4 0x1400d7fe0
namespace f4m_1400d7fe0 {
struct Entry {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

struct Functor {
    void* vt;
    void* alloc;
};

extern uint8_t DAT_142c4a948[];
uint32_t FUN_141b10d80(void* base, Functor* f, uint32_t capacity, uint32_t itemSize);

class EntryArray {
public:
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
    uint32_t FUN_1400d7fe0(const Entry* src);
};

uint32_t EntryArray::FUN_1400d7fe0(const Entry* src)
{
    Functor functor;
    ((void**)&functor)[0] = (void*)DAT_142c4a948;
    functor.alloc = this;
    uint32_t index = FUN_141b10d80((uint8_t*)this + 0x10, &functor, capacity, 0x28);
    Entry* dest = (Entry*)((uint8_t*)data + (uint64_t)index * 0x28);
    if (dest) {
        *dest = *src;
    }
    return index;
}
}   // namespace f4m_1400d7fe0
