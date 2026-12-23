// src/f4staging/f4blk_1402b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x1402b80d0
namespace f4m_1402b80d0 {
struct ScatterTableEntry1402b80d0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1402b80d0* next;
};

struct ScatterTable1402b80d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1402b80d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1402b80d0(ScatterTable1402b80d0* table, ScatterTableEntry1402b80d0* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1402b80d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1402b80d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1402b80d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402b80d0

// @f4 0x1402b8200
namespace f4m_1402b8200 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    volatile long refCount;
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

namespace BSDismember {
struct SeveredLimbData {
    NiPointer<NiAVObject> limb;
    NiTransform localTransform, worldTransform;
    NiPoint4 linearVelocity, angularVelocity;
    unsigned char flags;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator : public BSTArrayHeapAllocator {};
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};
typedef BSDismember::SeveredLimbData Limb;
template <> template <>
// src: PC_PDB_2019 0x1402b8200
void BSTArray<Limb, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const Limb&>(
    unsigned aiStartIndex, unsigned aiCount, const Limb& aP0)
{
    Limb *next = static_cast<Limb*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Limb(aP0);
}
}   // namespace f4m_1402b8200

// @f4 0x1402b82e0
namespace f4m_1402b82e0 {
struct Ref { void* v; long ref; };
struct C { Ref** arr; };
void FUN_1402b82e0(C* self, uint32_t idx, uint32_t n, Ref* p)
{
    Ref** slot = self->arr + idx;
    if (!n) return;
    uint64_t cnt = n;
    for (; cnt; --cnt) {
        if (slot) {
            *slot = p;
            if (p) _InterlockedIncrement(&p->ref);
        }
        ++slot;
    }
}
}   // namespace f4m_1402b82e0

// @f4 0x1402b8310
namespace f4m_1402b8310 {
// src: PC_PDB_2019 0x1402b8310

struct HavokBodySaveLoad {
    uint64_t data[7];
};

struct BSTObjectArenaHeapAlloc {};

struct BSTObjectArenaScrapAlloc {
    void* pScrapHeap;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    struct const_iterator {
        char* pPos;
        Page* pPage;

        const_iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }

        const_iterator& operator++() {
            char* endBuf = pPage->cBuffer + BufferSizeC;
            pPos += sizeof(T);
            if (pPos >= endBuf) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        bool operator!=(const const_iterator& o) const { return pPos != o.pPos; }
    };

    const_iterator begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? end()
            : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    const_iterator end() const {
        char* pos = pCurrAddPos;
        if (pCurr) {
            char* endBuf = pCurr->cBuffer + BufferSizeC;
            if (pos >= endBuf && pCurr->pNext) {
                pos = pCurr->pNext->cBuffer;
            }
        }
        return const_iterator(pos, 0);
    }

    __forceinline void FreeHeadPage() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = next;
    }

    __forceinline void PopFront() {
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage();
        }
        --Size;
    }

    __forceinline void Clear() {
        while (Size != 0) {
            PopFront();
        }
        while (pHead != 0) {
            FreeHeadPage();
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    uint32_t Add(const T& arItem);

    template <class DestAllocT, uint32_t DestPageCount>
    void CopyTo(BSTObjectArena<T, DestAllocT, DestPageCount>& arDestObjectArena) const;
};

template <>
template <>
void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<
    BSTObjectArenaHeapAlloc,
    16>(
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& arDestObjectArena) const {
    arDestObjectArena.Clear();
    for (const HavokBodySaveLoad& item : *this) {
        arDestObjectArena.Add(item);
    }
}
}   // namespace f4m_1402b8310

// @f4 0x1402b8490
namespace f4m_1402b8490 {
struct Bound
{
    uint32_t limit;
};

struct Block
{
    uint32_t values[0x20];
    Block* next;
};

struct Object
{
    uint8_t unknown000[8];
    Block* block;
    uint8_t unknown010[0x20];
    uint32_t* current;
    uint32_t count;
};

uint32_t FUN_1402b8490(Object* object, Bound* bounds[2])
{
    Block* block = object->block;
    uint32_t remaining = object->count;
    uint32_t* current = object->current;
    uint32_t* end = block->values + 0x20;

    while (remaining != 0)
    {
        Bound* lower = bounds[0];
        uint32_t value = *current;
        --remaining;
        if (lower->limit == (uint32_t)-1 || value < lower->limit)
            lower->limit = value;

        Bound* upper = bounds[1];
        if (upper->limit == (uint32_t)-1 || value > upper->limit)
            upper->limit = value;

        ++current;
        if (current >= end)
        {
            block = block->next;
            if (block != NULL)
            {
                current = block->values;
                end = block->values + 0x20;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402b8490

// @f4 0x1402b8510
namespace f4m_1402b8510 {
struct Item;
struct Context;

uint32_t FUN_1402b4a20(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402b8510(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402b4a20(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402b8510

// @f4 0x1402b8580
namespace f4m_1402b8580 {
// Element type of the pointer array and the context handed to the per-element
// worker; both are opaque here.
struct Element;
struct Context;

// Per-element worker: processes one element, returns 1 to continue the scan.
int FUN_1402b3290(Context* context, Element* element);

// Pointer array: block at +0x00, element count at +0x10.
struct ElementArray {
    Element** data;   // +0x00
    void* allocator;  // +0x08
    uint32_t size;    // +0x10

    bool empty() const { return size == 0; }
    Element** begin() const { return empty() ? 0 : data; }
    Element** end() const { return empty() ? 0 : data + size; }
};

// Calls FUN_1402b3290 on every element until one returns something other
// than 1, and returns that value; an empty array or an all-1 array yields 1.
int FUN_1402b8580(ElementArray* self, Context* context)
{
    Element** it = self->begin();
    Element** end = self->end();
    int result = 1;
    while (it != end && (result = FUN_1402b3290(context, *it)) == 1) {
        ++it;
    }
    return result;
}
}   // namespace f4m_1402b8580

// @f4 0x1402b86c0
namespace f4m_1402b86c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b3d10(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b86c0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b3d10(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b86c0

// @f4 0x1402b8730
namespace f4m_1402b8730 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult FUN_1402b7380(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult FUN_1402b8730(const SceneEntries* collection, SceneVisitor* visitor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = FUN_1402b7380(visitor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402b8730

// @f4 0x1402b87a0
namespace f4m_1402b87a0 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint32_t value);
};

struct Node
{
    Element* elements[0x10];
    Node* next;
};

struct Container
{
    Node* node;
    uint8_t unknown008[0x20];
    Element** element;
    uint32_t count;
};

uint32_t FUN_1402b87a0(Container* container)
{
    Node* node = container->node;
    uint32_t count = container->count;
    Element** element = container->element;
    Element** end = node->elements + 0x10;

    while (count != 0)
    {
        Element* current = *element;
        --count;
        current->unknown168(0);
        ++element;
        if (element >= end)
        {
            node = node->next;
            if (node != 0)
            {
                element = node->elements;
                end = node->elements + 0x10;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402b87a0

// @f4 0x1402b8820
namespace f4m_1402b8820 {
struct BSFixedString_1402b8820
{
    void* m_data;
};

struct Secondary_1402b8820
{
    uint8_t  unk00[0x128];
    void**   targets;   // +0x128
    uint16_t unk130;    // +0x130
    uint16_t count;     // +0x132
};

struct Visual_1402b8820;

struct Obj_1402b8820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Secondary_1402b8820* GetSecondary();  // +0x20
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Visual_1402b8820* GetVisual();        // +0x40
};

struct Entry_1402b8820
{
    Obj_1402b8820* object;  // +0x00
    bool           flag;    // +0x08
    uint8_t        pad[7];
};

struct Node_1402b8820
{
    Entry_1402b8820 entries[16];
    Node_1402b8820* next;   // +0x100
};

struct List_1402b8820
{
    Node_1402b8820*  head;       // +0x00
    uint8_t          unk08[0x20];
    Entry_1402b8820* current;    // +0x28
    uint32_t         remaining;  // +0x30
};

struct Handle_1402b8820
{
    uint32_t value;
};

struct TaskQueue_1402b8820;

extern BSFixedString_1402b8820 DAT_1458e29e8;
extern TaskQueue_1402b8820* DAT_145ac64f0;

extern "C" void* FUN_141b97a10(Visual_1402b8820* object, const BSFixedString_1402b8820& name);
extern "C" void  FUN_1402ad560(void* data, uint32_t limb);
extern "C" uint32_t FUN_1402bae30(void* target, bool* detachFlag);
extern "C" void  FUN_140d58c80(TaskQueue_1402b8820* queue, Handle_1402b8820* handle,
                               Obj_1402b8820* object, bool flag);

// src: PC_PDB_2019 0x1402b8820
int FUN_1402b8820(List_1402b8820* list, uint32_t** source)
{
    Node_1402b8820* node = list->head;
    uint32_t remaining = list->remaining;
    Entry_1402b8820* entry = list->current;
    Entry_1402b8820* end = node->entries + 16;

    while (remaining != 0)
    {
        Obj_1402b8820* object = entry->object;
        bool detach = false;
        memset(&detach, 0, 1);
        --remaining;
        uint32_t limb = 0;

        if (object != 0)
        {
            Visual_1402b8820* visual = object->GetVisual();
            if (visual != 0)
            {
                void* data = FUN_141b97a10(visual, DAT_1458e29e8);
                if (data != 0)
                {
                    do
                    {
                        FUN_1402ad560(data, limb);
                        ++limb;
                    } while (limb < 16);
                }
            }
            else
            {
                Secondary_1402b8820* secondary = object->GetSecondary();
                if (secondary != 0)
                {
                    uint32_t count = secondary->count;
                    uint32_t index = 0;
                    if (count != 0)
                    {
                        uintptr_t offset = 0;
                        do
                        {
                            if (limb == 1)
                                break;
                            void** base = secondary->targets;
                            void* target = *(void**)((char*)base + offset);
                            limb = FUN_1402bae30(target, &detach);
                            ++index;
                            offset += sizeof(void*);
                        } while (index < count);
                    }
                }
            }
        }

        {
            Handle_1402b8820 handle;
            handle.value = source[0][0];
            FUN_140d58c80(DAT_145ac64f0, &handle, entry->object, entry->flag);
        }
        ++entry;
        if (entry >= end)
        {
            node = node->next;
            if (node != 0)
            {
                entry = node->entries;
                end = node->entries + 16;
            }
        }
    }

    return 1;
}
}   // namespace f4m_1402b8820

// @f4 0x1402b89a0
namespace f4m_1402b89a0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b1da0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b89a0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b1da0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b89a0

// @f4 0x1402b8a10
namespace f4m_1402b8a10 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult FUN_1402b7290(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult FUN_1402b8a10(const SceneEntries* collection, SceneVisitor* visitor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = FUN_1402b7290(visitor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402b8a10

// @f4 0x1402b8a80
namespace f4m_1402b8a80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b3580(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b8a80(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b3580(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8a80

// @f4 0x1402b8af0
namespace f4m_1402b8af0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b4200(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b8af0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b4200(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8af0

// @f4 0x1402b8b60
namespace f4m_1402b8b60 {
// BSTArray<BSDismember::DismemberCSData*,BSTArrayHeapAllocator>::ForEach<<lambda_c90618e4b80914671ef5f5fa35f54d2d> >
// src: PC_PDB_2019 0x1402b8b60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSGraphics {
class StructuredBuffer;
class Renderer
{
public:
    bool IsBufferWritePending(StructuredBuffer& arBuffer);
};
}
extern BSGraphics::Renderer DAT_1461e0900; // BSGraphics::Renderer instance

namespace BSDismember {
struct DismemberCSData
{
    char pad[0x100];
    BSGraphics::StructuredBuffer* pBuffer; // +0x100
};
}

// lambda: [&iPending](BSDismember::DismemberCSData* apData)
struct Lambda_1402b8b60
{
    int& riPending;
    BSContainer::ForEachResult operator()(BSDismember::DismemberCSData* apData) const
    {
        riPending = DAT_1461e0900.IsBufferWritePending(*apData->pBuffer);
        return (BSContainer::ForEachResult)(riPending == 0);
    }
};

struct DataArray_1402b8b60
{
    BSDismember::DismemberCSData** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    BSDismember::DismemberCSData* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BSDismember::DismemberCSData* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult FUN_1402b8b60(const Lambda_1402b8b60& functor) const;
};

BSContainer::ForEachResult DataArray_1402b8b60::FUN_1402b8b60(const Lambda_1402b8b60& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSDismember::DismemberCSData* const* it = begin(), *const* last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8b60

// @f4 0x1402b8c70
namespace f4m_1402b8c70 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1402b36f0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1402b8c70(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1402b36f0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8c70

// @f4 0x1402b8ce0
namespace f4m_1402b8ce0 {
struct Item;
struct Context;

uint32_t FUN_1402b4b90(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402b8ce0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402b4b90(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402b8ce0

// @f4 0x1402b8d50
namespace f4m_1402b8d50 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

struct NiMatrix3 {  // src: PDB 1.10.155
    float m_pEntry[3][4];
};

struct NiTransform {  // src: PDB 1.10.155
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// One severed limb the manager spawned for a cut.  src: PDB 1.10.155
struct SeveredLimbData {
    void* spLimb;  // NiPointer<BSSubIndexTriShape>
    void* padOwner;
    __declspec(align(16)) NiTransform kSharedBoneXForm;
    NiTransform kOriginOffset;
    NiPoint3 f3CutPos;
    NiPoint3 f3CutDir;
    bool bMeatCollar;
    char padEnd[23];
};

// BSTArray<SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>  src: PDB 1.10.155
class SeveredLimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SeveredLimbData* begin() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data);
        }
        return p;
    }

    SeveredLimbData* end() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data) + size;
        }
        return p;
    }
};

// The cut lambda the caller visits the limbs with.  src: PDB 1.10.155
struct CutVisitor {
};

BSContainer::ForEachResult FUN_1402b6f20(CutVisitor* visitor, SeveredLimbData* limb);

// BSTArray<SeveredLimbData, ...>::ForEach<cut lambda>  src: PDB 1.10.155
BSContainer::ForEachResult FUN_1402b8d50(SeveredLimbArray* limbs, CutVisitor* visitor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SeveredLimbData*it = limbs->begin(), *itEnd = limbs->end(); it != itEnd; ++it) {
        result = FUN_1402b6f20(visitor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8d50

// @f4 0x1402b8e00
namespace f4m_1402b8e00 {
class NiRTTI;
class BSDismemberSkinInstance;

extern const NiRTTI DAT_145c08f18;   // the RTTI the visit skips (no map name)

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class Actor
{
public:
    bool IsSkinnedToLimb(NiAVObject* apObject, unsigned char aucLimb);
};

class BSDismember
{
public:
    char cPad00[0x50];
    NiAVObject* pSkipObject;   // 0x50
};

struct DismemberLimbData
{
    char cPad000[0x120];
    unsigned char ucLimb;   // 0x120
};

// The closure of the geometry visit's lambda (<lambda_e74b430e2a980466f22f9ed28213d61e>; it captures nothing).
struct lambda_e74b430e2a980466f22f9ed28213d61e
{
};
void FUN_1402baef0(NiAVObject* apObject, const lambda_e74b430e2a980466f22f9ed28213d61e& aFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda_e74b...> (no map name)

// The closure of the BSDismember.cpp lambda this visit runs (captures this, the actor and the limb data by reference).
struct lambda_1047db3c21be5c664b63f20e9170f61d
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild != pThis->pSkipObject && apChild->GetRTTI() != &DAT_145c08f18)
        {
            const unsigned char ucLimb = rpLimbData->ucLimb;
            if (rpActor->IsSkinnedToLimb(apChild, ucLimb))
                FUN_1402baef0(apChild, lambda_e74b430e2a980466f22f9ed28213d61e());
        }
        return BSContainer::kContinue;
    }

    BSDismember* pThis;
    Actor*& rpActor;
    DismemberLimbData*& rpLimbData;
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad008[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1402b8e00
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_1047db3c21be5c664b63f20e9170f61d>(
    const lambda_1047db3c21be5c664b63f20e9170f61d& aFunctor) const;
}   // namespace f4m_1402b8e00

// @f4 0x1402b8eb0
namespace f4m_1402b8eb0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_ba8e1b116edc8d46e41cf1772067fdd2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1402b8eb0(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

namespace bhkUtilFunctions {
// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld  // src: modding community (Buffout 4 PDB)
void FUN_141d8bcd0(NiAVObject& object);
}

// _lambda_ba8e1b116edc8d46e41cf1772067fdd2_: takes the physics of each child out of the world (its type has no name in
// C++).
struct RemovePhysicsBa8e1b11 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        if (child->collisionObject.get()) {
            bhkUtilFunctions::FUN_141d8bcd0(*child);
            removed = true;
        }
        return BSContainer::kContinue;
    }

    bool& removed;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_1402b8eb0<RemovePhysicsBa8e1b11>(RemovePhysicsBa8e1b11& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_1402b8eb0

// @f4 0x1402b8f20
namespace f4m_1402b8f20 {
class NiNode;

namespace BSDismember
{
    class FindRootFunctor
    {
    public:
        bool FUN_1402bee90(NiNode* node);
    };
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

struct NiChildArray
{
    const void* const* vtable;  // 00
    NiAVObject** base;          // 08
    uint16_t maxSize;           // 10
    uint16_t size;              // 12
    uint16_t freeIndex;         // 14
    uint16_t growBy;            // 16
};

struct CountRootsFunctor
{
    BSDismember::FindRootFunctor* finder;  // 00
    int* count;                            // 08

    void operator()(NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && finder->FUN_1402bee90(node))
            ++*count;
    }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiChildArray children;  // 120

    int FUN_1402b8f20(CountRootsFunctor& functor);
};

// Visits every child node with the functor.
int NiNode::FUN_1402b8f20(CountRootsFunctor& functor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= children.size)
            done = true;
        else
        {
            NiAVObject* child = children.base[i];
            if (child)
                functor(child);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_1402b8f20

// @f4 0x1402b8fa0
namespace f4m_1402b8fa0 {
class NiNode;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// The vtables of the scrap allocator's array functor and of its base.
extern const char DAT_142c49db8;   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'
extern const char DAT_142c496c8;   // BSTArrayBase::IAllocatorFunctor::`vftable'

// The scrap allocator's array functor as its two words. The shared header's functor has no destructor, so the
// base vtable reset the functor's destruction leaves behind is written out here.
struct ScrapAllocatorFunctor {
    const void* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        ScrapAllocatorFunctor functor;
        functor.pVtable = &DAT_142c49db8;
        functor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiCapacity, sizeof(T));
        functor.pVtable = &DAT_142c496c8;
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(pData) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual NiNode* IsNode() const;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t i) const { return m_pBase[i]; }
};

class NiNode;

namespace BSDismember {
    class CloneBoneFunctor {
        NiNode* DoClone(NiNode* apNode, bool abFlagA, bool abFlagB);
        friend struct CloneChildren;
    };

    // The lambda of CloneBoneFunctor that clones each child node into the result array.
    struct CloneChildren {
        CloneBoneFunctor* pThis;
        bool* pFlagA;
        bool* pFlagB;
        bool* pFlagC;
        BSScrapArray<NiNode*>* pClones;

        BSContainer::ForEachResult operator()(NiNode* apChild) const {
            NiNode* pClone = pThis->DoClone(apChild, *pFlagB | *pFlagA, *pFlagC);
            if (pClone) {
                pClones->Add(pClone);
            }
            return BSContainer::kContinue;
        }
    };
}

class NiNode : public NiAVObject {
public:
    // ForEachChild<lambda>, instantiated for the clone lambda (the lambda's name cannot be written).
    BSContainer::ForEachResult FUN_1402b8fa0(const BSDismember::CloneChildren& aFunctor) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b8fa0
// NiNode::ForEachChild<<lambda_cca81bb2faf6195e0aeb7312a7cff533> >
BSContainer::ForEachResult NiNode::FUN_1402b8fa0(const BSDismember::CloneChildren& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= m_kChildren.GetSize()) break;
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild) {
            NiNode* pNode = pChild->IsNode();
            if (pNode) {
                eResult = aFunctor(pNode);
            }
        }
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}
}   // namespace f4m_1402b8fa0
