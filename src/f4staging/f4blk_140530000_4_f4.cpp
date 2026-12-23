// src/f4staging/f4blk_140530000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"

// @f4 0x140534330
namespace f4m_140534330 {
extern char DAT_142c9c188;
extern char DAT_142ca2548;

// BSScript::IVirtualMachine: vptr@0, uiRefCount@8 (PDB size 16, BSIntrusiveRefCounted@8).
class IVirtualMachine140534330
{
public:
    virtual ~IVirtualMachine140534330();
    long uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>: pPtr@0.
struct BSTSmartPointerVM140534330
{
    IVirtualMachine140534330* pPtr;
    BSTSmartPointerVM140534330() : pPtr(0) {}
    BSTSmartPointerVM140534330(const BSTSmartPointerVM140534330& rhs)
    {
        pPtr = rhs.pPtr;
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->uiRefCount);
    }
    ~BSTSmartPointerVM140534330()
    {
        IVirtualMachine140534330* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0)
            delete ptr;
    }
};

// NiPointer<T> (shape from PC_PDB_2019 NiPointer<TESObjectREFR>, library L0582)
template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template<class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

struct ArStack140534330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* extraDataList;
    uint32_t unk20;
};

struct PrintItemHeader140534330
{
    bool* headerPrinted;
    ArStack140534330* arStack;
    void* capturedForm;
};

template<class T>
struct FuncImpl140534330
{
    void* vtable;
    T functor;
    FuncImpl140534330(void* vt, const T& f) : vtable(vt), functor(f) {}
};

// BSTThreadScrapFunction<void()>: std::function storage@0 (0x18), _Ptr@0x18, size 0x20.
void* FUN_141b13f70(void* scrapHeap, uint64_t size, uint64_t alignment);

struct BSTThreadScrapFunction140534330
{
    void* storage00;
    void* storage08;
    void* storage10;
    void* pPtr;

    template<class T>
    BSTThreadScrapFunction140534330(T functor)
    {
        void* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t allocationSize = 0x28;
        uint32_t allocationAlignment = allocationSize - 0x20;
        FuncImpl140534330<T>* impl = (FuncImpl140534330<T>*)FUN_141b13f70(scrapHeap, allocationSize, allocationAlignment);
        if (impl)
        {
            ::new (impl) FuncImpl140534330<T>(&DAT_142ca2548, functor);
        }
        else
            impl = 0;
        pPtr = impl;
    }
    ~BSTThreadScrapFunction140534330()
    {
        if (pPtr)
            ((void(*)(void*, bool))(*(void***)pPtr)[4])(pPtr, pPtr != (void*)this);
    }
};

struct IAliasFunctor140534330
{
    void* vtable;
    IAliasFunctor140534330() { vtable = &DAT_142c9c188; }
};

struct AliasFunctor140534330 : IAliasFunctor140534330
{
    BSTThreadScrapFunction140534330 CallerHeader;
    BSTSmartPointerVM140534330 spVM;
    const char* PapyrusVarAndScriptName;

    template<class T>
    AliasFunctor140534330(const BSTSmartPointerVM140534330& vm, const char* name, T header)
        : CallerHeader(header), spVM(vm), PapyrusVarAndScriptName(name)
    {
    }
};

struct Lambda140534330
{
    void* capturedForm;
    uint64_t unk08;
    BSTSmartPointerVM140534330* spVM;
    const char* PapyrusVarAndScriptName;
};

void FUN_140097c20(void* extraDataList, uint16_t* uniqueID, uint32_t* baseID);
uint64_t FUN_1412e3760(uint16_t uniqueID, uint32_t baseID);
void FUN_140545120(uint64_t target, const BSTSmartPointerVM140534330* vm, const char* name, void** printHeader);
void* FUN_14008b620(void* extraDataList, void* handleOut);
bool FUN_1403f7930(TESObjectREFR* reference);
void FUN_1403f7960(TESObjectREFR* reference, IAliasFunctor140534330* functor);

// Stands in for a check the release build compiles out: the game still zeroes the flag word of a conditional
// temporary on entry, which only a temporary inside such a dead condition leaves behind.
static inline bool TraceEnabled() { return false; }

// src: PC_PDB_2019 0x140534330
int FUN_140534330(Lambda140534330* lambda, ArStack140534330* arStack)
{
    if (TraceEnabled() && NiPointer<TESObjectREFR>().m_pObject) {
    }
    bool headerPrinted;
    uint32_t uniqueID;
    void* capturedForm = lambda->capturedForm;
    auto printItemHeader = [&headerPrinted, arStack, capturedForm]() {
        headerPrinted = headerPrinted && (arStack != 0) && (capturedForm != 0);
    };
    uint32_t baseID;
    headerPrinted = false;
    *reinterpret_cast<uint16_t*>(&uniqueID) = 0;
    baseID = 0;

    FUN_140097c20(arStack->extraDataList, reinterpret_cast<uint16_t*>(&uniqueID), &baseID);
    if ((uint16_t)uniqueID != 0)
    {
        uint64_t printTarget = FUN_1412e3760((uint16_t)uniqueID, baseID);
        void* printHeaderPtr = &printItemHeader;
        FUN_140545120(printTarget, lambda->spVM, lambda->PapyrusVarAndScriptName, &printHeaderPtr);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    void* handlePtr = FUN_14008b620(arStack->extraDataList, &handle);
    NiPointer<TESObjectREFR> sporiginalRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*)handlePtr, sporiginalRef);

    TESObjectREFR* originalRef = sporiginalRef.m_pObject;
    if (!originalRef)
        return 1;

    if (FUN_1403f7930(originalRef))
    {
        AliasFunctor140534330 aliasFunctor(*lambda->spVM, lambda->PapyrusVarAndScriptName, printItemHeader);
        FUN_1403f7960(originalRef, &aliasFunctor);
    }

    return 1;
}
}   // namespace f4m_140534330

// @f4 0x140534e40
namespace f4m_140534e40 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();
	char pad08[0x18];
	BSHandleRefObject handleRefObject;
	void DecRefCount() { handleRefObject.DecRefCount(); }
	float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool a, bool b, bool c) const;
};

class Actor : public TESObjectREFR
{
};

template<class T>
class NiPointer
{
public:
	T* m_pObject;
	NiPointer() : m_pObject(0) {}
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }
};

template<int A, int B>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	H handle;
	BSPointerHandle(const BSPointerHandle& r) : handle(r.handle) {}
};

class HandleManager;

template<class T, class M>
class BSPointerHandleManagerInterface
{
public:
	static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& ptr);
};

template<class A, class B>
struct BSTTuple
{
	A first;
	B second;
};

class BSScrapArrayAllocator;

template<class T, class Alloc>
class BSTArray
{
public:
	void* data;
	template<class A, class B> unsigned int Add(A a, B b);
};

extern TESObjectREFR* DAT_145aa4388;

typedef BSTArray<BSTTuple<float, BSPointerHandle<TESObjectREFR> >, BSScrapArrayAllocator> DistArray;

struct Lambda_140534e40
{
	DistArray* pArray;
	int FUN_140534e40(BSPointerHandle<Actor>& ahActor) const;
};

// src: PC_PDB_2019 0x140534e40
int Lambda_140534e40::FUN_140534e40(BSPointerHandle<Actor>& ahActor) const
{
	NiPointer<Actor> spactor;
	BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
	if (spactor)
	{
		pArray->Add(spactor->GetDistanceSqFromReference(DAT_145aa4388, false, false, true), ahActor);
	}
	return 1;
}
}   // namespace f4m_140534e40
