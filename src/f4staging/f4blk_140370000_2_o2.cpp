// src/f4staging/f4blk_140370000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x140372060
namespace f4m_140372060 {
extern "C" void* FUN_14036bd70(void* queue);
extern "C" void FUN_140367800(void* self, void* item);

struct Cls_140372060 {
    uint8_t unk00[0xe480];
    uint8_t* unk_e480;
};

struct Item_140372060 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_140372060 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" bool FUN_140372060(Cls_140372060* self, Item_140372060* src)
{
    void* ptr = FUN_14036bd70(self->unk_e480 + 0xa200);
    bool result = ptr != nullptr;
    if (result) {
        void* dst = ptr;
        if (ptr != nullptr) {
            Item_140372060* d = static_cast<Item_140372060*>(dst);
            d->unk00 = src->unk00;
            d->unk08 = src->unk08;
            d->unk10 = src->unk10;
            void* ref = src->unk10;
            if (ref != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140372060*>(ref)->refCount);
            }
            d->unk10 = ref;
        } else {
            dst = nullptr;
        }
        FUN_140367800(self->unk_e480 + 0x6000, dst);
    }
    return result;
}
}   // namespace f4m_140372060

// @f4 0x1403720f0
namespace f4m_1403720f0 {
extern "C" void* FUN_14036be30(void* self);
extern "C" void FUN_1403678d0(void* self, void* item);

struct Cls_1403720f0 {
    uint8_t unk00[0x60480];
    void* unk60480;
};

struct RefCounted_1403720f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2_1403720f0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Pair_1403720f0 {
    void* first;
    void* second;
};

extern "C" bool FUN_1403720f0(Cls_1403720f0* self, Pair_1403720f0* src)
{
    void* rax = FUN_14036be30(reinterpret_cast<uint8_t*>(self->unk60480) + 0x40200);
    void* rdx = rax;
    bool dil = (rax != nullptr);
    if (dil) {
        if (rax != nullptr) {
            void* a = src->first;
            *reinterpret_cast<void**>(rdx) = a;
            void* b = src->first;
            if (b != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_1403720f0*>(b)->refCount);
            }
            *reinterpret_cast<void**>(rdx) = b;
            void* c = src->second;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) = c;
            void* d = src->second;
            if (d != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted2_1403720f0*>(d)->refCount);
            }
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) = d;
        } else {
            rdx = nullptr;
        }
        FUN_1403678d0(reinterpret_cast<uint8_t*>(self->unk60480) + 0x20000, rdx);
    }
    return dil;
}
}   // namespace f4m_1403720f0

// @f4 0x1403721c0
namespace f4m_1403721c0 {
namespace BSTextureDB {
struct TextureIDs { unsigned int ids[8]; };
}

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern unsigned int DAT_145c0c3fc;
extern unsigned int DAT_145efe564;
extern unsigned int DAT_145efe574;
extern unsigned int DAT_145e4fcbc;
extern unsigned int DAT_14671ed74;

struct BGSCombinedCellGeometryDB
{
    struct CDXInfoKey
    {
        static unsigned int TypeToExt(unsigned int aType);
        unsigned long long HighBits;
        unsigned long long LowBits;
    };
};

// src: PC_PDB_2019 0x1403721c0
unsigned int BGSCombinedCellGeometryDB::CDXInfoKey::TypeToExt(unsigned int aType)
{
    unsigned int ext = 0;
    switch (aType) {
    case 3:
    case 4: ext = BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().ids[1]; break;
    case 1: ext = DAT_145efe564; break;
    case 2: ext = DAT_145efe574; break;
    case 5: ext = DAT_145e4fcbc; break;
    case 0: ext = DAT_145c0c3fc; break;
    case 7: ext = DAT_14671ed74; break;
    }
    return ext;
}
}   // namespace f4m_1403721c0

