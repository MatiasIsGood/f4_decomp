// src/f4staging/f4blk_142430000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424322d0
namespace f4m_1424322d0 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[8];
};

struct Object
{
    Element* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Element* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1424322d0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1424322d0

// @f4 0x142432330
namespace f4m_142432330 {
struct Allocator142432330
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330* DAT_146577eb0;

struct Slot142432330
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330 slots[1];
};

struct Owner142432330
{
    Table142432330* table;
};

void FUN_142432330(Owner142432330* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        DAT_146577eb0->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142432330

// @f4 0x142432390
namespace f4m_142432390 {
struct Allocator142432330_142432390
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142432390* DAT_146577eb0;

struct Slot142432330_142432390
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142432390
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142432390 slots[1];
};

struct Owner142432330_142432390
{
    Table142432330_142432390* table;
};

void FUN_142432390(Owner142432330_142432390* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        DAT_146577eb0->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142432390

// @f4 0x142432400
namespace f4m_142432400 {
struct Allocator142432330_142432400
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142432400* DAT_146577eb0;

struct Slot142432330_142432400
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142432400
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142432400 slots[1];
};

struct Owner142432330_142432400
{
    Table142432330_142432400* table;
};

void FUN_142432400(Owner142432330_142432400* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        DAT_146577eb0->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142432400

// @f4 0x142432460
namespace f4m_142432460 {
extern "C" unsigned __int64 DAT_146577eb0;

// Value held by a hash-set entry; the ref-counted object begins 0x10 bytes in.
struct VectorGlyphValue {
    virtual void firstVirtual() {}
    virtual void secondVirtual() {}
    virtual void releaseValue() {}
};

struct HashEntry {
    unsigned __int64 nextInChain;  // +0x00
    unsigned __int64 reserved;     // +0x08
    void*            value;       // +0x10
};  // sizeof = 0x18

struct HashSetTable {
    unsigned __int64 reserved0;    // +0x00
    unsigned __int64 sizeMask;     // +0x08
    HashEntry        entries[1];   // +0x10
};  // sizeof = 0x10 + entries

struct GlobalHeap {
    void** vtable;                 // +0x00
};

struct GlyphHashSet {
    HashSetTable* pTable;          // +0x00
    void FUN_142432460();
};

void GlyphHashSet::FUN_142432460()
{
    if (pTable != nullptr)
    {
        for (unsigned __int64 i = 0, n = pTable->sizeMask; i <= n; ++i)
        {
            HashEntry* entry = &pTable->entries[i];
            if (entry->nextInChain != (unsigned __int64)-2)
            {
                void* held = entry->value;
                if (held != nullptr)
                {
                    VectorGlyphValue* obj = (VectorGlyphValue*)((char*)held + 0x10);
                    obj->releaseValue();
                }
                entry->nextInChain = (unsigned __int64)-2;
            }
        }

        GlobalHeap* heap = (GlobalHeap*)DAT_146577eb0;
        ((void (__fastcall *)(GlobalHeap*, void*))heap->vtable[12])(heap, pTable);
        pTable = nullptr;
    }
}
}   // namespace f4m_142432460

// @f4 0x142432510
namespace f4m_142432510 {
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode, 127, ...>::~ListAllocBase
// src: PDB 1.10.155

struct MemoryHeapVtbl;

// Scaleform heap object: the first word is the vtable pointer.
struct MemoryHeap {
    const MemoryHeapVtbl* pVtbl;  // 0x00
};

// Virtual table of the heap; the release entry sits at 0x60.
struct MemoryHeapVtbl {
    void* pfn_00[12];                                  // 0x00
    void (*Free)(MemoryHeap* heap, void* pMemory);  // 0x60
};

// One page of the block allocator: the node storage, then the list link.
struct ListAllocPage {
    char Nodes[0x1fc0];
    ListAllocPage* pNext;  // 0x1fc0
};

// Allocator base: a singly linked list of pages.
struct ListAllocBase {
    ListAllocPage* FirstPage;  // 0x00
};

extern "C" MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

void FUN_142432510(ListAllocBase* self)
{
    ListAllocPage* page = self->FirstPage;
    while (page != nullptr) {
        ListAllocPage* pNext = page->pNext;
        DAT_146577eb0->pVtbl->Free(DAT_146577eb0, page);
        page = pNext;
    }
}
}   // namespace f4m_142432510

// @f4 0x142432550
namespace f4m_142432550 {
extern "C" void* DAT_146577eb0;

extern "C" void FUN_142432550(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = DAT_146577eb0;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_142432550

// @f4 0x142432590
namespace f4m_142432590 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_142432590(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = DAT_146577eb0;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_142432590

// @f4 0x1424325d0
namespace f4m_1424325d0 {
extern "C" void* DAT_146577eb0;

extern "C" void FUN_1424325d0(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = DAT_146577eb0;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x1fc0);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1424325d0

// @f4 0x142432610
namespace f4m_142432610 {
extern "C" void* DAT_146577eb0;

extern "C" void FUN_142432610(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = DAT_146577eb0;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_142432610

// @f4 0x142432650
namespace f4m_142432650 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_142432650(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = DAT_146577eb0;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_142432650

// @f4 0x142432740
namespace f4m_142432740 {
struct Member30
{
	char data[0x18];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30 k30;
	Member48 k48;
};
void FUN_1420674f0(void* apThis);
void FUN_1420672e0(void* apThis);
void FUN_14210ead0(Object* apThis);

void FUN_142432740(Object* apThis)
{
	FUN_1420674f0(&apThis->k48);
	FUN_1420672e0(&apThis->k30);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_142432740

// @f4 0x142432790
namespace f4m_142432790 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142f1b1f8[];
void FUN_142423890(Object* apThis);
void FUN_14211e360(void* apThis);
void FUN_14210ead0(Object* apThis);

void FUN_142432790(Object* apThis)
{
	apThis->pVtable = DAT_142f1b1f8;
	FUN_142423890(apThis);
	FUN_14211e360(&apThis->k10);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_142432790

// @f4 0x1424327c0
namespace f4m_1424327c0 {
extern unsigned char DAT_142eeade0[];
void FUN_14213f3f0(void* heap);

struct RefCount_1424327c0 {
    long refCount;
};

struct ReleaseObject_1424327c0 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void Release();
};

struct Heap_1424327c0 {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void Free(void* data);
};

struct DataArray_1424327c0 {
    void* data;
    unsigned char reserved[0x10];
};

struct ImageWord_1424327c0 {
    union {
        void* ptr;
        RefCount_1424327c0* counted;
        ReleaseObject_1424327c0* released;
    };
};

struct ImageData_1424327c0 {
    union {
        struct {
            unsigned char reserved00[0x18];
            RefCount_1424327c0* count;
            unsigned char reserved20[0x20];
            ReleaseObject_1424327c0* fillA;
            ReleaseObject_1424327c0* fillB;
            void* reserved50;
            unsigned char reserved58[0x08];
            unsigned char queue[0x20];
        };
        ImageWord_1424327c0 words[16];
    };
};

struct Fitter_1424327c0 {
    void* vftable;
    unsigned char reserved[0x08];
    unsigned char heap[0x110];
    ~Fitter_1424327c0()
    {
        FUN_14213f3f0(heap);
        vftable = DAT_142eeade0;
    }
};

struct Rasterizer_1424327c0 {
    void* vftable;
    unsigned char heap[0x5c8];
    ~Rasterizer_1424327c0()
    {
        FUN_14213f3f0(heap);
        vftable = DAT_142eeade0;
    }
};

struct GlyphCache_1424327c0 {
    void* refCountVftable;
    unsigned char reserved08[0x08];
    void* cacheBaseVftable;
    void* configVftable;
    unsigned char fields20[0x78];
    ImageData_1424327c0 textures[32];
    unsigned char queue1098[0x70];
    ImageWord_1424327c0 loopAnchor;
    unsigned char fields1110[0xe8];
    ReleaseObject_1424327c0* updateBuffer;
    unsigned char glyphsToUpdate[0x28];
    DataArray_1424327c0 rectsToUpdate;
    unsigned char textLists[0x20];
    void* notifierVftable;
    unsigned char reserved1268[0x08];
    void* fontHandleManager;
    unsigned char fields1278[0x20];
    unsigned char vectorGlyphCache[0x08];
    void* solidFill;
    void* maskFill;
    unsigned char fields12b0[0x108];
    Fitter_1424327c0 fitter;
    Rasterizer_1424327c0 rasterizer;
    DataArray_1424327c0 rasterData;
    DataArray_1424327c0 rasterDataSrc;
    DataArray_1424327c0 knockOutCopy;
    unsigned char reserved1af0[0x08];
    DataArray_1424327c0 blurStack;
    DataArray_1424327c0 blurSum;
    unsigned char heap1[0x28];
    unsigned char heap2[0x28];
    void* strokerVftable;
    unsigned char strokerRest[0x50];
    void* tmpPath1Vftable;
    unsigned char tmpPath1Rest[0x58];
    void* tmpPath2Vftable;
};

extern unsigned char DAT_142f1b1b8[];
extern unsigned char DAT_142f1b1c0[];
extern unsigned char DAT_142f1b1d0[];
extern unsigned char DAT_142eeade0[];
extern unsigned char DAT_142f1b000[];
extern unsigned char DAT_142f1b020[];
extern unsigned char DAT_142f1ae90[];
extern Heap_1424327c0* DAT_146577eb0;

void FUN_142434940(GlyphCache_1424327c0* cache);
void FUN_14213f3f0(void* heap);
void FUN_14210ecb0(void* object);
void FUN_14210ec90(void* object);
void FUN_142432460(void* hashSet);
void FUN_142433b10(void* array);
void FUN_142432a30(void* queue);
void FUN_14213d880(ImageData_1424327c0* image);
void FUN_14210ead0(GlyphCache_1424327c0* cache);

void FUN_1424327c0(GlyphCache_1424327c0* cache)
{
    cache->refCountVftable = DAT_142f1b1b8;
    cache->cacheBaseVftable = DAT_142f1b1c0;
    cache->configVftable = DAT_142f1b1d0;
    FUN_142434940(cache);

    cache->tmpPath2Vftable = DAT_142eeade0;
    cache->tmpPath1Vftable = DAT_142eeade0;
    cache->strokerVftable = DAT_142eeade0;
    FUN_14213f3f0(&cache->heap2);
    FUN_14213f3f0(&cache->heap1);

    DAT_146577eb0->Free(cache->blurSum.data);
    DAT_146577eb0->Free(cache->blurStack.data);
    DAT_146577eb0->Free(cache->knockOutCopy.data);
    DAT_146577eb0->Free(cache->rasterDataSrc.data);
    DAT_146577eb0->Free(cache->rasterData.data);

    cache->rasterizer.~Rasterizer_1424327c0();
    cache->fitter.~Fitter_1424327c0();

    if (cache->maskFill)
        FUN_14210ecb0(cache->maskFill);
    if (cache->solidFill)
        FUN_14210ecb0(cache->solidFill);

    FUN_142432460(&cache->vectorGlyphCache);

    if (cache->fontHandleManager)
        FUN_14210ec90(cache->fontHandleManager);

    void* updateData = cache->rectsToUpdate.data;
    cache->notifierVftable = DAT_142f1b000;
    DAT_146577eb0->Free(updateData);

    FUN_142433b10(&cache->glyphsToUpdate);

    if (cache->updateBuffer)
        cache->updateBuffer->Release();

    FUN_142432a30(&cache->queue1098);

    int index = 31;
    ImageWord_1424327c0* slot = &cache->loopAnchor;
    for (; index >= 0; --index) {
        slot -= 16;
        if (slot[0].counted)
            FUN_14210ecb0(slot[0].counted);
        if (slot[-1].released)
            slot[-1].released->Release();
        if (slot[-2].released)
            slot[-2].released->Release();
        FUN_14213d880(reinterpret_cast<ImageData_1424327c0*>(slot - 10));
        RefCount_1424327c0* count = slot[-7].counted;
        if (count && _InterlockedDecrement(&count->refCount) == 0)
            DAT_146577eb0->Free(count);
    }

    cache->configVftable = DAT_142f1b020;
    cache->cacheBaseVftable = DAT_142f1ae90;
    FUN_14210ead0(cache);
}
}   // namespace f4m_1424327c0

// @f4 0x142432a00
namespace f4m_142432a00 {
extern void* DAT_142eeade0[];
void FUN_14213f3f0(void* apThis);

void FUN_142432a00(void** apThis)
{
	FUN_14213f3f0(apThis + 2);
	*apThis = DAT_142eeade0;
}
}   // namespace f4m_142432a00

// @f4 0x142432a30
namespace f4m_142432a30 {
class HandleManager_1424339b0;

class MemoryManager_142432a30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_142432a30;
extern HandleManager_1424339b0* DAT_146577eb0;

void FUN_1423271e0(void* object);

struct NodeFE0_142432a30 {
    uint8_t unk00[0xfe0];       
    NodeFE0_142432a30* next;    
};

struct Node1FC0_142432a30 {
    uint8_t unk00[0x1fc0];      
    Node1FC0_142432a30* next;   
};

struct Node3398_142432a30 {
    uint8_t unk00[0x3398];      
    Node3398_142432a30* next;   
};

struct Slot_142432a30 {
    int64_t key;                
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Table_142432a30 {
    uint64_t unk00;             
    uint64_t lastIndex;         
    Slot_142432a30 slots[1];    
};

struct Object_142432a30 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    Node3398_142432a30* unk20;     
    uint64_t unk28;                
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint64_t unk50;                
    uint64_t unk58;                
    uint64_t unk60;                
    uint64_t unk68;                
    uint64_t unk70;                
    uint64_t unk78;                
    uint64_t unk80;                
    uint64_t unk88;                
    uint64_t unk90;                
    uint64_t unk98;                
    uint64_t unkA0;                
    uint64_t unkA8;                
    uint64_t unkB0;                
    uint64_t unkB8;                
    void* unkC0;                   
    Node1FC0_142432a30* unkC8;     
    uint64_t unkD0;                
    uint64_t unkD8;                
    uint64_t unkE0;                
    uint64_t unkE8;                
    void* unkF0;                   
    uint64_t unkF8;                
    uint64_t unk100;               
    Table_142432a30* table108;     
    uint64_t unk110;               
    NodeFE0_142432a30* unk118;     
};

void FUN_142432a30(Object_142432a30* object)
{
    NodeFE0_142432a30* node = object->unk118;
    while (node) {
        NodeFE0_142432a30* next = node->next;
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&DAT_146577eb0)))->unk60(node);
        node = next;
    }

    if (object->table108) {
        uint64_t last = object->table108->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            if (object->table108->slots[index].key != -2)
                object->table108->slots[index].key = -2;
        }
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&DAT_146577eb0)))->unk60(object->table108);
        object->table108 = 0;
    }

    ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&DAT_146577eb0)))->unk60(object->unkF0);

    Node1FC0_142432a30* other = object->unkC8;
    while (other) {
        Node1FC0_142432a30* next = other->next;
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&DAT_146577eb0)))->unk60(other);
        other = next;
    }

    if (object->unkC0)
        FUN_1423271e0(object->unkC0);

    Node3398_142432a30* tail = object->unk20;
    while (tail) {
        Node3398_142432a30* next = tail->next;
        ((MemoryManager_142432a30*)(*reinterpret_cast<HandleManager_142432a30**>(&DAT_146577eb0)))->unk60(tail);
        tail = next;
    }
}
}   // namespace f4m_142432a30

