// src/f4staging/f4blk_1402e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1402ef3a0
namespace f4m_1402ef3a0 {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        FUN_141b47f50();
    }
    ~ScrapBuffer() { FUN_141b47fb0(); }

    void FUN_141b47f50();
    void FUN_141b47fb0();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer_1402ef3a0
{
    VersionedBuffer_1402ef3a0(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource_1402ef3a0
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool FUN_1401317f0(SaveSource_1402ef3a0* a_source, void* a_data, uint32_t a_size);
void FUN_1402ee580(void* a_target, VersionedBuffer_1402ef3a0* a_buffer);

bool FUN_1402ef3a0(SaveSource_1402ef3a0* a_source, void* a_target)
{
    VersionedBuffer_1402ef3a0 buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = FUN_1401317f0(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        FUN_1402ee580(a_target, &buffer);
    }
    return result;
}
}   // namespace f4m_1402ef3a0

// @f4 0x1402ef450
namespace f4m_1402ef450 {
// The constructor of ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 52 (0x34); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSHazard;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402ef450 {
public:
    IFormFactory_1402ef450(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402ef450();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402ef450* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402ef450 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402ef450(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402ef450

// @f4 0x1402ef4f0
namespace f4m_1402ef4f0 {
// The destructor of ConcreteFormFactory<BGSHazard, 52>: clears the factory slot of form type 52 (0x34), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402ef4f0 {
public:
    virtual ~FormFactoryBase_1402ef4f0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSHazard;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402ef4f0 {
public:
    void FUN_1402ef4f0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402ef4f0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSHazard, 52>::FUN_1402ef4f0();
}   // namespace f4m_1402ef4f0

// @f4 0x1402ef830
namespace f4m_1402ef830 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1402ef830ContextScope {
    explicit Unknown1402ef830ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1402ef830ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_CNAM = 0x4d414e43,
    CHUNK_DNAM = 0x4d414e44,
    CHUNK_LFSP = 0x5053464c
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};




// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

namespace BGSMod {
namespace Template {
// src: f4decomp_symbols.json (BGSMod::Template::Items::Load)
class Items {
public:
    void Load(TESFile* apFile);
};
}
}

// src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158(TESFile* apFile);
    virtual void Unk160();
    virtual void Unk168(TESFile* apFile);
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8(const char* apEditorID);
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual BGSMod::Template::Items* Unk220();

    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);
    void LoadVMData(TESFile* apFile) const;
    void LoadSoundTagComponent(TESFile* apFile);

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402ef830Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The render data of one lens flare sprite, reference counted.  src: PC_PDB_2019 BSLensFlareSpriteRenderData
class BSLensFlareSpriteRenderData {
public:
    virtual ~BSLensFlareSpriteRenderData();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A texture file name form component.  src: PC_PDB_2019 TESTexture
class TESTexture {
public:
    virtual ~TESTexture();

    const char* TextureName;
};

// A lens flare sprite form part.  src: PC_PDB_2019 BGSLensFlareSprite
class BGSLensFlareSprite : public BSLensFlareSpriteRenderData {
public:
    BGSLensFlareSprite();
    bool Load(TESFile* apFile);

    static void* operator new(size_t auiSize) { return MemoryManager::GlobalAllocate(auiSize); }
    static void operator delete(void* apMemory);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    TESTexture SpriteTexture;
};

// A reference to a sprite.  src: PC_PDB_2019 NiPointer
class Unknown1402ef830SpritePtr {
public:
    explicit Unknown1402ef830SpritePtr(BSLensFlareSpriteRenderData* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~Unknown1402ef830SpritePtr()
    {
        BSLensFlareSpriteRenderData* object = m_pObject;
        if (object) {
            object->DecRefCount();
        }
    }

    BSLensFlareSpriteRenderData* m_pObject;
};

// A BSTArray<NiPointer<BSLensFlareSpriteRenderData>>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1402ef830SpriteArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1402ef830SpritePtr* Data() const { return static_cast<Unknown1402ef830SpritePtr*>(data); }


    void Add(BSLensFlareSpriteRenderData* const& apItem)
    {
        Unknown1402ef830Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1402ef830SpritePtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) Unknown1402ef830SpritePtr(apItem);
        }
    }
};

// The render data of a lens flare.  src: PC_PDB_2019 BSLensFlareRenderData
struct BSLensFlareRenderData {
    float FadeDistRadiusScale;
    float ColorInfluence;
    Unknown1402ef830SpriteArray Sprites;
};

// A lens flare.  src: PC_PDB_2019 BGSLensFlare
class BGSLensFlare : public TESForm {
public:
    bool Load(TESFile* apFile);

    BSLensFlareRenderData RenderData;
};

// Reads the lens flare: the common form chunks, its fade and color, and its sprites.  src: PC_PDB_2019 0x1402ef830
bool BGSLensFlare::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_OBND:
            Unk158(apFile);
            break;
        case CHUNK_EDID: {
            Unknown1402ef830ContextScope editorScope(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pEditorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
            Unk1d8(pEditorID);
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBTL:
        case CHUNK_OBML: {
            BGSMod::Template::Items* pItems = Unk220();
            if (pItems) {
                pItems->Load(apFile);
            }
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            Unk168(apFile);
            break;
        case CHUNK_CNAM:
            apFile->GetChunkData(&RenderData.ColorInfluence, 4);
            break;
        case CHUNK_DNAM:
            apFile->GetChunkData(&RenderData.FadeDistRadiusScale, 4);
            break;
        case CHUNK_LFSP: {
            uint32_t uiSpriteCount = 0;
            apFile->GetChunkData(&uiSpriteCount, 4);
            apFile->NextChunk();
            Unknown1402ef830SpriteArray& sprites = RenderData.Sprites;
            if (sprites.data) {
                Unknown1402ef830SpritePtr* item = sprites.Data();
                uint32_t count = sprites.size;
                for (uint32_t j = 0; j < count; ++j) {
                    item->~Unknown1402ef830SpritePtr();
                    ++item;
                }
                sprites.Deallocate();
                sprites.size = 0;
            }
            for (uint32_t i = 0; i < uiSpriteCount; ++i) {
                BGSLensFlareSprite* pSprite = new BGSLensFlareSprite;
                pSprite->Load(apFile);
                sprites.Add(pSprite);
            }
            return true;
        }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return false;
}
}   // namespace f4m_1402ef830

// @f4 0x1402efb50
namespace f4m_1402efb50 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Sets a flag bit on the form's flags word.  src: reasoned
void SetDwordBitAt10Mask8(uint32_t* form, bool value);

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};

// A form with a flags word.  src: reasoned
class BGSLensFlare {
public:
    virtual void InitItemImpl();

    uint8_t unknown08[8];
    uint32_t flags;

    bool IsInitialized() const { return (flags >> 3) & 1; }
};

// src: PC_PDB_2019 0x1402efb50
void BGSLensFlare::InitItemImpl()
{
    MemoryContextScope scope(0x62);
    if (!IsInitialized()) {
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
    }
}
}   // namespace f4m_1402efb50

// @f4 0x1402efd10
namespace f4m_1402efd10 {
// The constructor of ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 155 (0x9b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLensFlare;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402efd10 {
public:
    IFormFactory_1402efd10(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402efd10();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402efd10* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402efd10 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402efd10(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402efd10

// @f4 0x1402efe50
namespace f4m_1402efe50 {
// The destructor of ConcreteFormFactory<BGSLensFlare, 155>: clears the factory slot of form type 155 (0x9b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402efe50 {
public:
    virtual ~FormFactoryBase_1402efe50() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLensFlare;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402efe50 {
public:
    void FUN_1402efe50();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402efe50()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSLensFlare, 155>::FUN_1402efe50();
}   // namespace f4m_1402efe50
