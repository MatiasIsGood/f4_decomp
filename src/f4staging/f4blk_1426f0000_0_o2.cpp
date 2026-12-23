// src/f4staging/f4blk_1426f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <stdint.h>

// @f4 0x1426f0740
namespace f4m_1426f0740 {
namespace BSScript {
class Object;
class Struct;
class Array;

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t kind;
    };

    TypeInfo(uint32_t rawType) : raw(0) { kind = rawType; }

    bool IsArray() const
    {
        uint32_t type = kind;
        return type - 11 <= 6 || (type >= 18 && (type & 1));
    }
};

class Variable;
}

extern BSScript::Object* DAT_14671e5e0;
extern BSScript::Struct* DAT_14671e5e8;
extern BSScript::Array* DAT_14671e5f0;
extern BSScript::Variable DAT_14671e5f8;

namespace BSScript {
class Variable {
public:
    TypeInfo type;
    union {
        Object* object;
        Struct* structure;
        Array* array;
        Variable* variable;
        uint64_t raw;
    } value;

    Variable() : type(0) { value.raw = 0; }

    uint32_t FUN_1404de1a0() const;
    Variable& FUN_1426f0fb0(const Variable& other);
    void FUN_1426f0960();

    Object* const& GetObject() const { return FUN_1404de1a0() == 1 ? value.object : DAT_14671e5e0; }
    Struct* const& GetStruct() const { return FUN_1404de1a0() == 7 ? value.structure : DAT_14671e5e8; }
    Array* const& GetArray() const { return type.IsArray() ? value.array : DAT_14671e5f0; }
    const Variable& GetVariable() const
    {
        return FUN_1404de1a0() == 6 && value.variable ? *value.variable : DAT_14671e5f8;
    }
};
}

struct ObjectCollection;
struct CollectContext;

typedef std::function<bool(const BSScript::Object&)> ObjectFilter;

void FUN_1426f19f0(ObjectCollection* collection, CollectContext* context, uint32_t flags);
void FUN_14271c7a0(BSScript::Struct* structure, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context);
void FUN_1427189c0(BSScript::Array* array, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context);

void FUN_1426f0740(const BSScript::Variable* variable, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context)
{
    uint32_t type = variable->FUN_1404de1a0();
    if (type == 1) {
        BSScript::Object* const& object = variable->GetObject();
        if (object && filter(*object))
            FUN_1426f19f0(collection, context, 0);
    } else if (type == 7) {
        BSScript::Struct* const& structure = variable->GetStruct();
        if (structure)
            FUN_14271c7a0(structure, collection, filter, context);
    } else if (type == 6) {
        const BSScript::Variable& inner = variable->GetVariable();
        BSScript::Variable copy;
        copy.FUN_1426f0fb0(inner);
        FUN_1426f0740(&copy, collection, filter, context);
        copy.FUN_1426f0960();
    } else if (variable->type.IsArray()) {
        BSScript::Array* const& array = variable->GetArray();
        if (array)
            FUN_1427189c0(array, collection, filter, context);
    }
}
}   // namespace f4m_1426f0740

// @f4 0x1426f08c0
namespace f4m_1426f08c0 {
// The type code the first check runs against.  src: reasoned name
struct Descriptor {
    uint32_t type;   // 0x00
    uint32_t pad004;
    void* pointer;   // 0x08
};

// Resolves the descriptor's kind.  src: reasoned name
extern "C" int32_t FUN_1404de1a0(Descriptor* self);
// Fills the temporary descriptor from the selected source.  src: reasoned name
extern "C" void FUN_1426f0fb0(Descriptor* local, void* selected);
// Releases a descriptor.  src: reasoned name
extern "C" void FUN_1426f0960(Descriptor* self);

// The fallback source block.  src: reasoned name
extern "C" char DAT_14671e5f8[];

// A temporary descriptor: the kind (overlaid on a qword) and the pointer.  src: reasoned name
union TempValue {
    uint64_t qword;
    uint32_t type;
};

struct TempDescriptor {
    TempValue value;    // 0x00
    void* pointer;      // 0x08
};

// Processes the descriptor's kind and, for the six-kind case, resolves the source block
// through a temporary descriptor.  src: reasoned name
void FUN_1426f08c0(Descriptor* self)
{
    int32_t kind = FUN_1404de1a0(self);
    uint32_t type = self->type;

    if ((uint32_t)(type - 0xb) <= 6)
        goto cleanup;
    if (type >= 0x12 && (type & 1) != 0)
        goto cleanup;

    if (kind == 1 || kind == 7)
        goto cleanup;
    if (kind != 6)
        return;

    {
        void* selected;
        if (FUN_1404de1a0(self) == 6 && self->pointer != NULL)
            selected = self->pointer;
        else
            selected = DAT_14671e5f8;

        TempDescriptor local;
        local.value.qword = 0;
        local.value.type = 0;
        local.pointer = NULL;

        FUN_1426f0fb0((Descriptor*)&local, selected);
        FUN_1426f08c0((Descriptor*)&local);
        FUN_1426f0960((Descriptor*)&local);
    }
    return;

cleanup:
    FUN_1426f0960(self);
}
}   // namespace f4m_1426f08c0

