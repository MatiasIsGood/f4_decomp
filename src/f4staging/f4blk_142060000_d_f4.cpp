// src/f4staging/f4blk_142060000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14206d050
namespace f4m_14206d050 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template<typename T>
class ConstructorMov {
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                VObj1 = 0;
                VObj2 = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }
};

struct ValueArray {
    Value* Data;
    unsigned __int64 Size;

    ~ValueArray() {
        ConstructorMov<Value>::DestructArray(Data, Size);
        DAT_146577eb0->Free(Data);
    }
};

struct SmallValueList {
    char pad00[0x18];
    Value Fixed[8];
    ValueArray Dynamic;

    ~SmallValueList();
};

SmallValueList::~SmallValueList() {
}

}
}
}
}   // namespace f4m_14206d050

// @f4 0x14206d100
namespace f4m_14206d100 {
namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T>
struct ConstructorMov
{
	static void DestructArray(T* p, unsigned __int64 count) throw();
};

// src: Scaleform SDK (AllocatorDH / ArrayDataDH: Data, Size, Policy, pHeap)
template <class T, int SID>
class ArrayDH
{
public:
	~ArrayDH() throw()
	{
		ConstructorMov<T>::DestructArray(Data, Size);
		DAT_146577eb0->Free(Data);
	}

	T* Data;
	unsigned __int64 Size;
	unsigned __int64 Policy;
	MemoryHeap* pHeap;
};

namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();  // Value::ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
	int RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
	~Value() throw()
	{
		if ((int)kind > 9)
		{
			if (IsWeakRef())
				ReleaseWeakRef();
			else
				FUN_1420c6890(this);
		}
	}

	void ReleaseWeakRef() throw()
	{
		WeakProxy* p = proxy;
		if (--p->RefCount == 0)
			DAT_146577eb0->Free(p);
		kind = 0;
		weakRef = 0;
		proxy = 0;
		value = 0;
		value2 = 0;
	}

	bool IsWeakRef() const { return weakRef != 0; }

	union
	{
		unsigned Flags;
		struct
		{
			unsigned kind : 5;
			unsigned unused : 4;
			unsigned weakRef : 1;
		};
	};
	WeakProxy* proxy;
	void* value;
	void* value2;
};

namespace TR {

struct StackReader
{
	void* pFile;
	void* pState;
	void* pStack;
};

struct ReadArgs : StackReader
{
	~ReadArgs();

	const unsigned ArgNum;
	ArrayDH<Value, 2> CallArgs;
	Value FixedArr[8];
};

// src: PC_PDB_2019 0x14206d100
ReadArgs::~ReadArgs()
{
}

}
}}
}
}   // namespace f4m_14206d100

// @f4 0x14206d340
namespace f4m_14206d340 {
struct ScaleformAllocator {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void Free(void* ptr);
};

extern ScaleformAllocator* DAT_146577eb0;
extern void FUN_1420c6890(void* val);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct RefCountedNode {
    uint32_t RefCount;
};

struct Value {
    enum KindType {
        kUndefined = 0,
        kNumber = 9,
        kString = 10
    };

    struct FlagBits {
        uint32_t Kind : 5;
        uint32_t Pad : 4;
        uint32_t IsRef : 1;
    };

    union {
        uint32_t Flags;
        FlagBits Bits;
    };
    uint32_t Pad04;
    union {
        RefCountedNode* VStr;
        uint64_t Raw0;
    };
    uint64_t Raw1;
    uint64_t Raw2;

    KindType GetKind() const {
        return static_cast<KindType>(Bits.Kind);
    }

    bool IsRef() const {
        return Bits.IsRef != 0;
    }

