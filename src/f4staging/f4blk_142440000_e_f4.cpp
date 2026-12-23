// src/f4staging/f4blk_142440000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14244e4a0
namespace f4m_14244e4a0 {
// src: PC_PDB_2019 0x14244e4a0
// Scaleform::Render::ViewMatrix3DEffect::Create (Scaleform/Render/Render_CacheEffect.cpp): makes the cache
// effect of a 3D projection matrix state, allocated from the heap that holds the cache node.

namespace Scaleform
{
    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: PC_PDB_2019 (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    namespace Render
    {
        class TreeCacheNode;
        class State;
        class ViewMatrix3DState;

        // src: PC_PDB_2019 (Scaleform::Render::CacheEffect, reduced)
        class CacheEffect : public NewOverrideBase<71>
        {
        public:
            virtual ~CacheEffect();

            CacheEffect* pNext;              // 08
            unsigned long Length;            // 10
        };

        // src: PC_PDB_2019 (Scaleform::Render::BundleEntry, 64 bytes; its fields are not used here)
        class BundleEntry
        {
        public:
            char Storage[0x40];
        };

        // src: PC_PDB_2019 (Scaleform::Render::ViewMatrix3DEffect, reduced)
        class ViewMatrix3DEffect : public CacheEffect
        {
        public:
            ViewMatrix3DEffect(TreeCacheNode* node, const ViewMatrix3DState& state, CacheEffect* next);

            static CacheEffect* Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next);

            BundleEntry StartEntry;   // 18
            BundleEntry EndEntry;     // 58
        };

        CacheEffect* ViewMatrix3DEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
        {
            const ViewMatrix3DState* state = (const ViewMatrix3DState*)stateArg;
            return new ((MemAddressPtr)(void*)node) ViewMatrix3DEffect(node, *state, next);
        }
    }
}
}   // namespace f4m_14244e4a0

// @f4 0x14244e520
namespace f4m_14244e520 {
// src: PC_PDB_2019 0x14244e520
// Scaleform::Render::ProjectionMatrix3DEffect::Create (Scaleform/Render/Render_CacheEffect.cpp): makes the cache
// effect of a 3D projection matrix state, allocated from the heap that holds the cache node.

namespace Scaleform
{
    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: PC_PDB_2019 (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    namespace Render
    {
        class TreeCacheNode;
        class State;
        class ProjectionMatrix3DState;

        // src: PC_PDB_2019 (Scaleform::Render::CacheEffect, reduced)
        class CacheEffect : public NewOverrideBase<71>
        {
        public:
            virtual ~CacheEffect();

            CacheEffect* pNext;              // 08
            unsigned long Length;            // 10
        };

        // src: PC_PDB_2019 (Scaleform::Render::BundleEntry, 64 bytes; its fields are not used here)
        class BundleEntry
        {
        public:
            char Storage[0x40];
        };

        // src: PC_PDB_2019 (Scaleform::Render::ProjectionMatrix3DEffect, reduced)
        class ProjectionMatrix3DEffect : public CacheEffect
        {
        public:
            ProjectionMatrix3DEffect(TreeCacheNode* node, const ProjectionMatrix3DState& state, CacheEffect* next);

            static CacheEffect* Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next);

            BundleEntry StartEntry;   // 18
            BundleEntry EndEntry;     // 58
        };

        CacheEffect* ProjectionMatrix3DEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
        {
            const ProjectionMatrix3DState* state = (const ProjectionMatrix3DState*)stateArg;
            return new ((MemAddressPtr)(void*)node) ProjectionMatrix3DEffect(node, *state, next);
        }
    }
}
}   // namespace f4m_14244e520

// @f4 0x14244e5a0
namespace f4m_14244e5a0 {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo
	{
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0);
	};

	extern MemoryHeap* DAT_146577eb0;

	class Memory
	{
	public:
		static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info = AllocInfo())
		{
			return DAT_146577eb0->AllocAutoHeap(p, size, &info);
		}
	};

	template <int Stat> class NewOverrideBase
	{
	public:
		static void* operator new(UPInt sz, void* pheapAddr) { return Memory::AllocAutoHeap(pheapAddr, sz, AllocInfo(Stat)); }
		static void operator delete(void*, void*) {}
		static void operator delete(void* p);
	};

	namespace Render
	{
		class TreeCacheNode;
		class State;
		class UserDataState;

		// Layout not modelled yet: a 0x40-byte render bundle entry.
		class BundleEntry
		{
			void* Data[8];
		};

		class CacheEffect : public NewOverrideBase<71>
		{
		public:
			virtual ~CacheEffect();

			CacheEffect* pNext;
			unsigned long Length;
		};

		class UserDataEffect : public CacheEffect
		{
		public:
			UserDataEffect(TreeCacheNode* node, const UserDataState& state, CacheEffect* next);

			static CacheEffect* Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next);

			BundleEntry StartEntry;
			BundleEntry EndEntry;
		};

		// src: PC_PDB_2019 0x14244e5a0
		CacheEffect* UserDataEffect::Create(TreeCacheNode* node, const State* stateArg, CacheEffect* next)
		{
			const UserDataState& state = *(const UserDataState*)stateArg;
			return new (node) UserDataEffect(node, state, next);
		}
	}
}
}   // namespace f4m_14244e5a0

