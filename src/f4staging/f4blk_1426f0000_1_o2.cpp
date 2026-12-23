// src/f4staging/f4blk_1426f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426f1290
namespace f4m_1426f1290 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_143079bc8[];
const char* FUN_141b41fe0(void* name);
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void FUN_1426f1290(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    FUN_1400431d0(buffer, sizeof(buffer), DAT_143079bc8, FUN_141b41fe0(handle->name));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_1426f1290

// @f4 0x1426f12f0
namespace f4m_1426f12f0 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_143079c08[];

struct FUN_1426f12f0_Struct
{
    void* unk00;
};

extern "C" void* FUN_1426f12f0(FUN_1426f12f0_Struct* self, void* param_rdx)
{
    char buffer[0x400];
    void* name = FUN_141b41fe0(self->unk00);
    FUN_1400431d0(buffer, 0x400, DAT_143079c08, name);
    return FUN_141b41e70(param_rdx, buffer);
}
}   // namespace f4m_1426f12f0

// @f4 0x1426f1350
namespace f4m_1426f1350 {
extern char DAT_143079c50[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_1426f1350(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143079c50, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_1426f1350

// @f4 0x1426f13b0
namespace f4m_1426f13b0 {
extern char DAT_143079cb0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_1426f13b0(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143079cb0, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_1426f13b0

// @f4 0x1426f1410
namespace f4m_1426f1410 {
extern char DAT_143079d10[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_1426f1410(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143079d10, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_1426f1410

// @f4 0x1426f1450
namespace f4m_1426f1450 {
extern void FUN_1426f14b0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1426f1450(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1426f14b0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1426f1450

// @f4 0x1426f14b0
namespace f4m_1426f14b0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_1426f14b0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_1426f14b0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_1426f14b0(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1426f14b0

// @f4 0x1426f1590
namespace f4m_1426f1590 {
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned __int64, unsigned __int64,
                       BSTScrapSet<unsigned __int64>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt64ScrapTree;

template <>
class BSTBTreePolicy<unsigned __int64, unsigned __int64,
                     BSTScrapSet<unsigned __int64>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef unsigned __int64 Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_1426f30d0(unsigned, unsigned);
    void FUN_1426f2d90(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_1426f27e0(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_1426f2e10();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned __int64 scrap set.
template <>
bool UInt64ScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->FUN_1426f30d0(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_1426f2e10();
  if (hi < Half) {
    result.FUN_1426f27e0(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.FUN_1426f27e0(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_1426f2d90(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_1426f2d90(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_1426f1590

// @f4 0x1426f1870
namespace f4m_1426f1870 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1426f1870 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1426f1870* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1426f1870 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1426f1870* f18;   // +0x18
};

struct A1426f1870 {
    void* f0;
    void* f8;
};

struct S1426f1870 {
    uint64_t f0;
    int f8;
};

extern bool FUN_1426f1590(Cls1426f1870*, Node1426f1870*, int*, A1426f1870*, void*, void*, S1426f1870*, bool);
extern void* FUN_141b138a0(Cls1426f1870*, int);

bool FUN_1426f1870(Cls1426f1870* self, Node1426f1870** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1426f1870* cur = *pp;
    A1426f1870 a;
    a.f8 = 0;
    int status = 0;
    S1426f1870 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_1426f1590(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1426f1870* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1426f1870*)FUN_141b138a0(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_1426f1870

// @f4 0x1426f1950
namespace f4m_1426f1950 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_1426f1870(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1426f1950(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_1426f1870(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1426f1950

// @f4 0x1426f19f0
namespace f4m_1426f19f0 {
extern char DAT_143079df0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1426f19f0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143079df0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f19f0

// @f4 0x1426f1a70
namespace f4m_1426f1a70 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_143079da8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1426f1a70(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143079da8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f1a70

// @f4 0x1426f1af0
namespace f4m_1426f1af0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_143079dc0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1426f1af0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143079dc0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f1af0

// @f4 0x1426f1b70
namespace f4m_1426f1b70 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_143079d90;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1426f1b70(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143079d90;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f1b70

// @f4 0x1426f1bf0
namespace f4m_1426f1bf0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_143079dd8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1426f1bf0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143079dd8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f1bf0

// @f4 0x1426f1c70
namespace f4m_1426f1c70 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_143079d78;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1426f1c70(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143079d78;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f1c70

// @f4 0x1426f1cf0
namespace f4m_1426f1cf0 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool FUN_1426f1cf0(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_1426f1cf0

// @f4 0x1426f1d70
namespace f4m_1426f1d70 {
struct Arg;
void FUN_1426f1950(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1426f1d70(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1426f1950(a, b, c, d, false);
}
}   // namespace f4m_1426f1d70

// @f4 0x1426f1d90
namespace f4m_1426f1d90 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1426f1d90(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1426f1d90

// @f4 0x1426f1de0
namespace f4m_1426f1de0 {
// One block handed out by the allocator.
struct PooledBlock1426f1de0 {
    uint8_t unk00[0x30];
    void* next;     // 30
    uint8_t unk38[0x30];
    uint32_t count; // 68
};

// An allocator that keeps a current block.
struct BlockAllocator1426f1de0 {
    uint64_t lock;                 // 00
    uint32_t used;                 // 08
    uint32_t state;                // 0c
    PooledBlock1426f1de0* current; // 10
    void* freeList;                // 18
};

void FUN_141b13830(BlockAllocator1426f1de0* allocator);
PooledBlock1426f1de0* FUN_141b138a0(BlockAllocator1426f1de0* allocator, uint32_t size);

// Constructor: initializes the allocator and takes its first block; its name is not known yet.
BlockAllocator1426f1de0* FUN_1426f1de0(BlockAllocator1426f1de0* allocator)
{
    FUN_141b13830(allocator);
    allocator->state = 6;
    allocator->used = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock1426f1de0* block = FUN_141b138a0(allocator, 0x80);
    block->count = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace f4m_1426f1de0

// @f4 0x1426f1e30
namespace f4m_1426f1e30 {
struct BTreeNode;

// A node pool for a six-slot search tree.
struct BTree {
    void* memory;             // 0x00
    uint32_t count;           // 0x08
    uint32_t slots;           // 0x0C
    BTreeNode* root;          // 0x10
    BTreeNode* freeList;      // 0x18
};

// One tree node: six keys, six child links, its parent and its count.
struct BTreeNode {
    uint64_t keys[6];         // 0x00
    BTreeNode* children[6];   // 0x30
    BTreeNode* parent;        // 0x60
    uint32_t count;           // 0x68
    uint32_t flags;           // 0x6C
    uint64_t unk70;           // 0x70
    uint64_t unk78;           // 0x78
};

void FUN_141b13830(BTree* self);
void* FUN_141b138a0(BTree* self, uint32_t bytes);

BTree* FUN_1426f1e30(BTree* self)
{
    FUN_141b13830(self);
    self->slots = 6;
    self->count = 0;
    self->root = 0;
    self->freeList = 0;
    BTreeNode* node = (BTreeNode*)FUN_141b138a0(self, 0x80);
    node->count = 0;
    node->children[0] = 0;
    self->root = node;
    return self;
}
}   // namespace f4m_1426f1e30

// @f4 0x1426f1e80
namespace f4m_1426f1e80 {
struct ScratchHeap;
struct WorkBlock
{
    void*& Next()
    {
        const size_t nextOffset = 0x30;
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& Used()
    {
        const size_t usedOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + usedOffset);
    }
};

struct WorkPool
{
    ScratchHeap* heap;
    uint32_t size;
    uint32_t blockCapacity;
    WorkBlock* first;
    WorkBlock* last;
};

WorkPool* FUN_141b13830(WorkPool* pool);
WorkBlock* FUN_141b138a0(WorkPool* pool, uint32_t bytes);

WorkPool* FUN_1426f1e80(WorkPool* pool)
{
    FUN_141b13830(pool);
    pool->blockCapacity = 6;
    pool->size = 0;
    pool->first = 0;
    pool->last = 0;
    WorkBlock* first = FUN_141b138a0(pool, 0x80);
    first->Used() = 0;
    first->Next() = 0;
    pool->first = first;
    return pool;
}
}   // namespace f4m_1426f1e80

// @f4 0x1426f1f10
namespace f4m_1426f1f10 {
extern char DAT_143079da8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1426f1f10(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_143079da8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1426f1f10

// @f4 0x1426f1f50
namespace f4m_1426f1f50 {
extern char DAT_143079dc0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1426f1f50(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_143079dc0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1426f1f50

// @f4 0x1426f1f90
namespace f4m_1426f1f90 {
// vftable of BSScript::Internal::CachedErrorMessageImpl<lambda>.  src: RTTI
extern const void* const DAT_143079d90[];

struct FixedString1426f1f90 {
    const char* data;
};
// BSFixedString default constructor.
void FUN_141b41ca0(FixedString1426f1f90* string);

// BSScript::Internal::CachedErrorMessageImpl<lambda>: base, the lambda's capture, the cached string.
struct ErrorMessage1426f1f90 {
    const void* const* vftable;   // 00
    void* capture;                // 08
    FixedString1426f1f90 cached;  // 10

    ErrorMessage1426f1f90* FUN_1426f1f90(void* lambdaCapture);
};
// ICachedErrorMessage constructor.
void FUN_14270a120(ErrorMessage1426f1f90* message);

// src: RTTI - CachedErrorMessageImpl<lambda> constructor.
ErrorMessage1426f1f90* ErrorMessage1426f1f90::FUN_1426f1f90(void* lambdaCapture)
{
    FUN_14270a120(this);
    capture = lambdaCapture;
    vftable = DAT_143079d90;
    FUN_141b41ca0(&cached);
    return this;
}
}   // namespace f4m_1426f1f90

// @f4 0x1426f1fd0
namespace f4m_1426f1fd0 {
extern void* DAT_143079dd8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1426f1fd0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143079dd8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1426f1fd0
