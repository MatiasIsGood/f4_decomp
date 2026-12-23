// src/f4staging/f4blk_140550000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14055b000
namespace f4m_14055b000 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAction;

const OBJECT_TYPE kBGSActionObjectType = static_cast<OBJECT_TYPE>(76);
typedef ConcreteObjectFormFactory<
    BGSAction, static_cast<ENUM_FORM_ID>(0x06),
    kBGSActionObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSActionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSActionObjectFactory*)
{
    return kBGSActionObjectType;
}
}   // namespace f4m_14055b000

// @f4 0x14055b010
namespace f4m_14055b010 {
// The BGSAssociationType vtable.  src: RTTI (??_7BGSAssociationType@@6B@)
extern "C" char DAT_142cb20b8[];

// Constructs the base form object.  src: reasoned name
extern "C" void FUN_140151e30(void* self);

// Constructs one inline string element.  src: reasoned name
extern "C" void FUN_141b426a0(void* element);

// Finishes initialisation of the association type.  src: reasoned name
extern "C" void FUN_14055b0e0(void* self);

// An association type with four inline strings.  src: reasoned name
struct BGSAssociationType {
    void* vtable;       // +0x00
    char pad08[0x12];   // +0x08
    uint8_t field1a;    // +0x1a
    char pad1b[5];      // +0x1b
    void* strings[4];   // +0x20
};

// Builds an association type: base object, vtable, four strings and the
// default type byte.  src: reasoned name
BGSAssociationType* BuildAssociationType(BGSAssociationType* self)
{
    FUN_140151e30(self);
    self->vtable = DAT_142cb20b8;

    void** element = &self->strings[0];
    int remaining = 3;
    do {
        FUN_141b426a0(element);
        ++element;
    } while (--remaining >= 0);

    self->field1a = 0x7F;
    FUN_14055b0e0(self);
    return self;
}
}   // namespace f4m_14055b010

// @f4 0x14055b080
namespace f4m_14055b080 {
extern void* DAT_142cb20b8[]; // ??_7BGSAssociationType@@6B@

// src: Bethesda's BSFixedString
struct BSFixedString_14055b080
{
    void FUN_141b427e0(); // destructor
    void* data;
};

// src: RTTI
class BGSAssociationType
{
public:
    void FUN_14055b080();
    void FUN_140152220(); // releases the form's data
    void FUN_140152030(); // TESForm destructor

    void**                  vtable;   // 0x00
    uint8_t                 unk08[0x18];
    BSFixedString_14055b080 names[4]; // 0x20: parent/child titles, male and female
};

// Destructor.
void BGSAssociationType::FUN_14055b080()
{
    vtable = DAT_142cb20b8;
    FUN_140152220();
    BSFixedString_14055b080* name = names + 4;
    for (int32_t i = 3; i >= 0; --i)
        (--name)->FUN_141b427e0();
    FUN_140152030();
}
}   // namespace f4m_14055b080

// @f4 0x14055b0e0
namespace f4m_14055b0e0 {
// src: RTTI (BGSAssociationType vtable, slot 7 = TESForm::InitializeData, as bound for TESWeather). Clears the flags
// and resets the four association titles (parent/child x male/female) to empty case-sensitive strings.

class BSFixedStringCS;
BSFixedStringCS* FUN_141b42740(BSFixedStringCS* string, const char* text) throw();          // BSFixedStringCS(const char*) constructor, returns the string
void FUN_141b427e0(BSFixedStringCS* string) throw();                                 // ~BSFixedStringCS
BSFixedStringCS* FUN_141b428c0(BSFixedStringCS* string, const BSFixedStringCS& rhs) throw(); // operator=

class BSFixedStringCS
{
public:
    BSFixedStringCS() {}
    ~BSFixedStringCS() { FUN_141b427e0(this); }
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs) { FUN_141b428c0(this, rhs); return *this; }

    void* data;
};

class BGSAssociationType
{
public:
    virtual ~BGSAssociationType();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();

    char unk08[0x20 - 0x08];
    BSFixedStringCS associationTitles[2][2];   // 20
    uint32_t flags;                            // 40
};

void BGSAssociationType::InitializeData()
{
    flags = 0;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            BSFixedStringCS empty;
            associationTitles[i][j] = *FUN_141b42740(&empty, 0);
        }
}
}   // namespace f4m_14055b0e0

// @f4 0x14055b160
namespace f4m_14055b160 {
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
    CHUNK_MPRT = 0x5452504D,
    CHUNK_FPRT = 0x54525046,
    CHUNK_MCHT = 0x5448434D,
    CHUNK_FCHT = 0x54484346,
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

// stand-in: BSFixedString (constructor, assignment and destructor not bound yet; called by placeholder)
struct BSFixedString
{
    BSFixedString* FUN_141b42740(const char* string);           // constructor, returns this
    void FUN_141b428c0(const BSFixedString& other);             // operator=
    void FUN_141b427e0();                                       // destructor

