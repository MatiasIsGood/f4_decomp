// src/f4staging/f4blk_141ce0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x141ce6100
namespace f4m_141ce6100 {
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};
class NiObject : public NiRefObject {
protected:
    NiObject();
};
template<class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer();
    T* ptr;
};
namespace BSResource { class Stream; }
namespace BSGraphics { class Texture; }
class NiTexture : public NiObject {
public:
    virtual ~NiTexture();
protected:
    NiTexture()
        : flags(0x400), rendererTexture(0), desiredDegradeLevel(0),
          savedDegradeLevel(0), isDDX(true), isSRGB(true)
    {
        AddTextureToList();
    }
    void AddTextureToList();
    BSFixedString name;
    unsigned int flags;
    NiTexture* prev;
    NiTexture* next;
    BSTSmartPointer<BSResource::Stream> stream;
    BSGraphics::Texture* rendererTexture;
    signed char desiredDegradeLevel;
    signed char savedDegradeLevel;
    bool isDDX : 1;
    bool isSRGB : 1;
};
namespace BSTextureArray {
    class StaticTexture : public NiTexture {
    public:
        StaticTexture(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB);
        virtual ~StaticTexture();
        unsigned int uiSliceCount;
        unsigned int uiMipCount;
        unsigned int uiLoadCount;
        volatile unsigned int uiStreamLoadedCount;
        unsigned int uiLooseLoadedCount;
        unsigned int uiFailureCount;
    };
}
static_assert(sizeof(NiTexture) == 0x48, "NiTexture layout");
static_assert(sizeof(BSTextureArray::StaticTexture) == 0x60, "StaticTexture layout");

// src: PC_PDB_2019 0x141ce6100
BSTextureArray::StaticTexture::StaticTexture(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB)
    : uiSliceCount(auiSliceCount), uiMipCount(auiMipCount), uiLoadCount(0),
      uiStreamLoadedCount(0), uiLooseLoadedCount(0), uiFailureCount(0)
{
    isSRGB = abSRGB;
}
}   // namespace f4m_141ce6100

