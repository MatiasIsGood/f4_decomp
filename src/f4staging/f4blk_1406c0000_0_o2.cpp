// src/f4staging/f4blk_1406c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1406c0040
namespace f4m_1406c0040 {
// Hash table with 256 entries of inline storage; each entry is key, value, next.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct FixedScatterTable_1406c0040
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406b5ba0(FixedScatterTable_1406c0040* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void FUN_1406bfa30(FixedScatterTable_1406c0040* table);

// Inserts key/value, growing the table until the insert succeeds.
void FUN_1406c0040(FixedScatterTable_1406c0040* table, void** key, void* value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1406b5ba0(table, table->entries, keyHash, key, value, &result))
    {
        FUN_1406bfa30(table);
    }
}
}   // namespace f4m_1406c0040

// @f4 0x1406c00d0
namespace f4m_1406c00d0 {
// Engine helpers, bound by address.
extern void FUN_141b10830(void* result, void* key, bool flag);
extern bool FUN_1406b5d10(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void FUN_1406bfae0(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void FUN_1406c00d0(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    FUN_141b10830(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!FUN_1406b5d10(self, self->list, value, arg2, arg3, &out))
        FUN_1406bfae0(self);
}
}   // namespace f4m_1406c00d0

// @f4 0x1406c0160
namespace f4m_1406c0160 {
// src: RTTI .?AVBGSProcedureTreeBranch@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureTreeBranch {
public:
    virtual bool FUN_1406c0200();  // vtable slot 10
    virtual void FUN_1406c0160();  // vtable slot 15
    virtual bool FUN_1406bd1e0();  // vtable slot 16
};

// Does nothing in this class.
void BGSProcedureTreeBranch::FUN_1406c0160()
{
}
}   // namespace f4m_1406c0160

// @f4 0x1406c0170
namespace f4m_1406c0170 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1406c0170(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1406c0170

// @f4 0x1406c0180
namespace f4m_1406c0180 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1406c0180(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1406c0180

// @f4 0x1406c0190
namespace f4m_1406c0190 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1406c0190(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1406c0190

// @f4 0x1406c01a0
namespace f4m_1406c01a0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1406c01a0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01a0

// @f4 0x1406c01b0
namespace f4m_1406c01b0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1406c01b0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01b0

// @f4 0x1406c01c0
namespace f4m_1406c01c0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1406c01c0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01c0

// @f4 0x1406c01d0
namespace f4m_1406c01d0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1406c01d0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01d0

// @f4 0x1406c01e0
namespace f4m_1406c01e0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1406c01e0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01e0

// @f4 0x1406c01f0
namespace f4m_1406c01f0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1406c01f0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01f0

// @f4 0x1406c0200
namespace f4m_1406c0200 {
class BGSProcedureTreeBranch;

bool FUN_1406c0200(const BGSProcedureTreeBranch*)
{
    return true;
}
}   // namespace f4m_1406c0200

// @f4 0x1406c0210
namespace f4m_1406c0210 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1406c0210 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1406c0210(Owner_1406c0210* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1406c0210

// @f4 0x1406c0230
namespace f4m_1406c0230 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1406c0230 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1406c0230(Owner_1406c0230* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1406c0230

// @f4 0x1406c0250
namespace f4m_1406c0250 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1406c0250(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_1406c0250

// @f4 0x1406c0270
namespace f4m_1406c0270 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1406c0270(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_1406c0270

// @f4 0x1406c0290
namespace f4m_1406c0290 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406c0290(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406c0290

// @f4 0x1406c02b0
namespace f4m_1406c02b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406c02b0(void **item);
};

bool HolderStub::FUN_1406c02b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406c02b0

// @f4 0x1406c02f0
namespace f4m_1406c02f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406c02f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406c02f0

// @f4 0x1406c0300
namespace f4m_1406c0300 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c0300(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c0300

// @f4 0x1406c0350
namespace f4m_1406c0350 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406c0350(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c0350

// @f4 0x1406c03a0
namespace f4m_1406c03a0 {
extern "C" void FUN_1401317f0(void* self, void* out, uint32_t size);
extern "C" void FUN_140131730(void* self);

struct Cls_1406c03a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
};

struct Local_1406c03a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

extern "C" void FUN_1406c03a0(Cls_1406c03a0* self, void* src)
{
    Local_1406c03a0 local;
    local.unk00 = 0;
    local.unk04 = 0;
    local.unk08 = 0;
    local.unk0a = 0;
    local.unk0c = 0;
    local.unk0d = 0;
    local.unk0e = 0;
    FUN_1401317f0(src, &local, 0x10);
    FUN_140131730(src);
    self->unk00 = local.unk00;
    self->unk04 = local.unk04;
    self->unk08 = local.unk08;
    self->unk0a = local.unk0a;
    self->unk0c = local.unk0c;
}
}   // namespace f4m_1406c03a0

// @f4 0x1406c0410
namespace f4m_1406c0410 {
extern "C" void FUN_1401317f0(void* self, void* out, uint32_t size);
extern "C" void FUN_140131730(void* self);

struct Cls_1406c0410 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
};

struct Src_1406c0410 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" void FUN_1406c0410(Cls_1406c0410* self, void* src)
{
    Src_1406c0410 tmp;
    tmp.unk00 = 0;
    tmp.unk04 = 0;
    tmp.unk08 = 0;
    tmp.unk0a = 0;
    FUN_1401317f0(src, &tmp, 0xc);
    FUN_140131730(src);
    self->unk00 = tmp.unk00;
    self->unk0c = 2;
    self->unk04 = tmp.unk04;
    self->unk08 = tmp.unk08;
    self->unk0a = tmp.unk0a;
}
}   // namespace f4m_1406c0410

// @f4 0x1406c0480
namespace f4m_1406c0480 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PFO2 = 0x324F4650,
    CHUNK_PFOR = 0x524F4650,
    CHUNK_FNAM = 0x4D414E46,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
    bool NextChunk();
};

// src: PC_PDB_2019
class BGSPackageFlagOverrides
{
public:
    BGSPackageFlagOverrides()
        : uiSetFlags(0), uiClearFlags(0), sSetInterruptFlags(0), sClearInterruptFlags(0), cPreferredSpeed(0)
    {
    }

    void Load(TESFile* apFile);
    void Load_DEPRECATED(TESFile* apFile);

    uint32_t uiSetFlags;                // 00
    uint32_t uiClearFlags;              // 04
    uint16_t sSetInterruptFlags;        // 08
    uint16_t sClearInterruptFlags;      // 0a
    uint8_t cPreferredSpeed;            // 0c
};

// src: PC_PDB_2019 (vtable slots from the code)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual uint32_t GetParameterCount() const;     // slot 17
    virtual void Load(TESFile* apFile);
};

// src: PC_PDB_2019
class BGSProcedureBase : public IProcedure
{
public:
    // src: PC_PDB_2019
    class ParameterArray
    {
    public:
        void Load(TESFile* apFile, uint32_t auiCount);

        uint8_t pad00[0x20];
    };

    virtual void Load(TESFile* apFile);

    ParameterArray Parameters;                  // 08
    uint32_t uiFlags;                           // 28
    BGSPackageFlagOverrides* pFlagOverrides;    // 30
};

// src: PC_PDB_2019 0x1406c0480
void BGSProcedureBase::Load(TESFile* apFile)
{
    FormTypeScope scope(0x70);
    if (apFile->GetTESChunk() == CHUNK_FNAM) {
        apFile->GetChunkData(&uiFlags, sizeof(uiFlags));
        apFile->NextChunk();
    }
    const uint32_t uiCount = GetParameterCount();
    Parameters.Load(apFile, uiCount);
    if (apFile->GetTESChunk() == CHUNK_PFO2) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load(apFile);
    } else if (apFile->GetTESChunk() == CHUNK_PFOR) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
    scope.Restore();
}
}   // namespace f4m_1406c0480

// @f4 0x1406c0600
namespace f4m_1406c0600 {
// src: RTTI .?AVBGSProcedureBase@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureBase {
public:
    virtual void FUN_1406c0600();  // vtable slot 5
};

// Does nothing in this class.
void BGSProcedureBase::FUN_1406c0600()
{
}
}   // namespace f4m_1406c0600

// @f4 0x1406c0610
namespace f4m_1406c0610 {
// The two dispatch targets reached through the +8 sub-object.  src: reasoned name
extern "C" void FUN_1406c0af0(void* self, void* arg);
extern "C" void FUN_1406c0b60(void* self, void* arg);

// Dispatches to one of the two update routines.  src: reasoned name
void FUN_1406c0610(void* self, void* arg, bool flag)
{
    if (flag)
        FUN_1406c0af0((char*)self + 8, arg);
    else
        FUN_1406c0b60((char*)self + 8, arg);
}
}   // namespace f4m_1406c0610

// @f4 0x1406c0630
namespace f4m_1406c0630 {
// Provenance: BGSProcedureBase, virtual function slot 6 (RTTI).
struct ProcedureContext {
    void* field0;
    void* field8;
    void* field10;
};

struct ProcedureParam {
    void* data;
    void* context;
};

struct ProcedureEntry {
    unsigned char id;
    unsigned char pad[7];
};

void FUN_1406a94d0(ProcedureParam* out, void* a, void* b);
void* FUN_1406a7120(void* manager, unsigned char id);

struct BGSProcedureVTable {
    void* slots[20];
    bool (*isValid)(void* self, uint32_t index);
};

struct BGSProcedureBase {
    BGSProcedureVTable* vtable;
    ProcedureEntry* entries;
    unsigned char gap10[8];
    uint32_t count;
    unsigned char gap1c[4];
    bool pointerEntries;
};

struct ProcedureVTable {
    void* slots[5];
    bool (*accept)(void* self, ProcedureParam* param);
};

struct ResolvedProcedure {
    ProcedureVTable* vtable;
};

bool FUN_1406c0630(BGSProcedureBase* self, ProcedureContext** ctx)
{
    ProcedureContext* context = *ctx;
    uint32_t count = self->count;
    void* manager = context->field10;
    void* second = context->field8;
    void* first = context->field0;

    bool ok = true;
    ProcedureParam param;
    FUN_1406a94d0(&param, first, second);

    uint32_t i = 0;
    for (; i < count; ++i) {
        if (!self->vtable->isValid(self, i))
            continue;

        ProcedureEntry* entry = &self->entries[i];
        ResolvedProcedure* procedure;
        if (self->pointerEntries)
            procedure = *(ResolvedProcedure**)entry;
        else
            procedure = (ResolvedProcedure*)FUN_1406a7120(manager, entry->id);

        if (procedure && procedure->vtable->accept(procedure, &param)) {
            ok = true;
        } else {
            ok = false;
            i = count;
        }
    }
    return ok;
}
}   // namespace f4m_1406c0630

// @f4 0x1406c06f0
namespace f4m_1406c06f0 {
extern "C" bool FUN_1406c06f0(void* self, void* obj)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    void* a = reinterpret_cast<void*(*)(void*)>(vtbl[5])(obj);
    void** selfVtbl = *reinterpret_cast<void***>(self);
    void* b = reinterpret_cast<void*(*)(void*)>(selfVtbl[31])(self);
    return *reinterpret_cast<void**>(b) == *reinterpret_cast<void**>(a);
}
}   // namespace f4m_1406c06f0

// @f4 0x1406c0730
namespace f4m_1406c0730 {
extern "C" void* FUN_1406bf130();
extern "C" void* FUN_1406beae0(void* a, void* b);

extern "C" void FUN_1406c0730(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn0f8)(void*);
    void* r = reinterpret_cast<Fn0f8>(vtable[0x1f])(self);
    void* a = FUN_1406bf130();
    void* obj = FUN_1406beae0(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn8)(void*);
        reinterpret_cast<Fn8>(vt[1])(obj);
    }
}
}   // namespace f4m_1406c0730

