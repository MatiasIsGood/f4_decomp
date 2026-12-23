// src/f4staging/f4blk_141730000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x141732390
namespace f4m_141732390 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};

extern "C" const char DAT_142c4bb83[];

// A text read back from the save file into a local buffer.
struct SaveText {
    char buffer[260];
    char* data;
    uint32_t length;
    SaveText() : data(0), length(0) {}
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};

// The name pointer of a setting; the low bit is a flag.
struct SettingName {
    uint64_t bits;
    const char* Get() const { return (const char*)(bits & ~(uint64_t)1); }
};

struct Block48 {
    __m128 rows[3];
};

struct BlockHeader {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    int16_t blockOffset;    // 14
};

struct BlockRef {
    BlockHeader* header;
};

struct RestoreOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BlockRef* blocks;       // 30
    uint64_t unk0x38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* defaultTarget;    // 80
};

struct RestoreContext {
    RestoreOwner* owner;    // 00
    void* target;           // 08
    void* saveData;         // 10
};

struct SettingItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    SettingName name;       // 38
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t kind;           // 43
    uint32_t unk44;
};

struct BoolItem : SettingItem {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
    uint8_t value;          // 69
};

struct ColorItem : SettingItem {
    uint64_t unk0x48;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint8_t enabled;        // c0
    float unkc4;
    float unkc8;
    uint8_t unkcc[1];
    float unkd0;
    Block48 blockE0;
    Block48 block110;
    __m128 block140;
    uint8_t unk150;
};

struct FloatItem : SettingItem {
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    float value;            // 5c
};

struct ListEntry {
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint32_t unk200;
    uint32_t unk204;
    uint64_t unk208;
};

struct ListItem : SettingItem {
    uint64_t unk0x48;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    ListEntry* listA;       // 270
    int32_t listACount;     // 278
    uint32_t unk27c;
    ListEntry* listB;       // 280
    int32_t listBCount;     // 288
    uint32_t unk28c;
    uint64_t unk0x290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint32_t unk2f8;
    uint8_t unk2fc;
    uint8_t flagA;          // 2fd
    uint8_t flagB;          // 2fe
    uint8_t flagC;          // 2ff
    float amount[1];        // 300
    uint8_t flagD;          // 304
};

struct ByteItem : SettingItem {
    uint64_t unk0x48;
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
    uint8_t value;          // a0
};

struct ShortItem : SettingItem {
    uint64_t unk0x48;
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
    uint16_t value;         // a0
};

struct TimeItem : SettingItem {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;
    float value;            // 74
};

struct MatrixItem : SettingItem {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    float unk80;
    Block48 block90;
    float unkc0;
};

void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);
void FUN_141705fa0(void* saveData, SettingName* name, SaveText* out);
void FUN_14173e6f0(void* target, RestoreContext* context, SettingItem* item, bool notify);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

struct SavedListEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint32_t unke0;
    uint32_t unke4;
    uint32_t unke8;
    uint32_t unkec;
    uint32_t unkf0;
    uint32_t unkf4;
    uint32_t unkf8;
};

struct SavedListAllocator {
    void* owner;
    SavedListEntry* data;
    uint32_t capacity;
};

void FUN_141b114b0(SavedListAllocator* allocator);

struct SavedList : SavedListAllocator, BSTArrayBase {
    SavedList() { owner = 0; data = 0; capacity = 0; FUN_141b10d00(this); }
    ~SavedList()
    {
        if (data) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    SavedList& operator=(const SavedList& other);
    SavedListEntry& operator[](uint32_t index) { return data[index]; }
};

void FUN_14162a0a0(const SavedList* source, SavedList* dest);

inline SavedList& SavedList::operator=(const SavedList& other)
{
    FUN_14162a0a0(&other, this);
    return *this;
}

struct SavedLists {
    uint8_t flagA;
    uint8_t flagB;
    uint8_t flagC;
    float amount;
    uint8_t flagD;
    SavedList listA;
    SavedList listB;
    SavedLists() : flagA(0), flagB(0), flagC(0), amount(0.0f), flagD(0) {}
};

void FUN_141730650(SavedListEntry* source, ListEntry* dest);

struct SavedColor {
    uint8_t enabled;
    float unk04;
    float unk08;
    uint8_t unk0c;
    float unk10;
    float block14[12];
    float block44[12];
    float block74[4];
    uint8_t unk84;
    SavedColor() : enabled(0), unk04(0.0f), unk08(0.0f), unk0c(0), unk10(0.0f), unk84(0) {}
};

struct SavedMatrix {
    float block00[12];
    float block30[12];
    float unk60;
    float unk64;
    SavedMatrix() : unk60(0.0f), unk64(0.0f) {}
};

template <class V>
struct SettingEntry {
    const char* key;
    V value;
    SettingEntry* next;
};

template <class V>
struct SettingMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SettingEntry<V>* sentinel;
    uint64_t unk18;
    SettingEntry<V>* entries;

    bool FUN_14162ada0(SettingEntry<V>* table, uint32_t hash, const BSFixedString* key, V* out);
    bool FUN_14162b1b0(SettingEntry<V>* table, uint32_t hash, const BSFixedString* key, V* out);

