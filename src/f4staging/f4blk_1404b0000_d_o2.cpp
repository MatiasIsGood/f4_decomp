// src/f4staging/f4blk_1404b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "TESForm.h"
#include <new>

// @f4 0x1404bd050
namespace f4m_1404bd050 {
// Four vtable/data addresses via the DAT form (claim 155/178 rule).
extern char DAT_142c91db8;      // ??_7BGSSoundCategory@@6B@
extern char DAT_142c92018;      // unnamed 2nd slot
extern char DAT_142c91d28;      // ??_7BSISoundCategory@@6B@
extern char DAT_142c4bf38;      // ??_7BaseFormComponent@@6B@

extern void FUN_141b427e0(void*);
extern void FUN_140152030(void*);

// Stand-in (Q5 flagged until include/ has the class).
struct Cls1404bd050 {
    void* v00;              // +0x00 BGSSoundCategory vtable
    char pad1[0x18];        // Q4 debt (0x08-0x1f)
    void* v20;              // +0x20 (written twice: 2nd slot, then BaseFormComponent)
    char member[8];         // +0x28 sub object (ctor placeholder)
    void* v30;              // +0x30 BSISoundCategory vtable
};

void FUN_1404bd050(Cls1404bd050* p1)
{
    p1->v00 = &DAT_142c91db8;
    p1->v20 = &DAT_142c92018;
    p1->v30 = &DAT_142c91d28;
    FUN_141b427e0(p1->member);
    p1->v20 = &DAT_142c4bf38;
    FUN_140152030(p1);
}
}   // namespace f4m_1404bd050

// @f4 0x1404bd0b0
namespace f4m_1404bd0b0 {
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
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_VNAM = 0x4D414E56,
    CHUNK_UNAM = 0x4D414E55,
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
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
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

class BGSSoundCategory;
class TESGlobal;

// The engine-side sound category.  src: modding community (BSISoundCategory)
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    bool Load(TESFile* file);

    BGSSoundCategory* m_parentCategory;     // 38
    TESGlobal* m_menuSlider;                // 40
    uint8_t pad48[0x54 - 0x48];
    uint32_t m_cnam;                        // 54
    uint8_t pad58[0x5c - 0x58];
    float m_minFrequencyMult;               // 5c
    uint32_t m_flags;                       // 60
    uint8_t pad64[0x72 - 0x64];
    uint16_t m_staticVolumeMult;            // 72
    uint16_t m_defaultMenuValue;            // 74
};

// src: RTTI (BGSSoundCategory vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSSoundCategory::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x86)
        return false;
    FUN_140154520(file);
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
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_flags, 4);
            break;
        case CHUNK_CNAM:
            file->FUN_1401317f0(&m_cnam, 4);
            break;
        case CHUNK_MNAM:
            file->FUN_1401317f0(&m_minFrequencyMult, 4);
            break;
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_parentCategory = (BGSSoundCategory*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ONAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_menuSlider = (TESGlobal*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM: {
            float volume = 0.0f;
            file->FUN_1401317f0(&volume, 4);
            m_staticVolumeMult = (uint16_t)(volume * 65535.0f);
            break;
        }
        case CHUNK_VNAM:
            file->FUN_1401317f0(&m_staticVolumeMult, 2);
            break;
        case CHUNK_UNAM:
            file->FUN_1401317f0(&m_defaultMenuValue, 2);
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
}   // namespace f4m_1404bd0b0

// @f4 0x1404bd420
namespace f4m_1404bd420 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiID);
    void SetInitialized(bool abInit);

    bool IsInitialized() const {
        return static_cast<uint8_t>(uiFormFlags >> 3) & 1;
    }

    uint8_t pad08[0x08];
    uint32_t uiFormFlags;
    uint8_t pad14[0x0C];
};

class TESFullName {
public:
    virtual ~TESFullName();
    uint8_t pad08[0x08];
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    virtual void InitItemImpl();

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
    unsigned short usStaticMult;
    unsigned short usDefaultMenuValue;
};