// @f4 0x1406c0780
namespace f4m_1406c0780 {
struct Owner_140004370;
void* FUN_140004370(Owner_140004370* factories, const unsigned long long& key) throw();
Owner_140004370& FUN_140005480() throw();

class IAIWorldLocation
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual const unsigned long long& GetFactoryKey() const;   // 0xb8
};

class IAIWorldLocationCreator
{
public:
    virtual void s0(); virtual void s1();
    virtual void Destroy(IAIWorldLocation* location);          // 0x10
};

class BGSProcessParams
{
public:
    void* field00;
    void* field08;
    struct BGSPackageDataList* pDataList;   // 0x10
};

class IProcedureTreeExecState;

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;              // 0x00
    IProcedureTreeExecState& rExecState;    // 0x08
    bool bNodeDone;                         // 0x10
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct AILocationContext_1406c0780
{
    void* first;
    void* second;
    void* third;
};

class IAIWorldLocationHandle
{
public:
    virtual void h0();
    virtual IAIWorldLocation* GetLocation(AILocationContext_1406c0780& context);   // 0x08 of vtable
};

class IPackageData
{
public:
    virtual void p0();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
public:
};

struct BGSPackageDataList
{
    IPackageData* GetByUID(uint8_t uid) const;
};

class IProcedure
{
public:
    virtual void p0();
};

