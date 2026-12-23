// src/f4staging/f4blk_140110000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x14011cf30
namespace f4m_14011cf30 {
struct ObjectModification {
  struct Methods {
    void *formMethods[7];
    unsigned (*hasName)(ObjectModification *);
    const char *(*name)(ObjectModification *);
  } *methods;
  char formData[8];
  char *data;
  unsigned descriptorOffset;
  struct Descriptor {
    unsigned bytes : 24;
    unsigned kind : 8;
  };
  struct Property {
    unsigned fields[4];
  };
  void properties(char *base, const Property *&first, unsigned &count) const {
    if (base) {
      const Descriptor *descriptor =
          reinterpret_cast<const Descriptor *>(base + descriptorOffset);
      if (descriptor) {
        unsigned offset = 0;
        for (unsigned i = 0; i < 2; ++i) {
          unsigned char kind = static_cast<unsigned char>(descriptor->kind);
          if (!kind) {
            first = reinterpret_cast<const Property *>(base + offset);
            count = descriptor->bytes / sizeof(Property);
            return;
          }
          if (kind == 255)
            break;
          offset += descriptor++->bytes;
        }
      }
    }
    first = 0;
    count = 0;
  }
};
struct ObjectTemplate {
  char header[8];
  ObjectModification **items;
  unsigned long long allocator;
  unsigned count;
};
struct ItemModel {
  struct Methods {
    void *slots[7];
    void (*reset)(ItemModel *, bool);
  } *methods;
};
struct Form {
  char formState[0x68];
  ItemModel model;
  char objectState[0x138 - 0x70];
  char modelData;
  ObjectTemplate *FUN_140154b60(unsigned tag);
  void FUN_1405bdb50(bool);
};
extern void FUN_140139e00(void *modelData, Form *);
extern void FUN_1400431d0(char *, unsigned, const char *, ...);
struct FormManager;
struct Visitor {
  Form **form;
  FormManager *manager;
  int FUN_14011e700(const ObjectModification::Property &);
};
struct FormManager {
  struct Iterator {
    Form **p;
    Iterator(Form **f) : p(f) {}
    Iterator &operator++() {
      ++p;
      return *this;
    }
    Form *operator*() const { return *p; }
    bool operator!=(const Iterator &it) const { return p != it.p; }
  };
  bool empty() const { return count == 0; }
  Iterator begin() const { return empty() ? 0 : forms; }
  Iterator end() const { return empty() ? 0 : forms + count; }
  char registry[0x4a0];
  Form **forms;
  unsigned long long allocator;
  unsigned count;
};
void FUN_14011cf30(FormManager *manager) {
  for (Form *form : *manager) {
    form->model.methods->reset(&form->model, false);
    FUN_140139e00(&form->modelData, form);
    ObjectTemplate *object = form->FUN_140154b60('TJBO');
    if (object) {
      unsigned n = object->count;
      unsigned i = 0;
      if (n)
        do {
          ObjectModification *mod = object->items[i];
          if (mod) {
            char label[260];
            if (mod->methods->hasName(mod))
              FUN_1400431d0(label, sizeof(label), "'%s' (%u)",
                            mod->methods->name(mod), i);
            else
              FUN_1400431d0(label, sizeof(label), "(%u)", i);
            char *payload = mod->data;
            Visitor visit = {&form, manager};
            unsigned count;
            const ObjectModification::Property *props;
            mod->properties(payload, props, count);
            unsigned j = 0;
            while (j < count && visit.FUN_14011e700(props[j++]) == 1) {
            }
          }
        } while (++i < n);
    }
    form->FUN_1405bdb50(true);
  }
}
}   // namespace f4m_14011cf30
