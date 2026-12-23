// src/f4staging/f4blk_140480000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14048e3f0
namespace f4m_14048e3f0 {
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
struct VersionedBuffer_14048e3f0
{
    VersionedBuffer_14048e3f0(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource_14048e3f0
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

bool FUN_1401317f0(SaveSource_14048e3f0* a_source, void* a_data, uint32_t a_size);
void FUN_14048bf70(void* a_target, VersionedBuffer_14048e3f0* a_buffer);

bool FUN_14048e3f0(SaveSource_14048e3f0* a_source, void* a_target)
{
    VersionedBuffer_14048e3f0 buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = FUN_1401317f0(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        FUN_14048bf70(a_target, &buffer);
    }
    return result;
}
}   // namespace f4m_14048e3f0

// @f4 0x14048e470
namespace f4m_14048e470 {
class BGSSoundDescriptorForm;

namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();

public:
    void* pBuffer;      // 0x00
    uint32_t uiSize;    // 0x08
};
}

// Scrap buffer holding one chunk, read back byte by byte.
class ChunkStream : public BSStreamer::ScrapAllocator {
public:
    ChunkStream(uint32_t auiSize, const uint16_t& arVersion)
    {
        uiSize = auiSize;
        Allocate();
        pCursor = static_cast<const char*>(pBuffer);
        usVersion = arVersion;
    }
    ~ChunkStream() { Free(); }

    template <class T>
    void Read(T& arValue)
    {
        char* dest = reinterpret_cast<char*>(&arValue);
        for (uint32_t i = 0; i < sizeof(T); ++i)
            dest[i] = *pCursor++;
    }

    const char* pCursor;    // 0x10
    uint16_t usVersion;     // 0x18
};

class TESWeather {
public:
    enum SoundType {
        ST_DEFAULT = 0
    };

    struct WeatherSound {
        BGSSoundDescriptorForm* pSoundForm;     // 0x00
        SoundType eType;                        // 0x08
    };
};

struct FORM {
    uint32_t form;          // 0x00
    uint32_t length;        // 0x04
    uint32_t flags;         // 0x08
    uint32_t formID;        // 0x0c
    uint32_t versionControl;// 0x10
    uint16_t formVersion;   // 0x14
    uint16_t vcVersion;     // 0x16
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t unk000[0x29c];
    FORM m_currentform;             // 0x29c
    uint32_t m_currentchunkID;      // 0x2b4
    uint32_t m_actualChunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x14048e470
template <>
bool TESFile::GetChunkDataStructStream<TESWeather::WeatherSound>(TESWeather::WeatherSound& aStruct)
{
    ChunkStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool result = GetChunkData(buffer.pBuffer, buffer.uiSize);
    if (result) {
        uint32_t formID = 0;
        buffer.Read(formID);
        buffer.Read(aStruct.eType);
        aStruct.pSoundForm = reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<uintptr_t>(formID));
    }
    return result;
}
}   // namespace f4m_14048e470

// @f4 0x14048e870
namespace f4m_14048e870 {
// The constructor of ConcreteObjectFormFactory<TESWeather, 57, 55, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 57 (0x39); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESWeather;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14048e870 {
public:
    IFormFactory_14048e870(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14048e870();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14048e870* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14048e870 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14048e870(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14048e870

// @f4 0x14048ead0
namespace f4m_14048ead0 {
// The destructor of ConcreteFormFactory<TESWeather, 57>: clears the factory slot of form type 57 (0x39), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14048ead0 {
public:
    virtual ~FormFactoryBase_14048ead0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESWeather;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14048ead0 {
public:
    void FUN_14048ead0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14048ead0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESWeather, 57>::FUN_14048ead0();
}   // namespace f4m_14048ead0

// @f4 0x14048eb00
namespace f4m_14048eb00 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace BSGraphics
{
struct Texture;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiTexture : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class ImageSpaceLUTData
{
public:
    ~ImageSpaceLUTData();

    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};

// src: PC_PDB_2019 0x14048eb00
ImageSpaceLUTData::~ImageSpaceLUTData()
{
}
}   // namespace f4m_14048eb00
