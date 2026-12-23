// src/f4staging/f4blk_141f60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f68060
namespace f4m_141f68060 {
class hkbNode;
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeTemplate(const hkbNode* apNode) const;
};

class hkbCharacter
{
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 80
};

class hkbContext
{
public:
    hkbCharacter* m_character;              // 00
    hkbBehaviorGraph* m_rootBehavior;       // 08
};

class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        char pad00[0x20];
        int m_toStateId;                    // 20
        int pad24;
    };
    char pad00[0xc0];
    int m_currentStateId;                   // c0
    char padc4[0xf0 - 0xc4];
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;   // f0
};

class BSIStateManagerModifier
{
public:
    struct BSiStateData
    {
        hkbNode* m_pStateMachine;           // 00
        int m_iStateID;                     // 08
        int m_iStateManagerIndex;           // 0c
    };
    char pad00[0x30];
    unsigned __int64 m_flags;               // 30
    char pad38[0x58 - 0x38];
    int m_iStateVar;                        // 58
    hkArray<BSiStateData, hkContainerHeapAllocator> m_stateData;  // 60
protected:
    void OnStateEntry(const hkbContext& arContext, hkbStateMachine& arStateMachine);
};

// src: PC_PDB_2019 0x141f68060
void BSIStateManagerModifier::OnStateEntry(const hkbContext& arContext, hkbStateMachine& arStateMachine)
{
    hkbBehaviorGraph* pGraph = arContext.m_rootBehavior;
    if (!pGraph)
        pGraph = arContext.m_character->m_behaviorGraph;

    int iStateID;
    if (arStateMachine.m_activeTransitions.getSize() > 0)
        iStateID = arStateMachine.m_activeTransitions[(int)((unsigned)arStateMachine.m_activeTransitions.getSize() - 1)].m_toStateId;
    else
        iStateID = arStateMachine.m_currentStateId;

    m_flags &= ~1ull;

    hkBool bFound = false;
    for (int i = 0; !bFound && pGraph && i < m_stateData.getSize(); ++i)
    {
        hkbNode* pTemplate = pGraph->getNodeTemplate((const hkbNode*)&arStateMachine);
        if (pTemplate == m_stateData[i].m_pStateMachine && iStateID == m_stateData[i].m_iStateID)
        {
            m_iStateVar = m_stateData[i].m_iStateManagerIndex;
            bFound = true;
        }
    }
}
}   // namespace f4m_141f68060

// @f4 0x141f68330
namespace f4m_141f68330 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141f68330 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141f68330 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141f68330 {
    Item141f68330* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141f68330();
};

// hkArray::clearAndDeallocate.
void HavokArray141f68330::FUN_141f68330()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141f68330*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141f68330)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141f68330

// @f4 0x141f683a0
namespace f4m_141f683a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f683a0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f683a0

// @f4 0x141f683d0
namespace f4m_141f683d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f683d0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f683d0

// @f4 0x141f68420
namespace f4m_141f68420 {
struct Entry{void* first;void* second;Entry(const Entry& e):first(e.first),second(e.second){}};
struct Array;struct Allocator;extern Allocator DAT_14382a4d0;
void FUN_1414d7140(int*,Allocator*,Array*,int,int);
struct Array{Entry* data;int count,capacity;Array& FUN_141f68420(const Array&);};
Array& Array::FUN_141f68420(const Array& source){int total=source.count;int common=total>count?count:total;int cap=capacity&0x3fffffff;if(cap<total){int result;int doubled=cap*2;FUN_1414d7140(&result,&DAT_14382a4d0,this,total<doubled?doubled:total,sizeof(Entry));}
 const Entry* sourceExisting=source.data;Entry* existing=data;for(int i=0;i<common;++i)existing[i]=sourceExisting[i];
 const Entry* input=source.data+common;Entry* destination=data+common;int remaining=total-common;for(int i=0;i<remaining;++i)new(destination+i) Entry(input[i]);count=total;return *this;}
}   // namespace f4m_141f68420

