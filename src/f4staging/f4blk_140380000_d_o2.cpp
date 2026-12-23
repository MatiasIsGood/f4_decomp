// src/f4staging/f4blk_140380000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14038d330
namespace f4m_14038d330 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c839a8[];
void FUN_140568740(Object* apThis);

Object* FUN_14038d330(Object* apThis)
{
	FUN_140568740(apThis);
	apThis->pVtable = DAT_142c839a8;
	apThis->uiValue = 5;
	return apThis;
}
}   // namespace f4m_14038d330

// @f4 0x14038d360
namespace f4m_14038d360 {
extern void* DAT_142c839a8[];
void FUN_140568830(void* apThis);
void FUN_140568790(void* apThis);

void FUN_14038d360(void** apThis)
{
	*apThis = DAT_142c839a8;
	FUN_140568830(apThis);
	FUN_140568790(apThis);
}
}   // namespace f4m_14038d360

// @f4 0x14038d390
namespace f4m_14038d390 {
class TESForm;
class BGSLocationRefType;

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
ConcreteFormFactory<BGSLocationRefType, 5>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(5, this);
}
}   // namespace f4m_14038d390

// @f4 0x14038d400
namespace f4m_14038d400 {
class TESForm;
class BGSLocationRefType;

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
ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory()
{
    FUN_140151c30(5);
    FUN_140151af0(this);
}
}   // namespace f4m_14038d400

// @f4 0x14038d460
namespace f4m_14038d460 {
struct MemoryManager;

struct FormFactory
{
    const void* const* vtable;
};

extern const void* const DAT_142c83c08[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(FormFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

FormFactory* FUN_14038d460(FormFactory* factory, uint32_t deletionFlags)
{
    factory->vtable = DAT_142c83c08;
    const uint8_t locationReferenceType = 5;
    FUN_140151c30(locationReferenceType);
    FUN_140151af0(factory);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14038d460

// @f4 0x14038d4d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038d4d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSLocationRefType;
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

ConcreteFormFactory<BGSLocationRefType, 5>* FUN_14038d4d0(ConcreteFormFactory<BGSLocationRefType, 5>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038d4d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038d540
namespace f4m_14038d540 {
void FUN_140568830(void* object);
extern const void* const DAT_142c839a8[];
void FUN_140568790(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSLocationRefType; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSLocationRefType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c839a8;
    FUN_140568830(object);
    FUN_140568790(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038d540

// @f4 0x14038d5b0
namespace f4m_14038d5b0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for BGSKeyword (src: base of BGSLocationRefType); its constructor is FUN_140568740.
class BGSKeyword_FUN_140568740
{
public:
    BGSKeyword_FUN_140568740() throw();
    virtual ~BGSKeyword_FUN_140568740();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x28 - 0x1B];
};

// src: RTTI (class name)
class BGSLocationRefType : public BGSKeyword_FUN_140568740
{
public:
    BGSLocationRefType() throw()
    {
        formType = 5;
    }
    virtual ~BGSLocationRefType();
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual BGSKeyword_FUN_140568740* Create();
};

template <>
BGSKeyword_FUN_140568740* ConcreteFormFactory<BGSLocationRefType, 5>::Create()
{
    return new BGSLocationRefType;
}
}   // namespace f4m_14038d5b0

// @f4 0x14038d620
namespace f4m_14038d620 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* FUN_141b41fe0(void*);

void FUN_14038d620(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m20);
}
}   // namespace f4m_14038d620

// @f4 0x14038d630
namespace f4m_14038d630 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLocationRefTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5);
}
}   // namespace f4m_14038d630

// @f4 0x14038d640
namespace f4m_14038d640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038d640(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038d640

// @f4 0x14038d650
namespace f4m_14038d650 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLocationRefTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14038d650

// @f4 0x14038d660
namespace f4m_14038d660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038d660(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038d660

// @f4 0x14038d670
namespace f4m_14038d670 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSLocationRefTypeFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x48);
}
}   // namespace f4m_14038d670

// @f4 0x14038d6c0
namespace f4m_14038d6c0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned int u30;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142c83cb8[];

Object* FUN_14038d6c0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->u1a = 0x3c;
	apThis->pVtable = DAT_142c83cb8;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_14038d6c0

