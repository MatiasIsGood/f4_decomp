// src/f4staging/f4blk_1405a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <stddef.h>

// @f4 0x1405a4050
namespace f4m_1405a4050 {
class TESForm;
class TESEyes;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESEyes, 16>::~ConcreteFormFactory()
{
    FUN_140151c30(16);
    FUN_140151af0(this);
}
}   // namespace f4m_1405a4050

// @f4 0x1405a40c0
namespace f4m_1405a40c0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8a38[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESEyes; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESEyes(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8a38;
    FUN_140151c30(16);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a40c0

// @f4 0x1405a4130
namespace f4m_1405a4130 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8a38[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESEyes; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESEyes(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8a38;
    FUN_140151c30(16);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a4130

// @f4 0x1405a41a0
namespace f4m_1405a41a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// TESEyes (src: RTTI)
struct TESEyes {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESTexture;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7TESEyes@@6B@
extern const void* const DAT_142cb8728[];
// src: RTTI vtable ??_7TESEyes@@6BTESFullName@@@
extern const void* const DAT_142cb8988[];
// src: RTTI vtable ??_7TESEyes@@6BTESTexture@@@
extern const void* const DAT_142cb89d8[];
void FUN_1401690c0(void* object);
void FUN_141b427e0(void* object);
void FUN_140152030(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESEyes vtable)
TESEyes* TESEyes_ScalarDeletingDestructor(TESEyes* object, uint32_t flags)
{
    object->vtable = DAT_142cb8728;
    object->vtableTESFullName = DAT_142cb8988;
    object->vtableTESTexture = DAT_142cb89d8;
    FUN_1401690c0(&object->vtableTESTexture);
    FUN_141b427e0(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    FUN_140152030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a41a0

// @f4 0x1405a4240
namespace f4m_1405a4240 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1405a3c00(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1405a4240()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 72, 0, 0);
    if (result != 0) {
        FUN_1405a3c00(result);
    }
}
}   // namespace f4m_1405a4240

// @f4 0x1405a4290
namespace f4m_1405a4290 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESEyes;

const ENUM_FORM_ID kEYES = static_cast<ENUM_FORM_ID>(0x10);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESEyes, kEYES>*)
{
    return kEYES;
}
}   // namespace f4m_1405a4290

// @f4 0x1405a42a0
namespace f4m_1405a42a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a42a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a42a0

// @f4 0x1405a42b0
namespace f4m_1405a42b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESEyes;

const OBJECT_CATEGORY_TYPE kTESEyesObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESEyes, static_cast<ENUM_FORM_ID>(0x10),
    static_cast<OBJECT_TYPE>(51), kTESEyesObjectCategory> TESEyesObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESEyesObjectFactory*)
{
    return kTESEyesObjectCategory;
}
}   // namespace f4m_1405a42b0

// @f4 0x1405a42c0
namespace f4m_1405a42c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a42c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a42c0

// @f4 0x1405a42d0
namespace f4m_1405a42d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESEyes;

const OBJECT_TYPE kTESEyesObjectType = static_cast<OBJECT_TYPE>(51);
typedef ConcreteObjectFormFactory<
    TESEyes, static_cast<ENUM_FORM_ID>(0x10),
    kTESEyesObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESEyesObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESEyesObjectFactory*)
{
    return kTESEyesObjectType;
}
}   // namespace f4m_1405a42d0

// @f4 0x1405a42e0
namespace f4m_1405a42e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1405a42e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1405a42e0

// @f4 0x1405a4300
namespace f4m_1405a4300 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1405a4300(void **item);
};

