// src/f4staging/f4blk_140020000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140028060
namespace f4m_140028060 {
// Does nothing (an empty override or callback).
void FUN_140028060()
{
}
}   // namespace f4m_140028060

// @f4 0x140028260
namespace f4m_140028260 {
void FUN_140028260(void* self, const uint32_t* value)
{
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<unsigned char*>(self) + 0x20);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);

    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t index = invalidIndex;
    for (uint32_t i = 0; i < array->size && index == invalidIndex; ++i) {
        if (static_cast<const uint32_t*>(allocator->data)[i] == *value)
            index = i;
    }

    if (index == invalidIndex) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
        index = array->AddUninitialized(functor, allocator->capacity, sizeof(uint32_t));
        if (index != invalidIndex) {
            uint32_t* item = static_cast<uint32_t*>(allocator->data) + index;
            if (item)
                *item = *value;
        }
    }
}
}   // namespace f4m_140028260

// @f4 0x140028300
namespace f4m_140028300 {
// Array of 32-bit IDs.
struct IDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* items() { return (uint32_t*)data; }

    uint32_t Find(const uint32_t& id)
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == id)
                index = i;
        }
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tailCount = size - index - count;
        uint32_t moveCount = count;
        if (tailCount < count)
            moveCount = tailCount;
        MoveItems(data, index, size - moveCount, moveCount, 4);
        size -= count;
    }
};

struct IDList
{
    uint8_t pad00[0x20];
    IDArray ids;  // 0x20

    void FUN_140028300(const uint32_t& id);
};

// Removes the first occurrence of the ID, filling its slot from the end of the array.
void IDList::FUN_140028300(const uint32_t& id)
{
    uint32_t index = ids.Find(id);
    if (index < ids.size)
        ids.RemoveFast(index, 1);
}
}   // namespace f4m_140028300

// @f4 0x140028730
namespace f4m_140028730 {
extern "C" void FUN_140011500(void*);
int FUN_140028730(void** a1)
{
    FUN_140011500(*a1);
    return 1;
}
}   // namespace f4m_140028730

// @f4 0x140028760
namespace f4m_140028760 {
extern "C" void FUN_1400115b0(void*);
int FUN_140028760(void** a1)
{
    FUN_1400115b0(*a1);
    return 1;
}
}   // namespace f4m_140028760

// @f4 0x140028780
namespace f4m_140028780 {
struct BSFixedString_140028780 {
    const char* data;
};

struct _Obj_140028780 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140028780 {
    void** vtbl;
    _Obj_140028780* GetObj() {
        typedef _Obj_140028780* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140028780 {
    const char* key;
    _Val_140028780* val;
    _Entry_140028780* next;
};

extern "C" {
    extern BSFixedString_140028780 DAT_1458ceb90;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140028780 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140028780* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140028780* entries;

    _Entry_140028780* Find(uint32_t h, const BSFixedString_140028780& key) {
        _Entry_140028780* res = 0;
        if (entries) {
            _Entry_140028780* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_140028780* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140028780() {
    _Table_140028780* tbl = FUN_140012080();
    const BSFixedString_140028780& k = DAT_1458ceb90;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_140028780* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140028780* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140028780

// @f4 0x140028840
namespace f4m_140028840 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140028840(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140028840

// @f4 0x1400288c0
namespace f4m_1400288c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400288c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400288c0

// @f4 0x140028970
namespace f4m_140028970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140028970(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140028970

// @f4 0x1400289c0
namespace f4m_1400289c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400289c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400289c0

// @f4 0x140028a40
namespace f4m_140028a40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140028a40(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140028a40

// @f4 0x140028a60
namespace f4m_140028a60 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140028a60(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140028a60

// @f4 0x140028af0
namespace f4m_140028af0 {
class TESForm;
class FormEntryArray;

struct FormEntry140028af0 {
    TESForm* form;
};

struct FormTypeCollector140028af0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140028af0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140028af0(FormTypeCollector140028af0* collector, const FormEntry140028af0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140028af0

// @f4 0x140028b30
namespace f4m_140028b30 {
extern "C" void FUN_1400115b0(void*);

int FUN_140028b30(void** a)
{
    FUN_1400115b0(*(void**)*a);
    return 1;
}
}   // namespace f4m_140028b30

// @f4 0x140028b70
namespace f4m_140028b70 {
struct Form_140028b70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140028b70
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140028b70** form);

struct Functor_140028b70
{
    const uint8_t* formType;
    Collector_140028b70** collector;

    uint32_t operator()(Form_140028b70** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140028b70(Functor_140028b70* self, Form_140028b70** form)
{
    return (*self)(form);
}
}   // namespace f4m_140028b70

// @f4 0x140028bd0
namespace f4m_140028bd0 {
// src: PC_PDB_2019 0x140028bd0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<BSPathingAvoidNode const&>
// (Shared/AI/BGSProcedureStayAway.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class BSPathingAvoidNode {
public:
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    unsigned int eType;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const BSPathingAvoidNode&>(unsigned int, unsigned int, const BSPathingAvoidNode&);
}   // namespace f4m_140028bd0

// @f4 0x140028da0
namespace f4m_140028da0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr140028da0 : BSTArrayHeapAllocator, BSTArrayBase {};

int FUN_140028da0(const Arr140028da0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_140028da0

// @f4 0x140028df0
namespace f4m_140028df0 {
struct FormIdArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t FUN_140028df0(const uint32_t& formId) const;
};

uint32_t FormIdArray::FUN_140028df0(const uint32_t& formId) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == formId)
            found = index;
    }
    return found;
}
}   // namespace f4m_140028df0

// @f4 0x140028e40
namespace f4m_140028e40 {
struct IntArray_140028e40 {
    int* data;
    char pad[8];
    int count;
};

bool FUN_140028e40(IntArray_140028e40* arr, int* key)
{
    unsigned int count = (unsigned int)arr->count;
    int found = -1;
    unsigned int i = 0;
    if (count != 0) {
        do {
            if (found != -1) break;
            if (arr->data[i] == *key) found = (int)i;
            i++;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_140028e40

// @f4 0x140028ea0
namespace f4m_140028ea0 {
struct IntArray_140028ea0 {
    int* data;
    char pad[8];
    int count;
};

bool FUN_140028ea0(IntArray_140028ea0* arr, int* key)
{
    unsigned int count = (unsigned int)arr->count;
    int found = -1;
    unsigned int i = 0;
    if (count != 0) {
        do {
            if (found != -1) break;
            if (arr->data[i] == *key) found = (int)i;
            i++;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_140028ea0

// @f4 0x140028f00
namespace f4m_140028f00 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b770;
// vtable of AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b790;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureStayAway(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b770;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, key, &self);
    *creator = &DAT_142c4b790;
    return creator;
}
}   // namespace f4m_140028f00

// @f4 0x140028f50
namespace f4m_140028f50 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b770;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureStayAway(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b770;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140028f50

// @f4 0x140028fb0
namespace f4m_140028fb0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);

struct ProcedureArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ProcedureArrayStorage() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ProcedureArrayStorage storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Procedure, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Procedure {
public:
    BGSProcedureTyped();
};

// src: RTTI typed procedure and its StayAway parameter table.
template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::BGSProcedureTyped() {}
}   // namespace f4m_140028fb0