// @f4 0x142432b50
namespace f4m_142432b50 {
class Type_146577eb0;
struct Object;

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_14210eae0(Object*);

void FUN_142432b50(Object* apThis)
{
	unsigned __int64 v0 = apThis->u10;
	DAT_146577eb0->V12(v0);
	FUN_14210eae0(apThis);
}
}   // namespace f4m_142432b50

// @f4 0x142432b80
namespace f4m_142432b80 {
class Type_146577eb0;
struct Object;

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct Member30_Object
{
	char data[0x18];
};

struct Member48_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member48_Object k48;
	unsigned __int64 u60;
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_1420674f0(void*);
void FUN_1420672e0(void*);
void FUN_14210ead0(Object*);

void FUN_142432b80(Object* apThis)
{
	unsigned __int64 v0 = apThis->u60;
	DAT_146577eb0->V12(v0);
	FUN_1420674f0(&apThis->k48);
	FUN_1420672e0(&apThis->k30);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_142432b80

// @f4 0x142432be0
namespace f4m_142432be0 {
uint64_t FUN_14213d880(uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
class DispatchInterface142432be0_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142432be0_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface142432be0_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14210ecb0(uint64_t);

extern uint64_t DAT_146577eb0;

struct ObservedLayout1 {
    uint8_t unknown0[56];
    uint64_t field38;
    uint8_t unknown40[32];
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
};

uint64_t FUN_142432be0(const ObservedLayout1* typed1)
{
    const uint64_t value91 = typed1->field70;
    if (!(value91 == 0)) {
        FUN_14210ecb0(value91);
    }
    const uint64_t value231 = typed1->field68;
    if (!(value231 == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<DispatchInterface142432be0_23*>(value231)->Invoke();
    }
    const uint64_t value381 = typed1->field60;
    if (!(value381 == 0)) {
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
        reinterpret_cast<DispatchInterface142432be0_32*>(value381)->Invoke();
    }
    const uint64_t callResult571 = FUN_14213d880(reinterpret_cast<uintptr_t>(typed1) + 0x20);
    const uint64_t value621 = typed1->field38;
    if (value621 == 0) {
        return callResult571;
    } else {
        const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At0*>(value621)->value));
        if (atomicValue711 != 0) {
            return callResult571;
        } else {
            const uint64_t value761 = DAT_146577eb0;
            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value761);
            return reinterpret_cast<DispatchInterface142432be0_5b*>(value761)->Invoke(value621);
        }
    }
}
}   // namespace f4m_142432be0

// @f4 0x142432c60
namespace f4m_142432c60 {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	Member18_Object k18;
	unsigned __int64 u48;
	unsigned __int64 u50;
};

extern char DAT_142f1af88[];
extern char DAT_142f1af90[];
extern char DAT_142ec96e0[];
extern char DAT_142ec96f0[];
extern char DAT_142ec95f0[];
void FUN_14210ecb0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);
void FUN_14236ee60(void*);
void FUN_14210ead0(Object*);

