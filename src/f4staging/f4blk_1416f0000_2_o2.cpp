// src/f4staging/f4blk_1416f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x1416f2020
namespace f4m_1416f2020 {
// Declarations for the creator base and the heap used by the sized release path.
class AnimationSpeedContour;

template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, int flags);

// Scalar deleting destructor: runs the base destructor and releases the block when bit 0 is set.
void* FUN_1416f2020(IBSTCreator<AnimationSpeedContour>* self, unsigned char freeStorage) {
    self->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (freeStorage & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1416f2020

// @f4 0x1416f2070
namespace f4m_1416f2070 {
class AnimationSpeedContour;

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
//   AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* AutoRegisterCreator_IndividualClipAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* object, uint32_t flags)
{
    object->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416f2070

// @f4 0x1416f20c0
namespace f4m_1416f20c0 {
class AnimationSpeedContour;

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
//   AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* AutoRegisterCreator_SpeedSampledAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f20c0

// @f4 0x1416f2110
namespace f4m_1416f2110 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class AnimationSpeedContour;

// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1416f2110(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::FUN_1416f2110(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416f2110

// @f4 0x1416f2160
namespace f4m_1416f2160 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class AnimationSpeedContour;

// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1416f2160(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::FUN_1416f2160(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416f2160

// @f4 0x1416f21b0
namespace f4m_1416f21b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class AnimationSpeedContour;

// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1416f21b0(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::FUN_1416f21b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416f21b0

// @f4 0x1416f2200
namespace f4m_1416f2200 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142dc15d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct IBSTCreatorAnimationSpeedContour {
    void* vtable;
};

// Stores the creator's vtable, then frees the object when the low flag bit is set.
void* FUN_1416f2200(IBSTCreatorAnimationSpeedContour* object, uint32_t flags)
{
    object->vtable = &DAT_142dc15d8;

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
}   // namespace f4m_1416f2200

// @f4 0x1416f2250
namespace f4m_1416f2250 {
class AnimationSpeedContour;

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
//   BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* BSTDerivedCreator_IndividualClipAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f2250

// @f4 0x1416f22a0
namespace f4m_1416f22a0 {
class AnimationSpeedContour;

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
//   BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* BSTDerivedCreator_SpeedSampledAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f22a0

// @f4 0x1416f22f0
namespace f4m_1416f22f0 {
class AnimationSpeedContour;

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

// src: RTTI (IBSTCreator<AnimationSpeedContour> vtable slot 0, the scalar deleting destructor)
IBSTCreator<AnimationSpeedContour>* IBSTCreator_AnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f22f0

// @f4 0x1416f2340
namespace f4m_1416f2340 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	Member58 k58;
};
extern void* DAT_142dc1500[];
void FUN_1416f1d50(void* apThis);
void FUN_1416eb590(Object* apThis);

Object* FUN_1416f2340(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142dc1500;
	FUN_1416f1d50(&apThis->k58);
	FUN_1416eb590(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1416f2340

// @f4 0x1416f23b0
namespace f4m_1416f23b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1416f23b0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416f23b0

// @f4 0x1416f2430
namespace f4m_1416f2430 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class AnimationContourBase_FUN_1416eb590 {
public:
    virtual ~AnimationContourBase_FUN_1416eb590() throw();

private:
    char reserved[0x60];
};

class BSFixedString_FUN_141b41e60 {
public:
    ~BSFixedString_FUN_141b41e60() throw();

private:
    const char* value;
};

// src: RTTI
class IndividualClipAnimationSpeedContour : public AnimationContourBase_FUN_1416eb590 {
public:
    virtual ~IndividualClipAnimationSpeedContour() throw() {}

    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

    void* FUN_1416f2430(unsigned int flags);

private:
    BSFixedString_FUN_141b41e60 clipName;
};

void* IndividualClipAnimationSpeedContour::FUN_1416f2430(unsigned int flags) {
    this->IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_1416f2430

// @f4 0x1416f24a0
namespace f4m_1416f24a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416ef4f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416f24a0(void* apArg1, int apArg2)
{
    FUN_1416ef4f0(apArg1, apArg2);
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
}   // namespace f4m_1416f24a0

// @f4 0x1416f2500
namespace f4m_1416f2500 {
// BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed {
    BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::Add(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed*>(data)[index]) BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed(item);
    }
    return index;
}
}   // namespace f4m_1416f2500

// @f4 0x1416f2570
namespace f4m_1416f2570 {
// AnimationSpeedInformationTypes::RequestedSpeed
struct AnimationSpeedInformationTypes_RequestedSpeed {
    AnimationSpeedInformationTypes_RequestedSpeed(const AnimationSpeedInformationTypes_RequestedSpeed& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>
struct AnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const AnimationSpeedInformationTypes_RequestedSpeed& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t AnimationSpeedInformationTypes_RequestedSpeedArrayScrap::Add(const AnimationSpeedInformationTypes_RequestedSpeed& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AnimationSpeedInformationTypes_RequestedSpeed));
    if (index != (uint32_t)-1) {
        new (&static_cast<AnimationSpeedInformationTypes_RequestedSpeed*>(data)[index]) AnimationSpeedInformationTypes_RequestedSpeed(item);
    }
    return index;
}
}   // namespace f4m_1416f2570

// @f4 0x1416f25d0
namespace f4m_1416f25d0 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace f4m_1416f25d0

// @f4 0x1416f2610
namespace f4m_1416f2610 {
struct AnimationSpeedInformationTypes_RequestedSpeed;  // AnimationSpeedInformationTypes::RequestedSpeed
class ScrapHeap;

// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>
struct AnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AnimationSpeedInformationTypes_RequestedSpeedArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
}
}   // namespace f4m_1416f2610

// @f4 0x1416f2660
namespace f4m_1416f2660 {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>

// BSTArray<BSTTuple<float,float>, BSTArrayHeapAllocator>
struct BSTTupleFloatFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416f2660

// @f4 0x1416f2690
namespace f4m_1416f2690 {
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1416f2690(int64_t *argument1,char argument2)

{
  int64_t *value1;
  uint64_t value2;
  
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        if (*value1 != 0) {
          FUN_141b111f0((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        FUN_141b10fc0((uint64_t)(value1 + 2));
        FUN_141b11250((uint64_t)(value1));
        value1 = value1 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1416f2690

// @f4 0x1416f2720
namespace f4m_1416f2720 {
struct NiPoint2;  // NiPoint2

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint2Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416f2720

// @f4 0x1416f2760
namespace f4m_1416f2760 {
void FUN_1416eb4d0(void* item);

struct Owner_1416f2760
{
    uint64_t* items;
};

void FUN_1416f2760(Owner_1416f2760* owner, uint32_t start, uint32_t count)
{
    uint8_t* item = (uint8_t*)&owner->items[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            FUN_1416eb4d0(item + 4);
        item += 8;
    }
}
}   // namespace f4m_1416f2760

// @f4 0x1416f27b0
namespace f4m_1416f27b0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1416f27b0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1416f27b0

// @f4 0x1416f2800
namespace f4m_1416f2800 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1416f2800 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1416f2800() throw() {}
};

class AnimationSpeedContour;

class AnimationSpeedContour_FUN_1416eb510
{
public:
    AnimationSpeedContour_FUN_1416eb510() throw();
    virtual void Dummy0();

    char pad08[0x58 - 8];
};

// src: RTTI (class name)
class CollectionAnimationSpeedContour : public AnimationSpeedContour_FUN_1416eb510
{
public:
    CollectionAnimationSpeedContour() throw() : flag(0) {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy0();

    BSTArray_1416f2800<void*> contours;     // 0x58
    char flag;                      // 0x70
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_1416f2800();
};

template <>
AnimationSpeedContour* BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::FUN_1416f2800()
{
    return (AnimationSpeedContour*)new CollectionAnimationSpeedContour();
}
}   // namespace f4m_1416f2800

// @f4 0x1416f2890
namespace f4m_1416f2890 {
// vtable of IndividualClipAnimationSpeedContour (src: RTTI)
extern const void* const DAT_142dc1490[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern float DAT_145c08da0[3];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned);
void FUN_1416eb510(void* contour);
void FUN_141b41ca0(void* member);

struct IndividualClipAnimationSpeedContour {
    const void* const* vtable;
    uint8_t baseData[0x50];
    float offset[3];
    uint32_t unknown64;
    uint8_t member68[8];
    uint32_t unknown70;
};

// src: RTTI (BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>: creates one contour)
IndividualClipAnimationSpeedContour* CreateIndividualClipAnimationSpeedContour()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    IndividualClipAnimationSpeedContour* contour = static_cast<IndividualClipAnimationSpeedContour*>(
        FUN_141b0efd0(DAT_1438cc980, sizeof(IndividualClipAnimationSpeedContour), 0, false));
    if (contour) {
        FUN_1416eb510(contour);
        contour->vtable = DAT_142dc1490;
        contour->offset[0] = DAT_145c08da0[0];
        contour->offset[1] = DAT_145c08da0[1];
        contour->offset[2] = DAT_145c08da0[2];
        FUN_141b41ca0(contour->member68);
        contour->unknown70 = 0;
        return contour;
    }
    return 0;
}
}   // namespace f4m_1416f2890

// @f4 0x1416f2930
namespace f4m_1416f2930 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-ins for the BSTArray constructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

struct Member_FUN_141897ad0
{
    Member_FUN_141897ad0() throw();
    char data[0x30];
};

// Stand-in for AnimationSpeedContour (src: RTTI); its constructor is FUN_1416eb510.
class AnimationSpeedContour_FUN_1416eb510
{
public:
    AnimationSpeedContour_FUN_1416eb510() throw();
    virtual ~AnimationSpeedContour_FUN_1416eb510();

    char pad08[0x58 - 0x8];
};

class AnimationSpeedContour
{
};

// src: RTTI (class name)
class Array_1416f2930 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00 {};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour_FUN_1416eb510
{
public:
    SpeedSampledAnimationSpeedContour() throw() { flag = true; }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual ~SpeedSampledAnimationSpeedContour();

    Member_FUN_141897ad0 member;                    // 0x58
    Array_1416f2930 items;
    
    bool flag;                                      // 0xa0
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_1416f2930();
};

template <>
AnimationSpeedContour* BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::FUN_1416f2930()
{
    return (AnimationSpeedContour*)new SpeedSampledAnimationSpeedContour();
}
}   // namespace f4m_1416f2930

// @f4 0x1416f29d0
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
namespace f4m_1416f29d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
};
#endif

void FUN_1416f29d0(void*, AnimationSpeedContour* product)
{
    delete product;
}
}   // namespace f4m_1416f29d0
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f29f0
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
namespace f4m_1416f29f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
};
#endif

void FUN_1416f29f0(void*, AnimationSpeedContour* product)
{
    delete product;
}
}   // namespace f4m_1416f29f0
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f2a10
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
namespace f4m_1416f2a10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
};
#endif

void FUN_1416f2a10(void*, AnimationSpeedContour* product)
{
    delete product;
}
}   // namespace f4m_1416f2a10
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f2a30
namespace f4m_1416f2a30 {
// Does nothing (an empty override or callback).
void FUN_1416f2a30()
{
}
}   // namespace f4m_1416f2a30

// @f4 0x1416f2a40
namespace f4m_1416f2a40 {
void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);

struct Entry32_1416f2a40
{
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

struct EntryOwner_1416f2a40
{
    Entry32_1416f2a40* entries;
};

void FUN_1416f2a40(EntryOwner_1416f2a40* owner, uint32_t index, uint32_t count)
{
    Entry32_1416f2a40* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry->allocator.data != nullptr)
        {
            entry->allocator.Deallocate();
            entry->unk10 = 0;
        }
        FUN_141b10fc0(&entry->unk10);
        FUN_141b11250(&entry->allocator);
        ++entry;
    }
}
}   // namespace f4m_1416f2a40

// @f4 0x1416f2aa0
namespace f4m_1416f2aa0 {
// Does nothing (an empty override or callback).
void FUN_1416f2aa0()
{
}
}   // namespace f4m_1416f2aa0

// @f4 0x1416f2ab0
namespace f4m_1416f2ab0 {
__int64 FUN_1416f2ab0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1416f2ab0

// @f4 0x1416f2ac0
namespace f4m_1416f2ac0 {
__int64 FUN_1416f2ac0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1416f2ac0

// @f4 0x1416f2ad0
namespace f4m_1416f2ad0 {
uint64_t FUN_1416f2ad0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}
}   // namespace f4m_1416f2ad0

// @f4 0x1416f2ae0
namespace f4m_1416f2ae0 {
uint64_t FUN_1416f2ae0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}
}   // namespace f4m_1416f2ae0

// @f4 0x1416f2af0
namespace f4m_1416f2af0 {
// src: reasoned (an array of pointers: data at 0x00, size at 0x10)
struct PointerArray_1416f2af0
{
    void** FUN_1416f2af0() const;

    void**   data; // 0x00
    uint64_t unk08;
    uint32_t size; // 0x10
};

// back(): the address of the last element.
void** PointerArray_1416f2af0::FUN_1416f2af0() const
{
    return &data[size - 1];
}
}   // namespace f4m_1416f2af0

// @f4 0x1416f2b00
namespace f4m_1416f2b00 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorAnimationSpeedContourEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<AnimationSpeedContour>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorAnimationSpeedContourEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* GetNewEntry(BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorAnimationSpeedContourEntry* BSFixedStringIBSTCreatorAnimationSpeedContourEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entries)
{
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1416f2b00

// @f4 0x1416f2ba0
namespace f4m_1416f2ba0 {
struct Pair_1416f2ba0
{
    Pair_1416f2ba0(const Pair_1416f2ba0& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct PairArray_1416f2ba0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

// BSTArrayBase insert of uninitialised items (not declared in BSTArray.h yet).
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts a copy of the value at the index; true on success.
bool FUN_1416f2ba0(PairArray_1416f2ba0* array, uint32_t index, const Pair_1416f2ba0* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = FUN_141b10e10(&array->base, functor, array->data, array->capacity, index, sizeof(Pair_1416f2ba0));
    if (inserted)
        new (&((Pair_1416f2ba0*)array->data)[index]) Pair_1416f2ba0(*value);
    return inserted;
}
}   // namespace f4m_1416f2ba0

// @f4 0x1416f2c20
namespace f4m_1416f2c20 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t FUN_1416f2c20(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_1416f2c20

// @f4 0x1416f2c70
namespace f4m_1416f2c70 {
void FUN_1416f2ef0(uint64_t* next, uint64_t value, uint64_t* count);

bool FUN_1416f2c70(uint64_t* object, uint64_t source, uint64_t count)
{
    FUN_1416f2ef0(object + 1, source, &count);
    return true;
}
}   // namespace f4m_1416f2c70

// @f4 0x1416f2c90
namespace f4m_1416f2c90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint64_t unk10;
    HashEntry buffer[32];
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1416f2da0(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void FUN_1416f2c90(HashTable* table)
{
    uint32_t oldCapacity = table->capacity;
    HashEntry* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 32;
    HashEntry* entries = table->buffer;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;
    if (entries && newCapacity) {
        for (uint32_t i = newCapacity; i; --i) {
            entries->next = 0;
            ++entries;
        }
    }
    if (oldEntries) {
        HashEntry* entry = oldEntries;
        uint32_t i = oldCapacity;
        while (i) {
            --i;
            if (entry->next) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1416f2da0(table, table->entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_1416f2c90

// @f4 0x1416f2d50
namespace f4m_1416f2d50 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace f4m_1416f2d50

// @f4 0x1416f2da0
namespace f4m_1416f2da0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1416f2b00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1416f2da0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1416f2b00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1416f2da0

// @f4 0x1416f2ef0
namespace f4m_1416f2ef0 {
// Engine helpers, bound by address.
extern void FUN_141b10830(void* result, void* key, bool flag);
extern bool FUN_1416f1660(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void FUN_1416f2c90(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void FUN_1416f2ef0(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    FUN_141b10830(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!FUN_1416f1660(self, self->list, value, arg2, arg3, &out))
        FUN_1416f2c90(self);
}
}   // namespace f4m_1416f2ef0

// @f4 0x1416f2f80
namespace f4m_1416f2f80 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1416f2f80 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1416f2f80(PointerArray_1416f2f80* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1416f2f80
