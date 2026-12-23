// src/f4staging/f4blk_142970000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1429700e0
namespace f4m_1429700e0 {
struct ScrapHeap;

// A scratch buffer that draws a block from the thread scrap heap and frees it
// again when it goes out of scope.  src: reasoned name
struct ScratchBuffer {
    ScrapHeap* heap;    // +0x00
    uint32_t reserved;  // +0x08
    uint32_t count;     // +0x0c
    void* storage;      // +0x10
    void* extra;        // +0x18
};

// The block allocated for the scratch buffer: an element array at +0x30 with
// its count at +0x68.  src: reasoned name
struct ScratchBlock {
    char pad00[0x30];
    void* first;       // +0x30
    char pad38[0x30];
    uint32_t count;    // +0x68
};

extern "C" void FUN_141b13830(ScratchBuffer* buffer);
extern "C" ScratchBlock* FUN_141b138a0(ScratchBuffer* buffer, uint32_t size);
extern "C" bool FUN_1429701f0(void* self, void* arg2, void* arg3, ScratchBuffer* buffer);
extern "C" void FUN_142971100(ScratchBuffer* buffer);

// Runs a query against a scratch block and releases the block afterwards.
// src: reasoned name
extern "C" bool FUN_1429700e0(void* self, void* arg2, void* arg3)
{
    ScratchBuffer buffer;
    FUN_141b13830(&buffer);

    buffer.count = 6;
    buffer.reserved = 0;
    buffer.storage = NULL;
    buffer.extra = NULL;

    ScratchBlock* block = FUN_141b138a0(&buffer, 0x80);
    block->count = 0;
    block->first = NULL;
    buffer.storage = block;

    bool result = FUN_1429701f0(self, arg2, arg3, &buffer);
    FUN_142971100(&buffer);
    return result;
}
}   // namespace f4m_1429700e0

// @f4 0x142970180
namespace f4m_142970180 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);

    char data[0x20];
};

struct Table_142970180;
struct Entry_142970180;

Entry_142970180* FUN_14148b6d0(Table_142970180* table, void* key);
void* FUN_14148aae0(Entry_142970180* entry, StringToken141489d30* token);

void* FUN_142970180(Table_142970180* table, void* key, uint64_t id)
{
    StringToken141489d30 token;
    char text[0x15];
    FormatTextBuffer(text, sizeof(text), "%llu", id);
    StringToken141489d30* name = token.InitFromString(text);
    return FUN_14148aae0(FUN_14148b6d0(table, key), name);
}
}   // namespace f4m_142970180

// @f4 0x1429701f0
namespace f4m_1429701f0 {
namespace Json {
class Value {
public:
  Value &operator[](const char *key);
  bool isMember(const char *key) const;
  const char *asCString() const;
  bool asBool() const;
  unsigned int asUInt() const;
};
} // namespace Json
namespace BGSJSONUtil {
enum DataType { kBool = 1, kString = 3, kForm = 7 };
DataType GetTypeFromHelpData(Json::Value &arHelpData);
} // namespace BGSJSONUtil

template <class T> class BSTScrapSet;
// SetAtImpl receives the set through its B-tree policy base at offset zero.
extern bool FUN_1429715a0(BSTScrapSet<Json::Value *> *self, Json::Value *const &arKey,
                          Json::Value *const &arValue);
template <class T> class BSTScrapSet {
public:
  struct Node {
    T keys[6];
    Node *children[7];
    unsigned int size;
  };
  void *allocator[2];
  Node *root;
  bool Contains(const T &key) const {
    for (const Node *node = root; node;) {
      unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        unsigned int mid = (lo + hi) >> 1;
        if (key <= node->keys[mid])
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi] == key)
        return true;
      node = node->children[hi];
    }
    return false;
  }
  bool Insert(const T &key) {
    if (Contains(key))
      return false;
    FUN_1429715a0(this, key, key);
    return true;
  }
};
extern const char *DAT_1438cc770;
extern const char *DAT_1438cc778;

