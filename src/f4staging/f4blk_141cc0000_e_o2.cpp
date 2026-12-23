// src/f4staging/f4blk_141cc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141cce2e0
namespace f4m_141cce2e0 {
struct Event_141cce2e0
{
    char pad000[0xb0];
    char key[0x0c];             // 0xb0
    uint32_t pending;           // 0xbc
    char pad0c0[0x108 - 0xc0];
    uint64_t flags;             // 0x108

    bool IsForced() const { return (flags >> 11) & 1; }
    bool IsPriority() const { return (flags >> 26) & 1; }
    bool IsSuppressed() const { return (flags >> 39) & 1; }
};

struct Filter_141cce2e0
{
    char pad000[0xc4];
    uint32_t active;            // 0xc4
    char pad0c8[0xcc - 0xc8];
    uint8_t passAll;            // 0xcc
};

bool FUN_141cf0eb0(Filter_141cce2e0* filter, Event_141cce2e0* evt);
void FUN_141cf2770(Filter_141cce2e0* filter, uint32_t* state, uint32_t count);
void FUN_141cf27c0(Filter_141cce2e0* filter, uint32_t* state, uint32_t count);

class Handler_141cce2e0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void Dispatch(Event_141cce2e0* evt);    // 0xe0
    virtual void v29();
    virtual void v30();
    virtual bool Accepts(char* key);                // 0xf8

    void FUN_141cce2e0(Event_141cce2e0* evt);

    char pad008[0x9c - 0x08];
    uint32_t mode;              // 0x9c
    char pad0a0[0x11e - 0xa0];
    uint8_t locked;             // 0x11e
    char pad11f[0x158 - 0x11f];
    uint32_t state;             // 0x158
    char pad15c[0x188 - 0x15c];
    Filter_141cce2e0* filter;   // 0x188
};

void Handler_141cce2e0::FUN_141cce2e0(Event_141cce2e0* evt)
{
    if (evt->pending == 0 && !evt->IsForced())
        return;
    uint32_t current = state;
    if (current - 1 > 1)
    {
        if (evt->IsPriority() && !locked && current != 4)
        {
            if (!evt->IsSuppressed())
                Dispatch(evt);
        }
        else if (filter && filter->active && current != 3)
        {
            if (evt->IsForced())
            {
                Dispatch(evt);
                return;
            }
            uint32_t saved[0x100];
            FUN_141cf2770(filter, saved, 0x100);
            uint32_t savedMode = mode;
            if ((filter->passAll || Accepts(evt->key)) && FUN_141cf0eb0(filter, evt))
                Dispatch(evt);
            FUN_141cf27c0(filter, saved, 0x100);
            mode = savedMode;
        }
        else if (evt->IsForced() || mode == 0 || Accepts(evt->key))
        {
            Dispatch(evt);
        }
    }
    else if (current == 1)
    {
        Dispatch(evt);
    }
}
}   // namespace f4m_141cce2e0

// @f4 0x141cce490
namespace f4m_141cce490 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiCamera_141cce490 {
    unsigned char pad[0x160];
    unsigned char bounds[0x20];     // 0x160
};

class Accumulator_141cce490 {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void slot40(NiCamera_141cce490* node);
};

void FUN_141bc4b70(void* self, void* bounds);
void FUN_14064aef0(void* dest, void* src);
class NiAVObject;

class BSCullingProcess {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    void ProcessNonRecurse(const NiCamera_141cce490* apCamera, NiAVObject* apScene);
    void ProcessNonRecurse(NiAVObject* apScene);

    unsigned char pad08[8];
    void* current;                  // 0x10
    NiCamera_141cce490* node;       // 0x18
    unsigned char pad20[0x3c - 0x20];
    unsigned char block3c[0x70];    // 0x3c
    unsigned char blockac[0x11f - 0xac];
    unsigned char flag11f;          // 0x11f
    unsigned char pad120[0x190 - 0x120];
    Accumulator_141cce490* notified;   // 0x190
};

