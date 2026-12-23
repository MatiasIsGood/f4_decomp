// src/f4staging/f4blk_142010000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420101a0
namespace f4m_1420101a0 {
extern const char DAT_142c4bb84[], DAT_142eac9b0[], DAT_142eac9f0[],
    DAT_142eaca40[];
extern int FUN_1416ddfb0(int, const char *, const char *, int);
struct hclBufferLayout {
  enum VectorConversion { Vector4, Vector3, PackedVector, Short3, Half3 };
  struct BufferElement {
    hkEnum<VectorConversion, unsigned char> m_vectorConversion;
    unsigned char m_vectorSize, m_slotId, m_slotStart;
  };
  struct Slot {
    unsigned char m_flags, m_stride;
  };
  BufferElement m_elementsLayout[4];
  Slot m_slots[4];
  void checkLayoutValidity();
};
// src: PC_PDB_2019 0x1420101a0
void hclBufferLayout::checkLayoutValidity() {
  for (int i = 0; i < 4; ++i) {
    const BufferElement &e = m_elementsLayout[i];
    unsigned char slot = e.m_slotId;
    if (e.m_slotStart + m_elementsLayout[i].m_vectorSize >
        m_slots[slot].m_stride) {
      char buffer[512];
      hkErrStream stream(buffer, sizeof buffer);
      stream << "Component " << i << " goes over the stride size of slot "
             << int(slot) << DAT_142c4bb84;
      FUN_1416ddfb0(0xabba7aaa, buffer, "Buffer\\hclBufferLayout.cpp", 40);
    }
    int expected = 0;
    VectorConversion conversion = e.m_vectorConversion;
    switch (conversion) {
    case 0:
      expected = 16;
      break;
    case 1:
      expected = 12;
      break;
    case 2:
      expected = 4;
      break;
    case 3:
      expected = 6;
      break;
    case 4:
      expected = 6;
      break;
    }
    if (e.m_vectorConversion < 20) {
      if (e.m_vectorSize != expected) {
        char buffer[512];
        hkErrStream stream(buffer, sizeof buffer);
        stream << "Component " << i << DAT_142eac9b0;
        FUN_1416ddfb0(0xabba7aab, buffer, "Buffer\\hclBufferLayout.cpp", 74);
      }
    } else if (e.m_vectorConversion == 250) {
      if (e.m_vectorSize) {
        char buffer[512];
        hkErrStream stream(buffer, sizeof buffer);
        stream << "Component " << i << DAT_142eac9f0;
        FUN_1416ddfb0(0xabba7aac, buffer, "Buffer\\hclBufferLayout.cpp", 82);
      }
    } else {
      char buffer[512];
      hkErrStream stream(buffer, sizeof buffer);
      char size = static_cast<char>(e.m_vectorSize);
      stream << "Component " << i << "'s vector size = " << size
             << DAT_142eaca40;
      FUN_1416ddfb0(0xabba7aad, buffer, "Buffer\\hclBufferLayout.cpp", 87);
    }
  }
  for (int i = 0; i < 4; ++i) {
    for (int j = i + 1; j < 4; ++j) {
      const BufferElement &a = m_elementsLayout[i], &b = m_elementsLayout[j];
      if (a.m_slotId == b.m_slotId) {
        hkBool overlap = true;
        if (a.m_slotStart >= b.m_slotStart + b.m_vectorSize)
          overlap = false;
        if (b.m_slotStart >= a.m_slotStart + a.m_vectorSize)
          overlap = false;
        if (overlap) {
          char buffer[512];
          hkErrStream stream(buffer, sizeof buffer);
          stream << "Component " << i << " and " << j << " overlap in slot "
                 << int(a.m_slotId) << DAT_142c4bb84;
          FUN_1416ddfb0(0xabba7aae, buffer, "Buffer\\hclBufferLayout.cpp", 107);
        }
      }
    }
  }
}
}   // namespace f4m_1420101a0
