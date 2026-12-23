// src/f4staging/f4blk_142790000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x142790020
namespace f4m_142790020 {
struct Object_142790020 {
    char pad00[8];
    void* data;      // 08
    char pad10[8];
    uint32_t count;  // 18
};
void FUN_1427902a0(Object_142790020* object, void** result);
void FUN_141b114b0(Object_142790020* object);

// Runs FUN_1427902a0, then, when there is data, frees it (FUN_141b114b0) if asked and empties the object.
void FUN_142790020(Object_142790020* object, bool release)
{
    void* result;
    FUN_1427902a0(object, &result);
    if (object->data) {
        if (release) {
            FUN_141b114b0(object);
        }
        object->count = 0;
    }
}
}   // namespace f4m_142790020

// @f4 0x142790060
namespace f4m_142790060 {
struct OwnedObject;

struct ObjectList_142790060 {
    void* unk00;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14272ada0(OwnedObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, OwnedObject* object, int mode);
void FUN_141b114b0(void* array);

void FUN_142790060(ObjectList_142790060* list, bool release)
{
    OwnedObject** cursor;
    if (list->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)list->allocator.data;
    OwnedObject** end;
    if (list->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)list->allocator.data + list->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            FUN_14272ada0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (list->allocator.data != 0) {
        if (release)
            FUN_141b114b0(list);
        list->base.size = 0;
    }
}
}   // namespace f4m_142790060

// @f4 0x142790130
namespace f4m_142790130 {
struct OwnedObject;

struct ObjectList_142790130 {
    void* unk00;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14272ae30(OwnedObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, OwnedObject* object, int mode);
void FUN_141b114b0(void* array);

void FUN_142790130(ObjectList_142790130* list, bool release)
{
    OwnedObject** cursor;
    if (list->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)list->allocator.data;
    OwnedObject** end;
    if (list->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)list->allocator.data + list->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            FUN_14272ae30(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (list->allocator.data != 0) {
        if (release)
            FUN_141b114b0(list);
        list->base.size = 0;
    }
}
}   // namespace f4m_142790130

// @f4 0x142790380
namespace f4m_142790380 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name and destructor)
        struct PropertyGroupInfo {
            ~PropertyGroupInfo();

            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
        };
    }
}

// src: PC_PDB_2019 0x142790380
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>&);
}   // namespace f4m_142790380

// @f4 0x142790410
namespace f4m_142790410 {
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

// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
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

namespace BSScript {
namespace UnlinkedTypes {
// The member order of a script struct being loaded.  src: modding community (Buffout 4 PDB)
struct StructOrderInfo {
    ~StructOrderInfo() { FUN_14272ae30(); }

