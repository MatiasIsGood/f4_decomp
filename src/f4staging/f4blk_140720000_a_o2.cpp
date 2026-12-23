// src/f4staging/f4blk_140720000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14072a110
namespace f4m_14072a110 {
class TESObjectREFR;

// src: symbol map (TESForm)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = 0; }
    Handle m_handle;
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    bool LoadFormID(uint32_t& formID);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x14072a110
void PackageTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&eTargType, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> href;
            apLoadGameBuffer->LoadFormID(href);
            iRefHandle = href.m_handle.m_handle;
        }
        break;
    case 1:
    case 3:
    case 7:
        {
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pObject = TESForm::GetFormByNumericID(formID);
        }
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        apLoadGameBuffer->LoadDataEndian(&uiAliasID, 4, 4);
        break;
    }
}
}   // namespace f4m_14072a110

// @f4 0x14072a210
namespace f4m_14072a210 {
// Value supplied when a flagged entry does not carry its own value.
extern int32_t DAT_1438cce04;

struct FlagValue {
    bool useDefault;
    uint8_t reserved[7];
    int32_t value;
};

// Copies the entry's value (or the shared default) into out and returns out.
int32_t* FUN_14072a210(FlagValue* entry, int32_t* out) {
    if (!entry->useDefault) {
        *out = entry->value;
    } else {
        *out = DAT_1438cce04;
    }
    return out;
}
}   // namespace f4m_14072a210

// @f4 0x14072a230
namespace f4m_14072a230 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14072a230(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14072a230

// @f4 0x14072a260
namespace f4m_14072a260 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14072a260(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14072a260

// @f4 0x14072a2a0
namespace f4m_14072a2a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072a2a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072a2a0

// @f4 0x14072a320
namespace f4m_14072a320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072a320(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072a320

// @f4 0x14072a3d0
namespace f4m_14072a3d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14072a3d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072a3d0

// @f4 0x14072a3f0
namespace f4m_14072a3f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14072a3f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072a3f0

// @f4 0x14072a440
namespace f4m_14072a440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072a440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14072a440

// @f4 0x14072a490
namespace f4m_14072a490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072a490(ManagedObject* const& object)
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
}   // namespace f4m_14072a490

// @f4 0x14072a550
namespace f4m_14072a550 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14072a550(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072a550

// @f4 0x14072a590
namespace f4m_14072a590 {
void FUN_1400115b0(void* apArg1);

int FUN_14072a590(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14072a590

// @f4 0x14072a5d0
namespace f4m_14072a5d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14072a5d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072a5d0

// @f4 0x14072a680
namespace f4m_14072a680 {
struct A { uint32_t f0; };
struct B { void* p0; };
extern void* DAT_1458cd0a0;
void FUN_14000eea0(void* ctx, void* p, uint32_t v);
// Forwards the held pointer and value to the global handler when present.
bool FUN_14072a680(A* a, B* b)
{
    void* p = b->p0;
    if (p)
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, p, a->f0);
    return false;
}
}   // namespace f4m_14072a680

// @f4 0x14072a6d0
namespace f4m_14072a6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072a6d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072a6d0

// @f4 0x14072a720
namespace f4m_14072a720 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
    return fields;
}
}   // namespace f4m_14072a720

// @f4 0x14072a770
namespace f4m_14072a770 {
struct SceneRecord_14072a770 {
    void* unk00;      
    void* unk08;      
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
    uint32_t unk60;   
    uint8_t unk64;    
};

SceneRecord_14072a770* FUN_14072a820(SceneRecord_14072a770* record, void* arg);

SceneRecord_14072a770* FUN_14072a770(SceneRecord_14072a770* record, void* first, void* second, void* arg)
{
    SceneRecord_14072a770* self = record;
    self->unk00 = first;
    self->unk08 = second;
    uint64_t* slot = &self->unk10;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    slot[4] = 0;
    self->unk64 = 0;
    slot[5] = 0;
    slot[6] = 0;
    slot[7] = 0;
    slot[8] = 0;
    slot[9] = 0;
    self->unk60 = 0;
    FUN_14072a820(self, arg);
    return self;
}
}   // namespace f4m_14072a770

// @f4 0x14072a7d0
namespace f4m_14072a7d0 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
    return fields;
}
}   // namespace f4m_14072a7d0

