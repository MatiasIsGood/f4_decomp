// src/f4staging/f4blk_1419d0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419d0360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419d0360 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkDebugDisplayHandler::displayLocalSpacePose (0x1419d0360, 596 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?displayLocalSpacePose@hkDebugDisplayHandler@@QEAAXHPEBFPEBVhkQsTransformf@@AEBV2@IHH@Z
// signature:  public: void __cdecl hkDebugDisplayHandler::displayLocalSpacePose(int,short const *,class hkQsTransformf const *,class hkQsTransformf const &,unsigned int,int,int)
// params:     int numTransforms, short const * parentIndices, hkQsTransformf const * localSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141506f20 hkLifoAllocator::allocateFromNewSlab
// callee:     0x1419cff30 hkDebugDisplayHandler::displayModelSpacePose
// callee:     0x141507190 hkLifoAllocator::slowBlockFree
//   note:     hkLifoAllocator::allocateFromNewSlab is a member of the shared hkLifoAllocator: protected: void * __cdecl hkLifoAllocator::allocateFromNewSlab(int)
//   note:     hkLifoAllocator::slowBlockFree is a member of the shared hkLifoAllocator: protected: void __cdecl hkLifoAllocator::slowBlockFree(void *,int)
// lines:      13 statement groups from the dev PDB line table (1.10.155 rva 0x19d0350, relocations only)
//   +0x00..+0x1e hkdebugdisplayhandler.cpp:201  9 ins
//   +0x1f..+0x24 hkdebugdisplayhandler.cpp:203  1 ins
//   +0x25..+0x2d hkdebugdisplayhandler.cpp:201  3 ins
//   +0x2e..+0x68 hkdebugdisplayhandler.cpp:203  18 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?allocateFromNewSlab@hkLifoAllocator@@IEAAPEAXH@Z
//   +0x69..+0x8f hkdebugdisplayhandler.cpp:205  9 ins
//   +0x90..+0x94 hkdebugdisplayhandler.cpp:207  1 ins
//   +0x95..+0xa9 hkdebugdisplayhandler.cpp:209  7 ins
//   +0xaa..+0xb2 hkdebugdisplayhandler.cpp:210  2 ins
//   +0xb3..+0xb9 hkdebugdisplayhandler.cpp:205  2 ins
//   +0xba..+0x1a5 hkdebugdisplayhandler.cpp:210  67 ins
//   +0x1a6..+0x1b3 hkdebugdisplayhandler.cpp:205  3 ins
//   +0x1b4..+0x1f2 hkdebugdisplayhandler.cpp:214  13 ins  calls ?displayModelSpacePose@hkDebugDisplayHandler@@QEAAXHPEBFPEBV
//   +0x1f3..+0x253 hkdebugdisplayhandler.cpp:215  25 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?slowBlockFree@hkLifoAllocator@@IEAAXPEAXH@Z
//   statement order: 201 203 201 203 205 207 209 210 205 210 205 214 215
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkDebugDisplayHandler.obj  (module hkDebugDisplayHandler.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Visualize/hkDebugDisplayHandler.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/visualize/hkdebugdisplayhandler.h:45
// types:      1 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDebugDisplayHandler;
// Havok/common/visualize/hkdebugdisplayhandler.h:45  (size 0x8)
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();   // the vptr at 0 (declared only)
    void displayLocalSpacePose(int numTransforms, short const * parentIndices, hkQsTransformf const * localSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag);   // the target
    void displayModelSpacePose(int numTransforms, short const * parentIndices, hkQsTransformf const * modelSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag);   // callee 0x1419cff30
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkDebugDisplayHandler hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 8 ? 1 : -1];

extern const hkQsTransformf DAT_1438314c0;

void hkDebugDisplayHandler::displayLocalSpacePose(int numTransforms, short const * parentIndices, hkQsTransformf const * localSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag)
{
    hkQsTransformf* modelSpacePose = hkAllocateStack<hkQsTransformf>(numTransforms);
    for (int i = 0; i < numTransforms; i++)
    {
        int p = parentIndices[i];
        const hkQsTransformf& parent = (p != -1) ? modelSpacePose[p] : DAT_1438314c0;
        modelSpacePose[i].setMul(parent, localSpacePose[i]);
    }
    displayModelSpacePose(numTransforms, parentIndices, modelSpacePose, worldFromModel, color, id, tag);
    hkDeallocateStack(modelSpacePose, numTransforms);
}
}   // namespace f4m_1419d0360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
