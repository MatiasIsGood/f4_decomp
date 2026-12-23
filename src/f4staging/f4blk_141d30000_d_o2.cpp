// src/f4staging/f4blk_141d30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <objidl.h>
#include <dxgiformat.h>
#include <wincodec.h>
#include <algorithm>

// @f4 0x141d3d090
namespace f4m_141d3d090 {
// src: PC_PDB_2019 0x141d3d090 DirectX::LoadFromWICMemory (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknownStandIn {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IWICBitmapFrameDecode : public IUnknownStandIn {};
struct IWICStream : public IUnknownStandIn {
  virtual long Read() = 0;
  virtual long Write() = 0;
  virtual long Seek() = 0;
  virtual long SetSize() = 0;
  virtual long CopyTo() = 0;
  virtual long Commit() = 0;
  virtual long Revert() = 0;
  virtual long LockRegion() = 0;
  virtual long UnlockRegion() = 0;
  virtual long Stat() = 0;
  virtual long Clone() = 0;
  virtual long InitializeFromIStream() = 0;
  virtual long InitializeFromFilename() = 0;
  virtual long InitializeFromMemory(uint8_t* buffer, unsigned int size) = 0;
};
struct IWICBitmapDecoder : public IUnknownStandIn {
  virtual long QueryCapability() = 0;
  virtual long Initialize() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetDecoderInfo() = 0;
  virtual long CopyPalette() = 0;
  virtual long GetMetadataQueryReader() = 0;
  virtual long GetPreview() = 0;
  virtual long GetColorContexts() = 0;
  virtual long GetThumbnail() = 0;
  virtual long GetFrameCount() = 0;
  virtual long GetFrame(unsigned int index, IWICBitmapFrameDecode** frame) = 0;
};
struct IWICImagingFactory : public IUnknownStandIn {
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream(IWICStream* stream, const GUID* vendor, int options,
                                       IWICBitmapDecoder** decoder) = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter() = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream(IWICStream** stream) = 0;
};

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};

class ScratchImage {
public:
  void Release();
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  void* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
}

// _DecodeMetadata / _DecodeSingleFrame / _DecodeMultiframe (file-static)
long FUN_141d3da80(unsigned long flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
                   DirectX::TexMetadata& metadata, GUID& convertGUID);
long FUN_141d3db90(unsigned long flags, const DirectX::TexMetadata& metadata, const GUID& convertGUID,
                   IWICBitmapFrameDecode* frame, DirectX::ScratchImage& image);
long FUN_141d3dd50(unsigned long flags, const DirectX::TexMetadata& metadata, IWICBitmapDecoder* decoder,
                   DirectX::ScratchImage& image);

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

long FUN_141d3d090(const void* pSource, size_t size, unsigned long flags, DirectX::TexMetadata* metadata,
                   DirectX::ScratchImage& image)
{
  if (!pSource || size == 0) return (long)0x80070057;
  if (size > 0xFFFFFFFF) return (long)0x800700DF;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  image.Release();

  ScopedObject<IWICStream> stream;
  long hr = pWIC->CreateStream(&stream);
  if (hr < 0) return hr;

  hr = stream->InitializeFromMemory((uint8_t*)pSource, (unsigned int)size);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapDecoder> decoder;
  hr = pWIC->CreateDecoderFromStream(stream.Get(), 0, 0, &decoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapFrameDecode> frame;
  hr = decoder->GetFrame(0, &frame);
  if (hr < 0) return hr;

  DirectX::TexMetadata mdata;
  GUID convertGUID = {0};
  hr = FUN_141d3da80(flags, decoder.Get(), frame.Get(), mdata, convertGUID);
  if (hr < 0) return hr;

  size_t arraySize = mdata.arraySize;
  if (arraySize > 1 && (flags & 0x10))
    hr = FUN_141d3dd50(flags, mdata, decoder.Get(), image);
  else
    hr = FUN_141d3db90(flags, mdata, convertGUID, frame.Get(), image);

  if (hr < 0) {
    image.Release();
    return hr;
  }

  if (metadata) {
    // the decode helpers never change mdata, so the array size read above is reused // src: reasoned
    metadata->width = mdata.width;
    metadata->height = mdata.height;
    metadata->depth = mdata.depth;
    metadata->arraySize = arraySize;
    metadata->mipLevels = mdata.mipLevels;
    *(uint64_t*)&metadata->miscFlags = *(const uint64_t*)&mdata.miscFlags;
    *(uint64_t*)&metadata->dimension = *(const uint64_t*)&mdata.dimension;
  }

  return 0;
}
}   // namespace f4m_141d3d090

