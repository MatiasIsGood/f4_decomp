// src/f4staging/f4blk_140540000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14054e080
namespace f4m_14054e080 {
struct RefCountedObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t refCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    RefCountedObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void FUN_141b114b0(ItemContainer* container);

void FUN_14054e080(ItemContainer* container, bool releaseContainer) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    RefCountedObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (releaseContainer) {
            FUN_141b114b0(container);
        }
        container->count = 0;
    }
}
}   // namespace f4m_14054e080

// @f4 0x14054e110
namespace f4m_14054e110 {
// An array element carries its reference count at +0 and is destroyed by a
// plain (non-virtual) routine.  src: reasoned from the call site
class RefCountedElement {
public:
    volatile long refCount;   // +0x00
};

// Array header: block at +0, capacity at +8, element count at +0x10.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {};

void FUN_14054afd0(RefCountedElement* element);
extern void FUN_141b0f450(unsigned char* heap, int* state);
extern void FUN_141b0f2e0(unsigned char* heap, void* block, void* flags);
extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14054e110(ElementArray* self, bool freeMemory)
{
    RefCountedElement** items = static_cast<RefCountedElement**>(self->data);
    if (items != nullptr) {
        uint32_t count = self->size;
        if (count != 0) {
            uint64_t i = count;
            do {
                RefCountedElement* element = *items;
                if (element != nullptr) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        FUN_14054afd0(element);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, element, nullptr);
                    }
                }
                ++items;
            } while (--i != 0);
        }
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_14054e110

// @f4 0x14054e1c0
namespace f4m_14054e1c0 {
extern "C" void FUN_1426f0960(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_14054e1c0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1426f0960(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14054e1c0

// @f4 0x14054e230
namespace f4m_14054e230 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14054e230 {
    uint64_t unk00;
    void* str;
    uint64_t unk10;

    ~Item_14054e230() {
        FUN_141b41e60(&str);
    }
};

struct Page_14054e230 {
    Item_14054e230 items[32];
    Page_14054e230* next;
};

struct ChunkQueue_14054e230 {
    uint64_t unk00;
    Page_14054e230* head;
    Page_14054e230** tailNext;
    Page_14054e230* tail;
    Page_14054e230* freeList;
    Item_14054e230* headPtr;
    Item_14054e230* curItem;
    uint32_t count;

    void PopFrontPage(Page_14054e230* cur, Page_14054e230* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14054e230::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14054e230();
        Page_14054e230* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14054e230* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14054e230

// @f4 0x14054e390
namespace f4m_14054e390 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1405509f0(void* self, uint8_t flag);

struct Cls_14054e390 {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0x20];
    void* f30;
    int32_t f38;
};

extern "C" void FUN_14054e390(Cls_14054e390* self, uint8_t flag)
{
    FUN_141b41e60(static_cast<uint8_t*>(self->f30) + 8);
    uint8_t* end = static_cast<uint8_t*>(self->f08) + 0x300;
    self->f30 = static_cast<uint8_t*>(self->f30) + 0x18;
    if (self->f30 >= end) {
        FUN_1405509f0(self, flag);
    }
    --self->f38;
}
}   // namespace f4m_14054e390

// @f4 0x14054e3f0
namespace f4m_14054e3f0 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
    void FUN_141b41ca0();

    uint8_t bytes[8];
};
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSFixedStringArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_141b41ca0();
        }
        ++item;
    }
}
}   // namespace f4m_14054e3f0

// @f4 0x14054e470
namespace f4m_14054e470 {
// The fixed-string copy constructor.  src: RTTI (BSFixedString)
extern "C" void FUN_141b41d70(void* pDest, const void* pSource);

// The object holding a fixed string and a pointer.  src: reasoned name
struct Object {
    uint8_t m_kField00[0x08];   // +0x00
    void* m_pField08;           // +0x08
};

// Initialises the object when it is present.  src: reasoned name
void FUN_14054e470(Object* self, void* pField08, const void* pName)
{
    if (self == NULL)
        return;

    FUN_141b41d70(self->m_kField00, pName);
    self->m_pField08 = pField08;
}
}   // namespace f4m_14054e470

// @f4 0x14054e570
namespace f4m_14054e570 {
// src: PC_PDB_2019 0x14054e570
void FUN_1426ef070(void* self, const void* str);

struct BSFixedString { uint64_t pad[2]; };
struct IVirtualMachine { uint8_t pad; };

union TypeWord
{
    uint64_t all;
    uint32_t type;
};

struct Variable
{
    uint64_t type;
    uint64_t value;
    void FromString(const BSFixedString& s) { FUN_1426ef070(this, &s); }
};

Variable* FUN_14054e570(Variable* out, const BSFixedString& akValue, IVirtualMachine& arVM)
{
    uint64_t* pv = &out->value;
    Variable* self = out;
    TypeWord t;
    t.all = 0;
    t.type = 2;
    self->type = t.all;
    *pv = 0;
    self->FromString(akValue);
    return out;
}
}   // namespace f4m_14054e570

