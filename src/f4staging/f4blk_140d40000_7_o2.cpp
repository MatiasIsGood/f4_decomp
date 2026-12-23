// src/f4staging/f4blk_140d40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d47070
namespace f4m_140d47070 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Page_140d47070 {
    uint32_t items[32];
    Page_140d47070* next;
};

struct ChunkQueue_140d47070 {
    uint64_t unk00;
    Page_140d47070* head;
    Page_140d47070** tailNext;
    Page_140d47070* tail;
    Page_140d47070* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140d47070* cur, Page_140d47070* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_140d47070();
};

// Drains remaining uint32 items and releases all active and free-list pages.
// src: reasoned name
ChunkQueue_140d47070::~ChunkQueue_140d47070() {
    while (count != 0) {
        Page_140d47070* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140d47070* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140d47070

// @f4 0x140d471b0
namespace f4m_140d471b0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_140d50920(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_140d471b0(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_140d50920(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140d471b0

// @f4 0x140d47280
namespace f4m_140d47280 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_140d50930(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_140d47280(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_140d50930(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140d47280

// @f4 0x140d47880
namespace f4m_140d47880 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d47880(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d47880

// @f4 0x140d47940
namespace f4m_140d47940 {
void FUN_140d4d290(char*);
void FUN_141c91ef0(char*);
extern char DAT_142d3d260[];
extern char* DAT_14609bdc0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d47940(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3d260;
    FUN_140d4d290(arg0);
    char* value2 = DAT_14609bdc0;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, arg0);
    FUN_141c91ef0(arg0);
}
}   // namespace f4m_140d47940

// @f4 0x140d47980
namespace f4m_140d47980 {
extern void* DAT_145ac6198;

void FUN_140d46340(uint8_t* field);
void FUN_140d462b0(void* object);

struct Object
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

void FUN_140d47980(Object* object)
{
    DAT_145ac6198 = 0;
    FUN_140d46340(&object->unknown110);
    FUN_140d462b0(object);
}
}   // namespace f4m_140d47980

// @f4 0x140d479b0
namespace f4m_140d479b0 {
extern uint64_t DAT_145ac61a8;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d479b0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a8 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d479b0

// @f4 0x140d479e0
namespace f4m_140d479e0 {
extern uint64_t DAT_145ac6188;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d479e0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6188 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d479e0

// @f4 0x140d47a10
namespace f4m_140d47a10 {
extern uint64_t DAT_145ac6168;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47a10(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6168 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47a10

// @f4 0x140d47a40
namespace f4m_140d47a40 {
extern uint64_t DAT_145ac6158;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47a40(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6158 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47a40

// @f4 0x140d47a70
namespace f4m_140d47a70 {
extern uint64_t DAT_145ac61a0;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47a70(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a0 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47a70

// @f4 0x140d47aa0
namespace f4m_140d47aa0 {
extern uint64_t DAT_145ac61b0;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47aa0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b0 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47aa0

// @f4 0x140d47ad0
namespace f4m_140d47ad0 {
extern uint64_t DAT_145ac6190;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47ad0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6190 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47ad0

// @f4 0x140d47b00
namespace f4m_140d47b00 {
extern uint64_t DAT_145ac6150;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47b00(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6150 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47b00

// @f4 0x140d47b30
namespace f4m_140d47b30 {
extern uint64_t DAT_145ac6140;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47b30(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6140 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47b30

// @f4 0x140d47b60
namespace f4m_140d47b60 {
struct RuntimeState {
    unsigned char ownerState[0x110];
    void* activeTask;
};

extern "C" {
    extern RuntimeState* DAT_145ac6148;
    void FUN_140d46340(void**);
    void FUN_140d462b0(RuntimeState*);
}

void FUN_140d47b60(RuntimeState* state)
{
    DAT_145ac6148 = 0;
    FUN_140d46340(&state->activeTask);
    FUN_140d462b0(state);
}
}   // namespace f4m_140d47b60

// @f4 0x140d47b90
namespace f4m_140d47b90 {
extern uint64_t DAT_145ac6130;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47b90(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6130 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47b90

// @f4 0x140d47bc0
namespace f4m_140d47bc0 {
extern uint64_t DAT_145ac6178;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47bc0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6178 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47bc0

// @f4 0x140d47bf0
namespace f4m_140d47bf0 {
extern uint64_t DAT_145ac6180;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47bf0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6180 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47bf0

// @f4 0x140d47c20
namespace f4m_140d47c20 {
struct CachedRecord
{
    const char* name;
    const char* source;
    uint64_t payload[2];
};

template<size_t Capacity>
struct InlineRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        CachedRecord* heapRecords;
        CachedRecord inlineRecords[Capacity];
    };
    uint32_t count;
};

struct RecordCache
{
    InlineRecordArray<8> primaryRecords;
    InlineRecordArray<32> secondaryRecords;

    void FUN_140d47c20();
};

extern RecordCache* DAT_145ac6138;
void FUN_140d462b0(InlineRecordArray<8>* records);
void FUN_140d46340(InlineRecordArray<32>* records);

void RecordCache::FUN_140d47c20()
{
    DAT_145ac6138 = 0;
    FUN_140d46340(&secondaryRecords);
    FUN_140d462b0(&primaryRecords);
}
}   // namespace f4m_140d47c20

// @f4 0x140d47c50
namespace f4m_140d47c50 {
extern uint64_t DAT_145ac61c0;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47c50(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c0 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47c50

// @f4 0x140d47c80
namespace f4m_140d47c80 {
extern uint64_t DAT_145ac61b8;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47c80(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b8 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47c80

// @f4 0x140d47cb0
namespace f4m_140d47cb0 {
extern uint64_t DAT_145ac6160;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47cb0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6160 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47cb0

// @f4 0x140d47ce0
namespace f4m_140d47ce0 {
extern uint64_t DAT_145ac6170;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47ce0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6170 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47ce0

// @f4 0x140d47d10
namespace f4m_140d47d10 {
extern uint64_t DAT_145ac61c8;

void FUN_140d462b0(void*);
void FUN_140d46340(void*);

void FUN_140d47d10(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c8 = 0;
    FUN_140d46340(adjustedPtr);
    FUN_140d462b0(apArg1);
}
}   // namespace f4m_140d47d10

// @f4 0x140d47d40
namespace f4m_140d47d40 {
extern "C" void FUN_140d469a0(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void FUN_140d47d40(void* self)
{
    
    
    
    
    
    FUN_140d469a0((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d47d40

// @f4 0x140d47d80
namespace f4m_140d47d80 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_140d47d80 : BSTArrayHeapAllocator {
    BSTArrayBase items;           // 0x10

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct SoundSinks_140d47d80 {
    void* footstepVtable;         // 0x00
    void* combatImpactVtable;     // 0x08
    void* collisionSoundVtable;   // 0x10
    uint8_t unk18[8];
    void* unk20;                  // 0x20
    ItemArray_140d47d80 items;    // 0x28
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1459da120;
extern void* DAT_142d3bb88[];
extern void* DAT_142d3bba0[];
extern void* DAT_142d3bbb8[];

void FUN_141b0f450(uint64_t* manager, int* state);
void FUN_140d4b8e0(void** slot);

void FUN_140d47d80(SoundSinks_140d47d80* sinks)
{
    sinks->items.Destroy();
    FUN_140d4b8e0(&sinks->unk20);
    void* block = sinks->unk20;
    if (block) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        sinks->unk20 = 0;
    }
    DAT_1459da120 = 0;
    sinks->collisionSoundVtable = DAT_142d3bbb8;
    sinks->combatImpactVtable = DAT_142d3bba0;
    sinks->footstepVtable = DAT_142d3bb88;
}
}   // namespace f4m_140d47d80

// @f4 0x140d47e40
namespace f4m_140d47e40 {
// Destructor of a singleton manager (class name unknown): shuts it down (FUN_141b28e60), destroys its array (+0x128)
// and its member at +0x110 (FUN_141b2afb0), then the singleton base clears the instance pointer (DAT_1458d4980).

void FUN_141b10fc0(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager140d47e40;
extern Manager140d47e40* DAT_1458d4980;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase140d47e40
{
    ~SingletonBase140d47e40() throw() { DAT_1458d4980 = 0; }
};

struct FirstPart140d47e40
{
    ~FirstPart140d47e40() throw() { FUN_140d46900(); }
    void FUN_140d46900() throw();

    char unk00[0x58];
};

struct SecondPart140d47e40
{
    ~SecondPart140d47e40() throw() { FUN_140d46a40(); }
    void FUN_140d46a40() throw();

    char unk00[0x58];
};

struct PodArray140d47e40
{
    ~PodArray140d47e40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager140d47e40 : SingletonBase140d47e40
{
    ~Manager140d47e40();

    void* unk00;                  // 00
    FirstPart140d47e40 first;     // 08
    SecondPart140d47e40 second;   // 60
    PodArray140d47e40 items;      // b8
};

Manager140d47e40::~Manager140d47e40()
{
}
}   // namespace f4m_140d47e40

// @f4 0x140d47eb0
namespace f4m_140d47eb0 {
struct Part18_140d47eb0 { char data[0x30]; };
struct Part48_140d47eb0 { char data[8]; };

void FUN_140d47280(Part48_140d47eb0* part) throw();
void FUN_140d471b0(Part18_140d47eb0* part) throw();

struct Manager_140d47eb0
{
    void FUN_140d47eb0();

    char pad00[0x18];
    Part18_140d47eb0 part18;    // 0x18
    Part48_140d47eb0 part48;    // 0x48
};

extern Manager_140d47eb0* DAT_1458ceb20;

// Shuts the manager down and clears the global instance pointer.
void Manager_140d47eb0::FUN_140d47eb0()
{
    FUN_140d47280(&part48);
    FUN_140d471b0(&part18);
    DAT_1458ceb20 = 0;
}
}   // namespace f4m_140d47eb0

// @f4 0x140d47ee0
namespace f4m_140d47ee0 {
struct Array_140d47ee0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct ArrayOwner_140d47ee0
{
    void* unknown00;                    // 0x00
    Array_140d47ee0 items;              // 0x08
};

extern void* DAT_145a057e0;

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

// Tears down the owner's array and clears the singleton pointer DAT_145a057e0.
void FUN_140d47ee0(ArrayOwner_140d47ee0* owner)
{
    Array_140d47ee0* items = &owner->items;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    FUN_141b10fc0(&items->base);
    FUN_141b11250(&items->allocator);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d47ee0

// @f4 0x140d47f30
namespace f4m_140d47f30 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x18 and +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    First first;
    char unknown019[0x7];
    Second second;

    void FUN_140d47f30();
};

void FUN_141b41e60(Second* second);
void FUN_141b41e60(First* first);

// Tears the members down, last first.
void Owner::FUN_140d47f30()
{
    FUN_141b41e60(&second);
    FUN_141b41e60(&first);
}
}   // namespace f4m_140d47f30

// @f4 0x140d47f60
namespace f4m_140d47f60 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class FixedStringArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~FixedStringArray_140d47f60() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                BSFixedString* e = (BSFixedString*)data;
                uint64_t i = n;
                do {
                    e->~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class PlainArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~PlainArray_140d47f60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class CustomArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void FUN_140d4b600(bool flag) throw();
    ~CustomArray_140d47f60() throw()
    {
        FUN_140d4b600(true);
    }
};

struct PartA_140d47f60 { ~PartA_140d47f60() throw(); };
struct PartB_140d47f60 { ~PartB_140d47f60() throw(); };
struct PartC_140d47f60 { ~PartC_140d47f60() throw(); };

extern void* DAT_1458d0780;

void FUN_140d46c20(void* p) throw();
void FUN_140d46d60(void* p) throw();
void FUN_140d46e00(void* p) throw();

struct Mgr_140d47f60
{
    char pad00[8];
    char partC[0x58];                       // 0x08
    char partB[0x58];                       // 0x60
    char partA[0x78];                       // 0xb8
    PlainArray_140d47f60 plain;             // 0x130
    CustomArray_140d47f60 custom;           // 0x148
    FixedStringArray_140d47f60 names;       // 0x160

    void FUN_140d47f60();
};

void Mgr_140d47f60::FUN_140d47f60()
{
    names.~FixedStringArray_140d47f60();
    custom.~CustomArray_140d47f60();
    plain.~PlainArray_140d47f60();
    FUN_140d46c20(partA);
    FUN_140d46d60(partB);
    FUN_140d46e00(partC);
    DAT_1458d0780 = 0;
}
}   // namespace f4m_140d47f60
