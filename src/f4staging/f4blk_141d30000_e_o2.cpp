// src/f4staging/f4blk_141d30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <dxgiformat.h>

// @f4 0x141d3e150
namespace f4m_141d3e150 {
// src: PC_PDB_2019 0x141d3e150 DirectX::_EncodeImage (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)
// src: DirectXTex apr2014 DirectXTexWIC.cpp, _EncodeImage (MIT, Copyright (c) Microsoft Corporation); starting point: earlier contributor attempt in packet best_attempts

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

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
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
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
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

struct IPropertyBag2 { virtual long QueryInterface(const GUID& riid, void** ppv) = 0; };
struct IWICBitmapFrameEncode {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long Initialize(IPropertyBag2* options) = 0;
  virtual long SetSize(unsigned int width, unsigned int height) = 0;
  virtual long SetResolution(double dpiX, double dpiY) = 0;
  virtual long SetPixelFormat(GUID* pixelFormat) = 0;
  virtual long SetColorContexts() = 0;
  virtual long SetPalette() = 0;
  virtual long SetThumbnail() = 0;
  virtual long WritePixels(unsigned int lineCount, unsigned int stride, unsigned int bufferSize, uint8_t* pixels) = 0;
  virtual long WriteSource() = 0;
  virtual long Commit() = 0;
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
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
size_t _WICBitsPerPixel(const GUID& targetGuid);
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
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

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

class ScopedByteArray {  // src: reasoned
public:
  explicit ScopedByteArray(uint8_t* p) : _pointer(p) {}
  ~ScopedByteArray() { MemoryManager::GetSingleton().Deallocate(_pointer, false); }
  uint8_t* get() const { return _pointer; }
  bool operator!() const { return _pointer == 0; }
private:
  uint8_t* _pointer;
};

void* FUN_140042ee0(size_t size);  // game operator new[]
long FUN_141d3e150(const DirectX::Image& image, unsigned long flags, IWICBitmapFrameEncode* frame,
                   IPropertyBag2* props)
{
  if (!frame) return (long)0x80070057;
  if (!image.pixels) return (long)0x80004003;

  GUID pfGuid;
  if (!DirectX::_DXGIToWIC(image.format, pfGuid)) return (long)0x80070032;

  long hr = frame->Initialize(props);
  if (hr < 0) return hr;

  if (image.width > 0xFFFFFFFF || image.height > 0xFFFFFFFF) return (long)0x80070057;

  hr = frame->SetSize((unsigned int)image.width, (unsigned int)image.height);
  if (hr < 0) return hr;

  hr = frame->SetResolution(72, 72);
  if (hr < 0) return hr;

  GUID targetGuid = pfGuid;
  hr = frame->SetPixelFormat(&targetGuid);
  if (hr < 0) return hr;

  if (memcmp(&targetGuid, &pfGuid, sizeof(GUID)) != 0) {
    IWICImagingFactory* pWIC = DirectX::_GetWIC();
    if (!pWIC) return (long)0x80004002;

    ScopedObject<IWICBitmap> source;
    hr = pWIC->CreateBitmapFromMemory((unsigned int)image.width, (unsigned int)image.height, pfGuid,
                                      (unsigned int)image.rowPitch, (unsigned int)image.slicePitch,
                                      image.pixels, &source);
    if (hr < 0) return hr;

    ScopedObject<IWICFormatConverter> FC;
    hr = pWIC->CreateFormatConverter(&FC);
    if (hr < 0) return hr;

    hr = FC->Initialize(source.Get(), targetGuid, GetWICDither(flags), 0, 0, 0);
    if (hr < 0) return hr;

    size_t bpp = DirectX::_WICBitsPerPixel(targetGuid);
    if (!bpp) return (long)0x80004005;

    size_t rowPitch = (image.width * bpp + 7) / 8;
    size_t slicePitch = rowPitch * image.height;

    ScopedByteArray temp((uint8_t*)FUN_140042ee0(slicePitch));
    if (!temp) return (long)0x8007000E;

    hr = FC->CopyPixels(0, (unsigned int)rowPitch, (unsigned int)slicePitch, temp.get());
    if (hr < 0) return hr;

    hr = frame->WritePixels((unsigned int)image.height, (unsigned int)rowPitch, (unsigned int)slicePitch, temp.get());
    if (hr < 0) return hr;
  } else {
    hr = frame->WritePixels((unsigned int)image.height, (unsigned int)image.rowPitch, (unsigned int)image.slicePitch,
                            image.pixels);
    if (hr < 0) return hr;
  }

  hr = frame->Commit();
  if (hr < 0) return hr;

  return 0;
}
}   // namespace f4m_141d3e150

// @f4 0x141d3e4c0
namespace f4m_141d3e4c0 {
extern uint64_t DAT_142e38e08;
extern uint64_t DAT_142e38e10;
extern uint8_t DAT_142e39a30;

struct WicObject_141d3e4c0
{
    virtual int32_t unk00() = 0;                                                              
    virtual int32_t unk08() = 0;                                                              
    virtual void Release() = 0;                                                               
    virtual int32_t unk18(void* stream, uint32_t mode) = 0;                                   
    virtual int32_t unk20(uint32_t index, void* properties, void* values) = 0;                 
    virtual int32_t unk28() = 0;                                                              
    virtual int32_t unk30() = 0;                                                              
    virtual int32_t unk38() = 0;                                                              
    virtual int32_t unk40(const uint64_t* guid, void* stream, WicObject_141d3e4c0** out) = 0;  
    virtual int32_t unk48() = 0;                                                              
    virtual int32_t unk50(WicObject_141d3e4c0** first, WicObject_141d3e4c0** second) = 0;      
    virtual int32_t unk58() = 0;                                                              
};

WicObject_141d3e4c0* FUN_141d38740();
int32_t FUN_141d3e150(void* context, uint32_t flags, WicObject_141d3e4c0* first, WicObject_141d3e4c0* second);

static inline bool failed_141d3e4c0(int32_t result) { return result < 0; }

struct EncoderPtr_141d3e4c0
{
    WicObject_141d3e4c0* object;
    EncoderPtr_141d3e4c0() : object(0) {}
    ~EncoderPtr_141d3e4c0() { if (object) object->Release(); }
};

template <int kPart>
struct ClearingPtr_141d3e4c0
{
    WicObject_141d3e4c0* object;
    ClearingPtr_141d3e4c0() : object(0) {}
    ~ClearingPtr_141d3e4c0() { if (object) { object->Release(); object = 0; } }
};

static inline void clear_141d3e4c0(WicObject_141d3e4c0*& object)
{
    if (object)
        object->Release();
    object = 0;
}

struct PropertyBlock_141d3e4c0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
};

struct ValueBlock_141d3e4c0
{
    uint16_t unk00;              
    uint16_t unk02;              
    uint16_t unk04;              
    uint16_t unk06;              
    int16_t unk08;              
    uint16_t unk0a;              
    uint16_t unk0c;              
    uint16_t unk0e;              
    uint16_t unk10;              
    uint16_t unk12;              
    uint16_t unk14;              
    uint16_t unk16;              
};

int32_t FUN_141d3e4c0(void* context, uint32_t flags, const uint64_t* guid, void* stream)
{
    if (!stream)
        return 0x80070057;

    WicObject_141d3e4c0* factory = FUN_141d38740();
    if (!factory)
        return 0x80004002;

    int32_t result;
    EncoderPtr_141d3e4c0 encoder;
    result = factory->unk40(guid, 0, &encoder.object);
    if (failed_141d3e4c0(result))
        return result;

    result = encoder.object->unk18(stream, 2);
    if (failed_141d3e4c0(result))
        return result;

    ClearingPtr_141d3e4c0<0> frame;
    ClearingPtr_141d3e4c0<1> writer;
    result = encoder.object->unk50(&frame.object, &writer.object);
    if (failed_141d3e4c0(result))
        return result;

    if (memcmp(guid, &DAT_142e38e08, 16) == 0)
    {
        PropertyBlock_141d3e4c0 properties;
        properties.unk00 = 0;
        memset((char*)&properties + 8, 0, 32);
        ValueBlock_141d3e4c0 values;
        properties.unk10 = (uint64_t)&DAT_142e39a30;
        values.unk00 = 11;
        values.unk08 = -1;
        result = writer.object->unk20(1, &properties, &values);
        if (failed_141d3e4c0(result))
            clear_141d3e4c0(writer.object);
    }

    int32_t zero = 0;
    result = FUN_141d3e150(context, flags, frame.object, writer.object);
    if (failed_141d3e4c0(result))
        return result;
    result = encoder.object->unk58();
    if (failed_141d3e4c0(result))
        return result;
    result = zero;
    return result;
}
}   // namespace f4m_141d3e4c0

