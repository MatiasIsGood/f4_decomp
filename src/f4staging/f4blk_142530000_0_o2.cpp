// src/f4staging/f4blk_142530000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x142530030
namespace f4m_142530030 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142530030(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142530030(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530030

// @f4 0x142530080
namespace f4m_142530080 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142530080(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142530080(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530080

// @f4 0x1425300d0
namespace f4m_1425300d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425300d0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425300d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425300d0

// @f4 0x142530120
namespace f4m_142530120 {
extern const unsigned char DAT_142c69048[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate // src: PDB 1.10.155

// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64>>::scalar deleting destructor // src: PDB 1.10.155
void* FUN_142530120(void* thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = DAT_142c69048;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_142530120

// @f4 0x142530170
namespace f4m_142530170 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142530170(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142530170(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530170

// @f4 0x1425301c0
namespace f4m_1425301c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425301c0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425301c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425301c0

// @f4 0x142530210
namespace f4m_142530210 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142530210(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142530210(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530210

// @f4 0x142530260
namespace f4m_142530260 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142530260(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142530260(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530260

// @f4 0x1425302b0
namespace f4m_1425302b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425302b0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425302b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425302b0

// @f4 0x142530300
namespace f4m_142530300 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAngleControllerLoadScrapper_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142530300

// @f4 0x142530350
namespace f4m_142530350 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentLargeDeltaLoadScrapper_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142530350

// @f4 0x1425303a0
namespace f4m_1425303a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425303a0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425303a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425303a0

// @f4 0x1425303f0
namespace f4m_1425303f0 {
extern const void* const DAT_143032658[];
void FUN_1424e6d00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentAngleControllerLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentAngleControllerLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143032658;
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1425303f0

// @f4 0x142530450
namespace f4m_142530450 {
extern const void* const DAT_1430326e8[];
void FUN_1424e6d00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentLargeDeltaLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentLargeDeltaLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_1430326e8;
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142530450

// @f4 0x1425304b0
namespace f4m_1425304b0 {
extern const void* const DAT_143032778[];
void FUN_1424e6d00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentTranslationControllerLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentTranslationControllerLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143032778;
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1425304b0

// @f4 0x142530510
namespace f4m_142530510 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_143032658[];
void FUN_141b0f450(void*, void*);
void FUN_1424e6cc0(Result1*);

Result1* FUN_142530510()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	if (r1)
	{
	FUN_1424e6cc0(r1);
	r1->pVtable = DAT_143032658;
	return r1;
	}
	return r1;
}
}   // namespace f4m_142530510

// @f4 0x142530580
namespace f4m_142530580 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1430326e8[];
void FUN_141b0f450(void*, void*);
void FUN_1424e6cc0(Result1*);

Result1* FUN_142530580()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	if (r1)
	{
	FUN_1424e6cc0(r1);
	r1->pVtable = DAT_1430326e8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_142530580

// @f4 0x1425305f0
namespace f4m_1425305f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_143032778[];
void FUN_141b0f450(void*, void*);
void FUN_1424e6cc0(Result1*);

Result1* FUN_1425305f0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	if (r1)
	{
	FUN_1424e6cc0(r1);
	r1->pVtable = DAT_143032778;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1425305f0

// @f4 0x142530660
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142530660 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142530660(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142530660
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142530680
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142530680 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142530680(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142530680
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425306a0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1425306a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_1425306a0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_1425306a0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425306c0
namespace f4m_1425306c0 {
// Reports the object's type tag.
char FUN_1425306c0()
{
    return 2;
}
}   // namespace f4m_1425306c0

// @f4 0x1425306d0
namespace f4m_1425306d0 {
// Virtual slot returning the handler's delta kind: a large-delta load scrapper.
unsigned char FUN_1425306d0()
{
    return 6;
}
}   // namespace f4m_1425306d0

// @f4 0x1425306e0
namespace f4m_1425306e0 {
// Virtual slot returning the handler's delta kind: a translation-controller load scrapper.
unsigned char FUN_1425306e0()
{
    return 9;
}
}   // namespace f4m_1425306e0

// @f4 0x1425306f0
namespace f4m_1425306f0 {
extern int DAT_1465949b0;
extern unsigned char DAT_1465949a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03070();

void* FUN_1425306f0()
{
    if ((DAT_1465949b0 & 1) == 0)
    {
        DAT_1465949b0 = DAT_1465949b0 | 1;
        FUN_141b41d40(DAT_1465949a8, "Angle Controller");
        FUN_142936bcc(FUN_142c03070);
    }
    return DAT_1465949a8;
}
}   // namespace f4m_1425306f0

// @f4 0x142530750
namespace f4m_142530750 {
extern int DAT_1465949c0;
extern unsigned char DAT_1465949b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03080();

void* FUN_142530750()
{
    if ((DAT_1465949c0 & 1) == 0)
    {
        DAT_1465949c0 = DAT_1465949c0 | 1;
        FUN_141b41d40(DAT_1465949b8, "Large Delta Idle");
        FUN_142936bcc(FUN_142c03080);
    }
    return DAT_1465949b8;
}
}   // namespace f4m_142530750

// @f4 0x1425307b0
namespace f4m_1425307b0 {
extern int DAT_1465949d0;
extern unsigned char DAT_1465949c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03090();

void* FUN_1425307b0()
{
    if ((DAT_1465949d0 & 1) == 0)
    {
        DAT_1465949d0 = DAT_1465949d0 | 1;
        FUN_141b41d40(DAT_1465949c8, "Translation Controller");
        FUN_142936bcc(FUN_142c03090);
    }
    return DAT_1465949c8;
}
}   // namespace f4m_1425307b0

// @f4 0x142530810
namespace f4m_142530810 {
// Virtual slot 3: the angle-controller load scrapper reports no extra value.
int FUN_142530810()
{
    return 0;
}
}   // namespace f4m_142530810

// @f4 0x142530820
namespace f4m_142530820 {
// Virtual slot 3: the large-delta load scrapper reports no extra value.
int FUN_142530820()
{
    return 0;
}
}   // namespace f4m_142530820

// @f4 0x142530830
namespace f4m_142530830 {
// Virtual slot 3: the translation-controller load scrapper reports no extra value.
int FUN_142530830()
{
    return 0;
}
}   // namespace f4m_142530830

// @f4 0x142530840
namespace f4m_142530840 {
// Does nothing (an empty override or callback).
void FUN_142530840()
{
}
}   // namespace f4m_142530840

// @f4 0x142530850
namespace f4m_142530850 {
class MovementHandlerAgentLargeDeltaLoadScrapper;

struct Source_142530850 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

// src: RTTI (slot 12 of the anonymous-namespace MovementHandlerAgentLargeDeltaLoadScrapper's vtable); the function's
// name is not known. Reads one value from the source it is given into a local and discards it.
void FUN_142530850(MovementHandlerAgentLargeDeltaLoadScrapper* object, Source_142530850* source)
{
    uint32_t value;
    source->Read(&value);
}
}   // namespace f4m_142530850

// @f4 0x142530870
namespace f4m_142530870 {
class MovementHandlerAgentTranslationControllerLoadScrapper;

struct Source_142530870 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void ReadValue(uint32_t* value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void ReadFlag(bool* value);
};

// src: RTTI (slot 12 of the anonymous-namespace MovementHandlerAgentTranslationControllerLoadScrapper's vtable); the
// function's name is not known. Reads a flag and a 32-bit value from the source and discards both.
void FUN_142530870(MovementHandlerAgentTranslationControllerLoadScrapper* object, Source_142530870* source)
{
    bool flag = false;
    source->ReadFlag(&flag);
    uint32_t value;
    source->ReadValue(&value);
}
}   // namespace f4m_142530870

// @f4 0x1425308d0
namespace f4m_1425308d0 {
extern int DAT_1465949b0;
extern unsigned char DAT_1465949a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03070();

void* FUN_1425308d0()
{
    if ((DAT_1465949b0 & 1) == 0)
    {
        DAT_1465949b0 = DAT_1465949b0 | 1;
        FUN_141b41d40(DAT_1465949a8, "Angle Controller");
        FUN_142936bcc(FUN_142c03070);
    }
    return DAT_1465949a8;
}
}   // namespace f4m_1425308d0

// @f4 0x142530930
namespace f4m_142530930 {
extern int DAT_1465949c0;
extern unsigned char DAT_1465949b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03080();

void* FUN_142530930()
{
    if ((DAT_1465949c0 & 1) == 0)
    {
        DAT_1465949c0 = DAT_1465949c0 | 1;
        FUN_141b41d40(DAT_1465949b8, "Large Delta Idle");
        FUN_142936bcc(FUN_142c03080);
    }
    return DAT_1465949b8;
}
}   // namespace f4m_142530930

// @f4 0x142530990
namespace f4m_142530990 {
extern int DAT_1465949d0;
extern unsigned char DAT_1465949c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03090();

void* FUN_142530990()
{
    if ((DAT_1465949d0 & 1) == 0)
    {
        DAT_1465949d0 = DAT_1465949d0 | 1;
        FUN_141b41d40(DAT_1465949c8, "Translation Controller");
        FUN_142936bcc(FUN_142c03090);
    }
    return DAT_1465949c8;
}
}   // namespace f4m_142530990

// @f4 0x1425309f0
namespace f4m_1425309f0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementAvoidBoxManager;
// The one MovementAvoidBoxManager.  src: reasoned (.data)
extern MovementAvoidBoxManager* DAT_145a6bda8;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the boxes moving actors avoid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementAvoidBoxManager : public BSTSingletonSDM<MovementAvoidBoxManager, &DAT_145a6bda8> {
public:
    MovementAvoidBoxManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray boxes;
};

// src: modding community (Buffout 4 PDB)
MovementAvoidBoxManager::MovementAvoidBoxManager()
{
}
}   // namespace f4m_1425309f0

// @f4 0x142530a40
namespace f4m_142530a40 {
extern void* DAT_145a6bda8;  // the current instance

void FUN_142530c50(void* object, uint32_t mode);
void FUN_142531840(void* member);

// Shuts the object down: FUN_142530c50 with mode 0, FUN_142531840 on the member at +0x10, then clears the instance
// pointer DAT_145a6bda8.
void FUN_142530a40(char* object)
{
    FUN_142530c50(object, 0);
    FUN_142531840(object + 0x10);
    DAT_145a6bda8 = 0;
}
}   // namespace f4m_142530a40

// @f4 0x142530a70
namespace f4m_142530a70 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Arg {
    uint8_t unk0[0x30];
    float f30;
    float f34;
    float f38;
};

struct Elem {
    uint32_t id;
    uint32_t unk0;
    uint8_t m_08[0x30];
    float f38;
    float f3c;
    float f40;
    uint32_t unk1;
    void* m_48;
};

struct ElemArray {
    Elem* data;
    uint32_t capacity;
    uint32_t unk;
    uint32_t size;
};

extern "C" {
    void __fastcall FUN_142488de0(void* dst, Arg* arg);
    void __fastcall FUN_142531a00(void* arr, Elem* e);
    void __fastcall FUN_1424891c0(void* p);
}

struct Obj {
    uint32_t unk0;
    BSSpinLock m_04;
    uint32_t unk1;
    ElemArray m_10;

    bool target(uint32_t id, Arg* arg, void* p4);
};

// src: PC_PDB_2019 0x142530a70
bool Obj::target(uint32_t id, Arg* arg, void* p4) {
    LockGuard guard(&m_04);
    ElemArray* ops = &m_10;
    int32_t idx = -1;
    for (uint32_t i = 0; i < ops->size && idx == -1; ++i) {
        if (ops->data[i].id == id) {
            idx = i;
        }
    }
    bool add = (idx == -1);
    if (add) {
        Elem e;
        e.id = id;
        FUN_142488de0(e.m_08, arg);
        e.f38 = arg->f30;
        e.f3c = arg->f34;
        e.f40 = arg->f38;
        e.m_48 = p4;
        FUN_142531a00(ops, &e);
        FUN_1424891c0(e.m_08);
    }
    return add;
}
}   // namespace f4m_142530a70

// @f4 0x142530b90
namespace f4m_142530b90 {
class MovementAvoidBoxOperation
{
public:
    uint32_t senderID;              // 0x00
    char pad04[0x50 - 4];
};

struct BSAutoLock_142530b90
{
    explicit BSAutoLock_142530b90(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock_142530b90() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count) throw();
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

class MovementAvoidBoxManager
{
public:
    bool RemoveOperation(uint32_t aiSenderID);

    char pad00[4];
    BSSpinLock PendingOperationsLock;       // 0x04
    char padC[4];
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;   // 0x10 (data, capacity), size at 0x20
};

// src: PC_PDB_2019 0x142530b90
bool MovementAvoidBoxManager::RemoveOperation(uint32_t aiSenderID)
{
    BSAutoLock_142530b90 lock(&PendingOperationsLock);
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>& ops = PendingOperationsA;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < ops.size; ++i)
    {
        if (found != 0xffffffff)
            break;
        if (ops[i].senderID == aiSenderID)
            found = i;
    }
    bool result = found != 0xffffffff;
    if (result)
        ops.Remove(found, 1);
    return result;
}
}   // namespace f4m_142530b90
