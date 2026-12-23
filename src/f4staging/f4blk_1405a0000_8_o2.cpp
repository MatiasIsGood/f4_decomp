// src/f4staging/f4blk_1405a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405a80a0
namespace f4m_1405a80a0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1405a7fd0(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1405a80a0(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1405a7fd0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1405a80a0

// @f4 0x1405a8130
namespace f4m_1405a8130 {
// Match functor that accepts every entry; the key comparison in
// ConditionalRemoveAt decides the match on its own. // src: PDB 1.10.155
struct AlwaysMatchFunctor
{
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl FUN_141b10830(uint32_t* crcOut, uint64_t key, uint32_t init);

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl FUN_1405a6910(void* table, void* pTable, uint32_t crc,
                           const void* key, AlwaysMatchFunctor* functor);

// BSTScatterTableBase template instantiation for TESNPC const*, unsigned int
// pTable at offset 0x20 (from disassembly: mov rdx, [rdi + 0x20]) // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool FUN_1405a8130(ScatterTable* self, const void* aKey)
{
    uint32_t aiCRC;
    FUN_141b10830(&aiCRC, *(const uint64_t*)aKey, 0);
    AlwaysMatchFunctor functor;
    return FUN_1405a6910(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace f4m_1405a8130

// @f4 0x1405a8190
namespace f4m_1405a8190 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_1405a7ad0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405a8190(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405a7ad0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1405a8190

// @f4 0x1405a82e0
namespace f4m_1405a82e0 {
struct HashMap_1405a82e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405a6ce0(HashMap_1405a82e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405a7d20(HashMap_1405a82e0* map);

void FUN_1405a82e0(HashMap_1405a82e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405a6ce0(map, map->entries, keyHash, key, value, &result))
        FUN_1405a7d20(map);
}
}   // namespace f4m_1405a82e0

// @f4 0x1405a83a0
namespace f4m_1405a83a0 {
struct Member20
{
	char data[0x10];
};

struct Member48
{
	char data[0x8];
};

struct Member50
{
	char data[0x8];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	Member20 k20;
	volatile unsigned __int64 u30;
	char pad38[0x10];
	Member48 k48;
	Member50 k50;
	Member58 k58;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142cb8fa8[];
void FUN_14072aa00(void* apThis);
void FUN_141b41ca0(void* apThis);
void FUN_1405a85a0(Object* apThis);

Object* FUN_1405a83a0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142cb8fa8;
	FUN_14072aa00(&apThis->k20);
	FUN_141b41ca0(&apThis->k48);
	FUN_141b41ca0(&apThis->k50);
	FUN_141b41ca0(&apThis->k58);
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u1a = 0x51;
	apThis->u30 = 0;
	FUN_1405a85a0(apThis);
	return apThis;
}
}   // namespace f4m_1405a83a0

// @f4 0x1405a8410
namespace f4m_1405a8410 {
// src: PC_PDB_2019 0x1405a8410 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458cf080;
extern uint64_t DAT_1458d0aa0;
extern uint8_t DAT_142cb8fa8[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
int32_t FUN_1401e21a0(uint8_t*, uint8_t*);
uint8_t* FUN_1401e21e0(uint8_t*, uint32_t);
uint8_t* FUN_1404a1b70(uint8_t*, uint32_t);
uint8_t* FUN_1405aaf80(uint8_t*, uint8_t*);
void FUN_140152030(uint8_t*);
void FUN_1401e2210(uint8_t*);
void FUN_1405a8660(uint8_t*);
void FUN_1405a96a0(uint8_t*, uint32_t);
void FUN_1405aafb0(uint8_t*, uint8_t*);
void FUN_14072aa20(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b41e60(uint8_t*);

void FUN_1405a8410(uint8_t* a0)
{
    uint8_t* v0;
    uint8_t* v1;
    uint32_t v2;
    uint32_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint8_t* r4;
    int32_t r5;
    uint64_t t6;
    uint32_t t7;
    uint64_t t8;
    uint8_t* r9;
    uint64_t t10;
    *(uint64_t*)(a0) = (uint64_t)DAT_142cb8fa8;
    FUN_1405a8660(a0);
    if ((DAT_1458cf080 != (uint64_t)0)) {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)DAT_1458cf080 + 0x100d) == (uint8_t)0x0)) {
            t0 = *(uint64_t*)(a0 + 0x38);
            if ((t0 != (uint64_t)0)) {
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x30);
                if ((t1 != (uint64_t)0)) {
                    r2 = FUN_1401e21a0((uint8_t*)t1, a0);
                    FUN_1405a96a0((uint8_t*)t0, (uint32_t)r2);
                }
                v1 = (uint8_t*)t0;
            } else {
                FUN_1405aafb0((uint8_t*)DAT_1458d0aa0, a0);
                t3 = DAT_1458d0aa0;
                r4 = FUN_1405aaf80((uint8_t*)t3, a0);
                if (((uint64_t)r4 != (uint64_t)0)) {
                    r5 = FUN_1401e21a0(r4, a0);
                    if (((uint32_t)r5 != 0xffffffffu)) {
                        FUN_1404a1b70(r4, (uint32_t)r5);
                        FUN_1401e2210(r4);
                    }
                    v0 = r4;
                } else {
                    v0 = 0;
                }
                v1 = v0;
            }
        }
    }
    t6 = *(uint64_t*)(a0 + 0x30);
    if ((t6 != (uint64_t)0)) {
        t7 = *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x14);
        if ((t7 != 0)) {
            v2 = 0;
            do {
                t8 = *(uint64_t*)(a0 + 0x30);
                if ((t8 != (uint64_t)0)) {
                    r9 = FUN_1401e21e0((uint8_t*)t8, v2);
                    if (((uint64_t)r9 != (uint64_t)0)) {
                        *(uint64_t*)(r9 + 0x38) = (uint64_t)0;
                        ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)((uint64_t*)(r9))[0]))(r9, 1);
                    }
                }
                v2 = (v2 + 1);
            } while ((v2 < t7));
            v3 = t7;
        } else {
            v3 = 0;
        }
        if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x30))))(*(uint64_t*)(a0 + 0x30), 1);
        }
    }
    t10 = *(uint64_t*)(a0 + 0x60);
    if ((t10 != (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t10, false);
        *(uint64_t*)(a0 + 0x60) = (uint64_t)0;
        v4 = t10;
    } else {
        v4 = (uint64_t)0;
    }
    FUN_141b41e60((a0 + 0x58));
    FUN_141b41e60((a0 + 0x50));
    FUN_141b41e60((a0 + 0x48));
    FUN_14072aa20((a0 + 0x20));
    FUN_140152030(a0);
}
}   // namespace f4m_1405a8410

