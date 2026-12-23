// src/f4staging/f4blk_140390000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>

// @f4 0x14039a090
namespace f4m_14039a090 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    // src: PC_PDB_2019 (bound name)
    void SetTemporary();
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};
// A point on a plane.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x, y;
};
class NiFloatInterpolator;
class NiColorInterpolator;
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
// The heap policy of a string.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

// A timed change to the image space.  src: PC_PDB_2019 (class name and layout)
class TESImageSpaceModifier : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESImageSpaceModifier();
    virtual ~TESImageSpaceModifier();

    // The modifier's data record.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets); fields src:
    // reasoned
    struct ImageSpaceModifierData {
        bool animatable;          // +00
        uint8_t pad01[3];
        float duration;           // +04
        uint8_t pad08[0xC0];      // +08
        bool useTarget;           // +C8
        uint8_t padC9[3];
        NiPoint2 radialBlurCenter; // +CC
        uint8_t padD4[0xC];       // +D4
        bool dataE0;              // +E0
        bool dataE1;              // +E1
        uint8_t padE2[0x1A];      // +E2
    };

    ImageSpaceModifierData Data;                                  // +20
    NiPointer<NiFloatInterpolator> ppInterpolator[21][2];         // +120
    NiPointer<NiFloatInterpolator> BlurInterpolator; // +270
    NiPointer<NiFloatInterpolator> DoubleInterpolator; // +278
    NiPointer<NiColorInterpolator> TintColorInterpolator; // +280
    NiPointer<NiColorInterpolator> FadeColorInterpolator; // +288
    NiPointer<NiFloatInterpolator> RadialBlurStrengthInterpolator; // +290
    NiPointer<NiFloatInterpolator> RadialBlurRampupInterpolator; // +298
    NiPointer<NiFloatInterpolator> RadialBlurStartInterpolator; // +2A0
    NiPointer<NiFloatInterpolator> RadialBlurRampDownInterpolator; // +2A8
    NiPointer<NiFloatInterpolator> RadialBlurDownStartInterpolator; // +2B0
    NiPointer<NiFloatInterpolator> DepthOfFieldStrengthInterpolator; // +2B8
    NiPointer<NiFloatInterpolator> DepthOfFieldDistanceInterpolator; // +2C0
    NiPointer<NiFloatInterpolator> DepthOfFieldRangeInterpolator; // +2C8
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteRadiusInterpolator; // +2D0
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteStrengthInterpolator; // +2D8
    NiPointer<NiFloatInterpolator> MotionBlurStrengthInterpolator; // +2E0
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;   // +2E8
};
// The modifier the game builds for temporary use.  src: reasoned
extern TESImageSpaceModifier DAT_1459d67c0;

// Builds an empty modifier: no interpolators, a one-second duration and a centred radial blur.
// src: PC_PDB_2019 0x14039a090
TESImageSpaceModifier::TESImageSpaceModifier()
{
    MemoryContextScope scope(0x1f);
    formType = 0x5d;
    memset(&Data, 0, sizeof(Data));
    Data.animatable = false;
    Data.duration = 1.0f;
    Data.radialBlurCenter = NiPoint2(0.5f, 0.5f);
    Data.useTarget = false;
    Data.dataE0 = false;
    Data.dataE1 = false;
    if (this == &DAT_1459d67c0)
        SetTemporary();
}
}   // namespace f4m_14039a090

// @f4 0x14039abe0
namespace f4m_14039abe0 {
// Loads an image space modifier form from the plugin file: reads every chunk,
// resolving each animated value into a shared interpolator pointer.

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

enum MEM_CONTEXT { MEM_CONTEXT_FORMS = 0x62 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t align);
        ~AutoScrapBuffer();
        char* data;
    };
};
typedef MemoryManager::AutoScrapBuffer ScrapBuffer;

class NiRefObject
{
public:
    virtual void V0();
    virtual void DeleteThis();
    volatile long refCount;      // +0x08

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
};

struct TexturePtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct MaterialPtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct TextureRef
{
    NiRefObject* ptr;
};

struct ColorRef
{
    NiRefObject* ptr;
};

struct DefaultColor
{
    DefaultColor(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r;
    float g;
    float b;
    float a;
};

class FormPart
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

class TESImageSpaceModifier : public FormPart
{
public:
    virtual bool Load(TESFile* apFile);

