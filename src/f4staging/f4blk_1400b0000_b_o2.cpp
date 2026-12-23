// src/f4staging/f4blk_1400b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <new>

// @f4 0x1400bb0c0
namespace f4m_1400bb0c0 {
// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// Reflected-reference list: the heap block and the element count of a
// BSTArray<RefHandle, BSTArrayHeapAllocator>.
struct RefList : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155 ExtraReflectedRefs : BSExtraData
struct ExtraReflectedRefs
{
    char gap0[0x18];   // vtbl, BSExtraData::m_pkNext, type, flags
    RefList RefListData;

    void ClearReferenceData();   // src: PDB 1.10.155
};

// Drops the reflected-reference list and resets the thread-local marker.
// src: PDB 1.10.155
void ExtraReflectedRefs::ClearReferenceData()
{
    Marker marker;

    RefList *pRefList = &this->RefListData;
    if (pRefList->data != nullptr)
    {
        pRefList->Deallocate();
        pRefList->size = 0;
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_1400bb0c0

// @f4 0x1400bb130
namespace f4m_1400bb130 {
struct ObjectReference;
struct ReferenceHandle
{
    uint32_t value;
};

ReferenceHandle* FUN_140411410(ObjectReference* reference, ReferenceHandle* output);
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

struct HandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void FUN_140029ba0(uint32_t index, uint32_t count);

    uint32_t Find(const ReferenceHandle& handle) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
        {
            if (entries[index].value == handle.value)
                found = index;
        }
        return found;
    }
};

struct ReferenceList
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    HandleArray handles;

    void FUN_1400bb130(ObjectReference* reference);
};

void ReferenceList::FUN_1400bb130(ObjectReference* reference)
{
    AllocationContext context;
    context.Enter(0x5e);
    if (reference)
    {
        ReferenceHandle handle;
        const uint32_t index = handles.Find(*FUN_140411410(reference, &handle));
        if (index < UINT32_MAX)
            handles.FUN_140029ba0(index, 1);
    }
    context.Leave();
}
}   // namespace f4m_1400bb130

// @f4 0x1400bb200
namespace f4m_1400bb200 {
extern __declspec(thread) int DAT_146a8c9c0;

int* FUN_140411410(void* key, void* out) throw();
void FUN_1400d8290(void* arr, void* value) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

struct IntArray {
    uint8_t pad0[0x18];
    uint32_t* data;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t count;
};

void FUN_1400bb200(IntArray* a, void* b)
{
    ContextGuard guard(0x5e);
    if (b) {
        uint64_t tmp;
        int* key = FUN_140411410(b, &tmp);
        uint32_t found = 0xffffffff;
        uint32_t n = a->count;
        for (uint32_t i = 0; i < n; i++) {
            if (found != 0xffffffff)
                break;
            if (a->data[i] == (uint32_t)*key)
                found = i;
        }
        if (found == 0xffffffff) {
            int* k2 = FUN_140411410(b, &tmp);
            FUN_1400d8290((uint8_t*)a + 0x18, k2);
        }
    }
}
}   // namespace f4m_1400bb200

// @f4 0x1400bb2c0
namespace f4m_1400bb2c0 {
// src: reasoned name
bool HaveArrayContentsChanged(const void* left, const void* right)
{
    const char* leftBytes = static_cast<const char*>(left);
    const char* rightBytes = static_cast<const char*>(right);
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(leftBytes + 0x28)->size;

    if (count != reinterpret_cast<const BSTArrayBase*>(rightBytes + 0x28)->size)
        return true;

    uint32_t index = 0;
    if (index < count) {
        const uint32_t* leftItem = static_cast<const uint32_t*>(
            reinterpret_cast<const BSTArrayHeapAllocator*>(leftBytes + 0x18)->data);
        const uint32_t* rightItem = static_cast<const uint32_t*>(
            reinterpret_cast<const BSTArrayHeapAllocator*>(rightBytes + 0x18)->data);

        do {
            if (*leftItem != *rightItem)
                return true;
            ++index;
            ++leftItem;
            ++rightItem;
        } while (index < count);
    }

    return false;
}
}   // namespace f4m_1400bb2c0

