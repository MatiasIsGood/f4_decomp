// src/f4staging/f4blk_142300000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14230efa0
namespace f4m_14230efa0 {
extern "C" {
extern const uint8_t DAT_142ee9a08[16];
}

struct PathData_14230efa0 {
    uint64_t pad[4];
    uint8_t** pages;
    const uint8_t& ValueAt(size_t idx) const { return pages[idx >> 12][idx & 0xfff]; }
};

struct PathDataDecoder_14230efa0 {
    const PathData_14230efa0* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = DAT_142ee9a08[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded GFx path edge into integer coordinates.
    // src: PC_PDB_2019 0x14230efa0
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder_14230efa0::ReadEdge(uint32_t idx, int32_t* edge) const {
    uint8_t buf[16];
    uint32_t nb = ReadRawEdge(idx, buf);
    switch (buf[0] & 0xf) {
    case 0:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 1:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12);
        break;
    case 2:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 3:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12);
        break;
    case 4:
        edge[0] = 2;
        edge[1] = ((buf[0] >> 2) | (static_cast<int8_t>(buf[1] << 6))) >> 2;
        edge[2] = static_cast<int8_t>(buf[1]) >> 2;
        break;
    case 5:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 2) << 2);
        edge[2] = (buf[1] >> 6) | (static_cast<int8_t>(buf[2]) << 2);
        break;
    case 6:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 6) << 6);
        edge[2] = (buf[2] >> 2) | (static_cast<int8_t>(buf[3]) << 6);
        break;
    case 7:
        edge[0] = 2;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 2) << 10);
        edge[2] = (buf[2] >> 6) | (buf[3] << 2) | (static_cast<int8_t>(buf[4]) << 10);
        break;
    case 8:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 1) | (static_cast<int8_t>(buf[1] << 7))) >> 3;
        edge[2] = static_cast<int8_t>(buf[1] << 2) >> 3;
        edge[3] = ((buf[1] >> 3) | (static_cast<int8_t>(buf[2] << 5))) >> 3;
        edge[4] = static_cast<int8_t>(buf[2]) >> 3;
        break;
    case 9:
        edge[0] = 3;
        edge[1] = ((buf[0] >> 3) | (static_cast<int8_t>(buf[1] << 5))) >> 1;
        edge[2] = ((buf[1] >> 2) | (static_cast<int8_t>(buf[2] << 6))) >> 1;
        edge[3] = ((buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 7))) >> 1;
        edge[4] = static_cast<int8_t>(buf[3]) >> 1;
        break;
    case 10:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 3) << 1);
        edge[2] = (buf[1] >> 5) | (static_cast<int8_t>(buf[2] << 2) << 1);
        edge[3] = (buf[2] >> 6) | (static_cast<int8_t>(buf[3] << 1) << 1);
        edge[4] = (buf[3] >> 7) | (static_cast<int8_t>(buf[4]) << 1);
        break;
    case 11:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1] << 1) << 3);
        edge[2] = (buf[1] >> 7) | (buf[2] << 1) | (static_cast<int8_t>(buf[3] << 6) << 3);
        edge[3] = (buf[3] >> 2) | (static_cast<int8_t>(buf[4] << 3) << 3);
        edge[4] = (buf[4] >> 5) | (static_cast<int8_t>(buf[5]) << 3);
        break;
    case 12:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 7) << 5);
        edge[2] = (buf[2] >> 1) | (static_cast<int8_t>(buf[3] << 2) << 5);
        edge[3] = (buf[3] >> 6) | (buf[4] << 2) | (static_cast<int8_t>(buf[5] << 5) << 5);
        edge[4] = (buf[5] >> 3) | (static_cast<int8_t>(buf[6]) << 5);
        break;
    case 13:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 5) << 7);
        edge[2] = (buf[2] >> 3) | (buf[3] << 5) | (static_cast<int8_t>(buf[4] << 6) << 7);
        edge[3] = (buf[4] >> 2) | (buf[5] << 6) | (static_cast<int8_t>(buf[6] << 7) << 7);
        edge[4] = (buf[6] >> 1) | (static_cast<int8_t>(buf[7]) << 7);
        break;
    case 14:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 3) << 9);
        edge[2] = (buf[2] >> 5) | (buf[3] << 3) | (static_cast<int8_t>(buf[4] << 2) << 9);
        edge[3] = (buf[4] >> 6) | (buf[5] << 2) | (static_cast<int8_t>(buf[6] << 1) << 9);
        edge[4] = (buf[6] >> 7) | (buf[7] << 1) | (static_cast<int8_t>(buf[8]) << 9);
        break;
    case 15:
        edge[0] = 3;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2] << 1) << 11);
        edge[2] = (buf[2] >> 7) | (buf[3] << 1) | (buf[4] << 9) | (static_cast<int8_t>(buf[5] << 6) << 11);
        edge[3] = (buf[5] >> 2) | (buf[6] << 6) | (static_cast<int8_t>(buf[7] << 3) << 11);
        edge[4] = (buf[7] >> 5) | (buf[8] << 3) | (static_cast<int8_t>(buf[9]) << 11);
        break;
    }
    return nb;
}
}   // namespace f4m_14230efa0
