#include "f4_common.h"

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
    CHUNK_KSIZ = 0x5A49534B,
    CHUNK_IDLF = 0x464C4449,
    CHUNK_IDLC = 0x434C4449,
    CHUNK_IDLA = 0x414C4449,
    CHUNK_IDLT = 0x544C4449,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_QNAM = 0x4D414E51,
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

class TESIdleForm;
class BGSKeyword;

// src: symbol map (the game's global array operators)
void* operator new[](size_t size);
void operator delete[](void* memory);

// src: symbol map (LoadBGSIdleCollectionHelper::LoadIdleArray)
namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* file, uint8_t count, TESIdleForm**& idles);
}

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSKeywordForm::Load)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void Load(TESFile* file);

    BGSKeyword** m_keywords;    // 08
    uint32_t m_numKeywords;     // 10
    uint8_t pad14[0x20 - 0x14];
};

// src: RTTI (BGSIdleCollection)
class BGSIdleCollection
{
public:
    virtual ~BGSIdleCollection();

    uint8_t m_flags;            // 08 IDLF
    uint8_t m_idleCount;            // 09 IDLC
    TESIdleForm** m_idles;      // 10 IDLA
    float m_timer;              // 18 IDLT
};

// src: RTTI (BGSIdleMarker)
class BGSIdleMarker : public TESBoundObject, public BGSKeywordForm, public TESModel, public BGSIdleCollection
{
public:
    virtual bool Load(TESFile* file);

    TESForm* m_animArchType;    // d8 PNAM
    TESForm* m_flavorAnim;      // e0 QNAM
};

// src: symbol map (BGSIdleMarker::Load)
bool BGSIdleMarker::Load(TESFile* file)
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
        case CHUNK_KSIZ:
            BGSKeywordForm::Load(file);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->FUN_1401600f0(file);
            break;
        case CHUNK_IDLF:
            file->FUN_1401317f0(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_IDLC: {
            FormTypeScope scope(0x62);
            if (file->m_chunkSize == 1) {
                file->FUN_1401317f0(&m_idleCount, sizeof(m_idleCount));
            } else {
                uint32_t count = 0;
                file->FUN_1401317f0(&count, sizeof(count));
                m_idleCount = (uint8_t)count;
            }
            if (m_idleCount) {
                if (m_idles)
                    delete[] m_idles;
                m_idles = new TESIdleForm*[m_idleCount];
                memset(m_idles, 0, m_idleCount * sizeof(TESIdleForm*));
            }
            scope.Restore();
            break;
        }
        case CHUNK_IDLA:
            LoadBGSIdleCollectionHelper::LoadIdleArray(file, m_idleCount, m_idles);
            break;
        case CHUNK_IDLT:
            file->FUN_1401317f0(&m_timer, sizeof(m_timer));
            break;
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_animArchType = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_QNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_flavorAnim = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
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