// @f4 0x14038d720
namespace f4m_14038d720 {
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
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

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

class BGSArtObject;
class TESEffectShader;

// src: PC_PDB_2019
class BGSReferenceEffect : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSReferenceEffect::Data); field names: modding community
    struct Data
    {
        BGSArtObject* pArtObject;           // 00
        TESEffectShader* pEffectShader;     // 08
        uint32_t uiFlags;                   // 10
    };

    virtual bool Load(TESFile* file);

    Data tData;                             // 20 DATA
};

// src: PC_PDB_2019 (BGSReferenceEffect::Load)
bool BGSReferenceEffect::Load(TESFile* file)
{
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
        case CHUNK_DATA:
            file->GetChunkDataStructStream(tData);
            break;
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
}   // namespace f4m_14038d720

// @f4 0x14038d8f0
namespace f4m_14038d8f0 {
extern "C" {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cef60[];
extern unsigned char DAT_1436cef88[];

void* FUN_140153690(void* pForm, int fileIndex);
void FUN_1401549f0(unsigned int* puiID, void* pFile);
void* FUN_140152c90(unsigned int uiID);
void FUN_140153d70(void* pForm, bool bInitialized);
__int64 FUN_142936c62(__int64 object, int, __int64, __int64, int);
}

struct BGSReferenceEffectData  // src: PDB 1.10.155
{
    void* pArtObject;      // 0x00
    void* pEffectShader;   // 0x08
    unsigned int uiFlags;  // 0x10
};

struct BGSReferenceEffect  // src: PDB 1.10.155
{
    void* pVtbl;                     // 0x00
    void* pSourceFiles;              // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1A
    BGSReferenceEffectData tData;    // 0x20
};

// BGSReferenceEffect::InitItemImpl  // src: PDB 1.10.155
void FUN_14038d8f0(BGSReferenceEffect* self)
{
    unsigned char initByte = (unsigned char)(self->iFormFlags >> 3);
    if ((initByte & 1) == 0)
    {
        unsigned int uiID = (unsigned int)self->tData.pArtObject;
        if (uiID != 0)
        {
            void* pFile = FUN_140153690(self, -1);
            FUN_1401549f0(&uiID, pFile);
            void* pForm = FUN_140152c90(uiID);
            self->tData.pArtObject = (void*)FUN_142936c62((__int64)pForm, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cef88, 0);
        }

        uiID = (unsigned int)self->tData.pEffectShader;
        if (uiID != 0)
        {
            void* pFile = FUN_140153690(self, -1);
            FUN_1401549f0(&uiID, pFile);
            void* pForm = FUN_140152c90(uiID);
            self->tData.pEffectShader = (void*)FUN_142936c62((__int64)pForm, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cef60, 0);
        }

        FUN_140153d70(self, true);
    }
}
}   // namespace f4m_14038d8f0

// @f4 0x14038d9c0
namespace f4m_14038d9c0 {
struct FormSourceFiles;
struct BGSArtObject;
struct TESEffectShader;

struct TESForm
{
    void* vtable;
    FormSourceFiles* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct BGSReferenceEffect : TESForm
{
    BGSArtObject* effectArt;
    TESEffectShader* effectShader;
    uint32_t effectFlags;

    void FUN_14038d9c0();
};

void BGSReferenceEffect::FUN_14038d9c0()
{
    effectArt = 0;
    effectShader = 0;
    effectFlags = 0;
}
}   // namespace f4m_14038d9c0

// @f4 0x14038d9e0
namespace f4m_14038d9e0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
}
}   // namespace f4m_14038d9e0

// @f4 0x14038da00
namespace f4m_14038da00 {
// src: RTTI
class BGSArtObject;
// src: RTTI
class TESEffectShader;

namespace BSStreamer
{
    // src: PC_PDB_2019 BSStreamer::ScrapAllocator
    class ScrapAllocator
    {
    public:
        unsigned char* BufferA;
        unsigned int uiSize;
    };

    // src: PC_PDB_2019 BSStreamer::BaseT
    template<class Allocator>
    class BaseT : public Allocator
    {
    public:
        mutable unsigned char* pLoc;
        unsigned short usVersion;
    };