class BGSProcedureBase : public IProcedure
{
public:
    IPackageDataAIWorldLocationHandle* AllocateLocation(BGSProcessContext& arContext, uint32_t aiParamIndex, const IAIWorldLocation*& arpLocation) const;

    struct ParameterArray
    {
        void** data;        // 0x08
        char pad[0x10];
        bool pointers;      // 0x20
    };

    ParameterArray Parameters;
};

// src: PC_PDB_2019 0x1406c0780
IPackageDataAIWorldLocationHandle* BGSProcedureBase::AllocateLocation(BGSProcessContext& arContext, uint32_t aiParamIndex, const IAIWorldLocation*& arpLocation) const
{
    const IAIWorldLocation* old = arpLocation;
    if (old)
    {
        IAIWorldLocationCreator* creator = (IAIWorldLocationCreator*)FUN_140004370(&FUN_140005480(), old->GetFactoryKey());
        if (creator)
            creator->Destroy(const_cast<IAIWorldLocation*>(old));
    }
    arpLocation = 0;
    BGSPackageDataList* list = arContext.rParams.pDataList;
    IPackageData* data;
    void** slot = &Parameters.data[aiParamIndex];
    if (Parameters.pointers)
        data = *(IPackageData**)slot;
    else
        data = list->GetByUID(*(uint8_t*)slot);
    IPackageDataAIWorldLocationHandle* handle = static_cast<IPackageDataAIWorldLocationHandle*>(data);
    if (handle)
    {
        BGSProcessParams& p = arContext.rParams;
        void* a = p.field00; void* b = p.pDataList; void* c = p.field08;
        AILocationContext_1406c0780 locContext = { a, b, c };
        arpLocation = handle->GetLocation(locContext);
    }
    return handle;
}
}   // namespace f4m_1406c0780

