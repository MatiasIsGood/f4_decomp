// src/f4staging/f4blk_140310000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x1403110f0
namespace f4m_1403110f0 {
uint64_t FUN_140151e30();
uint64_t FUN_14015fd20(uint64_t);
uint64_t FUN_140169080(uint64_t);

extern unsigned char DAT_142c759d8[];
extern unsigned char DAT_142c75c38[];

uint64_t FUN_1403110f0(uint64_t arg1)
{
    FUN_140151e30();
    FUN_14015fd20(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c759d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c75c38);
    FUN_140169080(arg1 + 0xf8);
    FUN_140169080(arg1 + 0x108);
    FUN_140169080(arg1 + 0x118);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x58;
    return arg1;
}
}   // namespace f4m_1403110f0

// @f4 0x140311170
namespace f4m_140311170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0xd0];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0xf];
    unsigned char m108; // +0x108
    uint8_t pad109[0xf];
    unsigned char m118; // +0x118
    uint8_t pad119[0xf];
    Object2* m128; // +0x128
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c759d8[];
extern unsigned char DAT_142c75c38[];
void FUN_140152030(void*);
void FUN_14015fd60(void*);
void FUN_1401690c0(void*);

void FUN_140311170(Object* apArg1)
{
    apArg1->m0 = DAT_142c759d8;
    apArg1->m20 = DAT_142c75c38;
    if (apArg1->m128 != 0)
    {
        Object2* value = apArg1->m128;
        long count0 = _InterlockedDecrement((long*)&apArg1->m128->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    FUN_1401690c0(&apArg1->m118);
    FUN_1401690c0(&apArg1->m108);
    FUN_1401690c0(&apArg1->mf8);
    FUN_14015fd60(&apArg1->m20);
    FUN_140152030(apArg1);
}
}   // namespace f4m_140311170

// @f4 0x140311200
namespace f4m_140311200 {
// Does nothing (an empty override or callback).
void FUN_140311200()
{
}
}   // namespace f4m_140311200

// @f4 0x140311210
namespace f4m_140311210 {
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
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_NAM7 = 0x374D414E,
    CHUNK_NAM8 = 0x384D414E,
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
    void FUN_1401523a0(TESFile* file, void* data, uint16_t size); // copies the chunk into data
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


namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void FUN_141b47f50();                                     // Allocate
        void FUN_141b47fb0();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory, read value by value
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

// src: symbol map (EffectShaderData::LoadFrom)
struct EffectShaderData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& stream);

    uint8_t pad00[0xa8];
};

// src: RTTI (TESEffectShader)
class TESEffectShader : public TESForm, public TESModel
{
public:
    virtual bool Load(TESFile* file);

    EffectShaderData m_data;                // 50 DATA / DNAM
    TESTexture m_fillTexture;               // f8 ICON
    TESTexture m_holesTexture;              // 108 NAM7
    TESTexture m_membranePaletteTexture;    // 118 NAM8
};

// src: symbol map (TESEffectShader::Load)
bool TESEffectShader::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x58)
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
        case CHUNK_MODL:
        case CHUNK_MODT:
            FUN_1401600f0(file);
            break;
        case CHUNK_ICON:
            m_fillTexture.FUN_140169570(file);
            break;
        case CHUNK_NAM7:
            m_holesTexture.FUN_140169570(file);
            break;
        case CHUNK_NAM8:
            m_membranePaletteTexture.FUN_140169570(file);
            break;
        case CHUNK_DATA:
            if (file->m_formVersion < 0x3e)
                FUN_1401523a0(file, &m_data, sizeof(m_data));
            else
                FUN_1401523a0(file, 0, 0);
            break;
        case CHUNK_DNAM: {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = file->m_chunkSize;
            stream.FUN_141b47f50();
            stream.Start(file->m_formVersion);
            if (file->FUN_1401317f0(stream.m_data, stream.m_size))
                m_data.LoadFrom(stream);
            stream.FUN_141b47fb0();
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
}   // namespace f4m_140311210

// @f4 0x140311510
namespace f4m_140311510 {
uint64_t FUN_140153d70(uint64_t, uint8_t);
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_14082f6b0(uint32_t);

void FUN_140311510(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            outputValue1 = value191;
            const uint64_t callResult401 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult401);
            const uint32_t value581 = outputValue1;
            const uint64_t callResult621 = FUN_14082f6b0(value581);
            *reinterpret_cast<uint64_t*>(arg1 + 0xc0) = callResult621;
        }
        FUN_140153d70(arg1, 1);
    }
}
}   // namespace f4m_140311510

