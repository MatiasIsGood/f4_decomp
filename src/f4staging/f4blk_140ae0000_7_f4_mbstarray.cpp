// src/f4staging/f4blk_140ae0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>

// @f4 0x140ae7120
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ae7120 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ae7120 (function name and the parameters arColorFXInfosA and arBackgroundFXInfosA)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names and the layouts of
// the stand-in types; template parameter names (T, TAllocator, ByteAlignment) are ours)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class template, members at their offsets, the size, 0x10)
template <class T>
class NiRect
{
public:
    NiRect(T left, T right, T top, T bottom);

    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PDB 1.10.155 (members, the size, 0x10)
class NiColorA
{
public:
    NiColorA(const NiColorA&, float);
    NiColorA(const class NiColor&, float);
    NiColorA(const class NiColor&);
    NiColorA(float fR, float fG, float fB, float fA);

    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (members, the size, 0x38)
struct UIShaderColors
{
    UIShaderColors();

    NiRect<float> BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int EnabledStates;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x50)
struct UIShaderFXInfo
{
    UIShaderFXInfo(const NiRect<float>& arRenderQuad, const UIShaderColors& arShaderFX);
    UIShaderFXInfo();

    __declspec(align(16)) NiRect<float> RenderQuad;
    UIShaderColors ShaderFX;
};

// src: PDB 1.10.155 (class, members, the accessors with the bodies of their game copies, the size, 0x10); a private
// stand-in of the flag-only kit class (the header declares no members for this row)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();

    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return iAllocSize; }

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned char unknown00C[0x4];
};

// src: PDB 1.10.155 (struct, the nested allocator and its functor, the functor's member); a private stand-in of the
// flag-only kit class (the header renames the nested allocator and declares no functor)
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase* apAllocator) : pAllocator(apAllocator) {}

        bool Allocate(unsigned int auiSize, unsigned int auiElemSize) const;
        bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                        unsigned int auiBackCopyCount, unsigned int auiElemSize) const;
        void Deallocate() const;

        BSTAlignedHeapArrayAllocatorBase* pAllocator;
    };
};

// src: PDB 1.10.155 (the nested class Allocator: its base and the Functor typedef)
template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
public:
    typedef typename BSTAlignedHeapArrayAllocator<ByteAlignment>::AllocatorFunctor Functor;
};

// src: PDB 1.10.155 (class, members, the two lock methods, the size, 0x8); a private stand-in of the flag-only kit
// class (the header declares no methods)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the write-lock policy: its two static members)
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's BSTArrayBase and the aligned allocator: begin, end, operator[],
// AddUninitialized and Add); a private stand-in until include/ has the instantiation
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(typename TAllocator::Functor(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }
};

namespace Interface3D
{
    // src: PDB 1.10.155 (class, members, the size, 0x248; the members after CachedQuadsLock are not used here)
    class Renderer
    {
    public:
        void TransferCachedShaderFXQuadsForRenderer(
            const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arColorFXInfosA,
            const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arBackgroundFXInfosA);

        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;
        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;
        BSReadWriteLock CachedQuadsLock;
        unsigned char unknown038[0x210];
    };
}

// src: PC_PDB_2019 0x140ae7120
void Interface3D::Renderer::TransferCachedShaderFXQuadsForRenderer(
    const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arColorFXInfosA,
    const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arBackgroundFXInfosA)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(CachedQuadsLock);
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);

    for (BSTArrayConstIterator<UIShaderFXInfo> iter = arColorFXInfosA.begin(), iterEnd = arColorFXInfosA.end(); iter != iterEnd; ++iter)
        ColorFXInfosA.Add(*iter);
    for (BSTArrayConstIterator<UIShaderFXInfo> iter = arBackgroundFXInfosA.begin(), iterEnd = arBackgroundFXInfosA.end(); iter != iterEnd; ++iter)
        BackgroundFXInfosA.Add(*iter);
}
}   // namespace f4m_140ae7120
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
