// src/f4staging/f4blk_140790000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140790460
namespace f4m_140790460 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSPathingLocation {
public:
    // src: PC_PDB_2019
    BSPathingLocation(const BSPathingLocation& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 0x140790460
template <>
uint32_t BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::Add(const BSPathingLocation& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingLocation));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSPathingLocation*>(data) + index) BSPathingLocation(value);
    }
    return index;
}
}   // namespace f4m_140790460

// @f4 0x1407907b0
namespace f4m_1407907b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class BSNavmeshInfo;
class BSPathingCell;
class IMovementParameters;
class BSPathingAvoidNodeArray;
class BSPathingStart;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

struct BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct __declspec(novtable) BSPathingRequest {
    virtual ~BSPathingRequest();
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest;
extern void FUN_14077b570(PathingRequest*);

class __declspec(novtable) PathingRequest : public BSPathingRequest {
protected:
    PathingRequest() { FUN_14077b570(this); }
    ~PathingRequest();
};


extern void FUN_141b10fd0(BSTArrayHeapAllocator&);
extern void FUN_141b10d00(BSTArrayBase&);

template<> class BSTArray<BSPathingLocation, BSTArrayHeapAllocator> {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        FUN_141b10fd0(allocator);
        FUN_141b10d00(elements);
    }
    ~BSTArray();
};

class PathingRequestClosestGoal : public PathingRequest {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual ~PathingRequestClosestGoal();
    PathingRequestClosestGoal()
    {
        uiClosestGoal = ~0u;
    }
private:
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> Goals;
    unsigned uiClosestGoal;
};

template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1407907b0
BSPathingRequest* BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::Create() const
{
    return new PathingRequestClosestGoal;
}
}   // namespace f4m_1407907b0

// @f4 0x140790930
namespace f4m_140790930 {
// src: PC_PDB_2019 0x140790930
// bool BSTArray<BSPathingSolution,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class BSPathingSolution
{
public:
	BSPathingSolution();

private:
	unsigned char m_storage[176];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* scrapPool;
	void* data;
	unsigned int capacity;
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool FUN_140790930(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		BSTArrayAllocatorFunctor<A> functor(this);
		bool reserved;
		reserved = FUN_141b10d50(base, functor, requested, sizeof(T));
		if (reserved && initialSize != 0)
		{
			T* items = reinterpret_cast<T*>(data);
			for (unsigned int i = 0; i < initialSize; ++i)
			{
				new (items + i) T();
			}
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<BSPathingSolution, BSScrapArrayAllocator>::FUN_140790930(unsigned int, unsigned int);
}   // namespace f4m_140790930