// @f4 0x1400bb5c0
namespace f4m_1400bb5c0 {
struct ArrayAllocation
{
    void* entries;
    uint32_t capacity;
};

void FUN_141b111f0(ArrayAllocation* allocation);

struct ExtraDataArray : ArrayAllocation
{
    uint32_t count;

    void Clear()
    {
        if (entries)
        {
            FUN_141b111f0(this);
            count = 0;
        }
    }
};

struct ExtraArrayRecord
{
    void* dispatchTable;
    ExtraArrayRecord* next;
    uint8_t type;
    uint32_t flags;
    ExtraDataArray array;

    void FUN_1400bb5c0();
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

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

void ExtraArrayRecord::FUN_1400bb5c0()
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    array.Clear();
    scope.Leave();
}
}   // namespace f4m_1400bb5c0

// @f4 0x1400bb630
namespace f4m_1400bb630 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1400bb630
{
    explicit ScopedMemoryContext_1400bb630(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400bb630() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct IdArray_1400bb630
{
    uint32_t* data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

struct Form_1400bb630;

struct Owner_1400bb630
{
    char pad00[0x18];
    IdArray_1400bb630 ids;  // 0x18
    void FUN_1400bb630(Form_1400bb630* form);
};

uint32_t* FUN_140411410(Form_1400bb630* form, void* tmp) throw();
void FUN_140029ba0(IdArray_1400bb630* array, uint32_t index, uint32_t count) throw();

void Owner_1400bb630::FUN_1400bb630(Form_1400bb630* form)
{
    ScopedMemoryContext_1400bb630 scope(0x5e);
    if (form)
    {
        char tmp[8];
        uint32_t* id = FUN_140411410(form, tmp);
        IdArray_1400bb630* array = &ids;
        uint32_t count = array->size;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < count && found == 0xffffffff; ++i)
        {
            if (array->data[i] == *id)
                found = i;
        }
        if (found < 0xffffffff)
            FUN_140029ba0(array, found, 1);
    }
}
}   // namespace f4m_1400bb630

// @f4 0x1400bb7c0
namespace f4m_1400bb7c0 {
// src: reasoned name
bool HaveDifferentArrayContents(const uint8_t* left, const uint8_t* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 0x28)->size;
    bool equal = false;

    if (reinterpret_cast<const BSTArrayBase*>(right + 0x28)->size == count) {
        equal = true;
        for (uint32_t index = 0; index < count; ++index) {
            if (!equal)
                break;

            const uint32_t* rightItems = static_cast<const uint32_t*>(
                reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18)->data);
            const uint32_t* leftItems = static_cast<const uint32_t*>(
                reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18)->data);
            equal = leftItems[index] == rightItems[index];
        }
    }

    return !equal;
}
}   // namespace f4m_1400bb7c0

// @f4 0x1400bb830
namespace f4m_1400bb830 {
class TESObjectREFR;

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* manager, uint32_t* fence);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);
void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* list, void (*callback)(TESObjectREFR*, void*), void* arg);
void FUN_1400aa8e0(BSSimpleList<TESObjectREFR*>* list);
}

// The engine's base extra-data object; its destructor restores the base vtable.  src: PC_PDB_2019
class BSExtraData {
public:
    virtual ~BSExtraData() {}
    unsigned char reserved[0x10];
};

// src: PC_PDB_2019 0x1400bb830
class ExtraWaterLightRefs : public BSExtraData {
public:
    virtual ~ExtraWaterLightRefs();
    BSSimpleList<TESObjectREFR*> RefList;
};

