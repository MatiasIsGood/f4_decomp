// src/f4staging/f4blk_140740000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140747010
namespace f4m_140747010 {
void FUN_140747010(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140747010

// @f4 0x140747030
namespace f4m_140747030 {
extern uint8_t DAT_142c85ec0[];
extern uint8_t DAT_142cfe548[];
extern uint8_t DAT_142cfe7c0[];
extern uint8_t DAT_142cfe7d8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_140151e30(uint64_t);
void FUN_1424ac7e0(uint64_t);

uint64_t * FUN_140747030(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x230),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_140151e30((uint64_t)(destination1));
    destination1[4] = (uint64_t)DAT_142c85ec0;
    FUN_1424ac7e0((uint64_t)(destination1 + 5));
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x4c;
    *destination1 = (uint64_t)DAT_142cfe548;
    destination1[4] = (uint64_t)DAT_142cfe7c0;
    destination1[5] = (uint64_t)DAT_142cfe7d8;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140747030

// @f4 0x1407470d0
namespace f4m_1407470d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407470d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407470d0

// @f4 0x140747110
namespace f4m_140747110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140747110(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140747110

// @f4 0x140747150
namespace f4m_140747150 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140747150(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140747150

// @f4 0x1407471b0
namespace f4m_1407471b0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct RefSlot_1407471b0
{
    RefCountedObject* object;
    uint64_t unk08;
};

struct SlotArray_1407471b0
{
    RefSlot_1407471b0* slots;
};

void FUN_1407471b0(SlotArray_1407471b0* array, uint32_t index, uint32_t count)
{
    RefSlot_1407471b0* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_1407471b0

// @f4 0x140747220
namespace f4m_140747220 {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

struct BSNavmeshTriangleDoorPortal {
    BSTSmartPointer<BSPathingDoor> door;
    unsigned short owningTriangleIndex;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140747220
void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSNavmeshTriangleDoorPortal* first = static_cast<BSNavmeshTriangleDoorPortal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BSNavmeshTriangleDoorPortal();
}
}   // namespace f4m_140747220

// @f4 0x1407472a0
namespace f4m_1407472a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407472a0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407472a0

// @f4 0x140747490
namespace f4m_140747490 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class NavMesh;

const ENUM_FORM_ID kNAVM = static_cast<ENUM_FORM_ID>(0x4C);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<NavMesh, kNAVM>*)
{
    return kNAVM;
}
}   // namespace f4m_140747490

// @f4 0x1407474a0
namespace f4m_1407474a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1407474a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1407474a0

// @f4 0x1407474b0
namespace f4m_1407474b0 {
struct Cls_1407474b0 {
    uint8_t unk00[0x40];
    void* ptr40;
};

struct Ref_1407474b0 {
    void* vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" bool FUN_1407474b0(Cls_1407474b0* self, void** slot)
{
    void* raw = self->ptr40;
    void* obj;
    if (raw != nullptr) {
        obj = static_cast<uint8_t*>(raw) - 0x28;
    } else {
        obj = nullptr;
    }
    void* old = *slot;
    if (obj != old) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<Ref_1407474b0*>(obj)->refCount);
        }
        *slot = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&static_cast<Ref_1407474b0*>(old)->refCount) == 0) {
                void** vt = *static_cast<void***>(old);
                typedef void (*Fn)(void*, int);
                reinterpret_cast<Fn>(vt[0])(old, 1);
            }
        }
    }
    return self->ptr40 != nullptr;
}
}   // namespace f4m_1407474b0

// @f4 0x140747520
namespace f4m_140747520 {
struct HashEntry_140747520
{
    uint64_t value;     // 00
    HashEntry_140747520* next;    // 08
};

struct HashTable_140747520
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140747520* FUN_140747520(HashTable_140747520* table, HashEntry_140747520* entries)
{
    HashEntry_140747520* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140747520* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140747520

// @f4 0x140747570
namespace f4m_140747570 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140747570(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140747570

// @f4 0x1407475d0
namespace f4m_1407475d0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407475d0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407475d0

// @f4 0x140747880
namespace f4m_140747880 {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UshortArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 2  /* sizeof(ushort) */);
}
}   // namespace f4m_140747880

// @f4 0x1407478b0
namespace f4m_1407478b0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshEdgeExtraInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
}
}   // namespace f4m_1407478b0

// @f4 0x1407478e0
namespace f4m_1407478e0 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshTriangleArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace f4m_1407478e0

