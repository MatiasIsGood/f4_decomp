// src/f4staging/f4blk_140000000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14000c140
namespace f4m_14000c140 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000c140(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000c140

// @f4 0x14000c1c0
namespace f4m_14000c1c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000c1c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000c1c0

// @f4 0x14000c250
namespace f4m_14000c250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000c250(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000c250

// @f4 0x14000c2a0
namespace f4m_14000c2a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000c2a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000c2a0

// @f4 0x14000c320
namespace f4m_14000c320 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14000c320(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14000c320

// @f4 0x14000c340
namespace f4m_14000c340 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14000c340(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14000c340

// @f4 0x14000c3a0
namespace f4m_14000c3a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14000c3a0(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000c3a0

// @f4 0x14000c400
namespace f4m_14000c400 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14000c400(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000c400

// @f4 0x14000c470
namespace f4m_14000c470 {
// FUN_14000c470: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct Self14000c470 {
    void* f00;
    int   f08;
    float value;
};
float FUN_14000c470(Self14000c470* self) { return self->value; }
}   // namespace f4m_14000c470

// @f4 0x14000c480
namespace f4m_14000c480 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity DAT_1458cd050;

class BGSAIWorldLocationRefRadius;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual const void* FUN_14000c480() const;
};

const void* BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::FUN_14000c480() const
{
    return &DAT_1458cd050;
}
}   // namespace f4m_14000c480

// @f4 0x14000c490
namespace f4m_14000c490 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14000c490(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14000c490

// @f4 0x14000c4b0
namespace f4m_14000c4b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14000c4b0(void **item);
};

bool HolderStub::FUN_14000c4b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14000c4b0

// @f4 0x14000c4f0
namespace f4m_14000c4f0 {
// Copies a 32-bit value into the destination and returns the destination.
uint32_t* FUN_14000c4f0(uint32_t* dest, const uint32_t* src)
{
    *dest = *src;
    return dest;
}
}   // namespace f4m_14000c4f0

// @f4 0x14000c500
namespace f4m_14000c500 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000c500(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000c500

// @f4 0x14000c550
namespace f4m_14000c550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000c550(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000c550

// @f4 0x14000c7b0
namespace f4m_14000c7b0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct OwnedObject;
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,void*,bool);
void FUN_14249c4f0(void* request);

struct Ref_14000c7b0 {
    virtual void unk00(uint32_t flags);
    uint32_t unk08;
};

struct Req_14000c7b0 {
    uint32_t unk00;
};

struct Res_14000c7b0 {
    uint32_t unk00;
    uint32_t unk04;
    Ref_14000c7b0* unk08;
    Req_14000c7b0* request;
};

struct Own_14000c7b0 {
    void* unk00;
    Ref_14000c7b0* shared;
    uint8_t active;
};

void FUN_1424a4430(Res_14000c7b0* result);
bool FUN_1424a4760(void* source, Res_14000c7b0* result);
void FUN_140dae740(void* target, Ref_14000c7b0** slot, Req_14000c7b0** request, bool flag);

static inline void ReleaseRef_14000c7b0(Ref_14000c7b0* ref)
{
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&ref->unk08)) == 0)
        ref->unk00(1);
}

bool FUN_14000c7b0(Own_14000c7b0* owner, void* target)
{
    bool changed = false;

    if (owner->active)
    {
        Res_14000c7b0 res;
        FUN_1424a4430(&res);

        if (FUN_1424a4760(owner->unk00, &res))
        {
            if (res.unk00 == 0 && res.unk08 == owner->shared)
            {
                FUN_140dae740(target, &owner->shared, &res.request, true);

                Ref_14000c7b0* old = owner->shared;
                if (old != nullptr)
                {
                    owner->shared = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&old->unk08)) == 0)
                        old->unk00(1);
                }
                owner->active = 0;
                changed = true;
            }
        }

        Req_14000c7b0* req = res.request;
        if (req != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&req->unk00)) == 0)
        {
            FUN_14249c4f0(req);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0((void*)&DAT_1438cc980, (void*)(reinterpret_cast<OwnedObject*>(req)), 0);
        }

        ReleaseRef_14000c7b0(res.unk08);
    }

    return changed;
}
}   // namespace f4m_14000c7b0

