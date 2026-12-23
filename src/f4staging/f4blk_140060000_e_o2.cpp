// src/f4staging/f4blk_140060000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x14006e150
namespace f4m_14006e150 {
extern "C" {
bool __fastcall FUN_140044040(void* self, const char* str, size_t minSize);
}

struct BSStringT_14006e150 {
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_14006e150& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x14006e150
BSStringT_14006e150& BSStringT_14006e150::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            FUN_140044040(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            FUN_140044040(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_14006e150

// @f4 0x14006e420
namespace f4m_14006e420 {
// A string with its length cached in 16 bits; 0xFFFF means it must be measured.
struct CachedString14006e420 {
    const char* text;
    uint16_t length;
};

// The length of the string.
size_t FUN_14006e420(CachedString14006e420* string)
{
    if (string->length == 0xFFFF)
        return (uint32_t)strlen(string->text);
    return string->length;
}
}   // namespace f4m_14006e420

// @f4 0x14006e450
namespace f4m_14006e450 {
struct Object;

struct Object
{
    uint8_t pad0[0x198];
    unsigned char m8; // +0x8
};

void FUN_1401b2e10(void*);

void FUN_14006e450(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m8);
}
}   // namespace f4m_14006e450

// @f4 0x14006e460
namespace f4m_14006e460 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_14006e460(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14006e460

// @f4 0x14006e470
namespace f4m_14006e470 {
// FUN_14006e470: float getter at offset 0x18.
// src: reasoned â€” movss getter shape.
struct Self14006e470 {
    void* f00;
    void* f08;
    void* f10;
    float value;
};
float FUN_14006e470(Self14006e470* self) { return self->value; }
}   // namespace f4m_14006e470

// @f4 0x14006e480
namespace f4m_14006e480 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    unsigned int unk170;
};

unsigned int FUN_14006e480(C* self)
{
    return self->unk170;
}
}   // namespace f4m_14006e480

// @f4 0x14006e490
namespace f4m_14006e490 {
class BSString;
int FUN_14006e520(BSString* output, const char* format, va_list args);

// src: the callee formats the argument list and assigns the result to the output string.
int FormatBSString(BSString* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = FUN_14006e520(output, format, args);
    va_end(args);
    return length;
}
}   // namespace f4m_14006e490

// @f4 0x14006e520
namespace f4m_14006e520 {
extern "C" void FUN_140044040(void* output, const char* text, bool flag);

// src: reasoned name
int PrintFormattedV(void* output, char* format, va_list args)
{
    char buffer[0x1000];

    if (strlen(format) > sizeof(buffer))
        format[sizeof(buffer) - 1] = '\0';

    int result = vsprintf_s(buffer, sizeof(buffer), format, args);
    FUN_140044040(output, buffer, false);
    return result;
}
}   // namespace f4m_14006e520

// @f4 0x14006e5a0
namespace f4m_14006e5a0 {
extern "C" void* memset(void*, int, size_t);
void* ourMemset(void* p, int v, size_t n) { void* q = memset(p, v, n); return p; }
}   // namespace f4m_14006e5a0

// @f4 0x14006e5e0
namespace f4m_14006e5e0 {
// src: PC_PDB_2019 0x14006e5e0
struct TESForm {
    TESForm();
    virtual void Unknown();
    uint8_t reserved[0x1a - 8];
    uint8_t formType;
    uint8_t reserved2[0x20 - 0x1b];
};

struct BGSLocalizedString {
    BGSLocalizedString();
    void* data;
};

struct TESFullName {
    virtual void Unknown();
    BGSLocalizedString name;
};

struct BGSMenuDisplayObject {
    BGSMenuDisplayObject();
    virtual void Unknown();
    uint8_t reserved[8];
};

struct BaseFormComponent {
    virtual void Unknown();
};

struct IKeywordFormBase {
    virtual void Unknown();
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase {
    BGSKeywordForm();
    uint8_t reserved[16];
};

struct TESCondition {
    TESCondition();
    uint64_t reserved;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator); // 0x141b10fd0
void FUN_141b10d00(BSTArrayBase* base);               // 0x141b10d00

class EffectSetting;
struct EffectSetting_CounterEffects : BSSimpleList<EffectSetting*> {
    EffectSetting_CounterEffects() { this->m_item = nullptr; this->m_pkNext = nullptr; }
};

struct EffectSetting_SoundPairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    EffectSetting_SoundPairArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    struct EffectSettingData {
        EffectSettingData();
        uint8_t reserved[0x100];
    };