// @f4 0x141ce6240
namespace f4m_141ce6240 {
namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
class Stream {
public:
  virtual ~Stream();
  unsigned uiTotalSize;
  long uiFlags;
  void Release() {
    long current = uiFlags, old, next;
    do {
      old = current;
      next = old - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, next, old);
    } while (current != old);
    if (!(next & 0xfffff000))
      delete this;
  }
};
enum ErrorCode { Success };
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      pObject->Release();
  }
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    StreamPtr;
namespace BSResource {
ErrorCode GetStream(const ID &, StreamPtr &);
}
class BSResourceNiBinaryStream {
public:
  BSResourceNiBinaryStream(const StreamPtr &, bool, bool);
  virtual ~BSResourceNiBinaryStream();
  unsigned __int64 readOffset;
  StreamPtr spStream;
  void *pBuffer;
  unsigned __int64 uiStreamPos;
  BSResource::ErrorCode eLastError;
};
namespace BSGraphics {
struct TextureHeader {
  union {
    unsigned __int64 ui64;
    struct {
      unsigned short uiHeight, uiWidth;
      unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
    };
  };
  TextureHeader() : ui64(0) {}
};
class Texture {
public:
  char resourceData[40];
  TextureHeader header;
};
class Renderer {
public:
  void SetTextureLoadLevel(unsigned);
  Texture *CreateTextureFromStream(BSResourceNiBinaryStream *, bool, bool,
                                   bool);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned);
  void AddTextureToArray(Texture *, Texture *, unsigned);
  void DecRef(Texture *);
  bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream *, Texture *,
                                  unsigned, TextureHeader *);
  static void SetSRGB(TextureHeader &, bool);
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
struct TextureName : BSFixedString {
  TextureName() { FUN_141b41ca0(this); }
  ~TextureName() { FUN_141b41e60(this); }
};
class NiTexture {
public:
  virtual ~NiTexture();
  char objectData[8];
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  StreamPtr spStream;
  BSGraphics::Texture *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
  TextureDescHeader(unsigned short);
  ~TextureDescHeader();
  BSResource::ID ID;
  unsigned char ucDataFileIndex, ucChunkCount;
  unsigned short usChunkOffset;
};
struct ChunkDesc {
  ChunkDesc();
  ~ChunkDesc();
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  unsigned short usMipFirst, usMipLast;
  unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
  H header;
  ChunkDesc chunks[4];
  TextureName name;
  NativeDesc() : TextureDescHeader(0), header() {
    usChunkOffset = sizeof(TextureDescHeader) + sizeof(H);
  }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
bool GetDesc(const BSResource::ID &, Desc &);
bool RequestLoadForArraySlice(NiTexture *, const Desc &, unsigned, unsigned,
                              volatile unsigned *);
} // namespace BSTextureStreamer
namespace BSTextureArray {
class StaticTexture : public NiTexture {
public:
  struct LoadDesc {
    BSResource::ID ID;
    unsigned uiIndex, uiPriority;
    bool bSuccess;
  };
  unsigned uiSliceCount, uiMipCount, uiLoadCount;
  volatile unsigned uiStreamLoadedCount;
  unsigned uiLooseLoadedCount, uiFailureCount;

virtual unsigned StartLoadSlices(LoadDesc *apToLoadA, unsigned auiLoadCount);

};
} // namespace BSTextureArray
// src: PC_PDB_2019 0x141ce6240
unsigned BSTextureArray::StaticTexture::StartLoadSlices(LoadDesc *apToLoadA, unsigned auiLoadCount) {
  uiLoadCount = auiLoadCount;
  uiFailureCount = auiLoadCount;
  for (unsigned i = 0; i < auiLoadCount; ++i) {
    LoadDesc &arToLoad = apToLoadA[i];
    arToLoad.bSuccess = false;
    if (arToLoad.uiIndex >= uiSliceCount) continue;
    bool looseLoaded = false;
    {
      StreamPtr spstream;
      if (BSResource::GetStream(arToLoad.ID, spstream) == BSResource::Success) {
        BSResourceNiBinaryStream stream(spstream, true, false);
        if (stream.eLastError == BSResource::Success) {
          if (!pRendererTexture) {
            DAT_1461e0900.SetTextureLoadLevel(0);
            BSGraphics::Texture *source = DAT_1461e0900.CreateTextureFromStream(
                &stream, true, m_bIsSRGB, true);
            if (source) {
              BSGraphics::Texture *array =
                  uiMipCount != ~0u
                      ? DAT_1461e0900.CreateTextureArrayEmpty(source, uiSliceCount,
                                                              uiMipCount)
                      : DAT_1461e0900.CreateTextureArrayEmpty(source, uiSliceCount);
              if (array) {
                pRendererTexture = array;
                DAT_1461e0900.AddTextureToArray(source, array, arToLoad.uiIndex);
                DAT_1461e0900.DecRef(source);
                arToLoad.bSuccess = looseLoaded = true;
              }
            }
          } else if (DAT_1461e0900.ReadTextureDataToAraySlice(
                         &stream, pRendererTexture, arToLoad.uiIndex, 0))
            arToLoad.bSuccess = looseLoaded = true;
        }
      }
      if (!arToLoad.bSuccess) {
        BSTextureStreamer::Desc desc;
        if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
          BSGraphics::Renderer::SetSRGB(desc.header, m_bIsSRGB);
          if (!pRendererTexture) {
            BSGraphics::Texture *array =
                uiMipCount != ~0u ? DAT_1461e0900.CreateTextureArrayEmpty(
                                        desc.header, uiSliceCount, uiMipCount)
                                  : DAT_1461e0900.CreateTextureArrayEmpty(
                                        desc.header, uiSliceCount);
            if (array)
              pRendererTexture = array;
          }
          if (pRendererTexture &&
              desc.header.uiHeight == pRendererTexture->header.uiHeight &&
              desc.header.uiWidth == pRendererTexture->header.uiWidth &&
              desc.header.uiFormat == pRendererTexture->header.uiFormat &&
              desc.header.uiFlags == pRendererTexture->header.uiFlags &&
              desc.header.uiMipCount >= pRendererTexture->header.uiMipCount &&
              BSTextureStreamer::RequestLoadForArraySlice(
                  this, desc, arToLoad.uiIndex, arToLoad.uiPriority,
                  &uiStreamLoadedCount))
            arToLoad.bSuccess = true;
        }
      }
    }
    if (!pRendererTexture) break;
    if (arToLoad.bSuccess) {
      --uiFailureCount;
      if (looseLoaded) ++uiLooseLoadedCount;
    }
  }
  return auiLoadCount - uiFailureCount;
}
}   // namespace f4m_141ce6240