// @f4 0x141d3e680
namespace f4m_141d3e680 {
// src: PC_PDB_2019 0x141d3e680 DirectX::_EncodeMultiframe (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknownStandIn {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IStream : public IUnknownStandIn {};
struct IPropertyBag2 : public IUnknownStandIn {};
struct IWICBitmapFrameEncode : public IUnknownStandIn {};
struct IWICBitmapEncoderInfo : public IUnknownStandIn {
  virtual long Slot3() = 0;
  virtual long Slot4() = 0;
  virtual long Slot5() = 0;
  virtual long Slot6() = 0;
  virtual long Slot7() = 0;
  virtual long Slot8() = 0;
  virtual long Slot9() = 0;
  virtual long Slot10() = 0;
  virtual long Slot11() = 0;
  virtual long Slot12() = 0;
  virtual long Slot13() = 0;
  virtual long Slot14() = 0;
  virtual long Slot15() = 0;
  virtual long Slot16() = 0;
  virtual long Slot17() = 0;
  virtual long Slot18() = 0;
  virtual long Slot19() = 0;
  virtual long Slot20() = 0;
  virtual long DoesSupportMultiframe(int* supportsMultiframe) = 0;
};
struct IWICBitmapEncoder : public IUnknownStandIn {
  virtual long Initialize(IStream* stream, int cacheOption) = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetEncoderInfo(IWICBitmapEncoderInfo** info) = 0;
  virtual long SetColorContexts() = 0;
  virtual long SetPalette() = 0;
  virtual long SetThumbnail() = 0;
  virtual long SetPreview() = 0;
  virtual long CreateNewFrame(IWICBitmapFrameEncode** frame, IPropertyBag2** options) = 0;
  virtual long Commit() = 0;
};
struct IWICImagingFactory : public IUnknownStandIn {
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder(const GUID& containerFormat, const GUID* vendor, IWICBitmapEncoder** encoder) = 0;
};

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};
IWICImagingFactory* _GetWIC();
}