// src: PC_PDB_2019 0x1404bd420
void BGSSoundCategory::InitItemImpl() {
    if (!IsInitialized()) {
        unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pParentCategory));
        if (uiID) {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pParentCategory = dynamic_cast<BGSSoundCategory*>(TESForm::GetFormByNumericID(uiID));
        }

        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pSliderCategory));
        if (uiID) {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pSliderCategory = dynamic_cast<BGSSoundCategory*>(TESForm::GetFormByNumericID(uiID));
        }

        SetInitialized(true);
    }
}
}   // namespace f4m_1404bd420

// @f4 0x1404bd4f0
namespace f4m_1404bd4f0 {
// Sets a sound category form's data to its defaults: no parent or slider category, full compression multiplier 1,
// minimum frequency multiplier 0.1, no app flags, static multiplier and default menu value 0xFFFF.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// src: RTTI (BGSSoundCategory)
class BGSSoundCategory
{
public:
    void FUN_1404bd4f0();

    unsigned char unknown000[0x38];
    BGSSoundCategory* parentCategory;
    BGSSoundCategory* sliderCategory;
    float volumeMult;
    float snapshotMult;
    float currCompressionMult;
    float fullyCompressedMult;
    float frequencyMult;
    float minFrequencyMult;
    uint32_t appFlags;
    uint16_t attenuation[6];
    uint16_t stateFlags;
    uint16_t staticMult;
    uint16_t defaultMenuValue;
};

void BGSSoundCategory::FUN_1404bd4f0()
{
    parentCategory = 0;
    sliderCategory = 0;
    fullyCompressedMult = 1.0f;
    minFrequencyMult = 0.1f;
    appFlags = 0;
    staticMult = 0xFFFF;
    defaultMenuValue = 0xFFFF;
}
}   // namespace f4m_1404bd4f0

// @f4 0x1404bd520
namespace f4m_1404bd520 {
class TESForm
{
public:
	virtual ~TESForm();

	unsigned char pad08[0x20 - 8];
};

class TESFullName
{
public:
	virtual ~TESFullName();

	unsigned char pad08[0x10 - 8];
};

class BSISoundCategory
{
public:
	virtual ~BSISoundCategory();
	virtual bool Matches(const BSISoundCategory* apToCheck, bool abExclusive) const;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
	virtual bool Matches(const BSISoundCategory* apToCheck, bool abExclusive) const;

	BGSSoundCategory* pParentCategory;
};

// src: PC_PDB_2019 0x1404bd520
bool BGSSoundCategory::Matches(const BSISoundCategory* apToCheck, bool abExclusive) const
{
	return this == apToCheck || (!abExclusive && pParentCategory && pParentCategory->Matches(apToCheck, false));
}
}   // namespace f4m_1404bd520

// @f4 0x1404bd570
namespace f4m_1404bd570 {
// addr: 0x1404bd570
// src: reasoned from field usage (volume product over a parent chain)

extern "C" const float DAT_142c92198;

// One link in the chain of parent categories.
struct SoundCategoryLink_1404bd570
{
    char pad0[0x38];
    SoundCategoryLink_1404bd570* pNext;
    char pad1[0x0c];
    float fVolume;
    char pad2[0x22];
    unsigned short usValue;
};

// Data reached through the snapshot pointer.
struct SoundSnapshotData_1404bd570
{
    char pad0[0x48];
    float fVolume;
};

struct SoundCategory_1404bd570
{
    char pad0[8];
    SoundCategoryLink_1404bd570* pParents;
    SoundSnapshotData_1404bd570* pSnapshotData;
    float fDefaultVolume;
    float fVolumeScale;
    float fFinalMultiplier;
    char pad1[0x1e];
    unsigned short usCategoryValue;

    float FUN_1404bd570() const;
};

float SoundCategory_1404bd570::FUN_1404bd570() const
{
    float volume = (float)usCategoryValue * DAT_142c92198 * fVolumeScale;
    for (SoundCategoryLink_1404bd570* link = pParents; link != nullptr; link = link->pNext)
        volume *= (float)link->usValue * DAT_142c92198 * link->fVolume;

    float base = pSnapshotData != nullptr ? pSnapshotData->fVolume : fDefaultVolume;
    return base * fFinalMultiplier * volume;
}
}   // namespace f4m_1404bd570