bool HolderStub::FUN_1405a4300(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1405a4300

// @f4 0x1405a4340
namespace f4m_1405a4340 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1405a4340(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1405a4340

// @f4 0x1405a4350
namespace f4m_1405a4350 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405a4350(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a4350

// @f4 0x1405a43a0
namespace f4m_1405a43a0 {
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

bool FUN_1405a43a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a43a0

// @f4 0x1405a4410
namespace f4m_1405a4410 {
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

int FUN_1405a4410(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1405a4410

// @f4 0x1405a4470
namespace f4m_1405a4470 {
struct Arg;

// Receives the argument and reports whether it was accepted.
struct Handler {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool Process(Arg* arg);
};

// Holds a running flag and the handler that updates it.
struct Owner {
    bool* flag;        // +0x00
    Handler* handler;  // +0x08
};

int FUN_1405a4470(Owner* self, void* unused, Arg* arg)
{
    if (arg) {
        *self->flag &= self->handler->Process(arg);
    }
    return 1;
}
}   // namespace f4m_1405a4470

// @f4 0x1405a44b0
namespace f4m_1405a44b0 {
struct ByteStream_1405a44b0
{
    char pad00[0x10];
    const uint8_t* cursor;      // 0x10
};

struct Value_1405a44b0
{
    uint64_t value;             // 0x00
    uint8_t flag;               // 0x08
};

void FUN_1405a44b0(Value_1405a44b0* out, ByteStream_1405a44b0* stream)
{
    union { uint32_t whole; uint8_t b[4]; } u;
    u.whole = 0;
    u.b[0] = *stream->cursor++;
    u.b[1] = *stream->cursor++;
    u.b[2] = *stream->cursor++;
    u.b[3] = *stream->cursor++;
    out->flag = *stream->cursor++;
    out->value = u.whole;
}
}   // namespace f4m_1405a44b0

// @f4 0x1405a45b0
namespace f4m_1405a45b0 {
// TESFaction (src: RTTI)
struct TESFaction {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESReactionForm;
    char unknown38[0xa8];
    char membere0[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7TESFaction@@6B@
extern const void* const DAT_142cb8bf8[];
// src: RTTI vtable ??_7TESFaction@@6BTESFullName@@@
extern const void* const DAT_142cb8e58[];
// src: RTTI vtable ??_7TESFaction@@6BTESReactionForm@@@
extern const void* const DAT_142cb8ea8[];
void FUN_140152030(void* object);
void FUN_140165280(void* object);
void FUN_1405a4700(void* object);
void FUN_1405a70d0(void* object);
void FUN_141b427e0(void* object);

// src: RTTI (destructor of TESFaction; the scalar deleting destructor in vtable slot 0 calls it)
void TESFaction_Destructor(TESFaction* object)
{
    object->vtable = DAT_142cb8bf8;
    object->vtableTESFullName = DAT_142cb8e58;
    object->vtableTESReactionForm = DAT_142cb8ea8;
    FUN_1405a4700(object);
    FUN_1405a70d0(object->membere0);
    FUN_140165280(&object->vtableTESReactionForm);
    FUN_141b427e0(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    FUN_140152030(object);
}
}   // namespace f4m_1405a45b0

// @f4 0x1405a4630
namespace f4m_1405a4630 {
extern float DAT_142c4b1f4;

struct FACTION_DATA {
    uint32_t flags;
    uint32_t pad04;
};

struct FACTION_CRIME_DATA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    bool bArrest;
    bool bAttackOnSight;
    uint16_t unk32;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
};

struct FACTION_VENDOR_DATA {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
};

struct AITimeStamp {
    void Set(const float& val) {
        memcpy(&fTime, &val, sizeof(fTime));
    }
    float fTime;
};

class TESForm {
public:
    virtual ~TESForm() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load() { return false; }
    virtual bool LoadPartial() { return false; }
    virtual bool LoadEdit() { return false; }
    virtual TESForm* CreateDuplicateForm() { return 0; }
    virtual void vf7() {}

    uint8_t pad08[0x18];
};

class TESFullName {
public:
    virtual ~TESFullName() {}
    uint64_t pad08;
};

class TESReactionForm {
public:
    virtual ~TESReactionForm() {}
    uint64_t pad08[3];
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    virtual void InitializeData();

    void* pCrimeGoldMap;                 // 0x50
    FACTION_DATA data;                   // 0x58
    FACTION_CRIME_DATA CrimeData;        // 0x60
    FACTION_VENDOR_DATA VendorData;      // 0xa8
    BSSimpleList<void*> m_rankDataList;  // 0xe0
    int iMajorCrime;                     // 0xf0
    int iMinorCrime;                     // 0xf4
    AITimeStamp fResistArrestTimeStamp;  // 0xf8
    float fPCEnemyFlagTimeStamp;         // 0xfc
};

// src: PC_PDB_2019 0x1405a4630
void TESFaction::InitializeData()
{
    float initTime = DAT_142c4b1f4;
    iMajorCrime = 0;
    iMinorCrime = 0;
    memset(&data, 0, 4);
    memset(&CrimeData, 0, sizeof(CrimeData));
    CrimeData.bArrest = true;
    CrimeData.bAttackOnSight = true;
    memset(&VendorData, 0, sizeof(VendorData));
    VendorData.unk08 = 1;
    VendorData.unk02 = 0x18;
    VendorData.unk0a = 1;
    pCrimeGoldMap = 0;
    fPCEnemyFlagTimeStamp = 3.402823466e+38F;
    VendorData.unk30 = 0xffffffff;
    fResistArrestTimeStamp.Set(initTime);
}
}   // namespace f4m_1405a4630

// @f4 0x1405a4700
namespace f4m_1405a4700 {
struct Object;
class Type1_b8;
struct Type2_50;

struct Object
{
	char pad00[0x50];
	Type2_50* p50;
	char pad58[0x60];
	Type1_b8* pb8;
	unsigned __int64 uc0;
};

class Type1_b8
{

public:
	virtual void V0(unsigned int);
};

struct Member8_Type2_50
{
	char data[0x8];
};

struct Type2_50
{
	char pad00[0x8];
	Member8_Type2_50 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1405a61f0();
void FUN_14072aa20(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_1405a71b0(void*);

void FUN_1405a4700(Object* apThis)
{
	FUN_1405a61f0();
	Type1_b8* v0 = apThis->pb8;
	if (v0)
	{
	v0->V0(1);
	}
	unsigned __int64 v1 = apThis->uc0;
	if (v1)
	{
	FUN_14072aa20(v1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	Type2_50* v2 = apThis->p50;
	if (v2)
	{
	FUN_1405a71b0(&v2->k8);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v2, false);
	}
}
}   // namespace f4m_1405a4700

// @f4 0x1405a47c0
namespace f4m_1405a47c0 {
// src: RTTI (TESFaction). Loads a faction record from the plugin file:
// reads every chunk (ranks, reactions, crime and vendor data).

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* AllocateDefaultAlignedBytes(uint64_t size);

struct ListNode
{
    void*     item;
    ListNode* next;
};

struct FactionRank
{
    uint64_t maleTitle;          // +0x00
    uint64_t femaleTitle;        // +0x08
    uint64_t insignia;           // +0x10
    uint64_t unk18;
};

struct VendorLocation
{
    uint64_t data[2];
};

class FactionFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class FactionFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class FactionReactions
{
public:
    virtual void Unk00();
    ListNode reactions;          // +0x38
    uint64_t unk48[2];
};

class TESFaction : public FactionFormPart, public FactionFullName, public FactionReactions
{
public:
    bool FUN_1405a47c0(TESFile* file);

    int32_t  data;               // +0x58
    uint32_t unk5c;
    uint64_t jailMarker;         // +0x60
    uint64_t waitMarker;         // +0x68
    uint64_t stolenGoods;        // +0x70
    uint64_t playerInventory;    // +0x78
    uint64_t crimeGroup;         // +0x80
    uint64_t jailOutfit;         // +0x88
    uint8_t  crimeValues[0x14];  // +0x90
    uint32_t unka4;
    uint8_t  vendorValues[0x0c]; // +0xa8
    uint32_t unkb4;
    void*    vendorLocation;     // +0xb8
    void*    vendorConditions;   // +0xc0
    uint64_t vendorList;         // +0xc8
    uint64_t vendorChest;        // +0xd0
    uint64_t unkd8;
    ListNode ranks;              // +0xe0
};

void    FUN_140154520(TESFaction* form, TESFile* file);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_1401523a0(TESFaction* form, TESFile* file, void* buffer, uint32_t size);
void*   FUN_14072aa00(void* conditions);
void    FUN_14072ab20(void* conditions, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140154230(TESFaction* form, TESFile* file);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void*   FUN_140726520(void* location, VendorLocation* data);
void    FUN_140159870(FactionFullName* fullName, TESFile* file);
void    FUN_1401b30b0(void* text, TESFile* file);
void    FUN_140131a50(TESFile* file, char* buffer);
void    FUN_1400b6840(void* insignia, const char* text);
void    FUN_1401b2cf0(void* text);
void    FUN_140169080(void* insignia);
void    FUN_1405a6ad0(TESFile* file, void* reaction);
void    FUN_1401544d0(TESFaction* form, TESFile* file);

bool TESFaction::FUN_1405a47c0(TESFile* file)
{
    FactionRank* rank = 0;
    FUN_140154520(this, file);
    do {
        switch (FUN_1401316e0(file)) {
        case 'CNEV':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                vendorChest = value;
            }
            break;
        case 'AVRC':
            FUN_1401317f0(file, crimeValues, 0x14);
            break;
        case 'ATAD':
            if (file->version < 9) {
                char value;
                FUN_1401523a0(this, file, &value, 1);
                data = value;
            } else {
                FUN_1401523a0(this, file, &data, 4);
            }
            break;
        case 'CTIC':
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* conditions = DAT_1438cc980.Allocate(8, 0, false);
                if (conditions)
                    conditions = FUN_14072aa00(conditions);
                else
                    conditions = 0;
                vendorConditions = conditions;
                FUN_14072ab20(conditions, file);
            }
            break;
        case 'DAMV':
            FUN_140154230(this, file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 'DVLP':
            {
                VendorLocation location;
                memset(&location, 0, 0x10);
                FUN_1401317f0(file, &location, 0x10);
                void* p = AllocateDefaultAlignedBytes(0x20);
                if (p)
                    p = FUN_140726520(p, &location);
                else
                    p = 0;
                vendorLocation = p;
            }
            break;
        case 'DNEV':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                vendorList = value;
            }
            break;
        case 'LIAJ':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                jailMarker = value;
            }
            break;
        case 'LLUF':
            FUN_140159870(static_cast<FactionFullName*>(this), file);
            break;
        case 'LOTS':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                stolenGoods = value;
            }
            break;
        case 'MANF':
            if (rank)
                FUN_1401b30b0(&rank->femaleTitle, file);
            break;
        case 'MANI':
            if (rank) {
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_140131a50(file, text);
                FUN_1400b6840(&rank->insignia, text);
                FUN_141b0ed40(&buffer);
            }
            break;
        case 'MANM':
            if (rank)
                FUN_1401b30b0(&rank->maleTitle, file);
            break;
        case 'MANR':
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            rank = (FactionRank*)DAT_1438cc980.Allocate(0x20, 0, false);
            if (rank) {
                FUN_1401b2cf0(&rank->maleTitle);
                FUN_1401b2cf0(&rank->femaleTitle);
                FUN_140169080(&rank->insignia);
                {
                    ListNode* tail = &ranks;
                    while (tail->next)
                        tail = tail->next;
                    if (tail->item) {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x10, 0, false);
                        if (node) {
                            node->item = rank;
                            node->next = 0;
                        } else {
                            node = 0;
                        }
                        tail->next = node;
                    } else {
                        tail->item = rank;
                    }
                }
            } else {
                rank = 0;
            }
            break;
        case 'MANX':
            {
                ContextSave context(0x62);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* reaction = DAT_1438cc980.Allocate(0x10, 0, false);
                FUN_1405a6ad0(file, reaction);
                if (reaction)
                    {
                    ListNode* tail = &reactions;
                    while (tail->next)
                        tail = tail->next;
                    if (tail->item) {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x10, 0, false);
                        if (node) {
                            node->item = reaction;
                            node->next = 0;
                        } else {
                            node = 0;
                        }
                        tail->next = node;
                    } else {
                        tail->item = reaction;
                    }
                }
                context.Restore();
            }
            break;
        case 'NCLP':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                playerInventory = value;
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PCTS':
            FUN_1401544d0(this, file);
            break;
        case 'RGRC':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                crimeGroup = value;
            }
            break;
        case 'TIAW':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                waitMarker = value;
            }
            break;
        case 'TUOJ':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                jailOutfit = value;
            }
            break;
        case 'VNEV':
            FUN_1401317f0(file, vendorValues, 0x0c);
            break;
        }
    } while (FUN_140131730(file));
    return true;
}
}   // namespace f4m_1405a47c0

// @f4 0x1405a4f10
namespace f4m_1405a4f10 {
// src: executable RTTI descriptors for TESForm, TESObjectREFR, BGSListForm, BGSOutfit.
class TESForm{public:virtual ~TESForm();unsigned p8,pc,flags,p14;void* FUN_140153690(int);void FUN_140153d70(bool);bool IsDeleted()const{return (flags>>3)&1;}};
class BGSListForm:public TESForm{};class BGSOutfit:public TESForm{};
TESForm* FUN_140152c90(unsigned);void FUN_1401549f0(unsigned&,void*);
extern unsigned short DAT_14372add0,DAT_14372adb8,DAT_14372ae18,DAT_14372ae00,DAT_14372ae48;extern float DAT_14372ade8;
struct Object;struct Location{void FUN_140726d10(Object*);};struct Condition{void FUN_14072aae0(Object*);};
struct Object:TESForm{char fields18[0x40];unsigned factionFlags;TESObjectREFR* jail;TESObjectREFR* wait;TESObjectREFR* stolen;TESObjectREFR* inventory;BGSListForm* group;BGSOutfit* outfit;char arrest,attack;unsigned short murder,assault,trespass,pickpocket;float steal;unsigned short escape,pada2;char fieldsa4[0x14];Location* location;Condition* condition;BGSListForm* vendor;TESObjectREFR* merchant;bool DefaultCrime()const{return (factionFlags>>12)&1;}void FUN_1405a4f10();};
void Object::FUN_1405a4f10(){if(IsDeleted())return;unsigned id;
id=(unsigned)(size_t)jail;if(id){FUN_1401549f0(id,FUN_140153690(-1));jail=dynamic_cast<TESObjectREFR*>(FUN_140152c90(id));}
id=(unsigned)(size_t)wait;if(id){FUN_1401549f0(id,FUN_140153690(-1));wait=dynamic_cast<TESObjectREFR*>(FUN_140152c90(id));}
id=(unsigned)(size_t)stolen;if(id){FUN_1401549f0(id,FUN_140153690(-1));stolen=dynamic_cast<TESObjectREFR*>(FUN_140152c90(id));}
id=(unsigned)(size_t)inventory;if(id){FUN_1401549f0(id,FUN_140153690(-1));inventory=dynamic_cast<TESObjectREFR*>(FUN_140152c90(id));}
id=(unsigned)(size_t)group;if(id){FUN_1401549f0(id,FUN_140153690(-1));group=dynamic_cast<BGSListForm*>(FUN_140152c90(id));}
if(outfit){id=(unsigned)(size_t)outfit;if(id){FUN_1401549f0(id,FUN_140153690(-1));outfit=dynamic_cast<BGSOutfit*>(FUN_140152c90(id));}
}
if(DefaultCrime()){murder=DAT_14372add0;assault=DAT_14372adb8;steal=DAT_14372ade8;trespass=DAT_14372ae18;pickpocket=DAT_14372ae00;escape=DAT_14372ae48;}
if(location)location->FUN_140726d10(this);if(condition)condition->FUN_14072aae0(this);
if(vendor){id=(unsigned)(size_t)vendor;if(id){FUN_1401549f0(id,FUN_140153690(-1));vendor=dynamic_cast<BGSListForm*>(FUN_140152c90(id));}}
if(merchant){id=(unsigned)(size_t)merchant;if(id){FUN_1401549f0(id,FUN_140153690(-1));merchant=dynamic_cast<TESObjectREFR*>(FUN_140152c90(id));}}
FUN_140153d70(true);}
}   // namespace f4m_1405a4f10
