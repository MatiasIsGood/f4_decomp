// src/f4staging/f4blk_141c10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141c1a150
namespace f4m_141c1a150 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a7f0;

class NiControllerSequence {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiControllerSequence::GetRTTI() const
{
    return &DAT_145c0a7f0;
}
}   // namespace f4m_141c1a150

// @f4 0x141c1a160
namespace f4m_141c1a160 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a860;

class NiMultiTargetTransformController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMultiTargetTransformController::GetRTTI() const
{
    return &DAT_145c0a860;
}
}   // namespace f4m_141c1a160

// @f4 0x141c1a170
namespace f4m_141c1a170 {
// Object whose 16-bit field at offset 0x12 this getter reads. Only the
// fields up to the accessed offset are laid out here.
class Unk141c1a170 {
public:
    unsigned short FUN_141c1a170() const;

    void* unk00;
    unsigned int unk08;
    unsigned short unk0C;
    unsigned short unk0E;
    unsigned short unk10;
    unsigned short unk12;
};

static_assert(offsetof(Unk141c1a170, unk12) == 0x12, "field offset");

// Returns the 16-bit field at offset 0x12, zero-extended.
unsigned short Unk141c1a170::FUN_141c1a170() const
{
    return unk12;
}
}   // namespace f4m_141c1a170

// @f4 0x141c1a180
namespace f4m_141c1a180 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
int FUN_141c1a180(const UnknownRecord* record)
{
    return record->unk0c;
}
}   // namespace f4m_141c1a180

// @f4 0x141c1a190
namespace f4m_141c1a190 {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class Unk141c1a190 {
public:
    void* FUN_141c1a190();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

static_assert(offsetof(Unk141c1a190, unk48) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
void* Unk141c1a190::FUN_141c1a190()
{
    return unk48;
}
}   // namespace f4m_141c1a190

// @f4 0x141c1a1a0
namespace f4m_141c1a1a0 {
uint64_t FUN_141b41ed0(uint64_t);

uint8_t FUN_141c1a1a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value2 != value1)) {
        FUN_141b41ed0((arg1 + 16));
        return 1;
    }
    return 0;
}
}   // namespace f4m_141c1a1a0