// @f4 0x1404bd5f0
namespace f4m_1404bd5f0 {
uint64_t FUN_1404be1a0(uint64_t, uint64_t);

extern unsigned char DAT_1459d9bd0[];

void FUN_1404bd5f0(uint64_t arg1, float arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    *reinterpret_cast<float*>(arg1 + 0x18) = arg2;
    if ((static_cast<uint8_t>((value1 >> 1)) & 1) == 0) {
        return;
    }
    localState1.value2 = arg2;
    localState1.value1 = arg1 - 0x30;
    FUN_1404be1a0(reinterpret_cast<uintptr_t>(DAT_1459d9bd0), reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_1404bd5f0

// @f4 0x1404bd630
namespace f4m_1404bd630 {
struct FUN_1404bd630_Node
{
    uint8_t             unk00[0x38];
    FUN_1404bd630_Node* parent; // 0x38
    uint8_t             unk40[0x18];
    float               scale;  // 0x58
};

// Reasoned: this scale (0x28) times the scales of all parents (from 0x08).
struct FUN_1404bd630_Object
{
    float FUN_1404bd630() const;

    uint64_t            unk00;
    FUN_1404bd630_Node* node;  // 0x08
    uint8_t             unk10[0x18];
    float               scale; // 0x28
};

float FUN_1404bd630_Object::FUN_1404bd630() const
{
    float result = scale;
    for (const FUN_1404bd630_Node* n = node; n; n = n->parent)
        result *= n->scale;
    return result;
}
}   // namespace f4m_1404bd630

// @f4 0x1404bd660
namespace f4m_1404bd660 {
// src: RTTI - BGSSoundCategory. This is the sixth virtual slot, so the five before it are
// declared to keep the field offsets.
class BGSSoundCategory
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float unk28;

    void FUN_1404bd660(float value);
};

void BGSSoundCategory::FUN_1404bd660(float value)
{
    unk28 = value;
}
}   // namespace f4m_1404bd660

// @f4 0x1404bd670
namespace f4m_1404bd670 {
// Minimal private layouts, accepted while the shared headers lack them.
struct TESForm {
	virtual ~TESForm();
	void*    sourceFiles;
	unsigned flags;
	unsigned formID;
	void*    pFormExtra;
};

struct TESFullName {
	virtual ~TESFullName();
	const char* name;
};

struct BSISoundCategoryUtils {
	enum FadeType { kFadeIn, kFadeOut };
};

struct BSISoundCategory {
	virtual ~BSISoundCategory();
};

union StateFlags {
	unsigned short all;
	unsigned char  low;
	struct {
		unsigned char muted : 1;
	} bits;
};

struct BGSSoundCategoryData;

// View of the category from its sound-category interface subobject.
struct BGSSoundCategory : public BSISoundCategory {
	typedef BSISoundCategoryUtils::FadeType FadeType;
	BGSSoundCategoryData* pParentCategory;
	BGSSoundCategoryData* pSliderCategory;
	float                 fVolumeMult;
	float                 fSnapshotMult;
	float                 fCurrCompressionMult;
	float                 fFullyCompressedMult;
	float                 fFrequencyMult;
	float                 fMinFrequencyMult;
	unsigned              uiAppFlags;
	unsigned short        usAttenuation[6];
	StateFlags            usStateFlags;

	virtual unsigned short GetCategoryAttenuation(FadeType aeType) const;
};

// Full object layout, used to walk the parent chain.
struct BGSSoundCategoryData : public TESForm, public TESFullName {
	void*                 interfaceVtbl;
	BGSSoundCategoryData* pParentCategory;
	BGSSoundCategoryData* pSliderCategory;
	float                 fVolumeMult;
	float                 fSnapshotMult;
	float                 fCurrCompressionMult;
	float                 fFullyCompressedMult;
	float                 fFrequencyMult;
	float                 fMinFrequencyMult;
	unsigned              uiAppFlags;
	unsigned short        usAttenuation[6];
	StateFlags            usStateFlags;
};

// src: PC_PDB_2019 0x1404bd670
static inline bool TestBit(unsigned short value, unsigned char bit)
{
	return ((value >> bit) & 1) != 0;
}

static inline bool TestBitByte(const unsigned char& value, unsigned char bit)
{
	return ((value >> bit) & 1) != 0;
}

unsigned short BGSSoundCategory::GetCategoryAttenuation(FadeType aeType) const
{
	unsigned total = 0;
	if (aeType < 6) {
		total = usAttenuation[(unsigned)aeType];
	} else if (aeType == 6) {
		if (TestBit(usStateFlags.all, 3) || TestBit(usStateFlags.all, 1) || TestBit(usStateFlags.all, 2) || usStateFlags.bits.muted) {
			total = 4000;
		} else {
			const unsigned short* first = usAttenuation;
			const unsigned short* last = first + 6;
			for (; first != last; ++first)
				total += *first;
			BGSSoundCategoryData* parent = pParentCategory;
			if (total < 4000 && parent) do {
				if (TestBit(parent->usStateFlags.all, 2) || parent->usStateFlags.bits.muted) {
					total = 4000;
					break;
				}
				unsigned i = 0;
				const unsigned short* att = parent->usAttenuation;
				do {
					if (i > 2)
						total += *att;
					++att;
				} while (++i < 6);
				parent = parent->pParentCategory;
			} while (total < 4000 && parent);
		}
	}
	if (total > 10000)
		return 10000;
	return (unsigned short)total;
}
}   // namespace f4m_1404bd670

// @f4 0x1404bd750
namespace f4m_1404bd750 {
// Reasoned: six 16-bit slots at 0x34; sets one when the index is in range.
struct FUN_1404bd750_Object
{
    void FUN_1404bd750(int32_t index, uint16_t value);

    uint8_t  unk00[0x34];
    uint16_t slots[6]; // 0x34
};

void FUN_1404bd750_Object::FUN_1404bd750(int32_t index, uint16_t value)
{
    if (index < 6)
        slots[(uint32_t)index] = value;
}
}   // namespace f4m_1404bd750

// @f4 0x1404bd770
namespace f4m_1404bd770 {
struct ChainNode {
    char pad38[0x38];
    ChainNode* next;
    char pad40[0x30];
    uint8_t flags;
};

struct ChainOwner {
    char pad08[8];
    ChainNode* chain;
    char pad30[0x30];
    uint16_t flags;
};

// Reports whether the owner or any node in its chain is marked.
// src: reasoned name
bool FUN_1404bd770(ChainOwner* self)
{
    uint16_t flags = self->flags;
    uint8_t a = (uint8_t)(flags >> 3);
    uint8_t b = (uint8_t)(flags >> 2);
    bool result = (a & 1) != 0 || (b & 1) != 0;
    ChainNode* node = self->chain;
    while (!result && node != NULL)
    {
        result = ((node->flags >> 2) & 1) != 0;
        node = node->next;
    }
    return result;
}
}   // namespace f4m_1404bd770

// @f4 0x1404bd7b0
namespace f4m_1404bd7b0 {
class BGSLocalizedString {
    const char* data;
};
class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;
};
class BSISoundCategory {
public:
    virtual bool CategoryMute() const = 0;
};
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    virtual bool CategoryMute() const;
    BGSSoundCategory* parent;
    BGSSoundCategory* volumeOverride;
    float settingsVolume;
    float categoryVolume;
    float volumeMultiplier;
    float cnam;
    float runtimeMultiplier;
    float mnam;
    uint32_t fnam;
    uint16_t attenuation[6];
    uint16_t state;
    bool LocallyMuted() const { return (state & 2) != 0; }
    bool Muted() const { return (state & 1) != 0; }
};

// src: PC_PDB_2019 0x1404bd7b0
bool BGSSoundCategory::CategoryMute() const
{
    bool muted = LocallyMuted() || Muted();
    for (const BGSSoundCategory* ancestor = parent; !muted && ancestor; ancestor = ancestor->parent)
        muted = ancestor->Muted();
    return muted;
}
}   // namespace f4m_1404bd7b0

