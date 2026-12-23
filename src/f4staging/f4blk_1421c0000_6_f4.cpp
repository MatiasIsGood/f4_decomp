// src/f4staging/f4blk_1421c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421c6200
namespace f4m_1421c6200 {
// src: PC_PDB_2019 0x1421c6200
// Scaleform::GFx::AS3::Instances::fl_net::URLVariables::AS3Constructor (Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp):
// new URLVariables(source) decodes the source string into the object.

namespace Scaleform { namespace GFx {

    // src: Scaleform GFx 4 (ASStringNode, reduced)
    class ASStringNode
    {
    public:
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode() throw();

        const char* pData;              // 00
        void* pManager;                 // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

        char unk00[0x40];
        ASStringNode EmptyStringNode;   // 40
    };

    // src: Scaleform GFx 4 (ASString, reduced)
    class ASString
    {
    public:
        explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
        ~ASString() { pNode->Release(); }

        ASStringNode* pNode;    // 00
    };

namespace AS3 {

    // src: Scaleform GFx 4 (AS3::CheckResult)
    class CheckResult
    {
    public:
        operator bool() const { return Result; }

        bool Result;
    };

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f
        };

        Value() : Flags(kUndefined), Bonus(0) {}
        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }

        CheckResult Convert2String(ASString& result) const throw();

        static void FUN_1420c6890(Value* v) throw();   // ReleaseInternal

    private:
        void ReleaseWeakRef() throw();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: Scaleform GFx 4 (AS3::StringManager, reduced)
    class StringManager
    {
    public:
        __forceinline ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

        char pad000[0x208];
        ASStringManager* pStringManager;    // 208
    };

    // src: Scaleform GFx 4 (AS3::VM, reduced)
    class VM
    {
    public:
        StringManager& GetStringManager() const { return *StringManagerRef; }

        char pad00[0x10];
        StringManager* StringManagerRef;    // 10
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: Scaleform GFx 4 (AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

    protected:
        virtual void AS3Constructor(unsigned int argc, const Value* argv);

        char pad08[0x20];
        Traits* pTraits;   // 28
    };

namespace Instances { namespace fl_net {

    class URLVariables : public Object
    {
    public:
        void decode(const Value& result, const ASString& source) throw();

    protected:
        virtual void AS3Constructor(unsigned int argc, const Value* argv);
    };

    void URLVariables::AS3Constructor(unsigned int argc, const Value* argv)
    {
        if (argc >= 1)
        {
            ASString data = GetVM().GetStringManager().CreateEmptyString();
            if (argv[0].Convert2String(data))
            {
                Value r;
                decode(r, data);
            }
        }
    }

}}
}
}}
}   // namespace f4m_1421c6200

// @f4 0x1421c6970
namespace f4m_1421c6970 {
// src: PC_PDB_2019 0x1421c6970
// Scaleform HashSetBase<HashNode<ASString, SPtr<SharedObject>>>::Clear: drops the shared objects and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace Instances
{
namespace fl_net
{
class SharedObject : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::ASString, 324> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421c6970

// @f4 0x1421c6f10
namespace f4m_1421c6f10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {

// A shared string in the engine's string table.
class ASStringNode
{
public:
	void AddRef() { ++RefCount; }
	void Release()
	{
		if (--RefCount == 0)
			ReleaseNode();
	}
	void ReleaseNode();

private:
	char pad00[0x18];

public:
	int32_t RefCount;  // 0x18
};

namespace AS3 {

template <unsigned N>
class RefCountBaseGC;

void FUN_1420c6790(const RefCountBaseGC<328>* self);

// The reference counter every garbage-collected engine object starts with.
template <unsigned N>
class RefCountBaseGC
{
public:
	RefCountBaseGC() : RefCount(1) {}

	void Release()
	{
		if (!(((uintptr_t)this) & 1) && (RefCount & 0x3FFFFF) != 0) {
			--RefCount;
			FUN_1420c6790(this);
		}
	}

private:
	char pad00[0x20];

public:
	uint32_t RefCount;  // 0x20

private:
	char pad24[4];
};

// A counted reference to a garbage-collected object.
template <class T>
class SPtr
{
public:
	SPtr() : pObject(0) {}

	~SPtr()
	{
		if (pObject)
			pObject->Release();
	}

	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }

	SPtr& SetPtr(T* p);

	T* pObject;  // 0x00
};

// A string handed out by the string table; holds its node for as long as it lives.
class ASString
{
public:
	ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }

	~ASString() { pNode->Release(); }

	ASStringNode* pNode;  // 0x00
};

class GlobalContext;
class StringManager;

class VM
{
public:
private:
	char pad00[0x80];

public:
	GlobalContext* pGlobalCtxt;  // 0x80
};

class GlobalContext
{
public:
private:
	char pad00[0x2d0];

public:
	StringManager* pStringManager;  // 0x2d0
};

// Owns the shared strings; the entry for the event name is kept here.
class StringManager
{
public:
private:
	char pad00[0x2b0];

public:
	ASStringNode* pOpenEventName;  // 0x2b0
};

namespace Instances {

class VMAppDomain;

namespace fl {

class Object : public RefCountBaseGC<328>
{
};

}  // namespace fl

namespace fl_display {

class DisplayObject;
class Loader;

}  // namespace fl_display

namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object
{
public:
	SPtr<Event> FUN_14221f1a0(const ASString& evtName, bool a, bool b);

protected:
	bool DispatchSingleEvent(Event* pEvent, bool b);
};

bool FUN_142222300(const EventDispatcher* self, const ASString& evtName, bool b);
void FUN_1420c6790(const RefCountBaseGC<328>* self);

class Event : public Instances::fl::Object
{
public:
private:
	char pad00[0x28];

public:
	SPtr<Object> pTarget;  // 0x50
};

}  // namespace fl_events

namespace fl_display {

class LoaderInfo : public fl_events::EventDispatcher
{
public:
	void ExecuteOpenEvent_1421c6f10();

private:
	VM* pVM;  // 0x28

	char pad30[0x28];

	uint32_t BytesLoaded;                                  // 0x58
	uint32_t BytesTotal;                                   // 0x5c
	SPtr<fl_display::DisplayObject> Content;               // 0x60
	SPtr<fl_display::Loader> pLoader;                      // 0x68
	SPtr<VMAppDomain> AppDomain;                           // 0x70
};

// Reports the open event of the loaded content to its listeners.
void LoaderInfo::ExecuteOpenEvent_1421c6f10()  // src: PC_PDB_2019 0x1421c6f10
{
	ASString evtName(pVM->pGlobalCtxt->pStringManager->pOpenEventName);
	if (FUN_142222300(this, evtName, false)) {
		SPtr<fl_events::Event> efe = FUN_14221f1a0(evtName, false, false);
		efe->pTarget.SetPtr(this);
		DispatchSingleEvent(efe, false);
	}
}

}  // namespace fl_display

}  // namespace Instances

}  // namespace AS3

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421c6f10
