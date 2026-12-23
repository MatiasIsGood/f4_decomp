// src/f4staging/f4blk_141bd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141bda090
namespace f4m_141bda090 {
struct SizedData {
  uint32_t size;
  const void *data;
};

// src: reasoned name: compares byte buffers with 32-bit lengths.
bool EqualSizedData(const SizedData *left, const SizedData *right) {
  if (left->size != right->size) {
    return false;
  }
  return memcmp(left->data, right->data, left->size) == 0;
}
}   // namespace f4m_141bda090

// @f4 0x141bda0e0
namespace f4m_141bda0e0 {
extern "C" void FUN_141b3d920(void* ptr);

struct FUN_141bda0e0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
};

extern "C" void FUN_141bda0e0(FUN_141bda0e0_Struct* self)
{
    void* ptr = self->unk08;
    if (ptr != nullptr && self->unk10 != 0) {
        FUN_141b3d920(ptr);
    }
    self->unk08 = nullptr;
    self->unk00 = 0;
    self->unk11 = 0;
    self->unk12 = 0;
    self->unk10 = 0;
}
}   // namespace f4m_141bda0e0

// @f4 0x141bda130
namespace f4m_141bda130 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141bda130(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141bda130

// @f4 0x141bda150
namespace f4m_141bda150 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141bda150(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141bda150

// @f4 0x141bda170
namespace f4m_141bda170 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141bda170(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141bda170(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141bda170

// @f4 0x141bda1b0
namespace f4m_141bda1b0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141bda1b0(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141bda1b0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141bda1b0

// @f4 0x141bda230
namespace f4m_141bda230 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned short u30;
	unsigned char u32;
};
extern void* DAT_142e1b658[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141bda230(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e1b658;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u32 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141bda230

// @f4 0x141bda290
namespace f4m_141bda290 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class NiAdditionalGeometryData
{
public:
    NiAdditionalGeometryData* FUN_141bda290(uint32_t deleteFlags);
};

void FUN_141bd9280(NiAdditionalGeometryData* data);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

NiAdditionalGeometryData* NiAdditionalGeometryData::FUN_141bda290(uint32_t deleteFlags)
{
    FUN_141bd9280(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141bda290

// @f4 0x141bda370
namespace f4m_141bda370 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a638;

class NiAdditionalGeometryData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAdditionalGeometryData::GetRTTI() const
{
    return &DAT_145c0a638;
}
}   // namespace f4m_141bda370

// @f4 0x141bda380
namespace f4m_141bda380 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
void FUN_141bda380(UnknownRecord* record)
{
    ++record->unk10;
}
}   // namespace f4m_141bda380

// @f4 0x141bda390
namespace f4m_141bda390 {
struct Processor_141bda390
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* arg, uint64_t total) = 0;

    uint64_t accumulated;       
};

void FUN_141bda390(Processor_141bda390* processor, void* arg, uint32_t factor, uint32_t* values, uint32_t count)
{
    uint64_t sum = 0;
    for (uint64_t i = 0; i < count; ++i)
        sum += values[i];

    processor->accumulated += processor->unk28(arg, sum * factor);
}
}   // namespace f4m_141bda390

// @f4 0x141bda430
namespace f4m_141bda430 {
struct Stream_141bda430
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(void* value, uint64_t byteCount);

    uint64_t written;             
};

void FUN_141bda430(Stream_141bda430* stream, void* value, uint32_t elementCount, const uint32_t* componentSizes, uint32_t componentCount)
{
    uint64_t totalSize = 0;
    for (uint64_t i = 0; i < componentCount; ++i)
        totalSize += componentSizes[i];

    uint64_t byteCount = totalSize * elementCount;
    stream->written += stream->unk30(value, byteCount);
}
}   // namespace f4m_141bda430

// @f4 0x141bda520
namespace f4m_141bda520 {
extern "C" char DAT_142e191b8[];
extern "C" char DAT_142c4cc38[];
extern "C" long DAT_145c08e70;
extern "C" long _InterlockedDecrement(volatile long* value);

void NiFree(void* ptr);
void FUN_141b3d950(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_1401ec390(void* ptr);

struct ReleaseVTable {
    void* reserved;
    void (*release)(void* object);
};

struct RefObj {
    ReleaseVTable* vtable;
    volatile long refCount;
};

class Skin {
public:
    void* vftable;
    int unk08;
    RefObj* ref10;
    RefObj* ref18;
    int unk20;
    void* ptr28;
    void* ptr30;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    void* ptr48;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int sub68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int sub90;

};

void FUN_141bda520(Skin* self) {
    self->vftable = DAT_142e191b8;
    NiFree(self->ptr28);
    NiFree(self->ptr30);
    FUN_141b3d950(self->ptr48);
    FUN_141b41e60(&self->sub90);
    FUN_1401ec390(&self->sub68);

    RefObj* first = self->ref18;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefObj* second = self->ref10;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second);
    }

    self->vftable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141bda520

// @f4 0x141bda5b0
namespace f4m_141bda5b0 {
void FUN_141b949a0();

void FUN_141bda5b0(void)
{
    FUN_141b949a0();
    return;
}
}   // namespace f4m_141bda5b0

// @f4 0x141bda5c0
namespace f4m_141bda5c0 {
void FUN_141b94a40();

void FUN_141bda5c0(void)
{
    FUN_141b94a40();
    return;
}
}   // namespace f4m_141bda5c0

// @f4 0x141bda5d0
namespace f4m_141bda5d0 {
void FUN_141b94a50();

void FUN_141bda5d0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141bda5d0

// @f4 0x141bda5e0
namespace f4m_141bda5e0 {
void FUN_141b94a60();

void FUN_141bda5e0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141bda5e0

// @f4 0x141bda5f0
namespace f4m_141bda5f0 {
void FUN_141b94a80();

void FUN_141bda5f0(void)
{
    FUN_141b94a80();
    return;
}
}   // namespace f4m_141bda5f0

// @f4 0x141bda600
namespace f4m_141bda600 {
void FUN_141b94a90();

void FUN_141bda600(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141bda600

// @f4 0x141bda610
namespace f4m_141bda610 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* DAT_142e1b7d8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141bda610(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e1b7d8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141bda610

// @f4 0x141bda640
namespace f4m_141bda640 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_141bda640(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_141bda640

// @f4 0x141bda650
namespace f4m_141bda650 {
void FUN_141bda650(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_141bda650

// @f4 0x141bda660
namespace f4m_141bda660 {
struct Object_141bda660
{
    bool FUN_141bda660() const;

    uint8_t unk00[0x10];
    void* value; // 0x10
};

// Whether the field is set.
bool Object_141bda660::FUN_141bda660() const
{
    return value ? true : false;
}
}   // namespace f4m_141bda660

// @f4 0x141bda670
namespace f4m_141bda670 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_141bda670(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_141bda670

// @f4 0x141bda690
namespace f4m_141bda690 {
extern volatile long DAT_145c08e70;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiAccumulator; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAccumulator(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141bda690

// @f4 0x141bda6f0
namespace f4m_141bda6f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a658;

class NiAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAccumulator::GetRTTI() const
{
    return &DAT_145c0a658;
}
}   // namespace f4m_141bda6f0

// @f4 0x141bda700
namespace f4m_141bda700 {
class NiAccumulator;

bool FUN_141bda700(const NiAccumulator*)
{
    return false;
}
}   // namespace f4m_141bda700

// @f4 0x141bda710
namespace f4m_141bda710 {
class NiCloningProcess;

struct SavedContext
{
    uint32_t value;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142e1b988[];

void FUN_141b0f450(MemoryManager* manager, int* state);

// src: RTTI
class NiBackToFrontAccumulator
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint64_t unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;

    void FUN_141bda610();
    void FUN_141bda5b0(NiBackToFrontAccumulator* clone, NiCloningProcess& process);
    NiBackToFrontAccumulator* Construct()
    {
        FUN_141bda610();
        vtable = DAT_142e1b988;
        unk28 = 0;
        unk18 = 0;
        unk20 = 0;
        unk30 = 0;
        unk38 = 0;
        unk40 = 0;
        unk48 = 0;
        return this;
    }

    NiBackToFrontAccumulator* CreateClone(NiCloningProcess& process);
};

// src: RTTI (NiBackToFrontAccumulator vtable slot 26, the NiObject clone factory)
NiBackToFrontAccumulator* NiBackToFrontAccumulator::CreateClone(NiCloningProcess& process)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x3B;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x50, 0, false);
    NiBackToFrontAccumulator* clone = memory ? static_cast<NiBackToFrontAccumulator*>(memory)->Construct() : 0;
    FUN_141bda5b0(clone, process);
    DAT_146a8c9c0 = saved.value;
    return clone;
}
}   // namespace f4m_141bda710

// @f4 0x141bda800
namespace f4m_141bda800 {
void FUN_141bda5b0();

void FUN_141bda800(void)
{
    FUN_141bda5b0();
    return;
}
}   // namespace f4m_141bda800

// @f4 0x141bda810
namespace f4m_141bda810 {
void FUN_141bda5c0();

void FUN_141bda810(void)
{
    FUN_141bda5c0();
    return;
}
}   // namespace f4m_141bda810

// @f4 0x141bda820
namespace f4m_141bda820 {
void FUN_141bda5d0();

void FUN_141bda820(void)
{
    FUN_141bda5d0();
    return;
}
}   // namespace f4m_141bda820

// @f4 0x141bda830
namespace f4m_141bda830 {
void FUN_141bda5e0();

void FUN_141bda830(void)
{
    FUN_141bda5e0();
    return;
}
}   // namespace f4m_141bda830

// @f4 0x141bda840
namespace f4m_141bda840 {
void FUN_141bda5f0();

void FUN_141bda840(void)
{
    FUN_141bda5f0();
    return;
}
}   // namespace f4m_141bda840

// @f4 0x141bda850
namespace f4m_141bda850 {
unsigned char FUN_141bda600();

bool FUN_141bda850()
{
    unsigned char result = FUN_141bda600();
    return result != 0;
}
}   // namespace f4m_141bda850

// @f4 0x141bda870
namespace f4m_141bda870 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141bda870
{
    explicit ScopedMemoryContext_141bda870(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141bda870() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiObject
{
public:
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class NiAccumulator : public NiObject
{
public:
    NiAccumulator() throw();
    void* m_pkCamera;   // 0x10
};

class BSGeometry;

struct NiTPointerList_FUN_141bda870
{
    NiTPointerList_FUN_141bda870() throw() { m_uiCount = 0; m_pkFirst = 0; m_pkLast = 0; }
    void* m_pkFirst;
    void* m_pkLast;
    uint32_t m_uiCount;
};

class NiBackToFrontAccumulator : public NiAccumulator
{
public:
    NiBackToFrontAccumulator() throw()
        : m_iNumItems(0), m_iMaxItems(0),
          m_ppkItems(0), m_pfDepths(0), m_iCurrItem(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    NiTPointerList_FUN_141bda870 m_kItems;   // 0x18
    int m_iNumItems;            // 0x30
    int m_iMaxItems;            // 0x34
    BSGeometry** m_ppkItems;    // 0x38
    float* m_pfDepths;          // 0x40
    int m_iCurrItem;            // 0x48
};

// src: PC_PDB_2019 0x141bda870
NiObject* NiBackToFrontAccumulator::CreateObject()
{
    ScopedMemoryContext_141bda870 context(0x3b);
    return new NiBackToFrontAccumulator;
}
}   // namespace f4m_141bda870

// @f4 0x141bda940
namespace f4m_141bda940 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};
extern void* DAT_142e1b988[];
void FUN_141bda610(Object* apThis);

Object* FUN_141bda940(Object* apThis)
{
	FUN_141bda610(apThis);
	apThis->pVtable = DAT_142e1b988;
	apThis->u28 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_141bda940

// @f4 0x141bdaa60
namespace f4m_141bdaa60 {
class NiAVObject;

// src: modding community (Gamebryo NiTListItem: next, previous, element)
struct NiTListItem {
    NiTListItem* next;      // 00
    NiTListItem* previous;  // 08
    NiAVObject* element;    // 10
};

// src: modding community (Gamebryo NiTPointerAllocator: hands out list nodes and counts them)
struct NiTPointerAllocator {
    uint32_t count;  // 00
};

NiTListItem* FUN_141bb7450(NiTPointerAllocator* allocator);  // NiTPointerAllocator::Allocate

// src: modding community (Gamebryo NiVisibleArray: the objects and their count)
struct NiVisibleArray {
    NiAVObject** objects;  // 00
    uint32_t count;        // 08
};

// src: RTTI (.?AVNiBackToFrontAccumulator@@); fields from this function, names from the modding community (Gamebryo)
class NiBackToFrontAccumulator {
public:
    virtual ~NiBackToFrontAccumulator();

    void* unk08;
    void* unk10;
    NiTListItem* head;                // 18
    NiTListItem* tail;                // 20
    NiTPointerAllocator allocator;    // 28
};

// src: modding community (NiAccumulator::RegisterObjectArray, slot 42, overridden by NiBackToFrontAccumulator) and
// RTTI. Appends every visible object to the accumulator's list, to be sorted back to front later.
void RegisterObjectArray(NiBackToFrontAccumulator* accumulator, NiVisibleArray& array)
{
    uint32_t count = array.count;
    for (uint32_t i = 0; i < count; ++i) {
        NiAVObject* object = array.objects[i];
        NiTListItem* item = FUN_141bb7450(&accumulator->allocator);
        item->element = object;
        item->next = 0;
        item->previous = accumulator->tail;
        if (accumulator->tail) {
            accumulator->tail->next = item;
        } else {
            accumulator->head = item;
        }
        ++accumulator->allocator.count;
        accumulator->tail = item;
    }
}
}   // namespace f4m_141bdaa60

// @f4 0x141bdab10
namespace f4m_141bdab10 {
class NiAlphaAccumulator;

void FUN_141bdab10(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bdab10

// @f4 0x141bdad10
namespace f4m_141bdad10 {
struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};

struct ListAllocator
{
    uint32_t count;

    void FUN_141bb7480(ListNode* node);
};

struct ObjectList
{
    ListNode* head;
    ListNode* tail;
    ListAllocator allocator;

    void FUN_141bdad10();
};

void ObjectList::FUN_141bdad10()
{
    ListNode* cursor = head;
    while (cursor)
    {
        ListNode* node = cursor;
        cursor = cursor->next;
        node->value = 0;
        allocator.FUN_141bb7480(node);
    }
    allocator.count = 0;
    head = 0;
    tail = 0;
}
}   // namespace f4m_141bdad10

// @f4 0x141bdad70
namespace f4m_141bdad70 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void FUN_141bdad70(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141bdad70

// @f4 0x141bdadd0
namespace f4m_141bdadd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiBackToFrontAccumulator;

void FUN_141bda990(NiBackToFrontAccumulator* object);  // NiBackToFrontAccumulator's destructor

// src: RTTI (slot 0 of NiBackToFrontAccumulator's vtable, .?AVNiBackToFrontAccumulator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBackToFrontAccumulator* object, unsigned int flags)
{
    FUN_141bda990(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bdadd0

// @f4 0x141bdae60
namespace f4m_141bdae60 {
struct QueueNode {
    QueueNode* next;
    QueueNode* previous;
    void* value;
};

extern "C" QueueNode* FUN_141bb7450(uint32_t* count);

struct NodeQueue {
    QueueNode* head;
    QueueNode* tail;
    uint32_t count;

    void FUN_141bdae60(void* const& value);
};

void NodeQueue::FUN_141bdae60(void* const& value)
{
    QueueNode* node = FUN_141bb7450(&count);
    node->value = value;
    node->next = 0;
    node->previous = tail;
    if (tail)
        tail->next = node;
    else
        head = node;
    ++count;
    tail = node;
}
}   // namespace f4m_141bdae60

// @f4 0x141bdaf00
namespace f4m_141bdaf00 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a670;

class NiBackToFrontAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBackToFrontAccumulator::GetRTTI() const
{
    return &DAT_145c0a670;
}
}   // namespace f4m_141bdaf00

// @f4 0x141bdaf10
namespace f4m_141bdaf10 {
struct Object_141bdaf10
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t FUN_141bdaf10(const Object_141bdaf10* object)
{
    return object->value;
}
}   // namespace f4m_141bdaf10

// @f4 0x141bdaf20
namespace f4m_141bdaf20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* FUN_141bb7450(void*) throw();

void FUN_141bdaf20(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m10);
}
}   // namespace f4m_141bdaf20

// @f4 0x141bdaf30
namespace f4m_141bdaf30 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode_141bdaf30
{
    ListNode_141bdaf30* next;
    void* data;
    ListNode_141bdaf30* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode_141bdaf30* node);

struct NodeList_141bdaf30
{
    ListNode_141bdaf30* head;
    ListNode_141bdaf30* tail;
    unsigned int count;
};

void FUN_141bdaf30(NodeList_141bdaf30* list)
{
    ListNode_141bdaf30* node = list->head;
    while (node)
    {
        ListNode_141bdaf30* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141bdaf30

// @f4 0x141bdaf90
namespace f4m_141bdaf90 {
struct ListNode
{
    ListNode* next;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void FUN_141bb7480(uint32_t* value, ListNode* node);

uint64_t FUN_141bdaf90(Object* object)
{
    ListNode* node = object->first;
    ListNode* nextNode = node->next;
    object->first = nextNode;
    if (nextNode != NULL)
        nextNode->unknown008 = 0;
    else
        object->unknown008 = 0;
    uint64_t result = node->unknown010;
    node->unknown010 = 0;
    FUN_141bb7480(&object->unknown010, node);
    --object->unknown010;
    return result;
}
}   // namespace f4m_141bdaf90

// @f4 0x141bdafe0
namespace f4m_141bdafe0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 2-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint16_t value;

    void FUN_141bdafe0(File* file);
};

void FUN_141bae260(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141bdafe0(File* file)
{
    FUN_141bae260(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141bdafe0