namespace {

// src: PC_PDB_2019 0x1429701f0
bool GetPropertyEnabledHelper(const char *apPropertyName, Json::Value &arMetadata, Json::Value &arProperties,
                              BSTScrapSet<Json::Value *> &arVisitedMetadata) {
  bool bResult = true;
  Json::Value *rproperty = &arMetadata[apPropertyName];
  if (arVisitedMetadata.Insert(rproperty)) {
    Json::Value *const pProperty = rproperty;
    if (pProperty->isMember(DAT_1438cc770)) {
      const char *pEnabledBy = (*pProperty)[DAT_1438cc770].asCString();
      if (pEnabledBy) {
        const bool bInvert = rproperty->isMember(DAT_1438cc778);
        bResult =
            bInvert != GetPropertyEnabledHelper(pEnabledBy, arMetadata, arProperties, arVisitedMetadata);
        if (bResult) {
          Json::Value &rValue = arProperties[pEnabledBy];
          switch (BGSJSONUtil::GetTypeFromHelpData(arMetadata[pEnabledBy])) {
          case BGSJSONUtil::kBool:
            rValue.asBool();
            // Fall through to the unsigned test.
          default:
            bResult = bInvert == (rValue.asUInt() == 0);
            break;
          case BGSJSONUtil::kString:
          case BGSJSONUtil::kForm: {
            const char *pValue = rValue.asCString();
            const int empty = !pValue || !*pValue;
            bResult = static_cast<unsigned char>(bInvert) == static_cast<unsigned char>(empty);
            break;
          }
          }
        }
      }
    }
  }
  return bResult;
}
}
}   // namespace f4m_1429701f0