// @f4 0x1405a85a0
namespace f4m_1405a85a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    uint8_t m28;
    uint8_t m28_hi; // +0x28
    unsigned char m2a; // +0x2a
    uint8_t pad2b[0x1];
    unsigned short m2c; // +0x2c
    uint8_t pad2e[0xa];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_141b41fc0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_1405a85a0(Object* apArg1)
{
    __int64 tmp;
    apArg1->m28 = 0x0; apArg1->m28_hi = 0x0;
    apArg1->m2c = 0;
    apArg1->m2a = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    void* result = FUN_141b41d40(&tmp, 0);
    FUN_141b41fc0(&apArg1->m48, result);
    FUN_141b41e60(&tmp);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m50, DAT_1458d4170);
    void* result7 = FUN_141b41d40(&tmp, 0);
    FUN_141b41fc0(&apArg1->m58, result7);
    FUN_141b41e60(&tmp);
}
}   // namespace f4m_1405a85a0

// @f4 0x1405a8660
namespace f4m_1405a8660 {
// TESIdleForm virtual slot 8 (owner from the vtable). When the thread-local flag is set and form flag bit 3 is set,
// registers this idle with its parent's container; always finishes with the member at +0x20. Real names unknown.

extern __declspec(thread) bool DAT_146a8c6f9;

class TESIdleForm1405a8660;

struct IdleList1405a8660;
int FUN_1401e21a0(IdleList1405a8660* list, TESIdleForm1405a8660* idle);

struct IdleParent1405a8660
{
    void FUN_1405a96a0(int index);

