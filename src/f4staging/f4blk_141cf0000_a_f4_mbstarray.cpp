// src/f4staging/f4blk_141cf0000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141cfa070
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cfa070 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cfa070 (function name)
// src: PDB 1.10.155 (class, member and parameter names, the class constants, layouts)

template <class T>
class NiPointer;
class NiAVObject;
class NiParticles;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (the constructor and its parameter, the virtual destructor); a private stand-in until include/
// has it
class NiNode
{
public:
    NiNode(unsigned int uiNumChildren);
    virtual ~NiNode();

private:
    uint8_t unknown008[0x138];
};

// src: PDB 1.10.155 (members, constants, the constructor and the virtual destructor); a private stand-in until
// include/ has it
class BSMasterParticleSystem : public NiNode
{
public:
    static const unsigned short MAX_ACTIVE_EMITTER_COUNT_DEFAULT = 20;
    static const unsigned int INVALID_INDEX = 0xFFFFFFFF;

    BSMasterParticleSystem();
    virtual ~BSMasterParticleSystem();

private:
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> lEmitterObjList;
    BSTArray<NiParticles*, BSTArrayHeapAllocator> ChildParticles;
    unsigned int uiIndex;
    float fMasterPSysTime;
    unsigned short usActiveEmitterObjCount;
    unsigned short usMaxEmitterObj;
    unsigned short usMaxParticlesPerFrame;
    bool bDestroyWhenNotInUse;
};

// A master particle system with no children, empty emitter and particle lists, no index yet, its clock at zero and
// the default emitter limit.
BSMasterParticleSystem::BSMasterParticleSystem()
    : NiNode(0),
      uiIndex(INVALID_INDEX),
      fMasterPSysTime(0.0f),
      usActiveEmitterObjCount(0),
      usMaxEmitterObj(MAX_ACTIVE_EMITTER_COUNT_DEFAULT),
      usMaxParticlesPerFrame(0),
      bDestroyWhenNotInUse(false)
{
}
}   // namespace f4m_141cfa070
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