// @f4 0x14000c8f0
namespace f4m_14000c8f0 {
struct Res_14000c7b0;

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct OwnedObject;
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,void*,bool);
void FUN_14249c4f0(void* request);

class Shared_14000c8f0 {
public:
    virtual void Unk00(uint32_t flags);

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;
};

struct Request_14000c8f0 {
    uint32_t unk00;
};

struct Result_14000c8f0 {
    uint32_t unk00;
    uint32_t unk04;
    Shared_14000c8f0* unk08;
    Request_14000c8f0* unk10;
};

struct Holder_14000c8f0 {
    void* unk00;
    Shared_14000c8f0* shared;
    uint8_t active;
};
void FUN_1424a4430(Res_14000c7b0*);
bool FUN_1424a4760(void*,Res_14000c7b0*);
void FUN_14000d7d0(void* argument, Request_14000c8f0** request);

bool FUN_14000c8f0(Holder_14000c8f0* holder, void* argument)
{
    bool changed = holder->active == 0;
    if (holder->active)
    {
        Result_14000c8f0 result;
        FUN_1424a4430((Res_14000c7b0*)&result);
        if (FUN_1424a4760(holder->unk00, (Res_14000c7b0*)&result) && result.unk00 == 0 && result.unk08 == holder->shared)
        {
            FUN_14000d7d0(argument, &result.unk10);

            Shared_14000c8f0* shared = holder->shared;
            if (shared)
            {
                holder->shared = 0;
                if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->unk08)) == 0)
                    shared->Unk00(1);
            }
            holder->active = 0;
            changed = true;
        }

        Request_14000c8f0* request = result.unk10;
        if (request)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&request->unk00)) == 0)
            {
                FUN_14249c4f0(request);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0((void*)&DAT_1438cc980, (void*)(reinterpret_cast<OwnedObject*>(request)), 0);
            }
        }

        Shared_14000c8f0* shared = result.unk08;
        if (shared)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->unk08)) == 0)
                shared->Unk00(1);
        }
    }
    return changed;
}
}   // namespace f4m_14000c8f0

// @f4 0x14000ca30
namespace f4m_14000ca30 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000ca30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000ca30

// @f4 0x14000cab0
namespace f4m_14000cab0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000cab0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000cab0

// @f4 0x14000cb40
namespace f4m_14000cb40 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14000cb40(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14000cb40

// @f4 0x14000cb60
namespace f4m_14000cb60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14000cb60(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14000cb60

// @f4 0x14000cbb0
namespace f4m_14000cbb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000cbb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000cbb0

// @f4 0x14000cc00
namespace f4m_14000cc00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000cc00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000cc00

// @f4 0x14000cc80
namespace f4m_14000cc80 {
struct NodeCC {
    void* pad0;
    void* pad8;
    NodeCC* p10;
    NodeCC* p18;
    void* pad20;
    size_t p28;
};

NodeCC* FUN_14000cc80(NodeCC* self)
{
    NodeCC* result = nullptr;
    if (self) {
        NodeCC* c = self->p18;
        if (c) {
            NodeCC* n = c->p10;
            if (n) {
                for (;;) {
                    self = n;
                    n = n->p10;
                    if (!n)
                        break;
                }
                return self;
            }
            return c;
        }

        NodeCC* prev = self;
        NodeCC* p = (NodeCC*)(self->p28 & ~(size_t)1);
        while (p) {
            if (result)
                break;
            if (p->p10 == prev)
                result = p;
            else {
                prev = p;
                p = (NodeCC*)(p->p28 & ~(size_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_14000cc80

// @f4 0x14000ccf0
namespace f4m_14000ccf0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_14000d280(TreeNode** root, TreeNode* node);
extern void FUN_14000d210(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_14000ccf0(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_14000d280(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_14000d210(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_14000ccf0

// @f4 0x14000ce30
namespace f4m_14000ce30 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_14000d210(TreeNode** root, TreeNode* node);
extern void FUN_14000d280(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool FUN_14000ce30(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_14000d210(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_14000d280(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_14000ce30

// @f4 0x14000cf70
namespace f4m_14000cf70 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool FUN_14000cf70(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_14000cf70
