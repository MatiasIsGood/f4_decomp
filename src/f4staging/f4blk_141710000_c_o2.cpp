// src/f4staging/f4blk_141710000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14171c1b0
namespace f4m_14171c1b0 {
// Does nothing (an empty override or callback).
void BShkVisibilityControllerForceRef()
{
}
}   // namespace f4m_14171c1b0

// @f4 0x14171c1c0
namespace f4m_14171c1c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;
class BShkVisibilityController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140667bb0(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140667840();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BShkNonTransformController>* creator = this;
        FUN_140667840()->creators.FUN_140667bb0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >(key)
{
}
}   // namespace f4m_14171c1c0

// @f4 0x14171c210
namespace f4m_14171c210 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;
class BShkVisibilityController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140667bb0(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140667840();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BShkNonTransformController>* creator = this;
    FUN_140667840()->creators.FUN_140667bb0(key, creator);
}
}   // namespace f4m_14171c210

// @f4 0x14171c2f0
namespace f4m_14171c2f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class BShkNonTransformController;

class BShkVisibilityController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBShkVisibilityController@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
struct AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14171c2f0

// @f4 0x14171c340
namespace f4m_14171c340 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class BShkNonTransformController;

class BShkVisibilityController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14171c340

// @f4 0x14171c390
namespace f4m_14171c390 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BShkNonTransformController;

class BShkVisibilityController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14171c390

// @f4 0x14171c3e0
namespace f4m_14171c3e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* FUN_14171c3e0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14171c3e0

// @f4 0x14171c450
namespace f4m_14171c450 {
// src: RTTI. BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, virtual slot 1: creates a new
// visibility controller (MemoryManager-allocated, fields cleared).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

// src: RTTI (BShkNonTransformController)
class __declspec(novtable) BShkNonTransformController
{
public:
    BShkNonTransformController() : unk08(0), unk10(0) {}
    virtual ~BShkNonTransformController();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t unk08;   // 08
    void* unk10;      // 10
};

// src: RTTI (BShkVisibilityController)
class BShkVisibilityController : public BShkNonTransformController
{
public:
    virtual ~BShkVisibilityController();
};

class BShkNonTransformControllerCreator
{
public:
    virtual ~BShkNonTransformControllerCreator();
    virtual BShkNonTransformController* Create() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public BShkNonTransformControllerCreator
{
public:
    virtual Base* Create();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::Create()
{
    return new Derived;
}

template class BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>;
}   // namespace f4m_14171c450

// @f4 0x14171c4b0
#pragma push_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")
namespace f4m_14171c4b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BShkNonTransformController_DESTRUCTOR_DECLARED
#define BShkNonTransformController_DESTRUCTOR_DECLARED
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
};
#endif

void FUN_14171c4b0(void*, BShkNonTransformController* product)
{
    delete product;
}
}   // namespace f4m_14171c4b0
#pragma pop_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")

// @f4 0x14171c4d0
namespace f4m_14171c4d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14171c4d0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14171c4d0

// @f4 0x14171c540
namespace f4m_14171c540 {
// src: RTTI (BSiStateTaggingGenerator : hkbGenerator : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (FUN_1418bb890) and the generator part (member at
// +0x50 rebuilt by FUN_141872490, bit 0 of the node flags), and when the object is being finished, sets the node
// type 0x14 (+0x43).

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

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

struct Member14171c540
{
    Member14171c540() { FUN_141872490(); }
    void FUN_141872490() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) { flags |= 1; }
    virtual ~hkbGenerator();

    Member14171c540 unk50;          // 50
    void* unk78;                    // 78
};

// src: RTTI (BSiStateTaggingGenerator)
class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag);
    virtual ~BSiStateTaggingGenerator();
};

BSiStateTaggingGenerator::BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag)
{
    if (flag.m_finishing)
        m_type = 0x14;
}
}   // namespace f4m_14171c540

// @f4 0x14171c590
namespace f4m_14171c590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_14171c890(void* mem, void* arg);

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
void* AllocAndConstruct_14171c590(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? FUN_14171c890(mem, arg) : 0;
}
}   // namespace f4m_14171c590

// @f4 0x14171c5e0
namespace f4m_14171c5e0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool FUN_14171c5e0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14171c5e0

// @f4 0x14171c600
namespace f4m_14171c600 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbGenerator;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbGenerator* m_node;
    void* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbGenerator : public hkbNode
{
public:
    char pad[0x88];
};

class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);

    hkbGenerator* m_pDefaultGenerator;    // 0x90
    int m_iStateToSetAs;
    int m_iPriority;
};

