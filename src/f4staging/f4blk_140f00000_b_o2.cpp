// src/f4staging/f4blk_140f00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x140f0b080
namespace f4m_140f0b080 {
struct Item_140f0b080
{
    char pad00[0x48];
    int32_t key;                // 0x48
};

struct Node_140f0b080
{
    Item_140f0b080* item;       // 0x00
    Node_140f0b080* next;       // 0x08
};

class Owner_140f0b080
{
public:
    Item_140f0b080* FUN_140f0b080(int32_t kind, int32_t key);

    char pad00[0xc0];
    Node_140f0b080* lists[8];   // 0xc0
};

Item_140f0b080* Owner_140f0b080::FUN_140f0b080(int32_t kind, int32_t key)
{
    if ((uint32_t)kind <= 7)
    {
        Node_140f0b080* node = lists[kind];
        Item_140f0b080* result = 0;
        while (node && node->item && !result)
        {
            Item_140f0b080* item = node->item;
            node = node->next;
            if (item && item->key == key)
                result = item;
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_140f0b080

// @f4 0x140f0b210
namespace f4m_140f0b210 {
struct Node_140f0b210 {
    uint64_t key;
    Node_140f0b210* next;
};

struct Container_140f0b210 {
    uint8_t unk00[0xC0];
    Node_140f0b210* buckets[1];
};

extern "C" uint16_t FUN_140f0b210(Container_140f0b210* self, int32_t index, uint64_t key)
{
    uint16_t count = 0;
    Node_140f0b210* node = self->buckets[index];
    for (;;) {
        if (node == nullptr) {
            return 0;
        }
        Node_140f0b210* next = node->next;
        if (next == nullptr && node->key == 0) {
            return 0;
        }
        if (key == node->key) {
            return count;
        }
        ++count;
        node = next;
    }
}
}   // namespace f4m_140f0b210

// @f4 0x140f0b260
namespace f4m_140f0b260 {
// A singly linked list node (an empty list is one node with no item).
struct Node_140f0b260
{
    void*           item; // 0x00
    Node_140f0b260* next; // 0x08
};

struct Object_140f0b260
{
    void* FUN_140f0b260(int32_t list, uint16_t index) const;

    uint8_t         unk00[0xc0];
    Node_140f0b260* lists[8]; // 0xc0
};

// Returns the item at the index in one of the lists, or null.
void* Object_140f0b260::FUN_140f0b260(int32_t list, uint16_t index) const
{
    uint16_t i = 0;
    for (Node_140f0b260* node = lists[list]; node; node = node->next)
    {
        if (!node->next && !node->item)
        {
            return NULL;
        }
        if (i == index)
        {
            return node->item;
        }
        ++i;
    }
    return NULL;
}
}   // namespace f4m_140f0b260

// @f4 0x140f0b670
namespace f4m_140f0b670 {
class TESFaction;struct Crime{unsigned char unknown00[0x60];TESFaction*faction;void FUN_140f501a0();};typedef BSSimpleList<Crime*>List;void FUN_1400aa840(List*);
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;
inline void Free(void*p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}
class ProcessLists{public:unsigned char unknown00[0xc0];List*GlobalCrimeListArray[7];void RemoveCrimeFactionCrime(TESFaction*);};
// src: PC_PDB_2019 0x140f0b670
void ProcessLists::RemoveCrimeFactionCrime(TESFaction*faction){List**begin=GlobalCrimeListArray;List**end=begin+7;for(List**entry=begin;entry!=end;++entry){List*head=*entry;List*current=head;while(current){List*next=current->m_pkNext;if(!next&&!current->m_item)break;Crime*crime=current->m_item;if(crime&&crime->faction==faction){
 List*following=head->m_pkNext;if(following||head->m_item){List*node=head;List*previous=head;while(node&&node->m_item!=crime){previous=node;node=node->m_pkNext;}if(node){if(node==head){if(following){head->m_pkNext=following->m_pkNext;head->m_item=following->m_item;following->m_pkNext=0;FUN_1400aa840(following);Free(following);}else head->m_item=0;}else{previous->m_pkNext=node->m_pkNext;node->m_pkNext=0;FUN_1400aa840(node);Free(node);}}}crime->FUN_140f501a0();Free(crime);current=head;}else current=next;}}}
}   // namespace f4m_140f0b670