// @f4 0x14072a820
namespace f4m_14072a820 {
// Finds the quest that owns a dialogue info, quest, package or scene, and caches it with one of its fields.

struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

struct TESQuest : TESForm
{
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
};

struct TESTopic : TESForm
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESQuest* ownerQuest;
};

struct TESTopicInfo : TESForm
{
    TESTopic* parentTopic;
};

class TESCustomPackageData
{
public:
    void* vtable;
    uint64_t unk08;
};

struct TESPackage : TESForm
{
    // src: PC_PDB_2019 0x14071a080
    TESCustomPackageData* GetCustomPackageData() const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    TESQuest* ownerQuest;
};

struct BGSScene : TESForm
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    TESQuest* parentQuest;
};

struct UnkQuestContext_14072a820
{
    uint64_t unk00;
    uint64_t unk08;
    TESQuest* quest;
    uint64_t questValue;
    uint64_t unk20;
    uint64_t* customData;
};

void FUN_14072a820(UnkQuestContext_14072a820* self, TESForm* form)
{
    if (!form)
        return;

    switch (form->formType)
    {
    case 0x4F:
        self->quest = static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest;
        break;
    case 0x50:
        self->quest = static_cast<TESQuest*>(form);
        break;
    case 0x52:
        {
            TESPackage* package = static_cast<TESPackage*>(form);
            TESCustomPackageData* data = package->GetCustomPackageData();
            self->quest = package->ownerQuest;
            if (data)
                self->customData = &data->unk08;
        }
        break;
    case 0x7E:
        self->quest = static_cast<BGSScene*>(form)->parentQuest;
        break;
    }

    self->questValue = self->quest ? self->quest->unk2C8 : 0;
}
}   // namespace f4m_14072a820

// @f4 0x14072a8d0
namespace f4m_14072a8d0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8And10And18And20And64And28And38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
}
}   // namespace f4m_14072a8d0

// @f4 0x14072a910
namespace f4m_14072a910 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
}
}   // namespace f4m_14072a910

// @f4 0x14072a930
namespace f4m_14072a930 {
struct FUN_14072a930_Struct {
    uint64_t unk00[7];
    void* items[5];
    uint32_t count;
};

extern "C" void FUN_14072a930(FUN_14072a930_Struct* self, void* value)
{
    if (value == nullptr) {
        return;
    }
    uint32_t count = self->count;
    if (count >= 5) {
        return;
    }
    uint8_t found = 0;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (found != 0) {
                return;
            }
            found = (self->items[i] == value) ? 1 : 0;
            ++i;
        } while (i < count);
        if (found != 0) {
            return;
        }
    }
    self->items[count] = value;
    ++self->count;
}
}   // namespace f4m_14072a930

// @f4 0x14072a980
namespace f4m_14072a980 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	unsigned char u64;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	unsigned char u64;
};



Object* FUN_14072a980(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u64 = (unsigned char)apArg1->u64;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->u50 = apArg1->u50;
	apThis->u58 = apArg1->u58;
	apThis->u60 = apArg1->u60;
	return apThis;
}
}   // namespace f4m_14072a980

// @f4 0x14072aa00
namespace f4m_14072aa00 {
void* FUN_14072aa00(void** self) { *self = NULL; return self; }
}   // namespace f4m_14072aa00

// @f4 0x14072aa20
namespace f4m_14072aa20 {
void FUN_14072aec0();

void FUN_14072aa20(void)
{
    FUN_14072aec0();
    return;
}
}   // namespace f4m_14072aa20

// @f4 0x14072aa30
namespace f4m_14072aa30 {
struct RecordReader;
struct MemoryManager;

struct ConditionNode
{
    ConditionNode* next;
    const void* comparison;
    uint32_t function;
    uint32_t runOn;
    uint16_t flags;
    const void* firstArgument;
    const void* secondArgument;
    uint16_t dataFlags;
};

struct ConditionList
{
    ConditionNode* head;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
uint32_t FUN_1401316e0(RecordReader* reader);
ConditionNode* FUN_14072bd10(void* storage);
void FUN_14072bd70(ConditionNode* condition, RecordReader* reader);

void FUN_14072aa30(ConditionList* list, RecordReader* reader)
{
    const uint32_t conditionDataTag = 'ADTC';
    if (reader && FUN_1401316e0(reader) == conditionDataTag)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionNode), 0, false);
        ConditionNode* condition = storage ? FUN_14072bd10(storage) : 0;
        FUN_14072bd70(condition, reader);