// @f4 0x140311af0
namespace f4m_140311af0 {
struct NiAVObject_140311af0;
struct EffectTarget_140311af0;
struct ChildObject_140311af0;

struct BSFixedString_140311af0 {
    const char* unk00;                    
};

struct EffectTarget_140311af0 {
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
    virtual void unk148();                
    virtual void unk150();                
    virtual void unk158();                
    virtual void unk160();                
    virtual void unk168();                
    virtual void unk170();                
    virtual void unk178();                
    virtual void unk180();                
    virtual void unk188();                
    virtual void unk190();                
    virtual void unk198();                
    virtual void unk1a0();                
    virtual void unk1a8();                
    virtual void unk1b0();                
    virtual void unk1b8();                
    virtual void unk1c0();                
    virtual void unk1c8();                
    virtual void unk1d0();                
    virtual bool unk1d8();                

    uint8_t unk08Pad[0x28];               
    uint64_t unk30Value;                  
};

struct BSEffectShaderData_140311af0 {
    void* unk00;                          
    bool (*unk08)(void* target);          
};

struct ChildObject_140311af0 {
    uint8_t unk00[0x10];                  
    void* unk10;                          
    uint8_t unk18[0x110];                 
    NiAVObject_140311af0** items;         
    uint16_t unk130;                      
    uint16_t count;                       
};

struct NiAVObject_140311af0 {
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10();                 
    virtual void unk18();                 
    virtual ChildObject_140311af0* unk20();
    virtual void unk28();                 
    virtual void unk30();                 
    virtual void unk38();                 
    virtual void* unk40();                

    void* unk08Data;                      
    BSFixedString_140311af0 name;         
    uint8_t unk18Pad[0x120];              
    EffectTarget_140311af0* unk138;       
};

struct TESEffectShader_140311af0 {
    uint8_t unk00[0xe8];                  
    uint32_t flags;                       
};

extern BSFixedString_140311af0 DAT_1458e3328;
extern uint32_t DAT_1458e3330;
extern BSFixedString_140311af0 DAT_1458e3338;
extern uint8_t DAT_142b63d00;
extern uint8_t DAT_142b63cf0;

void FUN_141b41d40(BSFixedString_140311af0* string, const char* value);
void FUN_142936bcc(void* table);
void FUN_1401d1df0(EffectTarget_140311af0* user, BSEffectShaderData_140311af0* block);

static inline bool ReadFlag_140311af0(const bool* flag)
{
    return *flag;
}

uint32_t FUN_140311af0(TESEffectShader_140311af0* shader, NiAVObject_140311af0* object,
                       BSEffectShaderData_140311af0* effectData, bool useAll)
{
    EffectTarget_140311af0* target;
    uint32_t result = 0;
    if (object == 0)
        goto done;

    if (object->unk40() != 0)
    {
        uint32_t flags = DAT_1458e3330;
        target = object->unk138;
        if ((flags & 1) == 0)
        {
            DAT_1458e3330 = flags | 1;
            FUN_141b41d40(&DAT_1458e3328, "Screen:0");
            FUN_142936bcc(&DAT_142b63d00);
            flags = DAT_1458e3330;
        }
        if ((flags & 2) == 0)
        {
            DAT_1458e3330 = flags | 2;
            FUN_141b41d40(&DAT_1458e3338, "ScreenDust:0");
            FUN_142936bcc(&DAT_142b63cf0);
        }
        if (target == 0)
            goto done;
        if (!target->unk1d8())
            goto done;
        if (object->name.unk00 == DAT_1458e3328.unk00)
            goto done;
        if (object->name.unk00 == DAT_1458e3338.unk00)
            goto done;

        unsigned char flagByte = static_cast<unsigned char>(shader->flags >> 5);
        if ((flagByte & 1) != 0)
        {
            uint64_t value = target->unk30Value;
            if ((value & 0x400) > 0)
                goto checkFlag;
            if ((value & 0x200000) <= 0)
                goto done;
        }

checkFlag:
        if (ReadFlag_140311af0(&useAll))
        {
            if ((target->unk30Value & 0x2000000000000ULL) <= 0)
                goto done;
        }
        result = 1;
        FUN_1401d1df0(target, effectData);
        goto done;
    }

    {
        ChildObject_140311af0* children = object->unk20();
        if (children == 0)
            goto done;
        if (effectData != 0)
        {
            if (effectData->unk08 != 0)
            {
                if (effectData->unk08(&children->unk10))
                    goto done;
            }
        }
        for (uint32_t index = 0; index < children->count; ++index)
        {
            NiAVObject_140311af0* child = children->items[index];
            result += FUN_140311af0(shader, child, effectData, ReadFlag_140311af0(&useAll));
        }
    }

done:
    return result;
}
}   // namespace f4m_140311af0