// @f4 0x141d3d2c0
namespace f4m_141d3d2c0 {
// src: PC_PDB_2019 0x141d3d2c0 DirectX::LoadFromWICFile (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknownStandIn {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IWICBitmapFrameDecode : public IUnknownStandIn {};
struct IWICStream : public IUnknownStandIn {
  virtual long Read() = 0;
  virtual long Write() = 0;
  virtual long Seek() = 0;
  virtual long SetSize() = 0;
  virtual long CopyTo() = 0;
  virtual long Commit() = 0;
  virtual long Revert() = 0;
  virtual long LockRegion() = 0;
  virtual long UnlockRegion() = 0;
  virtual long Stat() = 0;
  virtual long Clone() = 0;
  virtual long InitializeFromIStream() = 0;
  virtual long InitializeFromFilename() = 0;
  virtual long InitializeFromMemory(uint8_t* buffer, unsigned int size) = 0;
};
struct IWICBitmapDecoder : public IUnknownStandIn {
  virtual long QueryCapability() = 0;
  virtual long Initialize() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetDecoderInfo() = 0;
  virtual long CopyPalette() = 0;
  virtual long GetMetadataQueryReader() = 0;
  virtual long GetPreview() = 0;
  virtual long GetColorContexts() = 0;
  virtual long GetThumbnail() = 0;
  virtual long GetFrameCount() = 0;
  virtual long GetFrame(unsigned int index, IWICBitmapFrameDecode** frame) = 0;
};
struct IWICImagingFactory : public IUnknownStandIn {
  virtual long CreateDecoderFromFilename(const wchar_t* filename, const GUID* vendor, unsigned long access,
                                         int options, IWICBitmapDecoder** decoder) = 0;
  virtual long CreateDecoderFromStream(IWICStream* stream, const GUID* vendor, int options,
                                       IWICBitmapDecoder** decoder) = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter() = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream(IWICStream** stream) = 0;
};

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};

class ScratchImage {
public:
  void Release();
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  void* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
}

// _DecodeMetadata / _DecodeSingleFrame / _DecodeMultiframe (file-static)
long FUN_141d3da80(unsigned long flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
                   DirectX::TexMetadata& metadata, GUID& convertGUID);
long FUN_141d3db90(unsigned long flags, const DirectX::TexMetadata& metadata, const GUID& convertGUID,
                   IWICBitmapFrameDecode* frame, DirectX::ScratchImage& image);
long FUN_141d3dd50(unsigned long flags, const DirectX::TexMetadata& metadata, IWICBitmapDecoder* decoder,
                   DirectX::ScratchImage& image);

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

long FUN_141d3d2c0(const wchar_t* szFile, unsigned long flags, DirectX::TexMetadata* metadata,
                   DirectX::ScratchImage& image)
{
  if (!szFile) return (long)0x80070057;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  image.Release();

  ScopedObject<IWICBitmapDecoder> decoder;
  long hr = pWIC->CreateDecoderFromFilename(szFile, 0, 0x80000000, 0, &decoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapFrameDecode> frame;
  hr = decoder->GetFrame(0, &frame);
  if (hr < 0) return hr;

  DirectX::TexMetadata mdata;
  GUID convertGUID = {0};
  hr = FUN_141d3da80(flags, decoder.Get(), frame.Get(), mdata, convertGUID);
  if (hr < 0) return hr;

  size_t arraySize = mdata.arraySize;
  if (arraySize > 1 && (flags & 0x10))
    hr = FUN_141d3dd50(flags, mdata, decoder.Get(), image);
  else
    hr = FUN_141d3db90(flags, mdata, convertGUID, frame.Get(), image);

  if (hr < 0) {
    image.Release();
    return hr;
  }

  if (metadata) {
    // the decode helpers never change mdata, so the array size read above is reused // src: reasoned
    metadata->width = mdata.width;
    metadata->height = mdata.height;
    metadata->depth = mdata.depth;
    metadata->arraySize = arraySize;
    metadata->mipLevels = mdata.mipLevels;
    *(uint64_t*)&metadata->miscFlags = *(const uint64_t*)&mdata.miscFlags;
    *(uint64_t*)&metadata->dimension = *(const uint64_t*)&mdata.dimension;
  }

  return 0;
}
}   // namespace f4m_141d3d2c0

// @f4 0x141d3d470
namespace f4m_141d3d470 {
// DirectXTex (DirectXTexWIC.cpp and scoped.h of its 2013-2014 releases): the parts this function uses.
template<class T> class ScopedObject
{
public:
    explicit ScopedObject() : _pointer(nullptr) {}
    explicit ScopedObject(T* p) : _pointer(p) {}
    ~ScopedObject()
    {
        if (_pointer)
        {
            _pointer->Release();
            _pointer = nullptr;
        }
    }

    bool IsNull() const { return (!_pointer); }

    T& operator*() { return *_pointer; }
    T* operator->() { return _pointer; }
    T** operator&() { return &_pointer; }

    void Reset(T* p = 0)
    {
        if (_pointer)
        {
            _pointer->Release();
        }
        _pointer = p;
    }

    T* Get() const { return _pointer; }

private:
    ScopedObject(const ScopedObject&);
    ScopedObject& operator=(const ScopedObject&);

    T* _pointer;
};

namespace DirectX
{
    struct Image
    {
        size_t width;
        size_t height;
        DXGI_FORMAT format;
        size_t rowPitch;
        size_t slicePitch;
        uint8_t* pixels;
    };