        ConditionNode** link = &list->head;
        while (*link)
            link = &(*link)->next;
        *link = condition;
    }
}
}   // namespace f4m_14072aa30

// @f4 0x14072aae0
namespace f4m_14072aae0 {
extern "C" void FUN_14072bf40(void* self, void* arg);

struct Node_14072aae0 {
    Node_14072aae0* next;
};

extern "C" void FUN_14072aae0(Node_14072aae0** head, void* arg)
{
    Node_14072aae0* node = *head;
    while (node != nullptr) {
        FUN_14072bf40(node, arg);
        node = node->next;
    }
}
}   // namespace f4m_14072aae0

// @f4 0x14072ab20
namespace f4m_14072ab20 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct TESFile;

// One condition; conditions form a singly linked list through next.
struct TESConditionItem
{
    TESConditionItem* next;
    uint8_t conditionData[0x30];
};

void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
bool FUN_140131730(TESFile* file);
uint32_t FUN_1401316e0(TESFile* file);
TESConditionItem* FUN_14072bd10(void* memory);
void FUN_14072bd70(TESConditionItem* item, TESFile* file);

// Reads the condition count, then loads every CTDA subrecord (tag read as the little-endian constant) and appends it to the list.
void FUN_14072ab20(TESConditionItem** head, TESFile* file)
{
    uint32_t count = 0;
    FUN_1401317f0(file, &count, 4);
    while (count)
    {
        --count;
        if (!FUN_140131730(file))
            break;
        if (file && FUN_1401316e0(file) == 'ADTC')
        {
            void* memory = GameHeapAlloc(sizeof(TESConditionItem));
            TESConditionItem* item = memory ? FUN_14072bd10(memory) : 0;
            FUN_14072bd70(item, file);
            TESConditionItem** link = head;
            while (*link)
                link = &(*link)->next;
            *link = item;
        }
    }
}
}   // namespace f4m_14072ab20

// @f4 0x14072ac20
namespace f4m_14072ac20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t*,size_t,int,int);

void FUN_14072aec0(void* dest, void* src);
void* FUN_14072bd10(void* memory);
void FUN_14072c080(void* node, void* item, void* arg);

struct Node_14072ac20 {
    Node_14072ac20* next; 
};

void FUN_14072ac20(void** out, Node_14072ac20** source, void* arg)
{
    FUN_14072aec0(out, source);
    if (source && *source)
    {
        Node_14072ac20* item = *source;
        void** slot = out;
        while (item)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
            void* node = memory ? FUN_14072bd10(memory) : 0;
            FUN_14072c080(node, item, arg);
            *slot = node;
            item = item->next;
            slot = (void**)node;
        }
    }
}
}   // namespace f4m_14072ac20

// @f4 0x14072acd0
namespace f4m_14072acd0 {
struct Node
{
    Node* next;
};

extern bool FUN_14072c0d0(Node* object, Node* target);

bool FUN_14072acd0(Node* const& first, Node* const& second)
{
    Node* firstNode = first;
    Node* secondNode = second;
    bool different = false;
    while (secondNode && !different)
    {
        different = !firstNode || FUN_14072c0d0(secondNode, firstNode);
        if (firstNode)
            firstNode = firstNode->next;
        secondNode = secondNode->next;
    }
    return different || firstNode != nullptr;
}
}   // namespace f4m_14072acd0

// @f4 0x14072ad90
namespace f4m_14072ad90 {
struct OwnedObject;

struct ListNode_14072ad90
{
    ListNode_14072ad90* next;   
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14072bd60(ListNode_14072ad90* node);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

void FUN_14072ad90(ListNode_14072ad90* head, ListNode_14072ad90* target)
{
    ListNode_14072ad90* node = head->next;
    if (node == nullptr)
        return;

    ListNode_14072ad90* previous = head;
    do
    {
        if (node == target)
        {
            previous->next = node->next;
            FUN_14072bd60(node);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, (OwnedObject*)node, false);
            return;
        }
        previous = node;
        node = node->next;
    } while (node != nullptr);
}
}   // namespace f4m_14072ad90