// @f4 0x140372270
namespace f4m_140372270 {
extern "C" void FUN_140361ff0(void* self, void** out);

struct FUN_140372270_Struct
{
    uint8_t unk000[0x12C];
    long refCount;
    long counter;
};

extern "C" void FUN_140372270(FUN_140372270_Struct* self, void** ptr)
{
    void* value = *ptr;
    FUN_140372270_Struct* local = self;
    FUN_140361ff0(value, reinterpret_cast<void**>(&local));
    _mm_mfence();
    _InterlockedIncrement(&self->counter);
    _InterlockedDecrement(&self->refCount);
}
}   // namespace f4m_140372270

// @f4 0x1403722b0
namespace f4m_1403722b0 {
extern "C" void FUN_14036cc50(void* self, void* arg);

struct VTable_1403722b0 {
    uint64_t unk_field_1[10];
    void* (__fastcall* func50)(void* self);
};

struct Obj_1403722b0 {
    uint64_t unk_field_2[6];
    uint32_t unk_field_3;
    uint32_t unk34;
};

extern "C" int FUN_1403722b0(Obj_1403722b0* self, void* arg)
{
    int result = 0;
    if (self->unk34 != 6) {
        VTable_1403722b0* vtbl = *reinterpret_cast<VTable_1403722b0**>(arg);
        void* r = vtbl->func50(arg);
        if (r != nullptr) {
            FUN_14036cc50(self, r);
        }
    }
    if (self->unk34 == 6) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1403722b0

// @f4 0x140372320
namespace f4m_140372320 {
struct Object;

struct Object
{
	char pad00[0x710];
	unsigned __int64 u710;
};

unsigned __int64 FUN_140360d00(unsigned __int64);
void FUN_14036e8d0(unsigned __int64);

void FUN_140372320(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u710)
	{
	unsigned __int64 r0 = FUN_140360d00(auiArg1);
	apThis->u710 = r0;
	}
	FUN_14036e8d0(auiArg1);
}
}   // namespace f4m_140372320

// @f4 0x1403724d0
namespace f4m_1403724d0 {
// Reports that this object has no value to give: zero.
int FUN_1403724d0()
{
    return 0;
}
}   // namespace f4m_1403724d0

// @f4 0x1403724e0
namespace f4m_1403724e0 {
// Reports that this object has no value to give: zero.
int FUN_1403724e0()
{
    return 0;
}
}   // namespace f4m_1403724e0

// @f4 0x1403724f0
namespace f4m_1403724f0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* ConditionalCopy(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1403724f0

// @f4 0x140372510
namespace f4m_140372510 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x28];
    uint32_t unknown038;
};

uint64_t* FUN_140372510(Object* object, uint64_t* result)
{
    if (object->unknown038 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140372510

// @f4 0x140372540
namespace f4m_140372540 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_140372540(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140372540

// @f4 0x1403725b0
namespace f4m_1403725b0 {
// FUN_1403725b0: end iterator of an array of 32-bit values; null for an empty array.

struct UIntIterator
{
    explicit UIntIterator(unsigned int* a_position) : position(a_position) {}

    unsigned int* position;
};

struct UIntArray
{
    UIntIterator FUN_1403725b0() const;

    unsigned int* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

UIntIterator UIntArray::FUN_1403725b0() const
{
    if (size == 0) {
        return UIntIterator(0);
    }
    return UIntIterator(data + size);
}
}   // namespace f4m_1403725b0

// @f4 0x1403725e0
namespace f4m_1403725e0 {
struct FUN_1403725e0_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** FUN_1403725e0(FUN_1403725e0_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}
}   // namespace f4m_1403725e0

// @f4 0x140372620
namespace f4m_140372620 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary300(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x300) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_140372620

// @f4 0x140372660
namespace f4m_140372660 {
// Returns the first field of the object it is given.
void* FUN_140372660(void* const* object)
{
    return *object;
}
}   // namespace f4m_140372660

// @f4 0x140372670
namespace f4m_140372670 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140372670 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_140372670(Owner_140372670* p) { return p->value; }
}   // namespace f4m_140372670

// @f4 0x140372680
namespace f4m_140372680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140372680 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_140372680(Owner_140372680* p) { return p->value; }
}   // namespace f4m_140372680

// @f4 0x140372690
namespace f4m_140372690 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140372690 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_140372690(Owner_140372690* p) { return p->value; }
}   // namespace f4m_140372690

// @f4 0x1403726a0
namespace f4m_1403726a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1403726a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1403726a0

// @f4 0x1403726c0
namespace f4m_1403726c0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1403726c0(void **item);
};

