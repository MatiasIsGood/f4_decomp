// src/f4staging/f4blk_1416b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1416b9290
namespace f4m_1416b9290 {
// src: PC_PDB_2019 0x1416b9290

namespace hkBlockStreamBase {
    class Stream {
    public:
        uint64_t unk00;
        int32_t m_numTotalElements;
    };

    class Block;

    class Writer {
    public:
        void batchReserveAndAdvance(int32_t numElements, int32_t elementSize);

        Stream* m_blockStream;
        Block* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNum;
        uint64_t unk18;
        uint64_t unk20;
    };

    class Range {
    public:
        void setEndPoint(const Writer* __restrict writer);
        void setStartPoint(const Writer* __restrict writer) {
            Block* blk = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockIdx = static_cast<uint16_t>(writer->m_currentBlockNum);
            int32_t num = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNum);
            m_startBlock = blk;
            m_startByteLocation = byteLoc;
            m_startBlockIndex = blockIdx;
            m_numElements = num;
        }

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockIndex;
        int32_t m_numElements;
    };

    class LinkedRange : public Range {
    public:
        LinkedRange* m_next;
        uint64_t unk18;
    };
}

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    uint8_t m_solverId;
    uint8_t pad21;
    uint16_t pad22;
    uint32_t pad24;
    uint64_t pad28;
};

class hknpCsContactJacRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempRange;
    int32_t m_numTempBytes;
    int32_t m_maxElemSize;
};

namespace StreamContactSolver {
    inline void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer) {
        int32_t elemSize = jacRange->m_maxElemSize * 4 + 4;
        int32_t totalSize = jacRange->m_numTempBytes + writer->m_currentByteLocation;
        int32_t extra = 0;
        int32_t numBlocks = totalSize / 4064;
        while (numBlocks > 0) {
            totalSize += numBlocks * (elemSize - 4064);
            extra += numBlocks * elemSize;
            numBlocks = totalSize / 4064;
        }
        jacRange->m_tempRange.setStartPoint(writer);
        writer->batchReserveAndAdvance((jacRange->m_numTempBytes + extra) / 4, 4);
        jacRange->m_tempRange.setEndPoint(writer);
    }
}

class hknpStreamContactSolverBase {
public:
    virtual ~hknpStreamContactSolverBase();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);

    uint64_t unk08;
};

class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpStreamContactSolver::allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers) {
    hknpCsUint8Writer* writer = writers[0];
    uint8_t solverId = jacRange->m_solverId;
    do {
        if (&StreamContactSolver::allocateTemps) {
            StreamContactSolver::allocateTemps(static_cast<hknpCsContactJacRange*>(jacRange), writer);
        }
        jacRange = static_cast<hknpCsJacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}
}   // namespace f4m_1416b9290
