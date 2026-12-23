// src/f4staging/f4blk_140330000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140331110
namespace f4m_140331110 {
extern "C" void FUN_140155450(void* p);

struct VT140331110 {
    void* s0; void* s1; void (*s2)(void* self); void* s3;
    void* s4; void (*s5)(void* self); void* s6; void* s7;
    void (*s8)(void* self); void* s9; void* s10;
    void (*s11)(void* self);
};

struct Self140331110 {
    VT140331110* vt;
    void* f08; void* f10; void* f18; void* f20; void* f28;
    void* f30; void* f38;
};

void FUN_140331110(Self140331110* self)
{
    self->vt->s5(self);
    self->vt->s8(self);
    self->vt->s11(self);
    self->vt->s2(self);
    FUN_140155450(&self->f30);
    FUN_140155450(&self->f38);
}
}   // namespace f4m_140331110

// @f4 0x140331160
namespace f4m_140331160 {
// The stream the serialized bytes are read from.  src: reasoned name
struct Stream
{
    uint8_t  pad000[0x2b0];
    uint16_t field2b0;   // +0x2b0
};

// The object receiving the eight bytes.  The first four are shared with other
// threads and are read through volatile accesses.  src: reasoned name
struct Object
{
    uint8_t pad000[0x50];
    uint8_t field50;   // +0x50
    uint8_t field51;   // +0x51
    uint8_t field52;   // +0x52
    uint8_t field53;   // +0x53
    volatile uint8_t field54;   // +0x54
    volatile uint8_t field55;   // +0x55
    volatile uint8_t field56;   // +0x56
    volatile uint8_t field57;   // +0x57
};

// The local read buffer, its cursor and a trailing word.  src: reasoned name
struct Reader
{
    uint8_t  buffer[0x58];   // +0x00
    uint8_t* cursor;         // +0x58
    uint16_t field;          // +0x60
};

extern "C" void FUN_1401317f0(Stream* stream, uint8_t* buffer, uint32_t size);

// Reads the serialized bytes into the object.  src: reasoned name
void FUN_140331160(Object* self, Stream* stream)
{
    Reader reader;
    reader.field = 0;
    reader.cursor = reader.buffer;
    FUN_1401317f0(stream, reader.buffer, 0x58);

    self->field54 = *reader.cursor++;
    self->field55 = *reader.cursor++;
    self->field56 = *reader.cursor++;
    self->field57 = *reader.cursor++;

    if (stream->field2b0 >= 0x63)
    {
        self->field50 = *reader.cursor++;
        self->field51 = *reader.cursor++;
        self->field52 = *reader.cursor++;
        self->field53 = *reader.cursor++;
    }
}
}   // namespace f4m_140331160

// @f4 0x140331230
namespace f4m_140331230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_140331230(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140331230

// @f4 0x140331240
namespace f4m_140331240 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* FUN_140140f00(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140331240_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_140331240(FUN_140331240_Struct* self)
{
    void** vtbl = reinterpret_cast<void**>(self->vtable);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[2]);
    func(self);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    if (mem != nullptr) {
        self->unk28 = FUN_140140f00(mem);
    } else {
        self->unk28 = nullptr;
    }
}
}   // namespace f4m_140331240

// @f4 0x1403312b0
namespace f4m_1403312b0 {
struct RefObject_1403312b0 {
    virtual void unk00(int flags) = 0;
};

struct Container_1403312b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RefObject_1403312b0* ref;
};

void FUN_1403312b0(Container_1403312b0* container) {
    if (container->ref)
        container->ref->unk00(1);
    container->ref = 0;
}
}   // namespace f4m_1403312b0

// @f4 0x1403312e0
namespace f4m_1403312e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1403312e0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1403312e0

