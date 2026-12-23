// src/f4staging/f4blk_142100000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142107270
namespace f4m_142107270 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp:3361 (MovieImpl::ReleaseLevelMovie)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp:2255 (MovieImpl::StopAllDrags, inlined),
//      Src/GFx/GFx_PlayerImpl.h:1279 (MovieLevels), Src/GFx/GFx_PlayerImpl.h:324 (LevelInfo),
//      Src/Kernel/SF_Array.h:575 (ArrayBase::RemoveAt), Src/Kernel/SF_Array.h:173 (ArrayDataBase::ResizeNoConstruct),
//      Src/Kernel/SF_RefCount.h:364 (Ptr), Src/Kernel/SF_RefCount.h:166 (RefCountNTSImpl)
// src: PC_PDB_2019 0x142107270

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;

class MemoryHeap;

// Src/Kernel/SF_RefCount.h:103 (RefCountNTSImplCore) and :166 (RefCountNTSImpl).
// The refcount field sits at offset 0x8 (behind the vtable pointer); AddRef is
// inline, Release is the shared out-of-line RefCountNTSImpl::Release.
class RefCountNTSImpl
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
    virtual ~RefCountNTSImpl();
protected:
    mutable int RefCount;
    mutable void* pWeakProxy;
};

enum PickType { PickValue };

template<typename T>
class Pickable
{
public:
    Pickable(T* v) : pV(v) {}
    T* GetPtr() const { return pV; }
private:
    T* pV;
};

// Src/Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(Pickable<C> v) : pObject(v.GetPtr()) {}
    Ptr(Ptr<C>& other, PickType) : pObject(other.pObject)
    {
        other.pObject = 0;
    }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    Ptr<C>& operator = (Pickable<C> src)
    {
        return Pick(src);
    }
    template<class R>
    Ptr<C>& SetPtr(const Ptr<R>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    Ptr<C>& SetPtr(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    void NullWithoutRelease() { pObject = 0; }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    C*& GetRawRef() { return pObject; }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
    Ptr<C>& Pick(Ptr<C>& other)
    {
        if (&other != this)
        {
            if (pObject) pObject->Release();
            pObject = other.pObject;
            other.pObject = 0;
        }
        return *this;
    }
};

// Src/Kernel/SF_Array.h:33 (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Src/Kernel/SF_Allocator.h (AllocatorLH) -- only the statics the array ops use.
enum { StatMV_Other_Mem = 327 };
enum { Stat_Default_Mem = 2 };

template<class C, int SID>
struct AllocatorLH
{
    enum { StatId = SID };
    static void Destruct(void* p) { ((C*)p)->~C(); }
    static void DestructArray(C* p, UPInt n)
    {
        for (UPInt i = 0; i < n; ++i)
            (p + i)->~C();
    }
    static void CopyArrayForward(void* dest, const void* src, UPInt n)
    {
        memmove(dest, src, n * sizeof(C));
    }
};

// Src/Kernel/SF_Array.h:78 (ArrayDataBase)
template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef SizePolicy SizePolicyType;
    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
    void        Reserve(const void* pheapAddr, UPInt newCapacity);
    void        ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// Src/Kernel/SF_Array.h:208 (ArrayData)
template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    void Resize(UPInt newSize)
    {
        this->ResizeNoConstruct(this, newSize);
    }
    void PushBack(const T& val);
};

// Src/Kernel/SF_Array.h:418 (ArrayBase)
template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayData Data;
    UPInt   GetSize() const { return Data.Size; }
    ValueType& operator [] (UPInt index) { return Data.Data[index]; }
    const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
    void    Clear() { Data.Resize(0); }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
};

} // namespace Scaleform

namespace Scaleform { namespace Render {

class TreeNode
{
    char pad_00[0x20];
public:
    TreeNode* pParent;
};

class TreeContainer : public TreeNode
{
public:
    UPInt GetSize() const;
    void  Remove(UPInt index, UPInt count);
};

} } // namespace Scaleform::Render

