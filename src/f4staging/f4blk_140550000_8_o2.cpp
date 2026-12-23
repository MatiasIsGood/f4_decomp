// src/f4staging/f4blk_140550000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140558030
namespace f4m_140558030 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140558030(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140558030

// @f4 0x140558080
namespace f4m_140558080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140558080(ManagedObject* const& object)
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
}   // namespace f4m_140558080

// @f4 0x140558100
namespace f4m_140558100 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140558100(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140558100

// @f4 0x140558120
namespace f4m_140558120 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140558120(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140558120

// @f4 0x140558150
namespace f4m_140558150 {
struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned int u18;
};


Object* FUN_140558150(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140558150

// @f4 0x140558170
namespace f4m_140558170 {
struct DestString {
    char* data;
    unsigned int length;
};

struct Dest {
    int a;
    int b;
    char c;
    char unk09;
    short unk0a;
    int unk0c;
    DestString text;
};

struct Src {
    int a;
    int b;
    char c;
    char unk09;
    short unk0a;
    int unk0c;
    const char* text;
};

void FUN_140044040(DestString* str, const char* text, unsigned int length);

extern const char DAT_142c4bb83;

// Initializes a destination record from a source record and its text.
Dest* FUN_140558170(Dest* dest, const Src* src) {
    dest->a = 0;
    dest->b = 0;
    dest->c = 0;
    DestString& text = dest->text;
    text.data = 0;
    text.length = 0;
    dest->a = src->a;
    dest->b = src->b;
    dest->c = src->c;
    const char* name = src->text ? src->text : &DAT_142c4bb83;
    FUN_140044040(&dest->text, name, 0);
    return dest;
}
}   // namespace f4m_140558170

// @f4 0x140558220
namespace f4m_140558220 {
uint32_t FUN_1401316e0(void*);
void FUN_1401317f0(void*, void*, uint32_t);

void FUN_140558220(void* object, void* object2)
{
    if (object2 != 0) {
        if (FUN_1401316e0(object2) == 0x44534c53) {
            FUN_1401317f0(object2, object, 12);
        }
    }
}
}   // namespace f4m_140558220

// @f4 0x140558280
namespace f4m_140558280 {
// Compares two nullable text pointers without regard to case. A null right-hand text
// matches only a null left-hand text; an empty right-hand text matches any left-hand text.
// src: reasoned name (no RTTI, symbol or string in the executable names this helper)

inline int CompareNullableText(const char* const* lhs, const char* rhs)
{
    const char* safe = *lhs ? *lhs : "";
    if (rhs)
        return _stricmp(safe, rhs);
    return *lhs != 0;
}

bool CompareNullableTextEqual(const char* const* lhs, const char* const* rhs)
{
    return CompareNullableText(lhs, *rhs ? *rhs : "") == 0;
}
}   // namespace f4m_140558280

// @f4 0x1405582e0
namespace f4m_1405582e0 {
struct FixedString1405582e0 {
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

// Whether two fixed strings differ, ignoring case.
bool FUN_1405582e0(const FixedString1405582e0* left, const FixedString1405582e0* right)
{
    const char* rightText = right->c_str();
    const char* leftText = left->c_str();
    int result;
    if (rightText)
        result = _stricmp(leftText, rightText);
    else
        result = left->data != 0;
    return result != 0;
}
}   // namespace f4m_1405582e0

// @f4 0x1405583c0
namespace f4m_1405583c0 {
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

int FUN_1405583c0(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1405583c0

// @f4 0x140558420
namespace f4m_140558420 {
// FUN_140558420: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140558420;

class Checker_140558420 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140558420* a_item);  // 20
};

struct Callback_140558420 {
    bool*              result;   // 00
    Checker_140558420* checker;  // 08

    uint32_t FUN_140558420(void* a_key, Item_140558420* a_item);
};

uint32_t Callback_140558420::FUN_140558420(void* a_key, Item_140558420* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140558420

// @f4 0x140558540
namespace f4m_140558540 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int8_t pad8[24u];
    void* __restrict m20; // +0x20
    char m28; // +0x28
    uint8_t pad29[0x7];
    bool m30; // +0x30
    uint8_t pad31[0xf];
    void* m40; // +0x40
    char pad48[0x8];
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4bf38[];
extern bool DAT_142cb1078[];
extern unsigned char DAT_142cb12d8[];
extern unsigned char DAT_142cb1328[];
void FUN_140142110(Object2*);
void FUN_140152030(void*);
void FUN_141b427e0(void*);

void FUN_140558540(Object* apArg1)
{
    apArg1->m0 = DAT_142cb1078;
    (&apArg1->m20)[0] = DAT_142cb12d8;
    Object2* sub = (Object2*)&apArg1->m30;
    apArg1->m50 = DAT_142c4bf38;
    sub->m0 = DAT_142cb1328;
    apArg1->m40 = DAT_142c4bf38;
    FUN_140142110(sub);
    FUN_141b427e0(&apArg1->m28);
    apArg1->m20 = DAT_142c4bf38;
    FUN_140152030(apArg1);
}
}   // namespace f4m_140558540

// @f4 0x1405585b0
namespace f4m_1405585b0 {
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
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_MDOB = 0x424F444D,
    CHUNK_ETYP = 0x50595445,
    CHUNK_DESC = 0x43534544,
    CHUNK_SNAM = 0x4D414E53,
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
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    virtual void vf008();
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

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

class TESBoundObject;
class BGSEquipSlot;
class SpellItem;

class BGSMenuDisplayObject
{
public:
    virtual ~BGSMenuDisplayObject();

    TESBoundObject* m_menuDisplayObject;    // 08
};

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual void SetEquipSlot(BGSEquipSlot* slot);              // slot 8

    BGSEquipSlot* m_equipSlot;              // 08
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void FUN_14014fc20(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

// One word of a shout.  src: modding community (TESShout::Variation)
struct ShoutVariation
{
    void* m_word;                           // 00
    SpellItem* m_spell;                     // 08
    float m_recoveryTime;                   // 10
};

void FUN_140559300(TESFile* file, ShoutVariation* variation);  // loads one SNAM

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription
{
public:
    bool Load(TESFile* file);

    ShoutVariation m_variations[3];         // 68
};

// src: RTTI (TESShout vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESShout::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x7b)
        return false;
    FUN_140154520(file);
    uint32_t variation = 0;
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
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->FUN_140159870(file);
            break;
        case CHUNK_MDOB: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_menuDisplayObject = (TESBoundObject*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ETYP: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            SetEquipSlot((BGSEquipSlot*)(uintptr_t)formID);
            break;
        }
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->FUN_14014fc20(file);
            break;
        case CHUNK_SNAM:
            FUN_140559300(file, &m_variations[variation]);
            ++variation;
            break;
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
}   // namespace f4m_1405585b0

// @f4 0x140558850
namespace f4m_140558850 {
// src: PC_PDB_2019 0x140558850

class TESFile;
class BGSEquipSlot;
class TESBoundObject;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    enum { kFlagInitialized = 3 };

    virtual void InitItemImpl();

    bool GetInitialized() const { return ((formFlags >> kFlagInitialized) & 1) != 0; }
    void SetInitialized(bool abInitialized);
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t ucUnknown1B;
    uint32_t uiUnknown1C;
};

class SpellItem : public TESForm {
public:
    enum { FORM_TYPE = 0x19 };
};

class TESWordOfPower : public TESForm {
public:
    enum { FORM_TYPE = 0x7A };
};

class TESFullName : public BaseFormComponent {
public:
    const char* pFullName;
};

class BGSMenuDisplayObject : public BaseFormComponent {
public:
    TESBoundObject* pMenuDisplayObject;
};

class BGSEquipType : public BaseFormComponent {
public:
    BGSEquipSlot* pEquipSlot;
};

class TESDescription : public BaseFormComponent {
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t uiDescriptionID;
};

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    // One of the shout's three variations; the form fields hold form IDs until the shout is initialized.
    struct Variation {
        TESWordOfPower* pWord;
        SpellItem* pSpell;
        float fRecoveryTime;
    };

    virtual void InitItemImpl();

    Variation pVariationsA[3];
};

// Resolves the word and spell form IDs of each variation to their forms, then marks the shout initialized.
void TESShout::InitItemImpl() {
    if (GetInitialized()) {
        return;
    }
    for (int i = 0; i < 3; ++i) {
        uint32_t iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pVariationsA[i].pWord));
        if (iid) {
            AddCompileIndex(iid, GetFile(-1));
            TESForm* pForm = GetFormByNumericID(iid);
            if (pForm && pForm->formType == TESWordOfPower::FORM_TYPE) {
                pVariationsA[i].pWord = static_cast<TESWordOfPower*>(pForm);
            } else {
                pVariationsA[i].pWord = nullptr;
            }
        }
        iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pVariationsA[i].pSpell));
        if (iid) {
            AddCompileIndex(iid, GetFile(-1));
            TESForm* pForm = GetFormByNumericID(iid);
            if (pForm && pForm->formType == SpellItem::FORM_TYPE) {
                pVariationsA[i].pSpell = static_cast<SpellItem*>(pForm);
            } else {
                pVariationsA[i].pSpell = nullptr;
            }
        }
    }
    SetInitialized(true);
}
}   // namespace f4m_140558850

