// src/f4staging/f4blk_1405a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1405a5790
namespace f4m_1405a5790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct EntryName {
    void FUN_1401b2cf0();

    void* text;
};

struct EntryData {
    void FUN_140169080();

    void* unk00;
    void* unk08;
};

// Entry kept in the owner's list: two names and a data block.
struct Entry {
    static void* operator new(size_t size) { return AllocateFromHeap(size); }
    static void operator delete(void* memory);

    Entry()
    {
        name.FUN_1401b2cf0();
        label.FUN_1401b2cf0();
        data.FUN_140169080();
    }

    EntryName name;
    EntryName label;
    EntryData data;
};

template <class T> struct SimpleList {
    struct Node {
        static void* operator new(size_t size) { return AllocateFromHeap(size); }
        static void operator delete(void* memory);

        Node(T* value) : item(value), next(0) {}

        T* item;
        Node* next;
    };

    Node head;
};

struct EntryOwner {
    uint8_t unk00[0xe0];
    SimpleList<Entry> entries;

    uint32_t FUN_1405a5790();
};

// Creates a new entry, appends it to the list and returns its index.
uint32_t EntryOwner::FUN_1405a5790()
{
    uint32_t index = 0;
    Entry* entry = new Entry();
    SimpleList<Entry>::Node* last = 0;
    SimpleList<Entry>::Node* node = &entries.head;
    while (node) {
        SimpleList<Entry>::Node* next = node->next;
        if (!next && !node->item)
            break;
        ++index;
        last = node;
        node = next;
    }
    if (last) {
        if (entry) {
            SimpleList<Entry>::Node* tail = last;
            while (tail->next)
                tail = tail->next;
            if (tail->item)
                tail->next = new SimpleList<Entry>::Node(entry);
            else
                tail->item = entry;
        }
    } else if (entry) {
        SimpleList<Entry>::Node& head = entries.head;
        if (head.item) {
            SimpleList<Entry>::Node* moved = new SimpleList<Entry>::Node(head.item);
            moved->next = head.next;
            head.next = moved;
        }
        head.item = entry;
    }
    return index;
}
}   // namespace f4m_1405a5790