ExtraWaterLightRefs::~ExtraWaterLightRefs()
{
    BSSimpleList<TESObjectREFR*>* list = &RefList;
    BSSimpleList<TESObjectREFR*>* const empty = nullptr;
    if (list->m_pkNext) {
        for (;;) {
            BSSimpleList<TESObjectREFR*>* next = list->m_pkNext->m_pkNext;
            list->m_pkNext->m_pkNext = empty;
            BSSimpleList<TESObjectREFR*>* node = list->m_pkNext;
            if (node) {
                FUN_1400b4b70(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
            }
            list->m_pkNext = next;
            if (!next)
                break;
        }
    }
    list->m_item = nullptr;

    if (RefList.m_pkNext) {
        for (;;) {
            BSSimpleList<TESObjectREFR*>* next = RefList.m_pkNext->m_pkNext;
            RefList.m_pkNext->m_pkNext = empty;
            BSSimpleList<TESObjectREFR*>* node = RefList.m_pkNext;
            if (node) {
                FUN_1400aa8e0(node);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
            }
            RefList.m_pkNext = next;
            if (!next)
                break;
        }
    }
    RefList.m_item = nullptr;
}
}   // namespace f4m_1400bb830

// @f4 0x1400bb950
namespace f4m_1400bb950 {
struct PackageData;

struct PackageDataNode
{
    PackageData* data;
    PackageDataNode* next;

    bool HasData() const
    {
        return next || data;
    }
};

struct PackageDataList
{
    void* vtable;
    void* owner;
    uint16_t index;
    uint8_t type;
    PackageDataNode head;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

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

void FUN_1400bba00(PackageDataList* list);
void FUN_1400bbb30(PackageDataList* list, PackageData* data);

void FUN_1400bb950(PackageDataList* list, const PackageDataList* source)
{
    AllocationContextScope context;
    context.Enter(0x5e);
    if (list->type == source->type)
    {
        FUN_1400bba00(list);
        for (const PackageDataNode* node = &source->head; node && node->HasData(); node = node->next)
        {
            FUN_1400bbb30(list, node->data);
        }
    }
    context.Leave();
}
}   // namespace f4m_1400bb950

// @f4 0x1400bba00
namespace f4m_1400bba00 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Thread-local extra-data type marker, at TLS offset 0x9c0.  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

struct TESObjectREFR;  // src: PDB 1.10.155

template <class T>
struct BSSimpleList {
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// Shared header of every extra-data record: vtable, chain pointer, flags, type.
// src: PDB 1.10.155 BSExtraData
struct BSExtraData {
    void* m_pVtbl;
    BSExtraData* m_pNext;
    uint16_t m_usFlags;
    uint8_t m_ucType;
};

// Extra data holding the water light references a placed water object owns.
// src: PDB 1.10.155 ExtraWaterLightRefs : BSExtraData
struct ExtraWaterLightRefs : BSExtraData {
    BSSimpleList<TESObjectREFR*> RefList;

