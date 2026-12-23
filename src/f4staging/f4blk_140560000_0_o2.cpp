// src/f4staging/f4blk_140560000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdarg.h>

// @f4 0x140560060
namespace f4m_140560060 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14055c1b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140560060(void* object, uint32_t flags)
{
    FUN_14055c1b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140560060

// @f4 0x1405600c0
namespace f4m_1405600c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14055f080(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405600c0(void* object, uint32_t flags)
{
    FUN_14055f080(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405600c0

// @f4 0x140560120
namespace f4m_140560120 {
class MemoryManager;
class BGSBodyPartData;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSBodyPartData* FUN_14055efe0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSBodyPartData, static_cast<ENUM_FORM_ID>(96)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSBodyPartData* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSBodyPartData* ConcreteFormFactory<BGSBodyPartData, static_cast<ENUM_FORM_ID>(96)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x150;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14055efe0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140560120

// @f4 0x140560170
namespace f4m_140560170 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSBodyPartData;

const ENUM_FORM_ID kBPTD = static_cast<ENUM_FORM_ID>(0x60);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSBodyPartData, kBPTD>*)
{
    return kBPTD;
}
}   // namespace f4m_140560170

// @f4 0x140560180
namespace f4m_140560180 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140560180(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140560180

// @f4 0x140560190
namespace f4m_140560190 {
// Virtual slot 6 of the body-part-data object form factory (RTTI). This
// override reports a constant zero.
int FUN_140560190()
{
    return 0;
}
}   // namespace f4m_140560190

// @f4 0x1405601a0
namespace f4m_1405601a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405601a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405601a0

// @f4 0x1405601b0
namespace f4m_1405601b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSBodyPartData;

const OBJECT_TYPE kBGSBodyPartDataObjectType = static_cast<OBJECT_TYPE>(40);
typedef ConcreteObjectFormFactory<
    BGSBodyPartData, static_cast<ENUM_FORM_ID>(0x60),
    kBGSBodyPartDataObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSBodyPartDataObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSBodyPartDataObjectFactory*)
{
    return kBGSBodyPartDataObjectType;
}
}   // namespace f4m_1405601b0

// @f4 0x1405601c0
namespace f4m_1405601c0 {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_1405601c0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1405601c0

// @f4 0x1405601d0
namespace f4m_1405601d0 {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_1405601d0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1405601d0

// @f4 0x1405601e0
namespace f4m_1405601e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1405601e0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1405601e0

// @f4 0x1405601f0
namespace f4m_1405601f0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};
extern void* DAT_142cb2a08[];
void FUN_140151e30(Object* apThis);

Object* FUN_1405601f0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142cb2a08;
	apThis->u1a = 0x77;
	apThis->u38 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u20 = 1;
	return apThis;
}
}   // namespace f4m_1405601f0

// @f4 0x140560230
namespace f4m_140560230 {
class DispatchInterface140560230_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140152030(uint64_t);
uint64_t FUN_1405dfd10(uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_142cb2a08[];

uint64_t FUN_140560230(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb2a08);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value191 == 0)) {
        const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        FUN_1405dfd10(value191, value281, arg1);
    }
    reinterpret_cast<DispatchInterface140560230_2d*>(arg1)->Invoke();
    return FUN_140152030(arg1);
}
}   // namespace f4m_140560230

// @f4 0x140560280
namespace f4m_140560280 {
// Sets a dialogue branch form's data to its defaults: flags 1, no quest, no starting topic.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESQuest;
class TESTopic;

// src: RTTI (BGSDialogueBranch)
class BGSDialogueBranch
{
public:
    void FUN_140560280();

    unsigned char unknown000[0x20];
    uint32_t flags;
    unsigned char unknown024[0x4];
    TESQuest* quest;
    TESTopic* startingTopic;
};

void BGSDialogueBranch::FUN_140560280()
{
    flags = 1;
    quest = 0;
    startingTopic = 0;
}
}   // namespace f4m_140560280

// @f4 0x1405602a0
namespace f4m_1405602a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void FUN_1405602a0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_1405602a0