// @f4 0x1403312f0
namespace f4m_1403312f0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* FUN_140138df0(void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1403312f0 {
    void* vtable;
    uint8_t unk08[0x18];
    void* ptr20;
};

extern "C" void FUN_1403312f0(Cls_1403312f0* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*Fn28)(Cls_1403312f0*);
    reinterpret_cast<Fn28>(vtbl[5])(self);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
    if (mem != nullptr) {
        self->ptr20 = FUN_140138df0(mem);
    } else {
        self->ptr20 = nullptr;
    }
}
}   // namespace f4m_1403312f0

// @f4 0x140331360
namespace f4m_140331360 {
class ArmorInstanceExtra {
public:
  virtual ~ArmorInstanceExtra();
};
// src: RTTI for TESObjectARMO::InstanceData, reasoned owned extra-data cleanup.
void ClearArmorInstanceExtra(void *instance) {
  ArmorInstanceExtra **extra = reinterpret_cast<ArmorInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x20);
  if (*extra)
    delete *extra;
  *extra = 0;
}
}   // namespace f4m_140331360

// @f4 0x140331390
namespace f4m_140331390 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140331390(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140331390

// @f4 0x1403313a0
namespace f4m_1403313a0 {
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct FUN_1403313a0_Struct {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_1403313a0(FUN_1403313a0_Struct* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[8]);
    func(self);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
    if (mem != nullptr) {
        FUN_141b10fd0(mem);
        FUN_141b10d00(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk10 = mem;
    } else {
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1403313a0

// @f4 0x140331430
namespace f4m_140331430 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140331430_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct FUN_140331430_Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t unk10;
};

extern "C" void FUN_140331430(FUN_140331430_Struct* self)
{
    FUN_140331430_Alloc* alloc = reinterpret_cast<FUN_140331430_Alloc*>(self->unk10);
    if (alloc != nullptr) {
        if (alloc->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(alloc));
            alloc->unk10 = 0;
        }
        FUN_141b10fc0(reinterpret_cast<uint8_t*>(alloc) + 0x10);
        FUN_141b11250(alloc);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, alloc, false);
        self->unk10 = nullptr;
    } else {
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_140331430

// @f4 0x1403314d0
namespace f4m_1403314d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1403314d0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1403314d0

// @f4 0x1403314e0
namespace f4m_1403314e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1403314e0 {
    void* vtable;
    uint8_t unk08[0x10];
    void* ptr18;
};

extern "C" void FUN_1403314e0(Cls_1403314e0* self)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls_1403314e0*);
    reinterpret_cast<Fn>(vt[0x58 / 8])(self);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
    if (mem != nullptr) {
        FUN_141b10fd0(mem);
        FUN_141b10d00(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->ptr18 = mem;
    } else {
        self->ptr18 = nullptr;
    }
}
}   // namespace f4m_1403314e0

// @f4 0x140331570
namespace f4m_140331570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

struct Holder {
    uint8_t pad0[0x18];
    BSTPointerArray* array;
};

void FUN_140331570(Holder* obj)
{
    BSTPointerArray* arr = obj->array;
    if (arr != nullptr)
    {
        if (arr->data != nullptr)
        {
            arr->Deallocate();
            arr->size = 0;
        }
        FUN_141b10fc0((uint8_t*)arr + 0x10);
        FUN_141b11250(arr);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arr, 0);
        obj->array = nullptr;
    }
    else
    {
        obj->array = nullptr;
    }
}
}   // namespace f4m_140331570

// @f4 0x140331610
namespace f4m_140331610 {
// Owner of a float at 0x40; the class is not identified yet.
class Unknown140331610 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    float unk40;

    float FUN_140331610() const;
};

// Returns the float stored at 0x40.
float Unknown140331610::FUN_140331610() const
{
    return unk40;
}
}   // namespace f4m_140331610

// @f4 0x140331620
namespace f4m_140331620 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140331620 {
    uint8_t unknown0[72];
    int value;
};

// Reads the value through argument 1.
int FUN_140331620(Owner_140331620* p) { return p->value; }
}   // namespace f4m_140331620