    EffectSetting();

    virtual void Unknown();

    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    EffectSettingData data;
    EffectSetting_CounterEffects counterEffects;
    EffectSetting_SoundPairArray EffectSounds;
    BGSLocalizedString strMagicItemDescription;
    int iEffectLoadedCount;
    int iAssociatedItemLoadedCount;
    TESCondition Conditions;
};

// src: PC_PDB_2019 0x14006e5e0
EffectSetting::EffectSetting()
    : pFilterValidationFunction(nullptr),
      pFilterValidationItem(nullptr),
      iEffectLoadedCount(0),
      iAssociatedItemLoadedCount(0) {
    formType = 0x15;
}
}   // namespace f4m_14006e5e0

// @f4 0x14006e6d0
namespace f4m_14006e6d0 {
// EffectSetting::~EffectSetting  // src: PDB 1.10.155

extern const unsigned char DAT_142c4bf38[];
extern const unsigned char DAT_142c4e328[];
extern const unsigned char DAT_142c4e588[];
extern const unsigned char DAT_142c4e5d8[];
extern const unsigned char DAT_142c4e628[];
extern const unsigned char DAT_142c4e670[];

extern "C" {
void FUN_1400713e0(void*);   // BSSimpleList<EffectSetting*>::~BSSimpleList
void FUN_140140f30(void*);   // BGSKeywordForm::~BGSKeywordForm
void FUN_140142110(void*);   // BGSMenuDisplayObject::~BGSMenuDisplayObject
void FUN_140152030(void*);   // TESForm::~TESForm
void FUN_14072aa20(void*);   // TESCondition::~TESCondition
void FUN_14072aec0(void*);   // TESCondition::ClearAllConditionItems
void FUN_141b10fc0(void*);   // BSTArrayBase::~BSTArrayBase
void FUN_141b111f0(void*);   // BSTArrayHeapAllocator::Deallocate
void FUN_141b11250(void*);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void FUN_141b427e0(void*);   // BSFixedStringCS::~BSFixedStringCS
}

struct TESCondition {
    char data[8];
};

struct SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct EffectSetting {
    const unsigned char* TESForm_vftable;      // 0x00
    char pad08[0x18];                          // 0x08
    const unsigned char* TESFullName_vftable;  // 0x20
    void* strFullName;                         // 0x28
    const unsigned char* MenuDisplay_vftable;  // 0x30
    char pad38[8];                             // 0x38
    const unsigned char* KeywordForm_vftable;  // 0x40
    const unsigned char* KeywordForm_vftable2; // 0x48
    char pad50[0x120];                         // 0x50
    char counterEffects[0x10];                 // 0x170
    SoundPairArray EffectSounds;               // 0x180
    void* strMagicItemDescription;             // 0x198
    char pad1a0[8];                            // 0x1a0
    TESCondition Conditions;                   // 0x1a8