// @f4 0x14244e7f0
namespace f4m_14244e7f0 {
bool IsInValueSet2_7_13_14(unsigned value);

namespace Scaleform {
namespace Render {
class TreeCacheNode;
class State;
class BundleEntryRange;
enum StateType : int;
enum BlendMode { BlendMode_End = 20, BlendMode_EndLayer = 21 };
enum SortKeyType { SortKey_BlendStart = 6, SortKey_BlendEnd = 7 };

namespace MatrixPoolImpl {
struct DataHeader {
    void* Pool;
    unsigned RefCount;
};

struct EntryHandle { DataHeader* pHeader; };
extern "C" EntryHandle DAT_143873020;

class HMatrix {
public:
    HMatrix(const HMatrix& other) : pHandle(other.pHandle) {
        if (pHandle != &DAT_143873020)
            ++pHandle->pHeader->RefCount;
    }
    ~HMatrix();

private:
    EntryHandle* pHandle;
};
}

class BlendState {
    const void* pInterface;
    BlendMode Mode;

public:
    BlendMode GetBlendMode() const { return Mode; }
};

class SortKeyInterface {
public:
    virtual ~SortKeyInterface();
    virtual void AddRef(const void*) const;
    virtual void Release(const void*) const;
};

class SortKey {
    const SortKeyInterface* pInterface;
    const void* pData;

public:
    SortKey(SortKeyType, BlendMode);
    SortKey(const SortKey& other) : pInterface(other.pInterface), pData(other.pData) {
        pInterface->AddRef(pData);
    }
    ~SortKey() { pInterface->Release(pData); }
};

class Bundle;
class BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    Bundle* pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;

public:
    BundleEntry(TreeCacheNode* source, const SortKey& key)
        : pNextPattern(nullptr), pChain(nullptr), ChainHeight(0), IndexHint(0), Key(key),
          pBundle(nullptr), pSourceNode(source) { Removed = false; }
    ~BundleEntry();
};

class CacheEffect {
protected:
    struct VTable;
    CacheEffect(CacheEffect* next, const VTable* table) : pNext(next), Length(0) { pMethods = table; }

private:
    const VTable* pMethods;
    CacheEffect* pNext;
    unsigned Length;
};

class BlendModeEffect : public CacheEffect {
    static const VTable DAT_143029d10;
    BundleEntry StartEntry;
    BundleEntry EndEntry;
    MatrixPoolImpl::HMatrix BoundsMatrix;

public:
    BlendModeEffect(TreeCacheNode*, const MatrixPoolImpl::HMatrix&, const BlendState&, CacheEffect*);
};

// src: PC_PDB_2019 0x14244e7f0
BlendModeEffect::BlendModeEffect(TreeCacheNode* source, const MatrixPoolImpl::HMatrix& bounds,
                                 const BlendState& state, CacheEffect* next)
    : CacheEffect(next, &DAT_143029d10), StartEntry(source, SortKey(SortKey_BlendStart, state.GetBlendMode())),
      EndEntry(source, SortKey(SortKey_BlendEnd, IsInValueSet2_7_13_14(state.GetBlendMode())
                                                   ? BlendMode_EndLayer : BlendMode_End)),
      BoundsMatrix(bounds) {}
}
}
}   // namespace f4m_14244e7f0

// @f4 0x14244ee70
namespace f4m_14244ee70 {
// src: reasoned name unknown; kept as the placeholder.
// Sets up an object holding two entries (kinds 10 and 11), each keeping a counted reference made by FUN_142398760.

class Manager14244ee70
{
public:
    virtual void v00();
    virtual void AddRef(void* handle);
    virtual void Release(void* handle);
};

// A counted reference: the manager that owns the handle, and the handle.
struct Ref14244ee70
{
    Ref14244ee70(const Ref14244ee70& other) : manager(other.manager), handle(other.handle)
    {
        manager->AddRef(handle);
    }
    ~Ref14244ee70() { manager->Release(handle); }

    Manager14244ee70* manager;
    void* handle;
};

struct Source14244ee70
{
    void* unk00;
    void* unk08;
};

Ref14244ee70 FUN_142398760(uint32_t kind, void* source);

struct Entry14244ee70
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    Ref14244ee70 ref;
    void* unk28;
    uint8_t unk30;
    uint8_t unk31[7];
    void* owner;
};

inline void InitEntry14244ee70(Entry14244ee70* entry, const Ref14244ee70& ref, void* owner)
{
    entry->unk00 = 0;
    entry->unk08 = 0;
    entry->unk10 = 0;
    entry->ref.manager = ref.manager;
    entry->ref.handle = ref.handle;
    entry->ref.manager->AddRef(entry->ref.handle);
    entry->unk28 = 0;
    entry->owner = owner;
    entry->unk30 = 0;
}

extern const uint8_t DAT_143029d70[];   // the object's vtable

struct Object14244ee70
{
    const void* vtbl;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    Entry14244ee70 first;
    Entry14244ee70 second;

    Object14244ee70* FUN_14244ee70(void* owner, Source14244ee70* source, void* context);
};

Object14244ee70* Object14244ee70::FUN_14244ee70(void* owner, Source14244ee70* source, void* context)
{
    unk08 = context;
    vtbl = DAT_143029d70;
    unk10 = 0;
    InitEntry14244ee70(&first, FUN_142398760(10, source->unk08), owner);
    InitEntry14244ee70(&second, FUN_142398760(11, 0), owner);
    return this;
}
}   // namespace f4m_14244ee70

// @f4 0x14244ef50
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14244ef50 {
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

        class SF_NOVTABLE BlendModeEffect : public CacheEffect
        {
        public:
            virtual ~BlendModeEffect();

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

        // src: PC_PDB_2019 0x14244ef50
        BlendModeEffect::~BlendModeEffect()
        {
        }
    }
}
}   // namespace f4m_14244ef50
#pragma pop_macro("SF_NOVTABLE")