// @f4 0x140331630
namespace f4m_140331630 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140331630 {
    uint8_t unknown0[76];
    int value;
};

// Reads the value through argument 1.
int FUN_140331630(Owner_140331630* p) { return p->value; }
}   // namespace f4m_140331630

// @f4 0x140331640
namespace f4m_140331640 {
// Owner of a float at 0x44; the class is not identified yet.
class Unknown140331640 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    float unk44;

    float FUN_140331640() const;
};

// Returns the float stored at 0x44.
float Unknown140331640::FUN_140331640() const
{
    return unk44;
}
}   // namespace f4m_140331640

// @f4 0x140331650
namespace f4m_140331650 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class TESObjectARMO {
public:
    struct InstanceData : public TBO_InstanceData {
        void* pEnchantments;
        void* pMaterialSwaps;
        void* pBlockMaterial;
        void* pKeywords;
        void* pDamageTypes;
        void* pActorValues;
        float fWeight;
        float fMaxHealth;
        uint32_t uiValue;
        uint32_t uiHealth;
        uint32_t uiArmorRating;
        uint32_t uiColorRemappingIndex;

        InstanceData()
            : pEnchantments(0)
            , pMaterialSwaps(0)
            , pBlockMaterial(0)
            , pKeywords(0)
            , pDamageTypes(0)
            , pActorValues(0)
            , fWeight(0.0f)
            , fMaxHealth(3.402823466e+38f)
            , uiValue(0)
            , uiHealth(0)
            , uiArmorRating(0)
            , uiColorRemappingIndex(0)
        {}

        const InstanceData& operator=(const InstanceData& arRhs);

        static void* operator new(size_t aSize) {
            return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
        }
    };

    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    uint8_t pad008[0x248];
    InstanceData data;
};

// src: PC_PDB_2019 0x140331650
TBO_InstanceData* TESObjectARMO::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const {
    InstanceData* pNewData = new InstanceData();
    if (apCopyFrom) {
        *pNewData = *static_cast<const InstanceData*>(apCopyFrom);
    } else {
        *pNewData = data;
    }
    return pNewData;
}
}   // namespace f4m_140331650

