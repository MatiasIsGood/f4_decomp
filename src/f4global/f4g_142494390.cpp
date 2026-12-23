#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 (ScrapHeap::Deallocate)
class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSPathingRequest;

// src: PC_PDB_2019 (ISmoothingRayValidator, IPathingNodeGenerator: made on the scrap heap, destroyed through their
// virtual destructors)
class ISmoothingRayValidator
{
public:
    virtual ~ISmoothingRayValidator();
};

class IPathingNodeGenerator
{
public:
    virtual ~IPathingNodeGenerator();
};

// src: PC_PDB_2019 (GenerateNodeForArcParameters, 20 bytes)
struct GenerateNodeForArcParameters
{
    float fValue[5];
};

// src: PC_PDB_2019 (ITrianglePathSplitter)
class ITrianglePathSplitter
{
public:
    virtual ~ITrianglePathSplitter() {}
};

// src: PC_PDB_2019 (TrianglePathWaterAndLedgeSplitter, 104 bytes)
struct TrianglePathWaterAndLedgeSplitter : public ITrianglePathSplitter
{
    virtual ~TrianglePathWaterAndLedgeSplitter();

    const BSPathingRequest& rRequest;                                     // 0x08
    float fActorRadius;                                                   // 0x10
    GenerateNodeForArcParameters ArcParameters;                           // 0x14
    BSScrapArray<ISmoothingRayValidator*> ScrapAllocatedValidators;       // 0x28
    BSScrapArray<IPathingNodeGenerator*> ScrapAllocatedGenerators;        // 0x48
};

// Destroys the validators and generators the splitter made on the scrap heap, generators first.
// src: PC_PDB_2019 0x142494390
TrianglePathWaterAndLedgeSplitter::~TrianglePathWaterAndLedgeSplitter()
{
    for (uint32_t i = 0; i < ScrapAllocatedGenerators.QSize(); ++i)
    {
        ScrapAllocatedGenerators[i]->~IPathingNodeGenerator();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(ScrapAllocatedGenerators[i]);
    }
    for (uint32_t i = 0; i < ScrapAllocatedValidators.QSize(); ++i)
    {
        ScrapAllocatedValidators[i]->~ISmoothingRayValidator();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(ScrapAllocatedValidators[i]);
    }
}
