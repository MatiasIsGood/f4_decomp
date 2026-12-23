// src/f4staging/f4blk_140790000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14079b010
namespace f4m_14079b010 {
// Constructs a run of 0x38-byte elements of a small array (inline or heap storage) in place, each from the same two
// arguments.

struct Element38
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
};

void FUN_1424fb780(Element38* a_element, void* a_first, void* a_second);  // element constructor

struct SmallElementArray
{
	Element38* data() { return (capacity & 0x80000000) ? reinterpret_cast<Element38*>(&heapData) : heapData; }

	void FUN_14079b010(uint32_t a_index, uint32_t a_count, void* a_first, void* a_second);

	uint32_t capacity;     // 00 (top bit: stored inline)
	uint32_t unk04;        // 04
	Element38* heapData;   // 08
};

void SmallElementArray::FUN_14079b010(uint32_t a_index, uint32_t a_count, void* a_first, void* a_second)
{
	Element38* element = &data()[a_index];
	for (uint32_t i = 0; i < a_count; ++i) {
		if (element)
			FUN_1424fb780(element, a_first, a_second);
		++element;
	}
}
}   // namespace f4m_14079b010

// @f4 0x14079b090
namespace f4m_14079b090 {
class PathingRequestFlee;
class PathBuilderFlee
{
public:
    class PathBuilderFleePath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14079b090

// @f4 0x14079b1e0
namespace f4m_14079b1e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14079b1e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_14079b1e0

// @f4 0x14079b230
namespace f4m_14079b230 {
extern "C" void FUN_14079af50(void* self, float* value);

extern "C" void FUN_14079b230(void* self, float* value)
{
    float v[3];
    v[0] = value[0];
    v[1] = value[1];
    v[2] = value[2];
    FUN_14079af50(reinterpret_cast<uint8_t*>(self) + 8, v);
}
}   // namespace f4m_14079b230

// @f4 0x14079b270
namespace f4m_14079b270 {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	void* vtable;
	long uiRefCount;
};

struct BSPathingRequest : BSIntrusiveRefCounted
{
};

struct PathingRequestFlee : BSPathingRequest
{
};

// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BSPathingRequest
{
	BSPathingRequest* pPtr;
};

// BSTSmartPointer<PathingRequestFlee,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_PathingRequestFlee
{
	PathingRequestFlee* pPtr;
};

// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BSPathingSolution
{
	void* pPtr;
};

struct BSPathingSolution
{
	long uiRefCount;
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

unsigned int FUN_140792010(); // PathingRequestFlee::GetClassType  // src: PDB 1.10.155
bool FUN_14079a350(BSTSmartPointer_PathingRequestFlee* aspRequest, BSTSmartPointer_BSPathingSolution* aspRetSolution); // PathBuilderFlee::BuildFleePath  // src: PDB 1.10.155
void FUN_141b0f2e0(void* apManager, void* apMemory, unsigned int abAlignment); // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(void* apManager, unsigned int* apFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_14249c4f0(void* apThis); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

// AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>::BuildPath  // src: PDB 1.10.155
bool FUN_14079b270(void* apThis, BSTSmartPointer_BSPathingRequest* aspRequest, BSTSmartPointer_BSPathingSolution* aspRetSolution)
{
	bool bResult;
	BSPathingRequest* pRequest = aspRequest->pPtr;
	if (pRequest != 0)
	{
		unsigned int uType = ((unsigned int (__fastcall*)(BSPathingRequest*))(*(void***)pRequest)[1])(pRequest);
		if (uType == FUN_140792010())
		{
			BSTSmartPointer_PathingRequestFlee spReq;
			PathingRequestFlee* pReq = (PathingRequestFlee*)aspRequest->pPtr;
			spReq.pPtr = pReq;
			if (pReq != 0)
			{
				_InterlockedIncrement(&pReq->uiRefCount);
			}
			bResult = FUN_14079a350(&spReq, aspRetSolution);
			PathingRequestFlee* pLocal = spReq.pPtr;
			if (pLocal != 0)
			{
				if (_InterlockedDecrement(&pLocal->uiRefCount) == 0)
				{
					((void (__fastcall*)(PathingRequestFlee*, __int64))(*(void***)pLocal)[0])(pLocal, 1);
				}
			}
			goto release_solution;
		}
	}
	bResult = false;

release_solution:
	{
		BSPathingSolution* pSolution = (BSPathingSolution*)aspRetSolution->pPtr;
		if (pSolution != 0)
		{
			if (_InterlockedDecrement(&pSolution->uiRefCount) == 0)
			{
				FUN_14249c4f0(pSolution);
				if (DAT_1438cce00 != 2)
				{
					FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
				}
				FUN_141b0f2e0(DAT_1438cc980, pSolution, 0);
			}
		}
	}
	return bResult;
}
}   // namespace f4m_14079b270

// @f4 0x14079b400
namespace f4m_14079b400 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14079b400(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14079b400

// @f4 0x14079b450
namespace f4m_14079b450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14079b450(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14079b450

// @f4 0x14079b4b0
namespace f4m_14079b4b0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14079b4b0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14079b4b0

// @f4 0x14079b4e0
namespace f4m_14079b4e0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14079b4e0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14079b4e0