void FUN_142432c60(Object* apThis)
{
	apThis->p0 = DAT_142f1af88;
	apThis->p10 = DAT_142f1af90;
	unsigned __int64 v0 = apThis->u50;
	if (v0)
	{
	FUN_14210ecb0(v0);
	}
	unsigned __int64 v1 = apThis->u48;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	apThis->p0 = DAT_142ec96e0;
	apThis->p10 = DAT_142ec96f0;
	FUN_14236ee60(&apThis->k18);
	apThis->p10 = DAT_142ec95f0;
	FUN_14210ead0(apThis);
}
}   // namespace f4m_142432c60

// @f4 0x142432d10
namespace f4m_142432d10 {
// src: reasoned name. Resizes the destination buffer then copies the source bytes.
void FUN_1421d9b20(void* dst, uint64_t size);

struct ByteBuf
{
    unsigned char* data;  // 0x00
    uint64_t size;        // 0x08
};
ByteBuf* FUN_142432d10(ByteBuf* dst, ByteBuf* src)
{
    FUN_1421d9b20(dst, src->size);
    for (uint64_t i = 0; i < dst->size; i++)
        dst->data[i] = src->data[i];
    return dst;
}
}   // namespace f4m_142432d10

// @f4 0x142432d60
namespace f4m_142432d60 {
// Growable byte buffer: data pointer and byte count.
struct ByteBuffer
{
    uint8_t* data;
    size_t size;  // 0x08
};

void FUN_1421d9b20(ByteBuffer* buffer, size_t size);

// Assignment: resizes to other's size and copies its bytes.
ByteBuffer* FUN_142432d60(ByteBuffer* buffer, const ByteBuffer* other)
{
    FUN_1421d9b20(buffer, other->size);
    for (size_t i = 0; i < buffer->size; ++i)
        buffer->data[i] = other->data[i];
    return buffer;
}
}   // namespace f4m_142432d60