bool HolderStub::FUN_1403726c0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1403726c0

// @f4 0x140372700
namespace f4m_140372700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140372700(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140372700

// @f4 0x140372710
namespace f4m_140372710 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140372710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140372710

// @f4 0x140372760
namespace f4m_140372760 {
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

bool FUN_140372760(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140372760

// @f4 0x1403727d0
namespace f4m_1403727d0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1403727d0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1403727d0

// @f4 0x140372830
namespace f4m_140372830 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140372830(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140372830

// @f4 0x140372950
namespace f4m_140372950 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142c82968[];

Object* FUN_140372950(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->u1a = 0x6a;
	apThis->pVtable = DAT_142c82968;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_140372950

// @f4 0x1403729c0
namespace f4m_1403729c0 {
// Gives a new encounter zone its default data: its zone data and its game data zeroed.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESForm;
class BGSLocation;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;
    BGSLocation* location;
    int8_t ownerRank;
    int8_t minLevel;
    uint8_t flags;
    int8_t maxLevel;
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone
{
public:
    virtual ~BGSEncounterZone();
    void FUN_1403729c0();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x18];
    ENCOUNTER_ZONE_DATA data;
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::FUN_1403729c0()
{
    memset(&data, 0, sizeof(data));
    memset(&gameData, 0, sizeof(gameData));
}
}   // namespace f4m_1403729c0

// @f4 0x1403729e0
namespace f4m_1403729e0 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned long long map00,map08,map10,map18,map20,map28;
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};


extern __declspec(thread) int DAT_146a8c9c0;
struct AllocationContext{int previous;void Enter(int n){previous=DAT_146a8c9c0;DAT_146a8c9c0=n;}void Leave(){DAT_146a8c9c0=previous;}};
struct ScratchChunk{void* data;};void FUN_141b0ecc0(ScratchChunk*,uint64_t,uint64_t);void FUN_141b0ed40(ScratchChunk*);
struct ZoneData{void* owner;void* location;unsigned char rank,minimum,flags,maximum;};
struct Zone{void** dispatch;unsigned long long unk08,unk10,unk18;ZoneData data;bool FUN_1403729e0(PluginFile*);};
unsigned char FUN_1401312a0(PluginFile*);void FUN_140154520(Zone*,PluginFile*);void FUN_140153d70(Zone*,bool);int FUN_1401316e0(PluginFile*);bool FUN_140131730(PluginFile*);bool FUN_1401317f0(PluginFile*,void*,unsigned);void FUN_140154230(Zone*,PluginFile*);void FUN_1401544d0(Zone*,PluginFile*);void FUN_1403733c0(PluginFile*,ZoneData*);void FUN_140051400(void*,PluginFile*);
// src: PC_PDB_2019 0x1403729e0
bool Zone::FUN_1403729e0(PluginFile* file){
 if(FUN_1401312a0(file)!=0x6a)return false;FUN_140154520(this,file);FUN_140153d70(this,false);int chunk=FUN_1401316e0(file);
 typedef void(*Read)(Zone*,PluginFile*);typedef void(*Name)(Zone*,const char*);typedef void*(*Template)(Zone*);
 while(chunk){switch(chunk){
 case 0x44414d56:FUN_140154230(this,file);break;
 case 0x444e424f:reinterpret_cast<Read>(dispatch[43])(this,file);break;
 case 0x44494445:{AllocationContext context;context.Enter(98);ScratchChunk text;FUN_141b0ecc0(&text,file->chunkSize,8);char* name=(char*)text.data;FUN_1401317f0(file,name,file->chunkSize);reinterpret_cast<Name>(dispatch[59])(this,name);FUN_141b0ed40(&text);context.Leave();break;}
 case 0x41544144:FUN_1403733c0(file,&data);if(file->formVersion<39)data.maximum=0;break;
 case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void* t=reinterpret_cast<Template>(dispatch[68])(this);if(t)FUN_140051400(t,file);break;}
 case 0x50435453:FUN_1401544d0(this,file);break;
 case 0x4e525450:reinterpret_cast<Read>(dispatch[45])(this,file);break;
 }if(!FUN_140131730(file))break;chunk=FUN_1401316e0(file);}return true;
}
}   // namespace f4m_1403729e0

// @f4 0x140372bd0
namespace f4m_140372bd0 {
// Finishes initializing an encounter zone the first time: unless form flag bit 3 is already set, turns the form
// IDs stored in its owner and location slots into the forms they name, points the location back at this zone, then
// calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    TESFile* GetFile(int index);                                    // name from the shared symbol map
    static void AddCompileIndex(unsigned int& formID, TESFile* file);   // name from the shared symbol map
    static TESForm* FUN_140152c90(uint32_t formID);
    void FUN_140153d70(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

class BGSEncounterZone;

// src: RTTI (BGSLocation); zone after CommonLibF4 TESForms.h.
class BGSLocation : public TESForm
{
public:
    unsigned char unknown020[0x48];
    BGSEncounterZone* zone;
};

// src: CommonLibF4 TESForms.h
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;
    BGSLocation* location;
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    void FUN_140372bd0();

    ENCOUNTER_ZONE_DATA data;
};

void BGSEncounterZone::FUN_140372bd0()
{
    if (!TestFlag(3))
    {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.zoneOwner));
        if (formID)
        {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            data.zoneOwner = TESForm::FUN_140152c90(formID);
        }
        formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.location));
        if (formID)
        {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            data.location = dynamic_cast<BGSLocation*>(TESForm::FUN_140152c90(formID));
        }
        if (data.location)
            data.location->zone = this;
        FUN_140153d70(true);
    }
}
}   // namespace f4m_140372bd0