namespace Scaleform { namespace GFx {

class InteractiveObject;

// Src/GFx/GFx_Types.h:121 (G_SetFlag)
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state)
{
    (state) ? (pvalue |= mask) : (pvalue &= (~mask));
}

// DoActions is vtable slot 7 (offset 0x38) in the game's MovieRoot layout.
class MovieRoot
{
public:
    virtual void vt_000();
    virtual void vt_001();
    virtual void vt_002();
    virtual void vt_003();
    virtual void vt_004();
    virtual void vt_005();
    virtual void vt_006();
    virtual void DoActions();
};

// Vtable slot positions are taken from the game's image: ForceShutdown is slot 60
// (offset 0x1e0) and OnEventUnload is slot 75 (offset 0x258). The refcount field
// sits at offset 0x8 (AddRef inline), the vtable pointer at 0. The leading slots
// are the inherited DisplayObject/DisplayObjectBase interface, kept anonymous.
// GetRenderNode is declared on DisplayObjectBase (Src/GFx/GFx_DisplayObject.h:523).
class DisplayObjectBase : public RefCountNTSImpl
{
public:
    virtual void vt_002(); virtual void vt_003(); virtual void vt_003b();
    virtual void vt_004(); virtual void vt_005(); virtual void vt_006(); virtual void vt_007();
    virtual void vt_008(); virtual void vt_009(); virtual void vt_010(); virtual void vt_011();
    virtual void vt_012(); virtual void vt_013(); virtual void vt_014(); virtual void vt_015();
    virtual void vt_016(); virtual void vt_017(); virtual void vt_018(); virtual void vt_019();
    virtual void vt_020(); virtual void vt_021(); virtual void vt_022(); virtual void vt_023();
    virtual void vt_024(); virtual void vt_025(); virtual void vt_026(); virtual void vt_027();
    virtual void vt_028(); virtual void vt_029(); virtual void vt_030(); virtual void vt_031();
    virtual void vt_032(); virtual void vt_033(); virtual void vt_034(); virtual void vt_035();
    virtual void vt_036(); virtual void vt_037(); virtual void vt_038(); virtual void vt_039();
    virtual void vt_040(); virtual void vt_041(); virtual void vt_042(); virtual void vt_043();
    virtual void vt_044(); virtual void vt_045(); virtual void vt_046(); virtual void vt_047();
    virtual void vt_048(); virtual void vt_049(); virtual void vt_050(); virtual void vt_051();
    virtual void vt_052(); virtual void vt_053(); virtual void vt_054(); virtual void vt_055();
    virtual void vt_056(); virtual void vt_057(); virtual void vt_058(); virtual void vt_059();
    virtual void ForceShutdown();
    virtual void vt_061(); virtual void vt_062(); virtual void vt_063(); virtual void vt_064();
    virtual void vt_065(); virtual void vt_066(); virtual void vt_067(); virtual void vt_068();
    virtual void vt_069(); virtual void vt_070(); virtual void vt_071(); virtual void vt_072();
    virtual void vt_073(); virtual void vt_074();
    virtual void OnEventUnload();

    Render::TreeNode* GetRenderNode() const;
};

class InteractiveObject : public DisplayObjectBase
{
};

class MovieImpl
{
public:
    struct LevelInfo
    {
        int                     Level;
        Ptr<InteractiveObject>  pSprite;
    };
    typedef ArrayDefaultPolicy                                   LevelPolicy;
    typedef ArrayData<LevelInfo, AllocatorLH<LevelInfo, StatMV_Other_Mem>, LevelPolicy> LevelArrayData;
    typedef ArrayBase<LevelArrayData>                            LevelArray;

    bool ReleaseLevelMovie(int level);
    void ShutdownTimers();

    char pad_00_18[0x18];
    MovieRoot*                  pASMovieRoot;            // 0x18
    char pad_20_50[0x30];
    InteractiveObject*          pMainMovie;              // 0x50
    LevelArray                  MovieLevels;             // 0x58
    char pad_70_25c[0x1ec];
    float                       FrameTime;               // 0x25c
    char pad_260_28c8[0x2668];
    InteractiveObject*          Drag0_pCharacter;        // 0x28c8
    InteractiveObject*          Drag0_pTopmostEntity;    // 0x28d0
    char pad_28d8_28f4[0x1c];
    unsigned                    Drag1_MouseIndex;        // 0x28f4
    char pad_28f8_2f80[0x688];
    UInt32                      Flags;                   // 0x2f80
};

bool MovieImpl::ReleaseLevelMovie(int level)
{
    if (level == 0)
    {
        // StopAllDrags() (inlined)
        Drag0_pCharacter     = 0;
        Drag0_pTopmostEntity = 0;
        Drag1_MouseIndex     = ~0u;

        ShutdownTimers();

        Ptr<InteractiveObject> level0 = (MovieLevels.GetSize()) ?
            static_cast<InteractiveObject*>(MovieLevels[0].pSprite.GetPtr()) :
            static_cast<InteractiveObject*>(0);

        while (MovieLevels.GetSize())
        {
            InteractiveObject* plevel = MovieLevels[MovieLevels.GetSize() - 1].pSprite;
            plevel->OnEventUnload();
            pASMovieRoot->DoActions();
            plevel->ForceShutdown();
            MovieLevels.RemoveAt(MovieLevels.GetSize() - 1);
        }

        Render::TreeNode* treeNode = level0->GetRenderNode();
        if (treeNode)
        {
            Render::TreeContainer* parentNode = static_cast<Render::TreeContainer*>(treeNode->pParent);
            if (parentNode)
            {
                parentNode->Remove(0, parentNode->GetSize());
            }
        }
        level0 = 0;

        pMainMovie = 0;
        FrameTime  = 1.0f / 12.0f;
        G_SetFlag<0x100>(Flags, true);

        return 1;
    }

    for (unsigned i = 0; i < MovieLevels.GetSize(); i++)
    {
        if (MovieLevels[i].Level == level)
        {
            Ptr<InteractiveObject> plevel = MovieLevels[i].pSprite;

            plevel->OnEventUnload();
            pASMovieRoot->DoActions();
            plevel->ForceShutdown();

            MovieLevels.RemoveAt(i);

            G_SetFlag<0x100>(Flags, true);

            Render::TreeNode* treeNode = plevel->GetRenderNode();
            if (treeNode)
            {
                Render::TreeContainer* parentNode = static_cast<Render::TreeContainer*>(treeNode->pParent);
                if (parentNode)
                {
                    parentNode->Remove(i, 1);
                }
            }
            return 1;
        }
    }
    return 0;
}

} } // namespace Scaleform::GFx
}   // namespace f4m_142107270