// src: PC_PDB_2019 0x14171c600
void BSiStateTaggingGenerator::getChildren(int, ChildrenInfo& arChildrenInfo)
{
    if (m_pDefaultGenerator)
    {
        hkArray<hkbNodeChildInfo>& infos = arChildrenInfo.m_childInfos;
        if (infos.getCapacity() < 1)
        {
            int cap2 = infos.getCapacity() * 2;
            hkArrayUtil::_reserve(DAT_14382a4d0, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
        }
        int oldSize = infos.m_size;
        int numNew = 1 - oldSize;
        hkbNodeChildInfo* p = infos.m_data + oldSize;
        for (int i = 0; i < numNew; ++i)
            new (p + i) hkbNodeChildInfo();
        infos.m_size = 1;
        arChildrenInfo.m_childInfos.m_data[0].m_node = m_pDefaultGenerator;
        arChildrenInfo.m_childInfos.m_data[0].m_flag = 1;
    }
}
}   // namespace f4m_14171c600

// @f4 0x14171c6e0
namespace f4m_14171c6e0 {
struct Object
{
    uint8_t unknown000[0x90];
    uint64_t unknown090;
};

void FUN_1414b01e0(void* context, const char* message);
int FUN_1414b0240(void* context);

bool FUN_14171c6e0(Object* object, int flags, void* context)
{
    if (object->unknown090 == 0)
        FUN_1414b01e0(context, "Default Generator not set.");
    return FUN_1414b0240(context) == 0;
}
}   // namespace f4m_14171c6e0

// @f4 0x14171c720
namespace f4m_14171c720 {
// TtBSiStateTaggingGenerator::generate
// src: STRING "TtBSiStateTaggingGenerator::generate"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// Thread-local slot id of hkMonitorStream and the stream's end marker.
extern uint32_t DAT_145b02f18;
extern char DAT_142c630d0;

void FUN_14188b200(void* oldValue, void* newValue);

struct hkMonitorStream {
    char* m_start;      // 0x00
    char* m_current;    // 0x08
    char* m_bufferEnd;  // 0x10
    char* m_capacity;   // 0x18
};

// Appends one 16-byte record: a payload pointer and a 32-bit time stamp.
static __forceinline void AddMonitorEvent(const void* payload)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    char* p = stream->m_current;
    if (p < stream->m_capacity) {
        *(const void**)p = payload;
        *(uint32_t*)(p + 8) = (uint32_t)__rdtsc();
        stream->m_current = p + 16;
    }
}

void FUN_14171c720(void*, void*, void** slot, void* value)
{
    AddMonitorEvent("TtBSiStateTaggingGenerator::generate");

    void* oldValue = *slot;
    if (value != oldValue && oldValue != 0) {
        FUN_14188b200(oldValue, value);
    }

    AddMonitorEvent(&DAT_142c630d0);
}
}   // namespace f4m_14171c720

// @f4 0x14171c7d0
namespace f4m_14171c7d0 {
class BSiStateTaggingGenerator;

bool FUN_14171c7d0(const BSiStateTaggingGenerator*)
{
    return true;
}
}   // namespace f4m_14171c7d0

// @f4 0x14171c7e0
namespace f4m_14171c7e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* FUN_14173d880(void* a, void* b);
extern "C" SubObj* FUN_1418bba60(void* mem);
extern "C" void FUN_1416550a0(SubObj* dst, void* src, uint32_t sz);
extern "C" void FUN_1418a4e30(Host* self);

void FUN_14171c7e0(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = FUN_14173d880(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? FUN_1418bba60(mem) : 0;
        }
        SubObj* dst = self->obj78;
        FUN_1416550a0(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        FUN_1418a4e30(self);
    }
}
}   // namespace f4m_14171c7e0

// @f4 0x14171c890
namespace f4m_14171c890 {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	Member50_Object k50;
	unsigned __int64 u78;
	char pad80[0x10];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

extern void* DAT_142dc2218[];
extern void* DAT_142dc2368[];
void FUN_1418bb5a0();
void FUN_141872490(void*);

Object* FUN_14171c890(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142dc2218;
	FUN_141872490(&apThis->k50);
	apThis->u78 = 0;
	apThis->pVtable = DAT_142dc2368;
	apThis->u90 = apArg1->u90;
	apThis->u98 = apArg1->u98;
	unsigned int v0 = apArg1->u9c;
	apThis->u30 = apThis->u30 | 1;
	apThis->u9c = v0;
	return apThis;
}
}   // namespace f4m_14171c890

// @f4 0x14171c910
namespace f4m_14171c910 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned int u14;
};

extern void* DAT_142dc2468[];

Object* FUN_14171c910(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142dc2468;
	apThis->u14 = (unsigned int)auiArg2;
	return apThis;
}
}   // namespace f4m_14171c910

