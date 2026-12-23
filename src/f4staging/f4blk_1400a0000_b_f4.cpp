// src/f4staging/f4blk_1400a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400abea0
namespace f4m_1400abea0 {
// addr: 0x1400abea0

extern void FUN_1400ab390(void *p);
extern void FUN_141b10fc0(void *p);
extern void FUN_141b11250(void *p);
extern void FUN_140034fd0(void *p);

class BSExtraData final {
public:
  virtual ~BSExtraData() {}
protected:
  void *next;
  uint16_t flags;
  uint8_t type;
};

struct Obj20_1400abea0 {
  ~Obj20_1400abea0() { FUN_140034fd0(this); }
  uint8_t data[0x28];
};

struct ArrayStorage_1400abea0 {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  ~ArrayStorage_1400abea0() {
    if (allocator.data) {
      allocator.Deallocate();
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
    FUN_141b11250(&allocator);
  }
};

struct Obj68_1400abea0 {
  ~Obj68_1400abea0() { FUN_1400ab390(this); }
  uint8_t data[8];
};

class Holder_1400abea0 {
public:
  ~Holder_1400abea0() {}
private:
  BSExtraData base;
  uint8_t pad18[8];
  Obj20_1400abea0 obj20;
  ArrayStorage_1400abea0 array;
  uint8_t pad[8];
  Obj68_1400abea0 obj68;
};

// src: reasoned teardown of an extra-data object through member destructors.
void FUN_1400abea0(Holder_1400abea0 *object) {
  object->~Holder_1400abea0();
}
}   // namespace f4m_1400abea0