// @f4 0x1426f0cc0
namespace f4m_1426f0cc0 {
struct ComplexType {
  virtual ~ComplexType();
  virtual unsigned rawType() const = 0;
};
struct ScriptType {
  union {
    unsigned code;
    uintptr_t bits;
  };
  bool isArray() const {
    return (code >= 11 && code <= 17) || (code >= 18 && (bits & 1));
  }
  unsigned rawType() const {
    if (code < 18)
      return code;
    const ComplexType *type = reinterpret_cast<const ComplexType *>(
        isArray() ? bits & ~uintptr_t(1) : bits);
    unsigned array = isArray();
    unsigned raw = type->rawType();
    return raw + (array ? 10 : 0);
  }
};
struct VisitedSet {
  struct Node {
    uintptr_t keys[6];
    Node *children[7];
    unsigned count;
  };
  char allocatorState[16];
  Node *root;
  Node *lookup(const uintptr_t &key) const {
    Node *node = root;
    while (node) {
      const unsigned size = node->count;
      unsigned low = 0, high = size;
      if (low < high) {
        do {
          const unsigned mid = (high + low) / 2;
          if (key <= node->keys[mid])
            high = mid;
          else
            low = mid + 1;
        } while (low < high);
        if (high < size && node->keys[high] == key)
          break;
      }
      node = node->children[high];
    }
    return node;
  }
  void FUN_1426f2f60(const uintptr_t &, const uintptr_t &);
};
struct ScriptObject {
  unsigned FUN_1426ed680(const void *, VisitedSet &, unsigned) const;
};
struct ScriptStruct {
  unsigned FUN_14271c590(const void *, VisitedSet &, unsigned) const;
};
struct ScriptArray {
  unsigned FUN_1427188e0(const void *, VisitedSet &, unsigned) const;
};
extern ScriptObject *DAT_14671e5e0;
extern ScriptStruct *DAT_14671e5e8;
extern ScriptArray *DAT_14671e5f0;
struct Variable {
  ScriptType type;
  union {
    const void *data;
    ScriptObject *object;
    ScriptStruct *record;
    ScriptArray *array;
  };
  unsigned FUN_1404de1a0() const;
  bool isNone() const {
    unsigned raw = FUN_1404de1a0();
    return !raw ||
           ((type.isArray() || raw == 1 || raw == 6 || raw == 7) && !data);
  }
};
// src: Script variable reference traversal through objects, structures and
// arrays.
unsigned FUN_1426f0cc0(const Variable *input, const void *target,
                       VisitedSet &visited, unsigned depth) {
  const Variable &value = *input;
  unsigned count = 0;
  if (!value.isNone()) {
    unsigned raw = value.type.rawType();
    if (!value.type.isArray()) {
      if (raw == 1) {
        ScriptObject *const &entry =
            value.FUN_1404de1a0() == 1 ? value.object : DAT_14671e5e0;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == target)
          count = 1;
        if (!visited.lookup(key)) {
          visited.FUN_1426f2f60(key, key);
          count += entry->FUN_1426ed680(target, visited, depth);
        }
      } else if (raw == 7) {
        ScriptStruct *const &entry =
            value.FUN_1404de1a0() == 7 ? value.record : DAT_14671e5e8;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == target)
          count = 1;
        if (!visited.lookup(key)) {
          visited.FUN_1426f2f60(key, key);
          count += entry->FUN_14271c590(target, visited, depth);
        }
      }
    } else {
      ScriptArray *const &entry =
          value.type.isArray() ? value.array : DAT_14671e5f0;
      uintptr_t key = reinterpret_cast<uintptr_t>(entry);
      if (entry == target)
        count = 1;
      if (!visited.lookup(key)) {
        visited.FUN_1426f2f60(key, key);
        count += entry->FUN_1427188e0(target, visited, depth);
      }
    }
  }
  return count;
}
}   // namespace f4m_1426f0cc0