// _EncodeImage (file-static)
long FUN_141d3e150(const DirectX::Image& image, unsigned long flags, IWICBitmapFrameEncode* frame,
                   IPropertyBag2* props);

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

long FUN_141d3e680(const DirectX::Image* images, size_t nimages, unsigned long flags, const GUID& guidContainerFormat,
                   IStream* stream)
{
  if (!stream || nimages < 2) return (long)0x80070057;
  if (!images) return (long)0x80004003;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICBitmapEncoder> encoder;
  long hr = pWIC->CreateEncoder(guidContainerFormat, 0, &encoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapEncoderInfo> einfo;
  hr = encoder->GetEncoderInfo(&einfo);
  if (hr < 0) return hr;

  int mframe = 0;
  hr = einfo->DoesSupportMultiframe(&mframe);
  if (hr < 0) return hr;
  if (!mframe) return (long)0x80070032;

  hr = encoder->Initialize(stream, 2);
  if (hr < 0) return hr;

  for (size_t index = 0; index < nimages; ++index) {
    ScopedObject<IWICBitmapFrameEncode> frame;
    hr = encoder->CreateNewFrame(&frame, 0);
    if (hr < 0) return hr;

    hr = FUN_141d3e150(images[index], flags, frame.Get(), 0);
    if (hr < 0) return hr;
  }

  hr = encoder->Commit();
  if (hr < 0) return hr;

  return 0;
}
}   // namespace f4m_141d3e680

