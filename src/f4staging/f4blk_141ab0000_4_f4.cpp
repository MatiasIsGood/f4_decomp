// src/f4staging/f4blk_141ab0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab4ba0
namespace f4m_141ab4ba0 {
class hkxVertexDescription {
public:
  enum DataType { None, Uint8, Uint16, Uint32, Float };
  struct ElementDecl {
    unsigned m_byteOffset;
    unsigned short m_type, m_usage;
    unsigned m_byteStride;
    unsigned char m_numElements;
    hkStringPtr m_channelID;
    ElementDecl()
        : m_byteOffset(0), m_type(None), m_usage(0), m_byteStride(0),
          m_channelID("") {}
  };
  hkArray<ElementDecl> m_decls;
  bool operator==(const hkxVertexDescription &) const;
};
class hkxVertexBuffer : public hkReferencedObject {
public:
  struct VertexData {
    hkArray<float> m_vectorData, m_floatData;
    hkArray<unsigned> m_uint32Data;
    hkArray<unsigned short> m_uint16Data;
    hkArray<unsigned char> m_uint8Data;
    unsigned m_numVerts, m_vectorStride, m_floatStride, m_uint32Stride,
        m_uint16Stride, m_uint8Stride;
    void clear();
  } m_data;
  hkxVertexDescription m_desc;
  void setNumVertices(int, const hkxVertexDescription &);
};
// src: PC_PDB_2019 0x141ab4ba0
void hkxVertexBuffer::setNumVertices(int n,
                                     const hkxVertexDescription &format) {
  if (unsigned(n) == m_data.m_numVerts && format == m_desc)
    return;
  m_desc.m_decls.clear();
  m_data.clear();
  for (int i = 0; i < format.m_decls.getSize(); ++i) {
    const hkxVertexDescription::ElementDecl &from = format.m_decls[i];
    hkxVertexDescription::ElementDecl &to = m_desc.m_decls.expandOne();
    to.m_type = from.m_type;
    to.m_usage = from.m_usage;
    to.m_numElements = from.m_numElements;
    to.m_channelID = from.m_channelID;
    switch (from.m_type) {
    case hkxVertexDescription::Uint8:
      to.m_byteOffset = m_data.m_uint8Stride;
      m_data.m_uint8Stride += from.m_numElements * 1;
      break;
    case hkxVertexDescription::Uint16:
      to.m_byteOffset = m_data.m_uint16Stride;
      m_data.m_uint16Stride += from.m_numElements * 2;
      break;
    case hkxVertexDescription::Uint32:
      to.m_byteOffset = m_data.m_uint32Stride;
      m_data.m_uint32Stride += from.m_numElements * 4;
      break;
    case hkxVertexDescription::Float:
      if (from.m_numElements == 3 || from.m_numElements == 4) {
        to.m_byteOffset = m_data.m_vectorStride;
        m_data.m_vectorStride += 16;
      } else if (from.m_numElements < 3) {
        to.m_byteOffset = m_data.m_floatStride;
        m_data.m_floatStride += from.m_numElements * 4;
      }
      break;
    }
  }
  for (int i = 0; i < m_desc.m_decls.getSize(); ++i) {
    hkxVertexDescription::ElementDecl &to = m_desc.m_decls[i];
    const hkxVertexDescription::ElementDecl &from = format.m_decls[i];
    switch (to.m_type) {
    case hkxVertexDescription::Uint8:
      to.m_byteStride = m_data.m_uint8Stride;
      break;
    case hkxVertexDescription::Uint16:
      to.m_byteStride = m_data.m_uint16Stride;
      break;
    case hkxVertexDescription::Uint32:
      to.m_byteStride = m_data.m_uint32Stride;
      break;
    case hkxVertexDescription::Float:
      if (from.m_numElements == 3 || from.m_numElements == 4)
        to.m_byteStride = m_data.m_vectorStride;
      else if (from.m_numElements < 3)
        to.m_byteStride = m_data.m_floatStride;
      break;
    }
  }
  m_data.m_numVerts = n;
  m_data.m_uint8Data.setSize(m_data.m_uint8Stride * n / 1);
  m_data.m_uint16Data.setSize(m_data.m_uint16Stride * n / 2);
  m_data.m_uint32Data.setSize(m_data.m_uint32Stride * n / 4);
  m_data.m_floatData.setSize(m_data.m_floatStride * n / 4);
  m_data.m_vectorData.setSize(m_data.m_vectorStride * n / 4);
}
}   // namespace f4m_141ab4ba0