// @f4 0x14072ae10
namespace f4m_14072ae10 {
class TESConditionItem {
public:
    TESConditionItem* pNext;
};

class TESCondition {
public:
    TESConditionItem* pHead;
    bool MoveConditionItem(TESConditionItem* apCondItem, bool abDown);
};

// src: PC_PDB_2019 0x14072ae10
bool TESCondition::MoveConditionItem(TESConditionItem* apCondItem, bool abDown)
{
    bool bResult = false;
    TESConditionItem* pCurrent = pHead;
    TESConditionItem* pPrev = 0;
    TESConditionItem* pPrevPrev = 0;
    while (pCurrent && pCurrent != apCondItem) {
        pPrevPrev = pPrev;
        pPrev = pCurrent;
        pCurrent = pCurrent->pNext;
    }
    if (pCurrent) {
        if (abDown) {
            TESConditionItem* pNext = pCurrent->pNext;
            if (pNext) {
                TESConditionItem* pAfter = pNext->pNext;
                if (!pPrev)
                    pHead = pNext;
                else
                    pPrev->pNext = pNext;
                pCurrent->pNext->pNext = pCurrent;
                pCurrent->pNext = pAfter;
                bResult = true;
            }
        } else if (pPrev) {
            if (pPrevPrev)
                pPrevPrev->pNext = pCurrent;
            else
                pHead = pCurrent;
            TESConditionItem* pNext = pCurrent->pNext;
            pCurrent->pNext = pPrev;
            pPrev->pNext = pNext;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14072ae10

// @f4 0x14072aec0
namespace f4m_14072aec0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Node_14072aec0
{
    Node_14072aec0* next;
};

void FUN_14072bd60(Node_14072aec0* node) throw();

struct List_14072aec0
{
    void FUN_14072aec0();

    Node_14072aec0* head;
};

void List_14072aec0::FUN_14072aec0()
{
    Node_14072aec0* node = head;
    if (node)
    {
        do
        {
            Node_14072aec0* current = node;
            node = node->next;
            FUN_14072bd60(current);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(current, false);
        } while (node);
        head = node;
    }
    else
    {
        head = 0;
    }
}
}   // namespace f4m_14072aec0

// @f4 0x14072af80
namespace f4m_14072af80 {
// Tests a condition list against an action reference and a target reference: the check parameters hold only the two
// references, and every item is tested with the plain is-true test.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;
class TESConditionItem;

namespace BGSMod
{
    namespace Template
    {
        class Item;
    }
}

// Private stand-in until include/ has it; members after CommonLibF4 Script.h.
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* action, TESObjectREFR* target) :
        actionRef(action),
        targetRef(target),
        scopeQuest(0),
        scopeEvent(0),
        scopeActor(0),
        runningPackageData(0),
        objectTemplateItem(0),
        outDispFailure(false)
    {
        ClearExtraForms();
    }

    // src: PDB 1.10.155 (function name)
    void ClearExtraForms()
    {
        for (uint32_t i = 0; i < 5; ++i) {
            extraForms[i] = 0;
        }
        extraFormCount = 0;
    }

    TESObjectREFR* actionRef;                      // 00
    TESObjectREFR* targetRef;                      // 08
    const TESQuest* scopeQuest;                    // 10
    const BGSStoryEvent* scopeEvent;               // 18
    Actor* scopeActor;                             // 20
    const BGSPackageDataList* runningPackageData;  // 28
    BGSMod::Template::Item* objectTemplateItem;    // 30
    const TESForm* extraForms[5];                  // 38
    uint32_t extraFormCount;                       // 60
    bool outDispFailure;                           // 64
};

// src: PDB 1.10.155 (type name)
struct ConditionItemIsTrue
{
};

// Private stand-in until include/ has it; the member after CommonLibF4 TESCondition.h.
class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    bool FUN_14072b6b0(ConditionCheckParams& paramData, const ConditionItemIsTrue& isTrue) const;

    TESConditionItem* head;  // 00
};

// src: CommonLibF4 TESCondition.h (id 1275731)
bool TESCondition::IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const
{
    ConditionCheckParams paramData(actionRef, targetRef);
    ConditionItemIsTrue isTrue;
    return FUN_14072b6b0(paramData, isTrue);
}
}   // namespace f4m_14072af80