// @f4 0x140311cc0
namespace f4m_140311cc0 {
// BSEffectShaderData  // src: PDB 1.10.155
struct BSEffectShaderData {
    volatile long uiRefCount;   // 0x0
    char pad0[0x4];
    bool (*pNodeFilterFunction)(const BSFixedString* name);   // 0x8
};

// BSShaderProperty  // src: PDB 1.10.155
struct BSShaderProperty {
    char pad0[0x2c];
    int iLastRenderPassState;   // 0x2c
    char pad1[0x20];
    BSEffectShaderData* pEffectData;   // 0x50
};

// BSEffectShaderData::`scalar deleting destructor'  // src: PDB 1.10.155
void FUN_1401d1940(BSEffectShaderData* pEffectData, int flags);

// BSShaderProperty::ClearRenderPasses  // src: PDB 1.10.155
void FUN_1427bc4c0(BSShaderProperty* pShaderProperty);

struct NiNode;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject {
    virtual void* slot0() {}
    virtual void* slot1() {}
    virtual void* slot2() {}
    virtual void* slot3() {}
    virtual NiNode* IsNode_2() { return nullptr; }   // slot 4, vtable +0x20
    virtual void* slot5() {}
    virtual void* slot6() {}
    virtual void* slot7() {}
    virtual NiAVObject* IsGeometry() { return nullptr; }   // slot 8, vtable +0x40

    char pad[0x130];
    BSShaderProperty* m_spControllers;   // 0x138
};

// NiNode  // src: PDB 1.10.155
struct NiNode {
    char pad0[0x10];
    BSFixedString m_kName;   // 0x10
    char pad1[0x110];
    NiAVObject** m_pChildren;   // 0x128
    char pad2[0x2];
    unsigned short m_usSize;   // 0x132
};

// TESEffectShader  // src: PDB 1.10.155
struct TESEffectShader {};

extern "C" long _InterlockedDecrement(volatile long* value);

// TESEffectShader::StopEffectShader  // src: PDB 1.10.155
void FUN_140311cc0(TESEffectShader* apEffectShader, NiAVObject* apObject,
                   BSEffectShaderData* apEffectShaderData)
{
    if (apObject == nullptr)
        return;

    if (apObject->IsGeometry() != nullptr) {
        BSShaderProperty* pShader = apObject->m_spControllers;
        if (pShader == nullptr)
            return;
        BSEffectShaderData* pEffectData = pShader->pEffectData;
        if (pEffectData != apEffectShaderData)
            return;
        pShader->iLastRenderPassState = 0x7FFFFFFF;
        if (pEffectData != nullptr && _InterlockedDecrement(&pEffectData->uiRefCount) == 0) {
            BSEffectShaderData* pToDelete = pShader->pEffectData;
            if (pToDelete != nullptr)
                FUN_1401d1940(pToDelete, 1);
        }
        pShader->pEffectData = nullptr;
        FUN_1427bc4c0(pShader);
    } else {
        NiNode* pNode = apObject->IsNode_2();
        if (pNode == nullptr)
            return;
        if (apEffectShaderData != nullptr) {
            bool (*pFilter)(const BSFixedString*) = apEffectShaderData->pNodeFilterFunction;
            if (pFilter != nullptr && pFilter(&pNode->m_kName))
                return;
        }
        for (unsigned int i = 0; i < pNode->m_usSize;
             FUN_140311cc0(apEffectShader, pNode->m_pChildren[i++], apEffectShaderData))
        {
        }
    }
}
}   // namespace f4m_140311cc0