    void Destroy(int bDelete);  // EffectSetting::~EffectSetting  // src: PDB 1.10.155
};

void EffectSetting::Destroy(int bDelete)
{
    (void)bDelete;
    EffectSetting* pObj = this;

    pObj->TESForm_vftable = DAT_142c4e328;
    pObj->TESFullName_vftable = DAT_142c4e588;
    pObj->MenuDisplay_vftable = DAT_142c4e5d8;
    pObj->KeywordForm_vftable = DAT_142c4e628;
    pObj->KeywordForm_vftable2 = DAT_142c4e670;

    SoundPairArray* sounds = &pObj->EffectSounds;
    if (sounds->data != nullptr)
    {
        FUN_141b111f0(sounds);
        sounds->size = 0;
    }

    FUN_14072aec0(&pObj->Conditions);
    FUN_14072aa20(&pObj->Conditions);
    FUN_141b427e0(&pObj->strMagicItemDescription);

    if (sounds->data != nullptr)
    {
        FUN_141b111f0(sounds);
        sounds->size = 0;
    }
    FUN_141b10fc0(static_cast<BSTArrayBase*>(sounds));
    FUN_141b11250(sounds);

    FUN_1400713e0(&pObj->counterEffects[0]);
    FUN_140140f30(&pObj->KeywordForm_vftable);
    FUN_140142110(&pObj->MenuDisplay_vftable);
    FUN_141b427e0(&pObj->strFullName);

    pObj->TESFullName_vftable = DAT_142c4bf38;
    FUN_140152030(pObj);
}
}   // namespace f4m_14006e6d0

// @f4 0x14006e7f0
namespace f4m_14006e7f0 {
// src: RTTI (EffectSetting, vtable slot 9). Loads a magic effect record from
// the plugin file: reads every chunk, converts old actor value indexes,
// collects counter effects and the effect's sounds.

class TESFile
{
public:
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

class ScrapHeap;
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void  FUN_141b0f450(MemoryManager* manager, int* initState);
void* FUN_141b13f70(ScrapHeap* heap, uint64_t size, uint32_t align);
void  FUN_141b14580(ScrapHeap* heap, void* memory);


class TESForm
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

    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void FUN_140154230(TESFile* file);
    void FUN_1401544d0(TESFile* file);
    void FUN_140154520(TESFile* file);
    void FUN_140153e00(uint32_t value);

    uint64_t unk08;
    uint32_t flags;              // +0x10
    uint32_t formID;             // +0x14
    uint64_t unk18;
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class EffectSetting;

struct CounterEffectNode
{
    EffectSetting* item;
    CounterEffectNode* next;
};

struct SoundPair
{
    uint32_t type;
    uint32_t pad04;
    void* sound;                 // +0x08
};

struct SoundArray
{
    SoundPair* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;               // +0x10
    uint32_t pad14;
};

struct KeywordPart
{
    void FUN_1401410d0(TESFile* file);
    uint64_t unk00[6];
};

struct EffectSettingData
{
    uint8_t  unk00[0x20];
    uint16_t counterEffectCount; // +0x20
    uint8_t  unk22[0xde];
};

struct FileDataHeader
{
    uint64_t value;
};

struct EffectSettingFileData
{
    FileDataHeader header;
    uint32_t unk08;
    uint32_t secondaryValue;     // +0x0c
    uint32_t primaryValue;       // +0x10
    uint8_t  unk14[0x30];
    uint32_t resistValue;        // +0x44
    uint8_t  unk48[0x10];
    uint32_t skillValue;         // +0x58
    uint8_t  unk5c[0x3c];
};

class EffectSetting : public TESForm, public TESFullName
{
public:
    bool FUN_14006e7f0(TESFile* file);