// @f4 0x141c1a1d0
namespace f4m_141c1a1d0 {
struct Object;
struct Result0;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Result0
{
	char pad00[0x2];
	unsigned char u2;
	char pad03[0x4];
	unsigned char u7;
};

Result0* FUN_141b41fe0(void*);

unsigned char FUN_141c1a1d0(Object* apThis)
{
	Result0* r0 = FUN_141b41fe0(&apThis->k10);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u2 == 0x54)
	{
	if (v0->u7 == 0x66)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141c1a1d0

// @f4 0x141c1a200
namespace f4m_141c1a200 {
// Stand-in for the engine's interned string.  The constructor writes the interned
// pointer into the object at rcx (src: BSFixedString constructor symbol in the executable).
struct BSFixedString {
    void FUN_141b41d40(const char* text);
    const char* data;
};

// Object whose controller name is compared with the lazily built static name.
struct BSTreadTransfController {
    void* owner;                        // 0x00
    uint64_t instanceId;                // 0x08
    BSFixedString controllerName;       // 0x10
};

extern uint32_t DAT_145c0a808;          // one-time initialization flag
extern BSFixedString DAT_145c0a800;     // lazily constructed static controller name
extern char DAT_142bfe1e0[];            // manager passed to the registration call

void FUN_142936bcc(void* manager);

// Returns whether this controller's name is the "BSTreadTransfController" singleton.
bool FUN_141c1a200(BSTreadTransfController* self)
{
    uint32_t flags = DAT_145c0a808;
    if (!(flags & 1)) {
        DAT_145c0a808 = flags | 1;
        DAT_145c0a800.FUN_141b41d40("BSTreadTransfController");
        FUN_142936bcc(DAT_142bfe1e0);
    }
    return DAT_145c0a800.data == self->controllerName.data;
}
}   // namespace f4m_141c1a200

// @f4 0x141c1a250
namespace f4m_141c1a250 {
struct PointerList {
    void** data;
    uint32_t capacity;
    uint32_t size;

    uint32_t Find(void* item) const
    {
        for (uint32_t i = 0; i < size; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return 0xFFFFFFFF;
    }
};

struct Container {
    char pad[0x60];
    PointerList items;
};

void FUN_141c1a390(PointerList* list, uint32_t newCapacity);

void FUN_141c1a250(Container* self, void* item)
{
    PointerList* list = &self->items;
    if (list->Find(item) != 0xFFFFFFFF) {
        return;
    }
    uint32_t capacity = list->capacity;
    if (list->size == capacity) {
        FUN_141c1a390(list, capacity != 0 ? capacity * 2 : 1);
    }
    list->data[list->size] = item;
    ++list->size;
}
}   // namespace f4m_141c1a250

// @f4 0x141c1a300
namespace f4m_141c1a300 {
struct IntArray_141c1a300 {
    uint32_t* data;     
    uint32_t capacity;  
    uint32_t size;      
};

void* FUN_141b3d6c0(uint64_t bytes);
void NiFree(void* ptr);

void FUN_141c1a300(IntArray_141c1a300* array, uint32_t newCapacity)
{
    if (newCapacity == array->capacity)
        return;

    uint32_t* newData;
    if (newCapacity != 0)
    {
        uint64_t bytes = (uint64_t)newCapacity << 2;
        newData = (uint32_t*)FUN_141b3d6c0(bytes);
        uint32_t i = 0;
        if (array->size > 0)
        {
            do
            {
                newData[i] = array->data[i];
                ++i;
            } while (i < array->size);
        }
    }
    else
    {
        newData = 0;
    }

    NiFree(array->data);
    array->data = newData;
    array->capacity = newCapacity;
}
}   // namespace f4m_141c1a300

// @f4 0x141c1a390
namespace f4m_141c1a390 {
extern "C" void* FUN_141b3d6c0(size_t size);
extern "C" void FUN_141b3d920(void* block);

// A dynamic array of pointers.  src: reasoned name
struct PointerArray
{
    void** m_pData;       // 0x00
    uint32_t m_uSize;     // 0x08
    uint32_t m_uCount;    // 0x0c
};

// src: reasoned name — reallocates the array for the requested size.
void FUN_141c1a390(PointerArray* self, uint32_t size)
{
    if (size == self->m_uSize)
        return;

    void** data;
    if (size)
    {
        data = (void**)FUN_141b3d6c0((size_t)size * 8);
        for (uint32_t i = 0; i < self->m_uCount; ++i)
            data[i] = self->m_pData[i];
    }
    else
    {
        data = NULL;
    }

    FUN_141b3d920(self->m_pData);
    self->m_pData = data;
    self->m_uSize = size;
}
}   // namespace f4m_141c1a390

// @f4 0x141c1a690
namespace f4m_141c1a690 {
struct StateOwner_141c1a690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* target60;
    uint32_t mode68;
    uint32_t unk6C;
    uint32_t unk70;
};

void FUN_141c1a250(void* target, StateOwner_141c1a690* owner);

void FUN_141c1a690(StateOwner_141c1a690* owner, uint32_t mode)
{
    bool changed = owner->mode68 == 0 && mode != 0;
    owner->mode68 = mode;

    if (changed)
        FUN_141c1a250(owner->target60, owner);

    if (mode == 1)
        owner->unk70 = 0;
}
}   // namespace f4m_141c1a690

// @f4 0x141c1a730
namespace f4m_141c1a730 {
void FUN_141c1b600();

void FUN_141c1a730(void)
{
    FUN_141c1b600();
    return;
}
}   // namespace f4m_141c1a730

// @f4 0x141c1a740
namespace f4m_141c1a740 {
void FUN_141c1b610();

void FUN_141c1a740(void)
{
    FUN_141c1b610();
    return;
}
}   // namespace f4m_141c1a740

// @f4 0x141c1a750
namespace f4m_141c1a750 {
void FUN_141c1b620();

void FUN_141c1a750(void)
{
    FUN_141c1b620();
    return;
}
}   // namespace f4m_141c1a750

// @f4 0x141c1a760
namespace f4m_141c1a760 {
void FUN_141c1b630();

void FUN_141c1a760(void)
{
    FUN_141c1b630();
    return;
}
}   // namespace f4m_141c1a760

// @f4 0x141c1a770
namespace f4m_141c1a770 {
void FUN_141c1b640();

void FUN_141c1a770(void)
{
    FUN_141c1b640();
    return;
}
}   // namespace f4m_141c1a770

// @f4 0x141c1a840
namespace f4m_141c1a840 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class NiObjectCopyInfo;

class NiTimeController_FUN_141c1b820 {
public:
    NiTimeController_FUN_141c1b820() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class BSMultiTargetTreadTransfController : public NiTimeController_FUN_141c1b820 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    BSMultiTargetTreadTransfController() : targets(0), targetCount(0), transforms(0), transformCount(0) {}
    virtual ~BSMultiTargetTreadTransfController() {}
    void* targets;
    uint16_t targetCount;
    void* transforms;
    uint16_t transformCount;
};

void FUN_141c1b5f0(BSMultiTargetTreadTransfController* source, BSMultiTargetTreadTransfController* clone, NiObjectCopyInfo* info);

BSMultiTargetTreadTransfController* FUN_141c1a840(BSMultiTargetTreadTransfController* source, NiObjectCopyInfo* info)
{
    ContextSave context(0x74);
    BSMultiTargetTreadTransfController* clone = new BSMultiTargetTreadTransfController();
    FUN_141c1b5f0(source, clone, info);
    context.Restore();
    return clone;
}
}   // namespace f4m_141c1a840

// @f4 0x141c1a930
namespace f4m_141c1a930 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
	unsigned short u50;
	char pad52[0x6];
	unsigned __int64 u58;
	unsigned short u60;
};
extern void* DAT_142e1c9e8[];
void FUN_141c1b820(Object* apThis);