// @f4 0x1406c0870
namespace f4m_1406c0870 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1406c0870_Struct
{
    uint64_t unk00[6];
    void* unk30;
};

extern "C" void FUN_1406c0870(FUN_1406c0870_Struct* self, void* newPtr)
{
    void* oldPtr = self->unk30;
    if (oldPtr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldPtr, false);
    }
    self->unk30 = newPtr;
}
}   // namespace f4m_1406c0870

// @f4 0x1406c08f0
namespace f4m_1406c08f0 {
struct SlotState
{
    uint8_t value;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;

    SlotState& operator=(const SlotState& other)
    {
        value = other.value;
        return *this;
    }
};

struct SlotStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SlotState& operator[](uint32_t i) { return static_cast<SlotState*>(data)[i]; }
    const SlotState& operator[](uint32_t i) const { return static_cast<const SlotState*>(data)[i]; }
    void FUN_1406c1900(uint32_t count);
    void FUN_1406c08f0(const SlotStateArray& other);
};

void SlotStateArray::FUN_1406c08f0(const SlotStateArray& other)
{
    FUN_1406c1900(other.size);
    uint32_t count = other.size;
    for (uint32_t i = 0; i < count; ++i)
        (*this)[i] = other[i];
}
}   // namespace f4m_1406c08f0

