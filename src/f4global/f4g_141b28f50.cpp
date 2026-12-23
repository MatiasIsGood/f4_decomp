#include "BSTArray.h"
#include <stdio.h>
#include <string>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_140261de0(std::string *, size_t, size_t);
extern const char DAT_142d8b408[];
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

inline void operator delete(void *block) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

namespace std {
template <> inline void string::_Copy(size_t capacity, size_t oldLength) {
  FUN_140261de0(this, capacity, oldLength);
}
}

struct KeyFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

struct KeyArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

enum INPUT_DEVICE { kKeyboard };

class ControlMap {
public:
  void ParseInputKey(const char *apKeys, KeyArray &arKeys, INPUT_DEVICE aeDevice) const;
};

// src: PC_PDB_2019 0x141b28f50
void ControlMap::ParseInputKey(const char *apKeys, KeyArray &arKeys, INPUT_DEVICE aeDevice) const {
  std::string keys(apKeys);
  std::string token;
  while (!keys.empty()) {
    size_t pos = keys.find(',');
    int value = 0xff;
    token = keys.substr(0, pos);
    if (pos != std::string::npos)
      keys = keys.substr(pos + 1);
    else
      keys.clear();
    sscanf_s(token.c_str(), DAT_142d8b408, &value);
    KeyFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &arKeys.allocator;
    unsigned index = arKeys.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                                   arKeys.allocator.capacity, 4);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
      int *slot = static_cast<int *>(arKeys.allocator.data) + index;
      if (slot)
        *slot = value;
    }
  }
}