// @f4 0x141f68530
namespace f4m_141f68530 {
void FUN_141f67dc0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIStateManagerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIStateManagerModifier(void* object, uint32_t flags) {
    FUN_141f67dc0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 136 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68530

// @f4 0x141f685a0
namespace f4m_141f685a0 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141f685a0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141f685a0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f685a0

// @f4 0x141f68600
namespace f4m_141f68600 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141f68600(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141f68600

// @f4 0x141f68660
namespace f4m_141f68660 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141f68660(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f68660

// @f4 0x141f686f0
namespace f4m_141f686f0 {
// Reference: FNV Havok array assignment; explicit allocator and result-out ABI from target.
struct Entry {void* first;void* second;};
inline void Copy(Entry* d,const Entry* p,int n){for(int i=0;i<n;++i)d[i]=p[i];}
inline void Construct(Entry* d,int n,const Entry* p){for(int i=0;i<n;++i)::new(d+i) Entry(p[i]);}
struct Heap;
struct Array;
extern void FUN_1414d7140(int*,Heap&,Array*,int,int);
struct Array {Entry* data;int count,capacity;Array& FUN_141f686f0(Heap&,const Array&);};
Array& Array::FUN_141f686f0(Heap& heap,const Array& rhs){int old=count;int total=rhs.count;int common=total>old?old:total;int available=capacity&0x3fffffff;if(available<total){int twice=2*available;int target=total<twice?twice:total;int result;FUN_1414d7140(&result,heap,this,target,sizeof(Entry));}Copy(data,rhs.data,common);Construct(data+common,total-common,rhs.data+common);count=total;return *this;}
}   // namespace f4m_141f686f0

// @f4 0x141f68800
namespace f4m_141f68800 {
extern "C" uint8_t DAT_142ea50b8[];

extern "C" void FUN_1418bb520(void* self, uint32_t size);

// src: RTTI (??_7BSInterpValueModifier@@6B@)
struct BSInterpValueModifier
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint64_t m_uFlags30;  // 0x30
    uint8_t m_auGap38[0x18];
    uint8_t m_bEnabled;   // 0x50
    uint8_t m_auGap51[7];
    void* m_pField58;     // 0x58
    void* m_pField60;     // 0x60
    uint32_t m_uField68;  // 0x68
};

// src: reasoned name — initialises the interpolation value modifier.
BSInterpValueModifier* FUN_141f68800(BSInterpValueModifier* self)
{
    FUN_1418bb520(self, 0x70);
    self->m_pVtable = DAT_142ea50b8;
    self->m_bEnabled = 1;
    self->m_pField58 = NULL;
    self->m_pField60 = NULL;
    self->m_uField68 = 0;
    self->m_uFlags30 |= 2;
    return self;
}
}   // namespace f4m_141f68800

// @f4 0x141f68850
namespace f4m_141f68850 {
// Stand-in for BSInterpValueModifier's base class; its constructor is FUN_1418bb890.
class BSInterpModifierBase_FUN_1418bb890
{
public:
    BSInterpModifierBase_FUN_1418bb890() throw();
    virtual ~BSInterpModifierBase_FUN_1418bb890();

    char pad08[0x30 - 0x8];
    uint64_t flags;             // 0x30
    char pad38[0x43 - 0x38];
    uint8_t interpMode;         // 0x43
};

struct InterpOptions_141f68850
{
    int interpolate;
};

// src: RTTI (??_7BSInterpValueModifier@@6B@)
class BSInterpValueModifier : public BSInterpModifierBase_FUN_1418bb890
{
public:
    BSInterpValueModifier(InterpOptions_141f68850 options);
    virtual ~BSInterpValueModifier();
};

BSInterpValueModifier::BSInterpValueModifier(InterpOptions_141f68850 options)
{
    flags |= 2;
    if (options.interpolate)
        interpMode = 0x70;
}
}   // namespace f4m_141f68850

// @f4 0x141f68890
namespace f4m_141f68890 {
class BSInterpValueModifier;

bool FUN_141f68890(const BSInterpValueModifier*)
{
    return true;
}
}   // namespace f4m_141f68890

// @f4 0x141f688a0
namespace f4m_141f688a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f68950(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f688a0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x70);
    return mem ? FUN_141f68950(mem, arg) : 0;
}
}   // namespace f4m_141f688a0

// @f4 0x141f688f0
namespace f4m_141f688f0 {
// Modifier that interpolates a value over time.
struct BSInterpValueModifier
{
    uint8_t pad00[0x68];
    uint32_t state;  // 0x68

    void FUN_141f688f0();
};

// Resets the interpolation state.
void BSInterpValueModifier::FUN_141f688f0()
{
    state = 0;
}
}   // namespace f4m_141f688f0

// @f4 0x141f68900
namespace f4m_141f68900 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbVariableBindingSet;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject {
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, hkReal timestep);

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode {
    hkBool m_enable;
    hkBool m_padModifier[3];
};

namespace BSCustomUtils {
float CalcTimeDeltaAdjustedGain(float gain, float timeDelta);
}

class BSInterpValueModifier : public hkbModifier {
public:
    void update(const hkbContext& context, hkReal timestep) override;

private:
    hkReal m_source;
    hkReal m_target;
    hkReal m_result;
    hkReal m_gain;
    hkReal m_timeStep;
};

static_assert(sizeof(hkbModifier) == 0x58, "Modifier base layout");
static_assert(sizeof(BSInterpValueModifier) == 0x70, "Interpolation modifier layout");

// src: PC_PDB_2019 0x141f68900
void BSInterpValueModifier::update(const hkbContext&, hkReal timestep)
{
    const hkReal source = m_source;
    m_timeStep = timestep;
    m_result = BSCustomUtils::CalcTimeDeltaAdjustedGain(m_gain, timestep) * (m_target - source) + source;
}
}   // namespace f4m_141f68900

