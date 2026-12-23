// src/f4staging/f4blk_141b70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141b75ac0
namespace f4m_141b75ac0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    const char* pData;
};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

namespace Archive2 {
class Index {
public:
    struct EntryHeader {
        ID kNameID;
        uint8_t ucFlags;
        uint8_t ucPad0D;
        uint16_t usChunkCount;

        EntryHeader& operator=(const EntryHeader& arRhs) {
            kNameID.uiDir = arRhs.kNameID.uiDir;
            uint64_t fileID = arRhs.kNameID.uiFile | (static_cast<uint64_t>(arRhs.kNameID.uiExt) << 32);
            kNameID.uiFile = static_cast<uint32_t>(fileID);
            kNameID.uiExt = static_cast<uint32_t>(fileID >> 32);
            ucFlags = arRhs.ucFlags;
            ucPad0D = arRhs.ucPad0D;
            usChunkCount = arRhs.usChunkCount;
            return *this;
        }
    };

    struct StringBuffer {
        uint64_t uiData;
        BSFixedString kName;
    };

    struct BinaryBuffer {
        uint64_t uiData0;
        uint64_t uiData1;
    };

    class Entry : public EntryHeader {
    public:
        const Entry& operator=(const Entry& arRhs);

        char Buffer[16];
        BSFixedString StringName;
    };
};

// src: PC_PDB_2019 0x141b75ac0
const Index::Entry& Index::Entry::operator=(const Index::Entry& arRhs) {
    if (usChunkCount == 0) {
        if (arRhs.usChunkCount == 0) {
            *reinterpret_cast<StringBuffer*>(Buffer) = *reinterpret_cast<const StringBuffer*>(arRhs.Buffer);
        } else {
            reinterpret_cast<StringBuffer*>(Buffer)->~StringBuffer();
            new (Buffer) BinaryBuffer(*reinterpret_cast<const BinaryBuffer*>(arRhs.Buffer));
        }
    } else {
        if (arRhs.usChunkCount != 0) {
            *reinterpret_cast<BinaryBuffer*>(Buffer) = *reinterpret_cast<const BinaryBuffer*>(arRhs.Buffer);
        } else {
            new (Buffer) StringBuffer(*reinterpret_cast<const StringBuffer*>(arRhs.Buffer));
        }
    }

    StringName = arRhs.StringName;
    EntryHeader::operator=(arRhs);
    return *this;
}

} // namespace Archive2
} // namespace BSResource
}   // namespace f4m_141b75ac0
