// src/f4staging/f4blk_141bb0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bb5fa0
namespace f4m_141bb5fa0 {
// Creates a copy of a triangle shape: a fresh BSTriShape, built under the thread's memory context for geometry, then
// filled from this one.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations made while it lives under one memory context.  src: reasoned name
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class NiCloningProcess;

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }

    virtual ~NiRefObject();

    uint32_t refCount;  // 08
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
};

// src: PC_PDB_2019 (class name)
class BSGeometry : public NiObject {
public:
    // src: PC_PDB_2019 0x141bb0bc0
    BSGeometry();

    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint8_t type;  // 158
};

// src: PC_PDB_2019 (class name)
class BSTriShape : public BSGeometry {
public:
    // src: PC_PDB_2019 0x141bb6640
    BSTriShape() : numTriangles(0), numVertices(0) { type = 3; }

    virtual NiObject* CreateClone(NiCloningProcess& cloning);

    // src: PC_PDB_2019 0x141bb6090
    void CopyMembers(BSTriShape* clone, NiCloningProcess& cloning);

    uint32_t numTriangles;  // 160
    uint16_t numVertices;   // 164
    uint64_t unk168;        // 168
};

// src: PC_PDB_2019 0x141bb5fa0
NiObject* BSTriShape::CreateClone(NiCloningProcess& cloning)
{
    MemoryContextScope context(0x3B);
    BSTriShape* clone = new BSTriShape;
    CopyMembers(clone, cloning);
    return clone;
}
}   // namespace f4m_141bb5fa0
