// src/f4staging/f4blk_142440000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14244f070
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14244f070 {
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
            virtual void vf08();
            virtual void Release(void* data);
        };

        class SortKey
        {
        public:
            ~SortKey() { pImpl->Release(pData); }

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

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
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

        class SF_NOVTABLE FilterEffect : public CacheEffect
        {
        public:
            virtual ~FilterEffect();

            bool Contributing;
            BundleEntry StartEntry;
            BundleEntry EndEntry;
            MatrixPoolImpl::HMatrix BoundsMatrix;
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

        // src: PC_PDB_2019 0x14244f070
        FilterEffect::~FilterEffect()
        {
        }
    }
}
}   // namespace f4m_14244f070
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14244f150
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14244f150 {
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
            virtual void vf08();
            virtual void Release(void* data);
        };

        class SortKey
        {
        public:
            ~SortKey() { pImpl->Release(pData); }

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

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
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

        enum MaskEffectState
        {
            MES_None,
            MES_Clipped,
            MES_Culled
        };

        class SF_NOVTABLE MaskEffect : public CacheEffect
        {
        public:
            virtual ~MaskEffect();

            BundleEntry StartEntry;
            BundleEntry EndEntry;
            BundleEntry PopEntry;
            MaskEffectState MES;
            MatrixPoolImpl::HMatrix BoundsMatrix;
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

        // src: PC_PDB_2019 0x14244f150
        MaskEffect::~MaskEffect()
        {
        }
    }
}
}   // namespace f4m_14244f150
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14244f280
namespace f4m_14244f280 {
struct Counted_14244f280 {
    uint8_t unk00[8];
    int32_t refCount;
};

void FUN_14210ecb0(Counted_14244f280* object);
void FUN_14239c240(Counted_14244f280* object, void* target);

struct Ref_14244f280 {
    Counted_14244f280* object;

    Ref_14244f280(Counted_14244f280* const& source)
    {
        if (source != 0)
            ++source->refCount;
        object = source;
    }
    ~Ref_14244f280()
    {
        if (object != 0)
            FUN_14210ecb0(object);
    }
};

struct Releaser_14244f280 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* handle);
};

struct Slot_14244f280 {
    uint8_t unk00[0x18];
    Releaser_14244f280* releaser;     // 0x18
    void* handle;                     // 0x20
    Counted_14244f280* held;          // 0x28
    uint8_t unk30[0x10];

    void Destroy()
    {
        if (held != 0) {
            Ref_14244f280 temp(held);
            FUN_14239c240(temp.object, this);
        }
        if (held != 0)
            FUN_14210ecb0(held);
        releaser->unk10(handle);
    }
};

struct Object_14244f280 {
    const void* vtable;               // 0x00
    uint8_t unk08[0x10];
    Slot_14244f280 slotA;             // 0x18
    Slot_14244f280 slotB;             // 0x58
};

extern const void* DAT_143029cb0;

void FUN_14244f280(Object_14244f280* self)
{
    self->slotB.Destroy();
    self->slotA.Destroy();
    self->vtable = &DAT_143029cb0;
}
}   // namespace f4m_14244f280

// @f4 0x14244f340
namespace f4m_14244f340 {
struct Counted_14244f280;

struct Counted_14244f340 {
    uint8_t unk00[8];
    int32_t refCount;
};
void FUN_14210ecb0(Counted_14244f280*);
void FUN_14239c240(Counted_14244f280*,void*);

struct Ref_14244f340 {
    Counted_14244f340* object;

    Ref_14244f340(Counted_14244f340* const& source)
    {
        if (source != 0)
            ++source->refCount;
        object = source;
    }
    ~Ref_14244f340()
    {
        if (object != 0)
            FUN_14210ecb0((Counted_14244f280*)object);
    }
};

struct Releaser_14244f340 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* handle);
};

struct Slot_14244f340 {
    uint8_t unk00[0x18];
    Releaser_14244f340* releaser;     // 0x18
    void* handle;                     // 0x20
    Counted_14244f340* held;          // 0x28
    uint8_t unk30[0x10];

    void Destroy()
    {
        if (held != 0) {
            Ref_14244f340 temp(held);
            FUN_14239c240((Counted_14244f280*)temp.object, this);
        }
        if (held != 0)
            FUN_14210ecb0((Counted_14244f280*)held);
        releaser->unk10(handle);
    }
};

struct Object_14244f340 {
    const void* vtable;               // 0x00
    uint8_t unk08[0x10];
    Slot_14244f340 slotA;             // 0x18
    Slot_14244f340 slotB;             // 0x58
};

extern const void* DAT_143029cb0;

void FUN_14244f340(Object_14244f340* self)
{
    self->slotB.Destroy();
    self->slotA.Destroy();
    self->vtable = &DAT_143029cb0;
}
}   // namespace f4m_14244f340

// @f4 0x14244f400
namespace f4m_14244f400 {
struct Counted_14244f280;

struct Counted_14244f400 {
    uint8_t unk00[8];
    int32_t refCount;
};
void FUN_14210ecb0(Counted_14244f280*);
void FUN_14239c240(Counted_14244f280*,void*);

struct Ref_14244f400 {
    Counted_14244f400* object;

