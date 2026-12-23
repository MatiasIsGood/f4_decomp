// src/f4staging/f4blk_140370000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140374040
namespace f4m_140374040 {
class TESForm;
class BGSGodRays;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSGodRays, 157>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(157, this);
}
}   // namespace f4m_140374040

// @f4 0x140374120
namespace f4m_140374120 {
class TESForm;
class BGSGodRays;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory()
{
    FUN_140151c30(157);
    FUN_140151af0(this);
}
}   // namespace f4m_140374120

// @f4 0x140374180
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140374180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSGodRays;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSGodRays, 157>* FUN_140374180(ConcreteFormFactory<BGSGodRays, 157>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140374180
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403741f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403741f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSGodRays;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSGodRays, 157>* FUN_1403741f0(ConcreteFormFactory<BGSGodRays, 157>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403741f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140374260
namespace f4m_140374260 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c82c98[];
void FUN_1403742d0(void* ptr);
void FUN_140152030(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140374260(void** self, uint32_t flags) {
    self[0] = DAT_142c82c98;
    FUN_1403742d0(reinterpret_cast<uint8_t*>(self) + 32);
    FUN_140152030(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140374260

// @f4 0x1403742d0
namespace f4m_1403742d0 {
extern "C" __declspec(dllimport) int memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct NiColor
{
    float r, g, b;
};

class BGSGodRays
{
public:
    struct GodRaysData
    {
        NiColor ColorAir;       // 0x00
        NiColor ColorBack;      // 0x0c
        NiColor ColorFwd;       // 0x18
        float Intensity;        // 0x24
        float ScatterAir;       // 0x28
        float ScatterBack;      // 0x2c
        float ScatterFwd;       // 0x30
        float PhaseBack;        // 0x34
        float PhaseFwd;         // 0x38

        void Clear();
    };
};

// src: PC_PDB_2019 0x1403742d0
void BGSGodRays::GodRaysData::Clear()
{
    GodRaysData defaults;
    defaults.ColorAir.r = 0.18f;
    defaults.ColorAir.g = 0.46f;
    defaults.ColorAir.b = 1.0f;
    defaults.ColorBack.r = 1.0f;
    defaults.ColorBack.g = 1.0f;
    defaults.ColorBack.b = 1.0f;
    defaults.ColorFwd.r = 1.0f;
    defaults.ColorFwd.g = 0.5f;
    defaults.ColorFwd.b = 0.25f;
    defaults.Intensity = 1.0f;
    defaults.ScatterAir = 3.0f;
    defaults.ScatterBack = 2.0f;
    defaults.ScatterFwd = 4.0f;
    defaults.PhaseBack = 0.0f;
    defaults.PhaseFwd = 0.75f;
    memcpy_s(this, sizeof(GodRaysData), &defaults, sizeof(GodRaysData));
}
}   // namespace f4m_1403742d0

// @f4 0x140374390
namespace f4m_140374390 {
struct MemoryManager;
struct BGSGodRays;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSGodRays* FUN_140373960(void* storage);

struct GodRaysFactory
{
    BGSGodRays* FUN_140374390() const;
};

BGSGodRays* GodRaysFactory::FUN_140374390() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t godRaysSize = 0x60;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, godRaysSize, 0, false);
    return storage ? FUN_140373960(storage) : 0;
}
}   // namespace f4m_140374390

// @f4 0x1403743e0
namespace f4m_1403743e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSGodRays factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSGodRaysFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x9d);
}
}   // namespace f4m_1403743e0

// @f4 0x1403743f0
namespace f4m_1403743f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403743f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403743f0

// @f4 0x140374400
namespace f4m_140374400 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSGodRays factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSGodRaysFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_140374400

// @f4 0x140374410
namespace f4m_140374410 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140374410(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140374410

// @f4 0x140374420
namespace f4m_140374420 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSGodRays factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_140374420(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(125);
}
}   // namespace f4m_140374420

// @f4 0x140374430
namespace f4m_140374430 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140374430(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140374430

// @f4 0x140374450
namespace f4m_140374450 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140374450(void **item);
};

