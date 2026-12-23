// src/f4staging/f4blk_140bd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140bd3040
namespace f4m_140bd3040 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140bd3040(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140bd3040

// @f4 0x140bd30d0
namespace f4m_140bd30d0 {
struct PoolBlock_140bd30d0
{
    void* items[32];
    PoolBlock_140bd30d0* next;
};

struct BlockPool_140bd30d0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140bd30d0** tailLink;
    PoolBlock_140bd30d0* current;
    PoolBlock_140bd30d0* freeList;
    void** cursor;
    PoolBlock_140bd30d0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140bd30d0* pool, size_t size);

void** FUN_140bd30d0(BlockPool_140bd30d0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140bd30d0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140bd30d0*)FUN_141b138a0(pool, sizeof(PoolBlock_140bd30d0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140bd30d0

// @f4 0x140bd3170
namespace f4m_140bd3170 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

extern char DAT_145a68df0[];
extern char DAT_145a68d88[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned __int64 FUN_14204c570();
void FUN_14204f8f0(unsigned __int64, unsigned int, void*, unsigned int);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void FUN_140bd3170(Object* apThis)
{
	EnterCriticalSection(DAT_145a68df0);
	if (apThis->u18)
	{
	unsigned int v0 = apThis->u10;
	if (v0 < 8)
	{
	unsigned __int64 r1 = FUN_14204c570();
	FUN_14204f8f0(r1, 6, DAT_145a68d88, v0);
	}
	}
	apThis->u10 = 0xffffffff;
	apThis->u18 = 0;
	LeaveCriticalSection(DAT_145a68df0);
}
}   // namespace f4m_140bd3170

// @f4 0x140bd31e0
namespace f4m_140bd31e0 {
void FUN_1404340c0();

void FUN_140bd31e0(void)
{
    FUN_1404340c0();
    return;
}
}   // namespace f4m_140bd31e0

// @f4 0x140bd31f0
namespace f4m_140bd31f0 {
struct _140bd31f0_StaticString {
    char buf[0x15];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140bd31f0(const char* src, size_t maxLen);
};


bool _140bd31f0_StaticString::Set_140bd31f0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x15;
        if (maxLen > 0x15) {
            maxLen = 0x15;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140bd31f0

// @f4 0x140bd32f0
namespace f4m_140bd32f0 {
void FUN_1403072c0();
void* FUN_141b41d40(void*, const char*);
void FUN_141b41e60(void*);
void FUN_14204f6a0(void*, int, void*);

void FUN_140bd32f0()
{
    __declspec(align(16)) __int64 text;
    __int64 menu;
    FUN_1403072c0();
    void* result2 = FUN_141b41d40(&text, "SetHolotapeButtonText");
    void* result3 = FUN_141b41d40(&menu, "TerminalMenuButtons");
    FUN_14204f6a0(result3, 6, result2);
    FUN_141b41e60(&menu);
    FUN_141b41e60(&text);
}
}   // namespace f4m_140bd32f0

// @f4 0x140bd3360
namespace f4m_140bd3360 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140bd3360(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140bd2ae0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140bd3360(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140bd2ae0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140bd3360

// @f4 0x140bd34b0
namespace f4m_140bd34b0 {
struct HashMap_140bd34b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140bd0820(HashMap_140bd34b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140bd2f10(HashMap_140bd34b0* map);

void FUN_140bd34b0(HashMap_140bd34b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140bd0820(map, map->entries, keyHash, key, value, &result))
        FUN_140bd2f10(map);
}
}   // namespace f4m_140bd34b0

// @f4 0x140bd35c0
namespace f4m_140bd35c0 {
// Replaces the item held at +0x58; when one was held, the new item is first told about it (virtual slot 4).
struct Item
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void TakeOver(Item* a_previous);
};

struct ItemSlot
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Item* item;

	void FUN_140bd35c0(Item* a_item);
};

void ItemSlot::FUN_140bd35c0(Item* a_item)
{
	if (item)
		a_item->TakeOver(item);
	item = a_item;
}
}   // namespace f4m_140bd35c0

// @f4 0x140bd3690
namespace f4m_140bd3690 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_140bd3690(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140bd3690

// @f4 0x140bd3710
namespace f4m_140bd3710 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_140bd3710(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_140bd3710

// @f4 0x140bd3760
namespace f4m_140bd3760 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140bd3760(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bd3760

// @f4 0x140bd38f0
namespace f4m_140bd38f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140bd38f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bd38f0

// @f4 0x140bd3940
namespace f4m_140bd3940 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bd3940 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bd3940 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bd3940* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140bd3940* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bd3940(void* context, Entry140bd3940** item)
{
    EntryManager140bd3940* manager = DAT_1458cd0a0;
    Entry140bd3940* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bd3940

// @f4 0x140bd39b0
namespace f4m_140bd39b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140bd39b0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140bd39b0

// @f4 0x140bd3a10
namespace f4m_140bd3a10 {
// FUN_140bd3a10: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140bd3a10;

class Checker_140bd3a10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140bd3a10* a_item);  // 20
};

struct Callback_140bd3a10 {
    bool*              result;   // 00
    Checker_140bd3a10* checker;  // 08

    uint32_t FUN_140bd3a10(void* a_key, Item_140bd3a10* a_item);
};

uint32_t Callback_140bd3a10::FUN_140bd3a10(void* a_key, Item_140bd3a10* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140bd3a10

// @f4 0x140bd3be0
namespace f4m_140bd3be0 {
char* FUN_140a50740();
void FUN_140ae2030(char*);
void FUN_141b28690(char*, uint32_t);
void FUN_1405d3ad0(char*, char*);
void FUN_140b325a0(char*);
extern char DAT_142cb9d28[];
extern char DAT_142d27598[];
extern char DAT_142d27648[];
extern char DAT_142d27698[];
extern char* DAT_1458d0898;
extern char* DAT_1459da210;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bd3be0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d27598;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d27648;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d27698;
    char* result1 = FUN_140a50740();
    FUN_140ae2030(result1);
    char* value3 = DAT_1459da210;
    FUN_141b28690(value3, 0xE);
    char* value5 = DAT_1458d0898;
    if (value5 != 0) {
        FUN_1405d3ad0((value5 + 0x18), (arg0 + 0xE0));
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value8 != 0) {
        char* value9 = *reinterpret_cast<char**>(value8);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value8))[0](value8, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142cb9d28;
    FUN_140b325a0(arg0);
}
}   // namespace f4m_140bd3be0

// @f4 0x140bd3d30
namespace f4m_140bd3d30 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140bd3d30(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[1]((value1 + 0xB0));
}
}   // namespace f4m_140bd3d30

// @f4 0x140bd3e60
namespace f4m_140bd3e60 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140bd3e60(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[5]((value1 + 0xB0));
}
}   // namespace f4m_140bd3e60

// @f4 0x140bd3e80
namespace f4m_140bd3e80 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140bd3e80(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[4]((value1 + 0xB0));
}
}   // namespace f4m_140bd3e80

// @f4 0x140bd3ea0
namespace f4m_140bd3ea0 {
struct Target_140bd3ea0
{
    void* unk00;   
    bool unk08;    
};

struct Panel_140bd3ea0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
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
    uint64_t unkC0;   
    uint64_t unkC8;   
    uint64_t unkD0;   
    uint64_t unkD8;   
    uint64_t unkE0;   
    uint64_t unkE8;   
    uint64_t unkF0;   
    uint64_t unkF8;   
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint64_t unk130;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1A0;  
    uint64_t unk1A8;  
    uint64_t unk1B0;  
    uint64_t unk1B8;  
    uint64_t unk1C0;  
    uint64_t unk1C8;  
    uint64_t unk1D0;  
    uint64_t unk1D8;  
    uint64_t unk1E0;  
    uint64_t unk1E8;  
    uint64_t unk1F0;  
    uint64_t unk1F8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
    uint64_t unk250;  
    uint64_t unk258;  
    uint64_t unk260;  
    uint64_t unk268;  
    uint64_t unk270;  
    uint64_t unk278;  
    uint64_t unk280;  
};

struct Context_140bd3ea0
{
    void* unk00;             
    Panel_140bd3ea0* panel;  
};

struct Singleton_140bd3ea0
{
    void* unk00;   
};

struct GlobalState_140bd3ea0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint32_t mode;   
};

struct ButtonElement_140bd3ea0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(bool enabled) = 0;
};

extern GlobalState_140bd3ea0* DAT_1458e2a30;
extern void* DAT_1459da210;
extern float DAT_142c4b7a8;

Singleton_140bd3ea0* FUN_14204bc10();
void* FUN_140a50740();
void FUN_140ae2030(void* object);
void FUN_140ae1ff0(void* object);
ButtonElement_140bd3ea0* FUN_1420f13a0(void* area);
void FUN_1420f0aa0(void* area, const char* name, int flags);
void FUN_140be28b0(void* area, float value);
void FUN_141b28690(void* object, uint32_t index);
void FUN_141b285a0(void* object, uint32_t index);

int FUN_140bd3ea0(Context_140bd3ea0* context, Target_140bd3ea0* target)
{
    if (target->unk00 != FUN_14204bc10()->unk00)
        return 0;

    if (target->unk08)
    {
        FUN_140ae2030(FUN_140a50740());
        ButtonElement_140bd3ea0* element = FUN_1420f13a0(&context->panel->unk08);
        element->unk48(false);
        FUN_1420f0aa0(&context->panel->unk08, "HideButtonHelp", 0);
        FUN_140be28b0(&context->panel->unk280, 0.0f);
        FUN_141b28690(DAT_1459da210, 13 + (DAT_1458e2a30->mode == 1));
    }
    else
    {
        bool active = DAT_1458e2a30->mode == 1;
        FUN_140ae1ff0(FUN_140a50740());
        ButtonElement_140bd3ea0* element = FUN_1420f13a0(&context->panel->unk08);
        element->unk48(true);
        FUN_1420f0aa0(&context->panel->unk08, "ShowButtonHelp", 0);
        Panel_140bd3ea0* panel = context->panel;
        float intensity;
        if (!active)
            intensity = DAT_142c4b7a8;
        else
            intensity = 0.0f;
        FUN_140be28b0(&panel->unk280, intensity);
        FUN_141b285a0(DAT_1459da210, 13 + (active != 0));
    }
    return 0;
}
}   // namespace f4m_140bd3ea0