// @f4 0x14171c940
namespace f4m_14171c940 {
struct DispatchObject14171c940 { const void* dispatch; };
extern const char DAT_142dc2468[];

DispatchObject14171c940* FUN_14171c940(DispatchObject14171c940* self)
{
    self->dispatch = DAT_142dc2468;
    return self;
}
}   // namespace f4m_14171c940

// @f4 0x14171c960
namespace f4m_14171c960 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

extern void* DAT_142dc2468[];

Object* FUN_14171c960(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dc2468;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	return apThis;
}
}   // namespace f4m_14171c960

// @f4 0x14171c990
namespace f4m_14171c990 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword10To10And14To14(uint32_t* dest, const uint32_t* src) {
    dest[4] = src[4];
    dest[5] = src[5];
    return dest;
}
}   // namespace f4m_14171c990

// @f4 0x14171c9b0
namespace f4m_14171c9b0 {
void FUN_1418bc710();

void FUN_14171c9b0(void)
{
    FUN_1418bc710();
    return;
}
}   // namespace f4m_14171c9b0

// @f4 0x14171c9c0
namespace f4m_14171c9c0 {
class BSiStateTaggingStateListener;

int FUN_14171c9c0(const BSiStateTaggingStateListener*)
{
    return 0;
}
}   // namespace f4m_14171c9c0

// @f4 0x14171c9d0
namespace f4m_14171c9d0 {
class DispatchInterface14171c9d0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t DAT_145b06788;

void FUN_14171c9d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = DAT_145b06788;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface14171c9d0_22*>(value1)->Invoke(arg2, arg3, value4, value2);
    return;
}
}   // namespace f4m_14171c9d0

// @f4 0x14171ca10
namespace f4m_14171ca10 {
class DispatchInterface14171ca10_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t DAT_145b06788;

void FUN_14171ca10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = DAT_145b06788;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface14171ca10_22*>(value1)->Invoke(arg2, arg3, value4, value2);
    return;
}
}   // namespace f4m_14171ca10

// @f4 0x14171ca50
namespace f4m_14171ca50 {
struct C14171ca50 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc1a40;

void FUN_14171ca50(C14171ca50* self)
{
    self->vptr = &DAT_142dc1a40;
}
}   // namespace f4m_14171ca50

// @f4 0x14171ca60
namespace f4m_14171ca60 {
// src: PC_PDB_2019 0x14171ca60

struct hkbGeneratorSyncInfo;

struct IThreadAllocator {
    virtual void* Reserved() = 0;
    virtual void* Allocate(unsigned int size) = 0;
};

struct hkbThreadContext {
    char pad_00[0x58];
    IThreadAllocator* allocator;
};

struct hkbGenerator {
    char pad_00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

extern hkbGeneratorSyncInfo* FUN_1418bba60(void* mem);

hkbGeneratorSyncInfo& FUN_14171ca60(void* self, hkbGenerator* gen)
{
    (void)self;
    if (gen->m_syncInfo == nullptr) {
        hkbThreadContext* ctx = (hkbThreadContext*)TlsGetValue(DAT_145b02960);
        void* mem = ctx->allocator->Allocate(0xa8);
        gen->m_syncInfo = (mem != nullptr) ? FUN_1418bba60(mem) : nullptr;
    }
    return *gen->m_syncInfo;
}
}   // namespace f4m_14171ca60

// @f4 0x14171caf0
namespace f4m_14171caf0 {
extern "C" void* FUN_14173d880(void* self);
extern "C" void* FUN_1418bba60(void* self);
extern "C" void FUN_1416550a0(void* dst, void* src, uint32_t size);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

struct Cls_14171caf0 {
    uint8_t unk00[0x78];
    void* unk78;
};

struct Tls_14171caf0 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void FUN_14171caf0(Cls_14171caf0* self, void* arg2, Cls_14171caf0* arg3)
{
    void* rax = FUN_14173d880(self);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x78);
    if (arg3->unk78 == nullptr) {
        void* tls = TlsGetValue(DAT_145b02960);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* mem = reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0xa8);
        if (mem != nullptr) {
            mem = FUN_1418bba60(mem);
        }
        arg3->unk78 = mem;
    }
    void* dst = arg3->unk78;
    FUN_1416550a0(dst, rdi, 0xa8);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(dst) + 0x8e) = 0;
}
}   // namespace f4m_14171caf0

// @f4 0x14171cb60
namespace f4m_14171cb60 {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* FUN_14173d880();
void* FUN_14171cb60() { return *(void**)((char*)FUN_14173d880() + 0x78); }
}   // namespace f4m_14171cb60

