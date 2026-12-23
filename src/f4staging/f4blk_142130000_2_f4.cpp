// src/f4staging/f4blk_142130000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142132ca0
namespace f4m_142132ca0 {
extern const char DAT_142ebaec0[];
extern const char DAT_142c4bb83[];

namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                DAT_146577eb0->Free(this);
            }
        }
    };

    String();
    ~String() {
        GetData()->Release();
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t HeapTypeBits;
};

namespace GFx {

enum TagType {
    Tag_End = 0
};

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class Resource {
public:
    void Release();
};

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    uint32_t Id;
};

class ResourceHandle {
public:
    ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }

    int HType;
    Resource* pResource;
};

template <class Derived>
class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream> {
public:
    uint8_t pad00[0x29];
    uint8_t UnusedBits;
    uint8_t pad2a[0x22];
    uint32_t Pos;
    uint32_t DataSize;
    uint8_t pad54[0x0c];
    uint8_t* pBuffer;

    void Align() {
        UnusedBits = 0;
    }

    uint16_t ReadU16() {
        Align();
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        uint16_t val = static_cast<uint16_t>(pBuffer[Pos] | (static_cast<uint16_t>(pBuffer[Pos + 1]) << 8));
        Pos += 2;
        return val;
    }

    bool ReadStringWithLength(String* pstr);

private:
    bool PopulateBuffer(int size);
};

class LoadProcess {
public:
    uint8_t pad00[0x50];
    Stream ProcessStream;
    uint8_t padB8[0x418 - 0x50 - sizeof(Stream)];
    Stream* pAltStream;

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessStream;
    }
};

ResourceHandle FUN_142135d60(
    LoadProcess* p,
    const ResourceId& rid,
    const char* pimageFileName,
    const char* pexportName,
    uint16_t bitmapFormat,
    uint16_t targetWidth,
    uint16_t targetHeight);

// src: PC_PDB_2019 0x142132ca0
void GFx_DefineExternalGradientImageLoader(LoadProcess* p, const TagInfo& tagInfo) {
    Stream* in = p->GetStream();
    uint32_t bitmapResourceId = static_cast<uint32_t>(in->ReadU16()) | 0x50000;
    uint16_t bitmapFormat = in->ReadU16();
    uint16_t gradientSize = in->ReadU16();

    String imageFileName;
    in->ReadStringWithLength(&imageFileName);

    in->LogParse(DAT_142ebaec0, tagInfo.TagType, bitmapResourceId, bitmapFormat, imageFileName.ToCStr(), gradientSize);

    FUN_142135d60(p, ResourceId(bitmapResourceId), imageFileName.ToCStr(), DAT_142c4bb83, bitmapFormat, 0, 0);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142132ca0

// @f4 0x142132e90
namespace f4m_142132e90 {
namespace Scaleform {
class MemoryHeap {
public:
  virtual ~MemoryHeap();
  virtual void op1();
  virtual void op2();
  virtual void op3();
  virtual void op4();
  virtual void op5();
  virtual void op6();
  virtual void op7();
  virtual void op8();
  virtual void op9();
  virtual void *Alloc(size_t, const void *);
};
class RefCountNTSImpl {
public:
  virtual ~RefCountNTSImpl();
  int RefCount;
  RefCountNTSImpl() : RefCount(1) {}
  void Release() const;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *DAT_146577eb0;
extern const void *DAT_142eba310[];
namespace Scaleform {
namespace GFx {
class Stream {
public:
  char streamState[41];
  unsigned char UnusedBits;
  char fileState[34];
  unsigned Pos, DataSize;
  char positionState[12];
  unsigned char *pBuffer;

private:
  bool PopulateBuffer(int);

public:
  unsigned short ReadU16() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 2)
      PopulateBuffer(2);
    unsigned short v =
        static_cast<unsigned short>((pBuffer[Pos + 1] << 8) | pBuffer[Pos]);
    Pos += 2;
    return v;
  }
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &r) : Id(r.Id) {}
};
class Resource {
public:
  void Release();
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ~ResourceHandle() {
    if (!HType && pResource)
      pResource->Release();
  }
};
class ResourceData {
public:
  struct DataInterface {
    virtual ~DataInterface();
    virtual void AddRef(void *);
    virtual void Release(void *);
  };
  DataInterface *pInterface;
  void *Data;
  ~ResourceData() {
    if (pInterface)
      pInterface->Release(Data);
  }
};
struct SubImageResourceBase {
  const void **table;
  int RefCount;
  SubImageResourceBase() : RefCount(1) {}
};
struct SubImageResourceType : SubImageResourceBase {
  SubImageResourceType() { table = DAT_142eba310; }
};
struct SubImageResourceInfo : SubImageResourceType {
  ResourceId ImageId;
  void *Image;
  struct RectangleData {
    unsigned x1, y1, x2, y2;
  };
  struct Rectangle : RectangleData {
    Rectangle() {
      x1 = 0;
      y1 = 0;
      x2 = 0;
      y2 = 0;
    }
    Rectangle(unsigned a, unsigned b, unsigned c, unsigned d) {
      x1 = a;
      y1 = b;
      x2 = c;
      y2 = d;
    }
    Rectangle &operator=(const Rectangle &r) {
      x1 = r.x1;
      y1 = r.y1;
      x2 = r.x2;
      y2 = r.y2;
      return *this;
    }
  } Rect;
  SubImageResourceInfo() : ImageId(0x40000), Image(0) {}
};
class SubImageResourceCreator {
public:
  static ResourceData CreateSubImageResourceData(SubImageResourceInfo *);
};
class LoadProcess {
public:
  char loadState[80];
  Stream Str;
  char loadData[0x418 - 80 - sizeof(Stream)];
  Stream *pAltStream;
  Stream &stream() { return pAltStream ? *pAltStream : Str; }
  ResourceHandle AddDataResource(ResourceId, const ResourceData &);
};
struct SubImageOwner {
  SubImageResourceInfo *info;
  ~SubImageOwner() {
    if (info)
      reinterpret_cast<RefCountNTSImpl *>(info)->Release();
  }
};
struct TagInfo;
// src: PC_PDB_2019 0x142132e90
void GFx_DefineSubImageLoader(LoadProcess *p, const TagInfo &info) {
  unsigned id = p->stream().ReadU16();
  unsigned base = p->stream().ReadU16();
  unsigned short x1 = p->stream().ReadU16(), y1 = p->stream().ReadU16(),
                 x2 = p->stream().ReadU16(), y2 = p->stream().ReadU16();
  SubImageOwner owner = {new (DAT_146577eb0->Alloc(sizeof(SubImageResourceInfo),
                                                   0)) SubImageResourceInfo};
  SubImageResourceInfo *sub = owner.info;
  sub->ImageId.Id = base | 0x90000;
  sub->Rect = SubImageResourceInfo::Rectangle(x1, y1, x2, y2);
  ResourceData rdata = SubImageResourceCreator::CreateSubImageResourceData(sub);
  p->AddDataResource(ResourceId(id), rdata);
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142132e90
