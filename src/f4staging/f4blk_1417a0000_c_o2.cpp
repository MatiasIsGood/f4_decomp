// src/f4staging/f4blk_1417a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ac6d0
namespace f4m_1417ac6d0 {
// src: PC_PDB_2019 0x1417ac6d0
// hknpMxContactSolver, virtual function slot 14 (RTTI): forwards the two
// solver constants to the shared setup helper.

class hknpMxContactSolverSetup
{
public:
    static void initConstants(float a, float b);
};

extern "C" void FUN_1417ac6d0(void* self, float a, float b)
{
    hknpMxContactSolverSetup::initConstants(a, b);
}
}   // namespace f4m_1417ac6d0

// @f4 0x1417ac6f0
namespace f4m_1417ac6f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacInjector
{
    uint8_t unknown000[0x800];
    uint32_t unknown800;
    uint8_t unknown804[0x4];
    uint32_t unknown808;
};

struct hknpMxContactSolver;

void FUN_1417ac6f0(hknpMxContactSolver* object, hknpCsContactJacInjector* injector)
{
    injector->unknown800 = injector->unknown808 + 1;
}
}   // namespace f4m_1417ac6f0

// @f4 0x1417ac710
namespace f4m_1417ac710 {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    int m800; // +0x800
};


void FUN_1417ac710(void* apArg1, Object* apArg2)
{
    apArg2->m800 = 0;
}
}   // namespace f4m_1417ac710

// @f4 0x1417ac730
namespace f4m_1417ac730 {
extern const uint8_t DAT_145b06c90[];

class hknpSimulationThreadContext;

class hkBlockStreamBase {
public:
    class Range {
    public:
        __declspec(align(16)) uint8_t m_header[0x0c];
        int m_numElements;
        Range* m_next;
        uint8_t m_rest[0x38];

        bool isEmpty() const { return m_numElements == 0; }
    };

    class Reader {
    public:
        void setToRange(const Range* range);

        uint8_t m_state[0x08];
        const uint8_t* m_current;
        uint8_t m_rest[0x10];
    };

    class Writer {
    public:
        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= 0xfe0) {
                return m_currentBlock + 0x20 + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:

        uint8_t m_block[0x08];
        uint8_t* m_currentBlock;
        int m_currentByteLocation;
        int m_numElements;
    };
};

class hknpCsContactJacRange : public hkBlockStreamBase::Range {
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    uint8_t m_solveStateInfo[8];
};

class hknpCsContactJacGrid {
public:
    hknpCsContactJacRange* m_entries;
};

class hknpContactConstraintSolver {
public:
    virtual ~hknpContactConstraintSolver() {}
};

class hknpMxContactSolver : public hknpContactConstraintSolver {
public:
    virtual void moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                     const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                     hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                     hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid);
};

// src: PC_PDB_2019 0x1417ac730
void hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                              const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                              hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                              hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (int i = 0; i < crossGridJacobianRanges.getSize(); i++) {
        const hknpCsContactJacRange* range = crossGridJacobianRanges[i];
        if (range->isEmpty()) {
            continue;
        }

        hkBlockStreamBase::Reader jacReader;
        jacReader.setToRange(range);

        const uint8_t* jac = jacReader.m_current;
        int linkA = jac[0x18];
        int linkB = jac[0x19];

        hknpCsContactJacWriter* jacWriter = fixedWriter;
        hknpCsContactJacGrid* jacGrid = fixedGrid;
        int linkIdx;
        if (linkA == 0xff) {
            linkIdx = linkB;
        } else if (linkB == 0xff) {
            linkIdx = linkA;
        } else {
            jacWriter = movingWriter;
            jacGrid = movingGrid;
            linkIdx = DAT_145b06c90[((linkB + 1) & 0xff) * 17 + ((linkA + 1) & 0xff)];
        }

        if (range->isEmpty()) {
            continue;
        }

        hknpCsContactJacRange& entry = jacGrid->m_entries[linkIdx];
        if (entry.isEmpty()) {
            entry = *range;
        } else {
            hknpCsContactJacRange* dst = static_cast<hknpCsContactJacRange*>(jacWriter->reserve(0x50));
            *dst = *range;
            if (entry.isEmpty()) {
                entry = *dst;
            } else {
                dst->m_next = entry.m_next;
                entry.m_next = dst;
            }
            jacWriter->m_currentByteLocation += 0x50;
            jacWriter->m_numElements++;
        }
    }
}
}   // namespace f4m_1417ac730

// @f4 0x1417acc20
namespace f4m_1417acc20 {
class hkBlockStreamAllocator;

// src: Havok 2014.1.0 SDK
namespace hkBlockStreamBase
{
    class Block;
    struct Stream
    {
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;

        void batchReserveAndAdvance(int numReservations, int numBytesPerReservation);
    };

    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            unsigned short startByteLocation = static_cast<unsigned short>(writer->m_currentByteLocation);
            unsigned short startBlockNumElements = static_cast<unsigned short>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };

    struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };
}

// src: PC_PDB_2019 0x1417acc20
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
};

class hknpCsContactJacRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempRange;
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};

class hknpMxContactSolver
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange,
                                          hknpCsUint8Writer** writers);
};

void FUN_1417b0100(hknpCsContactJacRange*, hknpCsUint8Writer*);

// src: PC_PDB_2019 0x1417acc20
hknpCsJacRange* hknpMxContactSolver::allocateTemps(
    hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    hknpCsUint8Writer* writer = writers[0];
    const unsigned char solverId = jacRange->m_solverId;
    hknpCsContactJacRange* range = static_cast<hknpCsContactJacRange*>(jacRange);
    auto allocator = &FUN_1417b0100;
    do
    {
        if (allocator)
        {
            range->m_tempRange.setStartPoint(writer);

            writer->batchReserveAndAdvance(range->m_numElements, 16);
            range->m_tempRange.setEndPoint(writer);
        }
        range = static_cast<hknpCsContactJacRange*>(range->m_next);
    } while (range && range->m_solverId == solverId);
    return range;
}

}   // namespace f4m_1417acc20