// @f4 0x140558940
namespace f4m_140558940 {
// Vtable entries of TESWordOfPower in their recorded order; GetKnown is the
// method called by the variation scan.  // src: PDB 1.10.155
struct TESWordOfPower {
    virtual void dtr_BaseFormComponent() {}
    virtual unsigned int GetFormComponentType() { return 0; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent(void*) {}
    virtual void CopyComponent(void*, void*) {}
    virtual void CopyComponent_2(void*) {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load(void*) { return false; }
    virtual bool LoadPartial(void*) { return false; }
    virtual bool LoadEdit(void*) { return false; }
    virtual void* CreateDuplicateForm(bool, void*) { return nullptr; }
    virtual bool AddChange(int) { return false; }
    virtual void RemoveChange(int) {}
    virtual bool FindInFileFast(void*) { return false; }
    virtual bool CheckSaveGame(void*) { return false; }
    virtual void SaveGame(void*) {}
    virtual void LoadGame(void*) {}
    virtual void InitLoadGame(void*) {}
    virtual void FinishLoadGame(void*) {}
    virtual void Revert(void*) {}
    virtual void InitItemImpl() {}
    virtual void* GetRevertFile() { return nullptr; }
    virtual void* GetDescriptionOwnerFile() { return nullptr; }
    virtual unsigned int GetSavedFormType() { return 0; }
    virtual void GetFormDetailedString(char*, unsigned int) {}
    virtual bool GetKnown() { return false; }
};

struct TESShout {
    struct Variation {
        TESWordOfPower* pWord;
        void* pSpell;
        float fRecoveryTime;
    };

    char pad00[0x68];
    Variation pVariationsA[3];
};

// TESShout::GetHighestKnownVariation  // src: PDB 1.10.155
unsigned int FUN_140558940(TESShout* pShout)
{
    int highestKnown = 0;
    TESShout::Variation* pVariationsA = pShout->pVariationsA;
    for (__int64 i = 0; i < 3; ++i) {
        if (pVariationsA->pWord != nullptr && !pVariationsA->pWord->GetKnown())
            break;
        ++highestKnown;
        ++pVariationsA;
    }
    return (unsigned int)(highestKnown - 1);
}
}   // namespace f4m_140558940

// @f4 0x1405589d0
namespace f4m_1405589d0 {
struct Entry
{
    void* unknown000;
    void* unknown008;
    uint8_t unknown010[8];
};

struct Object
{
    uint8_t unknown000[0x68];
    Entry entries[3];
};

int FUN_1405589d0(Object* object)
{
    for (int index = 2; index >= 0; --index)
    {
        Entry* entry = &object->entries[index];
        if (entry->unknown000 && entry->unknown008)
        {
            return index;
        }
    }
    return 0;
}
}   // namespace f4m_1405589d0

// @f4 0x140558a10
namespace f4m_140558a10 {
struct Entry
{
    void*   m_pField0;
    void*   m_pField8;
    uint8_t m_auGap10[8];
};

struct Self
{
    uint8_t m_auGap00[0x68];
    Entry   m_kEntries[3];
};

int FUN_140558a10(Self* self)
{
    int count = 0;
    for (int i = 0; i < 3; ++i)
    {
        Entry* p = &self->m_kEntries[i];
        if (p->m_pField0 && p->m_pField8)
            break;
        ++count;
    }
    return count;
}
}   // namespace f4m_140558a10

// @f4 0x140558a50
namespace f4m_140558a50 {
// Minimal view of TESWordOfPower/TESForm; only the flag byte is needed.
// iFormFlags sits at +0x10; byte 2 of it is the "known" bit. (src: PDB 1.10.155)
struct WordFlagView
{
    char pad[0x12];
    unsigned char knownFlag : 1;  // BYTE2 of TESForm::iFormFlags
    unsigned char : 7;
};

// src: PDB 1.10.155 - TESShout::Variation
struct TESShoutVariation
{
    WordFlagView* pWord;  // +0x00
    void* pSpell;         // +0x08
    float fRecoveryTime;  // +0x10
};  // size 0x18

struct TESShoutView
{
    char pad[0x68];
    TESShoutVariation pVariationsA[3];  // +0x68
};

// TESShout::GetKnown  // src: PDB 1.10.155
bool GetKnown(TESShoutView* self)
{
    unsigned int index = 0;
    TESShoutVariation* current = self->pVariationsA;
    do
    {
        if (current->pWord != nullptr)
        {
            WordFlagView* word = self->pVariationsA[index].pWord;
            return word->knownFlag;
        }
        ++index;
        ++current;
    } while (index < 3);
    return false;
}
}   // namespace f4m_140558a50

// @f4 0x140558a80
namespace f4m_140558a80 {
class BGSLocalizedString
{
public:
    // src: PC_PDB_2019 0x1401b2e10
    const char* QString() const;

