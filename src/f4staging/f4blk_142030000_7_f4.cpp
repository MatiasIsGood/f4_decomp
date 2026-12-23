// src/f4staging/f4blk_142030000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142037370
namespace f4m_142037370 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

template <class T>
class hkRefPtr
{
public:
    void setAndDontIncrementRefCount(T* p)
    {
        if (m_pntr && m_pntr != p)
            m_pntr->removeReference();
        m_pntr = p;
    }
    T* m_pntr;
};

template <class T, int N, class D>
struct hkHandle { T m_value; };

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntityDebugger* m_debugger;       // 0x10
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct Polygon {};
    struct PolygonIdDiscriminant {};
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int a, hkcdPlanarEntityDebugger* dbg);
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection* planes, const int* __restrict p);

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;      // 0x18
    char pad20[0x30 - 0x20];
};

template <class Cell, class CellId, class Collection>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
    hkcdConvexCellsTree(hkcdPlanarGeometry* geom);

    hkRefPtr<Collection> m_cells;       // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;    // 0x20
};

typedef hkHandle<unsigned int, 268435455, struct hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant> PlaneHandle;

class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>
{
public:
    hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneHandle supportPlaneId);

    virtual ~hkcdConvexCellsTree2D() throw();

    PlaneHandle m_supportPlaneId;       // 0x28
};

// src: PC_PDB_2019 0x142037370
hkcdConvexCellsTree2D::hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneHandle supportPlaneId)
    : hkcdConvexCellsTree(geom), m_supportPlaneId(supportPlaneId)
{
    hkcdPlanarGeometry* g = new hkcdPlanarGeometry(0, 0, 0);
    hkcdPlanarGeometry* old = m_cells.m_pntr;
    if (old && old != g)
        old->removeReference();
    m_cells.m_pntr = g;
    g->setPlanesCollection(geom->m_planes.m_pntr, 0);
}
}   // namespace f4m_142037370

// @f4 0x142037870
namespace f4m_142037870 {
class hkcdPlanarSolid {
public:
  struct NodeIdDiscriminant;
  typedef hkHandle<unsigned, 0xffffffff, NodeIdDiscriminant> NodeId;
  struct Node {
    NodeId m_parent, m_left, m_right, m_nextFreeNodeId;
    unsigned m_planeId, m_data, m_typeAndFlags;
  };
  struct NodeStorage {
    char state[16];
    hkArray<Node> m_storage;
  };
  char base[0x18];
  NodeStorage *m_nodes;
  void *m_planes;
  NodeId m_rootNodeId;
  Node &node(unsigned id) { return m_nodes->m_storage[id]; }
  Node &node(NodeId id) { return node(id.value()); }
};
class hkcdPlanarGeometryPolygonCollection {
public:
  struct PolygonIdDiscriminant;
  typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
};
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
class hkcdPlanarGeometry {
public:
  hkcdPlanarGeometryPredicates::Orientation classify(PolygonId, PlaneId) const;
  void split(PolygonId, PlaneId, PolygonId &, PolygonId &);
};
class hkcdConvexCellsTree2D {
public:
  char entity[24];
  hkcdPlanarGeometry *m_mesh;
  PolygonId createBoundaryCell();
  void buildFromSolid(hkcdPlanarSolid *solid);
};
// src: PC_PDB_2019 0x142037870
void hkcdConvexCellsTree2D::buildFromSolid(hkcdPlanarSolid *solid) {
  {
    PolygonId boundaryCellId = createBoundaryCell();
    solid->node(solid->m_rootNodeId).m_data = boundaryCellId.valueUnchecked();
  }
  hkArray<hkcdPlanarSolid::NodeId> nodeStack;
  hkcdPlanarSolid::NodeId root = solid->m_rootNodeId;
  nodeStack.pushBack(root);
  while (nodeStack.getSize()) {
    hkcdPlanarSolid::Node &node = solid->node(nodeStack[0]);
    nodeStack.removeAt(0);
    PolygonId cell(node.m_data);
    if (node.m_typeAndFlags == 0) {
      PolygonId inCell(0), outCell(0);
      if (cell.valueUnchecked()) {
        PlaneId plane(node.m_planeId);
        switch (m_mesh->classify(cell, plane)) {
        case hkcdPlanarGeometryPredicates::ON_PLANE:
          inCell = outCell = PolygonId(0);
          break;
        case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
          inCell = PolygonId(0);
          outCell = cell;
          break;
        case hkcdPlanarGeometryPredicates::BEHIND:
          inCell = cell;
          outCell = PolygonId(0);
          break;
        default:
          m_mesh->split(cell, plane, inCell, outCell);
          break;
        }
      }
      solid->node(node.m_left).m_data = inCell.valueUnchecked();
      nodeStack.pushBack(node.m_left);
      solid->node(node.m_right).m_data = outCell.valueUnchecked();
      nodeStack.pushBack(node.m_right);
    }
  }
}
}   // namespace f4m_142037870