    class Blob
    {
    public:
        HRESULT Initialize(size_t size);
        void Release();

        void* GetBufferPointer() const { return _buffer; }
        size_t GetBufferSize() const { return _size; }

    private:
        void* _buffer;
        size_t _size;
    };

    // _EncodeSingleFrame, a static helper of DirectXTexWIC.cpp
    HRESULT FUN_141d3e4c0(const Image& image, DWORD flags, REFGUID containerFormat, IStream* stream);

    //-------------------------------------------------------------------------------------
    // Save a WIC-supported file to memory
    //-------------------------------------------------------------------------------------
    // src: PC_PDB_2019 0x141d3d470
    HRESULT SaveToWICMemory(const Image& image, DWORD flags, REFGUID containerFormat, Blob& blob)
    {
        if (!image.pixels)
            return E_POINTER;

        blob.Release();

        ScopedObject<IStream> stream;
        HRESULT hr = CreateStreamOnHGlobal(0, TRUE, &stream);
        if (FAILED(hr))
            return hr;

        hr = FUN_141d3e4c0(image, flags, containerFormat, stream.Get());
        if (FAILED(hr))
            return hr;

        // Copy stream data into blob
        STATSTG stat;
        hr = stream->Stat(&stat, STATFLAG_NONAME);
        if (FAILED(hr))
            return hr;

        if (stat.cbSize.HighPart > 0)
            return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);

        hr = blob.Initialize(stat.cbSize.LowPart);
        if (FAILED(hr))
            return hr;

        LARGE_INTEGER li = { 0 };
        hr = stream->Seek(li, STREAM_SEEK_SET, 0);
        if (FAILED(hr))
            return hr;

        DWORD bytesRead;
        hr = stream->Read(blob.GetBufferPointer(), static_cast<ULONG>(blob.GetBufferSize()), &bytesRead);
        if (FAILED(hr))
            return hr;

        if (bytesRead != blob.GetBufferSize())
            return E_FAIL;

        return S_OK;
    }
}
}   // namespace f4m_141d3d470

// @f4 0x141d3d5b0
namespace f4m_141d3d5b0 {
struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    unsigned char Data4[8];
};

union _LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    } u;
    __int64 QuadPart;
};

union _ULARGE_INTEGER {
    struct {
        unsigned long LowPart;
        unsigned long HighPart;
    } u;
    unsigned __int64 QuadPart;
};

struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct tagSTATSTG {
    wchar_t* pwcsName;
    unsigned long type;
    _ULARGE_INTEGER cbSize;
    _FILETIME mtime;
    _FILETIME ctime;
    _FILETIME atime;
    unsigned long grfMode;
    unsigned long grfLocksSupported;
    _GUID clsid;
    unsigned long grfStateBits;
    unsigned long reserved;
};

struct IUnknown {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct ISequentialStream : public IUnknown {
    virtual long __stdcall Read(void* pv, unsigned long cb, unsigned long* pcbRead) = 0;
    virtual long __stdcall Write(const void* pv, unsigned long cb, unsigned long* pcbWritten) = 0;
};

struct IStream : public ISequentialStream {
    virtual long __stdcall Seek(_LARGE_INTEGER dlibMove, unsigned long dwOrigin, _ULARGE_INTEGER* plibNewPosition) = 0;
    virtual long __stdcall SetSize(_ULARGE_INTEGER libNewSize) = 0;
    virtual long __stdcall CopyTo(IStream* pstm, _ULARGE_INTEGER cb, _ULARGE_INTEGER* pcbRead, _ULARGE_INTEGER* pcbWritten) = 0;
    virtual long __stdcall Commit(unsigned long grfCommitFlags) = 0;
    virtual long __stdcall Revert() = 0;
    virtual long __stdcall LockRegion(_ULARGE_INTEGER libOffset, _ULARGE_INTEGER cb, unsigned long dwLockType) = 0;
    virtual long __stdcall UnlockRegion(_ULARGE_INTEGER libOffset, _ULARGE_INTEGER cb, unsigned long dwLockType) = 0;
    virtual long __stdcall Stat(tagSTATSTG* pstatstg, unsigned long grfStatFlag) = 0;
    virtual long __stdcall Clone(IStream** ppstm) = 0;
};

extern "C" __declspec(dllimport) long __stdcall CreateStreamOnHGlobal(void* hGlobal, int fDeleteOnRelease, IStream** ppstm);

namespace DirectX {

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct Image {
    uint64_t width;
    uint64_t height;
    DXGI_FORMAT format;
    uint64_t rowPitch;
    uint64_t slicePitch;
    unsigned char* pixels;
};

class Blob {
public:
    long Initialize(uint64_t size);
    void Release();
    void* GetBufferPointer() const { return _buffer; }
    uint64_t GetBufferSize() const { return _size; }

