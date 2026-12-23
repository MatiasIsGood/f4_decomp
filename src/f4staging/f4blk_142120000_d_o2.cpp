// src/f4staging/f4blk_142120000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14212d0b0
namespace f4m_14212d0b0 {
extern "C" char* strrchr(const char*, int);

namespace Scaleform {
class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char*, int);
    virtual int Read(unsigned char*, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
};
class String {
public:
    static int CompareNoCase(const char*, const char*);
};
namespace GFx {
struct FileTypeConstants {
    enum FileFormatType { File_Unopened, File_Unknown, File_SWF, File_GFX,
        File_JPEG = 10, File_PNG, File_GIF, File_TGA, File_DDS, File_PVR = 21,
        File_GXT = 24, File_KTX = 27 };
};
class LoaderImpl : public FileTypeConstants {
public:
    static FileFormatType DetectFileFormat(File* pfile);
};

// src: PC_PDB_2019 0x14212d0b0
FileTypeConstants::FileFormatType LoaderImpl::DetectFileFormat(File* pfile) {
    if (!pfile) return File_Unopened;
    int position = pfile->Tell();
    unsigned char buffer[4] = {0, 0, 0, 0};
    FileFormatType format = File_Unknown;
    if (pfile->Read(buffer, 4) > 0) {
        switch (buffer[0]) {
        case 'C':
        case 'F':
            if (buffer[1] == 'W' && buffer[2] == 'S') format = File_SWF;
            else if (buffer[1] == 'F' && buffer[2] == 'X') format = File_GFX;
            break;
        case 0xff:
            if (buffer[1] == 0xd8) format = File_JPEG;
            break;
        case 0x89:
            if (buffer[1] == 'P' && buffer[2] == 'N' && buffer[3] == 'G') format = File_PNG;
            break;
        case 0xab:
            if (buffer[1] == 'K' && buffer[2] == 'T' && buffer[3] == 'X') format = File_KTX;
            break;
        case 'G':
            if (buffer[1] == 'I' && buffer[2] == 'F' && buffer[3] == '8') format = File_GIF;
            else if (buffer[1] == 'F' && buffer[2] == 'X') format = File_GFX;
            else if (buffer[1] == 'X' && buffer[2] == 'T' && buffer[3] == 0) format = File_GXT;
            break;
        case 'D':
            if (buffer[1] == 'D' && buffer[2] == 'S') format = File_DDS;
            break;
        case 0x34:
            pfile->Seek(44, 0);
            if (pfile->Read(buffer, 3) == 3 && buffer[0] == 'P' && buffer[1] == 'V' && buffer[2] == 'R') format = File_PVR;
            break;
        }
        pfile->Seek(position, 0);
        if (format == File_Unknown) {
            const char* path = pfile->GetFilePath();
            if (path) {
                const char* ext = strrchr(path, '.');
                if (ext && !String::CompareNoCase(ext, ".tga")) format = File_TGA;
            }
        }
    }
    return format;
}
}
}
}   // namespace f4m_14212d0b0

// @f4 0x14212d5f0
namespace f4m_14212d5f0 {
// src: PC_PDB_2019 0x14212d5f0
// Scaleform::GFx::LoaderImpl::FileFormat2RenderImageFile

namespace Scaleform {

namespace Render {
enum ImageFileFormat {
    IFF_Unknown = 0,
    IFF_1 = 1,
    IFF_2 = 2,
    IFF_3 = 3,
    IFF_4 = 4,
    IFF_5 = 5,
    IFF_6 = 6,
    IFF_7 = 7,
    IFF_8 = 8,
    IFF_9 = 9,
    IFF_10 = 10,
    IFF_11 = 11
};
}

namespace GFx {

namespace FileTypeConstants {
enum FileFormatType {
    FFT_0 = 0,
    FFT_10 = 10, FFT_11 = 11, FFT_12 = 12, FFT_13 = 13,
    FFT_14 = 14, FFT_15 = 15, FFT_16 = 16, FFT_17 = 17,
    FFT_18 = 18, FFT_19 = 19, FFT_20 = 20, FFT_21 = 21,
    FFT_22 = 22, FFT_23 = 23, FFT_24 = 24, FFT_25 = 25,
    FFT_26 = 26, FFT_27 = 27
};
}

class LoaderImpl {
public:
    static Scaleform::Render::ImageFileFormat FileFormat2RenderImageFile(
        Scaleform::GFx::FileTypeConstants::FileFormatType format);
};

}
}

using namespace Scaleform;

Render::ImageFileFormat GFx::LoaderImpl::FileFormat2RenderImageFile(
    GFx::FileTypeConstants::FileFormatType format)
{
    switch (format)
    {
    case GFx::FileTypeConstants::FFT_13: return Render::IFF_5;
    case GFx::FileTypeConstants::FFT_14: return Render::IFF_3;
    case GFx::FileTypeConstants::FFT_10: return Render::IFF_2;
    case GFx::FileTypeConstants::FFT_11: return Render::IFF_4;
    case GFx::FileTypeConstants::FFT_23: return Render::IFF_11;
    case GFx::FileTypeConstants::FFT_24: return Render::IFF_8;
    case GFx::FileTypeConstants::FFT_21: return Render::IFF_6;
    case GFx::FileTypeConstants::FFT_27: return Render::IFF_7;
    case GFx::FileTypeConstants::FFT_12: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_15: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_16: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_17: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_18: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_19: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_20: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_22: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_25: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_26: return Render::IFF_1;
    default: return Render::IFF_1;
    }
}
}   // namespace f4m_14212d5f0

