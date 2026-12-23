// src/f4staging/f4blk_140ba0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140baf060
namespace f4m_140baf060 {
uint32_t FUN_140089600(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140baf060(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140089600(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140baf060

// @f4 0x140baf0e0
namespace f4m_140baf0e0 {
// The script object whose name is looked up; only its name accessor is used here.
class ScriptObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetName();  // slot 0x3A
};

class BoundObject;

// A reference-counted handle (count at +8; slot 1 deletes it).
class ObjectHandle
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetOwner();  // slot 0x04
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual BoundObject* FindBound(void* name);  // slot 0x2E

    long refCount;
};

// One registered pair in the manager's list.
struct BoundEntry
{
    BoundObject* bound;
    ScriptObject* object;
};

// The bound-object list: a BSTArray of BoundEntry.
struct BoundEntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BoundMap
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* entries;
};

class BindManager
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual ObjectHandle* GetHandle();  // slot 0x33

    uint8_t unk008[0x440 - 0x8];
    BoundEntryArray boundList;
    uint8_t unk458[0x820 - 0x458];
    BoundMap boundMap;
};

struct BindSource
{
    uint8_t unk00[0x4C];
    uint8_t variant;
};

struct BindContext
{
    BindManager* manager;
    BindSource** source;
};

extern const char DAT_142d1cbbc[];
extern const char DAT_142c572f4[];
extern BindSource* DAT_145a5f8b0;
extern void* DAT_145ac64f0;

void* FUN_140042a00(size_t size);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
bool FUN_140baafc0(BindManager* manager, ScriptObject* object, uint8_t variant);
bool FUN_140bb3f10(BoundMap* map, void* entries, uint32_t hash, BoundObject** key, BindSource** value, uint8_t* slot);
void FUN_140bb6210(BoundMap* map);
void FUN_140d589f0(void* registry, BoundObject* bound, void* owner, bool flagA, bool flagB);
void FUN_141b10830(uint32_t* hash, BoundObject* key, uint32_t seed);
void** FUN_141b41d40(void** name, const char* text);
void FUN_141b41e60(void** name);
void FUN_141b97820(BoundObject* bound, void** name);
BoundObject* FUN_141b98920(void* memory, void* parent);

static inline void AddEntry(BoundEntryArray* list, BoundObject* bound, ScriptObject* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(BoundEntry));
    BoundEntry* entry = &static_cast<BoundEntry*>(list->allocator.data)[index];
    if (entry)
    {
        entry->bound = bound;
        entry->object = object;
    }
}