    char unk00[0x30];
    IdleList1405a8660* list;   // 30
};

struct IdleMember1405a8660
{
    void FUN_14072aec0();
};

class TESIdleForm1405a8660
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

    bool IsFlagSet3() const { return (formFlags >> 3) & 1; }

    char unk08[0x10 - 0x08];
    uint32_t formFlags;                // 10
    char unk14[0x20 - 0x14];
    IdleMember1405a8660 member;        // 20
    char unk21[0x38 - 0x21];
    IdleParent1405a8660* parent;       // 38
};

void TESIdleForm1405a8660::Unk08()
{
    if (DAT_146a8c6f9 && IsFlagSet3()) {
        IdleParent1405a8660* p = parent;
        if (p && p->list)
            p->FUN_1405a96a0(FUN_1401e21a0(p->list, this));
    }
    member.FUN_14072aec0();
}
}   // namespace f4m_1405a8660

// @f4 0x1405a86e0
namespace f4m_1405a86e0 {
// src: RTTI (TESIdleForm). Builds a copy of this idle, remapping the two
// linked forms and every child through the given form map.

void FUN_141b10830(uint32_t* result, void* key, uint32_t seed);

struct RemapEntry
{
    void*       key;
    void*       value;
    RemapEntry* next;
};

struct RemapMap
{
    uint64_t    unk00;
    uint32_t    unk08;
    uint32_t    capacity;        // +0x0c
    uint32_t    freeCount;
    uint32_t    freeCursor;
    RemapEntry* chainEnd;        // +0x18
    uint64_t    unk20;
    RemapEntry* entries;         // +0x28

    bool Lookup(void* key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        RemapEntry* result = 0;
        if (entries) {
            RemapEntry* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != chainEnd);
            }
        }
        bool ok = result != 0;
        if (ok)
            value = result->value;
        return ok;
    }

};

class IdleChild
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual IdleChild* Duplicate(bool deep, RemapMap* map);   // +0x60
};

struct IdleChildArray
{
    uint64_t    unk00;
    IdleChild** data;            // +0x08
    uint32_t    unk10;
    uint32_t    count;           // +0x14
    uint32_t    used;            // +0x18

    void SetAt(uint32_t i, IdleChild* child)
    {
        if (i >= count) {
            count = i + 1;
            if (child)
                ++used;
        } else if (child) {
            if (!data[i])
                ++used;
        } else if (data[i]) {
            --used;
        }
        data[i] = child;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
};

class TESIdleForm : public TESForm
{
public:
    TESIdleForm* FUN_1405a86e0(bool deep, RemapMap* map);

    uint64_t        unk08[5];
    IdleChildArray* children;    // +0x30
    void*           parent;      // +0x38
    void*           previous;    // +0x40
};

TESForm*        FUN_140152600(TESIdleForm* form);
void            FUN_1401e2210(IdleChildArray* list);
IdleChildArray* FUN_1405a9ce0(TESIdleForm* form);
void            FUN_1401e2400(IdleChildArray* list, uint32_t count);

TESIdleForm* TESIdleForm::FUN_1405a86e0(bool deep, RemapMap* map)
{
    TESIdleForm* copy = dynamic_cast<TESIdleForm*>(FUN_140152600(this));

    void* mapped;
    if (!map->Lookup(parent, mapped) || !mapped)
        mapped = parent;
    copy->parent = mapped;

    if (!map->Lookup(previous, mapped) || !mapped)
        mapped = previous;
    copy->previous = mapped;

    if (children) {
        FUN_1401e2210(children);
        uint32_t count = children->count;
        IdleChildArray* list = FUN_1405a9ce0(copy);
        FUN_1401e2400(list, count);
        for (uint32_t i = 0; i < count; ++i)
            list->SetAt(i, children->data[i]->Duplicate(deep, map));
    }
    return copy;
}
}   // namespace f4m_1405a86e0

// @f4 0x1405a8900
namespace f4m_1405a8900 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_CTDA = 0x41445443,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_GNAM = 0x4D414E47,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint16_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)
    BSFixedString* FUN_141b41d40(const char* string);             // constructor
    BSFixedString& FUN_141b41fc0(BSFixedString& other);           // move assignment
    void FUN_141b41e60();                                         // destructor

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

class TESIdleForm;