    const char* m_data;
};

class BGSAssociationType : public TESForm
{
public:
    bool Load(TESFile* file);

    BSFixedString m_maleParentTitle;    // 20
    BSFixedString m_femaleParentTitle;  // 28
    BSFixedString m_maleChildTitle;     // 30
    BSFixedString m_femaleChildTitle;   // 38
    uint32_t m_flags;                   // 40
};

// src: RTTI (BGSAssociationType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAssociationType::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->FUN_1401312a0() != 0x7f) {
        outer.Restore();
        return false;
    }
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
        case CHUNK_MPRT: {
            char title[0x104];
            file->FUN_1401317f0(title, sizeof(title));
            BSFixedString string;
            m_maleParentTitle.FUN_141b428c0(*string.FUN_141b42740(title));
            string.FUN_141b427e0();
            break;
        }
        case CHUNK_FPRT: {
            char title[0x104];
            file->FUN_1401317f0(title, sizeof(title));
            BSFixedString string;
            m_femaleParentTitle.FUN_141b428c0(*string.FUN_141b42740(title));
            string.FUN_141b427e0();
            break;
        }
        case CHUNK_MCHT: {
            char title[0x104];
            file->FUN_1401317f0(title, sizeof(title));
            BSFixedString string;
            m_maleChildTitle.FUN_141b428c0(*string.FUN_141b42740(title));
            string.FUN_141b427e0();
            break;
        }
        case CHUNK_FCHT: {
            char title[0x104];
            file->FUN_1401317f0(title, sizeof(title));
            BSFixedString string;
            m_femaleChildTitle.FUN_141b428c0(*string.FUN_141b42740(title));
            string.FUN_141b427e0();
            break;
        }
        case CHUNK_DATA:
            file->FUN_1401317f0(&m_flags, 4);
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
    outer.Restore();
    return true;
}
}   // namespace f4m_14055b160

// @f4 0x14055b480
namespace f4m_14055b480 {
uint64_t FUN_141b42900(uint64_t);

void FUN_14055b480(int64_t argument1,int argument2,int argument3)

{
  char *destination1;
  
  destination1 = (char *)FUN_141b42900((uint64_t)(argument1 + ((int64_t)argument3 + ((int64_t)argument2 + 2) * 2) *
                                                 8));
  if (((destination1 == (char *)0x0) || (*destination1 == '\0')) && (argument3 == 1)) {
    FUN_141b42900((uint64_t)(argument1 + ((int64_t)argument2 + 2) * 0x10));
  }
  return;
}
}   // namespace f4m_14055b480

// @f4 0x14055b4e0
namespace f4m_14055b4e0 {
class TESForm;
class BGSAssociationType;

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
ConcreteFormFactory<BGSAssociationType, 127>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(127, this);
}
}   // namespace f4m_14055b4e0

// @f4 0x14055b550
namespace f4m_14055b550 {
class TESForm;
class BGSAssociationType;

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
ConcreteFormFactory<BGSAssociationType, 127>::~ConcreteFormFactory()
{
    FUN_140151c30(127);
    FUN_140151af0(this);
}
}   // namespace f4m_14055b550

// @f4 0x14055b5b0
namespace f4m_14055b5b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class BGSAssociationType;
class IFormFactory;
void FUN_140151af0(IFormFactory* factory) throw();
void FUN_140151c30(uint8_t formType) throw();

class __declspec(novtable) IFormFactory
{
public:
    virtual ~IFormFactory() throw()
    {
        FUN_140151af0(this);
    }
};

template<class Form, unsigned int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual __forceinline ~ConcreteFormFactory() throw()
    {
        FUN_140151c30(FormType);
    }
};

class AssociationTypeFactory : public ConcreteFormFactory<BGSAssociationType, 0x7f>
{
public:
    AssociationTypeFactory* FUN_14055b5b0(uint32_t flags);
};