// @f4 0x141d3e920
namespace f4m_141d3e920 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3e920(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3e920

// @f4 0x141d3e950
namespace f4m_141d3e950 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3e950(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3e950

// @f4 0x141d3e980
namespace f4m_141d3e980 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3e980(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3e980

// @f4 0x141d3e9b0
namespace f4m_141d3e9b0 {
class Resource
{
public:
    virtual ~Resource();
    virtual void Reset();
    virtual void Release();
};

struct ResourceOwner
{
    Resource* resource;
};

void FUN_141d3e9b0(ResourceOwner* owner)
{
    if (Resource* resource = owner->resource) {
        resource->Release();
        owner->resource = 0;
    }
}
}   // namespace f4m_141d3e9b0

// @f4 0x141d3e9e0
namespace f4m_141d3e9e0 {
// A reference-counted object whose third virtual slot drops a reference.
struct RefCounted {
    virtual void AddRef() = 0;
    virtual void DecRef() = 0;
    virtual void Release() = 0;
};

// Owner of a single strong reference at offset zero.
struct RefOwner {
    RefCounted* ref;

    void FUN_141d3e9e0();
};

void RefOwner::FUN_141d3e9e0() {
    if (ref) {
        ref->Release();
        ref = 0;
    }
}
}   // namespace f4m_141d3e9e0

// @f4 0x141d3ea10
namespace f4m_141d3ea10 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3ea10(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3ea10

// @f4 0x141d3ea40
namespace f4m_141d3ea40 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3ea40(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3ea40

// @f4 0x141d3ea70
namespace f4m_141d3ea70 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3ea70(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3ea70

// @f4 0x141d3eaa0
namespace f4m_141d3eaa0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3eaa0(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3eaa0

// @f4 0x141d3ead0
namespace f4m_141d3ead0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d3ead0(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d3ead0

// @f4 0x141d3eb00
namespace f4m_141d3eb00 {
// COM-style interface released through its third virtual.
class ComInterface
{
public:
    virtual long QueryInterface(const void* id, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

// Owning pointer to a COM-style interface.
struct ComPointer
{
    ComInterface* object;

    void FUN_141d3eb00();
};

// Releases the interface and clears the pointer.
void ComPointer::FUN_141d3eb00()
{
    if (object)
    {
        object->Release();
        object = 0;
    }
}
}   // namespace f4m_141d3eb00

// @f4 0x141d3ecf0
namespace f4m_141d3ecf0 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), ScopedObject reset in
// scoped.h: releases the held COM object and takes the new pointer.

struct IUnknownLike
{
    virtual long QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ScopedObject
{
    IUnknownLike* _pointer;
};

void FUN_141d3ecf0(ScopedObject* self, IUnknownLike* p)
{
    if (self->_pointer)
        self->_pointer->Release();
    self->_pointer = p;
}
}   // namespace f4m_141d3ecf0

// @f4 0x141d3ed30
namespace f4m_141d3ed30 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetWICDither
// in DirectXTexP.h: maps the dither filter flags to a WIC dither type.

enum WICBitmapDitherType
{
    WICBitmapDitherTypeNone           = 0,
    WICBitmapDitherTypeOrdered4x4     = 1,
    WICBitmapDitherTypeErrorDiffusion = 8,
};

WICBitmapDitherType FUN_141d3ed30(uint32_t flags)
{
    switch (flags & 0xF0000)
    {
    case 0x10000: // TEX_FILTER_DITHER
        return WICBitmapDitherTypeOrdered4x4;

    case 0x20000: // TEX_FILTER_DITHER_DIFFUSION
        return WICBitmapDitherTypeErrorDiffusion;

    default:
        return WICBitmapDitherTypeNone;
    }
}
}   // namespace f4m_141d3ed30

// @f4 0x141d3ed60
namespace f4m_141d3ed60 {
uint32_t FUN_141d3ed60(uint32_t value)
{
    if ((value & 0xf00000) != 0x100000) {
        if ((value & 0xf00000) != 0x200000) {
            return ((value & 0xf00000) != 0x300000) + 2;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_141d3ed60

// @f4 0x141d3ed90
namespace f4m_141d3ed90 {
// src: PC_PDB_2019 0x141d3ed90
// src: DirectXTex (MIT, Microsoft) DirectXTexImage.cpp, 2012 release: ScratchImage::Initialize

void* ourMemalign(unsigned int auiAlignment, size_t asSize);

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

enum TEX_MISC_FLAG { TEX_MISC_TEXTURECUBE = 0x4 };
enum CP_FLAGS { CP_FLAGS_NONE = 0x0 };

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
  HRESULT Initialize(const TexMetadata& mdata);
  void Release();

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

inline bool IsVideo( DXGI_FORMAT fmt ) { return false; }
inline bool IsValid( DXGI_FORMAT fmt )
{
    return ( static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99 );
}

bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);
bool _CalculateMipLevels3D(size_t width, size_t height, size_t depth, size_t& mipLevels);
__declspec(noalias) void _DetermineImageArray(const TexMetadata& metadata, DWORD cpFlags, size_t& nImages, size_t& pixelSize);   // Q14: noalias chosen for the bytes
bool _SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, DWORD cpFlags, Image* images, size_t nImages);

HRESULT ScratchImage::Initialize( const TexMetadata& mdata )
{
    if ( !IsValid(mdata.format) || IsVideo(mdata.format) )
        return E_INVALIDARG;

    size_t mipLevels = mdata.mipLevels;

    switch( mdata.dimension )
    {
    case TEX_DIMENSION_TEXTURE1D:
        if ( !mdata.width || mdata.height != 1 || mdata.depth != 1 || !mdata.arraySize )
            return E_INVALIDARG;

        if ( !_CalculateMipLevels(mdata.width,1,mipLevels) )
            return E_INVALIDARG;
        break;

    case TEX_DIMENSION_TEXTURE2D:
        if ( !mdata.width || !mdata.height || mdata.depth != 1 || !mdata.arraySize )
            return E_INVALIDARG;

        if ( mdata.miscFlags & TEX_MISC_TEXTURECUBE )
        {
            if ( (mdata.arraySize % 6) != 0 )
                return E_INVALIDARG;
        }

        if ( !_CalculateMipLevels(mdata.width,mdata.height,mipLevels) )
            return E_INVALIDARG;
        break;

    case TEX_DIMENSION_TEXTURE3D:
        if ( !mdata.width || !mdata.height || !mdata.depth || mdata.arraySize != 1 )
            return E_INVALIDARG;

        if ( !_CalculateMipLevels3D(mdata.width,mdata.height,mdata.depth,mipLevels) )
            return E_INVALIDARG;
        break;

    default:
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    Release();

    _metadata.width = mdata.width;
    _metadata.height = mdata.height;
    _metadata.depth = mdata.depth;
    _metadata.arraySize = mdata.arraySize;
    _metadata.mipLevels = mipLevels;
    _metadata.miscFlags = mdata.miscFlags & TEX_MISC_TEXTURECUBE;
    _metadata.format = mdata.format;
    _metadata.dimension = mdata.dimension;

    size_t pixelSize, nimages;
    _DetermineImageArray( _metadata, CP_FLAGS_NONE, nimages, pixelSize );

    _image = new Image[ nimages ];
    if ( !_image )
        return E_OUTOFMEMORY;

    _nimages = nimages;
    memset( _image, 0, sizeof(Image) * nimages );

    _memory = reinterpret_cast<uint8_t*>( ourMemalign( 16, pixelSize ) );
    if ( !_memory )
    {
        Release();
        return E_OUTOFMEMORY;
    }
    _size = pixelSize;
    if ( !_SetupImageArray( _memory, pixelSize, _metadata, CP_FLAGS_NONE, _image, nimages ) )
    {
        Release();
        return E_FAIL;
    }

    return S_OK;
}

}
}   // namespace f4m_141d3ed90