// @f4 0x1405602b0
namespace f4m_1405602b0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_QNAM = 0x4D414E51,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESQuest : public TESForm
{
};

class TESTopic;

class BGSDialogueBranch : public TESForm
{
public:
    bool Load(TESFile* file);

    uint32_t m_flags;           // 20
    TESQuest* m_quest;          // 28
    TESTopic* m_startingTopic;  // 30
    uint32_t m_type;            // 38
};

// src: RTTI (BGSDialogueBranch vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSDialogueBranch::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_DNAM:
            file->FUN_1401317f0(&m_flags, 4);
            break;
        case CHUNK_QNAM: {
            uint32_t formID;
            file->FUN_1401317f0(&formID, 4);
            m_quest = (TESQuest*)(uintptr_t)formID;
            formID = (uint32_t)(uintptr_t)m_quest;
            if (formID) {
                AddCompileIndex(formID, GetFile(-1));
                m_quest = dynamic_cast<TESQuest*>(FUN_140152c90(formID));
            }
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_startingTopic = (TESTopic*)(uintptr_t)formID;
            break;
        }
        case CHUNK_TNAM: {
            uint32_t type = 0;
            file->FUN_1401317f0(&type, 4);
            m_type = type;
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1405602b0

// @f4 0x1405605a0
namespace f4m_1405605a0 {
class TESFile;

// src: RTTI — TESForm declares the two helpers this branch calls.
class TESForm {
public:
    TESFile* GetFile(int a);
    static void AddCompileIndex(uint32_t& a, TESFile* b);

    uint8_t unk00[0x10];
};

// src: RTTI — BGSDialogueBranch, virtual function slot 22.
struct BGSDialogueBranch : TESForm {
    uint32_t flags;
    uint8_t unk14[0x1c];
    uint64_t formOrIndex;
};

void* FUN_140152c90(uint32_t a);
void FUN_140153d70(BGSDialogueBranch* a, bool b);

void FUN_1405605a0(BGSDialogueBranch* self)
{
    if (((uint8_t)(self->flags >> 3) & 1) != 0)
        return;

    uint32_t index = (uint32_t)self->formOrIndex;
    TESFile* file = self->GetFile(-1);
    TESForm::AddCompileIndex(index, file);
    self->formOrIndex = 0;
    void* form = FUN_140152c90(index);
    if (form && ((uint8_t*)form)[0x1a] == 0x4e) {
        self->formOrIndex = (uint64_t)form;
        FUN_140153d70(self, true);
    } else {
        self->formOrIndex = 0;
        FUN_140153d70(self, true);
    }
}
}   // namespace f4m_1405605a0

// @f4 0x140560620
namespace f4m_140560620 {
struct Quest;
struct Topic;
typedef void (*TopicStateSetter)(Topic*, bool);

struct Topic {
    const void* const* dispatch;
};

struct BGSDialogueBranch {
    const void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t fileIndex;
    uint8_t formType;
    Quest* quest;
    Topic* startingTopic;

    void FUN_140560620(bool enabled);
};

void FUN_140153d90(BGSDialogueBranch* branch, bool enabled);

void BGSDialogueBranch::FUN_140560620(bool enabled)
{
    const uint32_t flags = formFlags;
    const bool isTemporary = (flags >> 14) & 1;
    if (!isTemporary && enabled) {
        const bool initialized = (flags >> 3) & 1;
        if (initialized && startingTopic) {
            Topic* topic = startingTopic;
            const size_t stateSetterSlot = 41;
            reinterpret_cast<TopicStateSetter>(topic->dispatch[stateSetterSlot])(topic, true);
        }
    }
    FUN_140153d90(this, enabled);
}
}   // namespace f4m_140560620

// @f4 0x140560680
namespace f4m_140560680 {
// addr: 0x140560680
// src: public PC_PDB_2019 0x140560680 BGSDialogueBranch::BelongsInGroup

struct GroupForm_140560680
{
    unsigned int form;
    unsigned int length;
    unsigned int label;
    unsigned int groupType;
};

struct Quest_140560680
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool BelongsInGroup(GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct Branch_140560680
{
    char pad00[0x20];
    unsigned int uiFlags;
    char pad24[4];
    Quest_140560680* pQuest;
};

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d7308;

bool FUN_1401547e0(const Quest_140560680* apForm, unsigned int aiFormID);

bool FUN_140560680(Branch_140560680* self, GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810)
    {
        Quest_140560680* quest = self->pQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->groupType == 10 && FUN_1401547e0(quest, apGroupFORM->label))
                    result = true;
                else if (apGroupFORM->groupType == 0 && apGroupFORM->label == DAT_1436d7308)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140560680

// @f4 0x140560750
namespace f4m_140560750 {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t unknown08;   // 08
    uint32_t unknown0C;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (BGSDialogueBranch); quest after CommonLibF4 TESForms.h
class BGSDialogueBranch : public TESForm
{
public:
    void FUN_140560750(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x8];
    TESQuest* quest;   // 028
};

void BGSDialogueBranch::FUN_140560750(FORM* header, FORM_GROUP* group)
{
    if (header)
    {
        header->form = 0;
        if (group)
        {
            TESQuest* owner = quest;
            if (owner && group->unknown0C == 0 && group->unknown08 == DAT_1436d67e0[0x50].recordCode)
            {
                header->form = DAT_1436d67e0[2].recordCode;
                header->formID = 10;
                header->flags = owner->formID;
                header->length = 0;
                header->versionControl = 0;
            }
        }
    }
}
}   // namespace f4m_140560750

// @f4 0x1405607a0
namespace f4m_1405607a0 {
struct IndexedEntry1405607a0 {
    uint8_t unk00[0x32];
    uint16_t index; // 32
};

struct IndexedEntryArray1405607a0 {
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class IndexedEntryOwner1405607a0 {
public:
    bool HasEntryWithIndex(uint32_t index);

    uint8_t unk00[0x28];
    void* source; // 28
};

IndexedEntryArray1405607a0* FUN_1405dfe60(void* source, void* filter, IndexedEntryOwner1405607a0* owner);

// src: reasoned name (searches the owner's entry list for an entry with the given index)
bool IndexedEntryOwner1405607a0::HasEntryWithIndex(uint32_t index)
{
    bool found = false;
    IndexedEntryArray1405607a0* entries = FUN_1405dfe60(source, 0, this);
    if (entries) {
        for (uint32_t i = 0; !found; ++i) {
            if (i >= entries->base.size)
                break;
            if (static_cast<IndexedEntry1405607a0**>(entries->allocator.data)[i]->index == index)
                found = true;
        }
    }
    return found;
}
}   // namespace f4m_1405607a0

// @f4 0x140560810
namespace f4m_140560810 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x14];
	unsigned __int64 u28;
	char pad30[0x8];
	unsigned int u38;
};

void FUN_1405dfd10(unsigned __int64, unsigned int, Object*);
void FUN_1405dfbe0(unsigned __int64, unsigned int, Object*);

void FUN_140560810(Object* apThis, unsigned __int64 auiArg1)
{
	if (!((unsigned char)(apThis->u10 >> 0xe) & 1))
	{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_1405dfd10(v0, apThis->u38, apThis);
	}
	}
	unsigned int v1 = apThis->u10;
	apThis->u28 = auiArg1;
	if (!((unsigned char)(v1 >> 0xe) & 1))
	{
	if (auiArg1)
	{
	FUN_1405dfbe0(auiArg1, apThis->u38, apThis);
	}
	}
}
}   // namespace f4m_140560810