    void* _buffer;
    uint64_t _size;
};

// Releases the held COM interface when it goes out of scope.
template<class T> class ScopedObject {
public:
    ScopedObject() : _pointer(nullptr) {}
    ~ScopedObject() { if (_pointer) _pointer->Release(); }
    T* operator->() const { return _pointer; }
    T** operator&() { return &_pointer; }
    T* Get() const { return _pointer; }

    T* _pointer;
};

long FUN_141d3e4c0(const Image& image, unsigned long flags, const _GUID& guidContainerFormat, IStream* stream); // DirectX::_EncodeSingleFrame
long FUN_141d3e680(const Image* images, uint64_t nimages, unsigned long flags, const _GUID& guidContainerFormat, IStream* stream); // DirectX::_EncodeMultiframe

// src: PC_PDB_2019 0x141d3d5b0
long SaveToWICMemory(const Image* images, uint64_t nimages, unsigned long flags, const _GUID& guidContainerFormat, Blob& blob)
{
    if (!images || nimages == 0)
        return 0x80070057L; // E_INVALIDARG

    blob.Release();

    ScopedObject<IStream> stream;
    long hr = CreateStreamOnHGlobal(0, 1, &stream);
    if (hr < 0)
        return hr;

    if (nimages > 1)
        hr = FUN_141d3e680(images, nimages, flags, guidContainerFormat, stream.Get());
    else
        hr = FUN_141d3e4c0(images[0], flags, guidContainerFormat, stream.Get());

    if (hr < 0)
        return hr;

    // Copy stream data into blob
    tagSTATSTG stat;
    hr = stream->Stat(&stat, 1); // STATFLAG_NONAME
    if (hr < 0)
        return hr;

    if (stat.cbSize.u.HighPart > 0)
        return 0x800700DFL; // HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE)

    hr = blob.Initialize(stat.cbSize.u.LowPart);
    if (hr < 0)
        return hr;

    _LARGE_INTEGER li = { 0 };
    hr = stream->Seek(li, 0, 0); // STREAM_SEEK_SET
    if (hr < 0)
        return hr;

    unsigned long bytesRead;
    hr = stream->Read(blob.GetBufferPointer(), static_cast<unsigned long>(blob.GetBufferSize()), &bytesRead);
    if (hr < 0)
        return hr;

    if (bytesRead != blob.GetBufferSize())
        return 0x80004005L; // E_FAIL

    return 0;
}

}
}   // namespace f4m_141d3d5b0

// @f4 0x141d3d720
namespace f4m_141d3d720 {
// src: Windows SDK (GUID)
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: Windows SDK (IUnknown, reduced)
struct IUnknown
{
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: Windows SDK (IWICStream: IStream methods first, then the WIC ones)
struct IWICStream : public IUnknown
{
    virtual long __stdcall Read() = 0;
    virtual long __stdcall Write() = 0;
    virtual long __stdcall Seek() = 0;
    virtual long __stdcall SetSize() = 0;
    virtual long __stdcall CopyTo() = 0;
    virtual long __stdcall Commit() = 0;
    virtual long __stdcall Revert() = 0;
    virtual long __stdcall LockRegion() = 0;
    virtual long __stdcall UnlockRegion() = 0;
    virtual long __stdcall Stat() = 0;
    virtual long __stdcall Clone() = 0;
    virtual long __stdcall InitializeFromIStream() = 0;
    virtual long __stdcall InitializeFromFilename(const wchar_t* wzFileName, unsigned long dwDesiredAccess) = 0;
};

// src: Windows SDK (IWICImagingFactory, up to CreateStream)
struct IWICImagingFactory : public IUnknown
{
    virtual long __stdcall CreateDecoderFromFilename() = 0;
    virtual long __stdcall CreateDecoderFromStream() = 0;
    virtual long __stdcall CreateDecoderFromFileHandle() = 0;
    virtual long __stdcall CreateComponentInfo() = 0;
    virtual long __stdcall CreateDecoder() = 0;
    virtual long __stdcall CreateEncoder() = 0;
    virtual long __stdcall CreatePalette() = 0;
    virtual long __stdcall CreateFormatConverter() = 0;
    virtual long __stdcall CreateBitmapScaler() = 0;
    virtual long __stdcall CreateBitmapClipper() = 0;
    virtual long __stdcall CreateBitmapFlipRotator() = 0;
    virtual long __stdcall CreateStream(IWICStream** ppIWICStream) = 0;
};

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

namespace DirectX
{
    // src: DirectXTex (Image)
    struct Image
    {
        size_t width;
        size_t height;
        DXGI_FORMAT format;
        size_t rowPitch;
        size_t slicePitch;
        unsigned char* pixels;
    };