    void ClearReferenceData();
};

// Saves the thread-local extra-data type on construction and puts a new one on.
// src: PDB 1.10.155
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
};

extern void FUN_1400b4b70(void* apList, void* apArg, void* apFunction);  // BSSimpleList<TESObjectREFR*>::RemoveAll
extern void FUN_141b0f2e0(void* apHeap, void* apBlock, bool abNoFlags);   // MemoryManager::Deallocate
extern void FUN_141b0f450(void* apState, void* apFence);                 // MemoryManager::UpdateInitState

// Clears the reference list one node at a time, destroying each node's list
// contents before the node memory goes back to the heap.
// ExtraWaterLightRefs::ClearReferenceData  // src: PDB 1.10.155
void ExtraWaterLightRefs::ClearReferenceData()
{
    // Every node released here belongs to the extra-data type 0x5e.
    AllocationTagScope scope(0x5e);

    BSSimpleList<TESObjectREFR*>* next;
    BSSimpleList<TESObjectREFR*>* node;
    if (RefList.m_pkNext != nullptr)
    {
        do
        {
            next = RefList.m_pkNext->m_pkNext;
            RefList.m_pkNext->m_pkNext = nullptr;
            node = RefList.m_pkNext;
            if (node != nullptr)
            {
                FUN_1400b4b70(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, node, false);
            }
            RefList.m_pkNext = next;
        } while (next != nullptr);
    }

    RefList.m_item = nullptr;
    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_1400bba00

// @f4 0x1400bbad0
namespace f4m_1400bbad0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400b4400(void*, void*, unsigned int, unsigned int);

void FUN_1400bbad0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x5e;
	FUN_1400b4400(&apThis->k18, &auiArg1, 0, 0);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1400bbad0

// @f4 0x1400bbb30
namespace f4m_1400bbb30 {
class TESObjectREFR;

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraWaterLightRefs : public BSExtraData
{
public:
    void AddReference(TESObjectREFR* apRef);

    BSSimpleList<TESObjectREFR*> RefList;    // 0x18
};

static __forceinline BSSimpleList<TESObjectREFR*>* MakeNode(void* memory, TESObjectREFR* item) throw()
{
    BSSimpleList<TESObjectREFR*>* node = (BSSimpleList<TESObjectREFR*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x1400bbb30
void ExtraWaterLightRefs::AddReference(TESObjectREFR* apRef)
{
    ScopedMemoryContext scope(0x5e);
    BSSimpleList<TESObjectREFR*>* head = &RefList;
    for (BSSimpleList<TESObjectREFR*>* node = head; node; node = node->m_pkNext)
    {
        if (node->m_item == apRef)
            return;
    }
    if (apRef)
    {
        if (head->m_item)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
            BSSimpleList<TESObjectREFR*>* node = memory ? MakeNode(memory, head->m_item) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = apRef;
    }
}
}   // namespace f4m_1400bbb30

// @f4 0x1400bbc20
namespace f4m_1400bbc20 {
class TESObjectREFR;

class BSExtraData
{
public:
    virtual void Unk00();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// src: PC_PDB_2019 0x1400bbc20
class ExtraWaterLightRefs : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSSimpleList<TESObjectREFR*> RefList;
};

bool ExtraWaterLightRefs::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterLightRefs& other = static_cast<const ExtraWaterLightRefs&>(arCompare);
    int countA = 0;
    for (const BSSimpleList<TESObjectREFR*>* n = &RefList; n; n = n->m_pkNext)
        if (n->m_item)
            ++countA;
    int countB = 0;
    for (const BSSimpleList<TESObjectREFR*>* n = &other.RefList; n; n = n->m_pkNext)
        if (n->m_item)
            ++countB;
    if (countA != countB)
        return true;
    const BSSimpleList<TESObjectREFR*>* b = &other.RefList;
    while (b && (b->m_pkNext || b->m_item))
    {
        const BSSimpleList<TESObjectREFR*>* a = &RefList;
        while (a && a->m_item != b->m_item)
            a = a->m_pkNext;
        if (!a)
            return true;
        b = b->m_pkNext;
    }
    return false;
}
}   // namespace f4m_1400bbc20

// @f4 0x1400bbcb0
namespace f4m_1400bbcb0 {
extern "C" {
    extern void* DAT_142c52408;
    extern void* DAT_142c4bdf0;
    void FUN_1400b4b70(void* self, int a, int b);
}

void FUN_1400bbcb0(char* self)
{
    *(void**)self = &DAT_142c52408;
    FUN_1400b4b70(self + 0x18, 0, 0);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400bbcb0

// @f4 0x1400bbfc0
namespace f4m_1400bbfc0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

struct ListedForm;

class ExtraFormList
{
public:
	void FUN_1400bc070();  // clear
	void FUN_1400bc1a0(ListedForm* a_form);  // add
	void FUN_1400bbfc0(const ExtraFormList* a_source);

	uint64_t                  vtable;  // 00
	uint64_t                  next;    // 08
	uint16_t                  flags;   // 10
	uint8_t                   type;    // 12
	uint8_t                   pad13[5];
	BSSimpleList<ListedForm*> forms;   // 18
};

void ExtraFormList::FUN_1400bbfc0(const ExtraFormList* a_source)
{
	AllocContext context(0x5E);
	if (type == a_source->type) {
		FUN_1400bc070();
		for (const BSSimpleList<ListedForm*>* node = &a_source->forms; node && (node->m_pkNext || node->m_item); node = node->m_pkNext)
			FUN_1400bc1a0(node->m_item);
	}
	context.Restore();
}
}   // namespace f4m_1400bbfc0
