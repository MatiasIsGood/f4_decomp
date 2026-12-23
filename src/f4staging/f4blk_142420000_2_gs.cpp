// src/f4staging/f4blk_142420000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424220f0
namespace f4m_1424220f0 {
namespace Scaleform {

class File;

namespace Render {

class FileHeaderReaderImpl
{
public:
    FileHeaderReaderImpl(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize, unsigned char* buffer, unsigned char size);
    unsigned char* pHeader;
};

int FUN_142458a60(unsigned char* sig, unsigned __int64 start, unsigned __int64 num);    // png_sig_cmp

namespace PNG {

class FileReader
{
public:
    virtual bool MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const;
};

// src: PC_PDB_2019 0x1424220f0
bool FileReader::MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const
{
    unsigned char buffer[8];
    FileHeaderReaderImpl header(file, headerArg, headerArgSize, buffer, 8);
    if (!header.pHeader)
        return false;
    return FUN_142458a60(header.pHeader, 0, 8) == 0;
}

}
}
}
}   // namespace f4m_1424220f0

// @f4 0x142422cd0
namespace f4m_142422cd0 {
namespace Scaleform {
class File;

namespace Render {
class FileHeaderReaderImpl {
public:
    FileHeaderReaderImpl(File* file, unsigned char* header, size_t headerSize,
                         unsigned char* storage, unsigned char requiredSize);
    const unsigned char* pHeader;
};

template<unsigned char Size>
class FileHeaderReader : public FileHeaderReaderImpl {
    unsigned char Buffer[Size];
public:
    FileHeaderReader(File* file, unsigned char* header, size_t headerSize)
        : FileHeaderReaderImpl(file, header, headerSize, Buffer, Size) {}
};

namespace SIF {
class FileReader {
public:
    virtual bool MatchFormat(File* file, unsigned char* header, size_t headerSize) const;
};

// src: PC_PDB_2019 0x142422cd0
bool FileReader::MatchFormat(File* file, unsigned char* header, size_t headerSize) const
{
    FileHeaderReader<4> reader(file, header, headerSize);
    const unsigned char* signature = reader.pHeader;
    return signature && signature[0] == 'S' && signature[1] == 'I' &&
           signature[2] == 'F' && signature[3] == ' ';
}
}
}
}
}   // namespace f4m_142422cd0