    // BSScript::UnlinkedTypes::StructOrderInfo::~StructOrderInfo  // src: modding community (Buffout 4 PDB)
    void FUN_14272ae30();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    void* data;
};
}
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> >(
    BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>& functor)
{
    for (BSScript::UnlinkedTypes::StructOrderInfo*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_142790410

// @f4 0x142790500
namespace f4m_142790500 {
// Allocator-shaped member: the engine heap manager followed by its block.
struct Allocator {
    void* heap;   // +0
    void* data;   // +8
};

// One 0x10-byte slot: a key pair and an owned pointer that the callback releases.
struct Item {
    uint32_t unknown00;
    uint32_t unknown04;
    void* unknown08;
};

struct Container {
    uint32_t unknown00;
    uint32_t count;      // +0x04
    uint32_t unknown08;  // +0x08
    uint32_t unknown0C;  // +0x0c
    void* unknown10;     // +0x10
    Allocator allocator; // heap +0x18, data +0x20
};

typedef void (*ItemCallback)(Item* item, uint32_t* field);

void FUN_141b14580(void* heap, void* block);

void FUN_142790500(Container* self, ItemCallback callback, bool freeMemory)
{
    Item* item = (Item*)self->allocator.data;
    if (item != 0) {
        uint32_t n = self->count;
        while (n) {
            --n;
            if (item->unknown08 != 0) {
                callback(item, &item->unknown04);
                item->unknown08 = 0;
            }
            ++item;
        }
        if (freeMemory) {
            FUN_141b14580(self->allocator.heap, self->allocator.data);
            self->count = 0;
            self->allocator.data = 0;
        }
    } else {
        self->count = 0;
    }
    self->unknown08 = self->count;
    self->unknown0C = self->count;
}
}   // namespace f4m_142790500

// @f4 0x1427905a0
namespace f4m_1427905a0 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_1427905a0(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427905a0

// @f4 0x1427907a0
namespace f4m_1427907a0 {
// Clears a table of owned entries: destroys each live entry's object and key,
// then frees the entry block when asked to.
// src: reasoned name (table clear)

struct OwnedObject;
struct RefSlot;

void FUN_14170c100(void*);
void FUN_14272a660(void*);
void FUN_14272a5a0(void*);
void FUN_141b0f2e0(void*, OwnedObject*, int);
void FUN_141b0f450(void*, int*);
void FUN_141b14580(void*, void*);
void FUN_141b41e60(RefSlot*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct EntryObject_1427907a0 {
    uint64_t unk00;
    uint8_t unk08[0x30];  // 0x08
    uint8_t unk38[0x30];  // 0x38
    uint8_t unk68[0x20];  // 0x68
};

struct Entry_1427907a0 {
    RefSlot* key;                 // 0x00
    EntryObject_1427907a0* object;  // 0x08
    int64_t unk10;                // 0x10
};

struct Table_1427907a0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    Entry_1427907a0* entries;      // 0x20
};

int FUN_1427907a0(Table_1427907a0* table, void* unused, bool freeAll)
{
    Entry_1427907a0* entry = table->entries;
    if (entry != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    EntryObject_1427907a0* object = entry->object;
                    if (object != 0) {
                        FUN_14170c100(object->unk68);
                        FUN_14272a660(object->unk38);
                        FUN_14272a5a0(object->unk08);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)object, 0);
                    }
                    entry->unk10 = 0;
                    FUN_141b41e60((RefSlot*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeAll) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
    return table->count;
}
}   // namespace f4m_1427907a0

// @f4 0x142790890
namespace f4m_142790890 {
void FUN_14278eb00(void* obj);
void FUN_141b41e60(void* obj);
void FUN_141b14580(void* allocator, void* block);

struct SubFirst { uint64_t m_a; uint64_t m_b; uint64_t m_c; };
struct SubSecond { uint64_t m_value; };
struct SubThird { uint64_t m_value; };
struct WorkNode { uint64_t m_slot0; SubFirst m_first; SubSecond m_second; SubThird m_third; };
struct WorkBlock { void* m_block; WorkNode m_node; };
struct Bucket { uint64_t m_slot0; WorkNode* m_nodes; uint64_t m_count; };
struct Ctx {
    uint32_t m_slot0;
    uint32_t m_count;
    uint32_t m_a;
    uint32_t m_b;
    uint64_t m_slot10;
    void* m_allocator;
    Bucket* m_buckets;
};

void FUN_142790890(Ctx* self, void* unused, bool flag)
{
    Bucket* bucket = self->m_buckets;
    if (bucket != nullptr) {
        uint32_t i = self->m_count;
        while (i != 0) {
            --i;
            if (bucket->m_count != 0) {
                WorkNode* node = bucket->m_nodes;
                if (node != nullptr) {
                    FUN_14278eb00(node);
                    FUN_141b41e60(&node->m_third);
                    FUN_141b41e60(&node->m_second);
                    FUN_141b41e60(&node->m_first);
                    WorkBlock* blk = reinterpret_cast<WorkBlock*>(reinterpret_cast<char*>(node) - sizeof(void*));
                    FUN_141b14580(blk->m_block, blk);
                }
                bucket->m_count = 0;
                FUN_141b41e60(bucket);
            }
            bucket = reinterpret_cast<Bucket*>(reinterpret_cast<char*>(bucket) + sizeof(Bucket));
        }
        if (flag) {
            FUN_141b14580(self->m_allocator, self->m_buckets);
            self->m_count = 0;
            self->m_buckets = nullptr;
        }
    } else {
        self->m_count = 0;
    }
    uint32_t v = self->m_count;
    self->m_a = v;
    self->m_b = v;
}
}   // namespace f4m_142790890

// @f4 0x142790960
namespace f4m_142790960 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d8dce0[];
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_14270a120(void*, void*, void*, int);
void FUN_14270a140(void*);
void FUN_14270ab20(void*, void*, void*, int);

void FUN_142790960(void* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    FUN_14270a120(&tmp, apArg2, apArg3, apArg4);
    tmp.m8 = apArg2;
    tmp.m0 = DAT_142d8dce0;
    FUN_141b41ca0(tmp2);
    FUN_14270ab20(apArg1, &tmp, apArg3, apArg4);
    FUN_141b41e60(tmp2);
    FUN_14270a140(&tmp);
}
}   // namespace f4m_142790960

// @f4 0x1427909f0
namespace f4m_1427909f0 {
extern char DAT_143082720;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427909f0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143082720;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427909f0

// @f4 0x142790a70
namespace f4m_142790a70 {
extern char DAT_143082738;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142790a70(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143082738;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142790a70

// @f4 0x142790af0
namespace f4m_142790af0 {
struct CachedScriptErrorStorage
{
    const void* vtable;
    void* capture;
    void* cachedText;
};

extern const void* DAT_1430827b0[];
extern void FUN_14270a120(CachedScriptErrorStorage* message);
extern void FUN_14270a140(CachedScriptErrorStorage* message);
extern void FUN_141b41ca0(void* text);
extern void FUN_141b41e60(void* text);
extern void FUN_14270ab20(void* receiver, CachedScriptErrorStorage* message,
                         void* context, unsigned int severity);

// src: RTTI BSScript::Internal::CachedErrorMessageImpl; reasoned reporting name.
void ReportCachedScriptError(void* receiver, void* capture, void* context,
                             unsigned int severity)
{
    CachedScriptErrorStorage message;
    FUN_14270a120(&message);
    message.vtable = DAT_1430827b0;
    message.capture = capture;
    FUN_141b41ca0(&message.cachedText);
    FUN_14270ab20(receiver, &message, context, severity);
    FUN_141b41e60(&message.cachedText);
    FUN_14270a140(&message);
}
}   // namespace f4m_142790af0

// @f4 0x142790c10
namespace f4m_142790c10 {
extern "C" {
    extern void* DAT_143082768[];
    void FUN_14270a120(void* p);
    void FUN_141b41ca0(void* dst);
    void FUN_14270ab20(void* self, void* pkt, void* r8, uint32_t r9);
    void FUN_141b41e60(void* s);
    void FUN_14270a140(void* p);
}

struct Str_142790c10 {
    void* ptr;
    void Init() { FUN_141b41ca0(this); }
    ~Str_142790c10() { FUN_141b41e60(this); }
};

struct BaseMsg_142790c10 {
    const void* vtbl;
    BaseMsg_142790c10() { FUN_14270a120(this); }
    ~BaseMsg_142790c10() { FUN_14270a140(this); }
};

struct Packet_142790c10 {
    BaseMsg_142790c10 base;
    void* arg;
    Str_142790c10 name;
    Packet_142790c10(void* b) {
        base.vtbl = DAT_143082768;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg_142790c10(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg_142790c10(void* self, void* payload, void* r8, uint32_t r9)
{
    Packet_142790c10 pkt(payload);
    FUN_14270ab20(self, &pkt, r8, r9);
}
}   // namespace f4m_142790c10

// @f4 0x142790ca0
namespace f4m_142790ca0 {
extern char DAT_143082708;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142790ca0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143082708;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142790ca0

// @f4 0x142790d20
namespace f4m_142790d20 {
extern "C" {
    extern void* DAT_143082750[];
    void FUN_14270a120(void* p);
    void FUN_141b41ca0(void* dst);
    void FUN_14270ab20(void* self, void* pkt, void* r8, uint32_t r9);
    void FUN_141b41e60(void* s);
    void FUN_14270a140(void* p);
}

struct Str_142790d20 {
    void* ptr;
    void Init() { FUN_141b41ca0(this); }
    ~Str_142790d20() { FUN_141b41e60(this); }
};

struct BaseMsg_142790d20 {
    const void* vtbl;
    BaseMsg_142790d20() { FUN_14270a120(this); }
    ~BaseMsg_142790d20() { FUN_14270a140(this); }
};

struct Packet_142790d20 {
    BaseMsg_142790d20 base;
    void* arg;
    Str_142790d20 name;
    Packet_142790d20(void* b) {
        base.vtbl = DAT_143082750;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg_142790d20(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg_142790d20(void* self, void* payload, void* r8, uint32_t r9)
{
    Packet_142790d20 pkt(payload);
    FUN_14270ab20(self, &pkt, r8, r9);
}
}   // namespace f4m_142790d20

// @f4 0x142790db0
namespace f4m_142790db0 {
extern char DAT_1430827c8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142790db0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430827c8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142790db0

// @f4 0x142790e30
namespace f4m_142790e30 {
extern "C" {
    extern void* DAT_143082798[];
    void FUN_14270a120(void* p);
    void FUN_141b41ca0(void* dst);
    void FUN_14270ab20(void* self, void* pkt, void* r8, uint32_t r9);
    void FUN_141b41e60(void* s);
    void FUN_14270a140(void* p);
}

struct Str_142790e30 {
    void* ptr;
    void Init() { FUN_141b41ca0(this); }
    ~Str_142790e30() { FUN_141b41e60(this); }
};

struct BaseMsg_142790e30 {
    const void* vtbl;
    BaseMsg_142790e30() { FUN_14270a120(this); }
    ~BaseMsg_142790e30() { FUN_14270a140(this); }
};

struct Packet_142790e30 {
    BaseMsg_142790e30 base;
    void* arg;
    Str_142790e30 name;
    Packet_142790e30(void* b) {
        base.vtbl = DAT_143082798;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg_142790e30(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg_142790e30(void* self, void* payload, void* r8, uint32_t r9)
{
    Packet_142790e30 pkt(payload);
    FUN_14270ab20(self, &pkt, r8, r9);
}
}   // namespace f4m_142790e30

// @f4 0x142790ec0
namespace f4m_142790ec0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1427935c0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_142790ec0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1427935c0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_142790ec0
