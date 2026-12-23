// src/f4staging/f4blk_141500000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141504540
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141504540 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkStreamReader : public hkReferencedObject {
public:
    virtual int read(void*,int)=0;
    virtual hkBool isOk()const=0;
    virtual int skip(int);
    virtual int peek(void*,int);
};
namespace {
class PeekStreamReader : public hkStreamReader {
    hkStreamReader* m_underlyingStream;
    hkArray<char,hkContainerTempAllocator> m_peekBuffer;
    int m_curPos;
    void expandPeekBuffer(int nbytes);
};
// src: PC_PDB_2019 0x141504540
void PeekStreamReader::expandPeekBuffer(int nbytes) {
    const int newSize=hkMath::max2(m_peekBuffer.getSize()+nbytes+1,static_cast<int>(m_peekBuffer.getSize()*1.5));
    m_peekBuffer.setSize(newSize);
    const int available=m_underlyingStream->peek(m_peekBuffer.begin(),m_peekBuffer.getSize());
    m_peekBuffer.setSize(available);
}
}

}   // namespace f4m_141504540
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