// @f4 0x141f68950
namespace f4m_141f68950 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

extern void* DAT_142def588[];
extern void* DAT_142ea50b8[];
void FUN_1418bb5a0();

Object* FUN_141f68950(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea50b8;
	apThis->u58 = apArg1->u58;
	apThis->u5c = apArg1->u5c;
	apThis->u60 = apArg1->u60;
	apThis->u64 = apArg1->u64;
	unsigned int v0 = apArg1->u68;
	apThis->u30 = apThis->u30 | 2;
	apThis->u68 = v0;
	return apThis;
}
}   // namespace f4m_141f68950

// @f4 0x141f689d0
namespace f4m_141f689d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f689d0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f689d0

// @f4 0x141f68a00
namespace f4m_141f68a00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f68a00(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f68a00

// @f4 0x141f68a50
namespace f4m_141f68a50 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSInterpValueModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSInterpValueModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 112 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68a50

// @f4 0x141f68ab0
namespace f4m_141f68ab0 {
struct BSIsActiveModifier;

struct BSIsActiveModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    uint8_t m60;
    uint8_t m60_hi; // +0x60
    BSIsActiveModifier();
};

extern unsigned char DAT_142ea5198[];
void FUN_1418bb520(void*, int);

BSIsActiveModifier::BSIsActiveModifier()
{
    FUN_1418bb520(this, 0x71);
    this->m50 = 1;
    (&this->m0)[0] = DAT_142ea5198;
    (&this->m58)[0] = 0;
    this->m60 = 0x0; this->m60_hi = 0x0;
    (&this->m30)[0] |= 2;
}
}   // namespace f4m_141f68ab0