// @f4 0x141ce65f0
namespace f4m_141ce65f0 {
namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
class Stream {
public:
  virtual ~Stream();
  unsigned uiTotalSize;
  long uiFlags;
  void Release() {
    long current = uiFlags, old, next;
    do {
      old = current;
      next = old - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, next, old);
    } while (current != old);
    if (!(next & 0xfffff000))
      delete this;
  }
};
enum ErrorCode { Success };
} // namespace BSResource
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      pObject->Release();
  }
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    StreamPtr;
namespace BSResource {
ErrorCode GetStream(const ID &, StreamPtr &);
}
class BSResourceNiBinaryStream {
public:
  BSResourceNiBinaryStream(const StreamPtr &, bool, bool);
  virtual ~BSResourceNiBinaryStream();
  unsigned __int64 readOffset;
  StreamPtr spStream;
  void *pBuffer;
  unsigned __int64 uiStreamPos;
  BSResource::ErrorCode eLastError;
};
namespace BSGraphics {
struct TextureHeader {
  union {
    unsigned __int64 ui64;
    struct {
      unsigned short uiHeight, uiWidth;
      unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
    };
  };
  TextureHeader() : ui64(0) {}
};
class Texture {
public:
  char resourceData[40];
  TextureHeader header;
};
class Renderer {
public:
  void SetTextureLoadLevel(unsigned);
  Texture *CreateTextureFromStream(BSResourceNiBinaryStream *, bool, bool,
                                   bool);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(Texture *, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned, unsigned);
  Texture *CreateTextureArrayEmpty(const TextureHeader &, unsigned);
  void AddTextureToArray(Texture *, Texture *, unsigned);
  void DecRef(Texture *);
  bool ReadTextureDataToAraySlice(BSResourceNiBinaryStream *, Texture *,
                                  unsigned, TextureHeader *);
  static void SetSRGB(TextureHeader &, bool);
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
struct TextureName : BSFixedString {
  TextureName() { FUN_141b41ca0(this); }
  ~TextureName() { FUN_141b41e60(this); }
};
class NiTexture {
public:
  char objectData[16];
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  StreamPtr spStream;
  BSGraphics::Texture *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
  TextureDescHeader(unsigned short);
  ~TextureDescHeader();
  BSResource::ID ID;
  unsigned char ucDataFileIndex, ucChunkCount;
  unsigned short usChunkOffset;
};
struct ChunkDesc {
  ChunkDesc();
  ~ChunkDesc();
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  unsigned short usMipFirst, usMipLast;
  unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
  H header;
  ChunkDesc chunks[4];
  TextureName name;
  NativeDesc() : TextureDescHeader(0), header() {
    usChunkOffset = sizeof(TextureDescHeader) + sizeof(H);
  }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
bool GetDesc(const BSResource::ID &, Desc &);
bool RequestLoadForArraySlice(NiTexture *, const Desc &, unsigned, unsigned,
                              volatile unsigned *);
} // namespace BSTextureStreamer
namespace BSTextureArray {
class StaticTexture : public NiTexture {
public:
  struct LoadDesc {
    BSResource::ID ID;
    unsigned uiIndex, uiPriority;
    bool bSuccess;
  };
  unsigned uiSliceCount, uiMipCount, uiLoadCount;
  volatile unsigned uiStreamLoadedCount;
  unsigned uiLooseLoadedCount, uiFailureCount;

protected:
  bool LoadSliceFromDesc(LoadDesc &arToLoad);
};
} // namespace BSTextureArray
// src: PC_PDB_2019 0x141ce65f0
bool BSTextureArray::StaticTexture::LoadSliceFromDesc(LoadDesc &arToLoad) {
  bool looseLoaded = false;
  StreamPtr spstream;
  if (BSResource::GetStream(arToLoad.ID, spstream) == BSResource::Success) {
    BSResourceNiBinaryStream stream(spstream, true, false);
    if (stream.eLastError == BSResource::Success) {
      if (!pRendererTexture) {
        DAT_1461e0900.SetTextureLoadLevel(0);
        BSGraphics::Texture *source = DAT_1461e0900.CreateTextureFromStream(
            &stream, true, m_bIsSRGB, true);
        if (source) {
          BSGraphics::Texture *array =
              uiMipCount != ~0u
                  ? DAT_1461e0900.CreateTextureArrayEmpty(source, uiSliceCount,
                                                          uiMipCount)
                  : DAT_1461e0900.CreateTextureArrayEmpty(source, uiSliceCount);
          if (array) {
            pRendererTexture = array;
            DAT_1461e0900.AddTextureToArray(source, array, arToLoad.uiIndex);
            DAT_1461e0900.DecRef(source);
            arToLoad.bSuccess = looseLoaded = true;
          }
        }
      } else if (DAT_1461e0900.ReadTextureDataToAraySlice(
                     &stream, pRendererTexture, arToLoad.uiIndex, 0))
        arToLoad.bSuccess = looseLoaded = true;
    }
  }
  if (!arToLoad.bSuccess) {
    BSTextureStreamer::Desc desc;
    if (BSTextureStreamer::GetDesc(arToLoad.ID, desc)) {
      BSGraphics::Renderer::SetSRGB(desc.header, m_bIsSRGB);
      if (!pRendererTexture) {
        BSGraphics::Texture *array =
            uiMipCount != ~0u ? DAT_1461e0900.CreateTextureArrayEmpty(
                                    desc.header, uiSliceCount, uiMipCount)
                              : DAT_1461e0900.CreateTextureArrayEmpty(
                                    desc.header, uiSliceCount);
        if (array)
          pRendererTexture = array;
      }
      if (pRendererTexture &&
          desc.header.uiHeight == pRendererTexture->header.uiHeight &&
          desc.header.uiWidth == pRendererTexture->header.uiWidth &&
          desc.header.uiFormat == pRendererTexture->header.uiFormat &&
          desc.header.uiFlags == pRendererTexture->header.uiFlags &&
          desc.header.uiMipCount >= pRendererTexture->header.uiMipCount &&
          BSTextureStreamer::RequestLoadForArraySlice(
              this, desc, arToLoad.uiIndex, arToLoad.uiPriority,
              &uiStreamLoadedCount))
        arToLoad.bSuccess = true;
    }
  }
  return looseLoaded;
}
}   // namespace f4m_141ce65f0