// @f4 0x140560870
namespace f4m_140560870 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_140560870(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_140560870

// @f4 0x140560880
namespace f4m_140560880 {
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
int FUN_140560880(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140560880

// @f4 0x1405608b0
namespace f4m_1405608b0 {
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
int FUN_1405608b0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405608b0

// @f4 0x1405608f0
namespace f4m_1405608f0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405608f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405608f0

// @f4 0x140560980
namespace f4m_140560980 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140560980(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140560980

// @f4 0x1405609a0
namespace f4m_1405609a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405609a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405609a0

// @f4 0x1405609d0
namespace f4m_1405609d0 {
class TESForm;
class BGSDialogueBranch;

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
ConcreteFormFactory<BGSDialogueBranch, 119>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(119, this);
}
}   // namespace f4m_1405609d0

// @f4 0x140560a00
namespace f4m_140560a00 {
class TESForm;
class BGSDialogueBranch;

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
ConcreteFormFactory<BGSDialogueBranch, 119>::~ConcreteFormFactory()
{
    FUN_140151c30(119);
    FUN_140151af0(this);
}
}   // namespace f4m_140560a00

// @f4 0x140560ab0
namespace f4m_140560ab0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the base class; its destructor is FUN_140152030.
class Base_FUN_140152030
{
public:
    virtual ~Base_FUN_140152030() throw();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();

    char pad08[0x28 - 0x8];
};

void FUN_1405dfd10(void* child, uint32_t id, void* owner);

// src: RTTI
class BGSDialogueBranch : public Base_FUN_140152030
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~BGSDialogueBranch() throw()
    {
        if (child)
            FUN_1405dfd10(child, id, this);
        Base_FUN_140152030* b = this;
        b->v7();
    }

    void* FUN_140560ab0(uint32_t flags);

    void* child;        // 0x28
    char pad30[0x8];
    uint32_t id;        // 0x38
};

void* BGSDialogueBranch::FUN_140560ab0(uint32_t flags)
{
    this->BGSDialogueBranch::~BGSDialogueBranch();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140560ab0

// @f4 0x140560b30
namespace f4m_140560b30 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb2a08[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);

Result1* FUN_140560b30()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x40, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->u1a = 0x77;
	r1->pVtable = DAT_142cb2a08;
	r1->u20 = 1;
	r1->u38 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140560b30

// @f4 0x140560bb0
namespace f4m_140560bb0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSDialogueBranch;

const ENUM_FORM_ID kDLBR = static_cast<ENUM_FORM_ID>(0x77);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSDialogueBranch, kDLBR>*)
{
    return kDLBR;
}
}   // namespace f4m_140560bb0

// @f4 0x140560bc0
namespace f4m_140560bc0 {
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *FUN_140560bc0(ObjectWithPointer8 *object) { return object->pointer8; }
}   // namespace f4m_140560bc0

// @f4 0x140560bd0
namespace f4m_140560bd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_140560bd0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140560bd0

// @f4 0x140560be0
namespace f4m_140560be0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140560be0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_140560be0(Owner_140560be0* p) { return p->value; }
}   // namespace f4m_140560be0

// @f4 0x140560bf0
namespace f4m_140560bf0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140560bf0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140560bf0

// @f4 0x140560c10
namespace f4m_140560c10 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140560c10(void **item);
};