// @f4 0x142037d60
namespace f4m_142037d60 {
class hkIstream {
public:
    hkBool isOk() const;
    int read(void* buffer, int size);
};

class hkImage : public hkReferencedObject {
public:
    enum DataType { TYPE_UINT8 };
    enum UsageType { USAGE_COLOR_R, USAGE_COLOR_G, USAGE_COLOR_B, USAGE_COLOR_A };
    struct ChannelInfo {
        unsigned m_offset, m_pitch;
        unsigned short m_elementStride;
        hkEnum<DataType, unsigned char> m_dataType;
        hkEnum<UsageType, unsigned char> m_usage;
        __forceinline void set(int offset, int pitch, int stride, DataType type, UsageType usage) {
            m_offset = offset;
            m_pitch = pitch;
            m_elementStride = static_cast<unsigned short>(stride);
            m_dataType = type;
            m_usage = usage;
        }
    };
    struct Descriptor {
        unsigned m_imageWidth, m_imageHeight;
        hkArray<ChannelInfo> m_channelInfos;
        Descriptor();
        int getNumBitsPerPixel() const;
    };
    static hkImage* createImage(const Descriptor&);
    virtual void getDescriptor(Descriptor&) const = 0;
    virtual void* accessData() = 0;
};

namespace hkTgaDecoderImpl {
// @f4-second-body 0x142038260
void flipY(unsigned char*& data, hkImage::Descriptor& textureInfo) {
    if (data) {
        int pitch = (textureInfo.getNumBitsPerPixel() / 8) * textureInfo.m_imageWidth;
        hkArray<unsigned char> buffer(pitch);
        unsigned height = textureInfo.m_imageHeight;
        unsigned char* top = data;
        int halfHeight = height / 2;
        unsigned char* bottom = data + (height - 2) * pitch;
        for (int i = 0; i < halfHeight; ++i) {
            hkString::memCpy(buffer.begin(), bottom, pitch);
            hkString::memCpy(bottom, top, pitch);
            hkString::memCpy(top, buffer.begin(), pitch);
            bottom -= pitch;
            top += pitch;
        }
    }
}
}

struct TgaHeader {
    unsigned char idLength, colorMapType, imageType;
    unsigned char colorMapSpec[5];
    unsigned short xOrigin, yOrigin, width, height;
    unsigned char pixelDepth, descriptor;
};
class hkTgaImageDecoder {
public:
    static hkImage* load(hkIstream& stream);
};

// src: PC_PDB_2019 0x142037d60
hkImage* hkTgaImageDecoder::load(hkIstream& stream) {
    if (!stream.isOk()) return 0;
    TgaHeader header;
    stream.read(&header, sizeof(header));
    if (header.colorMapType || (header.imageType != 2 && header.imageType != 10)) return 0;
    if (header.idLength) {
        char imageId[256];
        stream.read(imageId, header.idLength);
    }

    hkImage::Descriptor descriptor;
    descriptor.m_imageWidth = header.width;
    descriptor.m_imageHeight = header.height;
    bool hasAlpha = header.pixelDepth == 32;
    int stride = header.pixelDepth / 8;
    int pitch = stride * descriptor.m_imageWidth;
    descriptor.m_channelInfos.expandOne().set(0, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_R);
    descriptor.m_channelInfos.expandOne().set(1, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_G);
    descriptor.m_channelInfos.expandOne().set(2, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_B);
    if (hasAlpha) descriptor.m_channelInfos.expandOne().set(3, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_A);

    hkImage* image = hkImage::createImage(descriptor);
    unsigned char* data = static_cast<unsigned char*>(image->accessData());
    int offset = 0;
    unsigned char bgr[3];
    for (unsigned row = 0; row < descriptor.m_imageHeight; ++row) {
        for (unsigned column = 0; column < descriptor.m_imageWidth;) {
            if (header.imageType == 10) {
                unsigned char packet;
                stream.read(&packet, 1);
                unsigned short count = (packet & 127) + 1;
                if (packet & 128) {
                    stream.read(bgr, 3);
                    unsigned char alpha = 0;
                    if (hasAlpha) stream.read(&alpha, 1);
                    while (count--) {
                        data[offset++] = bgr[2];
                        data[offset++] = bgr[1];
                        data[offset++] = bgr[0];
                        if (hasAlpha) data[offset++] = alpha;
                        ++column;
                    }
                } else {
                    while (count--) {
                        stream.read(bgr, 3);
                        data[offset++] = bgr[2];
                        data[offset++] = bgr[1];
                        data[offset++] = bgr[0];
                        if (hasAlpha) {
                            unsigned char alpha;
                            stream.read(&alpha, 1);
                            data[offset++] = alpha;
                        }
                        ++column;
                    }
                }
            } else {
                stream.read(bgr, 3);
                data[offset++] = bgr[2];
                data[offset++] = bgr[1];
                data[offset++] = bgr[0];
                if (hasAlpha) {
                    unsigned char alpha;
                    stream.read(&alpha, 1);
                    data[offset++] = alpha;
                }
                ++column;
            }
        }
    }
    if (header.descriptor & 32) hkTgaDecoderImpl::flipY(data, descriptor);
    return image;
}
}   // namespace f4m_142037d60
