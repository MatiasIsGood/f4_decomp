// src/f4staging/f4blk_1418b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b4180
namespace f4m_1418b4180 {
class hkbBehaviorGraph;
class hkbNode { public:
  char m_pad[0x88];
  hkStringPtr m_name;
};
class hkbGenerator : public hkbNode {};
class hkbBehaviorReferenceGenerator : public hkbGenerator { public:
  void setBehavior(hkbBehaviorGraph *behavior) throw();
};
class hkbBehaviorGraph : public hkbGenerator {};

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};
template <class V, class A> class hkStorageStringMap { public: char m_pad[0x20]; };
extern const hkClass DAT_145b077f0;
extern void FUN_141882320(const hkClass &, hkbNode *, const hkbBehaviorGraph *, int, void *) throw();
class NameBuf;
extern void FUN_14175b850(NameBuf *self, const char *s) throw();
extern int FUN_14175bd50(const NameBuf *self, char c, int start, int end) throw();
extern void FUN_14175c730(NameBuf *self, int startOffset, int length) throw();
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }
class NameBuf {
public:
  NameBuf(const char *s) throw() { FUN_14175b850(this, s); }
  ~NameBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  int lastIndexOf(char c) const throw() { return FUN_14175bd50(this, c, 0, 0x7fffffff); }
  void slice(int start, int length) throw() { FUN_14175c730(this, start, length); }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};
extern unsigned __int64 FUN_1417c8e30(void *self, unsigned __int64 key, unsigned __int64 def) throw();

class hkbBehaviorLinkingUtils {
public:
  static void connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw();
};

// src: PC_PDB_2019 0x1418b4180
void hkbBehaviorLinkingUtils::connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw()
{
  hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator> behaviorReferenceInstances;
  FUN_141882320(DAT_145b077f0, node, 0, 12, &behaviorReferenceInstances);
  for (int i = 0; i < behaviorReferenceInstances.getSize(); ++i) {
    hkbBehaviorReferenceGenerator *ref = behaviorReferenceInstances[i];
    const char *s = ref->m_name.cString();
    if (!s) {
      ref->setBehavior(0);
    } else {
      NameBuf name(s);
      int dot = name.lastIndexOf(0x2e);
      if (dot != -1) name.slice(0, dot);
      hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)FUN_1417c8e30((void *)&referenceBehaviors, (unsigned __int64)name.cString(), 0);
      ref->setBehavior(behavior);
      if (behavior) connectAllReferenceBehaviors(behavior, referenceBehaviors);
    }
  }
}
}   // namespace f4m_1418b4180

// @f4 0x1418b4340
namespace f4m_1418b4340 {
extern "C" void FUN_1418b4fd0(void* self, void* a2, void* a3);
extern "C" void FUN_1416dc710(void* self, const float* value);
extern "C" void FUN_1416dc570(void* self);
extern "C" float DAT_14382a4d0;

struct Local_1418b4340 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void FUN_1418b4340(void* a1, void* a2)
{
    Local_1418b4340 local;
    local.unk00 = nullptr;
    local.unk08 = 0;
    local.unk0c = 0xFFFFFFFF;
    FUN_1418b4fd0(a1, a2, &local);
    FUN_1416dc710(&local, &DAT_14382a4d0);
    FUN_1416dc570(&local);
}
}   // namespace f4m_1418b4340