// @f4 0x1404bd7f0
namespace f4m_1404bd7f0 {
class TESForm {
public:
    virtual ~TESForm();
    char formData[24];
};

class TESFullName {
public:
    virtual ~TESFullName();
    char nameData[8];
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
    virtual void SetCategoryPaused(bool abPaused, bool abExclusive) = 0;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    virtual void SetCategoryPaused(bool abPaused, bool abExclusive);

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
};

// src: PC_PDB_2019 0x1404bd7f0
void BGSSoundCategory::SetCategoryPaused(bool abPaused, bool abExclusive)
{
    const unsigned short usFlag = abExclusive ? 8 : 4;
    usStateFlags = abPaused ? (usStateFlags | usFlag) : (usStateFlags & ~usFlag);
}
}   // namespace f4m_1404bd7f0

// @f4 0x1404bd830
namespace f4m_1404bd830 {
struct C { unsigned char pad[0x40]; unsigned short flags; };
void SetCategoryMute(C* self, bool set, bool high) { unsigned short bit = high ? 2 : 1; C* q=self; q->flags = (unsigned short)(set ? (q->flags | bit) : (q->flags & ~bit)); }
}   // namespace f4m_1404bd830

// @f4 0x1404bd860
namespace f4m_1404bd860 {
// src: RTTI for BGSSoundCategory, reasoned maximum along the category chain.
float GetMaximumSoundCategoryValue(const void *category) {
  const uint8_t *object = static_cast<const uint8_t *>(category);
  const uint8_t *node = *reinterpret_cast<const uint8_t *const *>(object + 8);
  float value = *reinterpret_cast<const float *>(object + 0x2C);
  while (node) {
    float candidate = *reinterpret_cast<const float *>(node + 0x5C);
    if (!(value > candidate))
      value = candidate;
    node = *reinterpret_cast<const uint8_t *const *>(node + 0x38);
  }
  return value;
}
}   // namespace f4m_1404bd860