// @f4 0x140372c90
namespace f4m_140372c90 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x30];
	unsigned int u38;
};



void FUN_140372c90(Object* apThis, unsigned int auiArg1)
{
	apThis->u38 = (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_140372c90

// @f4 0x140372cb0
namespace f4m_140372cb0 {
struct DisplayState;

struct DisplayStateVTable
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    void (*refresh)(DisplayState* display, uint32_t changes);
};

struct DisplaySource
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    uint64_t unidentified70;
    uint64_t unidentified78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    uint64_t unidentified98;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t unidentifiedb0;
    uint64_t unidentifiedb8;
    uint64_t unidentifiedc0;
    uint64_t unidentifiedc8;
    uint64_t unidentifiedd0;
    uint64_t unidentifiedd8;
    uint64_t unidentifiede0;
    uint64_t unidentifiede8;
    uint64_t unidentifiedf0;
    uint64_t unidentifiedf8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    uint64_t unidentified110;
    uint64_t unidentified118;
    uint64_t unidentified120;
    uint64_t unidentified128;
    uint32_t unidentified130;
    uint8_t mode;
};

struct DisplayState
{
    DisplayStateVTable* vtable;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    DisplaySource* source;
    uint64_t unidentified30;
    uint32_t previousValue;
    uint32_t requestedValue;
    uint32_t acceptedValue;
};


bool FUN_1403bc4e0(uint32_t requested, uint32_t previous, uint32_t mode);

void FUN_140372cb0(DisplayState* display, uint32_t value)
{
    DisplaySource* source = display->source;
    display->requestedValue = value;
    if (FUN_1403bc4e0(value, display->previousValue, source ? source->mode : 0))
    {
        display->acceptedValue = value;
    }
    return display->vtable->refresh(display, 0x80000000u);
}
}   // namespace f4m_140372cb0

// @f4 0x140372d10
namespace f4m_140372d10 {
uint64_t FUN_1403b32c0(uint64_t);

bool FUN_140372d10(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if (!(value1 != 0)) {
        return static_cast<bool>(0);
    }
    const uint64_t callResult1 = FUN_1403b32c0(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    return static_cast<uint32_t>(callResult1) < value3;
}
}   // namespace f4m_140372d10

// @f4 0x140372d50
namespace f4m_140372d50 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x3c];
	unsigned short u44;
};