// src: symbol map (TESIdleManager::AddLoadedIdle)
class TESIdleManager
{
public:
    void AddLoadedIdle(TESIdleForm* idle);
};

extern TESIdleManager* DAT_1458d0aa0;                            // the idle manager

// src: reasoned name (ANAM: parent and previous idle form IDs)
union IdleIDs { uint64_t all; struct { uint32_t parent; uint32_t previous; } id; };

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESCondition m_conditions;          // 20 CTDA
    uint8_t m_data[6];                  // 28 DATA
    uint8_t pad2e[0x38 - 0x2e];
    TESIdleForm* m_parent;              // 38 ANAM
    TESIdleForm* m_previous;            // 40 ANAM
    BSFixedString m_behaviorGraph;      // 48 DNAM
    BSFixedString m_animEventName;      // 50 ENAM
    BSFixedString m_animFileName;       // 58 GNAM
};

// src: symbol map (TESIdleForm::Load)
bool TESIdleForm::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x51)
        return false;
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_DATA:
            FUN_1401523a0(file, m_data, sizeof(m_data));
            break;
        case CHUNK_CTDA:
            m_conditions.Load(file);
            break;
        case CHUNK_ANAM: {
            IdleIDs ids;
            memset(&ids, 0, sizeof(ids));
            file->FUN_1401317f0(&ids, sizeof(ids));
            m_parent = (TESIdleForm*)(uintptr_t)ids.id.parent;
            m_previous = (TESIdleForm*)(uintptr_t)ids.id.previous;
            DAT_1458d0aa0->AddLoadedIdle(this);
            break;
        }
        case CHUNK_DNAM: {
            char buffer[0x104];
            buffer[0] = 0;
            file->FUN_1401317f0(buffer, sizeof(buffer));
            if (buffer[0]) {
                BSFixedString name;
                m_behaviorGraph.FUN_141b41fc0(*name.FUN_141b41d40(buffer));
                name.FUN_141b41e60();
            }
            break;
        }
        case CHUNK_ENAM: {
            char buffer[0x104];
            buffer[0] = 0;
            file->FUN_1401317f0(buffer, sizeof(buffer));
            if (buffer[0]) {
                BSFixedString name;
                m_animEventName.FUN_141b41fc0(*name.FUN_141b41d40(buffer));
                name.FUN_141b41e60();
            }
            break;
        }
        case CHUNK_GNAM: {
            char buffer[0x104];
            buffer[0] = 0;
            file->FUN_1401317f0(buffer, sizeof(buffer));
            if (buffer[0]) {
                BSFixedString name;
                m_animFileName.FUN_141b41fc0(*name.FUN_141b41d40(buffer));
                name.FUN_141b41e60();
            }
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1405a8900

// @f4 0x1405a8c90
namespace f4m_1405a8c90 {
// src: RTTI .?AVTESForm@@ (stand-in): flags at +0x10; slot 26 (vtable offset 0xD0) describes the form.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual const char* Describe(char* buffer, uint32_t size);  // 26

    char unk08[0x08];        // 08
    uint32_t flags;          // 10 (bit 3: deleted)
    char unk14[0x0C];        // 14
};

void FUN_14072aae0(void* conditions, TESForm* form);   // initialises the conditions
void* FUN_140153690(TESForm* form, int32_t unk);       // the form's id map
void FUN_1401549f0(uint32_t* formID, void* map);       // remaps a form id
TESForm* FUN_140152c90(uint32_t formID);               // looks a form up
void FUN_141b42170(void* part);                        // refreshes the part at +0x48
void FUN_140153d70(TESForm* form, bool unk);           // finishes initialising the form

// src: RTTI .?AVTESIdleForm@@ (a TESForm)
class TESIdleForm : public TESForm {
public:
    char conditions[0x18];     // 20
    TESIdleForm* parent;       // 38 (a form id until initialised)
    TESIdleForm* previous;     // 40 (a form id until initialised)
    char unk48[0x08];          // 48

    void FUN_1405a8c90();
};

inline bool TESIdleBit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: RTTI .?AVTESIdleForm@@; the real name is not known yet (it initialises the idle after loading).
// Unless deleted: initialises the conditions, resolves the parent and previous idle ids (describing the idle when an
// id does not name an idle), refreshes the part at +0x48 and finishes initialising.
void TESIdleForm::FUN_1405a8c90()
{
    if (TESIdleBit(flags, 3)) {
        return;
    }
    FUN_14072aae0(conditions, this);
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
    if (formID) {
        FUN_1401549f0(&formID, FUN_140153690(this, -1));
        TESIdleForm* idle = dynamic_cast<TESIdleForm*>(FUN_140152c90(formID));
        if (!idle) {
            char description[0x200];
            Describe(description, sizeof(description));
        }
        parent = idle;
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(previous));
    if (formID) {
        FUN_1401549f0(&formID, FUN_140153690(this, -1));
        TESIdleForm* idle = dynamic_cast<TESIdleForm*>(FUN_140152c90(formID));
        if (!idle) {
            char description[0x200];
            Describe(description, sizeof(description));
        }
        previous = idle;
        FUN_141b42170(unk48);
    }
    FUN_140153d70(this, true);
}
}   // namespace f4m_1405a8c90