// Binds a script object to the object named after the part of its name past the last '_': looks the name up through
// the manager's handle (creating and registering a new object when none exists), records the pair in the manager's
// list and hash map once, and remembers the first source used.
uint32_t FUN_140baf0e0(BindContext* context, ScriptObject* object)
{
    const char* name = object->GetName();
    const char* suffix = name;
    const char* cursor = name;
    for (int c = *cursor++; c; c = *cursor++)
    {
        if (c == '_')
            suffix = cursor;
    }

    ObjectHandle* handle = context->manager->GetHandle();
    if (!handle)
        return 1;
    _InterlockedIncrement(&handle->refCount);

    if (suffix && *suffix)
    {
        char path[0x104] = "\0";
        strcpy_s(path, 0x104, DAT_142d1cbbc);
        strcat_s(path, 0x104, suffix);

        uint8_t variant = 0;
        BindSource* source = *context->source;
        if (source && source->variant)
        {
            char number[0x104];
            variant = source->variant;
            FUN_1400431d0(number, 0x104, DAT_142c572f4, source->variant);
            strcat_s(path, 0x104, number);
        }

        if (FUN_140baafc0(context->manager, object, variant))
        {
            void* fixedName;
            BoundObject* bound = handle->FindBound(FUN_141b41d40(&fixedName, path));
            BoundObject* boundKey = bound;
            FUN_141b41e60(&fixedName);

            BoundEntryArray* list = &context->manager->boundList;
            uint32_t found = 0xFFFFFFFF;
            for (uint32_t i = 0; i < list->base.size; ++i)
            {
                if (found != 0xFFFFFFFF)
                    break;
                BoundEntry* entries = static_cast<BoundEntry*>(list->allocator.data);
                if (entries[i].bound == bound && entries[i].object == object)
                    found = i;
            }

            if (found == 0xFFFFFFFF)
            {
                if (bound)
                {
                    AddEntry(&context->manager->boundList, bound, object);
                    BoundMap* map = &context->manager->boundMap;
                    BindSource** sourceRef = context->source;
                    uint32_t hashValue;
                    FUN_141b10830(&hashValue, bound, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!FUN_140bb3f10(map, map->entries, hash, &boundKey, sourceRef, &slot))
                        FUN_140bb6210(map);
                    if (!DAT_145a5f8b0)
                        DAT_145a5f8b0 = *context->source;
                }
                else
                {
                    void* memory = FUN_140042a00(0x140);
                    BoundObject* created = memory ? FUN_141b98920(memory, 0) : 0;
                    void* registry = DAT_145ac64f0;
                    FUN_140d589f0(registry, created, handle->GetOwner(), true, false);
                    void* createdName;
                    FUN_141b97820(created, FUN_141b41d40(&createdName, path));
                    FUN_141b41e60(&createdName);
                    AddEntry(&context->manager->boundList, created, object);
                    BoundMap* map = &context->manager->boundMap;
                    BindSource** sourceRef = context->source;
                    BoundObject* key = created;
                    uint32_t hashValue;
                    FUN_141b10830(&hashValue, key, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!FUN_140bb3f10(map, map->entries, hash, &key, sourceRef, &slot))
                        FUN_140bb6210(map);
                    if (!DAT_145a5f8b0)
                        DAT_145a5f8b0 = *context->source;
                }
            }
        }
    }

    if (!_InterlockedDecrement(&handle->refCount))
        handle->DeleteThis();
    return 1;
}
}   // namespace f4m_140baf0e0

// @f4 0x140baf510
namespace f4m_140baf510 {
namespace BuildABot { class ModTreeNode; }

struct FilterClosure;
struct ModArena;

// The arena's storage allocator base has a non-trivial constructor.
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* arenaStorage;
};
struct BSTObjectArenaScrapAlloc {};

template <class T, class A, unsigned N>
struct BSTObjectArena : BSTObjectArenaScrapAllocBase {
    T* firstBlock;
    T** tailLink;
    T* freeBlock;
    T* currentBlock;
    T* writeCursor;
    T* beginPtr;
    uint32_t count;
    BSTObjectArena() : firstBlock(nullptr), tailLink(&firstBlock), freeBlock(nullptr),
                       currentBlock(nullptr), writeCursor(nullptr), beginPtr(nullptr), count(0) {}
    ~BSTObjectArena();
};

typedef BSTObjectArena<BuildABot::ModTreeNode*, BSTObjectArenaScrapAlloc, 32> ModArenaT;

struct Outer {
    BuildABot::ModTreeNode** modNodeA;
    FilterClosure* filter;
};

struct ForEachModSlotLambda {
    void** pkeyword;
    ModArenaT* arena;
};

extern void* DAT_145a5f8a8;
extern "C" void FUN_140bb3920(void* aOwner, ForEachModSlotLambda* aCallback);
extern "C" void FUN_140baf0e0(FilterClosure* aFilter, void* apForm);