// @f4 0x140331950
namespace f4m_140331950 {
// TESObjectARMO::~TESObjectARMO  // src: PDB 1.10.155
// Restores each base subobject's vftable, releases owned arrays, then destroys the bases in reverse order.

extern void FUN_140046df0(void* self);   // BGSAttachParentArray::~BGSAttachParentArray
extern void FUN_1401389f0(void* self);   // BGSBipedObjectForm::~BGSBipedObjectForm
extern void FUN_140139580(void* self);   // BGSDestructibleObjectForm::~BGSDestructibleObjectForm
extern void FUN_140140f30(void* self);   // BGSKeywordForm::~BGSKeywordForm
extern void FUN_140146e10(void* self);   // BGSPickupPutdownSounds::~BGSPickupPutdownSounds
extern void FUN_14014d570(void* self);   // TESBipedModelForm::~TESBipedModelForm
extern void FUN_140155450(void* self);   // BGSTypedFormValuePair::Clear
extern void FUN_140324160(void* self);   // TBO_InstanceData::~TBO_InstanceData
extern void FUN_140324400(void* self);   // TESBoundObject::~TESBoundObject
extern void FUN_140331c10(void* self);   // TESObjectARMO::ClearData
extern void FUN_141b10fc0(void* self);   // BSTArrayBase::~BSTArrayBase
extern void FUN_141b11250(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern void FUN_141b427e0(void* self);   // BSFixedStringCS::~BSFixedStringCS

extern const unsigned __int64 DAT_142c7b7b0; // InstanceData::DeleteBlockBashData
extern const unsigned char DAT_142c7b788[];  // InstanceData vftable
extern const unsigned char DAT_142c7b828[];  // TESBoundObject vftable
extern const unsigned char DAT_142c4bf38[];  // BaseFormComponent vftable
extern const unsigned char DAT_142c7bb68[];  // TESFullName vftable
extern const unsigned char DAT_142c7bbb8[];  // TESRaceForm vftable
extern const unsigned char DAT_142c7bc08[];  // TESEnchantableForm vftable
extern const unsigned char DAT_142c7bc58[];  // BGSDestructibleObjectForm vftable
extern const unsigned char DAT_142c7bc98[];  // BGSPickupPutdownSounds vftable
extern const unsigned char DAT_142c7bcd8[];  // TESBipedModelForm vftable
extern const unsigned char DAT_142c7bd18[];  // BGSEquipType vftable
extern const unsigned char DAT_142c7bd68[];  // BGSBipedObjectForm vftable
extern const unsigned char DAT_142c7bdb8[];  // BGSBlockBashData vftable
extern const unsigned char DAT_142c7bdf8[];  // BGSKeywordForm::BaseFormComponent vftable
extern const unsigned char DAT_142c7be40[];  // BGSKeywordForm::IKeywordFormBase vftable
extern const unsigned char DAT_142c7be68[];  // TESDescription vftable
extern const unsigned char DAT_142c7bea8[];  // BGSInstanceNamingRulesForm vftable

struct VftHolder {
    void* vftable;
};

struct BSFixedStringData {
    void* data;
};

struct InstanceData {
    void* vftable;               // 0x00
    char pad008[0x28];           // 0x08
    void* pDamageTypesA;         // 0x30
    void* pActorValuesA;         // 0x38
    char pad040[0x18];           // 0x40
};

struct TESObjectARMO {
    VftHolder boundObject;            // 0x000
    char pad008[0x60];                // 0x008
    VftHolder fullName;               // 0x068
    BSFixedStringData fullNameString; // 0x070
    VftHolder raceForm;               // 0x078
    char pad080[0x8];                 // 0x080
    VftHolder enchantableForm;        // 0x088
    char pad090[0x10];                // 0x090
    VftHolder destructibleForm;       // 0x0a0
    char pad0a8[0x8];                 // 0x0a8
    VftHolder pickupPutdown;          // 0x0b0
    char pad0b8[0x10];                // 0x0b8
    VftHolder bipedModel;             // 0x0c8
    char pad0d0[0x100];               // 0x0d0
    VftHolder equipType;              // 0x1d0
    char pad1d8[0x8];                 // 0x1d8
    VftHolder bipedObject;            // 0x1e0
    char pad1e8[0x8];                 // 0x1e8
    VftHolder blockBash;              // 0x1f0
    char pad1f8[0x10];                // 0x1f8
    VftHolder keywordForm;            // 0x208
    VftHolder keywordBase;            // 0x210
    char pad218[0x10];                // 0x218
    VftHolder description;            // 0x228
    char pad230[0x10];                // 0x230
    VftHolder instanceNaming;         // 0x240
    char pad248[0x8];                 // 0x248
    InstanceData instanceData;        // 0x250
    BSTArrayHeapAllocator modelArray; // 0x2a8
    BSTArrayBase modelArrayBase;      // 0x2b8
    char pad2c0[0x8];                 // 0x2c0
    VftHolder attachParents;          // 0x2c8
};

void FUN_140331950(TESObjectARMO* self)
{
    self->boundObject.vftable = (void*)DAT_142c7b828;
    self->fullName.vftable = (void*)DAT_142c7bb68;
    self->raceForm.vftable = (void*)DAT_142c7bbb8;
    self->enchantableForm.vftable = (void*)DAT_142c7bc08;
    self->destructibleForm.vftable = (void*)DAT_142c7bc58;
    self->pickupPutdown.vftable = (void*)DAT_142c7bc98;
    self->bipedModel.vftable = (void*)DAT_142c7bcd8;
    self->equipType.vftable = (void*)DAT_142c7bd18;
    self->bipedObject.vftable = (void*)DAT_142c7bd68;
    self->blockBash.vftable = (void*)DAT_142c7bdb8;
    self->keywordForm.vftable = (void*)DAT_142c7bdf8;
    self->keywordBase.vftable = (void*)DAT_142c7be40;
    self->description.vftable = (void*)DAT_142c7be68;
    self->instanceNaming.vftable = (void*)DAT_142c7bea8;

    FUN_140331c10(self);
    FUN_140046df0(&self->attachParents);

    if (self->modelArray.data != nullptr) {
        self->modelArray.Deallocate();
        self->modelArrayBase.size = 0;
    }
    FUN_141b10fc0(&self->modelArrayBase);
    FUN_141b11250(&self->modelArray);

    InstanceData* data = &self->instanceData;
    data->vftable = (void*)DAT_142c7b788;
    ((void(*)(InstanceData*))DAT_142c7b7b0)(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[8])(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[11])(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[2])(data);
    FUN_140155450(&data->pDamageTypesA);
    FUN_140155450(&data->pActorValuesA);
    FUN_140324160(data);

    self->instanceNaming.vftable = (void*)DAT_142c4bf38;
    self->description.vftable = (void*)DAT_142c4bf38;
    FUN_140140f30(&self->keywordForm);
    self->blockBash.vftable = (void*)DAT_142c4bf38;
    FUN_1401389f0(&self->bipedObject);
    self->equipType.vftable = (void*)DAT_142c4bf38;
    FUN_14014d570(&self->bipedModel);
    FUN_140146e10(&self->pickupPutdown);
    FUN_140139580(&self->destructibleForm);
    self->enchantableForm.vftable = (void*)DAT_142c4bf38;
    self->raceForm.vftable = (void*)DAT_142c4bf38;
    FUN_141b427e0(&self->fullNameString);
    self->fullName.vftable = (void*)DAT_142c4bf38;

    return FUN_140324400(self);
}
}   // namespace f4m_140331950

// @f4 0x140331b70
namespace f4m_140331b70 {
// src: reasoned name unknown; kept as the placeholder.
// Resets an object's embedded armor instance data to a fresh default one, keeping the object's own reference.

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESObjectARMO
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData()
            : unk10(0), unk18(0), unk20(0), unk28(0), unk30(0), unk38(0), unk40(0), unk44(3.402823466e+38F),
              unk48(0), unk4c(0), unk50(0), unk54(0)
        {
        }
        virtual ~InstanceData();

        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        uint32_t unk40;
        float unk44;
        uint32_t unk48;
        uint32_t unk4c;
        uint32_t unk50;
        uint32_t unk54;
    };
};

