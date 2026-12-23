// src/f4staging/f4blk_141c00000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c0f030
namespace f4m_141c0f030 {
void FUN_141b10830(uint32_t* crc, const void* value, uint32_t seed);

// A node the map holds; the class is not identified yet.
struct Unknown141c0f030Node {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float weight;
};

// A map key: the address of a pooled string.
struct Unknown141c0f030Key {
    const char* data;
};

// One slot of the map.
struct Unknown141c0f030Entry {
    const char* key;
    Unknown141c0f030Node* value;
    Unknown141c0f030Entry* next;
};

// A hash map from pooled strings to nodes.  src: modding community (BSTScatterTable layout)
struct Unknown141c0f030Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown141c0f030Entry* sentinel;
    void* unk20;
    Unknown141c0f030Entry* entries;

    bool Find(const Unknown141c0f030Key& key, Unknown141c0f030Node*& value)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        Unknown141c0f030Entry* found = nullptr;
        if (entries) {
            Unknown141c0f030Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != nullptr;
        if (result) {
            value = found->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
class Unknown141c0f030 {
public:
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
    void* unk58;
    void* unk60;
    void* unk68;
    Unknown141c0f030Map nodes;

    bool FUN_141c0f030(const Unknown141c0f030Key& first, const Unknown141c0f030Key& second, float weight);
};

// Splits a weight between two named nodes: the first gets weight, the second the rest of 1, neither below zero.
bool Unknown141c0f030::FUN_141c0f030(const Unknown141c0f030Key& first, const Unknown141c0f030Key& second, float weight)
{
    Unknown141c0f030Node* firstNode;
    Unknown141c0f030Node* secondNode;
    if (nodes.Find(first, firstNode) && nodes.Find(second, secondNode)) {
        firstNode->weight = weight;
        if (firstNode->weight < 0.0f) {
            firstNode->weight = 0.0f;
        }
        secondNode->weight = 1.0f - weight;
        if (secondNode->weight < 0.0f) {
            secondNode->weight = 0.0f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141c0f030