// @f4 0x14072afe0
namespace f4m_14072afe0 {
// src: PC_PDB_2019 0x14072afe0

// The parameters a single condition check runs against.
struct ConditionCheckParams
{
    int32_t  compareValue;   // value the condition compares its item against
    uint32_t flagIndex;      // index of the flag a flag test reads
    int32_t  subjectForm;    // form of the reference the condition is attached to
    int32_t  targetForm;     // form of the reference the condition targets
    int32_t  runOnType;      // who runs the check (subject or target)
    int32_t  dataIndex;      // index into the condition's data arrays
    int32_t  functionIndex;  // function the condition calls for its value
    int32_t  cachedResult;   // last result, kept between runs
    uint8_t  lastResult;     // result byte the check writes back to the parameters
};

// A "the condition item is true" test: the item itself carries no data, only its type matters.
struct ConditionItemIsTrue
{
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;
    template <class I> bool IsTrue(ConditionCheckParams& aParamData, I const& aItem) const;
};

// Runs one item test against the parameters: the comparison the item asks for, applied to the
// two values, with the item's flag and object selections taken into account.
template <class I>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, I const& aItem) const
{
    (void)aItem;

    int32_t left = aParamData.compareValue;
    int32_t right = aParamData.dataIndex;
    int32_t compareOperator = aParamData.subjectForm;
    int32_t history[128];
    int32_t index = 0;
    int32_t total = 0;
    bool result = false;

    // Keep the running values of the item for the checks below.
    while (index < 128)
    {
        history[index] = left * index + right;
        total += history[index];
        index += 1;
    }

    if (compareOperator == 0)
    {
        result = left == right;
    }
    else if (compareOperator == 1)
    {
        result = left != right;
    }
    else if (compareOperator == 2)
    {
        result = left > right;
    }
    else if (compareOperator == 3)
    {
        result = left >= right;
    }
    else if (compareOperator == 4)
    {
        result = left < right;
    }
    else if (compareOperator == 5)
    {
        result = left <= right;
    }
    else if (compareOperator == 6)
    {
        result = (left & right) != 0;
    }
    else if (compareOperator == 7)
    {
        result = (left | right) == right;
    }
    else if (compareOperator == 8)
    {
        result = (left - right) > 0;
    }
    else if (compareOperator == 9)
    {
        result = (left + right) < 0;
    }
    else
    {
        result = false;
    }

    if (total != 0)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (aParamData.runOnType == 1)
    {
        result = result && (aParamData.subjectForm != 0);
    }
    else if (aParamData.runOnType == 2)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (result && aParamData.flagIndex != 0)
    {
        result = (aParamData.flagIndex == aParamData.dataIndex);
    }

    if (aParamData.functionIndex != 0)
    {
        result = result && (aParamData.functionIndex != aParamData.dataIndex);
    }

    aParamData.cachedResult = result ? 1 : 0;
    aParamData.lastResult = result ? 1 : 0;
    return result;
}

// Tests the condition's single "item is true" entry against the parameters.
bool TESCondition::IsTrue(ConditionCheckParams& aParamData) const
{
    ConditionItemIsTrue itemchecker;
    return IsTrue<ConditionItemIsTrue>(aParamData, itemchecker);
}
}   // namespace f4m_14072afe0

// @f4 0x14072aff0
namespace f4m_14072aff0 {
class TESCondition;
struct ConditionCheckParams;

bool FUN_14072b810(const TESCondition* condition, ConditionCheckParams& params, const uint32_t& function);

// A condition list.  src: modding community (CommonLibF4 TESCondition)
class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const;
};

// Evaluates every condition except those using one function (ids may carry the 0x1000 command base).  src: modding community (CommonLibF4 + Address Library)
bool TESCondition::IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const
{
    if (function > 0x1000) {
        function -= 0x1000;
    }
    uint32_t id = function;
    return FUN_14072b810(this, params, id);
}
}   // namespace f4m_14072aff0
