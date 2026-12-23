// src/f4staging/f4blk_140000000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1400080c0
namespace f4m_1400080c0 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL; only the fields used here)
class TESObjectCELL
{
public:
    enum { CF_INTERIOR = 1 };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char m_formData[0x40];      // 00 (TESForm, TESFullName and the grass locks)
    uint16_t sCellFlags;        // 40
    char m_cellData[0x86];      // 42
    TESWorldSpace* pWorldSpace; // C8
};

class IAIWorldLocation;

// src: reasoned name: the registered creator of a world-location type (BSTDerivedCreator, a factory entry)
class IAIWorldLocationCreator
{
public:
    virtual ~IAIWorldLocationCreator();
    virtual IAIWorldLocation* Create() const;
};

extern IAIWorldLocationCreator* DAT_1438ccff8;   // creator registered for BGSAIWorldLocationPointRadius

// src: PC_PDB_2019 (BGSAIWorldLocationPointRadius, Shared/AI/BGSAIWorldLocationPointRadius.h)
class BGSAIWorldLocationPointRadius
{
public:
    static BGSAIWorldLocationPointRadius* Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                   TESWorldSpace* apWorldSpace, float afRadius);

    void* m_vtable;                 // 00
    NiPoint3 Point;                 // 08
    TESObjectCELL* pParentCell;     // 18
    TESWorldSpace* pWorldSpace;     // 20
    float fRadius;                  // 28
    float fOrientation;             // 2C
    bool bShouldOrient;             // 30
    bool bPreferSoftPathing;        // 31
};

// src: PC_PDB_2019 0x1400080c0
BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius::Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                                       TESWorldSpace* apWorldSpace, float afRadius)
{
    BGSAIWorldLocationPointRadius* pLocation = (BGSAIWorldLocationPointRadius*)DAT_1438ccff8->Create();
    bool bTooSmall = afRadius < 25.0f;
    pLocation->Point = arPoint;
    pLocation->pParentCell = apParentCell;
    pLocation->pWorldSpace = apWorldSpace;
    pLocation->fRadius = bTooSmall ? 100.0f : afRadius;
    pLocation->bShouldOrient = false;
    pLocation->bPreferSoftPathing = bTooSmall;
    if (apParentCell) {
        pLocation->pWorldSpace = apWorldSpace ? apWorldSpace : apParentCell->GetWorldSpace();
        pLocation->pParentCell = apParentCell->IsInterior() ? apParentCell : 0;
    }
    return pLocation;
}
}   // namespace f4m_1400080c0

// @f4 0x140008180
namespace f4m_140008180 {
// src: RTTI; the class whose virtual slot 24 this is.
class BGSAIWorldLocationPointRadius
{
public:
    virtual ~BGSAIWorldLocationPointRadius();

    float     unk08;    // 08
    float     unk0c;    // 0c
    float     unk10;    // 10
    uint32_t  unk14;    // 14
    void*     unk18;    // 18
    void*     unk20;    // 20
    float     unk28;    // 28
    float     unk2c;    // 2c
    uint8_t   unk30;    // 30
    uint8_t   unk31;    // 31
};

void FUN_140d09aa0(void* writer, const void* value, bool flag);
void FUN_140d0a110(void* writer, uint32_t size);

// The writer the game serialises through: a buffer that grows on demand.
struct Writer
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t used;      // 14
};

