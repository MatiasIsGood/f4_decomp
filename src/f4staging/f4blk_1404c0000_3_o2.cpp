// src/f4staging/f4blk_1404c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1404c30a0
namespace f4m_1404c30a0 {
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
    CHUNK_TX00 = 0x30305854,
    CHUNK_TX01 = 0x31305854,
    CHUNK_TX02 = 0x32305854,
    CHUNK_TX03 = 0x33305854,
    CHUNK_TX04 = 0x34305854,
    CHUNK_TX05 = 0x35305854,
    CHUNK_TX06 = 0x36305854,
    CHUNK_TX07 = 0x37305854,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_DODT = 0x54444F44,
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

// Decal data of a texture set (DODT).  src: symbol map (LoadDecalData takes a DecalData&)
class DecalData
{
public:
    DecalData* FUN_1404c48c0();                                 // constructor, returns this

    uint8_t pad00[0x24];
};

bool LoadDecalData(DecalData& data, TESFile* file);

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);   // creates the singleton

extern MemoryManager DAT_1438cc980;                             // the memory manager singleton
extern uint32_t DAT_1438cce00;                                  // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// A resource ID (directory, file and extension hashes).  src: modding community (BSResource::ID)
struct ResourceID
{
    uint32_t m_file;
    uint32_t m_extension;
    uint32_t m_directory;
};

void FUN_141c96fb0(const char* path, ResourceID* id);             // hashes a path into an ID

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// The renderer-side texture set.  src: modding community (BSTextureSet)
class BSTextureSet
{
public:
    virtual ~BSTextureSet();

    uint32_t m_refCount;            // 08
};

class BGSTextureSet : public TESBoundObject, public BSTextureSet
{
public:
    bool Load(TESFile* file);

    BSFixedString m_materialName;   // 78
    TESTexture m_textures[8];       // 80
    DecalData* m_decalData;         // 100
    uint16_t m_flags;               // 108
    ResourceID m_textureIDs[8];     // 10c
};

// src: RTTI (BGSTextureSet vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSTextureSet::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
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
        case CHUNK_TX00:
            m_textures[0].FUN_140169570(file);
            break;
        case CHUNK_TX01:
            m_textures[1].FUN_140169570(file);
            break;
        case CHUNK_TX03:
            m_textures[2].FUN_140169570(file);
            break;
        case CHUNK_TX04:
            m_textures[3].FUN_140169570(file);
            break;
        case CHUNK_TX05:
            m_textures[4].FUN_140169570(file);
            break;
        case CHUNK_TX02:
            m_textures[5].FUN_140169570(file);
            break;
        case CHUNK_TX06:
            m_textures[6].FUN_140169570(file);
            break;
        case CHUNK_TX07:
            m_textures[7].FUN_140169570(file);
            break;
        case CHUNK_DNAM:
            file->FUN_1401317f0(&m_flags, 2);
            break;
        case CHUNK_MNAM: {
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* name = buffer.m_data;
            file->FUN_140131a50(name);
            m_materialName = name;
            buffer.FUN_141b0ed40();
            break;
        }
        case CHUNK_DODT:
            if (!m_decalData) {
                void* memory = GetMemoryManager().Allocate(sizeof(DecalData), 0, false);
                m_decalData = memory ? static_cast<DecalData*>(memory)->FUN_1404c48c0() : 0;
            }
            LoadDecalData(*m_decalData, file);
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
    for (uint32_t i = 0; i < 8; ++i)
        FUN_141c96fb0(m_textures[i].m_textureName.FUN_141b41fe0(), &m_textureIDs[i]);
    FUN_140153d70(true);
    outer.Restore();
    return true;
}
}   // namespace f4m_1404c30a0

// @f4 0x1404c3460
namespace f4m_1404c3460 {
void FUN_1404c3c10();

void FUN_1404c3460(void)
{
    FUN_1404c3c10();
    return;
}
}   // namespace f4m_1404c3460

// @f4 0x1404c3560
namespace f4m_1404c3560 {
struct Form;
struct Reference;

extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140323630(Form* form, Reference* reference);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_1404c3560(Form* form, Reference* reference)
{
    AllocationContextScope context;
    context.Enter(0x5c);
    FUN_140323630(form, reference);
    context.Leave();
}
}   // namespace f4m_1404c3560