    uint8_t  flags;              // +0x20
    uint8_t  unk21[7];
    uint32_t slotIds[21][2];     // +0x28
    uint32_t tintId;             // +0xd0  TNAM
    uint32_t baseId;             // +0xd4  BNAM
    uint32_t vId;                // +0xd8  VNAM
    uint32_t rId;                // +0xdc  RNAM
    uint32_t sId;                // +0xe0  SNAM
    uint32_t uId;                // +0xe4  UNAM
    uint32_t unke8[3];
    uint32_t wId;                // +0xf4  WNAM
    uint32_t xId;                // +0xf8  XNAM
    uint32_t yId;                // +0xfc  YNAM
    uint32_t unk100;
    uint32_t name1Id;            // +0x104
    uint32_t name2Id;            // +0x108
    uint32_t name3Id;            // +0x10c
    uint32_t name4Id;            // +0x110
    uint32_t name5Id;            // +0x114
    uint32_t name6Id;            // +0x118
    uint32_t unk11c;
    TexturePtr slots[21][2];     // +0x120
    TexturePtr base;             // +0x270
    TextureRef v;                // +0x278
    ColorRef tint;               // +0x280
    ColorRef name3;              // +0x288
    TexturePtr r;                // +0x290
    TextureRef s;                // +0x298
    TextureRef u;                // +0x2a0
    MaterialPtr name1;            // +0x2a8
    TextureRef name2;            // +0x2b0
    TextureRef w;                // +0x2b8
    TextureRef x;                // +0x2c0
    TextureRef y;                // +0x2c8
    TextureRef name5;            // +0x2d0
    MaterialPtr name6;            // +0x2d8
    TextureRef name4;            // +0x2e0
};

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(TESImageSpaceModifier* form, TESFile* file);
void    FUN_140153d70(TESImageSpaceModifier* form, bool done);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140154230(TESImageSpaceModifier* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401544d0(TESImageSpaceModifier* form, TESFile* file);
NiRefObject* FUN_14039b6f0(TESFile* file, uint32_t* id, uint8_t flags, float scale);
NiRefObject* FUN_14039b8f0(TESFile* file, uint32_t* id, uint8_t flags, const DefaultColor& color);
void    FUN_14039bde0(TextureRef* ref, NiRefObject* object);
void    FUN_14039bda0(ColorRef* ref, NiRefObject* object);
extern "C" const float DAT_1436e95e0[];

// src: PC_PDB_2019 0x14039abe0
bool TESImageSpaceModifier::Load(TESFile* apFile)
{
    if (FUN_1401312a0(apFile) != 0x5d)
        return false;
    FUN_140154520(this, apFile);
    FUN_140153d70(this, false);
    int32_t chunk = FUN_1401316e0(apFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'MANB':
                base.Set(FUN_14039b6f0(apFile, &baseId, flags, 0.0f));
                break;
            case '5MAN':
                FUN_14039bde0(&name5, FUN_14039b6f0(apFile, &name5Id, flags, 0.0f));
                break;
            case '4MAN':
                FUN_14039bde0(&name4, FUN_14039b6f0(apFile, &name4Id, flags, 0.0f));
                break;
            case '3MAN':
                FUN_14039bda0(&name3, FUN_14039b8f0(apFile, &name3Id, flags, DefaultColor(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case '2MAN':
                FUN_14039bde0(&name2, FUN_14039b6f0(apFile, &name2Id, flags, 0.0f));
                break;
            case '1MAN':
                name1.Set(FUN_14039b6f0(apFile, &name1Id, flags, 0.0f));
                break;
            case '6MAN':
                name6.Set(FUN_14039b6f0(apFile, &name6Id, flags, 0.0f));
                break;
            case 'DNBO':
                LoadBounds(apFile);
                break;
            case 'DIDE':
                {
                    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
                    ScrapBuffer buffer(apFile->chunkSize, 8);
                    char* text = buffer.data;
                    FUN_1401317f0(apFile, text, apFile->chunkSize);
                    SetFormEditorID(text);
                }
                break;
            case 'DAMV':
                FUN_140154230(this, apFile);
                break;
            case 'MAND':
                FUN_1401317f0(apFile, &flags, 0xfc);
                break;
            case 'MANR':
                r.Set(FUN_14039b6f0(apFile, &rId, flags, 0.0f));
                break;
            case 'MANV':
                FUN_14039bde0(&v, FUN_14039b6f0(apFile, &vId, flags, 0.0f));
                break;
            case 'MANS':
                FUN_14039bde0(&s, FUN_14039b6f0(apFile, &sId, flags, 0.0f));
                break;
            case 'MANU':
                FUN_14039bde0(&u, FUN_14039b6f0(apFile, &uId, flags, 0.0f));
                break;
            case 'MANT':
                FUN_14039bda0(&tint, FUN_14039b8f0(apFile, &tintId, flags, DefaultColor(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case 'MANW':
                FUN_14039bde0(&w, FUN_14039b6f0(apFile, &wId, flags, 0.0f));
                break;
            case 'MANX':
                FUN_14039bde0(&x, FUN_14039b6f0(apFile, &xId, flags, 0.0f));
                break;
            case 'MANY':
                FUN_14039bde0(&y, FUN_14039b6f0(apFile, &yId, flags, 0.0f));
                break;
            case 'NRTP':
                LoadPattern(apFile);
                break;
            default:
                if ((uint32_t)(chunk - 0x44414900) <= 0xff) {
                    int32_t slot = chunk & 0x3f;
                    int32_t layer = (chunk >> 6) & 3;
                    slots[slot][layer].Set(FUN_14039b6f0(apFile, &slotIds[slot][layer], flags, DAT_1436e95e0[layer]));
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        FUN_140051400(objectTemplate, apFile);
                }
                break;
            case 'PCTS':
                FUN_1401544d0(this, apFile);
                break;
            }
        }
        if (!FUN_140131730(apFile))
            break;
        chunk = FUN_1401316e0(apFile);
    }
    FUN_140153d70(this, true);
    return true;
}
}   // namespace f4m_14039abe0
