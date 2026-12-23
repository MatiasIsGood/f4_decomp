// src/f4staging/f4blk_142050000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14205dc30
namespace f4m_14205dc30 {
extern "C" void* FUN_14210ec10(void* self);

extern "C" void* FUN_14205dc30(void** self, void* arg)
{
    if (arg != nullptr) {
        *self = FUN_14210ec10(arg);
    } else {
        *self = nullptr;
    }
    return self;
}
}   // namespace f4m_14205dc30

// @f4 0x14205dcc0
namespace f4m_14205dcc0 {
// src: PC_PDB_2019 0x14205dcc0  Scaleform::GFx::ASMovieRootBase::ASMovieRootBase
extern const void* const DAT_142d274a0[];
extern const void* const DAT_142eaff90[];

namespace Scaleform { namespace GFx {
class ASSupport
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual bool IsReady();
};
void FUN_14210ebf0(ASSupport*);

class ASMovieRootBase
{
public:
    ASMovieRootBase(ASSupport* asSupport);
    volatile const void* const* vtable;   // 0x00
    volatile int32_t refCount;            // 0x08
    void* pMovieImpl;            // 0x10
    ASSupport* pASSupport;       // 0x18
    bool AVMVersion;             // 0x20
};

ASMovieRootBase::ASMovieRootBase(ASSupport* asSupport)
{
    vtable = DAT_142d274a0;
    refCount = 1;
    pMovieImpl = 0;
    vtable = DAT_142eaff90;
    if (asSupport)
        FUN_14210ebf0(asSupport);
    pASSupport = asSupport;
    AVMVersion = asSupport->IsReady();
}
}}
}   // namespace f4m_14205dcc0

// @f4 0x14205dd20
namespace f4m_14205dd20 {
// AS3::RefCountCollector<328>::ListRootNode vftable
extern const void* const DAT_142eaf3a0[];
// AS3::ASRefCountCollector vftable
extern const void* const DAT_142eaf3c0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <class K, class V>
    class Hash
    {
    public:
        Hash() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class PtrReleaseProxy;

            // Stand-in without virtuals: the GC refcount base (its vftables here have no symbol-map names).
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                RefCountBaseGC() : RefCount(1) { pRCCRaw = 0; }

                const void* const* vfptr;
                void* pRCCRaw;
                void* pPrevRoot;
                void* pNextRoot;
                unsigned RefCount;
            };

            class GASRefCountBase;

            template <int Stat>
            class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
            {
            public:
                struct RootDesc
                {
                    RefCountBaseGC<Stat>* pFirst;
                    UPInt Count;
                };

                class ListRootNode : public RefCountBaseGC<Stat>
                {
                public:
                    ListRootNode() { this->vfptr = DAT_142eaf3a0; }
                };

                RefCountCollector() : Flags(0), pExcludedRoots(0)
                {
                    CurrentMaxGen = 2;
                    pLastPtr = &ListRoot;
                    memset(Roots, 0, sizeof(Roots));
                    memset(&FinalizeRoots, 0, sizeof(FinalizeRoots));
                }

                RootDesc Roots[3];
                RootDesc FinalizeRoots;
                void (*CollectorFunc)(RefCountBaseGC<Stat>*);
                ListRootNode ListRoot;
                const RefCountBaseGC<Stat>* pLastPtr;
                Hash<GASRefCountBase*, WeakProxy*> WProxyHash;
                unsigned CurrentMaxGen;
                unsigned char Flags;
                Ptr<PtrReleaseProxy> HeadDelayedPtrRelease;
                const RefCountBaseGC<Stat>* pExcludedRoots;
            };

            // The game's ASRefCountCollector vftable (DAT_142eaf3c0) has no symbol-map name,
            // so the ctor stores it by hand.
            class __declspec(novtable) ASRefCountCollector : public RefCountCollector<328>
            {
            public:
                ASRefCountCollector();

                unsigned FrameCnt;
                unsigned MaxRootCount;
                unsigned PeakRootCount;
                unsigned LastRootCount;
                unsigned LastCollectedRoots;
                unsigned LastPeakRootCount;
                unsigned TotalFramesCount;
                unsigned LastCollectionFrameNum;
                unsigned PresetMaxRootCount;
                unsigned MaxFramesBetweenCollections;
                unsigned RunsCnt;
                unsigned RunsToUpgradeGen;
                unsigned RunsToCollectYoung;
                unsigned RunsToCollectOld;
                unsigned CollectionScheduledFlags;
                unsigned char SuspendCnt;
            };

            // src: PC_PDB_2019 0x14205dd20
            ASRefCountCollector::ASRefCountCollector()
                : FrameCnt((*reinterpret_cast<const void* const**>(this) = DAT_142eaf3c0, 0u)), PeakRootCount(0), LastRootCount(0),
                  LastCollectedRoots(0), LastPeakRootCount(0), TotalFramesCount(0), LastCollectionFrameNum(0),
                  RunsToCollectOld(10), CollectionScheduledFlags(0), SuspendCnt(0)
            {
                MaxFramesBetweenCollections = 0;
                RunsCnt = 0;
                MaxRootCount = 1000;
                PresetMaxRootCount = 1000;
                RunsToUpgradeGen = 5;
                RunsToCollectYoung = 5;
            }
        }
    }
}
}   // namespace f4m_14205dd20