// @f4 0x1404bd890
namespace f4m_1404bd890 {
struct Object_1404bd890
{
    uint32_t FUN_1404bd890() const;

    uint8_t unk00[0x30];
    uint32_t unkBits : 2; // 0x30
    uint32_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_1404bd890::FUN_1404bd890() const
{
    return flag;
}
}   // namespace f4m_1404bd890

// @f4 0x1404bd8a0
namespace f4m_1404bd8a0 {
struct Object_1404bd8a0
{
    uint32_t FUN_1404bd8a0() const;

    uint8_t unk00[0x30];
    uint32_t unkBits : 5; // 0x30
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1404bd8a0::FUN_1404bd8a0() const
{
    return flag;
}
}   // namespace f4m_1404bd8a0

// @f4 0x1404bd8b0
namespace f4m_1404bd8b0 {
// The record that holds this part at 0x30 (virtual 0x1d0).
class FUN_1404bd8b0_Outer
{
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
    virtual void Unk039();    virtual void Run();
};

struct FUN_1404bd8b0_Inner
{
    void FUN_1404bd8b0();
};

void FUN_1404bd8b0_Inner::FUN_1404bd8b0()
{
    reinterpret_cast<FUN_1404bd8b0_Outer*>(reinterpret_cast<char*>(this) - 0x30)->Run();
}
}   // namespace f4m_1404bd8b0

// @f4 0x1404bd8d0
namespace f4m_1404bd8d0 {
// src: reasoned name - the state block whose volume field this sets.
class AudioState
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
};

void FUN_1404bd8d0(AudioState* state, float value)
{
    state->unk48 = value;
}
}   // namespace f4m_1404bd8d0

// @f4 0x1404bd910
namespace f4m_1404bd910 {
struct RegistrationLists;
struct RegistrationEntry;

extern RegistrationLists DAT_1459d9bd0;

void FUN_1404be550(RegistrationLists* lists, RegistrationEntry* entry);
void FUN_1404be780(RegistrationLists* lists, RegistrationEntry* entry);

void FUN_1404bd910(RegistrationEntry* entry, bool registerEntry)
{
    if (registerEntry)
    {
        return FUN_1404be550(&DAT_1459d9bd0, entry);
    }
    return FUN_1404be780(&DAT_1459d9bd0, entry);
}
}   // namespace f4m_1404bd910

// @f4 0x1404bd930
namespace f4m_1404bd930 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void FUN_1404bd930(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1404bd930

// @f4 0x1404bd960
namespace f4m_1404bd960 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* a, const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1404bd960(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key, uint32_t start, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404bd960

// @f4 0x1404bd9b0
namespace f4m_1404bd9b0 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1404bd9b0(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404bd9b0

// @f4 0x1404bda20
namespace f4m_1404bda20 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* a, const BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1404bda20(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404bda20

// @f4 0x1404bda80
namespace f4m_1404bda80 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404bda80(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray& array, BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404bda80

// @f4 0x1404bdae0
namespace f4m_1404bdae0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1404bdae0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1404bdae0

// @f4 0x1404bdb20
namespace f4m_1404bdb20 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1404BDB20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404BDB20();
};

// Starts unlocked with empty lists.
LockedLists1404BDB20::LockedLists1404BDB20() : flag(false)
{
}
}   // namespace f4m_1404bdb20

// @f4 0x1404bdb90
namespace f4m_1404bdb90 {
class TESForm;
class BGSSoundCategory;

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
ConcreteFormFactory<BGSSoundCategory, 134>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(134, this);
}
}   // namespace f4m_1404bdb90

// @f4 0x1404bdc20
namespace f4m_1404bdc20 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404bdc20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::FUN_1404bdc20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1404bdc20

// @f4 0x1404bdc80
namespace f4m_1404bdc80 {
struct BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSink;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>
struct BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSource {
    BSSpinLock lock;
    BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray sinks;
    BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray pendingRegisters;
    BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1404bdc80();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSSoundCategoryUtils_MenuCategoryVolumeChangedEventSource::FUN_1404bdc80()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1404bdc80

// @f4 0x1404bdd20
namespace f4m_1404bdd20 {
class TESForm;
class BGSSoundCategory;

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
ConcreteFormFactory<BGSSoundCategory, 134>::~ConcreteFormFactory()
{
    FUN_140151c30(134);
    FUN_140151af0(this);
}
}   // namespace f4m_1404bdd20

// @f4 0x1404bde00
namespace f4m_1404bde00 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSSoundCategory (form type 0x86).
struct BGSSoundCategoryFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c920f8; // ConcreteFormFactory<BGSSoundCategory, 134> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSSoundCategoryFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSSoundCategory,134> (scalar deleting destructor)
BGSSoundCategoryFormFactory* BGSSoundCategoryFormFactory_DeletingDestructor(BGSSoundCategoryFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c920f8;
    FUN_140151c30(0x86);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404bde00

// @f4 0x1404bde70
namespace f4m_1404bde70 {
struct MemoryManager;
struct SoundCategoryFactory
{
    const void** vtable;
};

extern const void* DAT_142c920f8[]; // sound category factory vtable
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(SoundCategoryFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

SoundCategoryFactory* FUN_1404bde70(SoundCategoryFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = DAT_142c920f8;
    FUN_140151c30(0x86);
    FUN_140151af0(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1404bde70

// @f4 0x1404bdee0
namespace f4m_1404bdee0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BGSSoundCategory (src: RTTI)
struct BGSSoundCategory {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtable30;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7BSISoundCategory@@6B@
extern const void* const DAT_142c91d28[];
// src: RTTI vtable ??_7BGSSoundCategory@@6B@
extern const void* const DAT_142c91db8[];
// src: RTTI vtable ??_7BGSSoundCategory@@6BTESFullName@@@
extern const void* const DAT_142c92018[];
void FUN_141b427e0(void* object);
void FUN_140152030(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSSoundCategory vtable)
BGSSoundCategory* BGSSoundCategory_ScalarDeletingDestructor(BGSSoundCategory* object, uint32_t flags)
{
    object->vtable = DAT_142c91db8;
    object->vtableTESFullName = DAT_142c92018;
    object->vtable30 = DAT_142c91d28;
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
}   // namespace f4m_1404bdee0

// @f4 0x1404bdf70
namespace f4m_1404bdf70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c91d28;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404bdf70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c91d28;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404bdf70

// @f4 0x1404bdfc0
namespace f4m_1404bdfc0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1404bdfc0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1404bdfc0