    ~Value() {
        if (GetKind() > kNumber) {
            if (IsRef()) {
                RefCountedNode* p = VStr;
                if (--p->RefCount == 0) {
                    DAT_146577eb0->Free(p);
                }
                Bits.Kind = 0;
                Bits.IsRef = 0;
                Raw0 = 0;
                Raw1 = 0;
                Raw2 = 0;
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct ReadArgs {
    uint8_t pad[0x138];
    ~ReadArgs();
};

struct ReadArgsObject : ReadArgs {
    Value ArgObject;
    ~ReadArgsObject();
};

// src: PC_PDB_2019 0x14206d340
ReadArgsObject::~ReadArgsObject() {
}

}
}
}
}   // namespace f4m_14206d340

// @f4 0x14206d5d0
namespace f4m_14206d5d0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                VObj1 = 0;
                VObj2 = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }
};

class Multiname {
public:
    char pad[0x30];
    ~Multiname();
};

struct MultinameValueHolder {
    char pad00[0x20];
    Multiname Name;
    Value Val;
    ~MultinameValueHolder();
};

MultinameValueHolder::~MultinameValueHolder() {
}

}
}
}
}   // namespace f4m_14206d5d0

// @f4 0x14206d950
namespace f4m_14206d950 {
namespace Scaleform {

// The global memory heap; only the free slot is used here.
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);   // 0x60
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy {
    int32_t RefCount;
};

// A script value: the kind in the low five bits of Flags, bit 9 marks a weak reference.
class Value {
public:
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };
    enum KindType { kLastPlainKind = 9 };

    ~Value() { Release(); }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void FUN_1420c6890();   // ReleaseInternal: drops a strong reference

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = Bonus.pWeakProxy;
        if (--proxy->RefCount == 0)
            DAT_146577eb0->Free(proxy);
        Flags &= ~(kKindMask | kWeakRef);
        Bonus.pWeakProxy = 0;
        value0 = 0;
        value1 = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

    uint32_t Flags;
    union {
        WeakProxy* pWeakProxy;
    } Bonus;                // 0x08
    uint64_t value0;        // 0x10
    uint64_t value1;        // 0x18
};

// Reads one value from a byte stream.
class ReadValue {
public:
    ~ReadValue() {}

    uint8_t unk00[0x10];
    Value ArgValue;         // 0x10
};

class ReadValueObject : public ReadValue {
public:
    ~ReadValueObject();

    const Value ArgObject;  // 0x30
};

// src: PC_PDB_2019 0x14206d950
ReadValueObject::~ReadValueObject()
{
}

} } }
}   // namespace f4m_14206d950

// @f4 0x14206db10
namespace f4m_14206db10 {
namespace Scaleform {

template <class T, int SID>
struct AllocatorDH {};

struct ArrayDefaultPolicy {};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    void* VObj1;
    void* VObj2;

    Value() : Flags(0), VWeak(0) {}
};

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

namespace Instances {
namespace fl {
class Namespace : public RefCountBaseGC<328> {};
}
}

class ValueStack {
public:
    void ReleaseReserved(Value* p);
};

class ValueRegisterFile {
public:
    void ReleaseReserved(unsigned short n);
};

}
}

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    const void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            while (count) {
                if (p) {
                    p->Flags = 0;
                    p->VWeak = 0;
                }
                ++p;
                --count;
            }
        }
    }
};

namespace GFx {
namespace AS3 {

class VM {
public:
    char pad00[0x40];
    ValueStack OpStack;
    char pad41[0x1F];
    ValueRegisterFile RegisterFile;
    char pad61[0x27];
    ArrayDataBase<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;

    void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns);
};

class CallFrame_14206db10 {
public:
    unsigned short RegCount;
    char pad02[6];
    unsigned __int64 ScopeStackBaseInd;
    VM* pVM;
    Value* pSavedStack;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;

    ~CallFrame_14206db10();
};

CallFrame_14206db10::~CallFrame_14206db10() {
    ValueStack& os = pVM->OpStack;
    ValueRegisterFile& rf = pVM->RegisterFile;
    ArrayDataBase<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy>& ss = pVM->ScopeStack;
    os.ReleaseReserved(pSavedStack);
    rf.ReleaseReserved(RegCount);
    ss.Resize(ScopeStackBaseInd);
    pVM->SetDefXMLNamespace(DefXMLNamespace);
}

}
}
}
}   // namespace f4m_14206db10