// @f4 0x1404c35b0
namespace f4m_1404c35b0 {
uint64_t FUN_1404c35b0(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) >= static_cast<int32_t>(8))) {
        return (((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + 8) << 4) + arg1);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1404c35b0

// @f4 0x1404c35d0
namespace f4m_1404c35d0 {
struct SlotEntry_1404c35d0 {
    uint8_t flag;
    uint8_t unk01[15];
};

struct SlotOwner_1404c35d0 {
    uint8_t unk00[0x88];
    SlotEntry_1404c35d0 entries[8];
};

void* FUN_141b41fe0(void* entry);

SlotEntry_1404c35d0* FUN_1404c35d0(SlotOwner_1404c35d0* owner, int index)
{
    SlotEntry_1404c35d0* result = 0;
    if (index < 8)
    {
        SlotEntry_1404c35d0* entry = &owner->entries[index];
        result = (SlotEntry_1404c35d0*)FUN_141b41fe0(entry);
        if (result != 0 && result->flag == 0)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1404c35d0

// @f4 0x1404c3690
namespace f4m_1404c3690 {
struct Record_1404c3690
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned char member;
};

// src: reasoned - returns the embedded member address, preserving null inputs.
void* GetOptionalEmbeddedMember(Record_1404c3690* record)
{
    if (record)
        return &record->member;
    return 0;
}
}   // namespace f4m_1404c3690

// @f4 0x1404c3800
namespace f4m_1404c3800 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    void* pData;
};

struct TextureEntry {
    BSFixedString name;
    uint64_t unk08;
};

extern "C" unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern "C" void DAT_142b57d10(void);

// src: PC_PDB_2019 0x1404c3800
BSFixedString const& FUN_1404c3800(TextureEntry const* self, int aiType)
{
    unsigned int idx;
    switch (aiType)
    {
    case 0: idx = 0; break;
    case 1: idx = 1; break;
    case 2: idx = 2; break;
    case 3: idx = 3; break;
    case 4: idx = 4; break;
    case 6: idx = 6; break;
    case 7: idx = 7; break;
    case 5: idx = 5; break;
    default:
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            (&DAT_1458d4170)->BSFixedString::BSFixedString(DAT_142c4bb83);
            atexit(&DAT_142b57d10);
        }
        return DAT_1458d4170;
    }
    return self[(size_t)idx + 2].name;
}
}   // namespace f4m_1404c3800

// @f4 0x1404c3940
namespace f4m_1404c3940 {
struct TexturePath
{
    const char* path;
    uint64_t pathState;
};

struct TextureSet
{
    void* dispatch;
    void* formState;
    void* editorState;
    void* textureState;
    TexturePath diffuse;
    TexturePath normal;
    TexturePath specular;
    TexturePath glow;
    TexturePath height;
    TexturePath environment;
    TexturePath environmentMask;
    TexturePath auxiliary;

    const char* FUN_1404c3940(int32_t slot) const;
};

const char* FUN_141b41fe0(const TexturePath* path);

const char* TextureSet::FUN_1404c3940(int32_t slot) const
{
    const char* path = 0;
    switch (slot)
    {
    case 0: path = FUN_141b41fe0(&diffuse); break;
    case 1: path = FUN_141b41fe0(&normal); break;
    case 2: path = FUN_141b41fe0(&specular); break;
    case 3: path = FUN_141b41fe0(&glow); break;
    case 4: path = FUN_141b41fe0(&height); break;
    case 6: path = FUN_141b41fe0(&environmentMask); break;
    case 7: path = FUN_141b41fe0(&auxiliary); break;
    case 5: path = FUN_141b41fe0(&environment); break;
    }
    if (path && !*path)
        path = 0;
    return path;
}
}   // namespace f4m_1404c3940

// @f4 0x1404c3b50
namespace f4m_1404c3b50 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSShaderProperty, reduced)
class BSShaderProperty
{
public:
    // src: PC_PDB_2019 (BSShaderProperty::TextureTypeEnum)
    enum TextureTypeEnum
    {
        BSTT_DIFFUSE = 0,
        BSTT_NORMAL = 1,
        BSTT_SMOOTHSPEC = 2,
        BSTT_GREYSCALE = 3,
        BSTT_GLOW = 4,
        BSTT_WRINKLES = 5,
        BSTT_SPECULAR = 6,
        BSTT_LIGHTING = 7
    };
};

// src: PC_PDB_2019 (TESTexture, reduced)
class TESTexture
{
public:
    virtual ~TESTexture();

    void SetTextureName(char* apName) throw();

    void* textureName;   // 08
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    char pad08[0x68 - 0x08];
};

// src: PC_PDB_2019 (BSTextureSet, reduced)
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char* aFilename) = 0;

    char pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (BGSTextureSet, reduced)
class BGSTextureSet : public TESBoundObject, public BSTextureSet
{
public:
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char* aFilename);

    void* cMaterialName;       // 78
    TESTexture TexturesA[8];   // 80
};

