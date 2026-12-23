// src/f4staging/f4blk_1411e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1411ee140
namespace f4m_1411ee140 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace CombatMathUtilities { class GenericShape; }
class CombatPathingSearchArea;
class MemoryManager;

// src: PC_PDB_2019 (class CombatPathingRequest, 360 bytes)
class CombatPathingRequest {
public:
    void AddPreferredSearchArea(CombatMathUtilities::GenericShape const& arShape, unsigned short ausSearchAreaID, bool abAddUnique);
    unsigned char pad0[0x158];
    CombatPathingSearchArea* spSearchArea; // +0x158
};

// src: PC_PDB_2019 (symbol map): MemoryManager::Allocate, MemoryManager::UpdateInitState
class MemoryManager {
public:
    void* Allocate(uint64_t size, unsigned int alignment, bool clear);
    friend void CombatPathingRequest::AddPreferredSearchArea(CombatMathUtilities::GenericShape const&, unsigned short, bool);
    friend class CombatPathingSearchArea;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 (class GenericShape, 160 bytes)
namespace CombatMathUtilities {
class GenericShape {
public:
    unsigned short usID;      // +0x00
    unsigned char pad0[1];    // +0x02
    unsigned char ucFlags;    // +0x03
    unsigned char pad1[156];  // +0x04
};
class ShapeCollection;
} // namespace CombatMathUtilities

// src: RTTI (vftable of BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> >)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t count;          // +0x00, high bit marks inline storage
    uint32_t reserved;       // +0x04
    union {
        void* data;          // +0x08
        uint8_t inlineData[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    unsigned int Add(const T& item);

    T& operator[](uint32_t index) {
        void* buffer = ((count & 0x80000000u) != 0) ? static_cast<void*>(inlineData) : data;
        return reinterpret_cast<T*>(buffer)[index];
    }
};

// src: PC_PDB_2019 (symbol map): ShapeCollection::RemoveShapes
namespace CombatMathUtilities {
class ShapeCollection : public BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> > {
public:
    void RemoveShapes(unsigned short id);
};
} // namespace CombatMathUtilities

// src: PC_PDB_2019 (class CombatPathingSearchArea, vftable ??_7CombatPathingSearchArea@@6B@)
class CombatPathingSearchArea {
public:
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
    }
    CombatPathingSearchArea();
    virtual void Unk00();
    virtual void Release();
    volatile long refCount;   // +0x08
    CombatMathUtilities::ShapeCollection shapes; // +0x10
    unsigned char padTail[8];
};

// src: PC_PDB_2019 0x1411ee140
void CombatPathingRequest::AddPreferredSearchArea(CombatMathUtilities::GenericShape const& arShape, unsigned short ausSearchAreaID, bool abAddUnique)
{
    CombatPathingSearchArea* area = spSearchArea;
    if (!area) {
        CombatPathingSearchArea* created = new CombatPathingSearchArea();
        CombatPathingSearchArea* previous = spSearchArea;
        if (previous != created) {
            if (created)
                _InterlockedIncrement(&created->refCount);
            spSearchArea = created;
            if (previous) {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release();
            }
        }
    } else if (abAddUnique) {
        area->shapes.RemoveShapes(ausSearchAreaID);
    }

    CombatPathingSearchArea* current = spSearchArea;
    unsigned int index = current->shapes.Add(arShape);
    current->shapes[index].usID = ausSearchAreaID;
    current->shapes[index].ucFlags |= 0x80;
}
}   // namespace f4m_1411ee140

// @f4 0x1411eef20
namespace f4m_1411eef20 {
// Shared declarations of the combat pathing unit.  src: PC_PDB_2019 0x1411eef20 (callee signatures)
class BGSLoadGameBuffer;

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
};

class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

private:
    BGSLoadGameBuffer* m_pLoadGameBuffer;
};

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiCount);
};

class CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

struct BSPathingLocation
{
    void Read(BSPathingStreamRead& arStream);

    uint32_t m_data[12];
    uint32_t m_field30;
    uint32_t m_field34;
    uint32_t m_field38;
    uint32_t m_field3C;
};

class ElementArray64
{
public:
    bool Resize(uint32_t auiCount);
    BSPathingLocation& operator[](uint32_t auiIndex) { return m_pData[auiIndex]; }

private:
    BSPathingLocation* m_pData;
    uint32_t m_uiSize;
    uint32_t m_uiCapacity;
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t m_unknown008[0x160];
    ElementArray64 m_locations;    // 0x168
    uint8_t m_unknown178[0x20];    // 0x178
    uint32_t m_field198;           // 0x198
};

// src: PC_PDB_2019 0x1411eef20
void CombatPathingRequestMultiGoal::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);

    PathingStreamLoadGame stream(apLoadGameBuffer);

    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    m_locations.Resize(count);

    for (uint32_t i = 0; i < count; ++i)
    {
        BSPathingLocation& location = m_locations[i];
        location.Read(stream);
        apLoadGameBuffer->LoadDataEndian(&location.m_field30, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&location.m_field38, 4, 4);
    }

    apLoadGameBuffer->LoadDataEndian(&m_field198, 4, 4);
}
}   // namespace f4m_1411eef20
