// src/f4staging/f4blk_142470000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142471fb0
namespace f4m_142471fb0 {
extern const unsigned char DAT_142eead34[4];
namespace Scaleform {
namespace Render {
struct TessMesh {
  unsigned fields[8];
};
struct TessVertex {
  float x, y;
  unsigned index;
  unsigned short styles[2], flags, mesh;
};
struct MeshVertex {
  short x, y;
  unsigned color;
  unsigned char factor, weight;
};
class TessBase {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();

  virtual unsigned GetMeshTriangleCount(unsigned) const;
  virtual void GetMesh(unsigned, TessMesh *);
  virtual unsigned GetVertices(TessMesh *, TessVertex *, unsigned);
  virtual void GetTrianglesI16(unsigned, unsigned short *, unsigned, unsigned);
};
class VertexOutput {
public:
  virtual ~VertexOutput();
  virtual void BeginOutput();
  virtual void EndOutput();
  virtual void SetVertices(unsigned, unsigned, const void *, unsigned);
  virtual void SetIndices(unsigned, unsigned, const unsigned short *, unsigned);
};
class TextMeshProvider {
public:
  struct VertexCountType {
    unsigned vertices, triangles;
  };
  void setMeshData(TessBase *, VertexOutput *, const unsigned long *,
                   VertexCountType &);
};
// src: PC_PDB_2019 0x142471fb0
void TextMeshProvider::setMeshData(TessBase *tess, VertexOutput *verOut,
                                   const unsigned long *colors,
                                   VertexCountType &verCount) {
  TessMesh mesh;
  TessVertex vertices[64];
  MeshVertex output[64];
  unsigned short indices[64 * 3];
  tess->GetMesh(0, &mesh);
  unsigned count;
  while ((count = tess->GetVertices(&mesh, vertices, 64)) != 0) {
    for (unsigned i = 0; i < count; ++i) {
      const TessVertex &v = vertices[i];
      MeshVertex &out = output[i];
      out.x = (short)floorf(v.x < 0 ? v.x - 0.5f : v.x + 0.5f);
      out.y = (short)floorf(v.y < 0 ? v.y - 0.5f : v.y + 0.5f);
      if (v.flags & 16)
        out.color = ((colors[v.styles[0] - 1] | colors[v.styles[1] - 1]) >> 1) &
                    0x7f7f7f7f;
      else
        out.color = colors[v.styles[(v.flags >> 5) & 1] - 1];
      out.factor = DAT_142eead34[v.flags & 3];
      out.weight = DAT_142eead34[(v.flags >> 2) & 3];
    }
    verOut->SetVertices(0, verCount.vertices, output, count);
    verCount.vertices += count;
  }
  unsigned i = 0;
  unsigned total = tess->GetMeshTriangleCount(0);
  while (i < total) {
    unsigned n = 64;
    if (i + n > total)
      n = total - i;
    if (!n)
      break;
    tess->GetTrianglesI16(0, indices, i, n);
    verOut->SetIndices(0, verCount.triangles * 3, indices, n * 3);
    verCount.triangles += n;
    i += n;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142471fb0