// src: PC_PDB_2019 0x141cce490
void BSCullingProcess::ProcessNonRecurse(const NiCamera_141cce490* apCamera, NiAVObject* apScene)
{
    if (apCamera && apScene) {
        node = const_cast<NiCamera_141cce490*>(apCamera);
        FUN_141bc4b70(this, const_cast<unsigned char*>(apCamera->bounds));
        if (flag11f)
            FUN_14064aef0(block3c, blockac);
        Accumulator_141cce490* ref = notified;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
            ref->slot40(const_cast<NiCamera_141cce490*>(apCamera));
        }
        ProcessNonRecurse(apScene);
        if (ref && AtomicDecrement(&ref->refCount) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_141cce490

// @f4 0x141cce540
namespace f4m_141cce540 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x168
};

// An object with an optional part at +0x190.  src: reasoned name
struct Owner {
    char unknown000[0x190];
    Part* part;

    void FUN_141cce540(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_141cce540(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141cce540

// @f4 0x141cce560
namespace f4m_141cce560 {
class BSCullingProcess;

void FUN_141cce560(BSCullingProcess*)
{
}
}   // namespace f4m_141cce560

// @f4 0x141cce570
namespace f4m_141cce570 {
uint32_t FUN_141cce570(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x184);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x158);
    *reinterpret_cast<uint32_t*>(arg1 + (static_cast<uint64_t>(value1) * 4) + 0x15c) = value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x184) + 1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x158) = static_cast<uint32_t>(arg2);
    return value2;
}
}   // namespace f4m_141cce570

// @f4 0x141cce5a0
namespace f4m_141cce5a0 {
struct Stack_141cce5a0 {
    char unk000[0x158];
    unsigned int current;     // 158
    unsigned int saved[10];   // 15c
    unsigned int depth;       // 184
};

// src: reasoned; pops one level and restores the saved value of the level below. Name unknown.
void FUN_141cce5a0(Stack_141cce5a0* stack)
{
    --stack->depth;
    stack->current = stack->saved[stack->depth];
}
}   // namespace f4m_141cce5a0

// @f4 0x141cce710
namespace f4m_141cce710 {
struct ClearEntry_141cce710 {
    void* key;       
    void* value;     
    void* next;      
};

struct ClearableTable_141cce710 {
    uint8_t unk000[0x12c];
    uint32_t count;         
    uint32_t unk130;        
    uint32_t unk134;        
    uint8_t unk138[0x10];   
    ClearEntry_141cce710* buckets; 
};

void FUN_141cd2af0(ClearEntry_141cce710* entry, void** value);

void FUN_141cce710(ClearableTable_141cce710* table)
{
    ClearEntry_141cce710* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_141cd2af0(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk130 = table->count;
    table->unk134 = table->count;
}
}   // namespace f4m_141cce710

// @f4 0x141cce850
namespace f4m_141cce850 {
struct Object;

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x1c];
	Member3c_Object k3c;
};

void FUN_141cca980(unsigned __int64, void*, unsigned __int64);

void FUN_141cce850(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141cca980(auiArg1, &apThis->k3c, apThis->u18 + 0xa0);
}
}   // namespace f4m_141cce850

// @f4 0x141cce870
namespace f4m_141cce870 {
struct Arg1;
class Type1_18;
struct Object;

struct Arg1
{
	char pad00[0x18];
	Type1_18* p18;
};

class Type1_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44(void*, Object*);
};

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x3c];
	Member3c_Object k3c;
};



void FUN_141cce870(Object* apThis, Arg1* apArg1)
{
	apArg1->p18->V44(&apThis->k3c, apThis);
}
}   // namespace f4m_141cce870

// @f4 0x141cce890
namespace f4m_141cce890 {
struct Object_141cce890 {
    char unk00[0x3c];
    char part[4];  // 3c
};

class Target_141cce890 {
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void* Slot44(void* part);
};

// src: reasoned; slot 44 of the target with this object +0x3c part. Name unknown.
void* FUN_141cce890(Object_141cce890* object, Target_141cce890* target)
{
    return target->Slot44(object->part);
}
}   // namespace f4m_141cce890

// @f4 0x141cce8b0
namespace f4m_141cce8b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141cce8b0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141cce8b0

// @f4 0x141cce8d0
namespace f4m_141cce8d0 {
uint64_t FUN_141ccdcc0(uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint8_t, uint64_t);

uint8_t FUN_141cce8d0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    if (!((value1 & 1) != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        FUN_141ccdcc0(value4, value6, arg2, (static_cast<uint8_t>((value2 >> 2)) & 1), (static_cast<uint8_t>((value2 >> 4)) & 1), (static_cast<uint8_t>((value2 >> 3)) & 1), value5);
        return 1;
    }
    return 1;
}
}   // namespace f4m_141cce8d0

// @f4 0x141cce930
namespace f4m_141cce930 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

extern void* DAT_146098e30;
extern void* DAT_146098e38;
extern void* DAT_146098e28;
extern char DAT_146098ee0;
extern char DAT_146098f30;
extern char DAT_146098f38;
extern uint32_t DAT_146098fc8;
extern char DAT_146098e40;
extern char DAT_146098e48;
extern uint32_t DAT_146098ed8;

void* FUN_141ccfbe0(void* arg) throw();
uint32_t FUN_140d0c4f0() throw();
void FUN_141b13df0(void* self, uint32_t a, uint32_t b) throw();

