// src/f4staging/f4blk_140300000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14030f140
namespace f4m_14030f140 {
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
    CHUNK_CSGD = 0x44475343,
    CHUNK_CSME = 0x454D5343,
    CHUNK_CSRA = 0x41525343,
    CHUNK_CSCR = 0x52435343,
    CHUNK_CSLR = 0x524C5343,
    CHUNK_CSCV = 0x56435343,
    CHUNK_CSFL = 0x4C465343,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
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
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual bool Load(TESFile* file);                             // slot 9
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

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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


// Combat style data blocks.  src: modding community (TESCombatStyle layout)
struct CombatStyleGeneralData { float m_values[0x30 / 4]; };      // CSGD
struct CombatStyleMeleeData { float m_values[0x28 / 4]; };        // CSME
struct CombatStyleRangedData { float m_accuracyMult; };           // CSRA
struct CombatStyleCloseRangeData { float m_values[0x2c / 4]; };   // CSCR
struct CombatStyleLongRangeData { float m_values[0x14 / 4]; };    // CSLR
struct CombatStyleCoverData { float m_coverSearchDistanceMult; }; // CSCV
struct CombatStyleFlightData { float m_values[0x20 / 4]; };       // CSFL

// src: RTTI (TESCombatStyle)
class TESCombatStyle : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    CombatStyleGeneralData m_generalData;       // 20
    CombatStyleMeleeData m_meleeData;           // 50
    CombatStyleRangedData m_rangedData;         // 78
    CombatStyleCloseRangeData m_closeRangeData; // 7c
    CombatStyleLongRangeData m_longRangeData;   // a8
    CombatStyleCoverData m_coverData;           // bc
    CombatStyleFlightData m_flightData;         // c0
    uint32_t m_flags;                           // e0
};

// src: symbol map (TESCombatStyle::Load)
bool TESCombatStyle::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x53)
        return false;
    ClearData();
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
        case CHUNK_CSGD:
            file->FUN_1401317f0(&m_generalData, sizeof(m_generalData));
            break;
        case CHUNK_CSME:
            file->FUN_1401317f0(&m_meleeData, sizeof(m_meleeData));
            break;
        case CHUNK_CSRA:
            file->FUN_1401317f0(&m_rangedData, sizeof(m_rangedData));
            break;
        case CHUNK_CSCR:
            file->FUN_1401317f0(&m_closeRangeData, sizeof(m_closeRangeData));
            break;
        case CHUNK_CSLR:
            file->FUN_1401317f0(&m_longRangeData, sizeof(m_longRangeData));
            break;
        case CHUNK_CSCV:
            file->FUN_1401317f0(&m_coverData, sizeof(m_coverData));
            break;
        case CHUNK_CSFL:
            file->FUN_1401317f0(&m_flightData, sizeof(m_flightData));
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
    return true;
}
}   // namespace f4m_14030f140

// @f4 0x14030f3e0
namespace f4m_14030f3e0 {
// The debug text output: a column/line break and formatted lines.
class DebugTextOutput_14030f3e0
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void Break(int column, int lines);
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void Print(int column, int lines, const char* format, ...);
};

// The combat style form: its name and its dueling/flanking flag.
class StyleForm_14030f3e0
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual const char* GetEditorID();   // 0x1d0

    uint8_t unk008[0xe0 - 0x08];
    uint8_t flags;                       // 0xe0
};

// One named combat style setting and the function that reads it.
struct StyleSetting_14030f3e0
{
    const char* name;
    float (*get)(StyleForm_14030f3e0* style);
};

extern StyleSetting_14030f3e0 DAT_1436e2d30[];   // general
extern StyleSetting_14030f3e0 DAT_1436e2e00[];   // melee
extern StyleSetting_14030f3e0 DAT_1436e2ea0[];   // ranged
extern StyleSetting_14030f3e0 DAT_1436e2ec0[];   // close range
extern StyleSetting_14030f3e0 DAT_1436e2f10[];   // long range
extern StyleSetting_14030f3e0 DAT_1436e2f68[];   // cover
extern StyleSetting_14030f3e0 DAT_1436e2f80[];   // flight
extern uint32_t DAT_1436e2df0;
extern uint32_t DAT_1436e2df4;
extern uint32_t DAT_1436e2df8;
extern uint32_t DAT_1436e2dfc;
extern uint32_t DAT_1436e2f60;
extern uint32_t DAT_1436e2f64;
extern uint32_t DAT_1436e2f78;

