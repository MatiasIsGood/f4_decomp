// src/f4staging/f4blk_1417e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e4020
namespace f4m_1417e4020 {
// src: PC_PDB_2019 0x1417e4020

class hkStreamReader;

// Reads primitive values from a stream.
class hkIArchive : public hkReferencedObject
{
public:
    virtual ~hkIArchive();

    hkStreamReader* m_streamReader;
};

namespace
{
    class Reader
    {
    public:
        ~Reader();

        void* m_layout;
        hkIArchive m_archive;
        void* m_stringStart;
        int m_stringCount;
        int m_version;
        void* m_reserved30;
        hkArray<char*> m_strings;
        hkArray<char*> m_allocations;
        int m_numPreallocated;
        hkArray<void*> m_classes;
        hkMap<hkUint64, hkUint64> m_remap;
    };

    Reader::~Reader()
    {
        for (int i = m_numPreallocated; i < m_allocations.getSize(); ++i)
        {
            hkDeallocate(m_allocations[i]);
        }
    }
}
}   // namespace f4m_1417e4020

// @f4 0x1417e4740
namespace f4m_1417e4740 {
class hkIArchive
{
public:
    virtual ~hkIArchive();
};
struct hkDataArrayImpl;

class hkDataArray
{
public:
    hkDataArrayImpl* m_impl;
};

namespace {

class IntReader
{
public:
    IntReader(hkIArchive* pArchive, int iSize)
        : m_iSize(iSize), m_pArchive(pArchive)
    {
        m_aBuffer.reserveExactly(iSize);
        m_aBuffer.clear();
        m_pCur = m_aBuffer.begin();
        m_pEnd = m_aBuffer.begin();
    }

    int m_iSize;
    hkIArchive* m_pArchive;
    hkUint8* m_pCur;
    hkUint8* m_pEnd;
    hkArray<hkUint8, hkContainerTempAllocator> m_aBuffer;
};

}

// `anonymous namespace'::IntReader::readArray, src: PC_PDB_2019 0x1417e5ca0
void FUN_1417e5ca0(IntReader* pReader, hkDataArray& arr);

namespace {

class Reader
{
public:
    void _readArrayInts(hkDataArray& arr, int size);

    void* m_pUnknown00;   // meaning unknown
    hkIArchive m_archive;
};

// src: PC_PDB_2019 0x1417e4740
void Reader::_readArrayInts(hkDataArray& arr, int size)
{
    if (size > 0)
    {
        IntReader reader(&m_archive, size);
        FUN_1417e5ca0(&reader, arr);
    }
}

}
}   // namespace f4m_1417e4740