// @f4 0x14054e600
namespace f4m_14054e600 {
namespace BSScript
{
    class IVirtualMachine;

    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo() : raw(0) {}
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
        enum RawType { kNone = 0, kFloat = 4 };
        RawType GetRawType() const;
    };

    struct Variable
    {
        Variable() : VarType(), uiValue(0) {}
        explicit Variable(const TypeInfo& t) { VarType = t; uiValue = 0; }

        void SetFloat(float f)
        {
            if (VarType.GetRawType() == TypeInfo::kFloat)
                uiValue = *(uint32_t*)&f;
        }

        TypeInfo VarType;       // 0x00
        uint64_t uiValue;       // 0x08
    };

    template <class T> struct TypeTraits;
    template <>
    struct TypeTraits<float>
    {
        static Variable CreateVarFromValue(float akValue, IVirtualMachine& arVM);
    };

    // src: PC_PDB_2019 0x14054e600
    Variable TypeTraits<float>::CreateVarFromValue(float akValue, IVirtualMachine& arVM)
    {
        Variable var(TypeInfo(4));
        var.SetFloat(akValue);
        return var;
    }
}
}   // namespace f4m_14054e600

// @f4 0x14054e650
namespace f4m_14054e650 {
// src: PC_PDB_2019 0x14054e570
void FUN_1426ef070(void* self, const void* str);

struct BSFixedString { uint64_t pad[2]; };
struct IVirtualMachine { uint8_t pad; };

union TypeWord
{
    uint64_t all;
    uint32_t type;
};

struct Variable
{
    uint64_t type;
    uint64_t value;
    void FromString(const BSFixedString& s) { FUN_1426ef070(this, &s); }
};

Variable* FUN_14054e570(Variable* out, const BSFixedString& akValue, IVirtualMachine& arVM)
{
    uint64_t* pv = &out->value;
    Variable* self = out;
    TypeWord t;
    t.all = 0;
    t.type = 2;
    self->type = t.all;
    *pv = 0;
    self->FromString(akValue);
    return out;
}
}   // namespace f4m_14054e650

// @f4 0x14054e690
namespace f4m_14054e690 {
uint32_t FUN_1404de1a0();

struct ValueTag {
    ValueTag() : raw(0) {}
    union {
        uint64_t raw;
        uint32_t kind;
    };
};

struct TaggedValue {
    ValueTag tag;
    uint64_t data;
};

// A kind-5 value whose data is flag when the current mode is 5, else 0.
TaggedValue FUN_14054e690(bool flag) {
    ValueTag tag;
    tag.kind = 5;
    TaggedValue result;
    result.tag = tag;
    result.data = 0;
    if (FUN_1404de1a0() == 5) {
        result.data = flag != false;
    }
    return result;
}
}   // namespace f4m_14054e690

// @f4 0x14054e6f0
namespace f4m_14054e6f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14054e6f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14054e6f0

// @f4 0x14054e730
namespace f4m_14054e730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14054e730(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14054e730

// @f4 0x14054e7f0
namespace f4m_14054e7f0 {
extern "C" void FUN_141b6d030(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14054e7f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_14054e7f0 {
    uint8_t unk00[0x20];
    RefCounted_14054e7f0* unk20;
};

extern "C" void FUN_14054e7f0(void* self, Cls_14054e7f0* obj)
{
    if (obj == nullptr) {
        return;
    }
    RefCounted_14054e7f0* rc = obj->unk20;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    FUN_141b6d030(obj);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14054e7f0

// @f4 0x14054e8a0
namespace f4m_14054e8a0 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};

template <class T, class A> class BSTArray;

template <class DB, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        HkxEntry* pEntry;
        BSFixedString strName;
        uint64_t unk10;
    };
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::HandleEntry HkxHandleEntry;

template <>
class BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> > : public BSTSmallArrayHeapAllocator<48>, public BSTArrayBase {
public:
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// src: PC_PDB_2019 0x14054e8a0
void BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(uint32_t aiStartIndex, uint32_t aiCount) {
    HkxHandleEntry* pItems = local ? (HkxHandleEntry*)&buffer[0] : (HkxHandleEntry*)heap;
    HkxHandleEntry* pItem = &pItems[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
        pItem->strName.~BSFixedString();
        HkxEntry* pEntry = pItem->pEntry;
        if (pEntry) {
            BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = DAT_1438ccfd0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->ReleaseQueue.uiStep + 31;
                pDB->ReleaseQueue.Buckets[ruiPrev & 31].Push(pEntry);
            }
        }
    }
}
}   // namespace f4m_14054e8a0

// @f4 0x14054e940
namespace f4m_14054e940 {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void FUN_14054e940(uint32_t startIdx, uint32_t count);
};

void Container::FUN_14054e940(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace f4m_14054e940

// @f4 0x14054e9a0
namespace f4m_14054e9a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SharedData;
void FUN_14054afd0(SharedData* data);

// Shared, counted data kept on the engine's heap.
struct SharedData {
    ~SharedData() { FUN_14054afd0(this); }

    void operator delete(void* block) { FUN_141b0f2e0(GetMemoryManager(), block, false); }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~SharedData();
            operator delete(this);
        }
    }

    volatile long refCount;
};

