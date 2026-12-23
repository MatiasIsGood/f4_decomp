// src/f4staging/f4blk_141110000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <float.h>
#include "BSTArray.h"

// @f4 0x14111d4a0
namespace f4m_14111d4a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14111d4a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14111d4a0

// @f4 0x14111d520
namespace f4m_14111d520 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14111d520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14111d520

// @f4 0x14111d5b0
namespace f4m_14111d5b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14111d5b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14111d5b0

// @f4 0x14111d5d0
namespace f4m_14111d5d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14111d5d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14111d5d0

// @f4 0x14111d620
namespace f4m_14111d620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14111d620(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14111d620

// @f4 0x14111d670
namespace f4m_14111d670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14111d670(ManagedObject* const& object)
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
}   // namespace f4m_14111d670

// @f4 0x14111d6e0
namespace f4m_14111d6e0 {
struct Object_14111d6e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14111d6e0 handleRef;
};

struct PathSource_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14111d6e0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14111d6e0 {
    Params_14111d6e0* params;
};

struct __declspec(align(16)) ReferenceHolder_14111d6e0 {
    Reference_14111d6e0* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_14111d6e0** reference);
float FUN_1410b6b10(Reference_14111d6e0* reference, const void* points);

static inline const void* PointsOrNull_14111d6e0(const PathSource_14111d6e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14111d6e0(const Filter_14111d6e0* self, Reference_14111d6e0* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_14111d6e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14111d6e0
int FUN_14111d6e0(Filter_14111d6e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14111d6e0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_14111d6e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14111d6e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14111d6e0

// @f4 0x14111d7b0
namespace f4m_14111d7b0 {
struct Reference_14111d6e0;
struct Reference_140853bf0;

struct Object_14111d7b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14111d7b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14111d7b0 handleRef;
};

struct PathSource_14111d7b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14111d7b0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14111d7b0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14111d7b0 {
    Params_14111d7b0* params;
};

struct __declspec(align(16)) ReferenceHolder_14111d7b0 {
    Reference_14111d7b0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_14111d6e0**);
float FUN_1410b6b10(Reference_14111d6e0*,const void*);

static inline const void* PointsOrNull_14111d7b0(const PathSource_14111d7b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14111d7b0(const Filter_14111d7b0* self, Reference_14111d7b0* reference)
{
    float distance = FUN_1410b6b10((Reference_14111d6e0*)((Reference_140853bf0*)reference), PointsOrNull_14111d7b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14111d7b0
int FUN_14111d7b0(Filter_14111d7b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14111d7b0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_14111d6e0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_14111d7b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14111d7b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14111d7b0

// @f4 0x14111dac0
namespace f4m_14111dac0 {
struct GraphContext;
struct GraphBuilder;

struct FixedString
{
    const char* data;
};

struct GraphNode
{
    const void* vtable;
    FixedString name;
};

GraphNode* FUN_14111eb60(GraphBuilder* builder, bool inverted);
int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* destination, FixedString* source);
void FUN_141b41e60(FixedString* string);
void FUN_1410cb9e0(GraphNode* conditional, GraphNode* child);
void FUN_1410c95a0(GraphContext* context, const char* name, GraphNode* child);

GraphContext* FUN_14111dac0(GraphContext* context, const char* name, GraphBuilder* builder, GraphNode* child)
{
    GraphNode* conditional = FUN_14111eb60(builder, false);
    char label[260];
    FUN_1400431d0(label, sizeof(label), "ConditionalNode - %s", name);

    FixedString temporaryName;
    FixedString* formattedName = FUN_141b41d40(&temporaryName, label);
    FUN_141b41fc0(&conditional->name, formattedName);
    FUN_141b41e60(&temporaryName);

    FUN_1410cb9e0(conditional, child);
    FUN_1410c95a0(context, name, child);
    return context;
}
}   // namespace f4m_14111dac0

// @f4 0x14111db70
namespace f4m_14111db70 {
struct ZeroBlock32_14111db70 { uint64_t a, b, c, d; };
struct ByteStack_14111db70;
void FUN_14086c050(ByteStack_14111db70* self, uint32_t size);
struct StackSlot_14111db70 { ByteStack_14111db70* owner; uint32_t offset; };
struct ByteStack_14111db70 { char* data; uint32_t capacity; uint32_t size; StackSlot_14111db70 Push32(); };
StackSlot_14111db70 ByteStack_14111db70::Push32() { uint32_t n = size + 0x20; FUN_14086c050(this, n); StackSlot_14111db70 r; r.owner = this; r.offset = size; size = n; ZeroBlock32_14111db70* p = (ZeroBlock32_14111db70*)(data + r.offset); if (p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; } return r; }
}   // namespace f4m_14111db70

// @f4 0x14111dbd0
namespace f4m_14111dbd0 {
uint64_t FUN_1411367e0();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141124170(uint64_t);

uint64_t FUN_14111dbd0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1411367e0();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_141124170((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace f4m_14111dbd0

// @f4 0x14111dc40
namespace f4m_14111dc40 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that distracts a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorDistract {
public:
    CombatBehaviorDistract() : first(0), second(0), third(0), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    void* first;
    void* second;
    void* third;
    float startTime;
    float endTime;
};

// Makes room for a CombatBehaviorDistract on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDistract>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDistract) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDistract;
    return object;
}
}   // namespace f4m_14111dc40

// @f4 0x14111dcb0
namespace f4m_14111dcb0 {
struct ZeroedBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    ZeroedBlock() : unk00(0), unk08(0), unk10(0), unk18(0) {}
};

struct BlockBuffer;

struct BlockRef {
    BlockBuffer* buffer;
    uint32_t offset;
};

struct BlockBuffer {
    char* data;
    uint32_t capacity;
    uint32_t used;

    BlockRef FUN_14111dcb0();
};

void FUN_14086c050(BlockBuffer* buffer, uint32_t size);

// Appends a zeroed 32-byte block and returns a reference to it.
BlockRef BlockBuffer::FUN_14111dcb0() {
    uint32_t newUsed = used + 0x20;
    FUN_14086c050(this, newUsed);
    BlockRef ref;
    ref.buffer = this;
    ref.offset = used;
    used = newUsed;
    new (data + ref.offset) ZeroedBlock();
    return ref;
}
}   // namespace f4m_14111dcb0

// @f4 0x14111dd10
namespace f4m_14111dd10 {
struct ZeroBlock16_14111dd10 { uint64_t a, b; };
struct ByteStack_14111dd10;
void FUN_14086c050(ByteStack_14111dd10* self, uint32_t size);
struct StackSlot_14111dd10 { ByteStack_14111dd10* owner; uint32_t offset; };
struct ByteStack_14111dd10 { char* data; uint32_t capacity; uint32_t size; StackSlot_14111dd10 Push16(); };
StackSlot_14111dd10 ByteStack_14111dd10::Push16() { uint32_t n = size + 0x10; FUN_14086c050(this, n); StackSlot_14111dd10 r; r.owner = this; r.offset = size; size = n; ZeroBlock16_14111dd10* p = (ZeroBlock16_14111dd10*)(data + r.offset); if (p) { p->a = 0; p->b = 0; } return r; }
}   // namespace f4m_14111dd10

// @f4 0x14111dd70
namespace f4m_14111dd70 {
struct ByteBuffer;

struct BufferHandle {
    ByteBuffer* buffer;
    uint32_t offset;
};

struct RangeNode {
    __forceinline RangeNode() {
        minimum = -3.402823466e+38f;
        maximum = -3.402823466e+38f;
        first = 0;
        second = 0;
    }

    uint64_t first;
    float minimum;
    float maximum;
    uint64_t second;
};

inline void* operator new(size_t, void* where) { return where; }

struct ByteBuffer {
    void FUN_14086c050(uint32_t size);
    BufferHandle FUN_14111dd70();

    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a range node and returns its handle.
BufferHandle ByteBuffer::FUN_14111dd70() {
    uint32_t newSize = size + sizeof(RangeNode);
    FUN_14086c050(newSize);
    BufferHandle handle;
    handle.buffer = this;
    uint32_t offset = size;
    handle.offset = offset;
    size = newSize;
    void* where = data + offset;
    if (where) {
        new (where) RangeNode();
    }
    return handle;
}
}   // namespace f4m_14111dd70

// @f4 0x14111ddd0
namespace f4m_14111ddd0 {
// Appends a 16-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place with the default values (FUN_14116cf30 with the constants
// DAT_142c5fdb0 and DAT_142c48d68 and 0; skipped for a null address like a placement new). Real names unknown.

extern const float DAT_142c5fdb0;
extern const float DAT_142c48d68;

struct Record14111ddd0
{
    void FUN_14116cf30(float first, float second, uint32_t flags);   // constructor

    char data[0x10];
};

struct ByteBuffer14111ddd0;

struct RecordRef14111ddd0
{
    ByteBuffer14111ddd0* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer14111ddd0
{
    RecordRef14111ddd0 Append();
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef14111ddd0 ByteBuffer14111ddd0::Append()
{
    uint32_t newSize = size + sizeof(Record14111ddd0);
    FUN_14086c050(newSize);
    RecordRef14111ddd0 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record14111ddd0* record = (Record14111ddd0*)(data + ref.offset);
    if (record)
        record->FUN_14116cf30(DAT_142c5fdb0, DAT_142c48d68, 0);
    return ref;
}
}   // namespace f4m_14111ddd0

// @f4 0x14111de30
namespace f4m_14111de30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object3
{
    float m0; // +0x0
};

void FUN_14086c050(Object*, int, void*) throw();
void FUN_14116cf30(void*, float, float, int);

void* FUN_14111de30(Object* apArg1, Object2* __restrict apArg2, Object3* apArg3)
{
    int value;
    value = 0x10 + apArg1->mc;
    auto t1 = apArg1->mc;
    FUN_14086c050(apArg1, t1 + 0x10, apArg3);
    int value3 = apArg1->mc;
    apArg2->m0 = apArg1;
    apArg2->m8 = value3;
    apArg1->mc = value;
    if (((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)value3)) != 0)
    {
        FUN_14116cf30((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)value3), apArg3->m0, 3.402823466e+38f, 0);
    }
    return apArg2;
}
}   // namespace f4m_14111de30

// @f4 0x14111dea0
namespace f4m_14111dea0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_14111dea0(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14111dea0
