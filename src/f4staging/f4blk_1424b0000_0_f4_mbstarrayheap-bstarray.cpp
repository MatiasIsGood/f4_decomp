// src/f4staging/f4blk_1424b0000_0_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424b0570
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424b0570 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's constructor and destructor, which the game's code
// calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b0570 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method, parameter and local names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


class ScrapHeap;

// src: PDB 1.10.155 (members, the constructor, QBuffer and Deallocate); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    void* QBuffer() { return pBuffer; }
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (member, the constructor and comparison)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructor, dereference and increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, Clear, QEmpty,
// begin, end and operator[] with their parameters); the inline members with their bodies as the template defines them;
// an empty array gives null iterators, as the game's own copies of begin and end do (0x1400149a0, 0x1400149c0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare, with the body of its copy 0x140014810
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members; GetHeight, SetHeight, GetTraversalFlags, SetTraversalFlags, GetObjectCount and
// SetObjectCount with their parameters, with the bodies of the game's own copies 0x140799920, 0x1424c1830, 0x140784f50,
// 0x1424c1960, 0x1424bfe30, 0x1424c1850: the object count is bits 13 to 15 of the triangle flags, at most 7); a private
// stand-in until include/ has it
struct BSNavmeshTriangle
{
    float GetHeight() const { return fHeight; }
    void SetHeight(const float afHeight) { fHeight = afHeight; }

    unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ucTraversalFlags = aucTraversalFlags; }

    unsigned short GetObjectCount() const { return (TriangleFlags >> 13) & 7; }

    void SetObjectCount(unsigned short aiCount)
    {
        if (aiCount > 7)
            aiCount = 7;
        TriangleFlags &= ~0xE000;
        TriangleFlags |= aiCount << 13;
    }

    uint8_t unknown000[0xC];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
    uint8_t unknown015[0x3];
};

// src: PDB 1.10.155 (the virtual destructor in slot 0, the triangle array, GetPrecutIDsForTriangle, AddPrecut and
// CloneTriangleSettings with their parameters; the size, 0x208); a private stand-in until include/ has it
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    void GetPrecutIDsForTriangle(const unsigned short aTriangleIndex, BSScrapArray<unsigned int>& arOUTPrecutIDsA) const;
    void AddPrecut(const unsigned int aPrecutID, const unsigned short aTriangleIndex);
    void CloneTriangleSettings(const unsigned short aSourceTriIndex, const unsigned short aDestTriIndex);

private:
    uint8_t unknown008[0x20];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t unknown040[0x1C8];
};

// Gives the destination triangle the source triangle's height, traversal flags, object count and precuts; of the
// destination's own flags only bit 11 is kept (a literal: the PDB names no triangle flags).
void BSNavmesh::CloneTriangleSettings(const unsigned short aSourceTriIndex, const unsigned short aDestTriIndex)
{
    const BSNavmeshTriangle& source = Triangles[aSourceTriIndex];
    BSNavmeshTriangle& dest = Triangles[aDestTriIndex];
    dest.TriangleFlags &= 0x800;

    const unsigned short objectCount = source.GetObjectCount();
    const unsigned char traversalFlags = source.GetTraversalFlags();
    const float height = source.GetHeight();

    BSScrapArray<unsigned int> precutIDsA;
    GetPrecutIDsForTriangle(aSourceTriIndex, precutIDsA);

    dest.SetTraversalFlags(traversalFlags);
    dest.SetHeight(height);
    dest.SetObjectCount(objectCount);

    for (unsigned int precutID : precutIDsA)
        AddPrecut(precutID, aDestTriIndex);
}
}   // namespace f4m_1424b0570
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