// @f4 0x140747910
namespace f4m_140747910 {
struct BSNavmeshTriangleDoorPortal;  // BSNavmeshTriangleDoorPortal

// BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>
struct BSNavmeshTriangleDoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshTriangleDoorPortalArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSNavmeshTriangleDoorPortal) */);
}
}   // namespace f4m_140747910

// @f4 0x140747940
namespace f4m_140747940 {
// Does nothing (an empty override or callback).
void FUN_140747940()
{
}
}   // namespace f4m_140747940

// @f4 0x140747950
namespace f4m_140747950 {
void* FUN_140747950(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140747950

// @f4 0x140747960
namespace f4m_140747960 {
struct IndexedTable_140747960
{
    char pad00[0x18];
    uint32_t* first;      
    uint32_t* second;     
    char pad28[0x08];
    uint32_t secondCount; 
    char pad34[0x06];
    uint16_t firstCount;  
};

uint32_t FUN_140747960(IndexedTable_140747960* table, uint16_t index)
{
    uint16_t firstCount = table->firstCount;
    if (index < firstCount)
    {
        uint32_t* first = table->first;
        if (first != 0)
            return first[index];
    }
    else
    {
        uint16_t secondIndex = (uint16_t)(index - firstCount);
        if (secondIndex < table->secondCount)
            return table->second[secondIndex];
    }
    return 0;
}
}   // namespace f4m_140747960

// @f4 0x1407479a0
namespace f4m_1407479a0 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x8];
	unsigned short u3a;
};



unsigned int FUN_1407479a0(Object* apThis)
{

	return apThis->u3a + apThis->u30;
}
}   // namespace f4m_1407479a0

// @f4 0x1407479b0
namespace f4m_1407479b0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479b0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_1407479b0(UnkHolder_1407479b0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479b0

// @f4 0x1407479c0
namespace f4m_1407479c0 {
struct Object_1407479c0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1407479c0(const Object_1407479c0* object)
{
    return object->value;
}
}   // namespace f4m_1407479c0

// @f4 0x1407479d0
namespace f4m_1407479d0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479d0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_1407479d0(UnkHolder_1407479d0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479d0

// @f4 0x1407479e0
namespace f4m_1407479e0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479e0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_1407479e0(UnkHolder_1407479e0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479e0

// @f4 0x1407479f0
namespace f4m_1407479f0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479f0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_1407479f0(UnkHolder_1407479f0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479f0

// @f4 0x140747a00
namespace f4m_140747a00 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a00 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_140747a00(UnkHolder_140747a00* self) {
    return self->unk08;
}
}   // namespace f4m_140747a00

// @f4 0x140747a10
namespace f4m_140747a10 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a10 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_140747a10(UnkHolder_140747a10* self) {
    return self->unk08;
}
}   // namespace f4m_140747a10

// @f4 0x140747a20
namespace f4m_140747a20 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a20 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_140747a20(UnkHolder_140747a20* self) {
    return self->unk08;
}
}   // namespace f4m_140747a20

// @f4 0x140747a30
namespace f4m_140747a30 {
// Reads the word at offset 8 of the object.
// src: reasoned name from the field offset it reads
int FUN_140747a30(int* object)
{
    return object[2];
}
}   // namespace f4m_140747a30

// @f4 0x140747a40
namespace f4m_140747a40 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a40 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t FUN_140747a40(UnkHolder_140747a40* self) {
    return self->unk08;
}
}   // namespace f4m_140747a40

// @f4 0x140747a50
namespace f4m_140747a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

unsigned int FUN_140747a50(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_140747a50

// @f4 0x140747a60
namespace f4m_140747a60 {
// FUN_140747a60: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_140747a60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool FUN_140747a60();
};

bool Object_140747a60::FUN_140747a60()
{
    return value != 0;
}
}   // namespace f4m_140747a60

// @f4 0x140747a70
namespace f4m_140747a70 {
extern void* DAT_145a05f90;

void* FUN_140747a70()
{
    return DAT_145a05f90;
}
}   // namespace f4m_140747a70

// @f4 0x140747a80
namespace f4m_140747a80 {
// Returns the object pointer it is given.
void* FUN_140747a80(void* object) {
    return object;
}
}   // namespace f4m_140747a80

// @f4 0x140747a90
namespace f4m_140747a90 {
// Returns the object pointer it is given.
void* FUN_140747a90(void* object) {
    return object;
}
}   // namespace f4m_140747a90

// @f4 0x140747aa0
namespace f4m_140747aa0 {
// Returns the object it is given unchanged.
void* FUN_140747aa0(void* self)
{
    return self;
}
}   // namespace f4m_140747aa0

// @f4 0x140747ab0
namespace f4m_140747ab0 {
// Returns the object pointer it is given.
void* FUN_140747ab0(void* object)
{
    return object;
}
}   // namespace f4m_140747ab0

