// src/f4staging/f4blk_142260000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142267300
namespace f4m_142267300 {
extern "C" {
extern const uint8_t DAT_142edf4a0[16];
}

struct PathData_142267300 {
    const uint8_t* data;
    const uint8_t& ValueAt(size_t idx) const { return data[idx]; }
};

struct PathDataDecoder_142267300 {
    const PathData_142267300* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = DAT_142edf4a0[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded path edge into integer coordinates.
    // src: PC_PDB_2019 0x142267300
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder_142267300::ReadEdge(uint32_t idx, int32_t* edge) const {
    uint8_t buf[16];
    uint32_t nb = ReadRawEdge(idx, buf);
    switch (buf[0] & 0xf) {
    case 0:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 1:
        edge[0] = 0;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12) | (static_cast<int8_t>(buf[3]) << 20);
        break;
    case 2:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (static_cast<int8_t>(buf[1]) << 4);
        break;
    case 3:
        edge[0] = 1;
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (static_cast<int8_t>(buf[2]) << 12) | (static_cast<int8_t>(buf[3]) << 20);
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
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (buf[2] << 12) | (buf[3] << 20) | (static_cast<int8_t>(buf[4] << 6) << 22);
        edge[2] = (buf[4] >> 2) | (buf[5] << 6) | (buf[6] << 14) | (static_cast<int8_t>(buf[7]) << 22);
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
        edge[1] = (buf[0] >> 4) | (buf[1] << 4) | (buf[2] << 12) | (buf[3] << 20) | (static_cast<int8_t>(buf[4] << 5) << 23);
        edge[2] = (buf[4] >> 3) | (buf[5] << 5) | (buf[6] << 13) | (buf[7] << 21) | (static_cast<int8_t>(buf[8] << 6) << 23);
        edge[3] = (buf[8] >> 2) | (buf[9] << 6) | (buf[10] << 14) | (buf[11] << 22) | (static_cast<int8_t>(buf[12] << 7) << 23);
        edge[4] = (buf[12] >> 1) | (buf[13] << 7) | (buf[14] << 15) | (static_cast<int8_t>(buf[15]) << 23);
        break;
    case 15:
        edge[0] = 4;
        break;
    }
    return nb;
}
}   // namespace f4m_142267300