    // src: PC_PDB_2019 BSStreamer::ScrapStreamer
    class ScrapStreamer : public BaseT<ScrapAllocator>
    {
    };
}

// src: RTTI
class BGSReferenceEffect
{
public:
    // src: PC_PDB_2019 0x14038da00
    struct Data
    {
        BGSArtObject* pArtObject;
        TESEffectShader* pEffectShader;
        unsigned int uiFlags;

        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);
    };
};

// src: PC_PDB_2019 0x14038da00
void BGSReferenceEffect::Data::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    unsigned int uiartObject = 0;
    unsigned int uieffectShader = 0;
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uiartObject)[i] = *arStreamer.pLoc++;
    }
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uieffectShader)[i] = *arStreamer.pLoc++;
    }
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uiFlags)[i] = *arStreamer.pLoc++;
    }
    pArtObject = reinterpret_cast<BGSArtObject*>(static_cast<uintptr_t>(uiartObject));
    pEffectShader = reinterpret_cast<TESEffectShader*>(static_cast<uintptr_t>(uieffectShader));
}
}   // namespace f4m_14038da00

// @f4 0x14038dae0
namespace f4m_14038dae0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14038dae0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14038dae0

// @f4 0x14038daf0
namespace f4m_14038daf0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14038daf0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14038daf0

// @f4 0x14038db60
namespace f4m_14038db60 {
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

bool FUN_14038db60(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14038db60

// @f4 0x14038dbb0
namespace f4m_14038dbb0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* DAT_1458cd0a0;
void FUN_14000e040(void* owner, RefTarget* target);

bool FUN_14038dbb0(RefTarget** targetRef)
{
    char* owner = DAT_1458cd0a0;
    RefTarget* target = *targetRef;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace f4m_14038dbb0

// @f4 0x14038dd40
namespace f4m_14038dd40 {
class TESForm;
class BGSReferenceEffect;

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
ConcreteFormFactory<BGSReferenceEffect, 60>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(60, this);
}
}   // namespace f4m_14038dd40

// @f4 0x14038de20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038de20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSReferenceEffect;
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

ConcreteFormFactory<BGSReferenceEffect, 60>* FUN_14038de20(ConcreteFormFactory<BGSReferenceEffect, 60>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038de20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038de90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038de90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSReferenceEffect;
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

ConcreteFormFactory<BGSReferenceEffect, 60>* FUN_14038de90(ConcreteFormFactory<BGSReferenceEffect, 60>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038de90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038df00
namespace f4m_14038df00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (BGSReferenceEffect, vtable slot 0 is its scalar deleting destructor)
class BGSReferenceEffect
{
public:
	virtual ~BGSReferenceEffect() { FUN_140152030(this); }

	void* FUN_14038df00(unsigned int flags);
};

void* BGSReferenceEffect::FUN_14038df00(unsigned int flags)
{
	this->BGSReferenceEffect::~BGSReferenceEffect();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14038df00

// @f4 0x14038df60
namespace f4m_14038df60 {
// Clears a reference effect form's data: no art object, no effect shader, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSArtObject;
class TESEffectShader;

struct BGSReferenceEffectData
{
    BGSArtObject* artObject;
    TESEffectShader* effectShader;
    uint32_t flags;
};

// src: RTTI (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    void FUN_14038df60();

    unsigned char unknown000[0x20];
    BGSReferenceEffectData data;
};

void BGSReferenceEffect::FUN_14038df60()
{
    data.artObject = 0;
    data.effectShader = 0;
    data.flags = 0;
}
}   // namespace f4m_14038df60

// @f4 0x14038df70
namespace f4m_14038df70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    explicit TESForm(unsigned char type) { FUN_140151e30(this); formType = type; }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSArtObject;
class TESEffectShader;

class BGSReferenceEffect : public TESForm {
    struct Data {
        BGSArtObject* artObject;
        TESEffectShader* effectShader;
        unsigned flags;
        Data() : artObject(0), effectShader(0), flags(0) {}
    };
    Data data;
public:
    BGSReferenceEffect() : TESForm(60) {}
    virtual ~BGSReferenceEffect();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x14038df70
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSReferenceEffect, 60>::Create();
}   // namespace f4m_14038df70

// @f4 0x14038dff0
namespace f4m_14038dff0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReferenceEffect factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReferenceEffectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3c);
}
}   // namespace f4m_14038dff0
