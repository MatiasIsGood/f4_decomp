// src/f4staging/f4blk_1426a0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1426a5af0
namespace f4m_1426a5af0 {
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
template <unsigned Capacity> class FixedString {
  char *m_data;
  char *m_end, *m_capacityEnd;
  size_t m_length;
  char m_buffer[Capacity];

public:
  void releaseDynamicStorage() {
    if (m_data) {
      DAT_1465a34c0(m_data);
      m_data = 0;
      m_end = 0;
      m_capacityEnd = 0;
    }
  }
};

class UgcReleaseNote;
extern void FUN_1426aa150(UgcReleaseNote *, const UgcReleaseNote &);
extern UgcReleaseNote &FUN_14263e880(UgcReleaseNote *, const UgcReleaseNote &);
class UgcReleaseNote {
  FixedString<10> m_id;
  int m_version;
  FixedString<32> m_versionName;
  FixedString<512> m_description;
  int m_platform;
  FixedString<33> m_published, m_updated;

public:
  UgcReleaseNote(const UgcReleaseNote &other) { FUN_1426aa150(this, other); }
  UgcReleaseNote &operator=(const UgcReleaseNote &other) {
    return FUN_14263e880(this, other);
  }
  ~UgcReleaseNote() {
    m_updated.releaseDynamicStorage();
    m_published.releaseDynamicStorage();
    m_description.releaseDynamicStorage();
    m_versionName.releaseDynamicStorage();
    m_id.releaseDynamicStorage();
  }
};
} // namespace bnet
// src: PDB 1.10.155
template void std::_Rotate(bnet::UgcReleaseNote *, bnet::UgcReleaseNote *,
                           bnet::UgcReleaseNote *, __int64 *,
                           bnet::UgcReleaseNote *);
}   // namespace f4m_1426a5af0