// @f4 0x141f68b00
namespace f4m_141f68b00 {
// src: RTTI (??_7BSIsActiveModifier@@6B@ at DAT_142ea5198, the vtable installed here).
extern const void* const DAT_142ea5198;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void FUN_1418bb890(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSIsActiveModifier: the modifier with nothing of its own touched here.
struct IsActiveModifier_141f68b00 : HavokModifierBase
{
	IsActiveModifier_141f68b00* FUN_141f68b00(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
IsActiveModifier_141f68b00* IsActiveModifier_141f68b00::FUN_141f68b00(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea5198;
	if (a_flag.m_finishing)
		m_type = 0x71;
	return this;
}
}   // namespace f4m_141f68b00

// @f4 0x141f68b40
namespace f4m_141f68b40 {
class Actor {
public:
    bool CheckCondition(uint8_t offset) const {
        return *(uint8_t*)((uint8_t*)this + offset) == 0;
    }
};

void FUN_141f68b40(Actor* actor)
{
    if (*(uint8_t*)((uint8_t*)actor + 0x50) != 0) {
        *(uint8_t*)((uint8_t*)actor + 0x58) = actor->CheckCondition(0x59);
        *(uint8_t*)((uint8_t*)actor + 0x5A) = actor->CheckCondition(0x5B);
        *(uint8_t*)((uint8_t*)actor + 0x5C) = actor->CheckCondition(0x5D);
        *(uint8_t*)((uint8_t*)actor + 0x5E) = actor->CheckCondition(0x5F);
        *(uint8_t*)((uint8_t*)actor + 0x60) = actor->CheckCondition(0x61);
    }
}
}   // namespace f4m_141f68b40

// @f4 0x141f68b80
namespace f4m_141f68b80 {
class Actor {
public:
    bool CheckCondition(uint8_t offset) const {
        return *(uint8_t*)((uint8_t*)this + offset) == 0;
    }
};

void FUN_141f68b80(Actor* actor)
{
    if (*(uint8_t*)((uint8_t*)actor + 0x50) != 0) {
        *(uint8_t*)((uint8_t*)actor + 0x58) = actor->CheckCondition(0x59);
        *(uint8_t*)((uint8_t*)actor + 0x5A) = actor->CheckCondition(0x5B);
        *(uint8_t*)((uint8_t*)actor + 0x5C) = actor->CheckCondition(0x5D);
        *(uint8_t*)((uint8_t*)actor + 0x5E) = actor->CheckCondition(0x5F);
        *(uint8_t*)((uint8_t*)actor + 0x60) = actor->CheckCondition(0x61);
    }
}
}   // namespace f4m_141f68b80

// @f4 0x141f68bc0
namespace f4m_141f68bc0 {
class BSIsActiveModifier;

// src: RTTI (slot 10 of BSIsActiveModifier's vtable); the function's name is not known. While the modifier is enabled
// (+0x50), copies each of its five "is active" inputs (+0x59, +0x5B, ...) into the output before it.
void FUN_141f68bc0(BSIsActiveModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (bytes[0x50]) {
        bytes[0x58] = bytes[0x59];
        bytes[0x5A] = bytes[0x5B];
        bytes[0x5C] = bytes[0x5D];
        bytes[0x5E] = bytes[0x5F];
        bytes[0x60] = bytes[0x61];
    }
}
}   // namespace f4m_141f68bc0

// @f4 0x141f68c00
namespace f4m_141f68c00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f68c60(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f68c00(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? FUN_141f68c60(mem, arg) : 0;
}
}   // namespace f4m_141f68c00

// @f4 0x141f68c50
namespace f4m_141f68c50 {
class BSIsActiveModifier;

bool FUN_141f68c50(const BSIsActiveModifier*)
{
    return true;
}
}   // namespace f4m_141f68c50

// @f4 0x141f68c60
namespace f4m_141f68c60 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned char u58;
	unsigned char u59;
	unsigned char u5a;
	unsigned char u5b;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned char u58;
	unsigned char u59;
	unsigned char u5a;
	unsigned char u5b;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
};

extern void* DAT_142def588[];
extern void* DAT_142ea5198[];
void FUN_1418bb5a0();

Object* FUN_141f68c60(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea5198;
	apThis->u58 = (unsigned char)apArg1->u58;
	apThis->u59 = (unsigned char)apArg1->u59;
	apThis->u5a = (unsigned char)apArg1->u5a;
	apThis->u5b = (unsigned char)apArg1->u5b;
	apThis->u5c = (unsigned char)apArg1->u5c;
	apThis->u5d = (unsigned char)apArg1->u5d;
	apThis->u5e = (unsigned char)apArg1->u5e;
	apThis->u5f = (unsigned char)apArg1->u5f;
	apThis->u60 = (unsigned char)apArg1->u60;
	unsigned char v0 = apArg1->u61;
	apThis->u30 = apThis->u30 | 2;
	apThis->u61 = (unsigned char)v0;
	return apThis;
}
}   // namespace f4m_141f68c60

// @f4 0x141f68d00
namespace f4m_141f68d00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f68d00(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f68d00

// @f4 0x141f68d30
namespace f4m_141f68d30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f68d30(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f68d30

// @f4 0x141f68d80
namespace f4m_141f68d80 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIsActiveModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIsActiveModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68d80

// @f4 0x141f68de0
namespace f4m_141f68de0 {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x7f, modifier enabled, then an empty pointer, three empty events (id -1), an empty array
// and a cleared flag word.

class hkbNode;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x50 - 0x08];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty)
struct hkbEventProperty141f68de0
{
    hkbEventProperty141f68de0() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier();
    virtual ~BSLimbCycleModifier();

    void* unk58;                             // 58
    hkbEventProperty141f68de0 startEvent;    // 60
    hkbEventProperty141f68de0 middleEvent;   // 70
    hkbEventProperty141f68de0 endEvent;      // 80
    hkArray<float> cycles;         // 90
    uint16_t flags;                // a0
};

BSLimbCycleModifier::BSLimbCycleModifier() : hkbModifier(0x7f), unk58(0), flags(0)
{
}
}   // namespace f4m_141f68de0

// @f4 0x141f68e60
namespace f4m_141f68e60 {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (FUN_1418bb890), resets the runtime array (+0x90)
// and flag word (+0xa0), and when the object is being finished, sets the node type 0x7f (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void FUN_1418bb890(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { FUN_1418bb890(this, flag); }
    virtual ~hkbNode();

    char unk08[0x43 - 0x08];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f68e60
{
    hkArray141f68e60() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty; the finish constructor leaves it as loaded)
struct hkbEventProperty141f68e60
{
    hkbEventProperty141f68e60(hkFinishLoadedObjectFlag flag) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSLimbCycleModifier();

    void* unk58;                             // 58
    hkbEventProperty141f68e60 startEvent;    // 60
    hkbEventProperty141f68e60 middleEvent;   // 70
    hkbEventProperty141f68e60 endEvent;      // 80
    hkArray141f68e60<float> cycles;          // 90
    uint16_t flags;                          // a0
};

BSLimbCycleModifier::BSLimbCycleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), startEvent(flag), middleEvent(flag), endEvent(flag), flags(0)
{
    if (flag.m_finishing)
        m_type = 0x7f;
}
}   // namespace f4m_141f68e60
