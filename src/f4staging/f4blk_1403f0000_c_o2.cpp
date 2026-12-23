// src/f4staging/f4blk_1403f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1403fc730
namespace f4m_1403fc730 {
extern void FUN_1401ac270(void*);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild_1403fc730(void* const* fields) {
    if (void* child = fields[31]) {
        FUN_1401ac270(child);
    }
}
}   // namespace f4m_1403fc730

// @f4 0x1403fc990
namespace f4m_1403fc990 {
struct BaseForm;
struct Cell;
struct InventoryList;
struct LoadedReference;
struct EventSink;
struct ContainerData;

struct EventSinkArray
{
    EventSink** entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct ActorValueEventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    int8_t notificationDepth;
};

struct __declspec(align(16)) ReferenceVector
{
    float x;
    float y;
    float z;
    float alignment;
};

struct ReferencePlacement
{
    ReferenceVector rotation;
    ReferenceVector position;
    BaseForm* baseForm;
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    const void* handleVtable;
    uint32_t referenceCount;
    const void* activeGraphSink;
    const void* animationGraphSink;
    const void* inventoryListSink;
    const void* animationGraphHolder;
    const void* keywordInterface;
    const void* actorValueInterface;
    ActorValueEventSource actorValueEvents;
    Cell* parentCell;
    ReferencePlacement placement;
    LoadedReference* loadedData;
    InventoryList* inventory;
};


ContainerData* FUN_140154b60(BaseForm* form, uint32_t chunk);

typedef void (*ContainerInitializer)(ObjectReference* reference, ContainerData* container);

uint32_t FUN_1403fc990(ObjectReference* reference)
{
    if (!reference->inventory && reference->placement.baseForm)
    {
        const uint32_t containerChunk = 0x544e4343;
        ContainerData* container = FUN_140154b60(reference->placement.baseForm, containerChunk);
        if (container)
        {
            const ContainerInitializer* methods = static_cast<const ContainerInitializer*>(reference->formVtable);
            methods[167](reference, container);
        }
    }
    return reference->inventory ? 1u : 0u;
}
}   // namespace f4m_1403fc990

// @f4 0x1403fc9f0
namespace f4m_1403fc9f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
};


void FUN_1403fc9f0(Object* apArg1)
{
    apArg1->vf168();
}
}   // namespace f4m_1403fc9f0

// @f4 0x1403fca00
namespace f4m_1403fca00 {
struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockValue;

    void FUN_141b10930();
    void FUN_141b10bf0();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct InventoryItem
{
    void* object;
    void* stackData;

    bool FUN_1401a6c20(bool arg);
};

struct InventoryVisitor
{
    void FUN_1401aba00(InventoryItem* item);
};

struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        InventoryItem* ptr;

        iterator(InventoryItem* p) : ptr(p) {}
        InventoryItem& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin()
    {
        InventoryItem* first = 0;
        if (size)
            first = static_cast<InventoryItem*>(data);
        return iterator(first);
    }
    iterator end()
    {
        InventoryItem* last = 0;
        if (size)
            last = static_cast<InventoryItem*>(data) + size;
        return iterator(last);
    }
};

struct InventoryList
{
    uint8_t unk00[0x58];
    InventoryItemArray items;
    uint64_t unk70;
    BSReadWriteLock lock;
};

struct VisitContext
{
    bool includeAll;
    InventoryVisitor* visitor;
};

struct ChangesVisit
{
    void* unk00;
    VisitContext* context;
};

void* FUN_1401a5f80();

struct ContainerChanges
{
    void FUN_14041f160(ChangesVisit& visit);
};

struct ExtraList
{
    ContainerChanges* FUN_140154b60(uint32_t type);
};

struct InventoryOwner
{
    uint8_t unk00[0xe0];
    ExtraList* extraList;
    uint8_t unkE8[0x10];
    InventoryList* inventory;

    void FUN_1403fca00(InventoryVisitor* visitor, bool includeAll);
};

void InventoryOwner::FUN_1403fca00(InventoryVisitor* visitor, bool includeAll)
{
    VisitContext context;
    context.visitor = visitor;
    context.includeAll = includeAll;
    InventoryList* list = inventory;
    if (list)
    {
        ReadLockScope scope = { &list->lock };
        scope.lock->FUN_141b10930();
        for (InventoryItem& item : list->items)
        {
            if (context.includeAll || !item.FUN_1401a6c20(false))
                context.visitor->FUN_1401aba00(&item);
        }
        if (scope.lock)
            scope.lock->FUN_141b10bf0();
    }
    else if (extraList)
    {
        ContainerChanges* changes = extraList->FUN_140154b60(0x544e4343);
        if (changes)
        {
            ChangesVisit visit = { FUN_1401a5f80(), &context };
            changes->FUN_14041f160(visit);
        }
    }
}
}   // namespace f4m_1403fca00

// @f4 0x1403fcb00
namespace f4m_1403fcb00 {
extern "C" void* FUN_140154b60(void* self, uint32_t type);
extern "C" void FUN_1401aba60(void* self);
extern "C" void FUN_1403fca00(void* self, void* a, uint8_t b);

struct Cls_1403fcb00 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x10];
    void* unk_f8;
};

extern "C" void FUN_1403fcb00(void* self, Cls_1403fcb00* obj, uint8_t a, uint8_t b)
{
    if (obj == nullptr) {
        return;
    }
    if (obj->unk_f8 == nullptr && obj->unk_e0 != nullptr) {
        void* r = FUN_140154b60(obj->unk_e0, 0x544e4343U);
        if (r != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xa7])(obj, r);
        }
    }
    void* p = obj->unk_f8;
    if (p != nullptr) {
        if (a != 0) {
            FUN_1401aba60(p);
        }
        FUN_1403fca00(self, obj->unk_f8, b);
    }
}
}   // namespace f4m_1403fcb00

// @f4 0x1403fcbb0
namespace f4m_1403fcbb0 {
struct CALCED_OBJECT
{
    uint8_t unknown000[0x58];
};

namespace BSContainer
{
    enum ForEachResult
    {
    };
}

struct AddCalcedObjectToInventoryFunctor
{
    BSContainer::ForEachResult operator()(const CALCED_OBJECT& object);

    void* unknown000;
    void* unknown008;
    uint8_t unknown010;
};

struct ObjectList
{
    uint8_t unknown000[0x8];
    CALCED_OBJECT* objects;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_1403fcbb0(void* data, const ObjectList* list, uint8_t flag, void* context)
{
    AddCalcedObjectToInventoryFunctor functor;
    uint32_t count = list->count;
    CALCED_OBJECT* ending = 0;
    functor.unknown000 = data;
    functor.unknown008 = context;
    functor.unknown010 = flag;
    CALCED_OBJECT* beginning = 0;
    if (count != 0)
    {
        beginning = list->objects;
        ending = beginning + count;
    }
    for (CALCED_OBJECT* object = beginning; object != ending; ++object)
    {
        if (functor(*object) != (BSContainer::ForEachResult)1)
            break;
    }
}
}   // namespace f4m_1403fcbb0