int FUN_140baf510(Outer* aThis, void* apForm)
{
    void* pkeyword = apForm;
    *aThis->modNodeA = nullptr;

    ModArenaT arena;
    ForEachModSlotLambda forEachModSlot;
    forEachModSlot.pkeyword = &pkeyword;
    forEachModSlot.arena = &arena;
    FUN_140bb3920(DAT_145a5f8a8, &forEachModSlot);

    BuildABot::ModTreeNode** modNodeA = aThis->modNodeA;
    FilterClosure* filter = aThis->filter;
    BuildABot::ModTreeNode** it = arena.beginPtr;
    char* block = reinterpret_cast<char*>(arena.firstBlock);
    char* blockEnd = block + 0x100;
    uint32_t remaining = arena.count;
    while (remaining) {
        BuildABot::ModTreeNode* node = *it;
        --remaining;
        *modNodeA = node;
        FUN_140baf0e0(filter, pkeyword);
        ++it;
        if (reinterpret_cast<char*>(it) >= blockEnd) {
            block = *reinterpret_cast<char**>(block + 0x100);
            if (block) {
                it = reinterpret_cast<BuildABot::ModTreeNode**>(block);
                blockEnd = block + 0x100;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140baf510

// @f4 0x140baf640
namespace f4m_140baf640 {
struct Item_140baf640
{
    char pad00[0xc0];
    uint16_t id;                    // 0xc0
};

struct Obj_140baf640
{
    char pad00[0x20];
    Item_140baf640** data;          // 0x20
    uint32_t capacity;              // 0x28
    uint32_t pad2c;
    uint32_t size;                  // 0x30

    Item_140baf640** begin() { return size == 0 ? 0 : data; }
    Item_140baf640** end() { return size == 0 ? 0 : data + size; }
};

struct Segmented_140baf640;

struct Ctx_140baf640
{
    void** key;                     // 0x00
    Segmented_140baf640* array;     // 0x08
};

void* FUN_140569070(uint32_t kind, uint32_t id);
int FUN_140bb1f60(Segmented_140baf640* array, Obj_140baf640** obj, Ctx_140baf640** ctx);
Obj_140baf640** FUN_140bb6510(Segmented_140baf640* array);

int FUN_140baf640(Ctx_140baf640* ctx, Obj_140baf640* obj)
{
    Ctx_140baf640* scratch;
    void** key = ctx->key;
    Segmented_140baf640* array = ctx->array;
    Obj_140baf640* target = obj;
    Item_140baf640** it = target->begin();
    Item_140baf640** last = target->end();
    for (; it != last; ++it)
    {
        Item_140baf640* item = *it;
        if (item && FUN_140569070(2, item->id) == *key && FUN_140bb1f60(array, &obj, &scratch) == -1)
        {
            Obj_140baf640** slot = FUN_140bb6510(array);
            if (slot)
                *slot = target;
        }
    }
    return 1;
}
}   // namespace f4m_140baf640

// @f4 0x140baf710
namespace f4m_140baf710 {
void FUN_140baf0e0(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140baf710(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>(value1) = arg1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value4 = *reinterpret_cast<char**>(value2);
    FUN_140baf0e0(value3, value4);
    return 1;
}
}   // namespace f4m_140baf710

// @f4 0x140baf760
namespace f4m_140baf760 {
extern "C" void* FUN_140569070(uint32_t a, uint32_t b);
extern "C" int FUN_140bb1f60(void* a, void* b, void** out);
extern "C" void* FUN_140bb6510(void* a);

struct Cls_140baf760 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" int FUN_140baf760(Cls_140baf760* self, Cls_140baf760* other)
{
    if (other != nullptr) {
        uint16_t v = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(other) + 0xc0);
        void* rax = FUN_140569070(2, v);
        void** rdx = *reinterpret_cast<void***>(self);
        if (rax == *rdx) {
            void* rdi = self->unk10;
            void* rbx = self->unk08;
            void* out;
            if (FUN_140bb1f60(rbx, rdi, &out) == -1) {
                void* rax2 = FUN_140bb6510(rbx);
                if (rax2 != nullptr) {
                    *reinterpret_cast<void**>(rax2) = *reinterpret_cast<void**>(rdi);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140baf760
