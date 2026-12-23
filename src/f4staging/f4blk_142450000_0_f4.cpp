// src/f4staging/f4blk_142450000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424500a0
namespace f4m_1424500a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424500a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
typedef Matrix4x4Ref<float> Matrix4FRef;
}}
namespace Scaleform { namespace Render {
class StateData
{
public:
    class Interface
    {
    public:
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
    };
    class Interface_RefCountImpl : public Interface
    {
    };
protected:
    struct ArrayData
    {
    };
    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };
};
class State : public StateData
{
public:
    void*      GetData() const      { return pData; }
};
}}
namespace Scaleform { namespace Render {
class ProjectionMatrix3DState : public State
{
public:
    const Matrix4FRef *GetProjectionMatrix3D() const    { return (Matrix4FRef*)(RefCountBase<Matrix4F, Stat_Default_Mem>*)GetData(); }
};
}}
namespace Scaleform { namespace Render {
enum SortKeyType
{
    SortKey_None,
    SortKey_PrimitiveFill,
    SortKey_MeshProvider,
    SortKey_Text,
    SortKey_MaskStart,
    SortKey_MaskEnd,
    SortKey_BlendModeStart,
    SortKey_BlendModeEnd,
    SortKey_FilterStart,
    SortKey_FilterEnd,
    SortKey_ViewMatrix3DStart,
    SortKey_ViewMatrix3DEnd,
    SortKey_ProjectionMatrix3DStart,
    SortKey_ProjectionMatrix3DEnd,
    SortKey_UserDataStart,
    SortKey_UserDataEnd,
};
typedef void* SortKeyData;
struct SortKeyInterface
{
    virtual ~SortKeyInterface() ;
    virtual void AddRef(SortKeyData) ;
    virtual void Release(SortKeyData) ;
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
    void          addRef() const  { pImpl->AddRef(Data); }
    void          release() const { pImpl->Release(Data); }
public:
    ~SortKey() { release(); }
    SortKey(SortKeyType projKeyType, const Matrix4FRef* projMatrix);
    SortKey& operator = (const SortKey& src)
    {
        src.addRef();
        release();
        pImpl = src.pImpl;
        Data  = src.Data;
        return *this;
    }
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    inline void    ClearBundle();
private:
    inline void  clearBundlePtr();
};
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
public:
    void RemoveEntry(BundleEntry* entry);
};
void BundleEntry::ClearBundle()
{
    if (pBundle)
    {
        Ptr<Bundle> oldBundle = pBundle;
        oldBundle->RemoveEntry(this);
    }
    clearBundlePtr();
}
inline void  BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}
}}
namespace Scaleform { namespace Render {
class CacheEffect : public NewOverrideBase<StatRender_TreeCache_Mem>
{
protected:
    CacheEffect* pNext;
    UInt32       Length;
};
class ProjectionMatrix3DEffect : public CacheEffect
{
public:
    BundleEntry             StartEntry, EndEntry;
    virtual bool            Update(const State*);
};
}}
namespace Scaleform { namespace Render {
bool ProjectionMatrix3DEffect::Update(const State* stateArg)
{
    ProjectionMatrix3DState* state = (ProjectionMatrix3DState*)stateArg;
    StartEntry.ClearBundle();
    StartEntry.Key = SortKey(SortKey_ProjectionMatrix3DStart, state->GetProjectionMatrix3D());
    return true;
}
}}
}   // namespace f4m_1424500a0

