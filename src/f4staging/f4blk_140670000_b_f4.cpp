// src/f4staging/f4blk_140670000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14067b260
namespace f4m_14067b260 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing, and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class TESNPC;
class BSFaceGenNiNode;

// A task of the IO manager.  src: PC_PDB_2019 IOTask (layout)
class IOTask {
public:
    virtual ~IOTask();

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A file queued for loading.  src: PC_PDB_2019 QueuedFile (layout)
class QueuedFile : public IOTask {
public:
    virtual void PostProcess();

    uint32_t eContext;
    QueuedFile* spParent;
    void* pChildren;
    uint32_t uiState;
};

// A model resource handle.  src: PC_PDB_2019 BSResource::RHandleType (one pointer)
struct Unknown14067b260ModelHandle {
    void* pEntry;
};

// Head data waiting for its face model to load.  src: PC_PDB_2019 BSFaceGenPendingHeadData (layout)
class BSFaceGenPendingHeadData : public QueuedFile {
public:
    virtual void PostProcess();

    // src: f4decomp_symbols.json (BSFaceGenPendingHeadData::Attach)
    void Attach(TESObjectREFR* apActor);

    TESNPC* pNPC;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;
    Unknown14067b260ModelHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bForceBake;
    bool bUpdateBodyTint;
};

// Attaches the loaded head to the actor the handle points at.
// src: PC_PDB_2019 0x14067b260
void BSFaceGenPendingHeadData::PostProcess()
{
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActor, spactor);
    Attach(spactor);
}
}   // namespace f4m_14067b260

// @f4 0x14067b2d0
namespace f4m_14067b2d0 {
struct Inner {
    void** vtbl;
    long refCount;

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            ((void(*)(Inner*))vtbl[1])(this);
        }
    }
};

struct RefObj {
    uint8_t pad00[0x20];
    Inner inner;
};

struct SmartPtr {
    RefObj* ptr;

    SmartPtr() : ptr(nullptr) {}
    ~SmartPtr()
    {
        if (ptr != nullptr)
        {
            ptr->inner.DecRef();
        }
    }
};

struct SubObj {
    uint8_t pad0[0x1a0];
    uint32_t flags;

    bool GetFlag1() const { return ((flags >> 1) & 1) != 0; }
};

struct Obj60 {
    uint8_t pad0[0x1b8];
    SubObj* sub;
};

void FUN_14000ab60(void* a, SmartPtr* b);
void FUN_14067b970(Obj60* a, void* b, void* c, uint8_t d, uint8_t e, void* f);

struct Target {
    uint8_t pad0[0x60];
    Obj60* unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t unk83;

    bool FUN_14067b2d0();
};

bool Target::FUN_14067b2d0()
{
    if (unk82 == 0)
    {
        if (unk60->sub->GetFlag1())
        {
            SmartPtr out;
            FUN_14000ab60(&unk68, &out);
            FUN_14067b970(unk60, &unk78, &unk70, unk80, unk81, this);
        }
        unk82 = 1;
    }
    return unk83 == 0;
}
}   // namespace f4m_14067b2d0

// @f4 0x14067b3a0
namespace f4m_14067b3a0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm
{
public:
	virtual ~TESForm();

	unsigned char pad08[0x20 - 8];
};

class TESNPC : public TESForm
{
public:
	bool GetFaceGenGeomFileName(char* apFileName) const;
};

class TESObjectREFR : public TESForm, public NiRefObject
{
public:
	unsigned char pad30[0xe0 - 0x30];
	TESForm* pObjectReference;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer(NiPointer&& arPointer) : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	~NiPointer()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	HANDLE Handle;
};

class HandleManager;

template <class T, class MANAGER>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// Looks up a reference handle into a smart pointer (empty if the handle is stale).
struct RefLookup
{
	explicit RefLookup(BSPointerHandle<TESObjectREFR>& arHandle)
	{
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
	}

	NiPointer<TESObjectREFR> spRef;
};

struct RefPointer
{
	RefPointer(RefLookup&& arLookup) : spRef(static_cast<NiPointer<TESObjectREFR>&&>(arLookup.spRef)) {}

	TESObjectREFR* operator->() const { return spRef.m_pObject; }

	NiPointer<TESObjectREFR> spRef;
};

enum IO_TASK_PRIORITY
{
};

class QueuedFile
{
public:
	virtual ~QueuedFile();
	virtual void DoOnQueueMe();

	unsigned char pad08[0xf - 8];
	unsigned char ePriority;
	unsigned char pad10[0x60 - 0x10];
};

namespace BSResource
{
	enum ErrorCode
	{
	};

	template <class EntryT, class DB>
	class RHandleType
	{
	public:
		EntryT* pEntry;
	};

	template <class T, class CArgs>
	class Entry;

	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};
}

class NiNode;

namespace BSModelDB
{
	struct DBTraits
	{
		struct ArgsType
		{
			ArgsType() : uiUnk00(0), uiUnk04(3), bUnk08(false), bUnk09(true), bUnk0A(false), bUnk0B(true), bUnk0C(false), bUnk0D(true) {}

			unsigned int uiUnk00;
			unsigned int uiUnk04;
			bool bUnk08 : 1;
			bool bUnk09 : 1;
			bool bUnk0A : 1;
			bool bUnk0B : 1;
			bool bUnk0C : 1;
			bool bUnk0D : 1;
		};
	};

	typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > HandleType;

	BSResource::ErrorCode Request(const char* apFileName, HandleType& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

class BSFaceGenManager
{
public:
	void QueueHeadParts(TESNPC* apNPC, IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile);
	static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// The face-gen manager singleton and the "use precalculated faces" setting (no symbols yet).
extern BSFaceGenManager* g_1458d0880;
extern bool g_143733ce0;

class BSFaceGenNiNode;

class BSFaceGenPendingHeadData : public QueuedFile
{
public:
	virtual void DoOnQueueMe();

	TESNPC* pNPC;
	BSPointerHandle<TESObjectREFR> hActor;
	BSModelDB::HandleType hFaceGenGeom;
	NiPointer<BSFaceGenNiNode> spFaceNode;
	bool bChargen;
	bool bPrepareForShaders;
	bool bCreated;
	bool bCustomizationPending;
	bool bForceBake;
	bool bUpdateBodyTint;
};

// src: PC_PDB_2019 0x14067b3a0
void BSFaceGenPendingHeadData::DoOnQueueMe()
{
	RefPointer spref((RefLookup(hActor)));
	if (!pNPC)
	{
		pNPC = static_cast<TESNPC*>(spref->pObjectReference);
	}
	if (pNPC)
	{
		g_1458d0880->QueueHeadParts(pNPC, static_cast<IO_TASK_PRIORITY>(ePriority), this);
		char filename[260];
		if (g_143733ce0 && BSFaceGenManager::CheckNPCUsesPreCalcFace(pNPC) && pNPC->GetFaceGenGeomFileName(filename))
		{
			BSModelDB::DBTraits::ArgsType args;
			BSModelDB::Request(filename, hFaceGenGeom, args, ePriority);
		}
		else
		{
			bForceBake = true;
		}
	}
}
}   // namespace f4m_14067b3a0