void FUN_140372d50(Object* apThis, unsigned short auiArg1)
{
	apThis->u44 = (unsigned short)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_140372d50

// @f4 0x140372d70
namespace f4m_140372d70 {
class Actor {
public:
    uint16_t GetLevel() const;
};

extern Actor* DAT_145aa4388;
extern float DAT_1436e89c0;

class TESForm {
public:
    virtual ~TESForm();
private:
    void* sourceFiles;
    uint32_t formFlags, formID;
    uint16_t changeFlags;
    uint8_t formType, pad1B;
};

struct ENCOUNTER_ZONE_DATA {
    TESForm* owner;
    TESForm* location;
    int8_t rank;
    uint8_t minLevel;
    int8_t flags;
    uint8_t maxLevel;

    bool MatchesPlayerBelowMinimum() const { return (flags & 2) != 0; }
};

struct ENCOUNTER_ZONE_GAME_DATA {
    uint32_t detachTime, attachTime, resetTime;
    uint16_t level;
};

class BGSEncounterZone : public TESForm {
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
public:
    uint16_t GetCalcedZoneLevel();
};

// src: PC_PDB_2019 0x140372d70
uint16_t BGSEncounterZone::GetCalcedZoneLevel() {
    uint16_t level = DAT_145aa4388->GetLevel();
    const uint16_t minimum = Data.minLevel;
    if (level < minimum) {
        if (!Data.MatchesPlayerBelowMinimum())
            level = minimum;
    } else {
        level = static_cast<uint16_t>(minimum + (level - minimum) * DAT_1436e89c0);
    }
    if (Data.maxLevel) {
        const uint16_t maximum = Data.maxLevel;
        level = maximum < level ? maximum : level;
    }
    return level;
}
}   // namespace f4m_140372d70

// @f4 0x140372df0
namespace f4m_140372df0 {
extern "C" uint16_t FUN_140372d70(void* self);

extern "C" void FUN_140372df0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint16_t*>(p + 0x44) == 0) {
        uint16_t value = FUN_140372d70(self);
        *reinterpret_cast<uint16_t*>(p + 0x44) = value;
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Func)(void*, uint32_t);
        Func func = reinterpret_cast<Func>(vtable[0x68 / 8]);
        func(self, 0x80000000U);
    }
}
}   // namespace f4m_140372df0

// @f4 0x140372e30
namespace f4m_140372e30 {
struct OwnerData
{
    uint8_t unk000[0x134];
    uint8_t unk134;
};

struct TrackedEntry
{
    uint8_t unk00[0x28];
    OwnerData* owner;
    uint8_t unk30[2];
    uint8_t flags;
    uint8_t unk33[5];
    uint32_t unk38;
    uint8_t unk3C[8];
    uint16_t unk44;
};

struct EntryContext;

extern TrackedEntry* DAT_1459d6470;
extern EntryContext* DAT_1458d0ac0;

uint32_t FUN_140d1db40(EntryContext* context);
bool FUN_1403bc4e0(uint32_t key, uint32_t value, uint8_t ownerValue);

bool FUN_140372e30(TrackedEntry* entry)
{
    if (entry != DAT_1459d6470)
    {
        if (entry->flags & 1)
            return false;
        if (entry->unk44 != 0)
        {
            uint32_t ownerValue = entry->owner ? entry->owner->unk134 : 0;
            uint32_t value = entry->unk38;
            return FUN_1403bc4e0(FUN_140d1db40(DAT_1458d0ac0), value, static_cast<uint8_t>(ownerValue));
        }
    }
    return true;
}
}   // namespace f4m_140372e30

// @f4 0x140372ed0
namespace f4m_140372ed0 {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;

    void SaveDataEndian(const void* apData, uint32_t auiBytes, uint32_t auiCount, uint32_t auiOffset);

    template <typename T>
    void SaveData(T aValue)
    {
        uint32_t uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiSize)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiBytes)
    {
        if (auiBytes == 1)
            SaveData(*reinterpret_cast<const uint8_t*>(apData));
        else
            SaveDataEndian(apData, auiBytes, 1, 0);
    }

