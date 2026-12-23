// src/f4staging/f4blk_141860000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14186ec10
namespace f4m_14186ec10 {
// src: PC_PDB_2019 0x14186ec10 (hkcdSimdTreeUtils::BufferedQuery::~BufferedQuery, Havok/Geometry/Internal/DataStructures/SimdTree/hkcdSimdTreeOutOfLine.cpp)
// Checks both lane stacks' overflow guards, then hands the pairs still buffered to the collector.

// src: Havok (hkOstream)
class hkOstream
{
public:
    virtual ~hkOstream();

    hkOstream& operator<<(const char* str);

    int m_memSizeAndRefCount;   // 08 hkReferencedObject
    void* m_writer;             // 10 hkRefPtr<hkStreamWriter>
};

// src: Havok (hkErrStream)
class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

// src: Havok (hkError)
class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

namespace hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdSimdTree::PairCollector)
    struct PairCollector
    {
        virtual ~PairCollector();
        virtual void addPairs(const unsigned int* pairsA, const unsigned int* pairsB, int numPairs);
    };
}

namespace hkcdSimdTreeUtils
{
    // src: PC_PDB_2019 (hkcdSimdTreeUtils::BufferedQuery)
    struct BufferedQuery
    {
        enum { STACK_GUARD = 0xcf213844 };

        ~BufferedQuery();

        unsigned int m_lanes[2][256];               // 000
        hkcdSimdTree::PairCollector* m_collector;   // 800
        int m_size;                                 // 808
    };

    BufferedQuery::~BufferedQuery()
    {
        if (!(m_lanes[0][255] == STACK_GUARD))
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Stack overflow";
            if (hkError::messageError(0xca3f6c0f, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", 83))
                __debugbreak();
        }
        if (!(m_lanes[1][255] == STACK_GUARD))
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Stack overflow";
            if (hkError::messageError(0xca3f6c0f, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", 84))
                __debugbreak();
        }
        if (m_size > 0)
        {
            m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
            m_size = 0;
        }
    }
}
}   // namespace f4m_14186ec10