// @f4 0x14212db40
namespace f4m_14212db40 {
struct MovieInfo {
    unsigned int Version; // +0x00
    unsigned int Flags; // +0x04
    int Width; // +0x08
    int Height; // +0x0c
    float FPS; // +0x10
    unsigned int FrameCount; // +0x14
    unsigned int TagCount; // +0x18
    unsigned short ExporterVersion; // +0x1c
    unsigned short pad1e;
    unsigned int ExporterFlags; // +0x20
};

struct ExporterInfo {
    unsigned int Format; // +0x00
    char pad04[0x14];
    unsigned short Version; // +0x18
    unsigned short pad1a;
    unsigned int Flags; // +0x1c
};

struct HeaderInfo {
    char pad00[4];
    unsigned int Version; // +0x04
    char pad08[8];
    float X1; // +0x10
    float Y1; // +0x14
    float X2; // +0x18
    float Y2; // +0x1c
    float FPS; // +0x20
    unsigned int FrameCount; // +0x24
    unsigned int Flags; // +0x28
    unsigned int pad2c;
    ExporterInfo ExpInfo; // +0x30

    const ExporterInfo* GetExporterInfo() const {
        return ExpInfo.Format ? &ExpInfo : 0;
    }

    void GetMovieInfo_14212db40(MovieInfo* pinfo) const;
};

void HeaderInfo::GetMovieInfo_14212db40(MovieInfo* pinfo) const {
    pinfo->Version = Version;
    pinfo->Flags = Flags;
    pinfo->FPS = FPS;
    pinfo->FrameCount = FrameCount;
    pinfo->Width = static_cast<int>((X2 - X1) / 20.0f + 0.5f);
    pinfo->Height = static_cast<int>((Y2 - Y1) / 20.0f + 0.5f);
    const ExporterInfo* pei = GetExporterInfo();
    if (pei) {
        pinfo->ExporterVersion = pei->Version;
        pinfo->ExporterFlags = pei->Flags;
    } else {
        pinfo->ExporterVersion = 0;
        pinfo->ExporterFlags = 0;
    }
}
}   // namespace f4m_14212db40

// @f4 0x14212dbc0
namespace f4m_14212dbc0 {
struct Obj_14212dbc0
{
    __int64 f;
};

__int64 FUN_14212dbc0(Obj_14212dbc0* p)
{
    return p->f;
}
}   // namespace f4m_14212dbc0

// @f4 0x14212dbd0
namespace f4m_14212dbd0 {
namespace Scaleform {
namespace GFx {
class MovieDataDef;
}

template <class T>
class Ptr {
public:
    T* pObject;

    T* GetPtr() const;
};

// src: PC_PDB_2019 0x14212dbd0
template <class T>
T* Ptr<T>::GetPtr() const {
    return pObject;
}

template GFx::MovieDataDef* Ptr<GFx::MovieDataDef>::GetPtr() const;
}
}   // namespace f4m_14212dbd0

// @f4 0x14212dbe0
namespace f4m_14212dbe0 {
struct Obj_14212dbe0
{
    void* f;
    void* FUN_14212dbe0();
};

void* Obj_14212dbe0::FUN_14212dbe0()
{
    return f;
}
}   // namespace f4m_14212dbe0