// @f4 0x1406c09b0
namespace f4m_1406c09b0 {
// name: 85 callers in package/procedure code

void* FUN_1406a7120(void* target, uint32_t index);

// src: reasoned name (indexed element accessor: returns the stored pointer when the flag is set,

void* PackageDataArray_GetAt_1406c09b0(void* self, uint32_t index, void* arg)
{
    void** items = *static_cast<void***>(self);
    void** element = &items[index];
    if (*reinterpret_cast<uint8_t*>(static_cast<char*>(self) + 0x18) != 0) {
        return *element;
    }
    return FUN_1406a7120(arg, *reinterpret_cast<uint8_t*>(element));
}
}   // namespace f4m_1406c09b0

// @f4 0x1406c09e0
namespace f4m_1406c09e0 {
// name: 85 callers in package/procedure code

void* FUN_1406a7120(void* target, uint32_t index);

// src: reasoned name (indexed element accessor: returns the stored pointer when the flag is set,

void* PackageDataArray_GetAt_1406c09e0(void* self, uint32_t index, void* arg)
{
    void** items = *static_cast<void***>(self);
    void** element = &items[index];
    if (*reinterpret_cast<uint8_t*>(static_cast<char*>(self) + 0x18) != 0) {
        return *element;
    }
    return FUN_1406a7120(arg, *reinterpret_cast<uint8_t*>(element));
}
}   // namespace f4m_1406c09e0

// @f4 0x1406c0a10
namespace f4m_1406c0a10 {
// Chunk ids of a plugin file record (the four characters as they sit in the file).
enum CHUNK_ID {
    CHUNK_PKCU = 0x55434B50,  // "PKCU"
    CHUNK_PKC2 = 0x32434B50   // "PKC2"
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

class BGSProcedureBase {
public:
    class ParameterArray {
    public:
        union Parameter {
            unsigned char cIndex;
            void* pPointer;
        };

        void Load(TESFile* apFile, unsigned int aiNumParams);

        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
    };
};

// src: PC_PDB_2019 0x1406c0a10
void BGSProcedureBase::ParameterArray::Load(TESFile* apFile, unsigned int aiNumParams)
{
    if (ParametersA.QSize() <= aiNumParams)
        ParametersA.SetSize(aiNumParams);

    for (unsigned int i = 0; i < aiNumParams; ++i) {
        CHUNK_ID eChunk = apFile->GetTESChunk();
        if (eChunk == CHUNK_PKCU) {
            unsigned int oldData;
            memset(&oldData, 0, sizeof(oldData));
            apFile->GetChunkData(&oldData, sizeof(oldData));
            apFile->NextChunk();
            ParametersA[i].cIndex = (unsigned char)oldData;
        } else if (eChunk == CHUNK_PKC2) {
            unsigned char data;
            memset(&data, 0, sizeof(data));
            apFile->GetChunkData(&data, sizeof(data));
            apFile->NextChunk();
            ParametersA[i].cIndex = data;
        } else {
            ParametersA[i].cIndex = 0xFF;
        }
    }

    CHUNK_ID eChunk = apFile->GetTESChunk();
    while (eChunk == CHUNK_PKCU || eChunk == CHUNK_PKC2) {
        apFile->NextChunk();
        eChunk = apFile->GetTESChunk();
    }
}
}   // namespace f4m_1406c0a10

// @f4 0x1406c0af0
namespace f4m_1406c0af0 {
struct Resolver_1406c0af0;
struct Target_1406c0af0;

// Each entry holds an index until it is resolved into a pointer.
union Entry_1406c0af0
{
    uint8_t           index;
    Target_1406c0af0* target;
};

Target_1406c0af0* FUN_1406a7120(Resolver_1406c0af0* resolver, uint8_t index);

struct List_1406c0af0
{
    void FUN_1406c0af0(Resolver_1406c0af0* resolver);