struct Owner140331b70
{
    uint8_t unk000[0x98];
    uint16_t unk098;
    uint8_t unk09a[0x250 - 0x9a];
    TESObjectARMO::InstanceData instanceData;
    uint8_t unk2a8[0x2c0 - 0x2a8];
    void* unk2c0;

    void FUN_140331b70();
};

void Owner140331b70::FUN_140331b70()
{
    if (instanceData.refCount)
        _InterlockedDecrement(&instanceData.refCount);
    instanceData.~InstanceData();
    new (&instanceData) TESObjectARMO::InstanceData();
    _InterlockedIncrement(&instanceData.refCount);
    unk2c0 = 0;
    unk098 = 0;
}
}   // namespace f4m_140331b70

// @f4 0x140331c10
namespace f4m_140331c10 {
extern "C" void FUN_140155450(void* self);

struct Cls_140331c10 {
    uint8_t unk00[0x250];
    void* vtable;
    long refCount;
};

extern "C" void FUN_140331c10(Cls_140331c10* self)
{
    void** obj = &self->vtable;
    void** vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[5])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[8])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(obj);
    FUN_140155450(reinterpret_cast<uint8_t*>(obj) + 0x30);
    FUN_140155450(reinterpret_cast<uint8_t*>(obj) + 0x38);
    if (self->refCount != 0) {
        _InterlockedDecrement(&self->refCount);
    }
}
}   // namespace f4m_140331c10