// @f4 0x1429703a0
namespace f4m_1429703a0 {
extern void FUN_142970400(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1429703a0(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_142970400(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1429703a0

// @f4 0x142970400
namespace f4m_142970400 {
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
void FUN_142970400(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_142970400(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_142970400(owner, child, context, release);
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
}   // namespace f4m_142970400

// @f4 0x1429704e0
namespace f4m_1429704e0 {
// Builds a JSON range object and attaches it to the output object.
namespace Json {

class Value {
public:
    Value(unsigned int value);
    Value(bool value);
    Value(const Value& other);
    Value& operator=(Value other);
    Value& operator[](const char* key);

private:
    union ValueHolder {
        bool boolValue;
        int intValue;
        unsigned int uintValue;
        double realValue;
        void* pointerValue;
        unsigned char bytes[40];
    } holder;
    unsigned int type;
};

} // namespace Json

extern const char* DAT_1438cc6b8;
extern const char* DAT_1438cc6d0;
extern const char* DAT_1438cc6e0;

Json::Value& FUN_1429704e0(Json::Value& out, Json::Value& range, unsigned int value, unsigned int flag)
{
    range[DAT_1438cc6b8] = value;
    bool enabled = flag & 1;
    range[DAT_1438cc6d0] = enabled;
    out[DAT_1438cc6e0] = range;
    return out;
}
}   // namespace f4m_1429704e0

// @f4 0x1429705a0
namespace f4m_1429705a0 {
extern uint64_t DAT_1438cc6b8;
extern uint64_t DAT_1438cc6c0;
extern uint64_t DAT_1438cc6d0;
extern uint64_t DAT_1438cc6d8;
extern uint64_t DAT_1438cc6e0;
uint64_t FUN_141489ea0(uint64_t, uint8_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);
uint64_t FUN_141489c90(uint64_t, uint32_t);
uint64_t FUN_141489a10(uint64_t, uint64_t);

uint64_t
FUN_1429705a0(uint64_t argument1,uint64_t argument2,uint32_t argument3,uint32_t argument4,
             uint32_t argument5)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = FUN_141489ea0((uint64_t)(value3),(uint8_t)((uint8_t)argument5 & 1));
  value2 = FUN_14148b6d0((uint64_t)(argument2),(uint64_t)(DAT_1438cc6d0));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489c90((uint64_t)(value3),(uint32_t)(argument3));
  value2 = FUN_14148b6d0((uint64_t)(argument2),(uint64_t)(DAT_1438cc6b8));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489ea0((uint64_t)(value3),(uint8_t)((uint8_t)(argument5 >> 1) & 1));
  value2 = FUN_14148b6d0((uint64_t)(argument2),(uint64_t)(DAT_1438cc6d8));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489c90((uint64_t)(value3),(uint32_t)(argument4));
  value2 = FUN_14148b6d0((uint64_t)(argument2),(uint64_t)(DAT_1438cc6c0));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489a10((uint64_t)(value3),(uint64_t)(argument2));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc6e0));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace f4m_1429705a0

// @f4 0x1429706d0
namespace f4m_1429706d0 {
struct Local_1429706d0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
};

struct Context_1429706d0;
struct Value_1429706d0;
struct Text_1429706d0;

extern uint64_t DAT_1438cc6b8;
extern uint64_t DAT_1438cc6d0;
extern uint64_t DAT_1438cc6e0;

Value_1429706d0* FUN_141489cc0(Local_1429706d0* local, double value);
Value_1429706d0* FUN_141489ea0(Local_1429706d0* local, bool value);
Value_1429706d0* FUN_141489a10(Local_1429706d0* local, void* value);
Text_1429706d0* FUN_14148b6d0(Context_1429706d0* context, uint64_t key);
Text_1429706d0* FUN_14148aae0(Text_1429706d0* text, Value_1429706d0* value);

Context_1429706d0* FUN_1429706d0(Context_1429706d0* arg1, Context_1429706d0* arg2, float value, uint32_t flag)
{
    Local_1429706d0 local;
    Value_1429706d0* boxed = FUN_141489cc0(&local, (double)value);
    FUN_14148aae0(FUN_14148b6d0(arg2, DAT_1438cc6b8), boxed);
    boxed = FUN_141489ea0(&local, (bool)(flag & 1));
    FUN_14148aae0(FUN_14148b6d0(arg2, DAT_1438cc6d0), boxed);
    boxed = FUN_141489a10(&local, arg2);
    FUN_14148aae0(FUN_14148b6d0(arg1, DAT_1438cc6e0), boxed);
    return arg1;
}
}   // namespace f4m_1429706d0

// @f4 0x142970790
namespace f4m_142970790 {
extern void* DAT_1438cc6b8;
extern void* DAT_1438cc6c0;
extern void* DAT_1438cc6d0;
extern void* DAT_1438cc6d8;
extern void* DAT_1438cc6e0;
void* FUN_141489a10(void*, void*);
void* FUN_141489cc0(void*, double);
void* FUN_141489ea0(void*, uint8_t);
void* FUN_14148aae0(void*, void*);
void* FUN_14148b6d0(void*, void*);

void* FUN_142970790(void* apArg1, void* apArg2, float apArg3, float apArg4, uint32_t apArg5)
{
    unsigned char tmp[40];
    void* result = FUN_141489ea0(tmp, (uint8_t)(apArg5 & 1));
    void* result2 = FUN_14148b6d0(apArg2, DAT_1438cc6d0);
    FUN_14148aae0(result2, result);
    void* result4 = FUN_141489cc0(tmp, (double)apArg3);
    void* result5 = FUN_14148b6d0(apArg2, DAT_1438cc6b8);
    FUN_14148aae0(result5, result4);
    void* result7 = FUN_141489ea0(tmp, (uint8_t)((apArg5 >> 1) & 1));
    void* result8 = FUN_14148b6d0(apArg2, DAT_1438cc6d8);
    FUN_14148aae0(result8, result7);
    void* result10 = FUN_141489cc0(tmp, (double)apArg4);
    void* result11 = FUN_14148b6d0(apArg2, DAT_1438cc6c0);
    FUN_14148aae0(result11, result10);
    void* result13 = FUN_141489a10(tmp, apArg2);
    void* result14 = FUN_14148b6d0(apArg1, DAT_1438cc6e0);
    FUN_14148aae0(result14, result13);
    return apArg1;
}
}   // namespace f4m_142970790

// @f4 0x1429708d0
namespace f4m_1429708d0 {
struct Local_1429708d0 {
    char data[0x30];
};
void FUN_141489d80(Local_1429708d0* local, void* source);
void FUN_1429704e0(void* object, Local_1429708d0* local, uint32_t a, uint32_t b);
void FUN_14148a8b0(Local_1429708d0* local);

// Runs FUN_1429704e0 with a fresh local object (built by FUN_141489d80, destroyed by FUN_14148a8b0).
void* FUN_1429708d0(void* object, uint32_t a, uint32_t b)
{
    Local_1429708d0 local;
    FUN_141489d80(&local, 0);
    FUN_1429704e0(object, &local, a, b);
    FUN_14148a8b0(&local);
    return object;
}
}   // namespace f4m_1429708d0

// @f4 0x142970930
namespace f4m_142970930 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void FUN_141489d80(void*, unsigned int);
void FUN_1429705a0(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);
void FUN_14148a8b0(void*);

unsigned __int64 FUN_142970930(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	Localm38 kLocalm38;
	FUN_141489d80(&kLocalm38, 0);
	FUN_1429705a0(auiArg0, &kLocalm38, (unsigned int)auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3);
	FUN_14148a8b0(&kLocalm38);
	return auiArg0;
}
}   // namespace f4m_142970930

// @f4 0x1429709a0
namespace f4m_1429709a0 {
struct Localm48;

struct Localm48
{
	char pad00[0x30];
};

void FUN_141489d80(void*, unsigned int);
void FUN_1429706d0(unsigned __int64, void*, float, unsigned int);
void FUN_14148a8b0(void*);

unsigned __int64 FUN_1429709a0(unsigned __int64 auiArg0, float afArg1, unsigned int auiArg2)
{
	Localm48 kLocalm48;
	FUN_141489d80(&kLocalm48, 0);
	FUN_1429706d0(auiArg0, &kLocalm48, afArg1, (unsigned int)auiArg2);
	FUN_14148a8b0(&kLocalm48);
	return auiArg0;
}
}   // namespace f4m_1429709a0

// @f4 0x142970a00
namespace f4m_142970a00 {
struct Temp_142970a00
{
    char data[0x30];
};

struct Result_142970a00;

Temp_142970a00* FUN_141489d80(Temp_142970a00* self, void* arg) throw();
void FUN_14148a8b0(Temp_142970a00* self) throw();
void FUN_142970790(Result_142970a00* self, Temp_142970a00* temp, float a, float b, uint32_t c) throw();

Result_142970a00* FUN_142970a00(Result_142970a00* self, float a, float b, uint32_t c)
{
    Temp_142970a00 temp;
    FUN_141489d80(&temp, 0);
    FUN_142970790(self, &temp, a, b, c);
    FUN_14148a8b0(&temp);
    return self;
}
}   // namespace f4m_142970a00

// @f4 0x142970a70
namespace f4m_142970a70 {
namespace Json {
class Value;
}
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

typedef BSTBTreePolicy<Json::Value *, Json::Value *,
                       BSTScrapSet<Json::Value *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    JsonValueScrapTree;

template <>
class BSTBTreePolicy<Json::Value *, Json::Value *,
                     BSTScrapSet<Json::Value *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef Json::Value *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_142971710(unsigned, unsigned);
    void FUN_1429713d0(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_1429712d0(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_142971450();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the Json::Value * scrap set.
template <>
bool JsonValueScrapTree::InsertEntry(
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
    node->FUN_142971710(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_142971450();
  if (hi < Half) {
    result.FUN_1429712d0(node, Half - 1);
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
      result.FUN_1429712d0(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_1429713d0(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_1429713d0(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_142970a70

// @f4 0x142970d50
namespace f4m_142970d50 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node142970d50 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node142970d50* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls142970d50 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node142970d50* f18;   // +0x18
};

struct A142970d50 {
    void* f0;
    void* f8;
};

struct S142970d50 {
    uint64_t f0;
    int f8;
};

extern bool FUN_142970a70(Cls142970d50*, Node142970d50*, int*, A142970d50*, void*, void*, S142970d50*, bool);
extern void* FUN_141b138a0(Cls142970d50*, int);

bool FUN_142970d50(Cls142970d50* self, Node142970d50** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node142970d50* cur = *pp;
    A142970d50 a;
    a.f8 = 0;
    int status = 0;
    S142970d50 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_142970a70(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node142970d50* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node142970d50*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_142970d50

// @f4 0x142970e30
namespace f4m_142970e30 {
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
bool FUN_142970d50(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_142970e30(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_142970d50(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_142970e30

// @f4 0x142970ed0
namespace f4m_142970ed0 {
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
bool FUN_142970ed0(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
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
}   // namespace f4m_142970ed0

// @f4 0x142970f50
namespace f4m_142970f50 {
struct Arg;
void FUN_142970e30(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_142970f50(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_142970e30(a, b, c, d, false);
}
}   // namespace f4m_142970f50

// @f4 0x142970f70
namespace f4m_142970f70 {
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
BlockTree* FUN_142970f70(BlockTree* tree)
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
}   // namespace f4m_142970f70

// @f4 0x142970fc0
namespace f4m_142970fc0 {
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
BlockTree* FUN_142970fc0(BlockTree* tree)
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
}   // namespace f4m_142970fc0
