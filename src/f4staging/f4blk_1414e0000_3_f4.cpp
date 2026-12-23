// src/f4staging/f4blk_1414e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414e34a0
namespace f4m_1414e34a0 {
namespace hknpSparseCompactMapUtil
{
    struct Entry
    {
        unsigned int m_key;
        unsigned int m_value;
    };
}

extern "C" void FUN_1417c24d0(hknpSparseCompactMapUtil::Entry* entries, int numEntries);

template <typename T>
class hknpSparseCompactMap
{
public:
    void buildMap(int keyBits, int primaryKeyBits, int valueBits,
                  hknpSparseCompactMapUtil::Entry* entries, int numEntries);

private:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PC_PDB_2019 0x1414e34a0
template <>
void hknpSparseCompactMap<unsigned short>::buildMap(
    int keyBits, int primaryKeyBits, int valueBits,
    hknpSparseCompactMapUtil::Entry* entries, int numEntries)
{
    const int secondaryKeyBits = keyBits - primaryKeyBits;
    const size_t storageBits = 8 * sizeof(unsigned short);
    if (secondaryKeyBits + valueBits > static_cast<int>(storageBits))
    {
        hkStringBuf errorMsg;
        errorMsg.printf("SparseCompactMap cannot hold all the bits required, keyBits(%i)-primaryKeyBits(%i)+valueBits(%i) must be less than %i",
                        keyBits, primaryKeyBits, valueBits, storageBits);
        char assertBuf[512];  // Backing buffer for the error stream.
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << errorMsg.cString();
        if (hkError::messageError(0xaf0ee222, assertBuf,
                                  "E:\\Projects\\Institute\\Havok\\Source\\Physics/Physics/Collide/Shape/Composite/hknpSparseCompactMap.inl",
                                  30))
        {
            __debugbreak();
        }
    }

    m_sencondaryKeyBits = secondaryKeyBits;
    m_secondaryKeyMask = (1u << secondaryKeyBits) - 1;
    const unsigned int numPrimaryKeys = 1u << primaryKeyBits;

    m_primaryKeyToIndex.clear();
    m_primaryKeyToIndex.reserve(numPrimaryKeys + 1);
    m_valueAndSecondaryKeys.clear();
    m_valueAndSecondaryKeys.reserve(numEntries);

    FUN_1417c24d0(entries, numEntries);

    unsigned short index = 0;
    m_primaryKeyToIndex.pushBackUnchecked(index);
    for (unsigned int primaryKey = 0; primaryKey < numPrimaryKeys; primaryKey++)
    {
        if (index < numEntries)
        {
            do  // Q14: Keep the loop bounds check at the back edge.
            {
                if ((entries[index].m_key >> m_sencondaryKeyBits) > primaryKey)
                    break;
                const unsigned short secondaryKey = static_cast<unsigned short>(entries[index].m_key);
                const unsigned short value = static_cast<unsigned short>(entries[index].m_value);
                m_valueAndSecondaryKeys.pushBackUnchecked(static_cast<unsigned short>(
                    (static_cast<unsigned int>(value) << m_sencondaryKeyBits) | (secondaryKey & m_secondaryKeyMask)));
                ++index;
            } while (index < numEntries);
            m_primaryKeyToIndex.pushBackUnchecked(index);
        }
        else  // Q14: Keep the exhausted-entry append on a separate path.
        {
            m_primaryKeyToIndex.pushBackUnchecked(index);
        }
    }
}
}   // namespace f4m_1414e34a0
