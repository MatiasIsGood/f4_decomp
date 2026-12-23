// src/f4staging/f4blk_140c40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c48730
namespace f4m_140c48730 {
struct Entry_140c48730
{
    void* key;                  // 0x00
    void* value;                // 0x08
    Entry_140c48730* next;      // 0x10
};

void FUN_140c04300(void* object);
void FUN_140c09f80(Entry_140c48730* entry, void** value);
void FUN_140c0a010(Entry_140c48730* entry, void** value);
void FUN_140c0a000(Entry_140c48730* entry, void** value);
void FUN_141b427e0(Entry_140c48730* entry);     // key (BSFixedString) release

// BSTScatterTable layout: capacity 0x0C, free 0x10, good 0x14, sentinel 0x18, entries 0x28.
struct ScatterTable_140c48730
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;          // 0x0C
    uint32_t free;              // 0x10
    uint32_t good;              // 0x14
    void* sentinel;             // 0x18
    uint64_t pad20;
    Entry_140c48730* entries;   // 0x28

    void ResetFree() { free = capacity; good = capacity; }
};

struct TableA_140c48730 : ScatterTable_140c48730
{
    void Clear()
    {
        Entry_140c48730* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_140c09f80(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

struct TableB_140c48730 : ScatterTable_140c48730
{
    void Clear()
    {
        Entry_140c48730* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_140c0a010(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b427e0(entry);
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

struct TableC_140c48730 : ScatterTable_140c48730
{
    void Clear()
    {
        Entry_140c48730* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_140c0a000(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b427e0(entry);
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

// src: packet owner (PipboyWorkshopData, virtual function slot 2)
class PipboyWorkshopData
{
public:
    virtual void Unk00();
    virtual void Unk08();
    void FUN_140c48730();

    uint8_t pad008[0xa0];
    void* pipboyObject;         // 0xA8
    TableA_140c48730 tableA;    // 0xB0
    TableC_140c48730 tableC;    // 0xE0
    TableB_140c48730 tableB;    // 0x110
};

void PipboyWorkshopData::FUN_140c48730()
{
    FUN_140c04300(pipboyObject);
    {
        ScatterTable_140c48730* table = &tableA;
        Entry_140c48730* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_140c09f80(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
    {
        ScatterTable_140c48730* table = &tableB;
        Entry_140c48730* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_140c0a010(entry, &entry->value);
                    entry->next = 0;
                FUN_141b427e0(entry);
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
    {
        ScatterTable_140c48730* table = &tableC;
        Entry_140c48730* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_140c0a000(entry, &entry->value);
                    entry->next = 0;
                FUN_141b427e0(entry);
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
}
}   // namespace f4m_140c48730

// @f4 0x140c48ed0
namespace f4m_140c48ed0 {
struct BSFixedString {
    const char* text;
};

extern void FUN_141b10830(unsigned* result, const char* key, unsigned seed);
extern void FUN_141b42770(BSFixedString* owned, const BSFixedString* source);
extern void FUN_141b427e0(BSFixedString* owned);

template <class Value>
struct PropertyIndex {
    struct Entry {
        BSFixedString key;
        Value value;
        Entry* next;
    };
    unsigned long long tableStorage;
    unsigned allocation;
    unsigned capacity;
    unsigned freeCount;
    unsigned freePosition;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    Entry* locate(const BSFixedString& key) const {
        unsigned hash;
        FUN_141b10830(&hash, key.text, 0);
        Entry* found = 0;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    bool find(const BSFixedString& key, Value& result) const {
        Entry* found = locate(key);
        bool present = found != 0;
        if (present)
            result = found->value;
        return present;
    }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame() = 0;
    virtual void Serialize(JsonValue*) = 0;
    virtual void SerializeChanges(BinarySerializer*, bool) = 0;
    virtual unsigned char GetType() = 0;
    virtual void changed() = 0;
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue* parent;
};

template<class T>
struct PipboyScalar : PipboyValue {
    T value;
    void set(T replacement) {
        if (value != replacement) {
            value = replacement;
            changed();
        }
    }
};

struct PipboyObject : PipboyValue {
    PropertyIndex<PipboyValue*> fields;
    template<class T> T* get(const BSFixedString& name) const {
        PipboyValue* property = 0;
        fields.find(name, property);
        return static_cast<T*>(property);
    }
};
struct PipboyArray : PipboyValue { PipboyObject** items; };
struct RecordTest {
    virtual void slot0();
    virtual unsigned char test(void* keyword, unsigned flags);
};
struct PropertyRecord { unsigned char header[0x50]; RecordTest keywords; };
typedef int (*Evaluation)(PropertyRecord*);
struct PropertyUpdater {
    unsigned char header[0xe0];
    PropertyIndex<Evaluation> evaluators;
};
extern unsigned FUN_140c04260(PipboyArray* array);
extern BSFixedString DAT_145a69dc8, DAT_145a69da0, DAT_145a69db0, DAT_145a69db8;
extern void* DAT_1459dd7f0;

void FUN_140c48ed0(PropertyUpdater* updater, PipboyObject* root, PropertyRecord* record) {
    PipboyArray* list = root->get<PipboyArray>(DAT_145a69dc8);
    unsigned count = FUN_140c04260(list);
    int status = 0;
    for (unsigned i = 0; i < count; ++i) {
        PipboyObject* item = list->items[i];
        PipboyScalar<BSFixedString>* label = item->get<PipboyScalar<BSFixedString> >(DAT_145a69da0);
        BSFixedString key;
        FUN_141b42770(&key, &label->value);
        Evaluation evaluate;
        bool found = updater->evaluators.find(key, evaluate);
        FUN_141b427e0(&key);
        if (found) {
            int result = evaluate(record);
            item->get<PipboyScalar<int> >(DAT_145a69db0)->set(result);
            if (result < 0)
                status = -1;
        }
    }
    void* keyword = DAT_1459dd7f0;
    PipboyScalar<bool>* flag = root->get<PipboyScalar<bool> >(DAT_145a69db8);
    flag->set(record->keywords.test(keyword, 0) != 0);
    root->get<PipboyScalar<int> >(DAT_145a69db0)->set(status);
}
}   // namespace f4m_140c48ed0