// src: PC_PDB_2019 0x1404c3b50
void BGSTextureSet::SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char* aFilename)
{
    MemoryContextScope scope(0x62);
    switch (aiType)
    {
    case BSShaderProperty::BSTT_DIFFUSE:
        TexturesA[0].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_NORMAL:
        TexturesA[1].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_SMOOTHSPEC:
        TexturesA[2].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_GREYSCALE:
        TexturesA[3].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_GLOW:
        TexturesA[4].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_SPECULAR:
        TexturesA[6].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_LIGHTING:
        TexturesA[7].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_WRINKLES:
        TexturesA[5].SetTextureName(const_cast<char*>(aFilename));
        break;
    }
}
}   // namespace f4m_1404c3b50

// @f4 0x1404c3c10
namespace f4m_1404c3c10 {
// src: PC_PDB_2019 0x1404c3c10

extern "C" __declspec(thread) char tlsLead_1404c3c10[0x9c0];
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;
extern char DAT_142c4bb83[];

class BSFixedString
{
public:
    const char* data;                                    

    BSFixedString& operator=(const char* text);
    unsigned int QLength() const;
    const char* QString() const;
};

struct NameProvider_1404c3c10
{
    virtual void unk00();    
    virtual void unk08();    
    virtual void unk10();    
    virtual void unk18();    
    virtual void unk20();    
    virtual void unk28();    
    virtual void unk30();    
    virtual void unk38();    
    virtual void unk40();    
    virtual void unk48();    
    virtual void unk50();    
    virtual void unk58();    
    virtual void unk60();    
    virtual void unk68();    
    virtual void unk70();    
    virtual void unk78();    
    virtual void unk80();    
    virtual void unk88();    
    virtual void unk90();    
    virtual void unk98();    
    virtual void unka0();    
    virtual void unka8();    
    virtual void unkb0();    
    virtual void unkb8();    
    virtual void unkc0();    
    virtual void unkc8();    
    virtual void unkd0();    
    virtual void unkd8();    
    virtual void unke0();    
    virtual void unke8();    
    virtual void unkf0();    
    virtual void unkf8();    
    virtual void unk100();   
    virtual void unk108();   
    virtual void unk110();   
    virtual void unk118();   
    virtual void unk120();   
    virtual void unk128();   
    virtual void unk130();   
    virtual void unk138();   
    virtual void unk140();   
    virtual const char* unk148(uint32_t index);   
};

struct StringSlot_1404c3c10
{
    BSFixedString value;   
    uint64_t unk08;                  
};

struct BGSTextureSet
{
    uint8_t unk00[0x78];                    
    BSFixedString name;           
    uint64_t unk80;                         
    StringSlot_1404c3c10 slots[8];          
    uint16_t flags;                         
    uint8_t unk10a[0x66];                   
    BSFixedString secondaryName;  
    uint8_t flag178;                        
    uint8_t unk179[0x4f];                   
    BSFixedString tertiaryName;   
    uint8_t unk1d0[0x30];                   
    uint8_t flag200;                        
    uint8_t unk201[0x13f];                  
    NameProvider_1404c3c10* provider;
    void GetTexturesFromMaterial();       
};

struct AllocationContextScope_1404c3c10
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

namespace BSResource { enum ErrorCode { Okay = 0, Fail = 1 }; }
class BSShaderData { public: char data[8]; };
namespace BSMaterialDB
{
    BSResource::ErrorCode Demand(const char* text, BSShaderData& data, bool flag);
}

void BGSTextureSet::GetTexturesFromMaterial()
{
    if (!name.QLength())
        return;

    const char* text = name.QString();
    if (BSMaterialDB::Demand(text, *(BSShaderData*)&secondaryName, false) == 0)
        ;
    else
    {
        name = DAT_142c4bb83;
        return;
    }

    uint32_t index = 0;
    while (index < 8)
    {
        const char* slotText = provider ? provider->unk148(index) : 0;
        AllocationContextScope_1404c3c10 outer;
        outer.Enter(0x62);
        if ((int)index < 8)
        {
            AllocationContextScope_1404c3c10 inner;
            inner.Enter(0x62);
            slots[(int)index].value = slotText;
            inner.Leave();
        }
        ++index;
        outer.Leave();
    }

    if (flag200)
        flags |= 4;
    else
    {
        uint32_t clearMask = 0xfffb;
        flags &= clearMask;
    }

    if (flag178)
    {
        uint32_t clearMask = 0xfffe;
        flags &= clearMask;
    }
    else
        flags |= 1;

    if (tertiaryName.QLength())
        BSMaterialDB::Demand(tertiaryName.QString(), *(BSShaderData*)&secondaryName, false);
}
}   // namespace f4m_1404c3c10