// @f4 0x142432db0
namespace f4m_142432db0 {
struct Cls_142432db0 {
    void* ptr;
};

extern "C" void* FUN_142432db0(Cls_142432db0* self, Cls_142432db0* other)
{
    void* p = other->ptr;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[1])(static_cast<uint8_t*>(p) + 0x10);
    }
    void* q = self->ptr;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(q) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[2])(static_cast<uint8_t*>(q) + 0x10);
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace f4m_142432db0

// @f4 0x142432e00
namespace f4m_142432e00 {
struct RefCounted_142432e00
{
    virtual void Dummy0();
    virtual void IncRef();
    virtual void DecRef();
};

struct Holder_142432e00
{
    RefCounted_142432e00* object;
};

struct Target_142432e00
{
    void* vtbl;
    void* pad;
    RefCounted_142432e00 sub;   // +0x10
};

Holder_142432e00* FUN_142432e00(Holder_142432e00* self, Target_142432e00* newObj)
{
    if (newObj)
        newObj->sub.IncRef();
    Target_142432e00* old = (Target_142432e00*)self->object;
    if (old)
        old->sub.DecRef();
    self->object = (RefCounted_142432e00*)newObj;
    return self;
}
}   // namespace f4m_142432e00

// @f4 0x142432e50
namespace f4m_142432e50 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142432e50(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142432e50(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142432e50

// @f4 0x142432e90
namespace f4m_142432e90 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142432e90(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142432e90(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142432e90

// @f4 0x142432ed0
namespace f4m_142432ed0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142432ed0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142432ed0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142432ed0

// @f4 0x142432f10
namespace f4m_142432f10 {
struct RefCounted_1420709d0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct Holder_1420709d0 {
    RefCounted_1420709d0* ptr;
};

extern "C" Holder_1420709d0* FUN_142432f10(Holder_1420709d0* self, RefCounted_1420709d0* value)
{
    RefCounted_1420709d0* old = self->ptr;
    if (old != nullptr) {
        old->Release();
    }
    self->ptr = value;
    return self;
}
}   // namespace f4m_142432f10

// @f4 0x142432f50
namespace f4m_142432f50 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_142432f50(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142432f50

// @f4 0x142432f90
namespace f4m_142432f90 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_142432f90(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142432f90
