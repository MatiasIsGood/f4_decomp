// src/f4staging/f4blk_140740000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1407416f0
namespace f4m_1407416f0 {
struct CellReference {
  virtual void destroy(unsigned freeStorage);
  char formState[0x28];
  long references;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    if (!_InterlockedDecrement(&references))
      destroy(true);
  }
};
struct ReferenceLock {
  void FUN_141b10930();
  void FUN_141b10bf0();
};
extern ReferenceLock DAT_145a05fd0;
struct CellReferences {
  CellReference **data;
  unsigned capacity, allocatorState, count;
  CellReference *get(unsigned i) {
    DAT_145a05fd0.FUN_141b10930();
    CellReference *reference;
    if (i >= count)
      reference = 0;
    else {
      reference = data[i];
      if (reference)
        reference->retain();
    }
    DAT_145a05fd0.FUN_141b10bf0();
    return reference;
  }
};
struct Cell;
struct WorldSpace {
  Cell *FUN_140066950(unsigned);
};
struct Cell {
  char form[0x40];
  unsigned char flags;
  char cellData[0x87];
  WorldSpace *world;
  void FUN_1403b1080(short *, short *);
  CellReferences *FUN_1403b1690();
};
struct CellHandle {};
struct CellStore {
  Cell *FUN_14076c840(CellHandle *);
};
extern CellStore *DAT_1458cd038;
struct CellTask : CellReference {
  char taskData[0x208 - sizeof(CellReference)];
  CellHandle cell;
  Cell *getCell() { return DAT_1458cd038->FUN_14076c840(&cell); }
  WorldSpace *getWorld() {
    Cell *current = getCell();
    return current->flags & 1 ? 0 : current->world;
  }
};
bool FUN_1407416f0(CellTask *task) {
  if (!task->getCell() || (task->getCell()->flags & 1))
    return true;
  {
    if (task)
      task->retain();
    short x, y;
    task->getCell()->FUN_1403b1080(&x, &y);
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x - 1)) << 16) |
                     static_cast<unsigned short>(y);
      Cell *neighbor = world->FUN_140066950(key);
      if (neighbor && neighbor->FUN_1403b1690()) {
        for (unsigned i = 0; i < neighbor->FUN_1403b1690()->count; ++i)
          neighbor->FUN_1403b1690()->get(i)->release();
      }
    }
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x + 1)) << 16) |
                     static_cast<unsigned short>(y);
      Cell *neighbor = world->FUN_140066950(key);
      if (neighbor && neighbor->FUN_1403b1690()) {
        for (unsigned i = 0; i < neighbor->FUN_1403b1690()->count; ++i)
          neighbor->FUN_1403b1690()->get(i)->release();
      }
    }
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x)) << 16) |
                     static_cast<unsigned short>(y - 1);
      Cell *neighbor = world->FUN_140066950(key);
      if (neighbor && neighbor->FUN_1403b1690()) {
        for (unsigned i = 0; i < neighbor->FUN_1403b1690()->count; ++i)
          neighbor->FUN_1403b1690()->get(i)->release();
      }
    }
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x)) << 16) |
                     static_cast<unsigned short>(y + 1);
      Cell *neighbor = world->FUN_140066950(key);
      if (neighbor && neighbor->FUN_1403b1690()) {
        for (unsigned i = 0; i < neighbor->FUN_1403b1690()->count; ++i)
          neighbor->FUN_1403b1690()->get(i)->release();
      }
    }
    if (task)
      task->release();
  }
  return true;
}
}   // namespace f4m_1407416f0

// @f4 0x140741c00
namespace f4m_140741c00 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3 operator-(const NiPoint3 &pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
};

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }
extern const float DAT_142c8951c;
class NavMesh {
public:
  char pad00[0x38];
  NiPoint3 *pVertices;
  bool CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3);
};

// src: PC_PDB_2019 0x140741c00
bool NavMesh::CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3) {
  NiPoint3 edge1 = pVertices[ausVertex2] - pVertices[ausVertex1];
  NiPoint3 edge2 = pVertices[ausVertex3] - pVertices[ausVertex1];
  NiPoint3 edge3 = pVertices[ausVertex3] - pVertices[ausVertex2];
  float fMaxLength = NiMax(NiMax(edge1.SqrLength(), edge2.SqrLength()), edge3.SqrLength());
  return !(edge1.Cross(edge2).SqrLength() / fMaxLength >= DAT_142c8951c);
}
}   // namespace f4m_140741c00