Object* FUN_141c1a930(Object* apThis)
{
	FUN_141c1b820(apThis);
	apThis->pVtable = DAT_142e1c9e8;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace f4m_141c1a930

// @f4 0x141c1a970
namespace f4m_141c1a970 {
struct Object2_141c18e30;

struct Object_141c1a970 {
    void* vtable;
    uint8_t unk08[0x48 - 0x08];
    void* unk48;
    uint16_t unk50;
    uint8_t unk52[0x58 - 0x52];
    void* unk58;
    uint16_t unk60;
};
void FUN_141c1b820(Object2_141c18e30*);
void FUN_141c1b240(Object_141c1a970* self, uint16_t a, uint16_t b);

extern char DAT_142e1c9e8;

Object_141c1a970* FUN_141c1a970(Object_141c1a970* self, uint16_t first, uint16_t second, uint16_t third)
{
    FUN_141c1b820((Object2_141c18e30*)self);
    self->vtable = &DAT_142e1c9e8;
    self->unk48 = 0;
    self->unk50 = 0;
    self->unk58 = 0;
    self->unk60 = 0;
    FUN_141c1b240(self, first, second);
    return self;
}
}   // namespace f4m_141c1a970

// @f4 0x141c1a9e0
namespace f4m_141c1a9e0 {
extern "C" {
extern const unsigned char DAT_142e1c9e8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
void FUN_141b0f2e0(void* buffer, void* block, bool zero);
void FUN_141b0f450(void* buffer, unsigned* state);
void FUN_141b3d920(void* block);
void FUN_141ba6950(void* controller);
}

struct AllocHeader
{
    unsigned refCount;
    unsigned reserved;
};

struct BSBlendTreadTransfInterpolator
{
    virtual void Release(int mode) = 0;  // src: PDB 1.10.155
};

struct Controller
{
    unsigned char pad0[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;  // src: PDB 1.10.155
    unsigned short usNumInterps;                    // src: PDB 1.10.155
    unsigned char pad1[6];
    void** pLinksA;                                 // src: PDB 1.10.155
    unsigned short usNumLinks;                      // src: PDB 1.10.155
};

// BSMultiTargetTreadTransfController::~BSMultiTargetTreadTransfController  // src: PC_PDB_2019 0x141c1a9e0
void FUN_141c1a9e0(Controller* controller)
{
    *(void**)controller = (void*)DAT_142e1c9e8;

    BSBlendTreadTransfInterpolator* blend = controller->BlendInterpsA;
    if (blend)
    {
        if (((AllocHeader*)blend)[-1].refCount != 0)
        {
            blend->Release(3);
        }
        else
        {
            AllocHeader* header = &((AllocHeader*)blend)[-1];
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, header, false);
        }
    }

    for (unsigned short i = 0; i < controller->usNumLinks; ++i)
    {
        void* link = controller->pLinksA[i];
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, link, false);
    }
    FUN_141b3d920(controller->pLinksA);

    FUN_141ba6950(controller);
}
}   // namespace f4m_141c1a9e0

