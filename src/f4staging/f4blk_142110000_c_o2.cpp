// src/f4staging/f4blk_142110000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14211c260
namespace f4m_14211c260 {
struct Item;
struct Context;

uint32_t FUN_14211c190(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14211c260(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14211c190(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14211c260

// @f4 0x14211c2d0
namespace f4m_14211c2d0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_14211c2d0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_14211c2d0

// @f4 0x14211c340
namespace f4m_14211c340 {
// FUN_14211c340: returns its first register argument unchanged.
uint64_t FUN_14211c340(uint64_t value)
{
    return value;
}
}   // namespace f4m_14211c340

// @f4 0x14211c4a0
namespace f4m_14211c4a0 {
struct PropertyRecordStorage
{
    unsigned int identifier;
    unsigned int index;
    unsigned int type;
    unsigned int attributes;
    unsigned int count;
    unsigned int state;
    unsigned __int64 reference;
    unsigned char enabled;
    unsigned char visible;
    unsigned char active;
};

extern void FUN_142122aa0(unsigned __int64* destination, const unsigned __int64* source);

// src: reasoned name; copies property fields, its retained reference and three byte flags.
PropertyRecordStorage* CopyPropertyRecordStorage(
    PropertyRecordStorage* destination, const PropertyRecordStorage* source)
{
    destination->identifier = source->identifier;
    destination->index = source->index;
    destination->type = source->type;
    destination->attributes = source->attributes;
    destination->count = source->count;
    FUN_142122aa0(&destination->reference, &source->reference);
    destination->enabled = source->enabled;
    destination->visible = source->visible;
    destination->active = source->active;
    return destination;
}
}   // namespace f4m_14211c4a0

// @f4 0x14211c500
namespace f4m_14211c500 {
struct DebugText_sPrintData;  // DebugText::sPrintData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14211c500();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DebugText_sPrintDataPtrArray::FUN_14211c500()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14211c500

// @f4 0x14211c720
namespace f4m_14211c720 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DebugText;

void FUN_14211a760(DebugText* object);  // DebugText's destructor

// src: RTTI (slot 0 of DebugText's vtable, .?AVDebugText@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DebugText* object, unsigned int flags)
{
    FUN_14211a760(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14211c720

// @f4 0x14211c780
namespace f4m_14211c780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14211c590(void*, int);

void* FUN_14211c780(void* apArg1, int apArg2)
{
    FUN_14211c590(apArg1, apArg2);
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
}   // namespace f4m_14211c780

// @f4 0x14211c7e0
namespace f4m_14211c7e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIDebugText@@)
class IDebugText {
public:
    virtual ~IDebugText() {}
};

// src: RTTI (slot 0 of IDebugText's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IDebugText* object, unsigned int flags)
{
    object->IDebugText::~IDebugText();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14211c7e0

// @f4 0x14211c830
namespace f4m_14211c830 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14211c830(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_14211c830(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14211c830

// @f4 0x14211c890
namespace f4m_14211c890 {
struct DebugText_sPrintData;  // DebugText::sPrintData

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DebugText_sPrintDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DebugText_sPrintData*));
}
}   // namespace f4m_14211c890

// @f4 0x14211c8d0
namespace f4m_14211c8d0 {
struct DebugText_sPrintData;  // DebugText::sPrintData

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DebugText_sPrintDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14211c8d0

// @f4 0x14211c900
namespace f4m_14211c900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14211c900(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14211c900

// @f4 0x14211c940
namespace f4m_14211c940 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14211c940(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_14211c940

// @f4 0x14211ca00
namespace f4m_14211ca00 {
struct DebugTextData;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class DFALL {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<DFALL<NiTListItem<DebugTextData*> >, DebugTextData*> DebugTextList;

// src: PC_PDB_2019 0x14211ca00
template <>
DebugTextData* DebugTextList::Remove(DebugTextData* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace f4m_14211ca00

// @f4 0x14211ca50
namespace f4m_14211ca50 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct Node_14211ca50 {
    Node_14211ca50* next;
    uint8_t unk08[8];
    void* unk10;
};

struct List_14211ca50 {
    Node_14211ca50* head;
    void* unk08;
    uint32_t count;
};

void FUN_14211ca50(List_14211ca50* list)
{
    Node_14211ca50* next = list->head;
    while (next)
    {
        Node_14211ca50* node = next;
        next = next->next;
        node->unk10 = 0;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(node, false);
    }
    list->count = 0;
    list->head = 0;
    list->unk08 = 0;
}
}   // namespace f4m_14211ca50

// @f4 0x14211cad0
namespace f4m_14211cad0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14211cad0 {
    Node_14211cad0* next;
    Node_14211cad0* prev;
    uint64_t unk10;
};

struct List_14211cad0 {
    Node_14211cad0* head;
    Node_14211cad0* tail;
    uint32_t count;
};

extern "C" void* FUN_14211cad0(List_14211cad0* self)
{
    Node_14211cad0* node = self->head;
    Node_14211cad0* next = node->next;
    self->head = next;
    if (next != nullptr) {
        next->prev = nullptr;
    } else {
        self->tail = nullptr;
    }
    void* result = reinterpret_cast<void*>(node->unk10);
    node->unk10 = 0;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
    --self->count;
    return result;
}
}   // namespace f4m_14211cad0

// @f4 0x14211cb50
namespace f4m_14211cb50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Node_14211cb50
{
    Node_14211cb50* next;       // 0x00
    Node_14211cb50* prev;       // 0x08
    void* value;                // 0x10
};

struct List_14211cb50
{
    Node_14211cb50* head;       // 0x00
    Node_14211cb50* tail;       // 0x08
    int count;                  // 0x10

    void* FUN_14211cb50(Node_14211cb50** it);
};

void* FUN_14211cad0(List_14211cb50* list, Node_14211cb50** it);
void* FUN_14211cc10(List_14211cb50* list, Node_14211cb50** it);

static void FreeNode_14211cb50(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

void* List_14211cb50::FUN_14211cb50(Node_14211cb50** it)
{
    Node_14211cb50* node = *it;
    if (node == head)
    {
        *it = node->next;
        return FUN_14211cad0(this, it);
    }
    if (node == tail)
    {
        *it = 0;
        return FUN_14211cc10(this, it);
    }
    Node_14211cb50* prev = node->prev;
    Node_14211cb50* next = node->next;
    *it = next;
    if (prev)
        prev->next = next;
    if (next)
        next->prev = prev;
    void* value = node->value;
    node->value = 0;
    FreeNode_14211cb50(node);
    --count;
    return value;
}
}   // namespace f4m_14211cb50

// @f4 0x14211cc10
namespace f4m_14211cc10 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14211cc10 {
    Node_14211cc10* prev;
    Node_14211cc10* next;
    void* unk10;
};

struct List_14211cc10 {
    Node_14211cc10* head;
    Node_14211cc10* tail;
    uint32_t count;
};

extern "C" void* FUN_14211cc10(List_14211cc10* self)
{
    Node_14211cc10* node = self->tail;
    Node_14211cc10* next = node->next;
    self->tail = next;
    if (next != nullptr) {
        next->prev = nullptr;
    } else {
        self->head = nullptr;
    }
    void* result = node->unk10;
    node->unk10 = nullptr;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
    --self->count;
    return result;
}
}   // namespace f4m_14211cc10

// @f4 0x14211ccc0
namespace f4m_14211ccc0 {
// src: reasoned - assigns an indexed 32-bit slot after seventeen leading slots.
void SetIndexedDword(unsigned int* values, int index, unsigned int value)
{
    values[static_cast<__int64>(index) + 17] = value;
}
}   // namespace f4m_14211ccc0

// @f4 0x14211ccd0
namespace f4m_14211ccd0 {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
};



void FUN_14211ccd0(Object* apThis, float afArg1, float afArg2, float afArg3, float afArg4)
{
	apThis->u2 = (unsigned char)((__int64)(afArg1 * 255.0f));
	apThis->u1 = (unsigned char)((__int64)(afArg2 * 255.0f));
	apThis->u0 = (unsigned char)((__int64)(afArg3 * 255.0f));
	apThis->u3 = (unsigned char)((__int64)(afArg4 * 255.0f));
}
}   // namespace f4m_14211ccd0

// @f4 0x14211cd10
namespace f4m_14211cd10 {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
};



void FUN_14211cd10(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	apThis->u2 = (unsigned char)((__int64)(afArg1 * 255.0f));
	apThis->u1 = (unsigned char)((__int64)(afArg2 * 255.0f));
	apThis->u0 = (unsigned char)((__int64)(afArg3 * 255.0f));
}
}   // namespace f4m_14211cd10

// @f4 0x14211cd40
namespace f4m_14211cd40 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
}
}   // namespace f4m_14211cd40

// @f4 0x14211cd50
namespace f4m_14211cd50 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14211cd50 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_14211cd50(Source_14211cd50* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14211cd50

// @f4 0x14211cd70
namespace f4m_14211cd70 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14211cd70(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14211cd70

// @f4 0x14211cda0
namespace f4m_14211cda0 {
struct Entry_14211cda0
{
    uint32_t id;            // 0x00
    uint32_t pad04;
    uint32_t first;         // 0x08
    uint8_t flag;           // 0x0c
    char pad0d[3];
    uint32_t second;        // 0x10
    uint8_t mode;           // 0x14
    char pad15[3];
};

struct EntryTable_14211cda0
{
    uint32_t pad00;
    uint32_t count;         // 0x04
    char pad08[0x14 - 0x8];
    Entry_14211cda0 entries[32];    // 0x14

    Entry_14211cda0* FUN_14211cda0(uint32_t id, uint32_t first, uint8_t flag, uint32_t second, uint8_t mode);
};

// Appends an entry; null when the table is full.
Entry_14211cda0* EntryTable_14211cda0::FUN_14211cda0(uint32_t id, uint32_t first, uint8_t flag, uint32_t second, uint8_t mode)
{
    Entry_14211cda0* result = 0;
    if (count < 32)
    {
        entries[count].id = id;
        entries[count].first = first;
        entries[count].flag = flag;
        entries[count].second = second;
        entries[count].mode = mode;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211cda0

// @f4 0x14211ce20
namespace f4m_14211ce20 {
// src: PC_PDB_2019 0x14211ce20 (declaration types; members are read and written at byte offsets)

struct Entry_14211ce20
{
    uint32_t unk0;
    uint32_t unk4;
    uint32_t value;
    uint8_t flag;
};

struct Owner_14211ce20
{
    uint8_t pad0[8];
    uint32_t count;
    uint8_t padC[0x314 - 0xC];
    Entry_14211ce20 entries[32];

    Entry_14211ce20* FUN_14211ce20(uint32_t value, uint8_t flag);
};

Entry_14211ce20* Owner_14211ce20::FUN_14211ce20(uint32_t value, uint8_t flag)
{
    Entry_14211ce20* result = 0;
    if (count < 32) {
        entries[count].value = value;
        entries[count].flag = flag;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211ce20

// @f4 0x14211ce70
namespace f4m_14211ce70 {
// src: PC_PDB_2019 0x14211ce70 (declaration types; members are read and written at byte offsets)

struct Entry_14211ce70
{
    int32_t a;
    uint32_t unk4;
    float x;
    float y;
    float z;
    uint32_t b;
    uint32_t c;
};

struct Owner_14211ce70
{
    uint8_t pad0[0xc];
    uint32_t count;
    uint8_t pad10[0x514 - 0x10];
    Entry_14211ce70 entries[16];

    Entry_14211ce70* FUN_14211ce70(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6);
};

Entry_14211ce70* Owner_14211ce70::FUN_14211ce70(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6)
{
    Entry_14211ce70* result = 0;
    if (count < 16) {
        entries[count].a = a1;
        entries[count].b = a2;
        entries[count].x = (float)a3;
        entries[count].y = (float)a4;
        entries[count].z = a5;
        entries[count].c = a6;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211ce70

// @f4 0x14211cf20
namespace f4m_14211cf20 {
// src: PC_PDB_2019 0x14211cf20 (declaration types; members are read and written at byte offsets)

struct Entry_14211cf20
{
    uint32_t unk0;
    uint32_t unk4;
    int32_t a;
    uint32_t unkc;
    float x;
    float y;
};

struct Owner_14211cf20
{
    uint8_t pad0[0x10];
    uint32_t count;
    uint8_t pad14[0x6d4 - 0x14];
    Entry_14211cf20 entries[4];

    Entry_14211cf20* FUN_14211cf20(int32_t a1, float a2, float a3);
};

Entry_14211cf20* Owner_14211cf20::FUN_14211cf20(int32_t a1, float a2, float a3)
{
    Entry_14211cf20* result = 0;
    if (count < 4) {
        entries[count].a = a1;
        entries[count].x = a2;
        entries[count].y = a3;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211cf20

// @f4 0x14211cf80
namespace f4m_14211cf80 {
// The event queue's counters, cleared together before the queue is processed.  src: F4SE 0.6.23 (Hooks_Threads.cpp)
#pragma pack(push, 4)
struct EventQueueState {
    uint32_t unk00;
    uint64_t unk04;
    uint64_t unk0C;
};
#pragma pack(pop)

void ProcessEventQueue_Internal(EventQueueState* state)
{
    state->unk0C = 0;
    state->unk04 = 0;
}
}   // namespace f4m_14211cf80

// @f4 0x14211cf90
namespace f4m_14211cf90 {
namespace Scaleform {
namespace UTF8Util {

// Decodes one UTF-8 character from *putf8Buffer, advancing the pointer past it.
// Returns 0 at a NUL byte without advancing, 0xFFFD for an invalid or overlong
// sequence, and the code point otherwise.
// src: PC_PDB_2019 0x14211cf90
unsigned long DecodeNextChar_Advance0(char const** putf8Buffer)
{
    unsigned long uc;
    char c;

    c = **putf8Buffer;
    (*putf8Buffer)++;
    if (c == 0)
        return 0;  // End of buffer.

    if ((c & 0x80) == 0)
        return (unsigned long)c;  // Conventional 7-bit ASCII.

    // Multi-byte sequences.
    if ((c & 0xE0) == 0xC0)
    {
        // Two-byte sequence.
        uc = (c & 0x1F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;  // End of buffer, do not advance.
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;  // Standard continuation check.
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x80)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xF0) == 0xE0)
    {
        // Three-byte sequence.
        uc = (c & 0x0F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x800)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xF8) == 0xF0)
    {
        // Four-byte sequence.
        uc = (c & 0x07) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x010000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xFC) == 0xF8)
    {
        // Five-byte sequence.
        uc = (c & 0x03) << 24;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x0200000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xFE) == 0xFC)
    {
        // Six-byte sequence.
        uc = (c & 0x01) << 30;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 24;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x04000000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else
    {
        // Invalid.
        return 0xFFFD;
    }
}

}  // namespace UTF8Util
}  // namespace Scaleform
}   // namespace f4m_14211cf90