bool HolderStub::FUN_140560c10(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140560c10

// @f4 0x140560c50
namespace f4m_140560c50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140560c50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140560c50

// @f4 0x140560c60
namespace f4m_140560c60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140560c60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140560c60

// @f4 0x140560cb0
namespace f4m_140560cb0 {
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

bool FUN_140560cb0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140560cb0

// @f4 0x140560d00
namespace f4m_140560d00 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const throw();
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class PerkEntryVisitor;
template <class T> class BSTSmartPointer {
public:
  T *pointer;
  T *operator->() const { return pointer; }
};
class Actor : public TESForm {
public:
  virtual void Unk000();
  virtual void Unk001();
  virtual void Unk002();
  virtual void Unk003();
  virtual void Unk004();
  virtual void Unk005();
  virtual void Unk006();
  virtual void Unk007();
  virtual void Unk008();
  virtual void Unk009();
  virtual void Unk00A();
  virtual void Unk00B();
  virtual void Unk00C();
  virtual void Unk00D();
  virtual void Unk00E();
  virtual void Unk00F();
  virtual void Unk010();
  virtual void Unk011();
  virtual void Unk012();
  virtual void Unk013();
  virtual void Unk014();
  virtual void Unk015();
  virtual void Unk016();
  virtual void Unk017();
  virtual void Unk018();
  virtual void Unk019();
  virtual void Unk01A();
  virtual void Unk01B();
  virtual void Unk01C();
  virtual void Unk01D();
  virtual void Unk01E();
  virtual void Unk01F();
  virtual void Unk020();
  virtual void Unk021();
  virtual void Unk022();
  virtual void Unk023();
  virtual void Unk024();
  virtual void Unk025();
  virtual void Unk026();
  virtual void Unk027();
  virtual void Unk028();
  virtual void Unk029();
  virtual void Unk02A();
  virtual void Unk02B();
  virtual void Unk02C();
  virtual void Unk02D();
  virtual void Unk02E();
  virtual void Unk02F();
  virtual void Unk030();
  virtual void Unk031();
  virtual void Unk032();
  virtual void Unk033();
  virtual void Unk034();
  virtual void Unk035();
  virtual void Unk036();
  virtual void Unk037();
  virtual void Unk038();
  virtual void Unk039();
  virtual void Unk03A();
  virtual void Unk03B();
  virtual void Unk03C();
  virtual void Unk03D();
  virtual void Unk03E();
  virtual void Unk03F();
  virtual void Unk040();
  virtual void Unk041();
  virtual void Unk042();
  virtual void Unk043();
  virtual void Unk044();
  virtual void Unk045();
  virtual void Unk046();
  virtual void Unk047();
  virtual void Unk048();
  virtual void Unk049();
  virtual void Unk04A();
  virtual void Unk04B();
  virtual void Unk04C();
  virtual void Unk04D();
  virtual void Unk04E();
  virtual void Unk04F();
  virtual void Unk050();
  virtual void Unk051();
  virtual void Unk052();
  virtual void Unk053();
  virtual void Unk054();
  virtual void Unk055();
  virtual void Unk056();
  virtual void Unk057();
  virtual void Unk058();
  virtual void Unk059();
  virtual void Unk05A();
  virtual void Unk05B();
  virtual void Unk05C();
  virtual void Unk05D();
  virtual void Unk05E();
  virtual void Unk05F();
  virtual void Unk060();
  virtual void Unk061();
  virtual void Unk062();
  virtual void Unk063();
  virtual void Unk064();
  virtual void Unk065();
  virtual void Unk066();
  virtual void Unk067();
  virtual void Unk068();
  virtual void Unk069();
  virtual void Unk06A();
  virtual void Unk06B();
  virtual void Unk06C();
  virtual void Unk06D();
  virtual void Unk06E();
  virtual void Unk06F();
  virtual void Unk070();
  virtual void Unk071();
  virtual void Unk072();
  virtual void Unk073();
  virtual void Unk074();
  virtual void Unk075();
  virtual void Unk076();
  virtual void Unk077();
  virtual void Unk078();
  virtual void Unk079();
  virtual void Unk07A();
  virtual void Unk07B();
  virtual void Unk07C();
  virtual void Unk07D();
  virtual void Unk07E();
  virtual void Unk07F();
  virtual void Unk080();
  virtual void Unk081();
  virtual void Unk082();
  virtual void Unk083();
  virtual void Unk084();
  virtual void Unk085();
  virtual void Unk086();
  virtual void Unk087();
  virtual void Unk088();
  virtual void Unk089();
  virtual void Unk08A();
  virtual void Unk08B();
  virtual void Unk08C();
  virtual void Unk08D();
  virtual void Unk08E();
  virtual void Unk08F();
  virtual void Unk090();
  virtual void Unk091();
  virtual void Unk092();
  virtual void Unk093();
  virtual void Unk094();
  virtual void Unk095();
  virtual void Unk096();
  virtual void Unk097();
  virtual void Unk098();
  virtual void Unk099();
  virtual void Unk09A();
  virtual void Unk09B();
  virtual void Unk09C();
  virtual void Unk09D();
  virtual void Unk09E();
  virtual void Unk09F();
  virtual void Unk0A0();
  virtual void Unk0A1();
  virtual void Unk0A2();
  virtual void Unk0A3();
  virtual void Unk0A4();
  virtual void Unk0A5();
  virtual void Unk0A6();
  virtual void Unk0A7();
  virtual void Unk0A8();
  virtual void Unk0A9();
  virtual void Unk0AA();
  virtual void Unk0AB();
  virtual void Unk0AC();
  virtual void Unk0AD();
  virtual void Unk0AE();
  virtual void Unk0AF();
  virtual void Unk0B0();
  virtual void Unk0B1();
  virtual void Unk0B2();
  virtual void Unk0B3();
  virtual void Unk0B4();
  virtual void Unk0B5();
  virtual void Unk0B6();
  virtual void Unk0B7();
  virtual void Unk0B8();
  virtual void Unk0B9();
  virtual void Unk0BA();
  virtual void Unk0BB();
  virtual void Unk0BC();
  virtual void Unk0BD();
  virtual void Unk0BE();
  virtual void Unk0BF();
  virtual void Unk0C0();
  virtual void Unk0C1();
  virtual void Unk0C2();
  virtual void Unk0C3();
  virtual void Unk0C4();
  virtual void Unk0C5();
  virtual void Unk0C6();
  virtual void Unk0C7();
  virtual void Unk0C8();
  virtual void Unk0C9();
  virtual void Unk0CA();
  virtual void Unk0CB();
  virtual void Unk0CC();
  virtual void Unk0CD();
  virtual void Unk0CE();
  virtual void Unk0CF();
  virtual void Unk0D0();
  virtual void Unk0D1();
  virtual void Unk0D2();
  virtual void Unk0D3();
  virtual void Unk0D4();
  virtual void Unk0D5();
  virtual void Unk0D6();
  virtual void Unk0D7();
  virtual void Unk0D8();
  virtual void Unk0D9();
  virtual void Unk0DA();
  virtual void Unk0DB();
  virtual void Unk0DC();
  virtual void Unk0DD();
  virtual void Unk0DE();
  virtual void Unk0DF();
  virtual void Unk0E0();
  virtual void Unk0E1();
  virtual void Unk0E2();
  virtual void Unk0E3();
  virtual void Unk0E4();
  virtual void Unk0E5();
  virtual void Unk0E6();
  virtual void Unk0E7();
  virtual void Unk0E8();
  virtual void Unk0E9();
  virtual void Unk0EA();
  virtual void Unk0EB();
  virtual void Unk0EC();
  virtual void Unk0ED();
  virtual void Unk0EE();
  virtual void Unk0EF();
  virtual void Unk0F0();
  virtual void Unk0F1();
  virtual void Unk0F2();
  virtual void Unk0F3();
  virtual void Unk0F4();
  virtual void Unk0F5();
  virtual void Unk0F6();
  virtual void Unk0F7();
  virtual void Unk0F8();
  virtual void Unk0F9();
  virtual void Unk0FA();
  virtual void Unk0FB();
  virtual void Unk0FC();
  virtual void Unk0FD();
  virtual void Unk0FE();
  virtual void Unk0FF();
  virtual void Unk100();
  virtual void Unk101();
  virtual void Unk102();
  virtual void Unk103();
  virtual void Unk104();
  virtual void Unk105();
  virtual void Unk106();
  virtual void Unk107();
  virtual void Unk108();
  virtual void Unk109();
  virtual bool HasPerkEntries(unsigned char aucEntryPoint) const;
  virtual void ForEachPerkEntry(unsigned char aucEntryPoint, PerkEntryVisitor &arVisitor) const;
  void VisitPerkEntries(unsigned char aucEntryPoint, PerkEntryVisitor &arVisitor) const throw() { ForEachPerkEntry(aucEntryPoint, arVisitor); }
  char pad18[0x100 - 0x18];
  BSTSmartPointer<ExtraDataList> extraList;
};
struct EntryPointData {
  unsigned char ucNumFilters;
  char pad01[0xF];
  unsigned char eFunctionType;
  char pad11[0xF];
};
struct EntryPointFunctionData {
  unsigned char ucNumArguments;
  char pad01[3];
};
extern EntryPointData DAT_143711fc8[];
extern EntryPointFunctionData DAT_1437135a0[];
extern const void *DAT_142cb4050[];

struct HandleEntryPointVisitor {
  const void *const *vtable;
  Actor *pPerkOwner;
  unsigned int eFunctionType;
  void **ppFilterForms;
  void **ppFunctionArguments;
  unsigned char ucNumFilters;
  unsigned char ucNumArguments;
};

class BGSEntryPoint {
public:
  enum ENTRY_POINT : int { kTotal = 158 };
  static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...);
};

// src: PC_PDB_2019 0x140560d00
bool BGSEntryPoint::HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...) {
  if (!apPerkOwner || !apPerkOwner->formID || aeEntryPoint >= kTotal)
    return false;
  bool handled = false;
  if (apPerkOwner->HasPerkEntries(static_cast<unsigned char>(aeEntryPoint))) {
    unsigned char ucNumFilters = DAT_143711fc8[aeEntryPoint].ucNumFilters;
    unsigned int eFunctionType = DAT_143711fc8[aeEntryPoint].eFunctionType;
    unsigned char ucNumArguments = DAT_1437135a0[eFunctionType].ucNumArguments;
    BGSObjectInstance ownerInstance(apPerkOwner, apPerkOwner->extraList->GetInstanceData());
    void *pfilterForms[10];
    void *pfunctionArguments[10];
    pfilterForms[0] = &ownerInstance;
    va_list argList;
    va_start(argList, apPerkOwner);
    for (unsigned int i = 1; i < ucNumFilters; ++i)
      pfilterForms[i] = va_arg(argList, void *);
    bool valid = true;
    for (unsigned int i = 0; i < ucNumArguments; ++i) {
      void *pargument = va_arg(argList, void *);
      pfunctionArguments[i] = pargument;
      if (!pargument)
        valid = false;
    }
    if (valid) {
      HandleEntryPointVisitor visitor;
      visitor.vtable = DAT_142cb4050;
      visitor.pPerkOwner = apPerkOwner;
      visitor.eFunctionType = eFunctionType;
      visitor.ppFilterForms = pfilterForms;
      visitor.ppFunctionArguments = pfunctionArguments;
      visitor.ucNumFilters = ucNumFilters;
      visitor.ucNumArguments = ucNumArguments;
      apPerkOwner->VisitPerkEntries(static_cast<unsigned char>(aeEntryPoint),
                                    *reinterpret_cast<PerkEntryVisitor *>(&visitor));
      handled = true;
    }
    va_end(argList);
  }
  return handled;
}
}   // namespace f4m_140560d00