AssociationTypeFactory* AssociationTypeFactory::FUN_14055b5b0(uint32_t flags)
{
    this->ConcreteFormFactory<BGSAssociationType, 0x7f>::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_14055b5b0

// @f4 0x14055b620
namespace f4m_14055b620 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSAssociationType (form type 0x7f).
struct BGSAssociationTypeFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb2318; // ConcreteFormFactory<BGSAssociationType, 127> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSAssociationTypeFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSAssociationTypeFormFactory* ConcreteObjectFormFactory_BGSAssociationType_ScalarDeletingDestructor(BGSAssociationTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb2318;
    FUN_140151c30(0x7f);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055b620

// @f4 0x14055b690
namespace f4m_14055b690 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142cb20b8[];

struct SubObj_14055b690
{
    uint64_t unk00;                   
};

struct AssocObj_14055b690
{
    void* vftable;                    
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    SubObj_14055b690 subs[4];         
};

void FUN_140152220(AssocObj_14055b690* object);
void FUN_141b427e0(SubObj_14055b690* sub);
void FUN_140152030(AssocObj_14055b690* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

AssocObj_14055b690* FUN_14055b690(AssocObj_14055b690* object, int flags)
{
    object->vftable = DAT_142cb20b8;
    FUN_140152220(object);

    SubObj_14055b690* current = &object->subs[4];
    int count = 3;
    do {
        --current;
        FUN_141b427e0(current);
    } while (--count >= 0);

    FUN_140152030(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_14055b690

// @f4 0x14055b730
namespace f4m_14055b730 {
class MemoryManager;
class BGSAssociationType;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAssociationType* FUN_14055b010(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAssociationType, static_cast<ENUM_FORM_ID>(127)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSAssociationType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSAssociationType* ConcreteFormFactory<BGSAssociationType, static_cast<ENUM_FORM_ID>(127)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x48;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14055b010(storage);
    }
    return nullptr;
}
}   // namespace f4m_14055b730

// @f4 0x14055b780
namespace f4m_14055b780 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSAssociationType;

const ENUM_FORM_ID kASTP = static_cast<ENUM_FORM_ID>(0x7F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSAssociationType, kASTP>*)
{
    return kASTP;
}
}   // namespace f4m_14055b780

// @f4 0x14055b790
namespace f4m_14055b790 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055b790(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055b790

// @f4 0x14055b7a0
namespace f4m_14055b7a0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAssociationType;

const OBJECT_CATEGORY_TYPE kBGSAssociationTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSAssociationType, static_cast<ENUM_FORM_ID>(0x7F),
    static_cast<OBJECT_TYPE>(82), kBGSAssociationTypeObjectCategory> BGSAssociationTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSAssociationTypeObjectFactory*)
{
    return kBGSAssociationTypeObjectCategory;
}
}   // namespace f4m_14055b7a0

// @f4 0x14055b7b0
namespace f4m_14055b7b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14055b7b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055b7b0

// @f4 0x14055b7c0
namespace f4m_14055b7c0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAssociationType;

const OBJECT_TYPE kBGSAssociationTypeObjectType = static_cast<OBJECT_TYPE>(82);
typedef ConcreteObjectFormFactory<
    BGSAssociationType, static_cast<ENUM_FORM_ID>(0x7F),
    kBGSAssociationTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSAssociationTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSAssociationTypeObjectFactory*)
{
    return kBGSAssociationTypeObjectType;
}
}   // namespace f4m_14055b7c0

// @f4 0x14055b7d0
namespace f4m_14055b7d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14055b7d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14055b7d0

// @f4 0x14055b7f0
namespace f4m_14055b7f0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14055b7f0(void **item);
};

bool HolderStub::FUN_14055b7f0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14055b7f0