    uint64_t unk30;
    uint64_t debrisValue;        // +0x38
    KeywordPart keywords;        // +0x40
    EffectSettingData data;      // +0x70
    CounterEffectNode counterEffects;  // +0x170
    SoundArray sounds;           // +0x180
    uint64_t description[2];     // +0x198
    uint64_t conditions[2];      // +0x1a8
};

int32_t  FUN_1401312a0(TESFile* file);
int32_t  FUN_1401316e0(TESFile* file);
bool     FUN_140131730(TESFile* file);
bool     FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void     FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void     FUN_141b0ed40(ScrapBuffer* buffer);
void     FUN_140051400(void* objectTemplate, TESFile* file);
void     FUN_140159870(TESFullName* fullName, TESFile* file);
void     FUN_1401b30b0(void* description, TESFile* file);
void     FUN_14072aa30(void* conditions, TESFile* file);
TESForm* FUN_14069b3a0(uint32_t index);
TESForm* FUN_140152c90(uint32_t formID);
void     FUN_140070580(EffectSettingFileData* source, EffectSettingData* dest);
void     FUN_140070bd0(TESFile* file, SoundPair* pairs, uint32_t count);
void     FUN_140071850(SoundArray* sounds, SoundPair* pair);

static inline uint32_t ValueFormID(uint32_t index)
{
    TESForm* form = FUN_14069b3a0(index);
    if (form)
        return form->formID;
    return 0;
}

bool EffectSetting::FUN_14006e7f0(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x15)
        return false;
    FUN_140154520(file);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 'DAMV':
            FUN_140154230(file);
            break;
        case 'BODM':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                debrisValue = value;
            }
            break;
        case 'ATAD':
            {
                EffectSettingFileData fileData;
                fileData.header = FileDataHeader();
                FUN_1401317f0(file, &fileData, sizeof(fileData));
                memset(&data, 0, sizeof(data));
                if (file->version < 0x4e) {
                    fileData.resistValue = ValueFormID(fileData.resistValue);
                    fileData.skillValue = ValueFormID(fileData.skillValue);
                    fileData.primaryValue = ValueFormID(fileData.primaryValue);
                    fileData.secondaryValue = ValueFormID(fileData.secondaryValue);
                }
                FUN_140070580(&fileData, &data);
                FUN_140153e00(0);
            }
            break;
        case 'ADTC':
            FUN_14072aa30(conditions, file);
            break;
        case 'DDNS':
            {
                uint32_t count = file->chunkSize >> 3;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                SoundPair* pairs = (SoundPair*)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), uint64_t(count) << 4, 8);
                FUN_140070bd0(file, pairs, count);
                for (uint32_t i = 0; i < count; ++i) {
                    uint32_t size = sounds.size;
                    void* found = 0;
                    uint32_t j = 0;
                    while (!found) {
                        if (j >= size)
                            break;
                        if (sounds.data[j].type == pairs[i].type)
                            found = sounds.data[j].sound;
                        ++j;
                    }
                    if (!found)
                        FUN_140071850(&sounds, &pairs[i]);
                }
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), pairs);
            }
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
        case 'ECSE':
            {
                uint32_t formID;
                FUN_1401317f0(file, &formID, 4);
                TESForm::AddCompileIndex(formID, file);
                EffectSetting* effect = dynamic_cast<EffectSetting*>(FUN_140152c90(formID));
                if (effect) {
                    CounterEffectNode* list = &counterEffects;
                    if (list->item) {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        CounterEffectNode* node = (CounterEffectNode*)DAT_1438cc980.Allocate(sizeof(CounterEffectNode), 0, false);
                        if (node) {
                            EffectSetting* first = list->item;
                            node->next = 0;
                            node->item = first;
                        } else {
                            node = 0;
                        }
                        node->next = list->next;
                        list->next = node;
                        list->item = effect;
                    } else {
                        list->item = effect;
                    }
                    uint32_t total = 0;
                    for (CounterEffectNode* n = &counterEffects; n; n = n->next) {
                        if (n->item)
                            ++total;
                    }
                    data.counterEffectCount = (uint16_t)total;
                }
            }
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
        case 'MAND':
            FUN_1401b30b0(description, file);
            break;
        case 'LLUF':
            FUN_140159870(static_cast<TESFullName*>(this), file);
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PCTS':
            FUN_1401544d0(file);
            break;
        case 'ZISK':
            keywords.FUN_1401410d0(file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_14006e7f0

// @f4 0x14006ed90
namespace f4m_14006ed90 {
struct PluginFile;
struct SoundDescriptor;

class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t formType;
};

class TESObjectLIGH : public TESForm {};
class TESEffectShader : public TESForm {};
class BGSExplosion : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSDualCastData : public TESForm {};
class BGSReferenceEffect : public TESForm {};
class SpellItem : public TESForm {};
class BGSPerk : public TESForm {};
class TESImageSpaceModifier : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSProjectile : public TESForm {
public:
    char projectileData[0xa0];
    uint32_t projectileFlags;
};

PluginFile* FUN_140153690(TESForm* form, int index);
void FUN_1401549f0(uint32_t* id, PluginFile* file);
TESForm* FUN_140152c90(uint32_t id);
SoundDescriptor* FUN_14082f6b0(uint32_t id);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId)
        {
            FUN_1401549f0(&formId, FUN_140153690(owner, -1));
            form = dynamic_cast<T*>(FUN_140152c90(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

bool FUN_14006c3c0(uint32_t archetype, uint32_t attribute);
ActorValueInfo* FUN_14006c3a0(uint32_t archetype);
struct Conditions;
void FUN_14072aae0(Conditions*, TESForm* owner);
void FUN_140153d70(TESForm* form, bool linked);

struct EffectSound {
    uint32_t stage;
    FormLink<SoundDescriptor> descriptor;
};

struct SoundList {
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
    EffectSound& operator[](uint32_t index) {
        return static_cast<EffectSound*>(storage.data)[index];
    }
    void Remove(uint32_t index) {
        if (base.size == 1) {
            if (storage.data) base.size = 0;
        } else {
            base.MoveItems(storage.data, index, index + 1, base.size - index - 1, sizeof(EffectSound));
            --base.size;
        }
    }
};

struct Conditions { void* head; };

class EffectSetting : public TESForm {
public:
    char formComponents[0x50];
    uint32_t effectFlags;
    float baseCost;
    FormLink<TESForm> associatedForm;
    FormLink<ActorValueInfo> magicSkill;
    FormLink<ActorValueInfo> resistance;
    uint64_t costSettings;
    FormLink<TESObjectLIGH> light;
    uint64_t taperSettings;
    FormLink<TESEffectShader> hitShader, enchantShader;
    char castingSettings[0x18];
    uint32_t archetype;
    uint32_t castingFlags;
    FormLink<ActorValueInfo> primaryValue;
    FormLink<BGSProjectile> projectile;
    FormLink<BGSExplosion> explosion;
    uint64_t deliverySettings;
    FormLink<ActorValueInfo> secondaryValue;
    FormLink<BGSArtObject> castingArt, hitArt;
    FormLink<BGSImpactDataSet> impactSet;
    uint64_t skillSettings;
    FormLink<BGSDualCastData> dualCast;
    uint64_t dualCastSettings;
    FormLink<BGSArtObject> enchantArt;
    FormLink<BGSReferenceEffect> hitReferenceEffect, enchantReferenceEffect;
    FormLink<SpellItem> equipAbility;
    FormLink<TESImageSpaceModifier> imageSpace;
    FormLink<BGSPerk> perk;
    char effectParameters[0x20];
    SoundList sounds;
    char effectDescription[0x10];
    Conditions conditions;
};

void FUN_14006ed90(EffectSetting* effect) {
    if (effect->IsDeleted())
        return;

    uint32_t id = effect->associatedForm.id;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(effect, -1));
        effect->associatedForm.form = FUN_140152c90(id);
    }
    effect->light.Resolve(effect, id);
    effect->hitShader.Resolve(effect, id);
    effect->enchantShader.Resolve(effect, id);
    effect->projectile.Resolve(effect, id);
    if (effect->projectile.form && (effect->projectile.form->projectileFlags & 0x200000))
        effect->effectFlags |= 0x2000000;
    else
        effect->effectFlags &= ~0x2000000;
    effect->explosion.Resolve(effect, id);
    effect->castingArt.Resolve(effect, id);
    effect->hitArt.Resolve(effect, id);
    effect->enchantArt.Resolve(effect, id);

    for (uint32_t i = 0; i < effect->sounds.base.size; ++i) {
        EffectSound& sound = effect->sounds[i];
        id = sound.descriptor.id;
        if (id) {
            FUN_1401549f0(&id, FUN_140153690(effect, -1));
            sound.descriptor.form = FUN_14082f6b0(id);
            if (!sound.descriptor.form) {
                effect->sounds.Remove(i);
                --i;
            }
        }
    }

    effect->impactSet.Resolve(effect, id);
    effect->dualCast.Resolve(effect, id);
    effect->hitReferenceEffect.Resolve(effect, id);
    effect->enchantReferenceEffect.Resolve(effect, id);
    effect->equipAbility.Resolve(effect, id);
    effect->perk.Resolve(effect, id);
    effect->imageSpace.Resolve(effect, id);
    effect->primaryValue.Resolve(effect, id);
    effect->secondaryValue.Resolve(effect, id);
    effect->resistance.Resolve(effect, id);
    effect->magicSkill.Resolve(effect, id);

    if (FUN_14006c3c0(effect->archetype, 2) && !effect->primaryValue.form)
        effect->primaryValue.form = FUN_14006c3a0(effect->archetype);
    if (effect->archetype == 0x11)
        effect->effectFlags |= 0x40000;
    else
        effect->effectFlags &= ~0x40000;
    FUN_14072aae0(&effect->conditions, effect);
    FUN_140153d70(effect, true);
}
}   // namespace f4m_14006ed90
