// src/f4staging/f4blk_141a90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a9f140
namespace f4m_141a9f140 {
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkMonitorStreamFrameInfo {
    hkStringPtr m_heading;
    uint64_t m_rest[4];
};
class hkMonitorStreamAnalyzer {
public:
    void reset();
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos;   // 00
    hkArray<char> m_data;                                       // 10
    uint64_t m_nodeIdForFrameOverview;                          // 20
};

// src: PC_PDB_2019 0x141a9f140
void hkMonitorStreamAnalyzer::reset() {
    m_data.m_size = 0;
    for (int i = 0; i < m_frameInfos.getSize(); i++)
        m_frameInfos[i].clear();
}
}   // namespace f4m_141a9f140