// Prints a combat style's settings, group by group, to the debug text output.
void FUN_14030f3e0(StyleForm_14030f3e0* style, DebugTextOutput_14030f3e0* output)
{
    output->Print(0, 1, "COMBAT STYLE: %s", style->GetEditorID());
    output->Break(0, 1);
    output->Break(2, 2);
    output->Break(1, 2);

    output->Print(0, 1, "General:");
    for (uint32_t i = 0; i < DAT_1436e2df0; ++i)
        output->Print(0, 1, "%s: %.2f", DAT_1436e2d30[i].name, DAT_1436e2d30[i].get(style));
    output->Break(0, 1);

    output->Print(0, 1, "Melee:");
    for (uint32_t i = 0; i < DAT_1436e2df4; ++i)
        output->Print(0, 1, "%s: %.2f", DAT_1436e2e00[i].name, DAT_1436e2e00[i].get(style));
    output->Break(0, 1);

    output->Print(0, 1, "Ranged:");
    for (uint32_t i = 0; i < DAT_1436e2df8; ++i)
        output->Print(0, 1, "%s: %.2f", DAT_1436e2ea0[i].name, DAT_1436e2ea0[i].get(style));
    output->Break(0, 1);

    output->Print(2, 1, "Close Range( %s ):", (style->flags & 1) ? "Dueling" : "Flanking");
    for (uint32_t i = 0; i < DAT_1436e2dfc; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2ec0[i].name, DAT_1436e2ec0[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Long Range:");
    for (uint32_t i = 0; i < DAT_1436e2f60; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2f10[i].name, DAT_1436e2f10[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Cover:");
    for (uint32_t i = 0; i < DAT_1436e2f64; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2f68[i].name, DAT_1436e2f68[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Flight:");
    for (uint32_t i = 0; i < DAT_1436e2f78; ++i)
        output->Print(2, 1, "%s: %.2f", DAT_1436e2f80[i].name, DAT_1436e2f80[i].get(style));
    output->Break(2, 1);
}
}   // namespace f4m_14030f3e0

// @f4 0x14030f860
namespace f4m_14030f860 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030f860(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030f860

// @f4 0x14030f8e0
namespace f4m_14030f8e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030f8e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030f8e0

// @f4 0x14030f970
namespace f4m_14030f970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030f970(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14030f970

// @f4 0x14030f9c0
namespace f4m_14030f9c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030f9c0(ManagedObject* const& object)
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
}   // namespace f4m_14030f9c0

// @f4 0x14030fa40
namespace f4m_14030fa40 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14030fa40(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030fa40

// @f4 0x14030fa60
namespace f4m_14030fa60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14030fa60(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030fa60

// @f4 0x14030fb00
namespace f4m_14030fb00 {
class TESForm;
class TESCombatStyle;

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
ConcreteFormFactory<TESCombatStyle, 83>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(83, this);
}
}   // namespace f4m_14030fb00

// @f4 0x14030fb70
namespace f4m_14030fb70 {
class TESForm;
class TESCombatStyle;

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
ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory()
{
    FUN_140151c30(83);
    FUN_140151af0(this);
}
}   // namespace f4m_14030fb70

// @f4 0x14030fbd0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030fbd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESCombatStyle;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESCombatStyle, 83>* FUN_14030fbd0(ConcreteFormFactory<TESCombatStyle, 83>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030fbd0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030fc40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030fc40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESCombatStyle;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESCombatStyle, 83>* FUN_14030fc40(ConcreteFormFactory<TESCombatStyle, 83>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030fc40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030fcb0
namespace f4m_14030fcb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (TESCombatStyle, vtable slot 0 is its scalar deleting destructor)
class TESCombatStyle
{
public:
	virtual ~TESCombatStyle() { FUN_140152030(this); }

	void* FUN_14030fcb0(unsigned int flags);
};

void* TESCombatStyle::FUN_14030fcb0(unsigned int flags)
{
	this->TESCombatStyle::~TESCombatStyle();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14030fcb0

// @f4 0x14030fd10
namespace f4m_14030fd10 {
class MemoryManager;
class TESCombatStyle;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESCombatStyle* FUN_14030edc0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESCombatStyle, static_cast<ENUM_FORM_ID>(83)> {
public:
    virtual TESCombatStyle* FUN_14030fd10();
};

// src: RTTI identifies the form factory specialization.
TESCombatStyle* ConcreteFormFactory<TESCombatStyle, static_cast<ENUM_FORM_ID>(83)>::FUN_14030fd10()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xe8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14030edc0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14030fd10

// @f4 0x14030fd60
namespace f4m_14030fd60 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESCombatStyle factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESCombatStyleFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x53);
}
}   // namespace f4m_14030fd60

// @f4 0x14030fd70
namespace f4m_14030fd70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14030fd70(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030fd70

// @f4 0x14030fd80
namespace f4m_14030fd80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESCombatStyle factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESCombatStyleFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_14030fd80

// @f4 0x14030fd90
namespace f4m_14030fd90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14030fd90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030fd90

// @f4 0x14030fda0
namespace f4m_14030fda0 {
class CombatStyleFormFactory
{
public:
    unsigned int FUN_14030fda0() const;
};

unsigned int CombatStyleFormFactory::FUN_14030fda0() const
{
    return 0x19;
}
}   // namespace f4m_14030fda0

// @f4 0x14030fdb0
namespace f4m_14030fdb0 {
struct UnkObject {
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
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
    uint8_t unk7C;
};

void* FUN_14030fdb0(UnkObject* self) {
    return &self->unk7C;
}
}   // namespace f4m_14030fdb0

// @f4 0x14030fdc0
namespace f4m_14030fdc0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14030fdc0(Obj* self) { return (Obj*)((char*)self + 0xbc); }
}   // namespace f4m_14030fdc0

// @f4 0x14030fdd0
namespace f4m_14030fdd0 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtE0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[56] & mask) != 0;
}
}   // namespace f4m_14030fdd0

// @f4 0x14030fde0
namespace f4m_14030fde0 {
struct Obj {
    char m_pad[0xe0];
    int m_value;
};

int FUN_14030fde0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030fde0

// @f4 0x14030fdf0
namespace f4m_14030fdf0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14030fdf0(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_14030fdf0

// @f4 0x14030fe00
namespace f4m_14030fe00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14030fe00(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14030fe00

// @f4 0x14030fe10
namespace f4m_14030fe10 {
struct Obj { char m_pad[1]; };
Obj* FUN_14030fe10(Obj* self) { return (Obj*)((char*)self + 0xa8); }
}   // namespace f4m_14030fe10

// @f4 0x14030fe20
namespace f4m_14030fe20 {
struct UnkObject {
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
    uint8_t unk50;
};

void* FUN_14030fe20(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_14030fe20

// @f4 0x14030fe30
namespace f4m_14030fe30 {
struct UnkObject {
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
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78;
};

void* FUN_14030fe30(UnkObject* self) {
    return &self->unk78;
}
}   // namespace f4m_14030fe30

// @f4 0x14030fe40
namespace f4m_14030fe40 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14030fe40(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030fe40

// @f4 0x14030fe60
namespace f4m_14030fe60 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14030fe60(void **item);
};

bool HolderStub::FUN_14030fe60(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14030fe60

// @f4 0x14030fea0
namespace f4m_14030fea0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14030fea0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030fea0

// @f4 0x14030fec0
namespace f4m_14030fec0 {
struct VisitEntry;
struct EntryPredicate
{
    virtual void Destroy();
    virtual void Begin();
    virtual void End();
    virtual bool Accept(const VisitEntry* entry);
};

struct AccumulatingVisitor
{
    bool* passed;
    EntryPredicate* predicate;

    uint32_t FUN_14030fec0(const void* collection, const VisitEntry* entry);
};

uint32_t AccumulatingVisitor::FUN_14030fec0(const void*, const VisitEntry* entry)
{
    if (entry)
        *passed &= predicate->Accept(entry);
    return 1;
}
}   // namespace f4m_14030fec0

// @f4 0x14030ff20
namespace f4m_14030ff20 {
// FUN_14030ff20: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14030ff20;

class Checker_14030ff20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14030ff20* a_item);  // 20
};

struct Callback_14030ff20 {
    bool*              result;   // 00
    Checker_14030ff20* checker;  // 08

    uint32_t FUN_14030ff20(void* a_key, Item_14030ff20* a_item);
};

uint32_t Callback_14030ff20::FUN_14030ff20(void* a_key, Item_14030ff20* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14030ff20

// @f4 0x14030ff80
namespace f4m_14030ff80 {
struct SoundDescriptor;

struct ShaderData {
    uint32_t sourceBlend;
    uint32_t blendOperation;
    uint32_t depthTest;
    uint32_t fillColor1;
    float fillFadeInTime;
    float fillHoldTime;
    float fillFadeOutTime;
    float fillPersistentAlpha;
    float fillPulseAmplitude;
    float fillPulseFrequency;
    float fillScrollU;
    float fillScrollV;
    float edgeFalloff;
    uint32_t edgeColor;
    float edgeFadeInTime;
    float edgeHoldTime;
    float edgeFadeOutTime;
    float edgePersistentAlpha;
    float edgePulseAmplitude;
    float edgePulseFrequency;
    float fillFullAlpha;
    float edgeFullAlpha;
    uint32_t destinationBlend;
    float holeStartTime;
    float holeEndTime;
    float holeStartValue;
    float holeEndValue;
    SoundDescriptor* ambientSound;
    uint32_t fillColor2;
    uint32_t fillColor3;
    float fillColorScales[3];
    float fillColorTimes[3];
    uint32_t flags;
    float textureScaleU;
    float textureScaleV;
    uint8_t extraShaderOption;
};

struct ShaderRecordReader {
    const uint8_t* buffer;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t formVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *cursor;
            ++cursor;
        }
    }

    void Skip(size_t size)
    {
        cursor += size;
    }
};

void FUN_14030ff80(ShaderData* shader, ShaderRecordReader& reader)
{
    uint32_t ambientSoundId = 0;
    if (reader.formVersion >= 106) {
        reader.Read(shader->sourceBlend);
        reader.Read(shader->blendOperation);
        reader.Read(shader->depthTest);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->edgeFalloff);
        reader.Read(shader->edgeColor);
        reader.Read(shader->edgeFadeInTime);
        reader.Read(shader->edgeHoldTime);
        reader.Read(shader->edgeFadeOutTime);
        reader.Read(shader->edgePersistentAlpha);
        reader.Read(shader->edgePulseAmplitude);
        reader.Read(shader->edgePulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->edgeFullAlpha);
        reader.Read(shader->destinationBlend);
        reader.Read(shader->holeStartTime);
        reader.Read(shader->holeEndTime);
        reader.Read(shader->holeStartValue);
        reader.Read(shader->holeEndValue);
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        reader.Read(shader->extraShaderOption);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Read(shader->flags);
        reader.Read(shader->textureScaleU);
        reader.Read(shader->textureScaleV);
    } else {
        reader.Skip(1);
        reader.Read(shader->sourceBlend);
        reader.Read(shader->blendOperation);
        reader.Read(shader->depthTest);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->edgeFalloff);
        reader.Read(shader->edgeColor);
        reader.Read(shader->edgeFadeInTime);
        reader.Read(shader->edgeHoldTime);
        reader.Read(shader->edgeFadeOutTime);
        reader.Read(shader->edgePersistentAlpha);
        reader.Read(shader->edgePulseAmplitude);
        reader.Read(shader->edgePulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->edgeFullAlpha);
        reader.Read(shader->destinationBlend);
        reader.Skip(152); // Legacy particle and add-on fields.
        reader.Read(shader->holeStartTime);
        reader.Read(shader->holeEndTime);
        reader.Read(shader->holeStartValue);
        reader.Read(shader->holeEndValue);
        reader.Skip(44); // Legacy edge and add-on animation fields.
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Skip(40); // Legacy particle color and frame settings.
        reader.Read(shader->flags);
        reader.Read(shader->textureScaleU);
        reader.Read(shader->textureScaleV);
        reader.Skip(2); // Legacy emit depth.
    }
    shader->ambientSound = reinterpret_cast<SoundDescriptor*>(static_cast<uintptr_t>(ambientSoundId));
}
}   // namespace f4m_14030ff80