    IWICImagingFactory* _GetWIC();

    // src: DirectXTex (ScopedObject)
    template <class T>
    class ScopedObject
    {
    public:
        explicit ScopedObject(T* p = 0) : _pointer(p) {}
        ~ScopedObject()
        {
            if (_pointer)
            {
                _pointer->Release();
                _pointer = 0;
            }
        }

        T* Get() const { return _pointer; }
        T** operator&() { return &_pointer; }
        T* operator->() { return _pointer; }

    private:
        T* _pointer;
    };

    long SaveToWICFile(const Image& image, unsigned long flags, const _GUID& guidContainerFormat, const wchar_t* szFile);
}

// DirectXTexWIC.cpp's file-local _EncodeSingleFrame (src: DirectXTex)
long FUN_141d3e4c0(const DirectX::Image& image, unsigned long flags, const _GUID& guidContainerFormat, IWICStream* stream);

// src: PC_PDB_2019 0x141d3d720 (DirectXTex)
long DirectX::SaveToWICFile(const Image& image, unsigned long flags, const _GUID& guidContainerFormat, const wchar_t* szFile)
{
    if (!szFile)
        return 0x80070057;  // E_INVALIDARG

    if (!image.pixels)
        return 0x80004003;  // E_POINTER

    IWICImagingFactory* pWIC = _GetWIC();
    if (!pWIC)
        return 0x80004002;  // E_NOINTERFACE

    ScopedObject<IWICStream> stream;
    long hr = pWIC->CreateStream(&stream);
    if (hr < 0)
        return hr;

    hr = stream->InitializeFromFilename(szFile, 0x40000000);  // GENERIC_WRITE
    if (hr < 0)
        return hr;

    hr = FUN_141d3e4c0(image, flags, guidContainerFormat, stream.Get());
    if (hr < 0)
        return hr;

    return 0;
}
}   // namespace f4m_141d3d720

// @f4 0x141d3d7f0
namespace f4m_141d3d7f0 {
struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

struct IWICStream {
    virtual long QueryInterface(const _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long Read(void*, unsigned long, unsigned long*) = 0;
    virtual long Write(const void*, unsigned long, unsigned long*) = 0;
    virtual long Seek(long long, unsigned long, unsigned long long*) = 0;
    virtual long SetSize(unsigned long long) = 0;
    virtual long CopyTo(IWICStream*, unsigned long long, unsigned long long*, unsigned long long*) = 0;
    virtual long Commit(unsigned long) = 0;
    virtual long Revert() = 0;
    virtual long LockRegion(unsigned long long, unsigned long long, unsigned long) = 0;
    virtual long UnlockRegion(unsigned long long, unsigned long long, unsigned long) = 0;
    virtual long Stat(void*, unsigned long) = 0;
    virtual long Clone(IWICStream**) = 0;
    virtual long InitializeFromIStream(IWICStream*) = 0;
    virtual long InitializeFromFilename(const wchar_t*, unsigned long) = 0;
};

struct IWICImagingFactory {
    virtual long QueryInterface(const _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long CreateDecoderFromFilename(const wchar_t*, const _GUID*, unsigned long, unsigned long, void**) = 0;
    virtual long CreateDecoderFromStream(void*, const _GUID*, unsigned long, void**) = 0;
    virtual long CreateDecoderFromFileHandle(unsigned long long, const _GUID*, unsigned long, void**) = 0;
    virtual long CreateComponentInfo(const _GUID&, void**) = 0;
    virtual long CreateDecoder(const _GUID&, void**) = 0;
    virtual long CreateEncoder(const _GUID&, void**) = 0;
    virtual long CreatePalette(void**) = 0;
    virtual long CreateFormatConverter(void**) = 0;
    virtual long CreateBitmapScaler(void**) = 0;
    virtual long CreateBitmapClipper(void**) = 0;
    virtual long CreateBitmapFlipRotator(void**) = 0;
    virtual long CreateStream(IWICStream**) = 0;
};

namespace DirectX {
struct Image {
    unsigned __int64 width;
    unsigned __int64 height;
    unsigned int format;
    unsigned __int64 rowPitch;
    unsigned __int64 slicePitch;
    unsigned char* pixels;
};

IWICImagingFactory* _GetWIC();
}

long FUN_141d3e4c0(const DirectX::Image*, unsigned long, const _GUID&, IWICStream*);
long FUN_141d3e680(const DirectX::Image*, unsigned __int64, unsigned long, const _GUID&, IWICStream*);

template <class T>
class ComPtr {
public:
    ComPtr() : ptr(0) {}
    ~ComPtr() { if (ptr) ptr->Release(); }
    T** operator&() { return &ptr; }
    T* Get() const { return ptr; }
private:
    T* ptr;
};

namespace DirectX {

// src: PC_PDB_2019 0x141d3d7f0
long SaveToWICFile(const Image* images, unsigned __int64 nimages, unsigned long flags,
                   const _GUID& guidContainerFormat, const wchar_t* szFile)
{
    if (!szFile || !images || !nimages)
        return 0x80070057L;

    IWICImagingFactory* pWIC = _GetWIC();
    if (!pWIC)
        return 0x80004002L;

    long hr = 0;
    ComPtr<IWICStream> stream;
    long res = pWIC->CreateStream(&stream);
    if (res < 0) return res;
    res = stream.Get()->InitializeFromFilename(szFile, 0x40000000L);
    if (res < 0) return res;
    if (nimages > 1)
        res = FUN_141d3e680(images, nimages, flags, guidContainerFormat, stream.Get());
    else
        res = FUN_141d3e4c0(images, flags, guidContainerFormat, stream.Get());
    if (res < 0) return res;
    return hr;
}

} // namespace DirectX
}   // namespace f4m_141d3d7f0

// @f4 0x141d3d900
namespace f4m_141d3d900 {
// src: PC_PDB_2019 0x141d3d900 DirectX::_DetermineFormat (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp), body from open-source DirectXTex (2012)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace DirectX {
DXGI_FORMAT _WICToDXGI(const GUID& guid);
}

struct GUID8 { uint64_t lo; uint64_t hi; };  // src: reasoned (16-byte copy helper)

struct WICConvert {  // src: reasoned (g_WICConvert entry)
  GUID source;
  GUID target;
};

extern const WICConvert DAT_143851580[35];  // g_WICConvert // src: reasoned
extern const GUID8 DAT_143851590[];  // &g_WICConvert[0].target (entries 32 bytes apart) // src: reasoned
extern const GUID8 DAT_142e39068;  // GUID_WICPixelFormat32bppRGBA // src: reasoned
extern const GUID8 DAT_142e39228;  // GUID_WICPixelFormat32bppRGBA1010102 // src: reasoned
extern const GUID8 DAT_142e38fa8;  // GUID_WICPixelFormat8bppGray // src: reasoned

DXGI_FORMAT FUN_141d3d900(const GUID& pixelFormat, unsigned long flags, GUID* pConvert)
{
  if (pConvert)
    memset(pConvert, 0, sizeof(GUID));

  DXGI_FORMAT format = DirectX::_WICToDXGI(pixelFormat);

  if (format == DXGI_FORMAT_UNKNOWN) {
    for (size_t i = 0; i < 35; ++i) {
      if (memcmp(&DAT_143851580[i].source, &pixelFormat, sizeof(GUID)) == 0) {
        if (pConvert)
          *(GUID8*)pConvert = DAT_143851590[i * 2];
        format = DirectX::_WICToDXGI(*(const GUID*)&DAT_143851590[i * 2]);
        break;
      }
    }
  }

  switch ((int)format) {
  case 87:  // DXGI_FORMAT_B8G8R8A8_UNORM
  case 88:  // DXGI_FORMAT_B8G8R8X8_UNORM
    if (flags & 1) {
      format = (DXGI_FORMAT)28;
      if (pConvert)
        *(GUID8*)pConvert = DAT_142e39068;
    }
    break;

  case 89:  // DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM
    if (flags & 2) {
      format = (DXGI_FORMAT)24;
      if (pConvert)
        *(GUID8*)pConvert = DAT_142e39228;
    }
    break;

  case 85:  // DXGI_FORMAT_B5G6R5_UNORM
  case 86:  // DXGI_FORMAT_B5G5R5A1_UNORM
    if (flags & 4) {
      format = (DXGI_FORMAT)28;
      if (pConvert)
        *(GUID8*)pConvert = DAT_142e39068;
    }
    break;

  case 66:  // DXGI_FORMAT_R1_UNORM
    if (!(flags & 8)) {
      format = (DXGI_FORMAT)61;
      if (pConvert)
        *(GUID8*)pConvert = DAT_142e38fa8;
    }
  }

  return format;
}
}   // namespace f4m_141d3d900

// @f4 0x141d3da80
namespace f4m_141d3da80 {
// DirectXTex (DirectXTexWIC.cpp, the version bundled with the engine): TexMetadata has no miscFlags2.
namespace DirectX
{
	enum TEX_DIMENSION
	{
		TEX_DIMENSION_TEXTURE1D = 2,
		TEX_DIMENSION_TEXTURE2D = 3,
		TEX_DIMENSION_TEXTURE3D = 4
	};

