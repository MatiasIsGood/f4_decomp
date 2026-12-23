// src/f4staging/f4blk_142040000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14204a020
namespace f4m_14204a020 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_141b83380(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_14204a020(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_14204a020(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_141b83380(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_14204a020

// @f4 0x14204a090
namespace f4m_14204a090 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_14204a100(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_14204a090(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_14204a090(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_14204a100(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_14204a090

// @f4 0x14204a100
namespace f4m_14204a100 {
struct PtrArray_14204a100
{
    void** data;        
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;      
    uint32_t unk14;
};

void FUN_14210ec90(void* object);

void FUN_14204a100(PtrArray_14204a100* array, uint32_t index, uint32_t count)
{
    uint32_t tail = array->size - index - count;
    uint32_t moved = tail < count ? tail : count;
    void** item = array->data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        void* object = *item;
        if (object != 0)
            FUN_14210ec90(object);
        ++item;
    }
    uint32_t source = array->size - moved;
    ((BSTArrayBase*)&array->size)->MoveItems(array->data, index, source, moved, sizeof(void*));
    array->size -= count;
}
}   // namespace f4m_14204a100

// @f4 0x14204a1b0
namespace f4m_14204a1b0 {
class BSFixedString {
public:
    ~BSFixedString();
    uint64_t data;
};

struct Arr_14204a1b0 {
    BSFixedString* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void FUN_14204a1b0(Arr_14204a1b0* arr, uint32_t index, uint32_t count) {
    uint32_t moveCount = count;
    uint32_t tail = arr->base.size - index - count;
    if (tail < moveCount) {
        moveCount = tail;
    }
    BSFixedString* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            it->~BSFixedString();
            ++it;
            --i;
        } while (i);
    }
    uint32_t src = arr->base.size - moveCount;
    arr->base.MoveItems(arr->data, index, src, moveCount, sizeof(BSFixedString));
    arr->base.size -= count;
}
}   // namespace f4m_14204a1b0

// @f4 0x14204a270
namespace f4m_14204a270 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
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

extern HashEntry* FUN_142048a80(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool FUN_14204a270(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_142048a80(table, entries);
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
}   // namespace f4m_14204a270

// @f4 0x14204a3c0
namespace f4m_14204a3c0 {
struct HashMap_14204a3c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142046a80(HashMap_14204a3c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142049dd0(HashMap_14204a3c0* map);

void FUN_14204a3c0(HashMap_14204a3c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142046a80(map, map->entries, keyHash, key, value, &result))
        FUN_142049dd0(map);
}
}   // namespace f4m_14204a3c0

// @f4 0x14204a470
namespace f4m_14204a470 {
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_14210ec90(void* p);

struct Cls_14204a470 {
    uint64_t unk00;
    void* ptr08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Src_14204a470 {
    void* ptr00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14204a470(Cls_14204a470* self, Src_14204a470* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        FUN_14210ec90(q);
    }
    self->ptr08 = src->ptr00;
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
}
}   // namespace f4m_14204a470

// @f4 0x14204a4c0
namespace f4m_14204a4c0 {
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_14210ec90(void* p);

struct Cls_14204a470 {
    uint64_t unk00;
    void* ptr08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Src_14204a470 {
    void* ptr00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14204a4c0(Cls_14204a470* self, Src_14204a470* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        FUN_14210ec90(q);
    }
    self->ptr08 = src->ptr00;
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
}
}   // namespace f4m_14204a4c0

// @f4 0x14204a830
namespace f4m_14204a830 {
extern int DAT_1465776f8;
extern unsigned char DAT_1465776f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00af0();

void* FUN_14204a830()
{
    if ((DAT_1465776f8 & 1) == 0)
    {
        DAT_1465776f8 = DAT_1465776f8 | 1;
        FUN_141b41d40(DAT_1465776f0, "BarterMenu");
        FUN_142936bcc(FUN_142c00af0);
    }
    return DAT_1465776f0;
}
}   // namespace f4m_14204a830

// @f4 0x14204a890
namespace f4m_14204a890 {
extern int DAT_146577708;
extern unsigned char DAT_146577700[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b00();

void* FUN_14204a890()
{
    if ((DAT_146577708 & 1) == 0)
    {
        DAT_146577708 = DAT_146577708 | 1;
        FUN_141b41d40(DAT_146577700, "BookMenu");
        FUN_142936bcc(FUN_142c00b00);
    }
    return DAT_146577700;
}
}   // namespace f4m_14204a890

// @f4 0x14204a8f0
namespace f4m_14204a8f0 {
extern int DAT_146577718;
extern unsigned char DAT_146577710[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ad0();

void* FUN_14204a8f0()
{
    if ((DAT_146577718 & 1) == 0)
    {
        DAT_146577718 = DAT_146577718 | 1;
        FUN_141b41d40(DAT_146577710, "BSOverlayMenu");
        FUN_142936bcc(FUN_142c00ad0);
    }
    return DAT_146577710;
}
}   // namespace f4m_14204a8f0

// @f4 0x14204a950
namespace f4m_14204a950 {
extern int DAT_146577728;
extern unsigned char DAT_146577720[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b10();

void* FUN_14204a950()
{
    if ((DAT_146577728 & 1) == 0)
    {
        DAT_146577728 = DAT_146577728 | 1;
        FUN_141b41d40(DAT_146577720, "ButtonBarMenu");
        FUN_142936bcc(FUN_142c00b10);
    }
    return DAT_146577720;
}
}   // namespace f4m_14204a950

// @f4 0x14204a9b0
namespace f4m_14204a9b0 {
extern int DAT_146577738;
extern unsigned char DAT_146577730[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b20();

void* FUN_14204a9b0()
{
    if ((DAT_146577738 & 1) == 0)
    {
        DAT_146577738 = DAT_146577738 | 1;
        FUN_141b41d40(DAT_146577730, "ButtonBarWidget");
        FUN_142936bcc(FUN_142c00b20);
    }
    return DAT_146577730;
}
}   // namespace f4m_14204a9b0

// @f4 0x14204aa10
namespace f4m_14204aa10 {
extern int DAT_146577748;
extern unsigned char DAT_146577740[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b30();

void* FUN_14204aa10()
{
    if ((DAT_146577748 & 1) == 0)
    {
        DAT_146577748 = DAT_146577748 | 1;
        FUN_141b41d40(DAT_146577740, "CloseMenu");
        FUN_142936bcc(FUN_142c00b30);
    }
    return DAT_146577740;
}
}   // namespace f4m_14204aa10

// @f4 0x14204aa70
namespace f4m_14204aa70 {
extern int DAT_146577758;
extern unsigned char DAT_146577750[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b40();

void* FUN_14204aa70()
{
    if ((DAT_146577758 & 1) == 0)
    {
        DAT_146577758 = DAT_146577758 | 1;
        FUN_141b41d40(DAT_146577750, "ClosingAllMenus");
        FUN_142936bcc(FUN_142c00b40);
    }
    return DAT_146577750;
}
}   // namespace f4m_14204aa70

// @f4 0x14204aad0
namespace f4m_14204aad0 {
extern int DAT_146577768;
extern unsigned char DAT_146577760[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b60();

void* FUN_14204aad0()
{
    if ((DAT_146577768 & 1) == 0)
    {
        DAT_146577768 = DAT_146577768 | 1;
        FUN_141b41d40(DAT_146577760, "Console");
        FUN_142936bcc(FUN_142c00b60);
    }
    return DAT_146577760;
}
}   // namespace f4m_14204aad0

// @f4 0x14204ab30
namespace f4m_14204ab30 {
extern int DAT_146577778;
extern unsigned char DAT_146577770[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b50();

void* FUN_14204ab30()
{
    if ((DAT_146577778 & 1) == 0)
    {
        DAT_146577778 = DAT_146577778 | 1;
        FUN_141b41d40(DAT_146577770, "ConsoleNativeUIMenu");
        FUN_142936bcc(FUN_142c00b50);
    }
    return DAT_146577770;
}
}   // namespace f4m_14204ab30

// @f4 0x14204ab90
namespace f4m_14204ab90 {
extern int DAT_146577788;
extern unsigned char DAT_146577780[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b70();

void* FUN_14204ab90()
{
    if ((DAT_146577788 & 1) == 0)
    {
        DAT_146577788 = DAT_146577788 | 1;
        FUN_141b41d40(DAT_146577780, "ContainerMenu");
        FUN_142936bcc(FUN_142c00b70);
    }
    return DAT_146577780;
}
}   // namespace f4m_14204ab90

// @f4 0x14204abf0
namespace f4m_14204abf0 {
extern int DAT_146577798;
extern unsigned char DAT_146577790[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b80();

void* FUN_14204abf0()
{
    if ((DAT_146577798 & 1) == 0)
    {
        DAT_146577798 = DAT_146577798 | 1;
        FUN_141b41d40(DAT_146577790, "CookingMenu");
        FUN_142936bcc(FUN_142c00b80);
    }
    return DAT_146577790;
}
}   // namespace f4m_14204abf0

// @f4 0x14204ac50
namespace f4m_14204ac50 {
extern int DAT_1465777a8;
extern unsigned char DAT_1465777a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00b90();

void* FUN_14204ac50()
{
    if ((DAT_1465777a8 & 1) == 0)
    {
        DAT_1465777a8 = DAT_1465777a8 | 1;
        FUN_141b41d40(DAT_1465777a0, "CraftingMenu");
        FUN_142936bcc(FUN_142c00b90);
    }
    return DAT_1465777a0;
}
}   // namespace f4m_14204ac50

// @f4 0x14204acb0
namespace f4m_14204acb0 {
extern int DAT_1465777b8;
extern unsigned char DAT_1465777b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ba0();

void* FUN_14204acb0()
{
    if ((DAT_1465777b8 & 1) == 0)
    {
        DAT_1465777b8 = DAT_1465777b8 | 1;
        FUN_141b41d40(DAT_1465777b0, "CreationClubMenu");
        FUN_142936bcc(FUN_142c00ba0);
    }
    return DAT_1465777b0;
}
}   // namespace f4m_14204acb0

// @f4 0x14204ad10
namespace f4m_14204ad10 {
extern int DAT_1465777c8;
extern unsigned char DAT_1465777c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00bb0();

void* FUN_14204ad10()
{
    if ((DAT_1465777c8 & 1) == 0)
    {
        DAT_1465777c8 = DAT_1465777c8 | 1;
        FUN_141b41d40(DAT_1465777c0, "CreditsMenu");
        FUN_142936bcc(FUN_142c00bb0);
    }
    return DAT_1465777c0;
}
}   // namespace f4m_14204ad10

// @f4 0x14204ad70
namespace f4m_14204ad70 {
extern int DAT_1465777d8;
extern unsigned char DAT_1465777d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00bc0();

void* FUN_14204ad70()
{
    if ((DAT_1465777d8 & 1) == 0)
    {
        DAT_1465777d8 = DAT_1465777d8 | 1;
        FUN_141b41d40(DAT_1465777d0, "CursorMenu");
        FUN_142936bcc(FUN_142c00bc0);
    }
    return DAT_1465777d0;
}
}   // namespace f4m_14204ad70

// @f4 0x14204add0
namespace f4m_14204add0 {
extern int DAT_1465777e8;
extern unsigned char DAT_1465777e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00bd0();

void* FUN_14204add0()
{
    if ((DAT_1465777e8 & 1) == 0)
    {
        DAT_1465777e8 = DAT_1465777e8 | 1;
        FUN_141b41d40(DAT_1465777e0, "DebugTextMenu");
        FUN_142936bcc(FUN_142c00bd0);
    }
    return DAT_1465777e0;
}
}   // namespace f4m_14204add0

// @f4 0x14204ae30
namespace f4m_14204ae30 {
extern int DAT_1465777f8;
extern unsigned char DAT_1465777f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00be0();

void* FUN_14204ae30()
{
    if ((DAT_1465777f8 & 1) == 0)
    {
        DAT_1465777f8 = DAT_1465777f8 | 1;
        FUN_141b41d40(DAT_1465777f0, "DialogueHideButtons");
        FUN_142936bcc(FUN_142c00be0);
    }
    return DAT_1465777f0;
}
}   // namespace f4m_14204ae30

// @f4 0x14204ae90
namespace f4m_14204ae90 {
extern uint32_t DAT_146577808;
extern void* DAT_146577800;
extern void DAT_142c00bf0();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*func)());

// src: STRING "DialogueInDialogueCamera": returns the lazily constructed cached string.
void** GetDialogueInDialogueCameraString()
{
    if (!(DAT_146577808 & 1)) {
        DAT_146577808 |= 1;
        FUN_141b41d40(&DAT_146577800, "DialogueInDialogueCamera");
        FUN_142936bcc(DAT_142c00bf0);
    }
    return &DAT_146577800;
}
}   // namespace f4m_14204ae90

// @f4 0x14204aef0
namespace f4m_14204aef0 {
extern int DAT_146577818;
extern unsigned char DAT_146577810[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c00();

void* FUN_14204aef0()
{
    if ((DAT_146577818 & 1) == 0)
    {
        DAT_146577818 = DAT_146577818 | 1;
        FUN_141b41d40(DAT_146577810, "DialogueLookingAtSpeaker");
        FUN_142936bcc(FUN_142c00c00);
    }
    return DAT_146577810;
}
}   // namespace f4m_14204aef0

// @f4 0x14204af50
namespace f4m_14204af50 {
extern int DAT_146577828;
extern unsigned char DAT_146577820[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c10();

void* FUN_14204af50()
{
    if ((DAT_146577828 & 1) == 0)
    {
        DAT_146577828 = DAT_146577828 | 1;
        FUN_141b41d40(DAT_146577820, "DialogueMenu");
        FUN_142936bcc(FUN_142c00c10);
    }
    return DAT_146577820;
}
}   // namespace f4m_14204af50

// @f4 0x14204afb0
namespace f4m_14204afb0 {
extern int DAT_146577838;
extern unsigned char DAT_146577830[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c20();

void* FUN_14204afb0()
{
    if ((DAT_146577838 & 1) == 0)
    {
        DAT_146577838 = DAT_146577838 | 1;
        FUN_141b41d40(DAT_146577830, "DialogueSetButtonText");
        FUN_142936bcc(FUN_142c00c20);
    }
    return DAT_146577830;
}
}   // namespace f4m_14204afb0