struct Scoped_141cce930
{
    explicit Scoped_141cce930(uint32_t c) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~Scoped_141cce930() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

void FUN_141cce930()
{
    Scoped_141cce930 scope(0x18);
    if (!DAT_146098e30)
        DAT_146098e30 = FUN_141ccfbe0(&DAT_146098ee0);
    if (!DAT_146098e38)
    {
        DAT_146098e38 = &DAT_146098f30;
        FUN_141b13df0(&DAT_146098f38, FUN_140d0c4f0(), 0x10000);
        DAT_146098fc8 = 0;
        DAT_146098e38 = &DAT_146098f30;
    }
    if (!DAT_146098e28)
    {
        DAT_146098e28 = &DAT_146098e40;
        FUN_141b13df0(&DAT_146098e48, FUN_140d0c4f0(), 0x40000);
        DAT_146098ed8 = 0;
        DAT_146098e28 = &DAT_146098e40;
    }
}
}   // namespace f4m_141cce930

// @f4 0x141ccea20
namespace f4m_141ccea20 {
uint64_t FUN_141b13f30(uint64_t);
uint64_t FUN_141cd0180(uint64_t);

extern uint64_t DAT_146098e30;
extern uint64_t DAT_146098e38;
extern uint64_t DAT_146098e28;

void FUN_141ccea20()
{
    const uint64_t value41 = DAT_146098e30;
    if (!(value41 == 0)) {
        FUN_141cd0180(value41);
        DAT_146098e30 = 0;
    }
    const uint64_t value321 = DAT_146098e38;
    if (!(value321 == 0)) {
        FUN_141b13f30((value321 + 8));
        DAT_146098e38 = 0;
    }
    const uint64_t value641 = DAT_146098e28;
    if (!(value641 == 0)) {
        FUN_141b13f30((value641 + 8));
        DAT_146098e28 = 0;
    }
}
}   // namespace f4m_141ccea20

// @f4 0x141ccebf0
namespace f4m_141ccebf0 {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool FUN_14282eb50(CullingProcess *);
extern bool FUN_142809e30();
extern int DAT_14384e78c;
extern char DAT_1467230f8;
extern bool FUN_141cc4870(RenderObject *, CullingWork *, void *);
extern bool FUN_142835350(RenderObject *, CullingWork *);
extern bool FUN_1428a1670(RenderObject *, CullingWork *);

void FUN_141ccebf0(WorkQueue *queue, CullingProcess *process) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *queue) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        process->methods->resetBound(process);
      if (work->visible[i].start) {
        if (FUN_14282eb50(process))
          process->methods->resetBound(process);
        if (object->parent)
          process->methods->setBound(process, &object->parent->worldBound,
                                     false);
      }
      if ((!FUN_142809e30() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            process->methods->append(process, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (DAT_14384e78c && object->kind == 10) {
          if (!process->test || FUN_141cc4870(object, work, process->test)) {
            process->methods->append(process, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &DAT_1467230f8) {
            if (FUN_142835350(object, work)) {
              process->methods->append(process, object);
            }
          } else if (object->kind == 14) {
            if (FUN_1428a1670(object, work)) {
              process->methods->append(process, object);
            }
          } else {
            process->methods->append(process, object);
          }
        } else {
          process->methods->append(process, object);
        }
      }
    }
  }
}
}   // namespace f4m_141ccebf0

// @f4 0x141ccefb0
namespace f4m_141ccefb0 {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool FUN_14282eb50(CullingProcess *);
extern bool FUN_142809e30();
extern int DAT_14384e790;
extern char DAT_1467230f8;
extern bool FUN_141cc4870(RenderObject *, CullingWork *, void *);
extern bool FUN_142835350(RenderObject *, CullingWork *);
extern bool FUN_1428a1670(RenderObject *, CullingWork *);

void FUN_141ccefb0(WorkQueue *queue, CullingProcess *process) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *queue) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        process->methods->resetBound(process);
      if (work->visible[i].start) {
        if (FUN_14282eb50(process))
          process->methods->resetBound(process);
        if (object->parent)
          process->methods->setBound(process, &object->parent->worldBound,
                                     false);
      }
      if ((!FUN_142809e30() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            process->methods->append(process, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (DAT_14384e790 && object->kind == 10) {
          if (!process->test || FUN_141cc4870(object, work, process->test)) {
            process->methods->append(process, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &DAT_1467230f8) {
            if (FUN_142835350(object, work)) {
              process->methods->append(process, object);
            }
          } else if (object->kind == 14) {
            if (FUN_1428a1670(object, work)) {
              process->methods->append(process, object);
            }
          } else {
            process->methods->append(process, object);
          }
        } else {
          process->methods->append(process, object);
        }
      }
    }
  }
}
}   // namespace f4m_141ccefb0