// @f4 0x1405a8f40
namespace f4m_1405a8f40 {
// src: PC_PDB_2019 0x1405a8f40
// v2: NiTLargeArray Compact mangling; loop-restart instead of recurse; self local for seating.

class TESForm;

template <class T>
class NiTMallocInterface {};

template <class T, class TAlloc>
class NiTLargeArray {
public:
	void** __vftable;
	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;

	void Compact();
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*> {
public:
	void InsertFormAt(unsigned int aiIndex, TESForm* apForm);
};

class TESForm {
public:
	virtual ~TESForm();
	virtual void V001();
	virtual void V002();
	virtual void V003();
	virtual void V004();
	virtual void V005();
	virtual void V006();
	virtual void V007();
	virtual void V008();
	virtual void V009();
	virtual void V010();
	virtual void V011();
	virtual void V012();
	virtual void V013();
	virtual void V014();
	virtual void V015();
	virtual void V016();
	virtual void V017();
	virtual void V018();
	virtual void V019();
	virtual void V020();
	virtual void V021();
	virtual void V022();
	virtual void V023();
	virtual void V024();
	virtual void V025();
	virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;

	char _pad08[0x18];
};

class TESIdleForm : public TESForm {
public:
	char _pad20[0x20];
	TESIdleForm* pPrevIdle;

	void FixNextIdles(NiFormArray* apArray);
};

extern void* __RTDynamicCast(
	void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
extern char g_1436cb140;
extern char g_1436cbc98;

void TESIdleForm::FixNextIdles(NiFormArray* apArray)
{
	if (!apArray) {
		return;
	}

	TESIdleForm* self = this;
	NiFormArray* array = apArray;
	char tempstring[0x200];

	for (;;) {
		unsigned int missing = 0;
		unsigned int index = 0xffffffff;
		unsigned int nextIndex = 0xffffffff;
		TESIdleForm* next = 0;
		unsigned int size = array->m_uiSize;

		for (unsigned int i = 0; i < size; ++i) {
			TESForm* form = array->m_pBase[i];
			TESIdleForm* idle = reinterpret_cast<TESIdleForm*>(
				__RTDynamicCast(form, 0, &g_1436cb140, &g_1436cbc98, 0));
			if (idle) {
				if (idle == self) {
					index = i;
				} else if (idle->pPrevIdle == self) {
					if (!next) {
						next = idle;
						nextIndex = i;
					} else {
						self->GetFormDetailedString(tempstring, 0x200);
					}
				}
			} else {
				++missing;
			}
		}

		if (index == 0xffffffff || nextIndex == 0xffffffff || nextIndex == index + 1) {
			return;
		}

		if (nextIndex >= array->m_uiSize) {
			array->m_uiSize = nextIndex + 1;
		} else if (array->m_pBase[nextIndex]) {
			--array->m_uiESize;
		}
		array->m_pBase[nextIndex] = 0;
		array->Compact();
		if (nextIndex < index) {
			++missing;
		}
		index -= missing;
		array->InsertFormAt(index + 1, next);
		array->Compact();
		self = next;
	}
}
}   // namespace f4m_1405a8f40
