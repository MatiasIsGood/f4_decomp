// src/f4staging/f4blk_142420000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142421d40
namespace f4m_142421d40 {
// src: PC_PDB_2019 0x142421d40
// virtual bool Scaleform::Render::PNG::MemoryBufferImage::Decode(Scaleform::Render::ImageData* pdest,
//     CopyScanlineFunc copyScanline, void* arg) const (Scaleform/Render/ImageFiles/PNG_ImageReader.cpp):
// wraps the image's PNG bytes in a memory file and decodes them into pdest through libpng.

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

// RefCountImplCore::~RefCountImplCore (not bound yet).
class RefCountImplCore;
void FUN_14210ead0(RefCountImplCore* apThis);

// src: Scaleform SDK (MemoryHeap)
class MemoryHeap {
public:
    struct AllocInfo;

    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);   // 50
    virtual void VSlot11();
    virtual void Free(void* p);                                    // 60
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

// src: Scaleform SDK (RefCountImplCore)
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile long RefCount;   // 08
};

// src: Scaleform SDK (RefCountImpl)
class __declspec(novtable) RefCountImpl : public RefCountImplCore {
};

// src: Scaleform SDK (String: the data pointer's low two bits are flags)
class String {
public:
    struct DataDesc {
        UPInt Size;              // 00 (top bit: a flag)
        volatile long RefCount;   // 08

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    String(const String& src);
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~UPInt(3)); }
    UPInt GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    bool IsEmpty() const { return GetSize() == 0; }

    union {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

// src: Scaleform SDK (File)
class __declspec(novtable) File : public RefCountImpl {
public:
    virtual const char* GetFilePath();
    virtual bool IsValid();
};

// src: Scaleform SDK (MemoryFile)
class MemoryFile : public File {
public:
    MemoryFile(const String& fileName, const UByte* pBuffer, UPInt buffSize) : FilePath(fileName)
    {
        pFileData = pBuffer;
        FileDataSize = (int)buffSize;
        FileIndex = 0;
        Valid = !fileName.IsEmpty() && pBuffer && FileDataSize > 0;
    }

    virtual const char* GetFilePath();
    virtual bool IsValid();

    String FilePath;          // 10
    const UByte* pFileData;   // 18
    int FileDataSize;         // 20
    int FileIndex;            // 24
    bool Valid;               // 28
};

namespace Render {

enum ImageFormat {
};

class Palette;
class ImageData;

typedef void (*CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size, Palette* pal, void* arg);

namespace PNG {

// src: Scaleform SDK (PNG::LibPNGInput)
class LibPNGInput {
public:
    void* operator new(size_t size) { return DAT_146577eb0->Alloc(size); }
    void operator delete(void* p) { DAT_146577eb0->Free(p); }

    LibPNGInput(File* pin);
    virtual ~LibPNGInput();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual bool Decode(ImageFormat format, ImageData* pdest, CopyScanlineFunc copyScanline, void* arg);   // 18

    bool IsValid() const { return Valid; }

    char unk08[0x1a0 - 0x08];
    bool Valid;   // 1a0
};

}

// src: Scaleform SDK (Render::MemoryBufferImage, reduced)
class MemoryBufferImage {
public:
    virtual ~MemoryBufferImage();
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;

    char unk08[0x28 - 0x08];
    ImageFormat Format;       // 28
    char unk2c[0x38 - 0x2c];
    const UByte* pFileData;   // 38
    UPInt FileSize;           // 40
    char unk48[0x50 - 0x48];
};

namespace PNG {

class MemoryBufferImage : public Render::MemoryBufferImage {
public:
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;

    String FilePath;   // 50
};

bool MemoryBufferImage::Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const
{
    MemoryFile file(FilePath, pFileData, FileSize);
    File* pin = &file;
    if (pin->IsValid()) {
        LibPNGInput* input = new LibPNGInput(pin);
        if (input) {
            if (!input->IsValid()) {
                delete input;
                return false;
            }
            bool result = input->Decode(Format, pdest, copyScanline, arg);
            delete input;
            return result;
        }
    }
    return false;
}

}
}
}
}   // namespace f4m_142421d40
