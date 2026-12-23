// src/f4staging/f4blk_141030000_0_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1410304b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1410304b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1410304b0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// Private stand-ins until include/ has the types.

class Actor;

// src: PDB 1.10.155 (member, operator==)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: operator[] with its parameter); the inline
// members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (Find with its parameters): the index of the first item from the start index on that the functor
// pairs with the value, or -1
template <class Item, class Comparer, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const Comparer& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = aiStartIndex; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor> QActor() const { return hActor; }

    BSPointerHandle<Actor> hActor;
    uint8_t unknown004[0xC];
};

// src: PDB 1.10.155
class CombatMember : public CombatActor
{
public:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155
class CombatTarget : public CombatActor
{
public:
    uint8_t unknown010[0xC0];
};

// src: PDB 1.10.155 (members, GetCombatMemberForActor)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

private:
    CombatMember* GetCombatMemberForActor(BSPointerHandle<Actor> ahActor);
};

// src: PC_PDB_2019 0x1410304b0
CombatMember* CombatGroup::GetCombatMemberForActor(BSPointerHandle<Actor> ahActor)
{
    const unsigned int uiIndex = Find(MemberArray, ahActor, 0,
                                      [](const CombatMember& arCombatMember, BSPointerHandle<Actor> ahActor) {
                                          return arCombatMember.QActor() == ahActor;
                                      });
    return uiIndex < MemberArray.size ? &MemberArray[uiIndex] : 0;
}
}   // namespace f4m_1410304b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1410305a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1410305a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1410305a0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// Private stand-ins until include/ has the types.

class Actor;

// src: PDB 1.10.155 (member, operator==)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: operator[] with its parameter); the inline
// members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (Find with its parameters): the index of the first item from the start index on that the functor
// pairs with the value, or -1
template <class Item, class Comparer, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const Comparer& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = aiStartIndex; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor> QActor() const { return hActor; }

    BSPointerHandle<Actor> hActor;
    uint8_t unknown004[0xC];
};

// src: PDB 1.10.155
class CombatMember : public CombatActor
{
public:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155
class CombatTarget : public CombatActor
{
public:
    uint8_t unknown010[0xC0];
};

// src: PDB 1.10.155 (members, GetCombatMemberForActor)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

private:
    const CombatMember* GetCombatMemberForActor(BSPointerHandle<Actor> ahActor) const;
};

// src: PC_PDB_2019 0x1410305a0
const CombatMember* CombatGroup::GetCombatMemberForActor(BSPointerHandle<Actor> ahActor) const
{
    const unsigned int uiIndex = Find(MemberArray, ahActor, 0,
                                      [](const CombatMember& arCombatMember, BSPointerHandle<Actor> ahActor) {
                                          return arCombatMember.QActor() == ahActor;
                                      });
    return uiIndex < MemberArray.size ? &MemberArray[uiIndex] : 0;
}
}   // namespace f4m_1410305a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