// @f4 0x141c1aac0
namespace f4m_141c1aac0 {
struct EntryTable_141c1aac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* entries;
};

struct Entry_141c1aac0
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry_141c1aac0* FUN_141c1aac0(const EntryTable_141c1aac0* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry_141c1aac0*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace f4m_141c1aac0

// @f4 0x141c1aae0
namespace f4m_141c1aae0 {
uint64_t FUN_141c1aae0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return value3;
}
}   // namespace f4m_141c1aae0

// @f4 0x141c1ab00
namespace f4m_141c1ab00 {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[6];
    void* unknown008;
    void* unknown010;
};

struct Source
{
    uint8_t unknown000[0x108];
    uint64_t unknown108;
};

struct Object
{
    uint8_t unknown000[0x58];
    Entry** unknown058;
};

void FUN_141c1ab00(Object* object, uint16_t index, Source* source, uint16_t value, void* context)
{
    object->unknown058[index]->unknown008 = source;
    object->unknown058[index]->unknown010 = context;
    object->unknown058[index]->unknown000 = value;
    if (source != nullptr)
    {
        source->unknown108 |= 0x80;
    }
}
}   // namespace f4m_141c1ab00

// @f4 0x141c1ab50
namespace f4m_141c1ab50 {
void FUN_141c1ab50(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = arg3;
    if (arg3 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg3 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg3 + 0x108) | 0x80);
    return;
}
}   // namespace f4m_141c1ab50

// @f4 0x141c1ab80
namespace f4m_141c1ab80 {
struct Entry
{
    uint8_t m_auGap00[8];
    void*   m_pField8;
};

struct Self
{
    uint8_t m_auGap00[0x58];
    Entry** m_pArray58;
    uint16_t m_uCount60;
};

extern "C" uint16_t DAT_142e1cc04;

uint16_t FUN_141c1ab80(Self* self, void* key)
{
    for (uint16_t i = 0; i < self->m_uCount60; ++i)
    {
        Entry** arr = self->m_pArray58;
        Entry* e = arr[i];
        if (e->m_pField8 == key)
            return i;
    }
    return DAT_142e1cc04;
}
}   // namespace f4m_141c1ab80

// @f4 0x141c1abc0
namespace f4m_141c1abc0 {
extern uint16_t DAT_142e1cc04;

struct Target_141c1abc0
{
    uint8_t pad[0x108];
    uint64_t flags;
};

struct Slot_141c1abc0
{
    uint16_t id;
    uint16_t pad02[3];
    Target_141c1abc0* target;
    uint64_t value;
};

struct Pool_141c1abc0
{
    uint8_t pad[0x58];
    Slot_141c1abc0** slots;
    uint16_t count;

    uint16_t FUN_141c1abc0(Target_141c1abc0* target, uint16_t id, uint64_t value);
};

uint16_t Pool_141c1abc0::FUN_141c1abc0(Target_141c1abc0* target, uint16_t id, uint64_t value)
{
    uint16_t i = 0;
    while ((int)i < (int)count)
    {
        if (!slots[i]->target)
        {
            slots[i]->value = value;
            slots[i]->id = id;
            slots[i]->target = target;
            target->flags |= 0x80;
            return i;
        }
        ++i;
    }
    return DAT_142e1cc04;
}
}   // namespace f4m_141c1abc0

// @f4 0x141c1ac70
namespace f4m_141c1ac70 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float v) const { return NiPoint3(x * v, y * v, z * v); }
  NiPoint3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct NiMatrix3;
struct NiQuaternion {
  void FUN_1401a27b0(NiMatrix3 &result) const;
  float w, x, y, z;
  void FUN_141ba8c10(float weight, const NiQuaternion &from,
                     const NiQuaternion &to);
};
struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
extern const NiPoint3 DAT_14384a538;
extern const NiQuaternion DAT_145c0a848;
extern const float DAT_142e1ce4c;
struct NiAVObject {
  char sceneGraphData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char worldState[0x98];
  unsigned __int64 flags;
  bool selective() const { return (flags & 2) != 0; }
};
struct NiQuatTransform {
  NiPoint3 translate;
  NiQuaternion rotate;
  float scale;
  NiQuatTransform()
      : translate(DAT_14384a538), rotate(DAT_145c0a848), scale(DAT_142e1ce4c) {}
};
struct BSBlendTreadTransfInterpolator;
struct BlendMethods {
  void *interpolationMethods[40];
  bool (*update)(BSBlendTreadTransfInterpolator *, float, NiAVObject *,
                 NiQuatTransform *);
};
struct BSBlendTreadTransfInterpolator {
  BlendMethods *methods;
  char blendState[0x40];
  float weight, blendTime;
};