	struct TexMetadata
	{
		size_t width;
		size_t height;
		size_t depth;
		size_t arraySize;
		size_t mipLevels;
		uint32_t miscFlags;
		DXGI_FORMAT format;
		TEX_DIMENSION dimension;
	};

	enum WIC_FLAGS
	{
		WIC_FLAGS_ALL_FRAMES = 0x10
	};
}

using namespace DirectX;

// _DetermineFormat (static in DirectXTexWIC.cpp)
DXGI_FORMAT FUN_141d3d900(const WICPixelFormatGUID& pixelFormat, DWORD flags, WICPixelFormatGUID* pConvert);

// src: DirectXTex DirectXTexWIC.cpp (_DecodeMetadata, static)
HRESULT FUN_141d3da80(DWORD flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame, TexMetadata& metadata,
                      WICPixelFormatGUID* pConvert)
{
	if (!decoder || !frame)
		return E_POINTER;

	memset(&metadata, 0, sizeof(TexMetadata));
	metadata.depth = 1;
	metadata.mipLevels = 1;
	metadata.dimension = TEX_DIMENSION_TEXTURE2D;

	UINT w, h;
	HRESULT hr = frame->GetSize(&w, &h);
	if (FAILED(hr))
		return hr;

	metadata.width = w;
	metadata.height = h;

	if (flags & WIC_FLAGS_ALL_FRAMES)
	{
		UINT fcount;
		hr = decoder->GetFrameCount(&fcount);
		if (FAILED(hr))
			return hr;

		metadata.arraySize = fcount;
	}
	else
		metadata.arraySize = 1;

	WICPixelFormatGUID pixelFormat;
	hr = frame->GetPixelFormat(&pixelFormat);
	if (FAILED(hr))
		return hr;

	metadata.format = FUN_141d3d900(pixelFormat, flags, pConvert);
	if (metadata.format == DXGI_FORMAT_UNKNOWN)
		return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);