// @f4 0x14055b830
namespace f4m_14055b830 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14055b830(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14055b830

// @f4 0x14055b840
namespace f4m_14055b840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14055b840(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055b840

// @f4 0x14055b890
namespace f4m_14055b890 {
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

bool FUN_14055b890(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055b890

// @f4 0x14055b970
namespace f4m_14055b970 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }

    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0;

class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;
class ActorValueInfo;
class BGSArtObject;

struct PART_DATA
{
    float fDamageMult;
    BGSDebris* pExplosionGenericDebris;
    BGSExplosion* pExplosion;
    float fExplosionGenericDebrisScale;
    BGSDebris* pDismemberGenericDebris;
    BGSExplosion* pDismemberExplosion;
    float fDismemberGenericDebrisScale;
    BGSDebris* pOnCrippleGenericDebris;
    BGSExplosion* pOnCrippleExplosion;
    float fOnCrippleGenericDebrisScale;
    NiPoint3 kGoreTranslate;
    NiPoint3 kGoreRotate;
    BGSImpactDataSet* pDismemberImpactDataSet;
    BGSImpactDataSet* pExplosionImpactDataSet;
    BGSImpactDataSet* pOnCrippleImpactDataSet;
    ActorValueInfo* pActorValue;
    BGSArtObject* pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags;
    unsigned char cType;
    unsigned char cHealthPercent;
    unsigned char cToHitChance;
    unsigned char cExplosionChance;
    unsigned char ucNonLethalDismembermentChance;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    unsigned char cOnCrippleDecalCount;
    unsigned char cExplosionDecalCount;
    unsigned char cGeometrySegmentIndex;

    void Initialize();
};

// src: PC_PDB_2019 0x14055b970
void PART_DATA::Initialize()
{
    fDamageMult = 1.0f;
    pExplosionGenericDebris = 0;
    pExplosion = 0;
    fExplosionGenericDebrisScale = 1.0f;
    pDismemberGenericDebris = 0;
    pDismemberExplosion = 0;
    fDismemberGenericDebrisScale = 1.0f;
    pOnCrippleGenericDebris = 0;
    pOnCrippleExplosion = 0;
    fOnCrippleGenericDebrisScale = 1.0f;
    kGoreTranslate = DAT_145c08da0;
    kGoreRotate = DAT_145c08da0;
    pDismemberImpactDataSet = 0;
    pExplosionImpactDataSet = 0;
    pOnCrippleImpactDataSet = 0;
    fExplosionSpecialDebrisScale = 1.0f;
    cFlags = 0;
    cType = 0xff;
    cHealthPercent = 5;
    cToHitChance = 100;
    pActorValue = 0;
    pArtObject = 0;
    cExplosionChance = 0;
    ucNonLethalDismembermentChance = 0;
    cDismemberGenericDebrisCount = 0;
    cOnCrippleGenericDebrisCount = 0;
    cExplosionGenericDebrisCount = 0;
    cDismemberDecalCount = 0;
    cOnCrippleDecalCount = 0;
    cExplosionDecalCount = 0;
    cGeometrySegmentIndex = 0;
}
}   // namespace f4m_14055b970

// @f4 0x14055ba40
namespace f4m_14055ba40 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint32_t header;
    uint64_t headerForms[2];
    uint32_t type;
    uint64_t typeForms[2];
    uint32_t kind;
    uint64_t extraForms[2];
    uint32_t extendedState;
    uint32_t attributes[6];
    uint64_t relatedForms[2];
    uint64_t additionalForm, primaryForm, secondaryForm;
    uint32_t state;
    unsigned char flags[13];

    void FUN_14055ba40(SavedRecordReader* reader);
};

void SavedRecord::FUN_14055ba40(SavedRecordReader* reader) {
    uint32_t headerID = 0;
    uint32_t secondHeaderID = 0;
    uint32_t typeID = 0;
    uint32_t secondTypeID = 0;
    uint32_t relatedID = 0;
    uint32_t secondRelatedID = 0;
    uint32_t primaryID = 0;
    uint32_t secondaryID = 0;
    uint32_t extraID = 0;
    uint32_t secondExtraID = 0;
    uint32_t additionalID = 0;
    reader->ReadBytes(&header, 4);
    reader->ReadBytes(&headerID, 4);
    reader->ReadBytes(&secondHeaderID, 4);
    reader->ReadBytes(&type, 4);
    reader->ReadBytes(&typeID, 4);
    reader->ReadBytes(&secondTypeID, 4);
    reader->ReadBytes(&kind, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&relatedID, 4);
    reader->ReadBytes(&secondRelatedID, 4);
    reader->ReadBytes(&state, 4);
    reader->ReadBytes(&flags[0], 1);
    reader->ReadBytes(&flags[1], 1);
    reader->ReadBytes(&flags[2], 1);
    reader->ReadBytes(&primaryID, 4);
    reader->ReadBytes(&flags[3], 1);
    reader->ReadBytes(&flags[4], 1);
    if (reader->version >= 100)
        reader->ReadBytes(&flags[5], 1);
    reader->ReadBytes(&flags[6], 1);
    reader->ReadBytes(&flags[8], 1);
    reader->ReadBytes(&flags[9], 1);
    reader->ReadBytes(&flags[11], 1);
    reader->ReadBytes(&flags[12], 1);
    if (reader->version >= 95) {
        reader->ReadBytes(&secondaryID, 4);
        reader->ReadBytes(&extraID, 4);
        reader->ReadBytes(&secondExtraID, 4);
        reader->ReadBytes(&additionalID, 4);
        reader->ReadBytes(&extendedState, 4);
        reader->ReadBytes(&flags[7], 1);
        reader->ReadBytes(&flags[10], 1);
    }
    headerForms[0] = headerID;
    headerForms[1] = secondHeaderID;
    typeForms[0] = typeID;
    typeForms[1] = secondTypeID;
    relatedForms[0] = relatedID;
    relatedForms[1] = secondRelatedID;
    primaryForm = primaryID;
    secondaryForm = secondaryID;
    extraForms[0] = extraID;
    extraForms[1] = secondExtraID;
    additionalForm = additionalID;
}
}   // namespace f4m_14055ba40