struct TreadBinding {
  unsigned short interpolatorIndex;
  NiAVObject *target;
  NiQuatTransform *endpoints;
};
struct BSMultiTargetTreadTransfController {
  char objectState[0x10];
  unsigned short flags;
  char controllerState[0x36];
  BSBlendTreadTransfInterpolator *interpolators;
  unsigned short interpolatorCount;
  TreadBinding **bindings;
  unsigned short bindingCount;
  bool active() const { return ((flags >> 3) & 1) != 0; }
  void FUN_141c1ac70(const float &time);
};
void BSMultiTargetTreadTransfController::FUN_141c1ac70(const float &time) {
  if (!active())
    return;
  NiQuatTransform value;
  for (int i = 0; i < interpolatorCount; ++i) {
    if (!interpolators[i].methods->update(&interpolators[i], time, 0, &value))
      continue;
    float t = interpolators[i].weight;
    for (unsigned short j = 0; j < bindingCount; ++j) {
      TreadBinding &binding = *bindings[j];
      if (i != binding.interpolatorIndex || !binding.target ||
          !binding.target->selective())
        continue;
      const NiQuatTransform *ends = binding.endpoints;
      const NiPoint3 &start = ends[0].translate;
      const NiPoint3 &finish = ends[1].translate;
      const NiQuaternion first = binding.endpoints[0].rotate;
      const NiQuaternion second = binding.endpoints[1].rotate;
      float u = 1.0f - t;
      NiPoint3 position = start;
      position *= u;
      position += finish * t;
      NiQuaternion rotation;
      rotation.FUN_141ba8c10(u, second, first);
      bindings[j]->target->translate = position;
      rotation.FUN_1401a27b0(bindings[j]->target->rotate);
    }
  }
}
}   // namespace f4m_141c1ac70

// @f4 0x141c1af30
namespace f4m_141c1af30 {
// BSMultiTargetTreadTransfController::GetInterpolatorCount  // src: PDB 1.10.155
// Only the fields needed by this accessor are declared; the NiInterpController
// base occupies the first 0x48 bytes.
struct BSMultiTargetTreadTransfController
{
    char base[0x48];              // NiInterpController base subobject
    void* BlendInterpsA;          // 0x48
    unsigned short usNumInterps;  // 0x50
};

unsigned int FUN_141c1af30(BSMultiTargetTreadTransfController* self)
{
    return self->usNumInterps;
}
}   // namespace f4m_141c1af30

// @f4 0x141c1af40
namespace f4m_141c1af40 {
uint64_t FUN_141b41fe0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141c1af40(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return FUN_141b41fe0((value3 + 16), arg2, arg3, arg4);
}
}   // namespace f4m_141c1af40

// @f4 0x141c1af60
namespace f4m_141c1af60 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct NamedObject
{
    void* vtable;
    uint32_t references;
    FixedString name;
};

struct ObjectSlot
{
    void* slotOwner;
    NamedObject* object;
};

extern uint16_t DAT_142e1cc04;
const char* FUN_141b41fe0(const FixedString* name);

struct NamedObjectTable
{
    struct SlotArray
    {
        ObjectSlot** entries;
        uint16_t count;
    };

    const SlotArray& Slots() const
    {
        return *reinterpret_cast<const SlotArray*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    uint16_t FUN_141c1af60(const char* name) const;
};

uint16_t NamedObjectTable::FUN_141c1af60(const char* name) const
{
    if (!name)
    {
        return DAT_142e1cc04;
    }

    for (uint16_t index = 0; index < Slots().count; ++index)
    {
        const NamedObject* object = Slots().entries[index]->object;
        if (object && strcmp(FUN_141b41fe0(&object->name), name) == 0)
        {
            return index;
        }
    }
    return DAT_142e1cc04;
}
}   // namespace f4m_141c1af60