    Ref_14244f400(Counted_14244f400* const& source)
    {
        if (source != 0)
            ++source->refCount;
        object = source;
    }
    ~Ref_14244f400()
    {
        if (object != 0)
            FUN_14210ecb0((Counted_14244f280*)object);
    }
};

struct Releaser_14244f400 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* handle);
};

struct Slot_14244f400 {
    uint8_t unk00[0x18];
    Releaser_14244f400* releaser;     // 0x18
    void* handle;                     // 0x20
    Counted_14244f400* held;          // 0x28
    uint8_t unk30[0x10];

    void Destroy()
    {
        if (held != 0) {
            Ref_14244f400 temp(held);
            FUN_14239c240((Counted_14244f280*)temp.object, this);
        }
        if (held != 0)
            FUN_14210ecb0((Counted_14244f280*)held);
        releaser->unk10(handle);
    }
};

struct Object_14244f400 {
    const void* vtable;               // 0x00
    uint8_t unk08[0x10];
    Slot_14244f400 slotA;             // 0x18
    Slot_14244f400 slotB;             // 0x58
};

extern const void* DAT_143029cb0;

void FUN_14244f400(Object_14244f400* self)
{
    self->slotB.Destroy();
    self->slotA.Destroy();
    self->vtable = &DAT_143029cb0;
}
}   // namespace f4m_14244f400

// @f4 0x14244fbe0
namespace f4m_14244fbe0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, BlendModeEffect::Update
// src: Scaleform GFx 4.3.28, Src/Render/Render_Bundle.h (SortKey, BundleEntry::ClearBundle)
// src: PC_PDB_2019 0x14244fbe0

typedef unsigned int UInt32;
typedef unsigned short UInt16;

bool IsInValueSet2_7_13_14(unsigned);

namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class C> class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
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
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
};

namespace Render {

enum SortKeyType { SortKey_None, SortKey_BlendModeStart = 6, SortKey_BlendModeEnd };
enum BlendMode { Blend_Count = 20, Blend_Invalid };

typedef void* SortKeyData;

struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) {}
    virtual void Release(SortKeyData) {}
};

class BundleEntry;

class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* entry);
};

class TreeCacheNode;

class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;

    void addRef() const  { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
public:
    SortKey(const SortKey& src) : pImpl(src.pImpl), Data(src.Data) { addRef(); }
    ~SortKey() { release(); }
    SortKey(SortKeyType blendKeyType, BlendMode mode);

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
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;

    inline void    ClearBundle();
    inline void    clearBundlePtr();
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

inline void BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}

class State
{
public:
    virtual ~State();
    unsigned Type;
};

class BlendState : public State
{
public:
    BlendMode GetBlendMode() const { return (BlendMode)Type; }
    static bool IsTargetAllocationNeededForBlendMode(BlendMode mode)
    {
        return IsInValueSet2_7_13_14(mode);
    }
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual bool Update(const State* stateArg) = 0;
protected:
    CacheEffect* pNext;
    UInt32       Length;
};

class BlendModeEffect : public CacheEffect
{
public:
    virtual bool Update(const State* stateArg);
private:
    BundleEntry StartEntry;
    BundleEntry EndEntry;
};

bool BlendModeEffect::Update(const State* stateArg)
{
    BlendState* state = (BlendState*)stateArg;

    bool targetNeeded = BlendState::IsTargetAllocationNeededForBlendMode(state->GetBlendMode());

    StartEntry.ClearBundle();
    EndEntry.ClearBundle();

    StartEntry.Key = SortKey(SortKey_BlendModeStart, state->GetBlendMode());
    EndEntry.Key = SortKey(SortKey_BlendModeEnd, targetNeeded ? Blend_Invalid : Blend_Count);
    return true;
}

}}
}   // namespace f4m_14244fbe0

// @f4 0x14244fd60
namespace f4m_14244fd60 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14244fd60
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
class TreeCacheNode;
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
class FilterState : public State
{
public:
    const FilterSet* GetFilters() const;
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
    SortKey(SortKeyType filterKeyType, const FilterSet* filters);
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
    bool          Removed;
    inline void    ClearBundle();
    TreeCacheNode* pSourceNode;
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
class FilterEffect : public CacheEffect
{
public:
    bool                    Contributing;
    BundleEntry             StartEntry, EndEntry;
    virtual bool           Update(const State*);
};
}}
namespace Scaleform { namespace Render {
bool FilterEffect::Update(const State* stateArg)
{
    FilterState* state = (FilterState*)stateArg;
    StartEntry.ClearBundle();
    EndEntry.ClearBundle();
    StartEntry.Key = SortKey(SortKey_FilterStart, state->GetFilters());
    EndEntry.Key = SortKey(SortKey_FilterEnd, (const FilterSet*)0);
    return true;
}
}}
}   // namespace f4m_14244fd60