// @f4 0x140560f00
namespace f4m_140560f00 {
class TESForm;

// One condition tab of a perk entry point: its label and whether its argument is a form to collect.
struct EntryPointConditionTab
{
    const char* label;       // 00
    bool        collectArg;  // 08
};

// src: string in the exe (the perk entry point table: "Mod Breath Timer", ...)
struct EntryPointInfo
{
    const char*             name;      // 00
    uint8_t                 numTabs;   // 08
    EntryPointConditionTab* tabs;      // 10
    void*                   function;  // 18
};

extern EntryPointInfo DAT_143711fc0[];  // the perk entry point table

// A short list of up to five forms (cleared by FUN_14072a910, added to without duplicates by FUN_14072a930).
struct EntryPointFormList;

void FUN_14072a910(EntryPointFormList* list);                  // clears the list
void FUN_14072a930(EntryPointFormList* list, TESForm* form);   // adds a form unless already there

// reasoned name: gathers the form arguments of an entry point's condition tabs
void CollectEntryPointArgumentForms(int entryPoint, EntryPointFormList* list, TESForm** const* args)
{
    FUN_14072a910(list);
    for (uint32_t i = 0; i < DAT_143711fc0[entryPoint].numTabs; ++i)
    {
        if (DAT_143711fc0[entryPoint].tabs[i].collectArg)
            FUN_14072a930(list, *args[i]);
    }
}
}   // namespace f4m_140560f00

// @f4 0x140560fa0
namespace f4m_140560fa0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140560fa0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140560fa0