	return S_OK;
}
}   // namespace f4m_141d3da80

// @f4 0x141d3db90
namespace f4m_141d3db90 {
// src: PC_PDB_2019 0x141d3db90 DirectX::_DecodeSingleFrame (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };
enum WICBitmapDitherType { WICBitmapDitherTypeNone = 0 };
enum WICBitmapInterpolationMode { WICBitmapInterpolationModeNearestNeighbor = 0 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmapFrameDecode : public IWICBitmapSource {};
struct IWICBitmapScaler : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, unsigned int width, unsigned int height,
                          WICBitmapInterpolationMode mode) = 0;
};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, WICBitmapDitherType dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
};
struct IWICBitmapDecoder {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long QueryCapability() = 0;
  virtual long Initialize() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetDecoderInfo() = 0;
  virtual long CopyPalette() = 0;
  virtual long GetMetadataQueryReader() = 0;
  virtual long GetPreview() = 0;
  virtual long GetColorContexts() = 0;
  virtual long GetThumbnail() = 0;
  virtual long GetFrameCount() = 0;
  virtual long GetFrame(unsigned int index, IWICBitmapFrameDecode** frame) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler(IWICBitmapScaler** scaler) = 0;
};

extern const GUID DAT_142e39278;  // GUID_NULL // src: reasoned

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};
class ScratchImage {
public:
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
WICBitmapDitherType _GetWICDither(unsigned long flags);
WICBitmapInterpolationMode _GetWICInterp(unsigned long flags);
}

inline WICBitmapDitherType GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return (WICBitmapDitherType)1;
    case 0x20000: return (WICBitmapDitherType)8;
    default: return WICBitmapDitherTypeNone;
  }
}

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

long FUN_141d3db90(unsigned long flags, const DirectX::TexMetadata& metadata, const GUID& convertGUID,
                   IWICBitmapFrameDecode* frame, DirectX::ScratchImage& image)
{
  if (!frame) return (long)0x80004003;

  long hr = image.Initialize2D(metadata.format, metadata.width, metadata.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* img = image.GetImage(0, 0, 0);
  if (!img) return (long)0x80004003;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  if (memcmp(&convertGUID, &DAT_142e39278, sizeof(GUID)) == 0) {
    hr = frame->CopyPixels(0, (unsigned int)img->rowPitch, (unsigned int)img->slicePitch, img->pixels);
    if (hr < 0) return hr;
  } else {
    ScopedObject<IWICFormatConverter> FC;
    hr = pWIC->CreateFormatConverter(&FC);
    if (hr < 0) return hr;

    hr = FC->Initialize(frame, convertGUID, GetWICDither(flags), 0, 0, 0);
    if (hr < 0) return hr;

    hr = FC->CopyPixels(0, (unsigned int)img->rowPitch, (unsigned int)img->slicePitch, img->pixels);
    if (hr < 0) return hr;
  }

  return 0;
}
}   // namespace f4m_141d3db90