// @f4 0x140747ac0
namespace f4m_140747ac0 {
// Returns the object it is given unchanged.
void* FUN_140747ac0(void* self)
{
    return self;
}
}   // namespace f4m_140747ac0

// @f4 0x140747ad0
namespace f4m_140747ad0 {
// Returns the object pointer it is given.
void* FUN_140747ad0(void* object)
{
    return object;
}
}   // namespace f4m_140747ad0

// @f4 0x140747ae0
namespace f4m_140747ae0 {
// An object with a 32-bit field at 0x38; the words below it are not read here.
struct Word38Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t word38;   // 0x38
};

// Reads the object's 32-bit field at 0x38.
uint32_t FUN_140747ae0(Word38Holder* target)
{
    return target->word38;
}
}   // namespace f4m_140747ae0

// @f4 0x140747af0
namespace f4m_140747af0 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
};

void* FUN_140747af0(UnkObject* self) {
    return &self->unk02;
}
}   // namespace f4m_140747af0

// @f4 0x140747b00
namespace f4m_140747b00 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_140747b00(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_140747b00

// @f4 0x140747b10
namespace f4m_140747b10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140747b10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140747b10

// @f4 0x140747b20
namespace f4m_140747b20 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
};

void* FUN_140747b20(UnkObject* self) {
    return &self->unk02;
}
}   // namespace f4m_140747b20

// @f4 0x140747b30
namespace f4m_140747b30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140747b30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140747b30

// @f4 0x140747b40
namespace f4m_140747b40 {
// An object whose word at 0x08 is handed out by address.
struct Word08Target
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

uint64_t* FUN_140747b40(Word08Target* object)
{
    return &object->unk08;
}
}   // namespace f4m_140747b40

// @f4 0x140747b50
namespace f4m_140747b50 {
// src: reasoned name

extern unsigned char DAT_145a05f90[];

void* FUN_140747b50()
{
    return DAT_145a05f90;
}
}   // namespace f4m_140747b50

// @f4 0x140747b60
namespace f4m_140747b60 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140747b60
{
    unsigned short key;
    unsigned short pad02;
    unsigned int pad04;
    Entry_FUN_140747b60* next;
};

struct Table_FUN_140747b60
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140747b60* entries;
};

void FUN_140748500(Table_FUN_140747b60* table, Entry_FUN_140747b60* entries, unsigned int hash, Entry_FUN_140747b60* source);

void FUN_140747b60(Table_FUN_140747b60* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140747b60* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140747b60* entries = (Entry_FUN_140747b60*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140747b60), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140747b60* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140748500(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140747b60

// @f4 0x140747c70
namespace f4m_140747c70 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint16_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1407486a0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140747c70();
};

void BSTScatterTable::FUN_140747c70() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1407486a0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140747c70

// @f4 0x140747d80
namespace f4m_140747d80 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_1407487f0(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140747d80();
};

void BSTScatterTable::FUN_140747d80() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1407487f0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140747d80

// @f4 0x140747ef0
namespace f4m_140747ef0 {
struct Table_140747ef0
{
    char pad00[0x20];
    void* entries;                    // 0x20
};

struct Owner_140747ef0
{
    char pad00[8];
    Table_140747ef0 table;            // 0x08
};

struct Value_140747ef0
{
    void* data;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void* FUN_140742660(Table_140747ef0* table, void* entries, uint32_t hash, const uint16_t* key, Value_140747ef0* value);

void* FUN_140747ef0(Owner_140747ef0* self, const uint16_t* key, void* data)
{
    Table_140747ef0* table = &self->table;
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    Value_140747ef0 value;
    value.data = data;
    return FUN_140742660(table, table->entries, hash, key, &value);
}
}   // namespace f4m_140747ef0

// @f4 0x140747f50
namespace f4m_140747f50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140742660(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140747f50(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140742660(a, b, c, d, &value);
}
}   // namespace f4m_140747f50

// @f4 0x140747f80
namespace f4m_140747f80 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" void FUN_140742660(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void FUN_140747f80(void* self, uint16_t* key, void* value)
{
    uint32_t local40;
    void* local48;
    FUN_141b107a0(&local40, *key, 0);
    uint32_t r8d = local40;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    local48 = value;
    FUN_140742660(self, rdx, r8d, key, &local48);
}
}   // namespace f4m_140747f80

// @f4 0x140747fe0
namespace f4m_140747fe0 {
void FUN_140747fe0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 2);
    array->elements.size -= count;
}
}   // namespace f4m_140747fe0
