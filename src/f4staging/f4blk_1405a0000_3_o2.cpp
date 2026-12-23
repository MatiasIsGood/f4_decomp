// src/f4staging/f4blk_1405a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1405a3000
namespace f4m_1405a3000 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9c130;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405a3000(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9c130;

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
}   // namespace f4m_1405a3000

// @f4 0x1405a3050
namespace f4m_1405a3050 {
uint64_t FUN_140e74920(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_1405a3050(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0xe0);
    if (value2 != value1) {
        return value1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
    if (value3 == 0) {
        return value1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    return FUN_140e74920(value3, static_cast<uint32_t>(value4), arg1, arg4);
}
}   // namespace f4m_1405a3050

// @f4 0x1405a3080
namespace f4m_1405a3080 {
struct Ret {
    char m_pad_0x0[0x40];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_1405a3080() { return *(void**)((char*)FUN_14006b1f0() + 0x40); }
}   // namespace f4m_1405a3080

// @f4 0x1405a30a0
namespace f4m_1405a30a0 {
// FUN_1405a30a0: the pointer at +0x310 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1405a30a0 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    void*    value;  // 310
};

Inner_1405a30a0* FUN_14006b1f0();

void* FUN_1405a30a0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1405a30a0

// @f4 0x1405a30e0
namespace f4m_1405a30e0 {
class TESForm;
class TESTexture;
class BSFixedString;

void FUN_140151e30(TESForm*) throw();
void FUN_140169080(TESTexture*) throw();
void FUN_1401b2cf0(BSFixedString*) throw();
void FUN_1405a3210(void*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw() { FUN_140151e30(this); }
    virtual void InitializeForm() = 0;
protected:
    unsigned char formState[0x12];
    uint8_t formType;
    unsigned char formTail[5];
};

class BSFixedString {
public:
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { FUN_1401b2cf0(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw();
    virtual void Describe() = 0;
private:
    unsigned char descriptionState[0x10];
};

class __declspec(novtable) TESTexture {
public:
    TESTexture() throw() { FUN_140169080(this); }
    virtual void InitializeTexture() = 0;
private:
    void* texture;
};

class __declspec(novtable) BGSPropertySheet {
public:
    BGSPropertySheet() throw() : properties(0) {}
    virtual void InitializeProperties() = 0;
private:
    void* properties;
};

// src: RTTI for the derived and component classes.
class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture,
                 public BGSPropertySheet {
public:
    TESClass() throw();
    void InitializeForm();
    void Describe();
    void InitializeTexture();
    void InitializeProperties();
};

TESClass::TESClass() throw()
{
    enum { kClassFormType = 0xd };
    formType = kClassFormType;
    FUN_1405a3210(this);
}
}   // namespace f4m_1405a30e0

// @f4 0x1405a3180
namespace f4m_1405a3180 {
// TESClass (src: RTTI)
struct TESClass {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESDescription;
    char unknown38[0x10];
    const void* const* vtableTESTexture;
    char unknown50[0x08];
    const void* const* vtableBGSPropertySheet;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7TESClass@@6B@
extern const void* const DAT_142cb82f8[];
// src: RTTI vtable ??_7TESClass@@6BTESFullName@@@
extern const void* const DAT_142cb8558[];
// src: RTTI vtable ??_7TESClass@@6BTESDescription@@@
extern const void* const DAT_142cb85a8[];
// src: RTTI vtable ??_7TESClass@@6BTESTexture@@@
extern const void* const DAT_142cb85e8[];
// src: RTTI vtable ??_7TESClass@@6BBGSPropertySheet@@@
extern const void* const DAT_142cb8648[];
void FUN_140054d30(void* object);
void FUN_140152030(void* object);
void FUN_1401690c0(void* object);
void FUN_141b427e0(void* object);

// src: RTTI (destructor of TESClass; the scalar deleting destructor in vtable slot 0 calls it)
void TESClass_Destructor(TESClass* object)
{
    object->vtable = DAT_142cb82f8;
    object->vtableTESFullName = DAT_142cb8558;
    object->vtableTESDescription = DAT_142cb85a8;
    object->vtableTESTexture = DAT_142cb85e8;
    object->vtableBGSPropertySheet = DAT_142cb8648;
    FUN_140054d30(&object->vtableBGSPropertySheet);
    FUN_1401690c0(&object->vtableTESTexture);
    object->vtableTESDescription = DAT_142c4bf38;
    FUN_141b427e0(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    FUN_140152030(object);
}
}   // namespace f4m_1405a3180

// @f4 0x1405a3210
namespace f4m_1405a3210 {
extern SettingT<GameSettingCollection> fBleedoutDefault;

class ActorValueInfo : public TESForm {
public:
    uint64_t avFields[41];
    uint32_t avUnk360;
    uint32_t flags;
    uint32_t eAVType;

    bool QBit1() const { return (flags >> 1) & 1; }
};

class BGSPropertySheet {
public:
    virtual ~BGSPropertySheet();
    void SetPropertyValue(const ActorValueInfo& arValue, float afVal);
    uint64_t propData;
};

struct CLASS_DATA {
    uint32_t iUnk0;
    float fBleedoutDefault;
};

// src: PC_PDB_2019 (TESFullName 0x20, TESDescription 0x30, TESTexture 0x48: stand-ins for their sizes)
class TESFullName { public: virtual ~TESFullName(); void* pName; };
class TESDescription { public: virtual ~TESDescription(); uint64_t uiData[2]; };
class TESTexture { public: virtual ~TESTexture(); void* pTexture; };

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet {
public:
    virtual void InitializeData();

    CLASS_DATA data;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESDataHandler {
public:
    uint64_t handlerHead[10];
    BSTArray<TESForm*> pFormArrays[160];

    template <class F>
    __forceinline void ForEachFormOfType(int aeType, F& arFunctor) { pFormArrays[aeType].ForEach(arFunctor); }
};

extern "C" TESDataHandler* DAT_1458cf080;

// The lambda in TESClass::InitializeData: clears the class's property for each skill actor value.
struct ClearSkillProperty
{
    ClearSkillProperty(TESClass* apClass) : pClass(apClass) {}
    __forceinline bool operator()(TESForm* apForm) const
    {
        ActorValueInfo* pAV = static_cast<ActorValueInfo*>(apForm);
        if (pAV->eAVType == 1 && !pAV->QBit1())
            static_cast<BGSPropertySheet*>(pClass)->SetPropertyValue(*pAV, 0.0f);
        return true;
    }
    TESClass* pClass;
};

// src: PC_PDB_2019 0x1405a3210
void TESClass::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.fBleedoutDefault = fBleedoutDefault.uValue.f;
    ClearSkillProperty kFunctor(this);
    DAT_1458cf080->ForEachFormOfType(99, kFunctor);
}
}   // namespace f4m_1405a3210

// @f4 0x1405a32b0
namespace f4m_1405a32b0 {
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
    CHUNK_DESC = 0x43534544,
    CHUNK_PRPS = 0x53505250,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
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

class TESDescription
{
public:
    virtual ~TESDescription();
    void FUN_14014fc20(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    void FUN_140054e20(TESFile* file);                           // loads PRPS

    uint8_t pad08[0x10 - 0x08];
};

// DATA of a class.  src: modding community (TESClass::Data)
struct TESClassData
{
    uint32_t m_unk00;           // 00
    float m_bleedoutDefault;    // 04
};

// The 0x24-byte DATA of older plugins.  src: reasoned name
struct TESClassOldData
{
    uint32_t m_unk00;           // 00
    uint8_t pad04[0x18 - 0x04];
    float m_bleedoutDefault;    // 18
    uint8_t pad1c[0x24 - 0x1c];
};

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet
{
public:
    bool Load(TESFile* file);

    TESClassData m_data;        // 68
};

// src: RTTI (TESClass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESClass::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0xd)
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
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->FUN_14014fc20(file);
            break;
        case CHUNK_PRPS:
            static_cast<BGSPropertySheet*>(this)->FUN_140054e20(file);
            break;
        case CHUNK_DATA:
            if (file->m_chunkSize == sizeof(TESClassOldData)) {
                TESClassOldData oldData;
                file->FUN_1401317f0(&oldData, sizeof(oldData));
                m_data.m_unk00 = oldData.m_unk00;
                m_data.m_bleedoutDefault = oldData.m_bleedoutDefault;
            } else {
                file->FUN_1401317f0(&m_data, sizeof(m_data));
            }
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
}   // namespace f4m_1405a32b0

// @f4 0x1405a3580
namespace f4m_1405a3580 {
void FUN_140152a00();

void FUN_1405a3580(void)
{
    FUN_140152a00();
    return;
}
}   // namespace f4m_1405a3580

// @f4 0x1405a3590
namespace f4m_1405a3590 {
void FUN_140152a90();

void FUN_1405a3590(void)
{
    FUN_140152a90();
    return;
}
}   // namespace f4m_1405a3590

// @f4 0x1405a35a0
namespace f4m_1405a35a0 {
void FUN_140152bb0();

void FUN_1405a35a0(void)
{
    FUN_140152bb0();
    return;
}
}   // namespace f4m_1405a35a0

// @f4 0x1405a35b0
namespace f4m_1405a35b0 {
extern "C" void* FUN_1405a35b0(void* self, uint32_t type)
{
    if (type == 0x4E4C4643) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x20;
    }
    if (type == 0x43534443) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x30;
    }
    if (type == 0x53525043) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x58;
    }
    return nullptr;
}
}   // namespace f4m_1405a35b0

// @f4 0x1405a35f0
namespace f4m_1405a35f0 {
void* FUN_1405a35f0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1405a35f0

// @f4 0x1405a3600
namespace f4m_1405a3600 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_140054d90(unsigned __int64, unsigned __int64, float);

unsigned int FUN_1405a3600(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140054d90(apThis->u0 + 0x58, auiArg1, 0.0f);
	return 1;
}
}   // namespace f4m_1405a3600

// @f4 0x1405a3640
namespace f4m_1405a3640 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405a3640(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a3640

// @f4 0x1405a36d0
namespace f4m_1405a36d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405a36d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a36d0

// @f4 0x1405a36f0
namespace f4m_1405a36f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405a36f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a36f0

// @f4 0x1405a3740
namespace f4m_1405a3740 {
// The list update.  src: traced callee
extern "C" void FUN_140054d90(void* a1, void* a2, float a3);

// The owner.  src: reasoned name
struct Owner {
    void* m_pField0;   // +0x00
    void* m_pField8;   // +0x08
};

// The target.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x16c];
    volatile uint32_t m_uField16c;   // +0x16c
    uint32_t m_uField170;            // +0x170
};

// Updates the list when the target matches the owner's kind.  src: reasoned name
int FUN_1405a3740(Owner* self, Target* target)
{
    if (target)
    {
        int kind = *(int*)self->m_pField0;
        if (kind == 0xa || target->m_uField170 == kind)
        {
            uint32_t v = target->m_uField16c;
            uint8_t bit = (uint8_t)(v >> 1) & 1;
            if (!bit)
            {
                void* p = *(void**)self->m_pField8;
                FUN_140054d90((char*)p + 0x58, target, 0.0f);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405a3740

// @f4 0x1405a3790
namespace f4m_1405a3790 {
struct AVItem
{
    unsigned char pad000[0x16c]; // 0x000
    unsigned int flags;          // 0x16c
    unsigned int type;           // 0x170

    bool IsDisabled() const
    {
        return ((flags >> 1) & 1) != 0;
    }
};

struct AVItemArray
{
    AVItem** data;               // 0x00
    unsigned char pad08[8];      // 0x08
    unsigned int size;           // 0x10

    bool empty() const
    {
        return size == 0;
    }

    AVItem** begin() const
    {
        return empty() ? 0 : data;
    }

    AVItem** end() const
    {
        return empty() ? 0 : data + size;
    }
};

struct AVList
{
    unsigned char pad000[0x438]; // 0x000
    AVItemArray values;          // 0x438
};

struct DataHandler
{
    unsigned char pad000[0x998]; // 0x000
    AVItemArray values;          // 0x998
};

struct Functor
{
    void* sheetOwner;            // 0x00
};

struct SheetOwner
{
    unsigned char pad000[0x58];  // 0x00
    void* sheet;                 // 0x58
};

extern DataHandler* DAT_1458cf080;

AVList* FUN_14006b1f0();
void FUN_140054d90(void* sheet, AVItem* item, double value);

void FUN_1405a3790(const Functor& functor, int mode)
{
    if (mode == 5)
    {
        AVList* list = FUN_14006b1f0();
        AVItem** first = list->values.begin();
        AVItem** last = list->values.end();
        for (; first != last; ++first)
        {
            AVItem* item = *first;
            if (item)
                FUN_140054d90(&((SheetOwner*)functor.sheetOwner)->sheet, item, 0.0);
        }
    }
    else
    {
        DataHandler* handler = DAT_1458cf080;
        AVItem** first = handler->values.begin();
        AVItem** last = handler->values.end();
        for (; first != last; ++first)
        {
            AVItem* item = *first;
            if (!item)
                continue;
            if (mode != 10 && item->type != (unsigned int)mode)
                continue;
            if (item->IsDisabled())
                continue;
            FUN_140054d90(&((SheetOwner*)functor.sheetOwner)->sheet, item, 0.0);
        }
    }
}
}   // namespace f4m_1405a3790

// @f4 0x1405a3880
namespace f4m_1405a3880 {
struct TESForm {
    uint8_t pad0[0x16c];
    uint32_t m16c;
    int32_t m170;
};

struct Object6 {
    uint8_t pad0[0x58];
    uint8_t m58;
};

struct Lambda {
    int32_t* m0;
    Object6** m8;
};

class FormArray {
public:
    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : entries; }
    TESForm** end() const { return empty() ? 0 : entries + count; }

    TESForm** entries;
    void* pad08;
    uint32_t count;
    uint32_t pad14;
};

class TESDataHandler {
public:
    void FUN_1405a3880(int aeType, Lambda& arFunc);

    uint8_t pad[0x68];
    FormArray pFormArrayA[159];
};

void FUN_140054d90(void*, void*, float);

void TESDataHandler::FUN_1405a3880(int aeType, Lambda& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
    {
        if (form != 0)
        {
            int type = *arFunc.m0;
            if (type == 0xa || form->m170 == type)
            {
                if ((((uint8_t)(form->m16c >> 1) & 1)) == 0)
                {
                    FUN_140054d90(&(*arFunc.m8)->m58, form, 0.0f);
                }
            }
        }
    }
}
}   // namespace f4m_1405a3880

// @f4 0x1405a3920
namespace f4m_1405a3920 {
class TESForm;
class TESClass;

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
ConcreteFormFactory<TESClass, 13>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(13, this);
}
}   // namespace f4m_1405a3920

// @f4 0x1405a3990
namespace f4m_1405a3990 {
class TESForm;
class TESClass;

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
ConcreteFormFactory<TESClass, 13>::~ConcreteFormFactory()
{
    FUN_140151c30(13);
    FUN_140151af0(this);
}
}   // namespace f4m_1405a3990

// @f4 0x1405a3a20
namespace f4m_1405a3a20 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8688[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESClass; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESClass(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8688;
    FUN_140151c30(13);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a3a20

// @f4 0x1405a3a90
namespace f4m_1405a3a90 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb8688[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESClass; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESClass(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8688;
    FUN_140151c30(13);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a3a90

// @f4 0x1405a3b00
namespace f4m_1405a3b00 {
struct MemoryManager;
struct GameObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1405a3180(GameObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

GameObject* FUN_1405a3b00(GameObject* object, uint32_t flags)
{
    FUN_1405a3180(object);
    if (flags & 1)
        FreeObject(object);
    return object;
}
}   // namespace f4m_1405a3b00

// @f4 0x1405a3b60
namespace f4m_1405a3b60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1405a30e0(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1405a3b60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 112, 0, 0);
    if (result != 0) {
        FUN_1405a30e0(result);
    }
}
}   // namespace f4m_1405a3b60

// @f4 0x1405a3bb0
namespace f4m_1405a3bb0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESClass;

const ENUM_FORM_ID kCLAS = static_cast<ENUM_FORM_ID>(0x0D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESClass, kCLAS>*)
{
    return kCLAS;
}
}   // namespace f4m_1405a3bb0

// @f4 0x1405a3bc0
namespace f4m_1405a3bc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a3bc0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a3bc0

// @f4 0x1405a3bd0
namespace f4m_1405a3bd0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESClass;

const OBJECT_CATEGORY_TYPE kTESClassObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESClass, static_cast<ENUM_FORM_ID>(0x0D),
    static_cast<OBJECT_TYPE>(49), kTESClassObjectCategory> TESClassObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESClassObjectFactory*)
{
    return kTESClassObjectCategory;
}
}   // namespace f4m_1405a3bd0

// @f4 0x1405a3be0
namespace f4m_1405a3be0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405a3be0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a3be0

// @f4 0x1405a3bf0
namespace f4m_1405a3bf0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESClass;

const OBJECT_TYPE kTESClassObjectType = static_cast<OBJECT_TYPE>(49);
typedef ConcreteObjectFormFactory<
    TESClass, static_cast<ENUM_FORM_ID>(0x0D),
    kTESClassObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESClassObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESClassObjectFactory*)
{
    return kTESClassObjectType;
}
}   // namespace f4m_1405a3bf0

// @f4 0x1405a3c00
namespace f4m_1405a3c00 {
uint64_t FUN_140151e30();
uint64_t FUN_1401b2cf0(uint64_t);
uint64_t FUN_140169080(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142cb8728[];
extern unsigned char DAT_142cb8988[];
extern unsigned char DAT_142cb89d8[];

uint64_t FUN_1405a3c00(uint64_t arg1)
{
    FUN_140151e30();
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    FUN_1401b2cf0(arg1 + 0x28);
    FUN_140169080(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb8728);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 16;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142cb8988);
    *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142cb89d8);
    return arg1;
}
}   // namespace f4m_1405a3c00

// @f4 0x1405a3c70
namespace f4m_1405a3c70 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	Member28 k28;
	void** pVtable30;
};
extern void* DAT_142cb8728[];
extern void* DAT_142cb8988[];
extern void* DAT_142cb89d8[];
void FUN_1401690c0(void* apThis);
void FUN_141b427e0(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140152030(Object* apThis);

void FUN_1405a3c70(Object* apThis)
{
	apThis->pVtable = DAT_142cb8728;
	apThis->pVtable20 = DAT_142cb8988;
	apThis->pVtable30 = DAT_142cb89d8;
	FUN_1401690c0(&apThis->pVtable30);
	FUN_141b427e0(&apThis->k28);
	apThis->pVtable20 = DAT_142c4bf38;
	FUN_140152030(apThis);
}
}   // namespace f4m_1405a3c70

// @f4 0x1405a3cd0
namespace f4m_1405a3cd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void FUN_1405a3cd0(UnkObject* self) {
    self->unk40 = 0;
}
}   // namespace f4m_1405a3cd0

// @f4 0x1405a3ce0
namespace f4m_1405a3ce0 {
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
    CHUNK_ICON = 0x4E4F4349,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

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

class TESFullName
{
public:
    virtual ~TESFullName();
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads ICON

    uint8_t pad08[0x10 - 0x08];
};

class TESEyes : public TESForm, public TESFullName, public TESTexture
{
public:
    bool Load(TESFile* file);

    uint8_t m_flags;    // 40
};

// src: RTTI (TESEyes vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESEyes::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x10)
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
        case CHUNK_ICON:
            static_cast<TESTexture*>(this)->FUN_140169570(file);
            break;
        case CHUNK_DATA:
            file->FUN_1401317f0(&m_flags, sizeof(m_flags));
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
    FUN_140153d70(true);
    return true;
}
}   // namespace f4m_1405a3ce0

// @f4 0x1405a3fe0
namespace f4m_1405a3fe0 {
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
ConcreteFormFactory<TESEyes, 16>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(16, this);
}
}   // namespace f4m_1405a3fe0