// @f4 0x14171cb80
namespace f4m_14171cb80 {
struct Member50
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u78;
};
void FUN_1418bb5a0(Object* apThis);
extern void* DAT_142dc2218[];
void FUN_141872490(void* apThis);

Object* FUN_14171cb80(Object* apThis)
{
	FUN_1418bb5a0(apThis);
	apThis->pVtable = DAT_142dc2218;
	FUN_141872490(&apThis->k50);
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_14171cb80

// @f4 0x14171cbc0
namespace f4m_14171cbc0 {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
};
void FUN_1418bb890(Object* apThis);
extern void* DAT_142dc2218[];
void FUN_141872490(void* apThis);

Object* FUN_14171cbc0(Object* apThis)
{
	FUN_1418bb890(apThis);
	apThis->pVtable = DAT_142dc2218;
	FUN_141872490(&apThis->k50);
	return apThis;
}
}   // namespace f4m_14171cbc0

// @f4 0x14171cbf0
namespace f4m_14171cbf0 {
struct Member50
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u78;
};
void FUN_1418bb520(Object* apThis);
extern void* DAT_142dc2218[];
void FUN_141872490(void* apThis);

Object* FUN_14171cbf0(Object* apThis)
{
	FUN_1418bb520(apThis);
	apThis->pVtable = DAT_142dc2218;
	FUN_141872490(&apThis->k50);
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_14171cbf0

// @f4 0x14171ccb0
namespace f4m_14171ccb0 {
extern "C" void FUN_1414b01c0(void* self);
extern "C" void FUN_1418baaa0(void* self);
extern "C" void* DAT_142dc2158;
extern "C" void* DAT_142c175d0;
extern "C" void* DAT_14382a4d0;
extern "C" uint32_t DAT_145b02960;

struct Cls_14171ccb0 {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x10];
    void* unk48;
};

struct Sub_14171ccb0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
};

extern "C" void FUN_14171ccb0(Cls_14171ccb0* self)
{
    Sub_14171ccb0* sub = static_cast<Sub_14171ccb0*>(self->unk48);
    self->vftable = &DAT_142dc2158;
    if (sub != nullptr) {
        uint32_t eax = sub->unk34;
        sub->unk30 = 0;
        if (static_cast<int32_t>(eax) >= 0) {
            void* rdx = sub->unk28;
            uint32_t count = (eax & 0x3fffffffU) * 3;
            void** vtbl = static_cast<void**>(DAT_14382a4d0);
            reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[4])(&DAT_14382a4d0, rdx, count << 3);
        }
        sub->unk28 = nullptr;
        sub->unk34 = 0x80000000U;
        void* tls = reinterpret_cast<void*(__stdcall*)(uint32_t)>(DAT_142c175d0)(DAT_145b02960);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*, int)>(vtbl2[2])(obj, sub, 0x40);
        self->unk48 = nullptr;
    }
    FUN_1414b01c0(&self->unk38);
    FUN_1418baaa0(self);
}
}   // namespace f4m_14171ccb0

// @f4 0x14171cd60
namespace f4m_14171cd60 {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject DAT_14382a4d0;

struct Target {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* buffer;       // +0x28
    uint32_t capacity;  // +0x30
    int32_t itemCount;  // +0x34
};

void FUN_14171cd60(Target* self) {
    int32_t count = self->itemCount;
    self->capacity = 0;
    if (count >= 0) {
        DAT_14382a4d0.vtable->BufFree(&DAT_14382a4d0, self->buffer, (count & 0x3fffffff) * 24);
    }
    self->buffer = nullptr;
    self->itemCount = 0x80000000;
}
}   // namespace f4m_14171cd60

// @f4 0x14171cde0
namespace f4m_14171cde0 {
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
void* FUN_14171cde0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14171cde0

// @f4 0x14171ce10
namespace f4m_14171ce10 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_14171ce10()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
}
}   // namespace f4m_14171ce10

// @f4 0x14171ce40
namespace f4m_14171ce40 {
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
void FUN_14171ce40(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171ce40

// @f4 0x14171ce90
namespace f4m_14171ce90 {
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
void FUN_14171ce90(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171ce90

// @f4 0x14171cee0
namespace f4m_14171cee0 {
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
void FUN_14171cee0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171cee0

// @f4 0x14171cf30
namespace f4m_14171cf30 {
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
void FUN_14171cf30(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171cf30

// @f4 0x14171cf80
namespace f4m_14171cf80 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_14171cf80(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace f4m_14171cf80

// @f4 0x14171cfc0
namespace f4m_14171cfc0 {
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
void FUN_14171cfc0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171cfc0