// Counted pointer to the shared data.
struct SharedDataPointer {
    ~SharedDataPointer()
    {
        if (data) {
            data->DecRef();
        }
    }

    SharedData* data;
};

// The storage of an array of the pointers.
struct SharedDataArray {
    void FUN_14054e9a0(uint32_t index, uint32_t count);

    SharedDataPointer* data;
};

// Ends count elements starting at an index, dropping their references.
void SharedDataArray::FUN_14054e9a0(uint32_t index, uint32_t count)
{
    SharedDataPointer* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~SharedDataPointer();
        ++item;
    }
}
}   // namespace f4m_14054e9a0

// @f4 0x14054ea20
namespace f4m_14054ea20 {
// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void FUN_1426f0960();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1426f0960();
        ++item;
    }
}
}   // namespace f4m_14054ea20

// @f4 0x14054ea60
namespace f4m_14054ea60 {
void FUN_14054dfb0(void *adjusted, bool value);

void FUN_14054ea60(void *object) {
  FUN_14054dfb0(static_cast<char *>(object) + 0x88, true);
}
}   // namespace f4m_14054ea60

// @f4 0x14054ea70
namespace f4m_14054ea70 {
void FUN_140545910(void* apThis, void* apOut);

void FUN_14054ea70(char* apThis)
{
	char acBuffer[8];
	FUN_140545910(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14054ea70

// @f4 0x14054ea90
namespace f4m_14054ea90 {
// State word of a resource entry. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Handle entry in BSQueuedResourceCollection. // src: PDB 1.10.155
struct HandleEntry
{
    EntryHandle Handle;
    const char* Name;
    uint32_t NextBusy;
};

// BSTSmallArray implementation. // src: PDB 1.10.155
template <class T, size_t N>
struct BSTSmallArray
{
    uint32_t uiUsingInternalBuffer;
    union
    {
        T* pExternal;
        T Buffer[N];
    };
    uint32_t size;

    T* data()
    {
        if (uiUsingInternalBuffer & 0x80000000)
            return Buffer;
        return pExternal;
    }

    T& operator[](size_t aIndex)
    {
        return data()[aIndex];
    }
};

// Collection base and collection types. // src: PDB 1.10.155
struct BSQueuedResourceCollection
{
    char Pad00[0x78];
    uint32_t uiBusyCount;
    char Pad7C[0xC];
    BSTSmallArray<HandleEntry, 2> HandlesA;
    uint32_t BusyList;

    // BSQueuedResourceCollection::DoGetBusyHandleCount // src: PDB 1.10.155
    uint32_t FUN_14054ea90(void* aUnused = nullptr);
};

uint32_t BSQueuedResourceCollection::FUN_14054ea90(void* aUnused)
{
    uint32_t* p_BusyList = &this->BusyList;
    uint32_t BusyList = this->BusyList;
    if (BusyList != (uint32_t)-1)
    {
        do
        {
            ResourceEntry* res = this->HandlesA[BusyList].Handle.pEntry;
            uint32_t state = 0;
            if (res)
            {
                state = res->Ctrl & 0x70000000;
                state += 0xF0000000;
            }
            if (!res || (state & 0xEFFFFFFF) != 0)
            {
                *p_BusyList = this->HandlesA[BusyList].NextBusy;
                --this->uiBusyCount;
            }
            else
            {
                p_BusyList = &this->HandlesA[BusyList].NextBusy;
            }
            BusyList = *p_BusyList;
        } while (BusyList != (uint32_t)-1);
        return this->uiBusyCount;
    }
    else
    {
        return this->uiBusyCount;
    }
}
}   // namespace f4m_14054ea90

// @f4 0x14054eb30
namespace f4m_14054eb30 {
void FUN_1405457f0(void* apThis, int* apValue);

void FUN_14054eb30(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_1405457f0(apThis, &iValue);
}
}   // namespace f4m_14054eb30

// @f4 0x14054eb50
namespace f4m_14054eb50 {
// Reports that this object has no value to give: zero.
int FUN_14054eb50()
{
    return 0;
}
}   // namespace f4m_14054eb50

// @f4 0x14054eb60
namespace f4m_14054eb60 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1438ccfd0;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_14054eb60(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1438ccfd0, field, object->unknown00f);
}
}   // namespace f4m_14054eb60

// @f4 0x14054eb80
namespace f4m_14054eb80 {
struct Writer_14054eb80 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t buffer[0x200];
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t length;
};

uint32_t FUN_141b47920(uint32_t* state, uint8_t* buffer, uint32_t size, uint64_t* out);

static inline void applyFlushResult_14054eb80(uint32_t* state, uint32_t* length, uint32_t result)
{
    *state &= 0x80000000;
    *state |= result;
    *length = 0;
}

uint64_t FUN_14054eb80(Writer_14054eb80* writer, const uint8_t* data, uint64_t count)
{
    uint64_t index = 0;
    uint8_t* dest = writer->buffer + writer->length;

    while (count != 0) {
        --count;
        if (writer->length == 0x200) {
            uint64_t out = 0;
            uint32_t result = FUN_141b47920(&writer->unk210, writer->buffer, 0x200, &out);
            applyFlushResult_14054eb80(&writer->unk210, &writer->length, result);
        }
        *dest++ = data[index];
        ++index;
        ++writer->length;
    }

    return index;
}
}   // namespace f4m_14054eb80