inline void WriterFloat(Writer* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterVector(Writer* writer, float x, float y, float z)
{
    uint32_t end = writer->used + 12;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    float* at = (float*)&writer->data[writer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    writer->used = end;
}

void FUN_140008180(BGSAIWorldLocationPointRadius* location, Writer* writer)
{
    float x = location->unk08;
    float y = location->unk0c;
    float z = location->unk10;
    WriterVector(writer, x, y, z);

    FUN_140d09aa0(writer, location->unk18, false);
    FUN_140d09aa0(writer, location->unk20, false);

    WriterFloat(writer, location->unk28);
    WriterFloat(writer, location->unk2c);
    WriterByte(writer, location->unk30);
    WriterByte(writer, location->unk31);
}
}   // namespace f4m_140008180

// @f4 0x1400082d0
namespace f4m_1400082d0 {
class TESObjectCELL : public TESForm
{
public:
    virtual ~TESObjectCELL();
};

class TESWorldSpace : public TESForm
{
public:
    virtual ~TESWorldSpace();
};

struct Reader;

void FUN_140d06e20(Reader* reader, void* destination, uint32_t size, uint32_t align);
void FUN_140d06bc0(Reader* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

// What the loader fills in for a cell reference.
struct CellLoadData
{
    uint64_t        unk00;
    uint32_t        unk08;
    uint32_t        unk0c;
    uint32_t        unk10;
    uint32_t        unk14;
    TESObjectCELL*  cell;        // 18
    TESWorldSpace*  worldSpace;  // 20
    uint32_t        unk28;
    uint32_t        unk2c;
    uint8_t         unk30;
    uint8_t         unk31;
};

void FUN_1400082d0(CellLoadData* data, Reader* reader)
{
    FUN_140d06e20(reader, &data->unk08, 12, 4);

    data->cell = dynamic_cast<TESObjectCELL*>(ReadForm(reader));
    data->worldSpace = dynamic_cast<TESWorldSpace*>(ReadForm(reader));

    FUN_140d06e20(reader, &data->unk28, 4, 4);
    FUN_140d06e20(reader, &data->unk2c, 4, 4);
    FUN_140d06e20(reader, &data->unk30, 1, 1);
    return FUN_140d06e20(reader, &data->unk31, 1, 1);
}
}   // namespace f4m_1400082d0

// @f4 0x1400083e0
namespace f4m_1400083e0 {
// BGSAIWorldLocationPointRadius virtual slot 26: empty implementation, returns immediately.
void FUN_1400083e0() {
}
}   // namespace f4m_1400083e0

// @f4 0x1400083f0
namespace f4m_1400083f0 {
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* FUN_1400083f0(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_1400083f0

// @f4 0x140008400
namespace f4m_140008400 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140008400(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140008400

// @f4 0x140008480
namespace f4m_140008480 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140008480(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140008480

// @f4 0x140008550
namespace f4m_140008550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140008550(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140008550

// @f4 0x1400085a0
namespace f4m_1400085a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400085a0(ManagedObject* const& object)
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
}   // namespace f4m_1400085a0

// @f4 0x140008620
namespace f4m_140008620 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140008620(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140008620

// @f4 0x140008640
namespace f4m_140008640 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140008640(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140008640

// @f4 0x140008670
namespace f4m_140008670 {
class TESWorldSpace : public TESForm {
};

bool FUN_140d06bc0(void* stream, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// src: reasoned name (reads a form ID and resolves it to a worldspace)
bool ReadWorldSpace(void* stream, TESWorldSpace** worldSpace)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(stream, &formID);
    *worldSpace = dynamic_cast<TESWorldSpace*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140008670

// @f4 0x1400086d0
namespace f4m_1400086d0 {
extern "C" void FUN_140d0a110(void* buffer, uint32_t requiredCapacity);

// src: byte-buffer append routine
void AppendFloat(void* buffer, float value)
{
    uint8_t* self = static_cast<uint8_t*>(buffer);
    uint32_t& size = *reinterpret_cast<uint32_t*>(self + 0x14);
    const uint32_t end = size + 4;

    if (end > *reinterpret_cast<uint32_t*>(self + 0x10))
        FUN_140d0a110(buffer, end);

    const uint32_t offset = size;
    uint8_t* data = *reinterpret_cast<uint8_t**>(self + 0x08);
    *reinterpret_cast<float*>(data + offset) = value;
    size = end;
}
}   // namespace f4m_1400086d0

// @f4 0x140008780
namespace f4m_140008780 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140008780(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140008780

// @f4 0x1400087e0
namespace f4m_1400087e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1400087e0(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400087e0

// @f4 0x140008860
namespace f4m_140008860 {
// FUN_140008860: float getter at offset 0x28.
// src: reasoned â€” movss getter shape.
struct Self140008860 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float value;
};
float FUN_140008860(Self140008860* self) { return self->value; }
}   // namespace f4m_140008860

// @f4 0x140008870
namespace f4m_140008870 {
struct Object_140008870
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t FUN_140008870(const Object_140008870* object)
{
    return object->value;
}
}   // namespace f4m_140008870

// @f4 0x140008880
namespace f4m_140008880 {
struct AIWorldLocation  // src: field offsets from the executable
{
    uint8_t pad00[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* linkedLocation;
};

// FUN_140008880: return the linked location unless the disabled bit is set.
void* FUN_140008880(AIWorldLocation* self)
{
    if (self->flags & 1)
        return nullptr;
    return self->linkedLocation;
}
}   // namespace f4m_140008880

// @f4 0x1400088a0
namespace f4m_1400088a0 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_1400088a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_1400088a0

// @f4 0x1400088b0
namespace f4m_1400088b0 {
extern uint8_t DAT_1438cd008[];

// Returns the address of a static object.
void* FUN_1400088b0()
{
    return DAT_1438cd008;
}
}   // namespace f4m_1400088b0

// @f4 0x1400088c0
namespace f4m_1400088c0 {
struct ByteBuffer
{
    void* vtable;
    unsigned char* bytes;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t requiredCapacity);
void FUN_140d09eb0(ByteBuffer* buffer, const void* source, uint32_t byteCount,
                   uint32_t elementSize, uint32_t writeFlags);

void FUN_1400088c0(ByteBuffer* buffer, const float& source, uint32_t byteCount, uint32_t writeFlags)
{
    if (byteCount == sizeof(float))
    {
        const float value = source;
        const uint32_t newSize = buffer->size + byteCount;
        if (newSize > buffer->capacity)
            FUN_140d0a110(buffer, newSize);
        *reinterpret_cast<float __unaligned*>(buffer->bytes + buffer->size) = value;
        buffer->size = newSize;
    }
    else
    {
        FUN_140d09eb0(buffer, &source, byteCount, sizeof(float), writeFlags);
    }
}
}   // namespace f4m_1400088c0

// @f4 0x1400089f0
namespace f4m_1400089f0 {
extern "C" float DAT_1438487e0;  // src: global data, FLT_MAX
extern "C" float DAT_1438487e4;  // src: global data, FLT_MAX
extern "C" float DAT_1438487e8;  // src: global data, FLT_MAX
extern "C" __m128 DAT_145c08db0;  // src: zero-filled global data
extern "C" __m128 DAT_145c08dc0;  // src: zero-filled global data
extern "C" __m128 DAT_145c08dd0;  // src: zero-filled global data
extern "C" __m128 DAT_145c08de0;  // src: zero-filled global data

class BGSAIWorldLocationPrimitive  // src: RTTI ??_7BGSAIWorldLocationPrimitive@@6B@
{
public:
    BGSAIWorldLocationPrimitive();
    virtual ~BGSAIWorldLocationPrimitive() {}

    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    float radiusInner;
    float radiusOuter;
    float radiusFallback;
    uint8_t pad24[0x0c];
    __m128 m30;
    __m128 m40;
    __m128 m50;
    union
    {
        __m128 m60;
        struct
        {
            uint8_t pad60[0x0c];
            float unit;
        } split;
    } u60;
    uint8_t flag70;
};

BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive()
{
    unk08 = 0;
    unk10 = 0;
    radiusInner = DAT_1438487e0;
    radiusOuter = DAT_1438487e4;
    radiusFallback = DAT_1438487e8;
    _mm_store_ps((float*)&m30, DAT_145c08db0);
    _mm_store_ps((float*)&m40, DAT_145c08dc0);
    _mm_store_ps((float*)&m50, DAT_145c08dd0);
    u60.split.unit = 1.0f;
    _mm_store_ps((float*)&u60.m60, DAT_145c08de0);
    flag70 = 0;
}

// FUN_1400089f0: construct a world-location primitive.
BGSAIWorldLocationPrimitive* FUN_1400089f0(BGSAIWorldLocationPrimitive* self)
{
    self->BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive();
    return self;
}
}   // namespace f4m_1400089f0

// @f4 0x140008a70
namespace f4m_140008a70 {
struct BGSAIWorldLocationPrimitive;

extern "C" {
    extern const uintptr_t DAT_142c49078[];
    extern const float DAT_1438487e0;
    extern const float DAT_1438487e4;
    extern const float DAT_1438487e8;
    extern const __m128 DAT_145c08db0;
    extern const __m128 DAT_145c08dc0;
    extern const __m128 DAT_145c08dd0;
    extern const __m128 DAT_145c08de0;

    void FUN_140411410(void* source, void* destination);
    void FUN_1400095c0(BGSAIWorldLocationPrimitive* self);
}

struct BGSAIWorldLocationPrimitive {
    const uintptr_t* vtable;
    void* reference;
    void* primitive;
    float x;
    float y;
    float z;
    __m128 transform[4];
    uint8_t flags;
};

// src: BGSAIWorldLocationPrimitive vtable
BGSAIWorldLocationPrimitive* ConstructBGSAIWorldLocationPrimitive(
    BGSAIWorldLocationPrimitive* self, void* const* source)
{
    self->vtable = DAT_142c49078;
    FUN_140411410(*source, &self->reference);
    self->primitive = 0;
    self->x = DAT_1438487e0;
    self->y = DAT_1438487e4;
    self->z = DAT_1438487e8;
    self->transform[0] = DAT_145c08db0;
    self->transform[1] = DAT_145c08dc0;
    self->transform[2] = DAT_145c08dd0;
    self->transform[3].m128_f32[3] = 1.0f;
    self->transform[3] = DAT_145c08de0;
    self->flags = 0;
    FUN_1400095c0(self);
    return self;
}
}   // namespace f4m_140008a70

// @f4 0x140008e70
namespace f4m_140008e70 {
extern "C" {
    void FUN_14000ac90(void*, void*);
}

struct Ref {
    virtual void f0() {}
    virtual void f1() {}
    long refs;    // 0x08
};

struct PObj {
    char pad[0x20];
    Ref ref;                 // 0x20
    char pad2[0xc8 - 0x30];
    float value;             // 0xc8
};

float FUN_140008e70(void* self)
{
    PObj* p = nullptr;
    FUN_14000ac90((char*)self + 8, &p);
    float v = 0.0f;
    if (p) {
        Ref* r = &p->ref;
        v = p->value;
        long old = _InterlockedExchangeAdd(&r->refs, -1);
        if (((old - 1) & 0x3ff) == 0)
            r->f1();
    }
    return v;
}
}   // namespace f4m_140008e70

// @f4 0x140008ee0
namespace f4m_140008ee0 {
extern "C" {
    void FUN_140009840(void*);
}

struct Self {
    char pad0[0x18];
    float value;      // 0x18
    char pad1[0x70 - 0x1c];
    uint8_t flag;     // 0x70
};

float* FUN_140008ee0(Self* self)
{
    if (self->flag == 0)
        FUN_140009840(self);
    return &self->value;
}
}   // namespace f4m_140008ee0

// @f4 0x140008f10
namespace f4m_140008f10 {
extern "C" void FUN_14000ac90(void* self, void** out);

struct Cls_140008f10 {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

struct RefCounted_140008f10 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* FUN_140008f10(Cls_140008f10* self)
{
    void* result = nullptr;
    FUN_14000ac90(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted_140008f10* rc = reinterpret_cast<RefCounted_140008f10*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_140008f10