// @f4 0x14212dbf0
namespace f4m_14212dbf0 {
struct Obj_14212dbf0
{
    __int64 f;
};

__int64 FUN_14212dbf0(Obj_14212dbf0* p)
{
    return p->f;
}
}   // namespace f4m_14212dbf0

// @f4 0x14212dc00
namespace f4m_14212dc00 {
struct Obj_14212dc00
{
    void* f;
    void* FUN_14212dc00();
};

void* Obj_14212dc00::FUN_14212dc00()
{
    return f;
}
}   // namespace f4m_14212dc00

// @f4 0x14212dc10
namespace f4m_14212dc10 {
struct Obj_14212dc10
{
    void* FUN_14212dc10();
};

void* Obj_14212dc10::FUN_14212dc10()
{
    return this;
}
}   // namespace f4m_14212dc10

// @f4 0x14212dc20
namespace f4m_14212dc20 {
// src: PC_PDB_2019 0x14212dc20
// Scaleform::GFx::ResourceLib::BindHandle::GetResolveError

namespace Scaleform { namespace GFx {

class Resource;

enum ResolveState
{
    RS_Unresolved = 0,
    RS_Resolving = 1,
    RS_Resolved = 2
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        const char* GetError() const;
    };

    class BindHandle
    {
    public:
        const char* GetResolveError() const;

    private:
        ResolveState State;     // 0x00
        unsigned int m_pad;     // 0x04

        union
        {
            Resource* pResource;        // 0x08
            ResourceSlot* pSlot;        // 0x08
        };
    };
};

} } // namespace Scaleform::GFx

const char* Scaleform::GFx::ResourceLib::BindHandle::GetResolveError() const
{
    if (State >= RS_Resolved)
        return pSlot->GetError();
    return "";
}
}   // namespace f4m_14212dc20

// @f4 0x14212dc40
namespace f4m_14212dc40 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14212dc40();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14212dc40()
{
    return form;
}
}   // namespace f4m_14212dc40

// @f4 0x14212dc50
namespace f4m_14212dc50 {
// src: PC_PDB_2019 0x14212dc50
//
// HashSetBase::GetSize: the hash table keeps its element count in the header the
// table pointer points at, so an empty table reports zero.

namespace Scaleform
{
namespace GFx
{
namespace StateBagImpl
{
struct StatePtr
{
};

struct StatePtrHashOp
{
};
}
}

template <class T, int N>
struct AllocatorGH
{
};

template <class T, class HashOp>
class HashsetCachedEntry
{
};

template <class T, class HashOp1, class HashOp2, class Allocator, class CachedEntry>
class HashSetBase
{
public:
	class TableType
	{
	public:
		unsigned __int64 Size;   // +0
	};

	unsigned __int64 GetSize() const
	{
		if (!pTable)
			return 0;
		return pTable->Size;
	}

	TableType* pTable;   // +0
};

template class HashSetBase<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp,
                           GFx::StateBagImpl::StatePtrHashOp, AllocatorGH<GFx::StateBagImpl::StatePtr, 2>,
                           HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp> >;
}
}   // namespace f4m_14212dc50

// @f4 0x14212dc60
namespace f4m_14212dc60 {
struct Child
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Target
{
    uint8_t unknown000[0x10];
    Child* unknown10Pointer;
};

uint8_t* FUN_14212dc60(Target* object)
{
    Child* target = object->unknown10Pointer;
    if (target != nullptr)
        return &target->unknown010;
    return nullptr;
}
}   // namespace f4m_14212dc60

// @f4 0x14212dc70
namespace f4m_14212dc70 {
struct Inner_14212dc70
{
    uint8_t unk00[0xF0];
    uint32_t value;      
};

struct Outer_14212dc70
{
    uint8_t unk00[0x40];
    Inner_14212dc70* inner;   
};

uint32_t FUN_14212dc70(Outer_14212dc70* self)
{
    return self->inner->value;
}
}   // namespace f4m_14212dc70

// @f4 0x14212dc80
namespace f4m_14212dc80 {
struct Obj_14212dc80
{
    char pad[88];
    __int64 f;
};

__int64 FUN_14212dc80(Obj_14212dc80* p)
{
    return p->f;
}
}   // namespace f4m_14212dc80

// @f4 0x14212dc90
namespace f4m_14212dc90 {
struct Obj_14212dc90
{
    char pad[64];
    void* f;
    void* FUN_14212dc90();
};

void* Obj_14212dc90::FUN_14212dc90()
{
    return f;
}
}   // namespace f4m_14212dc90