    bool GetColor(const BSFixedString& key, V& out)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        return FUN_14162ada0(entries, hash, &key, &out);
    }

    bool GetMatrix(const BSFixedString& key, V& out)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        return FUN_14162b1b0(entries, hash, &key, &out);
    }

    bool Get(const BSFixedString& key, V& out)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        SettingEntry<V>* found = 0;
        if (entries) {
            SettingEntry<V>* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            out = found->value;
        return ok;
    }
};

template <class V>
struct SettingTable {
    void* unk00;
    SettingMap<V> map;
};


struct SettingTables {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SettingTable<bool>* bools;          // 18
    uint64_t unk20;
    uint64_t unk28;
    SettingTable<float>* times;         // 30
    SettingTable<float>* floats;        // 38
    SettingTable<SavedLists>* lists;    // 40
    SettingTable<uint8_t>* bytes;       // 48
    SettingTable<SavedMatrix>* matrices; // 50
    uint64_t unk58;
    uint64_t unk60;
    SettingTable<SavedColor>* colors;   // 68
    uint64_t unk70;
    uint64_t unk78;
    SettingTable<uint16_t>* shorts;     // 80
};

// Puts the values kept in the save file back into one setting.
class SaveDataRestoreFunctor {
public:
    bool FUN_141732390(RestoreContext* context, SettingItem* item);

    void* vtable;
    SettingTables* tables;  // 08
};

bool SaveDataRestoreFunctor::FUN_141732390(RestoreContext* context, SettingItem* item)
{
    uint32_t kind = item->kind;
    void* saveData = context->saveData;
    if (kind == 0x4b) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        bool value;
        if (tables->bools->map.Get(name, value)) {
            BoolItem* it = static_cast<BoolItem*>(item);
            if ((it->value != 0) != value) {
                it->value = value;
                void* target = context->target;
                if (!target)
                    target = context->owner->defaultTarget;
                FUN_14173e6f0(target, context, item, true);
            }
        }
    } else if (kind == 0x6a) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        SavedColor saved;
        ColorItem* it = static_cast<ColorItem*>(item);
        if (tables->colors->map.GetColor(name, saved)) {
            it->enabled = saved.enabled;
            it->unkc4 = saved.unk04;
            it->unkc8 = saved.unk08;
            it->unkcc[0] = saved.unk0c;
            it->unkd0 = saved.unk10;
            memcpy_s(&it->blockE0, sizeof(saved.block14), saved.block14, sizeof(saved.block14));
            memcpy_s(&it->block110, sizeof(saved.block44), saved.block44, sizeof(saved.block44));
            memcpy_s(&it->block140, sizeof(saved.block74), saved.block74, sizeof(saved.block74));
            it->unk150 = saved.unk84;
        }
    } else if (kind == 0x73) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        float value;
        if (tables->floats->map.Get(name, value))
            static_cast<FloatItem*>(item)->value = value;
    } else if (kind == 0x74) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        SavedLists saved;
        ListItem* it = static_cast<ListItem*>(item);
        SettingTable<SavedLists>* lists = tables->lists;
        uint32_t hash;
        FUN_141b10830(&hash, name.data, 0);
        SettingEntry<SavedLists>* found = 0;
        if (lists->map.entries) {
            SettingEntry<SavedLists>* e = &lists->map.entries[size_t(hash) & (lists->map.capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == name.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != lists->map.sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            saved = found->value;
        if (ok) {
            it->flagA = saved.flagA;
            it->flagB = saved.flagB;
            it->flagC = saved.flagC;
            it->amount[0] = saved.amount;
            it->flagD = saved.flagD;
            for (int32_t i = 0; i < it->listACount; ++i) {
                if (i < (int32_t)saved.listA.size)
                    FUN_141730650(&saved.listA[i], &it->listA[i]);
            }
            for (int32_t i = 0; i < it->listBCount; ++i) {
                if (i < (int32_t)saved.listB.size)
                    FUN_141730650(&saved.listB[i], &it->listB[i]);
            }
        }
    } else if (kind == 0x76) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        uint8_t value;
        if (tables->bytes->map.Get(name, value))
            static_cast<ByteItem*>(item)->value = value;
    } else if (kind == 0x7b) {
        BSFixedString name(item->name.Get());
        float value;
        if (tables->times->map.Get(name, value))
            static_cast<TimeItem*>(item)->value = value;
    } else if (kind == 0x7c) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        SavedMatrix saved;
        if (tables->matrices->map.GetMatrix(name, saved)) {
            MatrixItem* it = static_cast<MatrixItem*>(item);
            Block48 first;
            memcpy_s(&first, sizeof(first), saved.block00, sizeof(first));
            Block48 second;
            memcpy_s(&second, sizeof(second), saved.block30, sizeof(second));
            BlockHeader* header = context->owner->blocks->header;
            Block48* dst = (Block48*)(header->blockOffset + (uint8_t*)header);
            dst->rows[0] = first.rows[0];
            dst->rows[1] = first.rows[1];
            dst->rows[2] = first.rows[2];
            it->block90.rows[0] = second.rows[0];
            it->block90.rows[1] = second.rows[1];
            it->block90.rows[2] = second.rows[2];
            it->unk80 = saved.unk60;
            it->unkc0 = saved.unk64;
        }
    } else if (kind == 0x7f) {
        SaveText text;
        FUN_141705fa0(saveData, &item->name, &text);
        BSFixedString name(text.c_str());
        uint16_t value;
        if (tables->shorts->map.Get(name, value))
            static_cast<ShortItem*>(item)->value = value;
    }
    return true;
}
}   // namespace f4m_141732390
