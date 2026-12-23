// src/f4staging/f4blk_140660000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x14066b550
namespace f4m_14066b550 {
// src: PC_PDB_2019 0x14066b550

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace std {
// The game's std::string (VC2012 layout: 16-byte small buffer, size, capacity); its storage is freed through the
// engine's MemoryManager.
template <class E> struct char_traits;
template <class T> class allocator;
template <class E, class Tr, class A>
class basic_string {
public:
    basic_string(const E* apText)
    {
        uiCapacity = 15;
        uiSize = 0;
        kBuffer.cBuf[0] = 0;
        assign(apText, strlen(apText));
    }
    ~basic_string()
    {
        if (uiCapacity >= 16) {
            E* pData = kBuffer.pPtr;
            MemoryManager::Instance().Deallocate(pData, false);
        }
    }
    basic_string& assign(const E* apText, uint64_t auiCount);

    union {
        E cBuf[16];
        E* pPtr;
    } kBuffer;
    uint64_t uiSize;
    uint64_t uiCapacity;
};
typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

namespace BSResource {
class Stream;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

namespace BSFaceGenDB {
namespace TRI {
class TriData;

struct DBTraits {
    struct ArgsType {
        BSFixedString WrinkleMapPath;
        uint32_t uiBaseVertexCount;
        bool bHair;
        bool bOverrideBaseVertexCount;
        bool bHasWrinkleData;
    };

    static void Create(BSTSmartPointer<BSResource::Stream>& arspStream, const char* apNameText, const ArgsType& arArgs,
                       BSTSmartPointer<TriData>& arspTriData);
};
}

// BSFaceGenDB::`anonymous namespace'::CreateTRIData
TRI::TriData* FUN_140672f10(BSTSmartPointer<BSResource::Stream>& arspStream, const char* apNameText,
                            const std::string& arVersion, const TRI::DBTraits::ArgsType& arArgs);
}

void BSFaceGenDB::TRI::DBTraits::Create(BSTSmartPointer<BSResource::Stream>& arspStream, const char* apNameText,
                                        const ArgsType& arArgs, BSTSmartPointer<TriData>& arspTriData)
{
    MemoryContextScope Context(0x4f);
    arspTriData = FUN_140672f10(arspStream, apNameText, std::string("FRTRI003"), arArgs);
}
}   // namespace f4m_14066b550