    uint64_t data;
};

class TESForm
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual bool Unk1B();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

class TESWordOfPower : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    BGSLocalizedString fullName;
};

class TESShout
{
public:
    struct Variation
    {
        TESWordOfPower* word;
        uint64_t unk08;
        uint64_t unk10;
    };

    bool BuildWordDisplayString(char* buffer, uint32_t bufferSize);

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
    uint64_t unk60;
    Variation variations[3];
};

// src: PC_PDB_2019 0x140558a80
bool TESShout::BuildWordDisplayString(char* buffer, uint32_t bufferSize)
{
    bool result = false;
    bool needSeparator = false;
    buffer[0] = 0;

    int wordCount = 0;
    for (int64_t i = 0; i < 3; ++i)
    {
        TESWordOfPower* word = variations[i].word;
        if (word && !word->Unk1B())
            break;
        ++wordCount;
    }

    for (int i = 0; i <= wordCount - 1; ++i)
    {
        if (needSeparator)
            strcat_s(buffer, bufferSize, " ");
        TESWordOfPower* word = variations[i].word;
        if (word)
        {
            const char* name = word->fullName.QString();
            if (name)
            {
                strcat_s(buffer, bufferSize, name);
                needSeparator = true;
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140558a80

// @f4 0x140558bd0
namespace f4m_140558bd0 {
// FUN_140558bd0: the pointer at +0xA0 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_140558bd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    void*    value;  // A0
};

Inner_140558bd0* FUN_14006b2a0();

void* FUN_140558bd0()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_140558bd0

// @f4 0x140558bf0
namespace f4m_140558bf0 {
// src: RTTI .?AVTESShout@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESShout {
public:
    virtual void FUN_140558bf0();  // vtable slot 8
};

// Does nothing in this class.
void TESShout::FUN_140558bf0()
{
}
}   // namespace f4m_140558bf0

// @f4 0x140558c00
namespace f4m_140558c00 {
uint64_t FUN_140078140(uint64_t);

void FUN_140558c00(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x70;
    uint64_t loopValue2 = static_cast<uint64_t>(3);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            FUN_140078140(value191);
        }
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_140558c00

// @f4 0x140558c40
namespace f4m_140558c40 {
uint64_t FUN_140078340(uint64_t, uint8_t);

void FUN_140558c40(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x70;
    uint64_t loopValue2 = static_cast<uint64_t>(3);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            FUN_140078340(value191, 1);
        }
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_140558c40

// @f4 0x140558c80
namespace f4m_140558c80 {
namespace Rumble
{
    enum RUMBLE_TYPE
    {
        RUMBLE_TYPE_LIGHT = 0,
        RUMBLE_TYPE_HEAVY = 1,
        RUMBLE_TYPE_COUNT
    };

    void AddDiscreteRumble(RUMBLE_TYPE eType, float afStrength, float afDuration);
}

struct TESShout
{
    enum VariationID
    {
        VARIATION_IDLE = 0,
        VARIATION_ETERNAL = 1,
        VARIATION_BLOOD = 2
    };

    // src: PC_PDB_2019 0x140558c80
    static void Rumble(VariationID aeVariation);
};

extern "C" const float DAT_1437113a8;
extern "C" const float DAT_1437113c0;
extern "C" const float DAT_143711438;
extern "C" const float DAT_143711450;

extern "C" const float DAT_1437113d8;
extern "C" const float DAT_1437113f0;
extern "C" const float DAT_143711468;
extern "C" const float DAT_143711480;

extern "C" const float DAT_143711408;
extern "C" const float DAT_143711420;
extern "C" const float DAT_143711498;
extern "C" const float DAT_1437114b0;

void TESShout::Rumble(VariationID aeVariation)
{
    float fStrength = 0.0f;
    float fDuration = 0.0f;
    float fStrength2 = 0.0f;
    float fDuration2 = 0.0f;

    switch (aeVariation)
    {
    case VARIATION_IDLE:
        fStrength = DAT_1437113a8;
        fDuration = DAT_1437113c0;
        fStrength2 = DAT_143711438;
        fDuration2 = DAT_143711450;
        break;
    case VARIATION_ETERNAL:
        fStrength = DAT_1437113d8;
        fDuration = DAT_1437113f0;
        fStrength2 = DAT_143711468;
        fDuration2 = DAT_143711480;
        break;
    case VARIATION_BLOOD:
        fStrength = DAT_143711408;
        fDuration = DAT_143711420;
        fStrength2 = DAT_143711498;
        fDuration2 = DAT_1437114b0;
        break;
    }

    fStrength = (fStrength > 1.0f) ? 1.0f : ((0.0f <= fStrength) ? fStrength : 0.0f);
    fStrength2 = (fStrength2 > 1.0f) ? 1.0f : ((0.0f <= fStrength2) ? fStrength2 : 0.0f);

    if (fStrength > 0.0f && fDuration > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::RUMBLE_TYPE_LIGHT, fStrength, fDuration);

    if (fStrength2 > 0.0f && fDuration2 > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::RUMBLE_TYPE_HEAVY, fStrength2, fDuration2);
}
}   // namespace f4m_140558c80

// @f4 0x140558d90
namespace f4m_140558d90 {
// A reference-counted localized string (the word text storage).
// src: PC_PDB_2019 (BSFixedStringCS / detail::BSFixedString<char,0>)
class BSFixedStringCS {
public:
    const char* m_pData;   // +0x00
};

// One localized shout word.  src: reasoned layout (the text at +0x30)
struct TESShoutWord {
    uint8_t m_pad000[0x30];
    BSFixedStringCS m_text;   // +0x30
};

// One variation slot: a pointer to the word record (24-byte stride).
// src: reasoned layout
struct Variation {
    TESShoutWord* pWord;      // +0x00
    uint8_t m_pad008[16];
};

// src: PC_PDB_2019 0x140558d90 (TESShout)
class TESShout {
public:
    enum VariationID {
        kVariation0 = 0
    };

    const char* GetWordText(VariationID aeVariation, unsigned int* apStringLength) const;

    uint8_t m_pad000[0x68];
    Variation pVariationsA[3];   // +0x68
};

// Localized length / text after the <ID=…> marker.
// src: traced callees 0x1401b2eb0 / 0x1401b2e10
extern "C" unsigned int FUN_1401b2eb0(const BSFixedStringCS* apString);
extern "C" const char* FUN_1401b2e10(const BSFixedStringCS* apString);

// Returns the word's text, optionally reporting its length.
//
// The positive guard is load-bearing: `if (pWord) { …; return tailcall; }
// return 0;` lays the null return out at the end (a cold `xor eax,eax`
// block), which is the game's `test rcx,rcx; je <zero-block>` layout.
const char* TESShout::GetWordText(VariationID aeVariation, unsigned int* apStringLength) const
{
    const Variation& var = pVariationsA[aeVariation];
    if (var.pWord)
    {
        if (apStringLength)
            *apStringLength = FUN_1401b2eb0(&var.pWord->m_text);

        return FUN_1401b2e10(&var.pWord->m_text);
    }
    return 0;
}
}   // namespace f4m_140558d90

// @f4 0x140558f10
namespace f4m_140558f10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140558f10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140558f10

// @f4 0x140558f90
namespace f4m_140558f90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140558f90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140558f90