// @f4 0x142450170
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142450170 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const DAT_143029cb0[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void AddRef(void* data);
            virtual void Release(void* data);
        };

        enum SortKeyType
        {
            SortKey_UserData = 14
        };

        class UserDataState
        {
        public:
            struct Data;
        };

        class SortKey
        {
        public:
            SortKey(SortKeyType type, UserDataState::Data* data);
            ~SortKey() { pImpl->Release(pData); }

            SortKey& operator=(const SortKey& src)
            {
                src.pImpl->AddRef(src.pData);
                pImpl->Release(pData);
                pImpl = src.pImpl;
                pData = src.pData;
                return *this;
            }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            void ClearBundle()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
                pBundle = 0;
                Removed = 0;
            }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned short ChainHeight;
            unsigned short Removed;
            SortKey Key;
            Ptr<Bundle> pBundle;
            void* unk30;
            void* unk38;
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                static HMatrixHandle& GetNullHandle();

                HMatrixHandle* pHandle;
            };
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = DAT_143029cb0; }

            int RefCount;
            void* unk10;
        };

        class StateData
        {
        public:
            class Interface;

            Interface* pInterface;
            void* pData;
        };

        class State : public StateData
        {
        public:
            void* GetData() const { return pData; }
        };

        class SF_NOVTABLE UserDataEffect : public CacheEffect
        {
        public:
            virtual bool Update(const State* stateArg);

            BundleEntry StartEntry;
            BundleEntry EndEntry;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle DAT_143873020;

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return DAT_143873020;
        }

        // src: PC_PDB_2019 0x142450170
        bool UserDataEffect::Update(const State* stateArg)
        {
            StartEntry.ClearBundle();
            StartEntry.Key = SortKey(SortKey_UserData, (UserDataState::Data*)stateArg->GetData());
            return true;
        }
    }
}
}   // namespace f4m_142450170
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142450240
namespace f4m_142450240 {
namespace Scaleform {
class RefCountNTSImpl {
    void* methods;
    mutable unsigned RefCount;

public:
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class T> class Ptr {
    T* pObject;

public:
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != nullptr; }
    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = nullptr;
    }
};

namespace Render {
template<class T> class Matrix3x4Ref;
class State {
    const void* pInterface;

protected:
    const Matrix3x4Ref<float>* pMatrix;
};

class ViewMatrix3DState : public State {
public:
    const Matrix3x4Ref<float>* GetViewMatrix() const { return pMatrix; }
};

class SortKeyInterface {
public:
    virtual ~SortKeyInterface();
    virtual void AddRef(const void* data) const;
    virtual void Release(const void* data) const;
};

enum SortKeyType { SortKey_ViewMatrix3D = 10 };

class SortKey {
    const SortKeyInterface* pInterface;
    const void* pData;

public:
    SortKey(SortKeyType type, const Matrix3x4Ref<float>* matrix);
    ~SortKey() { pInterface->Release(pData); }
    SortKey& operator=(const SortKey& other)
    {
        other.pInterface->AddRef(other.pData);
        pInterface->Release(pData);
        pInterface = other.pInterface;
        pData = other.pData;
        return *this;
    }
};

class BundleEntry;
class Bundle : public RefCountNTSImpl {
public:
    void RemoveEntry(BundleEntry* entry);
};

class BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short BundleIndex;
    SortKey Key;
    Ptr<Bundle> pBundle;

public:
    void ClearBundle()
    {
        if (pBundle) {
            Ptr<Bundle> bundle(pBundle);
            bundle->RemoveEntry(this);
        }
        pBundle.Clear();
        BundleIndex = 0;
    }
    void SetKey(const SortKey& key) { Key = key; }
};

class CacheEffect {
    unsigned char effectState[0x10];

public:
    virtual bool Update(const State*) = 0;
};

class ViewMatrix3DEffect : public CacheEffect {
    BundleEntry StartEntry;

public:
    virtual bool Update(const State* state);
};

// src: PC_PDB_2019 0x142450240
bool ViewMatrix3DEffect::Update(const State* state)
{
    StartEntry.ClearBundle();
    StartEntry.SetKey(SortKey(SortKey_ViewMatrix3D, static_cast<const ViewMatrix3DState*>(state)->GetViewMatrix()));
    return true;
}
}}
}   // namespace f4m_142450240
