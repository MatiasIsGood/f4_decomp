// src/f4staging/f4blk_1417e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e0110
namespace f4m_1417e0110 {
void FUN_1416550c0(void* dst, int c, int n);

struct hkPackfileSectionHeader
{
    hkPackfileSectionHeader()
    {
        FUN_1416550c0(this, 0, 8);
    }

    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];
};

int FUN_1417e1430(const hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>& a);

class hkPackfileWriter
{
public:
    struct Options;
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    hkArray<const char*> m_knownSections;
};

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    struct SaveContext
    {
        const hkPackfileWriter::Options& m_options;
        hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sectionHeaders;
    };

    void fillSectionTags(SaveContext& context);
};

// src: PC_PDB_2019 0x1417e0110
void hkBinaryPackfileWriter::fillSectionTags(hkBinaryPackfileWriter::SaveContext& context)
{
    hkArray<hkPackfileSectionHeader>& headers = context.m_sectionHeaders;
    headers.setSize(m_knownSections.getSize());
    int numBytes = FUN_1417e1430(headers);
    FUN_1416550c0(headers.begin(), -1, numBytes);
    for (int i = 0; i < m_knownSections.getSize(); ++i)
    {
        hkString::strNcpy(headers[i].m_sectionTag, *(m_knownSections.begin() + i), 19);
    }
}
}   // namespace f4m_1417e0110