// @f4 0x141d3dd50
namespace f4m_141d3dd50 {
// src: PC_PDB_2019 0x141d3dd50
// src: DirectXTex (MIT, Microsoft) DirectXTexWIC.cpp, 2012 release: _DecodeMultiframe

namespace DirectX {

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  int dimension;
};

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class ScratchImage {
public:
  HRESULT Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
  uint8_t* GetPixels() const { return _memory; }

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

template <class T>
class ScopedObject {
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() {
    if (_pointer) {
      _pointer->Release();
      _pointer = nullptr;
    }
  }
  T* operator->() { return _pointer; }
  T** operator&() { return &_pointer; }
  T* Get() const { return _pointer; }

private:
  ScopedObject(const ScopedObject&);
  ScopedObject& operator=(const ScopedObject&);
  T* _pointer;
};

enum TEX_FILTER_FLAGS { TEX_FILTER_SEPARATE_ALPHA = 0x100 };

IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
inline WICBitmapDitherType _GetWICDither(DWORD flags) {
  switch (flags & 0xF0000) {
  case 0x10000:
    return WICBitmapDitherTypeOrdered4x4;
  case 0x20000:
    return WICBitmapDitherTypeErrorDiffusion;
  default:
    return WICBitmapDitherTypeNone;
  }
}

inline WICBitmapInterpolationMode _GetWICInterp(DWORD flags) {
  switch (flags & 0xF00000) {
  case 0x100000:
    return WICBitmapInterpolationModeNearestNeighbor;
  case 0x200000:
    return WICBitmapInterpolationModeLinear;
  case 0x300000:
    return WICBitmapInterpolationModeCubic;
  case 0x400000:
  default:
    return WICBitmapInterpolationModeFant;
  }
}
HRESULT _ResizeSeparateColorAndAlpha(IWICImagingFactory* pWIC, IWICBitmap* original, size_t newWidth, size_t newHeight, DWORD filter, const Image* img);

HRESULT _DecodeMultiframe( DWORD flags, const TexMetadata& metadata,
                                  IWICBitmapDecoder *decoder, ScratchImage& image )
{
    if ( !decoder )
        return E_POINTER;

    HRESULT hr = image.Initialize2D( metadata.format, metadata.width, metadata.height, metadata.arraySize, 1 );
    if ( FAILED(hr) )
        return hr;

    IWICImagingFactory* pWIC = _GetWIC();
    if ( !pWIC )
        return E_NOINTERFACE;

    WICPixelFormatGUID sourceGUID;
    if ( !_DXGIToWIC( metadata.format, sourceGUID ) )
        return E_FAIL;

    for( size_t index = 0; index < metadata.arraySize; ++index )
    {
        const Image* img = image.GetImage( 0, index, 0 );
        if ( !img )
            return E_POINTER;

        ScopedObject<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame( static_cast<UINT>( index ), &frame );
        if ( FAILED(hr) )
            return hr;

        WICPixelFormatGUID pfGuid;
        hr = frame->GetPixelFormat( &pfGuid );
        if ( FAILED(hr) )
            return hr;

        UINT w, h;
        hr = frame->GetSize( &w, &h );
        if ( FAILED(hr) )
            return hr;

        if ( memcmp( &pfGuid, &sourceGUID, sizeof(WICPixelFormatGUID) ) == 0 )
        {
            if ( w == metadata.width && h == metadata.height )
            {
                // This frame does not need resized or format converted, just copy...
                hr = frame->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );  
                if ( FAILED(hr) )
                    return hr;
            }
            else
            {
                // This frame needs resizing, but not format converted
                ScopedObject<IWICBitmapScaler> scaler;
                hr = pWIC->CreateBitmapScaler( &scaler );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->Initialize( frame.Get(), static_cast<UINT>( metadata.width ), static_cast<UINT>( metadata.height ), _GetWICInterp( flags ) );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
        }
        else
        {
            // This frame required format conversion
            ScopedObject<IWICFormatConverter> FC;
            hr = pWIC->CreateFormatConverter( &FC );
            if ( FAILED(hr) )
                return hr;

            hr = FC->Initialize( frame.Get(), pfGuid, _GetWICDither( flags ), 0, 0, WICBitmapPaletteTypeCustom );
            if ( FAILED(hr) )
                return hr;
            
            if ( w == metadata.width && h == metadata.height )
            {
                // This frame is the same size, no need to scale
                hr = FC->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );  
                if ( FAILED(hr) )
                    return hr;
            }
            else
            {
                // This frame needs resizing and format converted
                ScopedObject<IWICBitmapScaler> scaler;
                hr = pWIC->CreateBitmapScaler( &scaler );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->Initialize( FC.Get(), static_cast<UINT>( metadata.width ), static_cast<UINT>( metadata.height ), _GetWICInterp( flags ) );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
        }
    }

    return S_OK;
}

}
}   // namespace f4m_141d3dd50