bool HolderStub::FUN_140374450(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140374450

// @f4 0x140374490
namespace f4m_140374490 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140374490(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140374490

// @f4 0x1403744a0
namespace f4m_1403744a0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403744a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403744a0

// @f4 0x1403744f0
namespace f4m_1403744f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1403744f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403744f0

// @f4 0x140374560
namespace f4m_140374560 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140374560(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140374560

// @f4 0x1403745c0
namespace f4m_1403745c0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1403745c0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1403745c0

// @f4 0x140374600
namespace f4m_140374600 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436e8b40;
extern uint32_t DAT_1436e8b44;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// The large references of a world space, by cell and by reference.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class BGSLargeRefData {
public:
    BGSLargeRefData();

    BSTHashMap<&DAT_1436e8b40> cellRefs;
    BSTHashMap<&DAT_1436e8b44> refCells;
};

// src: modding community (Buffout 4 PDB)
BGSLargeRefData::BGSLargeRefData()
{
}
}   // namespace f4m_140374600

// @f4 0x140374640
namespace f4m_140374640 {
struct Object;

struct Member8_Object
{
	char data[0x30];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member38_Object k38;
};

void FUN_140374cc0();
void FUN_140377250(void*);
void FUN_140377190(void*);

void FUN_140374640(Object* apThis)
{
	FUN_140374cc0();
	FUN_140377250(&apThis->k38);
	FUN_140377190(&apThis->k8);
}
}   // namespace f4m_140374640

// @f4 0x140374be0
namespace f4m_140374be0 {
class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray;

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
	uint32_t uiValue;
};

class BGSLargeRefData
{
public:
	struct REF_CELL_DATA
	{
		uint32_t uiRefID;
		uint32_t uiCellID;
	};

	typedef BSTArray<REF_CELL_DATA, BSTArrayHeapAllocator> RefCellArray;

	struct OverlapEntry
	{
		uint32_t uiKey;
		RefCellArray* pValue;
		OverlapEntry* pNext;
	};

	struct OverlapMap
	{
		struct iterator
		{
			iterator(OverlapEntry* apEntry, OverlapEntry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

			iterator& operator++()
			{
				do
				{
					++pEntry;
				} while (pEntry < pEnd && !pEntry->pNext);
				return *this;
			}

			bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
			OverlapEntry* operator->() const { return pEntry; }

			OverlapEntry* pEntry;
			OverlapEntry* pEnd;
		};

		iterator begin()
		{
			OverlapEntry* pentry = 0;
			OverlapEntry* plast = 0;
			if (pEntries)
			{
				pentry = pEntries;
				plast = pEntries + uiCapacity;
				bool bFound = false;
				while (!bFound && pentry < plast)
				{
					if (pentry->pNext)
						bFound = true;
					else
						++pentry;
				}
			}
			return iterator(pentry, plast);
		}

		iterator end()
		{
			OverlapEntry* plast = 0;
			if (pEntries)
				plast = pEntries + uiCapacity;
			return iterator(plast, plast);
		}

		template <class F>
		void ForEach(F& arFunc)
		{
			
		}

		uint32_t uiPad00;
		uint32_t uiSize;
		uint32_t uiFree;
		uint32_t uiCapacity;
		uint64_t unk10;
		const OverlapEntry* pSentinel;
		uint64_t unk20;
		OverlapEntry* pEntries;
	};

	void RemoveOverlapDataForRef(unsigned int auiRefID);

	OverlapMap CellOverlappingRefMap;
	OverlapMap CellPromoteTaskMap;
};

class OverlapRefDataRemoverFunc
{
public:
	OverlapRefDataRemoverFunc(unsigned int auiRefID) : uiRefID(auiRefID) {}

	BSContainer::ForEachResult operator()(BGSLargeRefData::RefCellArray* apArray);

	unsigned int uiRefID;
};

// src: PC_PDB_2019 0x140374be0
void BGSLargeRefData::RemoveOverlapDataForRef(unsigned int auiRefID)
{
	SavedContext ksaved = { DAT_146a8c9c0 };
	DAT_146a8c9c0 = 0x68;
	OverlapRefDataRemoverFunc refremover(auiRefID);
	OverlapMap::iterator it = CellOverlappingRefMap.begin();
	OverlapMap::iterator itEnd = CellOverlappingRefMap.end();
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	while (it != itEnd && eResult == BSContainer::kContinue)
	{
		eResult = refremover(it->pValue);
		++it;
	}
	DAT_146a8c9c0 = ksaved.uiValue;
}
}   // namespace f4m_140374be0

// @f4 0x140374cc0
#pragma push_macro("MemoryManager_140374cc0")
namespace f4m_140374cc0 {
// addr: 0x140374cc0
// src: PC_PDB_2019 0x140374cc0
// src: public symbol name BGSLargeRefData::ClearAllOverlapData

#define MemoryManager_140374cc0 MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140374cc0 {
public:
    explicit ScopedMemoryContext_140374cc0(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_140374cc0() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_140374cc0 {
public:
    static MemoryManager_140374cc0& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_140374cc0*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

    static void Free(void* apMemory) { GetSingleton().Deallocate(apMemory, false); }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

void FUN_141b111f0(void* apAllocator) throw();   // BSTArrayHeapAllocator::Deallocate
void FUN_141b10fc0(void* apBase) throw();        // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(void* apAllocator) throw();   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

// An array of overlapping references: heap allocator followed by the array base.
struct OverlapArray_140374cc0 {
    ~OverlapArray_140374cc0() {
        if (pBuffer) {
            FUN_141b111f0(this);
            uiSize = 0;
        }
        FUN_141b10fc0(&uiSize);
        FUN_141b11250(this);
    }

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
    uint32_t uiPad14;
};

// One slot of the overlap map.
struct OverlapEntry_140374cc0 {
    uint32_t key;
    OverlapArray_140374cc0* value;
    OverlapEntry_140374cc0* pNext;
};

class BGSLargeRefData_140374cc0 {
public:
    void FUN_140374cc0();

    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    OverlapEntry_140374cc0* pSentinel;
    void* pAllocator;
    OverlapEntry_140374cc0* pTable;
};

void BGSLargeRefData_140374cc0::FUN_140374cc0() {
    ScopedMemoryContext_140374cc0 memoryContext(0x68);
    if (pTable) {
        OverlapEntry_140374cc0* pEntry = pTable;
        uint32_t uiCount = uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                OverlapArray_140374cc0* pArray = pEntry->value;
                if (pArray) {
                    pArray->~OverlapArray_140374cc0();
                    MemoryManager_140374cc0::Free(pArray);
                }
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace f4m_140374cc0
#pragma pop_macro("MemoryManager_140374cc0")

// @f4 0x140374de0
namespace f4m_140374de0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// A cell of the exterior grid.
struct TESObjectCELL
{
    void FUN_1403b1080(int16_t* cellX, int16_t* cellY);
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// An array of cells built on the stack: constructed and destroyed explicitly.
struct CellArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

// Placement data embedded in a reference; its home cell follows from it.
struct PositionData
{
    float x;
    float y;
    float z;
};

uint32_t FUN_140493d80(PositionData* position);

struct WorldReference
{
    bool FUN_140374f70();
    bool IsDeleted() const { return (flags >> 5) & 1; }
    void FUN_140410d00(CellArray* cells);

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint32_t formID;
    uint8_t unknown18[0xa0];
    TESObjectCELL* parentCell;
    uint8_t unknownC0[0x10];
    PositionData position;
};

inline uint32_t PackCellCoordinates(int16_t cellX, int16_t cellY)
{
    return (cellX << 16) | static_cast<uint16_t>(cellY);
}

void FUN_1403749a0(void* occupancyMap, uint32_t formID, uint32_t homeCell, uint32_t cell);

// Records, for every cell the reference spans, that the reference from its home cell occupies it.
void FUN_140374de0(void* occupancyMap, WorldReference* reference)
{
    AllocationContextScope scope;
    scope.Enter(0x68);
    if (reference && reference->FUN_140374f70() && !reference->IsDeleted())
    {
        CellArray cells;
        cells.Construct();
        reference->FUN_140410d00(&cells);
        uint32_t count = cells.base.size;
        if (count)
        {
            uint32_t formID = reference->formID;
            uint32_t homeCell;
            int16_t cellX;
            int16_t cellY;
            if (reference->parentCell)
            {
                reference->parentCell->FUN_1403b1080(&cellX, &cellY);
                homeCell = PackCellCoordinates(cellX, cellY);
            }
            else
            {
                homeCell = FUN_140493d80(&reference->position);
            }
            for (uint32_t index = 0; index < count; ++index)
            {
                static_cast<TESObjectCELL**>(cells.allocator.data)[index]->FUN_1403b1080(&cellX, &cellY);
                FUN_1403749a0(occupancyMap, formID, homeCell, PackCellCoordinates(cellX, cellY));
            }
        }
        cells.Destroy();
    }
    scope.Leave();
}
}   // namespace f4m_140374de0
