// src/f4staging/f4blk_142100000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14210b800
namespace f4m_14210b800 {
// One 0x10-byte entry of the keyed table.  src: reasoned name
struct Entry {
    void* key;        // +0x00
    char pad08[8];
};

// The keyed table: data and a 64-bit count.  src: reasoned name
struct EntryTable {
    Entry* data;      // +0x00
    uint64_t count;   // +0x08
};

// One node of the intrusive list; next lives at +0x10 and the payload at +0x38.
// src: reasoned name
struct Node {
    char pad00[8];
    void* link;       // +0x08
    Node* next;       // +0x10
    char pad18[0x20];
    void* payload;    // +0x38
};

// The container holding the table, the list head node and the dirty flags.
// src: reasoned name
struct Container {
    char pad00[0x68];
    Node head;                 // +0x68
    char padA8[0x2f84 - 0xa8];
    uint32_t flags;            // +0x2f84
    char pad2f88[0x2f98 - 0x2f88];
    EntryTable table;          // +0x2f98
};

extern "C" void FUN_1421074b0(EntryTable* table, uint64_t index);
extern "C" void FUN_1422e01b0(void* payload, void* key);

// Recovers the containing node from its embedded link.  src: reasoned name
static __forceinline Node* NodeFromLink(void* link)
{
    return link != NULL ? (Node*)((char*)link - 8) : NULL;
}

// Removes every table entry with the key, then notifies the list.
// src: reasoned name
void FUN_14210b800(Container* self, void* key)
{
    uint64_t index = 0;
    while (index < self->table.count) {
        if (self->table.data[index].key == key) {
            FUN_1421074b0(&self->table, index);
            continue;
        }
        ++index;
    }

    for (Node* node = self->head.next; node != NodeFromLink(&self->head.link); node = node->next)
        FUN_1422e01b0(node->payload, key);

    self->flags |= 2;
}
}   // namespace f4m_14210b800

// @f4 0x14210b8b0
namespace f4m_14210b8b0 {
class State
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual bool Apply(uint32_t value);

    void FUN_14210ec90();
};

class StateBag
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual State* GetStateAddRef(uint32_t type);
};

struct StateRef
{
    State* object;
};

struct StateOwner
{
    uint8_t unk00[0x10];
    StateBag states;

    bool FUN_14210b8b0(uint32_t value);
};

bool StateOwner::FUN_14210b8b0(uint32_t value)
{
    StateRef state = {states.GetStateAddRef(0xb)};
    if (state.object)
    {
        bool result = state.object->Apply(value);
        state.object->FUN_14210ec90();
        return result;
    }
    return false;
}
}   // namespace f4m_14210b8b0

// @f4 0x14210b910
namespace f4m_14210b910 {
extern "C" void FUN_1422684b0(void* self);

struct Cls_14210b910 {
    uint8_t unk00[0x2fb0];
    uint64_t unk2fb0;
    uint64_t unk2fb8;
};

struct Node_14210b910 {
    uint8_t unk00[0x18];
    Node_14210b910* next;
    uint8_t unk20[0xac];
    uint8_t flagsCC;
};

extern "C" void FUN_14210b910(Cls_14210b910* self)
{
    Node_14210b910* node = reinterpret_cast<Node_14210b910*>(self->unk2fb8);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x2fb0;
    while (true) {
        uint8_t* base = (p != nullptr) ? (p - 0x10) : nullptr;
        if (node == reinterpret_cast<Node_14210b910*>(base)) {
            break;
        }
        if (node->flagsCC & 0x80) {
            FUN_1422684b0(node);
        }
        node = node->next;
    }
}
}   // namespace f4m_14210b910

// @f4 0x14210b960
namespace f4m_14210b960 {
struct ListLink {
    struct SceneNode* prev;
    struct SceneNode* next;
};

struct SceneNodeBase {
    uint64_t unk00;
    uint64_t unk08;
};

struct SceneNode : public SceneNodeBase, public ListLink {
    uint8_t unk20[0xac];
    uint8_t flags;
};

void FUN_1422684b0(SceneNode* node);
struct SceneWorld;
void FUN_14210b9d0(SceneWorld* world);

struct SceneWorld {
    void FUN_14210b960();

    uint8_t unk00[0x2f64];
    bool dirty;
    uint8_t unk2f65[0x4b];
    ListLink nodes;
};

// Updates every flagged node, then the world when dirty.
void SceneWorld::FUN_14210b960() {
    ListLink* sentinel = &nodes;
    for (SceneNode* node = nodes.next; node != static_cast<SceneNode*>(sentinel); node = node->next) {
        if (node->flags & 0x80) {
            FUN_1422684b0(node);
        }
    }
    if (dirty) {
        FUN_14210b9d0(this);
    }
}
}   // namespace f4m_14210b960