protected:
    void ExpandBuffer(uint32_t auiMinSize);
};

class TESForm;

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t unk18[3];
    uint8_t changeFlagsBytes[4];
    uint8_t unk1F[9];
    TESForm* pForm;

    uint32_t GetChangeFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(changeFlagsBytes);
    }

    bool HasFlagBit1() const { return ((GetChangeFlags() >> 1) & 1) != 0; }
};

class TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t unk08[0x18];
};

struct ENCOUNTER_ZONE_DATA
{
    uint8_t unk00[0x12];
    uint8_t cFlags;
    uint8_t unk13[5];
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t uiDetachTime;
    uint32_t uiAttachTime;
    uint32_t uiResetTime;
    uint16_t usZoneLevel;
    uint16_t usPad0E;
};

class BGSEncounterZone : public TESForm
{
public:
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140372ed0
void BGSEncounterZone::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);

    uint8_t ctempFlags;
    if (apSaveGameBuffer->HasFlagBit1())
    {
        ctempFlags = Data.cFlags & 1;
        apSaveGameBuffer->SaveData(&ctempFlags, sizeof(ctempFlags));
    }

    if (apSaveGameBuffer->GetChangeFlags() & 0x80000000)
    {
        apSaveGameBuffer->SaveDataEndian(&GameData, sizeof(GameData), 1, 0);
    }
}
}   // namespace f4m_140372ed0

// @f4 0x140372f70
namespace f4m_140372f70 {
// Loads an encounter zone from a save game: the form's own data; then, when changed, the zone flags (read and
// dropped) and the zone's game data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the change flags after CommonLibF4 TESForms.h (CHANGE_TYPE), the
// game data after CommonLibF4 TESForms.h.
class BGSLoadFormBuffer
{
public:
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);   // reads data from the save game

    bool IsChangeBitSet(uint32_t bit) const { return ((changeFlags >> bit) & 1) != 0; }

    unsigned char unknown000[0x40];
    uint32_t changeFlags;   // the form's change flags in this save
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152a90(BGSLoadFormBuffer* buffer);   // TESForm::LoadGame (src: CommonLibF4 TESForms.h, slot 0x12)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    enum
    {
        kEncounterZoneFlags = 1u << 1,
        kEncounterZoneGameData = 1u << 31
    };

    void FUN_140372f70(BGSLoadFormBuffer* buffer);   // LoadGame (src: CommonLibF4 TESForms.h, slot 0x12)

    unsigned char unknown020[0x18];
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::FUN_140372f70(BGSLoadFormBuffer* buffer)
{
    TESForm::FUN_140152a90(buffer);
    if (buffer->IsChangeBitSet(1))   // kEncounterZoneFlags
    {
        uint8_t zoneFlags = 0;
        buffer->FUN_140d06e20(&zoneFlags, sizeof(zoneFlags), 1);
    }
    if (buffer->changeFlags & kEncounterZoneGameData)
        buffer->FUN_140d06e20(&gameData, sizeof(gameData), 1);
}
}   // namespace f4m_140372f70

// @f4 0x140372fe0
namespace f4m_140372fe0 {
// Reverts the form: the base form's revert; when the game-data change is among the changes reverted, the game
// data goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the change type and the game data after CommonLibF4 TESForms.h.
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x44];
    uint32_t revertedChangeFlags;   // the change flags this revert undoes
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152bb0(BGSLoadFormBuffer* buffer);   // TESForm::Revert (src: CommonLibF4 TESForms.h, slot 0x15)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    enum
    {
        kEncounterZoneGameData = 1u << 31   // CHANGE_TYPE
    };

    void FUN_140372fe0(BGSLoadFormBuffer* buffer);   // Revert (src: CommonLibF4 TESForms.h, slot 0x15)

    unsigned char unknown020[0x18];
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::FUN_140372fe0(BGSLoadFormBuffer* buffer)
{
    TESForm::FUN_140152bb0(buffer);
    if (buffer->revertedChangeFlags & kEncounterZoneGameData)
        memset(&gameData, 0, sizeof(gameData));
}
}   // namespace f4m_140372fe0