// @f4 0x14054ed30
namespace f4m_14054ed30 {
struct SmallArrayHeader {
    uint32_t FUN_141b47920(void* localStorage, uint64_t count, void** newData);

    uint32_t capacityFlags;
    uint32_t pad04;
    void* heap;
};

struct EventQueue {
    void FUN_14054ed30();

    uint8_t unk00[0x10];
    uint8_t storage[0x200];
    SmallArrayHeader header;
    uint32_t size;
};

// Clears the queue, shrinking back to local storage.
void EventQueue::FUN_14054ed30() {
    if (size) {
        void* newData = 0;
        uint32_t capacity = header.FUN_141b47920(storage, size, &newData);
        header.capacityFlags &= 0x80000000;
        header.capacityFlags |= capacity;
        size = 0;
    }
}
}   // namespace f4m_14054ed30

// @f4 0x14054ed90
namespace f4m_14054ed90 {
extern "C" void FUN_140545700(void* arg1, void* arg2);

extern "C" void FUN_14054ed90(void* self)
{
    void* ptr = self;
    FUN_140545700((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace f4m_14054ed90

// @f4 0x14054edb0
namespace f4m_14054edb0 {
extern "C" void FUN_140545700(void* self, void* ptr);

extern "C" void FUN_14054edb0(void* self, uint8_t flag)
{
    if (flag) {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x100;
        uint8_t* p = base + 0x22600;
        uint64_t count = 0x40;
        do {
            FUN_140545700(p, &base);
            --count;
        } while (count != 0);
    } else {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x100;
        FUN_140545700(base + 0x22600, &base);
    }
}
}   // namespace f4m_14054edb0

// @f4 0x14054ee40
namespace f4m_14054ee40 {
void FUN_140545910(void* apThis, void* apOut);

void FUN_14054ee40(char* apThis)
{
	char acBuffer[8];
	FUN_140545910(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14054ee40

// @f4 0x14054ee60
namespace f4m_14054ee60 {
extern "C" int FUN_1404de1a0(void* self);

struct FUN_14054ee60_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void FUN_14054ee60(FUN_14054ee60_Struct* self, uint8_t flag)
{
    int result = FUN_1404de1a0(self);
    if (result == 5) {
        self->unk08 = (flag != 0) ? 1 : 0;
    }
}
}   // namespace f4m_14054ee60

// @f4 0x14054eea0
namespace f4m_14054eea0 {
struct FUN_14054eea0_Object;
int32_t FUN_1404de1a0(FUN_14054eea0_Object* object);

// Reasoned: stores the float's bits as the value (0x08) when the kind is 4.
struct FUN_14054eea0_Object
{
    void FUN_14054eea0(float value);

    uint64_t unk00;
    uint64_t value; // 0x08
};

void FUN_14054eea0_Object::FUN_14054eea0(float v)
{
    if (FUN_1404de1a0(this) == 4)
        value = *(uint32_t*)&v;
}
}   // namespace f4m_14054eea0

// @f4 0x14054eed0
namespace f4m_14054eed0 {
int FUN_1404de1a0(void*);

void FUN_14054eed0(void* apArg1, uint32_t aValue)
{
    if (FUN_1404de1a0(apArg1) == 3) {
        *(uint64_t*)((uint8_t*)apArg1 + 8) = aValue;
    }
}
}   // namespace f4m_14054eed0

// @f4 0x14054ef20
namespace f4m_14054ef20 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_14054ef20(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14054ef20

// @f4 0x14054ef60
namespace f4m_14054ef60 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_14054ef60(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14054ef60