// @f4 0x1418b4390
namespace f4m_1418b4390 {
// Layouts this function needs; include/ does not declare these types yet.
// Field names are offsets, not meanings: only what this function reads is known.

struct Owner {
    char unknown_00[0xc0];
    void* field_c0;
};

// One result of the enumeration: a record, and a value kept beside it.
struct RefEntry {
    void* field_00;
    void* field_08;
};

// The list the enumeration returns. A negative capacity means the block is not ours to free.
struct RefList {
    RefEntry* entries;
    int count;
    int capacity;
};

struct Record;

struct RecordVtbl {
    char unknown_00[0x70];
    void (*field_70)(Record* self, struct Collector* out);
};

struct Record {
    RecordVtbl* vftable;
    char unknown_08[0x3b];
    unsigned char field_43;
    char unknown_44[0x8c];
    void** field_d0;
    int field_d8;
    char unknown_dc[4];
    struct RefBlock* field_e0;
};

// A block whose elements start after a 0x10-byte header.
struct RefBlock {
    char header[0x10];
};

struct Item {
    char unknown_00[0x50];
    RefBlock* field_50;
};

struct Collector {
    char unknown_00[0x10];
    void* field_10;
    char unknown_18[0x48];
};

struct PoolVtbl {
    char unknown_00[0x20];
    void (*field_20)(struct Pool* self, void* block, unsigned int size);
};

struct Pool {
    PoolVtbl* vftable;
};

extern Pool DAT_14382a4c8;

extern void FUN_1418821c0(void* source, void* owner, unsigned int mode, RefList* out);
extern void FUN_141720530(Collector* self, unsigned int a, unsigned int b, unsigned int c);
extern void FUN_1417205b0(Collector* self);
extern void FUN_1418b52f0(Collector* self, void* block);

void FUN_1418b4390(Owner* owner, bool copyAll)
{
    RefList list;
    list.entries = 0;
    list.count = 0;
    list.capacity = (int)0x80000000;

    FUN_1418821c0(owner->field_c0, owner, copyAll ? 0u : 8u, &list);

    Collector collector;
    FUN_141720530(&collector, 0u, 0u, 0u);

    __int64 remaining = list.count;
    if (remaining > 0) {
        unsigned __int64 index = 0;
        do {
            collector.field_10 = list.entries[index].field_08;
            Record* record = (Record*)list.entries[index].field_00;
            unsigned int kind = record->field_43;

            if (kind == 0x49) {
                record->vftable->field_70(record, &collector);
            } else if (kind == 8) {
                int total = record->field_d8;
                for (int i = 0; i < total; ++i) {
                    Item* item = (Item*)record->field_d0[i];
                    if (item->field_50 != 0)
                        FUN_1418b52f0(&collector, item->field_50 + 1);
                }

                if (record->field_e0 != 0) {
                    RefBlock* tail = record->field_e0 + 1;
                    if (tail != 0)
                        FUN_1418b52f0(&collector, tail);
                }
            }

            ++index;
        } while (--remaining != 0);
    }

    FUN_1417205b0(&collector);

    list.count = 0;
    if (list.capacity >= 0) {
        unsigned int blocks = (unsigned int)list.capacity & 0x3fffffff;
        DAT_14382a4c8.vftable->field_20(&DAT_14382a4c8, list.entries, blocks * 0x10);
    }
}
}   // namespace f4m_1418b4390

// @f4 0x1418b4530
namespace f4m_1418b4530 {
extern "C" void FUN_1418821c0(void* field, void* arg, uint32_t zero, void* array);
extern "C" uint8_t DAT_14382a4c8[];

// One entry of the temporary list.  src: reasoned name
struct Entry
{
    void* m_pObject;  // 0x00
    void* m_pValue;   // 0x08
};

// src: reasoned name
struct Array
{
    Entry*   m_pData;      // 0x00
    uint32_t m_uSize;      // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x10];
    void*   m_pField10;  // 0x10
};

// src: reasoned name
struct Arg
{
    uint8_t m_auGap000[0xc0];
    void*   m_pFieldC0;  // 0xc0
};

// The object's vtable slot 0x70.  src: reasoned name
typedef void (*EntryMethod)(void* object, void* self);

// The global allocator's virtual Deallocate.  src: reasoned name
typedef void (*DeallocateFn)(void* allocator, void* data, uint32_t size);

// src: reasoned name — forwards each entry to its object.
void FUN_1418b4530(Self* self, Arg* arg)
{
    Array array;
    array.m_pData = NULL;
    array.m_uSize = 0;
    array.m_uCapacity = 0x80000000;

    FUN_1418821c0(arg->m_pFieldC0, arg, 0, &array);

    void* saved = self->m_pField10;
    for (int i = 0; i < (int)array.m_uSize; ++i)
    {
        self->m_pField10 = array.m_pData[i].m_pValue;
        void* object = array.m_pData[i].m_pObject;
        ((EntryMethod*)*(void***)object)[14](object, self);
    }
    self->m_pField10 = saved;

    array.m_uSize = 0;
    if ((int)array.m_uCapacity >= 0)
        ((DeallocateFn*)*(void***)DAT_14382a4c8)[4](DAT_14382a4c8, array.m_pData, (array.m_uCapacity & 0x3fffffff) * 16);
}
}   // namespace f4m_1418b4530
