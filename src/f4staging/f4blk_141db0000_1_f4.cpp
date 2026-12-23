// src/f4staging/f4blk_141db0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141db1870
namespace f4m_141db1870 {
template<typename WordArray>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int numBits) : m_words(getNumWordsFor(numBits)), m_numBits(numBits) {}

    static __forceinline int getNumWordsFor(int numBits) { return (numBits + 31) >> 5; }
    __forceinline int getNumWords() const { return getNumWordsFor(m_numBits); }

    WordArray m_words;
    int m_numBits;
};

template<typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits) : m_storage(numBits) {}

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:
    __forceinline hkBitField(const hkBitField& other)
        : hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
    {
        const int numWords = m_storage.getNumWords();
        m_storage.m_words.setSize(numWords);
        hkString::memCpy4(m_storage.m_words.begin(), other.m_storage.m_words.begin(),
            hkMath::min2(numWords, other.m_storage.m_words.getSize()));
    }
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        TransformTracker(const TransformTracker& other);

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

// src: PC_PDB_2019 0x141db1870
hclTransformSetUsage::TransformTracker::TransformTracker(const TransformTracker& other)
    : m_read(other.m_read), m_readBeforeWrite(other.m_readBeforeWrite), m_written(other.m_written)
{
}
}   // namespace f4m_141db1870