// @f4 0x140741dc0
namespace f4m_140741dc0 {
void FUN_141b111f0(void* allocator);   // frees an array's heap buffer

// An entry of the flagged list (24 bytes): flags at +0x10.
struct E1DC0Entry {
    char unk00[0x10];   // 00
    uint32_t flags;     // 10
    char unk14[0x04];   // 14
};

// A slot of the slot table (16 bytes): something held at +0x08.
struct E1DC0Slot {
    char unk00[0x08];   // 00
    void* held;         // 08
};

void FUN_140747940(E1DC0Slot* slot, void* unk);   // releases what a slot holds
void FUN_1424b72a0(void* part);                   // resets the part at +0x28

// The pending work: an array's data and size.
struct E1DC0Pending {
    void* data;          // 00
    char unk08[0x08];    // 08
    uint32_t size;       // 10
    char unk14[0x04];    // 14

    __forceinline void Clear()
    {
        if (data) {
            FUN_141b111f0(this);
            size = 0;
        }
    }
};

// The owner of the lists.
class E1DC0Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Refresh(bool unk);  // 41

    char unk08[0x20];          // 08
    char part[0x28];           // 28
    E1DC0Entry* entries;       // 50
    char unk58[0x08];          // 58
    uint32_t entryCount;       // 60
    char unk64[0x4C];          // 64
    E1DC0Pending pending;      // B0
    char unkC8[0x0C];          // C8
    uint32_t slotCount;        // D4
    uint32_t unkD8;            // D8
    uint32_t unkDC;            // DC
    char unkE0[0x10];          // E0
    E1DC0Slot* slots;          // F0
};

extern uint32_t DAT_143743eac;  // the flag bits to clear

// src: reasoned name (clears flags and pending work; the real name is not known yet).
// Clears the flag bits from every entry; when work is pending, frees it, empties the slots and resets the part.
// Refreshes the owner when anything changed or was pending.
void FUN_140741dc0(E1DC0Owner* owner)
{
    bool changed = false;
    uint16_t i = 0;
    if (i < owner->entryCount) {
        const uint32_t mask = DAT_143743eac;
        do {
            E1DC0Entry* entry = &owner->entries[i];
            const uint32_t flags = entry->flags;
            if ((mask & flags) > 0) {
                changed = true;
                entry->flags = ~mask & flags;
            }
            ++i;
        } while (i < owner->entryCount);
    }
    if (owner->pending.size) {
        owner->pending.Clear();
        E1DC0Slot* slot = owner->slots;
        if (slot) {
            uint32_t remaining = owner->slotCount;
            while (remaining) {
                --remaining;
                if (slot->held) {
                    FUN_140747940(slot, reinterpret_cast<char*>(slot) + 2);
                    slot->held = NULL;
                }
                ++slot;
            }
        } else {
            owner->slotCount = 0;
        }
        owner->unkD8 = owner->slotCount;
        owner->unkDC = owner->slotCount;
        FUN_1424b72a0(owner->part);
    } else if (!changed) {
        return;
    }
    owner->Refresh(true);
}
}   // namespace f4m_140741dc0

// @f4 0x140741f90
namespace f4m_140741f90 {
// addr: 0x140741f90
// src: PC_PDB_2019 0x140741f90
// src: reasoned from the shipped code

struct TriArray_140741f90 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct LambdaClosure_140741f90
{
    unsigned __int16* aiTri;
    unsigned int* itriSize;
};

// <lambda_fcdff03beeecc409e190a04855c90702>::operator()
uint32_t FUN_140741f90(LambdaClosure_140741f90* closure, unsigned int /* __formal */, TriArray_140741f90* apTrisA)
{
    if (apTrisA) {
        const unsigned __int16& tri = *closure->aiTri;
        uint32_t index = 0xFFFFFFFF;
        for (int i = 0; (uint32_t)i < apTrisA->size && index == 0xFFFFFFFF; ++i) {
            if (((unsigned __int16*)apTrisA->data)[i] == tri) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            uint32_t count = 1;
            uint32_t tail = apTrisA->size - index - 1;
            if (tail < count) {
                count = tail;
            }
            apTrisA->MoveItems(apTrisA->data, index, apTrisA->size - count, count, sizeof(unsigned __int16));
            --apTrisA->size;
        }

        const unsigned int& triSize = *closure->itriSize;
        uint32_t size2 = apTrisA->size;
        uint32_t replaceIndex = 0xFFFFFFFF;
        for (int i = 0; (uint32_t)i < size2 && replaceIndex == 0xFFFFFFFF; ++i) {
            if (((unsigned __int16*)apTrisA->data)[i] == triSize) {
                replaceIndex = i;
            }
        }
        if (replaceIndex != 0xFFFFFFFF) {
            ((unsigned __int16*)apTrisA->data)[replaceIndex] = *closure->aiTri;
        }
    }
    return 1;
}
}   // namespace f4m_140741f90