    Entry_1406c0af0* begin() { return size == 0 ? NULL : entries; }
    Entry_1406c0af0* end() { return size == 0 ? NULL : entries + size; }

    Entry_1406c0af0* entries;  // 0x00
    uint64_t         unk08;
    uint32_t         size;     // 0x10
    uint32_t         unk14;
    bool             resolved; // 0x18
};

// Resolves every entry's index into its target, once.
void List_1406c0af0::FUN_1406c0af0(Resolver_1406c0af0* resolver)
{
    if (!resolved)
    {
        resolved = true;
        for (Entry_1406c0af0& entry : *this)
        {
            entry.target = FUN_1406a7120(resolver, entry.index);
        }
    }
}
}   // namespace f4m_1406c0af0

// @f4 0x1406c0b60
namespace f4m_1406c0b60 {
struct KeyLookup;

union CachedKey
{
    uint64_t lookupKey;
    uint8_t result;
};

struct CachedKeyArray
{
    CachedKey* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    CachedKey* Iterator(uint32_t index, uint32_t available) const
    {
        CachedKey* current = 0;
        if (available)
            current = entries + index;
        return current;
    }
};

struct CachedKeys
{
    CachedKeyArray keys;
    bool needsRefresh;
};

uint8_t FUN_1406a74d0(KeyLookup* lookup, uint64_t key);

void FUN_1406c0b60(CachedKeys* cache, KeyLookup* lookup)
{
    if (cache->needsRefresh)
    {
        cache->needsRefresh = false;
        const uint32_t count = cache->keys.count;
        CachedKey* current = cache->keys.Iterator(0, count);
        CachedKey* end = cache->keys.Iterator(count, count);
        if (current != end)
        {
            do
            {
                current->result = FUN_1406a74d0(lookup, current->lookupKey);
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace f4m_1406c0b60

// @f4 0x1406c0bd0
namespace f4m_1406c0bd0 {
// src: reasoned names from the entry layout and reset values.
union ResettableEntry {
    uint64_t value;
    uint8_t state;
};

struct ResettableEntryBuffer {
    ResettableEntry* entries;
    size_t capacity;
    size_t size;
    bool clearWholeEntry;
};

void FUN_1406c1900(ResettableEntryBuffer* buffer, uint32_t count);

// src: reasoned name from the reset loop for each entry representation.
void ResetEntries(ResettableEntryBuffer* buffer, uint32_t count)
{
    FUN_1406c1900(buffer, count);
    if (buffer->clearWholeEntry) {
        for (uint32_t index = 0; index < count; ++index) {
            buffer->entries[index].value = 0;
        }
    } else {
        for (uint32_t index = 0; index < count; ++index) {
            buffer->entries[index].state = 0xFF;
        }
    }
}
}   // namespace f4m_1406c0bd0

// @f4 0x1406c0c60
namespace f4m_1406c0c60 {
extern "C" void FUN_1406c1900(void* self, uint32_t count);

struct Array_1406c0c60 {
    void** data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t capacity;
};

extern "C" void FUN_1406c0c60(Array_1406c0c60* self, uint32_t index, void* value)
{
    if (self->capacity <= index) {
        FUN_1406c1900(self, index + 1);
    }
    self->data[index] = value;
}
}   // namespace f4m_1406c0c60

// @f4 0x1406c0cb0
namespace f4m_1406c0cb0 {
struct BitArrayEntry_1406c0cb0 {
    uint8_t value;
    uint8_t pad[7];
};

struct BitArrayStorage_1406c0cb0 {
    BitArrayEntry_1406c0cb0* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t capacity;
};

void FUN_1406c1900(BitArrayStorage_1406c0cb0* storage, uint32_t newCount);

void FUN_1406c0cb0(BitArrayStorage_1406c0cb0* storage, uint32_t index, uint8_t value)
{
    if (storage->capacity <= index)
        FUN_1406c1900(storage, index + 1);

    storage->data[index].value = value;
}
}   // namespace f4m_1406c0cb0

// @f4 0x1406c0d00
namespace f4m_1406c0d00 {
extern "C" bool FUN_140db61a0(void* self);
extern "C" bool FUN_140db5250(void* self, bool flag);
extern "C" bool FUN_140db5740(void* self);

extern "C" bool FUN_1406c0d00(void** self, bool flag)
{
    void* obj = *static_cast<void**>(*self);
    if (flag) {
        if (FUN_140db61a0(obj)) {
            return FUN_140db5250(obj, false);
        }
        return false;
    }
    return FUN_140db5740(obj);
}
}   // namespace f4m_1406c0d00

// @f4 0x1406c0d50
namespace f4m_1406c0d50 {
class BGSProcedureDone;

int FUN_1406c0d50(const BGSProcedureDone*)
{
    return 0;
}
}   // namespace f4m_1406c0d50

// @f4 0x1406c0d60
namespace f4m_1406c0d60 {
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x30];
	unsigned char u30;
};

void FUN_1407170e0(Arg1*);

void FUN_1406c0d60(void*, Arg1* apArg1)
{
	FUN_1407170e0(apArg1);
	Type1_0* v0 = apArg1->p0;
	apArg1->p0->u30 = 1;
}
}   // namespace f4m_1406c0d60

// @f4 0x1406c0d90
namespace f4m_1406c0d90 {
class BGSProcedureDone; // src: RTTI
class IProcedure;       // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDone, IProcedure>         ProcedureDoneCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_1458cd128;
extern "C" uint64_t      DAT_145a04f80;
extern "C" uint32_t      DAT_145a04f88;
extern "C" void          DAT_142bb91d0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureDoneFactory() // src: RTTI
{
    DAT_1458cd128.Assign( "Done" );

    if ( ( DAT_145a04f88 & 1 ) == 0 )
    {
        DAT_145a04f88 |= 1;
        void* self = new ( &DAT_145a04f80 )
            AutoRegisterFactory<ProcedureDoneCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_1458cd128.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_1458cd128, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a04f80 ) AutoRegisterCreator<BGSProcedureDone, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb91d0 );
    }
}
}   // namespace f4m_1406c0d90

// @f4 0x1406c0ed0
namespace f4m_1406c0ed0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c0ed0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406c0ed0

// @f4 0x1406c0f00
namespace f4m_1406c0f00 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c0f00(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406c0f00

// @f4 0x1406c0f20
namespace f4m_1406c0f20 {
struct BSFixedString_1406c0f20 {
    const char* data;
};

struct _Obj_1406c0f20 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c0f20 {
    void** vtbl;
    _Obj_1406c0f20* GetObj() {
        typedef _Obj_1406c0f20* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c0f20 {
    const char* key;
    _Val_1406c0f20* val;
    _Entry_1406c0f20* next;
};

extern "C" {
    extern BSFixedString_1406c0f20 DAT_1458cd128;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c0f20 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c0f20* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c0f20* entries;

    _Entry_1406c0f20* Find(uint32_t h, const BSFixedString_1406c0f20& key) {
        _Entry_1406c0f20* res = 0;
        if (entries) {
            _Entry_1406c0f20* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406c0f20* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: PC_PDB_2019 0x1406c0f20
void DestroyNamedEntry_1406c0f20() {
    _Table_1406c0f20* tbl = FUN_140012080();
    const BSFixedString_1406c0f20& k = DAT_1458cd128;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406c0f20* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c0f20* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c0f20

// @f4 0x1406c0fe0
namespace f4m_1406c0fe0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c0fe0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c0fe0