// @f4 0x14205de10
namespace f4m_14205de10 {
// A reference-counted object with its count at +0x18.
struct Counted_14205de10
{
	void* unk00;
	void* unk08;
	void* unk10;
	unsigned int m_refCount;  // 18
};

// A pointer that holds a reference on its object.
struct CountedPtr_14205de10
{
	Counted_14205de10* m_object;  // 00

	CountedPtr_14205de10& FUN_14205de10(const CountedPtr_14205de10& a_other);
};

// Takes the other pointer's object and adds a reference to it.
CountedPtr_14205de10& CountedPtr_14205de10::FUN_14205de10(const CountedPtr_14205de10& a_other)
{
	m_object = a_other.m_object;
	++m_object->m_refCount;
	return *this;
}
}   // namespace f4m_14205de10

// @f4 0x14205de20
namespace f4m_14205de20 {
struct Object_14205de20
{
    unsigned __int64 field00, field08, field10;
    unsigned int references;
};

// src: reasoned - stores an object pointer and increments its reference count.
Object_14205de20** StoreAndRetainObject(Object_14205de20** destination, Object_14205de20* object)
{
    *destination = object;
    ++object->references;
    return destination;
}
}   // namespace f4m_14205de20

// @f4 0x14205de30
namespace f4m_14205de30 {
void* FUN_14205de30(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14205de30

// @f4 0x14205de40
namespace f4m_14205de40 {
extern const void* const DAT_142eb1ff8[];

void FUN_142064870(void* self, void* movie, void* script, void* library);
void* FUN_1420a2ef0(void* self, const uintptr_t* name, void* domain);
void FUN_1420d17d0(void** cache, void* type);
template <class T> static inline T& VMField(void* vm, size_t off) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(vm) + off);
}

template <size_t N>
static inline void CacheClass(void* vm, void** slot, const char (&text)[N]) {
    const uintptr_t name[2] = { reinterpret_cast<uintptr_t>(text), N - 1 };
    FUN_1420d17d0(slot, FUN_1420a2ef0(vm, name, VMField<void*>(vm, 0x1a0)));
}

// src: string flash.display.Graphics; initializes the VM and caches references to built-in Flash classes.
void* InitializeFlashClassCache(void* vm, void* owner, void* movie, void* script, void* library) {
    FUN_142064870(vm, movie, script, library);
    VMField<void*>(vm, 0x2d0) = owner;
    static_cast<const void* const**>(vm)[0] = DAT_142eb1ff8;
    VMField<void*>(vm, 0x2d8) = nullptr;
    VMField<void*>(vm, 0x2e0) = nullptr;
    VMField<void*>(vm, 0x2e8) = nullptr;
    VMField<void*>(vm, 0x2f0) = nullptr;
    VMField<void*>(vm, 0x2f8) = nullptr;
    VMField<void*>(vm, 0x300) = nullptr;
    VMField<void*>(vm, 0x308) = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[0] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[1] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[2] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[3] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[4] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[5] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[6] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[7] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[8] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[9] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[10] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[11] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[12] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[13] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[14] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[15] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[16] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[17] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[18] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[19] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[20] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[21] = nullptr;
    VMField<bool>(vm, 0x3c0) = false;
    CacheClass(vm, &VMField<void*>(vm, 0x2d8), "flash.display.Graphics");
    CacheClass(vm, &VMField<void*>(vm, 0x2e0), "flash.geom.Transform");
    CacheClass(vm, &VMField<void*>(vm, 0x2e8), "flash.geom.Matrix");
    CacheClass(vm, &VMField<void*>(vm, 0x2f0), "flash.geom.Matrix3D");
    CacheClass(vm, &VMField<void*>(vm, 0x2f8), "flash.geom.PerspectiveProjection");
    CacheClass(vm, &VMField<void*>(vm, 0x300), "flash.geom.ColorTransform");
    CacheClass(vm, &VMField<void*>(vm, 0x308), "flash.events.Event");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[0], "flash.events.MouseEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[2], "flash.events.KeyboardEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[5], "flash.events.FocusEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[7], "flash.events.TextEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[4], "scaleform.gfx.GamePadAnalogEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[1], "scaleform.gfx.MouseEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[3], "scaleform.gfx.KeyboardEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[6], "scaleform.gfx.FocusEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[8], "scaleform.gfx.TextEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[9], "flash.events.TimerEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[10], "flash.events.ProgressEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[13], "flash.events.StatusEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[14], "flash.events.AccelerometerEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[15], "flash.events.GeolocationEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[16], "flash.geom.Point");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[17], "flash.geom.Rectangle");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[18], "flash.text.TextFormat");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[19], "flash.events.EventDispatcher");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[20], "flash.geom.Vector3D");
    return vm;
}
}   // namespace f4m_14205de40
