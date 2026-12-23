// src/f4staging/f4blk_142170000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14217b050
namespace f4m_14217b050 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef size_t UPInt;
struct MemoryHeap {
    struct VTable {
        void *slots[12];
        void (*Free)(MemoryHeap *, void *);
    } *vfptr;
};
extern MemoryHeap *DAT_146577eb0;
template <class T> class Pickable {
  public:
    T *pObject;
    explicit Pickable(T *obj) : pObject(obj) {}
};

namespace GFx {
struct ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pLower;
    unsigned RefCount, HashFlags;
    UPInt Size;
    void ReleaseNode();
};
class ASString {
    ASStringNode *pNode;

  public:
    __forceinline ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class CheckResult {
    bool Result;

  public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
class Object;
class Value {
    UInt32 Flags;
    struct Extra {
        void *pWeakProxy;
    } Bonus;
    union V1U {
        Object *VObj;
        UInt32 VUInt;
    };
    union V2U {
        Object *VObj;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        double VNumber;
        VStruct VS;
    } value;
    enum Kind { kUndefined, kUInt = 3, kLastNotRefCounted = 9, kString = 10, kObject = 12, kLastObjectKind = 15 };
    Kind GetKind() const { return Kind(Flags & 31); }
    bool IsWeakRef() const { return (Flags & 512) != 0; }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

  public:
    Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
    Value(UInt32 n) : Flags(kUInt) {
        Bonus.pWeakProxy = 0;
        value.VS._1.VUInt = n;
    }
    __forceinline Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.GetKind() > kLastNotRefCounted) {
            if (v.IsWeakRef())
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
    __forceinline ~Value() { Release(); }
    bool IsNullOrUndefined() const {
        unsigned kind = Flags & 31;
        return kind == kUndefined ||
               (((kind >= kObject && kind <= kLastObjectKind) || kind == kString) && !value.VS._1.VObj);
    }
    bool IsCallable() const {
        int kind = Flags & 31;
        return kind >= kObject || (kind >= 5 && kind <= 7);
    }
    CheckResult Convert2Int32(long &result) const;
    void Assign(const Value &other);
    void Assign(Object *v);
    void Pick(Object *v);
    __forceinline void Release() {
        if (GetKind() > kLastNotRefCounted) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    __forceinline void SetObject(Object *obj) {
        Release();
        UInt32 &flags = Flags;
        flags = (flags & ~31u) | kObject;
        SetPayload(obj);
    }
    __forceinline void SetNull() {
        Release();
        Flags = (Flags & ~31u) | kObject;
        SetPayload(0);
    }
    __forceinline void SetPayload(Object *obj) {
        VU payload;
        payload.VS._1.VObj = obj;
        value = payload;
    }
};
namespace Instances {
namespace fl {
class Array;
}
}
class VM;
class Traits {
    char slots[112];
    int64_t Flags;
    int TraitsType;

  public:
    VM *pVM;
};
class VM {
    char state[16];

  public:
    void *StringManagerRef;
    void *GC, *UI;
    bool InInitializer;
    MemoryHeap *MHeap;
    Pickable<Instances::fl::Array> MakeArray() const;
};
template <int Stat> class RefCountBaseGC {
    void *vfptr, *pRCC;
    RefCountBaseGC *pNext, *pPrev;
    UInt32 RefCount;
};
class Object : public RefCountBaseGC<328> {
    Traits *pTraits;
    void *DynAttrs, *pUserDataHolder;

  public:
    VM &GetVM() const { return *pTraits->pVM; }
};
}
}

// Array storage starts with the data pointer, size and capacity. These calls take that base subobject.
template <class T> struct ArrayDH;
extern void FUN_1420cbf50(ArrayDH<GFx::AS3::Value> *self, const void *pheapAddr, UPInt newSize);
extern void FUN_1420c2820(ArrayDH<GFx::AS3::Value> *self, const GFx::AS3::Value &val);
extern void FUN_1420c9ed0(ArrayDH<GFx::AS3::Value> *self, UPInt newSize);
extern const ArrayDH<GFx::AS3::Value> &FUN_14216c280(ArrayDH<GFx::AS3::Value> *self,
                                                     const ArrayDH<GFx::AS3::Value> &a);
template <class T> struct ArrayDH {
    T *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit ArrayDH(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
    __forceinline ~ArrayDH() {
        // Keep the reverse cursor unsigned so an empty array never forms a pointer before Data.
        UPInt cursor = reinterpret_cast<UPInt>(Data) - sizeof(T) + Size * sizeof(T);
        for (UPInt count = Size; count; --count, cursor -= sizeof(T))
            reinterpret_cast<T *>(cursor)->~T();
        DAT_146577eb0->vfptr->Free(DAT_146577eb0, Data);
    }
    __forceinline void PushBack(const T &v) {
        FUN_1420cbf50(this, pHeap, Size + 1);
        new (Data + Size - 1) T(v);
    }
    T &operator[](UPInt i) { return Data[i]; }
};
template <class A, class B> struct Pair {
    A First;
    B Second;
};

namespace GFx {
namespace AS3 {
namespace Impl {
// The hash operations take the table at the start of ValueH. The heap travels separately.
struct ValueHash;
extern void FUN_1421691a0(ValueHash *self);
extern void FUN_1421613a0(ValueHash *self, const void *pmemAddr, const void *key);
extern void FUN_142181ea0(ValueHash *self);
extern void FUN_142180c40(ValueHash *self, const void *pmemAddr, const ValueHash &src);
struct ValueHash {
    struct NodeRef {
        const UPInt &Key;
        const Value &Data;
        NodeRef(const UPInt &key, const Value &v) : Key(key), Data(v) {}
    };
    void *pTable;
    MemoryHeap *pHeap;
    explicit ValueHash(MemoryHeap *heap) : pTable(0), pHeap(heap) {}
    void operator=(const ValueHash &src) {
        FUN_142180c40(this, src.pHeap, src);
        pHeap = src.pHeap;
    }
    __forceinline ~ValueHash() { FUN_1421691a0(this); }
    void Set(const UPInt &key, const Value &v) {
        NodeRef ref(key, v);
        FUN_1421613a0(this, pHeap, &ref);
    }
};
extern const void *DAT_142ebf8a8[];
extern const void *DAT_142ebf8b8[];
class ArrayFunc {
  public:
    const void **vfptr;
    // Destruction restores the base dispatch table before the pair storage is freed.
    explicit ArrayFunc(const void **vtable) : vfptr(vtable) {}
};
typedef ArrayDH<Pair<const Value *, UInt32>> ValuePairs;
struct ValuePtrCollector : ArrayFunc {
    ValuePairs &Pairs;
    ~ValuePtrCollector() { vfptr = DAT_142ebf8a8; }
    explicit ValuePtrCollector(ValuePairs &pairs) : ArrayFunc(DAT_142ebf8b8), Pairs(pairs) {}
};
template <class A, class B, class C> struct Triple {
    A First;
    B Second;
    C Third;
};
typedef ArrayDH<Triple<double, const Value *, UInt32>> NumberPairs;
// The string array has separate cleanup paths for an abandoned sort and a completed sort.
struct StringPairs {
    typedef Triple<ASString, const Value *, UInt32> Entry;
    Entry *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit StringPairs(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
    Entry &operator[](UPInt i) { return Data[i]; }
    __forceinline void Destroy() {
        // Keep the reverse cursor unsigned so an empty array never forms a pointer before Data.
        UPInt cursor = reinterpret_cast<UPInt>(Data) - sizeof(Entry) + Size * sizeof(Entry);
        for (UPInt count = Size; count; --count, cursor -= sizeof(Entry))
            reinterpret_cast<Entry *>(cursor)->~Entry();
        DAT_146577eb0->vfptr->Free(DAT_146577eb0, Data);
    }
};
// The array data base begins at the array address.
extern void FUN_142168a20(StringPairs *self);
extern const void *DAT_142ebf8d8[];
extern const void *DAT_142ebf8c8[];
struct NumberCollector : ArrayFunc {
    NumberPairs &Pairs;
    ~NumberCollector() { vfptr = DAT_142ebf8a8; }
    explicit NumberCollector(NumberPairs &pairs) : ArrayFunc(DAT_142ebf8d8), Pairs(pairs) {}
};
struct StringCollector : ArrayFunc {
    VM &Vm;
    StringPairs &Pairs;
    StringCollector(VM &vm, StringPairs &pairs) : ArrayFunc(DAT_142ebf8c8), Vm(vm), Pairs(pairs) {}
};
class CompareValuePtr {
    const bool Desc;
    VM &Vm;
    const Value &Func;
    int Compare(const Value &a, const Value &b) const;
  public:
    CompareValuePtr(long flags, const Object &obj, const Value &func)
        : Desc((flags & 2) != 0), Vm(obj.GetVM()), Func(func) {}
    bool Equal(const Pair<const Value *, UInt32> &a, const Pair<const Value *, UInt32> &b) const {
        return Compare(*a.First, *b.First) == 0;
    }
};
struct CompareAsNumber {
    const bool Desc;
    explicit CompareAsNumber(long flags) : Desc((flags & 2) != 0) {}
    bool Equal(const Triple<double, const Value *, UInt32> &a,
               const Triple<double, const Value *, UInt32> &b) const {
        return a.First == b.First;
    }
};
class CompareAsString {
    const bool Desc, CaseInsensitive, UseLocale;
    int Compare(const ASString &a, const ASString &b) const;
  public:
    explicit CompareAsString(long flags)
        : Desc((flags & 2) != 0), CaseInsensitive((flags & 1) != 0), UseLocale((flags & 1024) != 0) {}
    bool Equal(const Triple<ASString, const Value *, UInt32> &a,
               const Triple<ASString, const Value *, UInt32> &b) const {
        return Compare(a.First, b.First) == 0;
    }
};
// Each sort takes the array by reference and a copy of its comparator.
extern bool FUN_14215fef0(ValuePairs &arr, UPInt start, UPInt end, CompareValuePtr less);
extern bool FUN_1421602d0(NumberPairs &arr, UPInt start, UPInt end, CompareAsNumber less);
extern bool FUN_142160750(StringPairs &arr, UPInt start, UPInt end, CompareAsString less);
class SparseArray {
    UPInt Length, ValueHLowInd, ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value> ValueA;
    ValueHash ValueH;
    void CutHash(UPInt pos, UPInt del_num, SparseArray *deleted);
    __forceinline void ClearHash() {
        FUN_142181ea0(&ValueH);
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }

  public:
    explicit SparseArray(MemoryHeap *heap)
        : Length(0), ValueHLowInd(0), ValueHHighInd(0), DefaultValue(), ValueA(heap), ValueH(heap) {}
    const Value &At(UPInt ind) const;
    void ForEach(ArrayFunc &f) const;
    UPInt GetSize() const { return Length; }
    __forceinline void AppendIndex(const Value &v) {
        if (Length == ValueA.Size)
            ValueA.PushBack(v);
        else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, v);
        }
        ++Length;
    }
    __forceinline void Append(const Value &v) {
        if (Length == ValueA.Size)
            FUN_1420c2820(&ValueA, v);
        else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, v);
        }
        ++Length;
    }
    __forceinline void Resize(UPInt size) {
        if (!size) {
            FUN_1420cbf50(&ValueA, ValueA.pHeap, 0);
            ClearHash();
        } else if (size <= ValueA.Size && ValueA.Size) {
            FUN_1420c9ed0(&ValueA, size);
            ClearHash();
        } else if (size < ValueHLowInd)
            ClearHash();
        else if (size < ValueHHighInd)
            CutHash(size, ValueHHighInd - size + 1, 0);
        Length = size;
    }
    __forceinline void operator=(const SparseArray &other) {
        if (this != &other) {
            Length = other.Length;
            ValueHLowInd = other.ValueHLowInd;
            ValueHHighInd = other.ValueHHighInd;
            ValueH = other.ValueH;
            FUN_14216c280(&ValueA, other.ValueA);
        }
    }
};
}
namespace Instances {
namespace fl {
class Array : public Object {
    Impl::SparseArray SA;
    enum { UNIQUESORT = 4, RETURNINDEXEDARRAY = 8, NUMERIC = 16 };

  public:
    void AS3sort(Value &result, unsigned argc, const Value *const argv);
};

// src: PC_PDB_2019 0x14217b050
void Array::AS3sort(Value &result, unsigned argc, const Value *const argv) {
    Value compareFunction;
    long flags = 0;
    if (argc) {
        if (argv[0].IsCallable())
            compareFunction.Assign(argv[0]);
        else if (!argv[0].Convert2Int32(flags))
            return;
    }
    if (argc > 1 && !argv[1].Convert2Int32(flags))
        return;

    Impl::SparseArray newSA(GetVM().MHeap);
    if (!compareFunction.IsNullOrUndefined()) {
        Impl::ValuePairs pairs(GetVM().MHeap);
        Impl::ValuePtrCollector vc(pairs);
        SA.ForEach(vc);
        UPInt size;
        {
            Impl::CompareValuePtr functor(flags, *this, compareFunction);
            Impl::FUN_14215fef0(pairs, 0, pairs.Size, functor);
            size = pairs.Size;
            if (flags & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.SetObject(0);
                        return;
                    }
                }
            }
        }
        if (flags & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i)
                newSA.AppendIndex(pairs[i].Second);
        } else {
            for (UPInt i = 0; i < size; ++i)
                newSA.Append(*pairs[i].First);
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());
    } else if (flags & NUMERIC) {
        Impl::NumberPairs pairs(GetVM().MHeap);
        Impl::NumberCollector vc(pairs);
        SA.ForEach(vc);
        UPInt size;
        {
            Impl::CompareAsNumber functor(flags);
            Impl::FUN_1421602d0(pairs, 0, pairs.Size, functor);
            size = pairs.Size;
            if (flags & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.SetObject(0);
                        return;
                    }
                }
            }
        }
        if (flags & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i) {
                newSA.AppendIndex(pairs.Data[i].Third);
            }
        } else {
            for (UPInt i = 0; i < size; ++i) {
                newSA.Append(*pairs.Data[i].Second);
            }
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());
    } else {
        Impl::StringPairs pairs(GetVM().MHeap);
        Impl::StringCollector vc(GetVM(), pairs);
        SA.ForEach(vc);
        UPInt size;
        {
            Impl::CompareAsString functor(flags);
            Impl::FUN_142160750(pairs, 0, pairs.Size, functor);
            size = pairs.Size;
            if (flags & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.SetNull();
                        vc.vfptr = Impl::DAT_142ebf8a8;
                        Impl::FUN_142168a20(&pairs);
                        return;
                    }
                }
            }
        }
        if (flags & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i)
                newSA.AppendIndex(pairs[i].Third);
        } else {
            for (UPInt i = 0; i < size; ++i)
                newSA.Append(*pairs[i].Second);
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());
        vc.vfptr = Impl::DAT_142ebf8a8;
        pairs.Destroy();
    }

    if (flags & RETURNINDEXEDARRAY) {
        Pickable<Array> newArr = GetVM().MakeArray();
        result.Pick(newArr.pObject);
        newArr.pObject->SA = newSA;
    } else {
        SA = newSA;
        result.Assign(this);
    }
}
}
}
}
}
}
}   // namespace f4m_14217b050

// @f4 0x14217bc90
namespace f4m_14217bc90 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef size_t UPInt;
struct MemoryHeap {
    struct VTable {
        void *slots[12];
        void (*Free)(MemoryHeap *, void *);
    } *vfptr;
};
extern MemoryHeap *DAT_146577eb0;
template <class T> class Pickable {
  public:
    T *pObject;
    explicit Pickable(T *obj) : pObject(obj) {}
};

namespace GFx {
struct ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pLower;
    unsigned RefCount, HashFlags;
    UPInt Size;
    void ReleaseNode();
};
struct ASStringManager {
    char storage[64];
    ASStringNode EmptyStringNode;
};
class ASString {
    ASStringNode *pNode;

  public:
    explicit ASString(ASStringManager &m) : pNode(&m.EmptyStringNode) { ++pNode->RefCount; }
    __forceinline ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class CheckResult {
    bool Result;

  public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
class Object;
class Value {
    UInt32 Flags;
    struct Extra {
        void *pWeakProxy;
    } Bonus;
    union VU {
        struct {
            Object *pObject;
            void *pClosure;
        } VS;
        UInt32 VUInt;
        double VNumber;
    } value;
    enum Kind { kUndefined, kUInt = 3, kLastNotRefCounted = 9, kString = 10, kObject = 12, kLastObjectKind = 15 };
    Kind GetKind() const { return Kind(Flags & 31); }
    bool IsWeakRef() const { return (Flags & 512) != 0; }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

  public:
    Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
    Value(UInt32 n) : Flags(kUInt) {
        Bonus.pWeakProxy = 0;
        value.VUInt = n;
    }
    Value(const ASString &s);
    __forceinline Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.GetKind() > kLastNotRefCounted) {
            if (v.IsWeakRef())
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
    __forceinline ~Value() {
        if (GetKind() > kLastNotRefCounted) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    bool IsNullOrUndefined() const {
        unsigned kind = Flags & 31;
        return kind == kUndefined ||
               (((kind >= kObject && kind <= kLastObjectKind) || kind == kString) && !value.VS.pObject);
    }
    Object *GetObject() const { return value.VS.pObject; }
    CheckResult Convert2String(ASString &result) const;
    CheckResult Convert2UInt32(UInt32 &result) const;
};
namespace Instances {
namespace fl {
class Array;
}
}
class VM;
class Traits {
    char slots[112];
    int64_t Flags;
    int TraitsType;

  public:
    VM *pVM;
    bool IsClassTraits() const { return (Flags & 32) != 0; }
    bool IsInstanceTraits() const { return !IsClassTraits(); }
    bool IsArray() const { return TraitsType == 7 && IsInstanceTraits(); }
};
struct StringManager {
    ASStringNode *Builtins[65];
    ASStringManager *pManager;
};
class VM {
    char state[16];

  public:
    StringManager &StringManagerRef;
    void *GC, *UI;
    bool InInitializer;
    MemoryHeap *MHeap;
    Traits &GetValueTraits(const Value &v) const;
    Pickable<Instances::fl::Array> MakeArray() const;
};
template <int Stat> class RefCountBaseGC {
    void *vfptr, *pRCC;
    RefCountBaseGC *pNext, *pPrev;
    mutable UInt32 RefCount;
    void ReleaseInternal() const;

  public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
class Object : public RefCountBaseGC<328> {
    Traits *pTraits;
    void *DynAttrs, *pUserDataHolder;

  public:
    VM &GetVM() const { return *pTraits->pVM; }
};
template <class T> class SPtr {
    T *pObject;
    void Release() {
        if (pObject) {
            UPInt ptr = reinterpret_cast<UPInt>(pObject);
            if (ptr & 1)
                pObject = reinterpret_cast<T *>(ptr - 1);
            else
                pObject->Release();
        }
    }

  public:
    void Clear() {
        if (pObject) {
            Release();
            pObject = 0;
        }
    }
    void operator=(T *p) {
        if (p != pObject) {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
    }
    void operator=(Pickable<T> p) {
        if (p.pObject != pObject) {
            Release();
            pObject = p.pObject;
        }
    }
};
}
}

// Array storage starts with the data pointer, size and capacity. These calls take that base subobject.
template <class T> struct ArrayDH;
extern void FUN_1420cbf50(ArrayDH<GFx::AS3::Value> *self, const void *pheapAddr, UPInt newSize);
extern void FUN_14219bf90(ArrayDH<UInt32> *self, const void *pheapAddr, UPInt newCapacity);
extern const ArrayDH<GFx::AS3::Value> &FUN_14216c280(ArrayDH<GFx::AS3::Value> *self,
                                                     const ArrayDH<GFx::AS3::Value> &a);
template <class T> struct ArrayDH {
    T *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit ArrayDH(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
    __forceinline ~ArrayDH() {
        T *p = Data + Size - 1;
        for (UPInt count = Size; count; --count, --p)
            p->~T();
        DAT_146577eb0->vfptr->Free(DAT_146577eb0, Data);
    }
    __forceinline void PushBack(const T &v) {
        FUN_1420cbf50(this, pHeap, Size + 1);
        new (Data + Size - 1) T(v);
    }
    __forceinline void Resize(UPInt size) {
        UPInt old = Size;
        FUN_1420cbf50(this, pHeap, size);
        if (size > old) {
            T *p = Data + old;
            for (UPInt count = size - old; count; --count, ++p)
                new (p) T;
        }
    }
    T &operator[](UPInt i) { return Data[i]; }
};
template <> __forceinline void ArrayDH<UInt32>::Resize(UPInt size) {
    if (size < Size) {
        if (size < Capacity / 2)
            FUN_14219bf90(this, pHeap, size);
    } else if (size > Capacity) {
        FUN_14219bf90(this, pHeap, size + size / 4);
    }
    Size = size;
}
template <class A, class B> struct Pair {
    A First;
    B Second;
};

namespace GFx {
namespace AS3 {
namespace Impl {
// The hash operations take the table at the start of ValueH. The heap travels separately.
struct ValueHash;
extern void FUN_1421691a0(ValueHash *self);
extern void FUN_1421613a0(ValueHash *self, const void *pmemAddr, const void *key);
extern void FUN_142181ea0(ValueHash *self);
extern void FUN_142180c40(ValueHash *self, const void *pmemAddr, const ValueHash &src);
struct ValueHash {
    struct NodeRef {
        const UPInt &Key;
        const Value &Data;
        NodeRef(const UPInt &key, const Value &v) : Key(key), Data(v) {}
    };
    void *pTable;
    MemoryHeap *pHeap;
    explicit ValueHash(MemoryHeap *heap) : pTable(0), pHeap(heap) {}
    void operator=(const ValueHash &src) {
        FUN_142180c40(this, src.pHeap, src);
        pHeap = src.pHeap;
    }
    __forceinline ~ValueHash() { FUN_1421691a0(this); }
    void Set(const UPInt &key, const Value &v) {
        NodeRef ref(key, v);
        FUN_1421613a0(this, pHeap, &ref);
    }
};
extern const void *DAT_142ebf8a8[];
extern const void *DAT_142ebf8b8[];
class ArrayFunc {
  public:
    const void **vfptr;
    // Destruction restores the base dispatch table before the pair storage is freed.
    explicit ArrayFunc(const void **vtable) : vfptr(vtable) {}
    __forceinline ~ArrayFunc() { vfptr = DAT_142ebf8a8; }
};
typedef ArrayDH<Pair<const Value *, UInt32>> ValuePairs;
struct ValuePtrCollector : ArrayFunc {
    ValuePairs &Pairs;
    explicit ValuePtrCollector(ValuePairs &pairs) : ArrayFunc(DAT_142ebf8b8), Pairs(pairs) {}
};
class CompareOn {
    VM &Vm;
    const ArrayDH<Value> &Fields;
    const ArrayDH<UInt32> &Flags;
    double Compare(const Value &a, const Value &b) const;

  public:
    CompareOn(VM &vm, const ArrayDH<Value> &fields, const ArrayDH<UInt32> &flags)
        : Vm(vm), Fields(fields), Flags(flags) {}
    bool Equal(const Pair<const Value *, UInt32> &a, const Pair<const Value *, UInt32> &b) const {
        return Compare(*a.First, *b.First) == 0;
    }
};
// The sort receives the pair array by address and a separate copy of the comparator.
extern bool FUN_14215fb40(ValuePairs &arr, UPInt start, UPInt end, CompareOn less);
class SparseArray {
    UPInt Length, ValueHLowInd, ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value> ValueA;
    ValueHash ValueH;
    void CutHash(UPInt pos, UPInt del_num, SparseArray *deleted);
    __forceinline void ClearHash() {
        FUN_142181ea0(&ValueH);
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }

  public:
    explicit SparseArray(MemoryHeap *heap)
        : Length(0), ValueHLowInd(0), ValueHHighInd(0), DefaultValue(), ValueA(heap), ValueH(heap) {}
    const Value &At(UPInt ind) const;
    void ForEach(ArrayFunc &f) const;
    UPInt GetSize() const { return Length; }
    __forceinline void Append(const Value &v) {
        if (Length == ValueA.Size)
            ValueA.PushBack(v);
        else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, v);
        }
        ++Length;
    }
    __forceinline void Resize(UPInt size) {
        if (!size) {
            FUN_1420cbf50(&ValueA, ValueA.pHeap, 0);
            ClearHash();
        } else if (size <= ValueA.Size && ValueA.Size) {
            ValueA.Resize(size);
            ClearHash();
        } else if (size < ValueHLowInd)
            ClearHash();
        else if (size < ValueHHighInd)
            CutHash(size, ValueHHighInd - size + 1, 0);
        Length = size;
    }
    __forceinline void operator=(const SparseArray &other) {
        if (this != &other) {
            Length = other.Length;
            ValueHLowInd = other.ValueHLowInd;
            ValueHHighInd = other.ValueHHighInd;
            ValueH = other.ValueH;
            FUN_14216c280(&ValueA, other.ValueA);
        }
    }
};
}
namespace Instances {
namespace fl {
class Array : public Object {
    Impl::SparseArray SA;
    enum { UNIQUESORT = 4, RETURNINDEXEDARRAY = 8 };

  public:
    void AS3sortOn(SPtr<Array> &result, const Value &fieldName, const Value &options);
};

// src: PC_PDB_2019 0x14217bc90
void Array::AS3sortOn(SPtr<Array> &result, const Value &fieldName, const Value &options) {
    MemoryHeap *heap = GetVM().MHeap;
    ASString tmp(*GetVM().StringManagerRef.pManager);
    ArrayDH<Value> fields(heap);
    ArrayDH<UInt32> flags(heap);

    if (GetVM().GetValueTraits(fieldName).IsArray()) {
        const Array *names = static_cast<Array *>(fieldName.GetObject());
        for (UPInt i = 0; i < names->SA.GetSize(); ++i) {
            if (!names->SA.At(i).Convert2String(tmp))
                return;
            fields.PushBack(tmp);
        }
    } else {
        if (!fieldName.Convert2String(tmp))
            return;
        fields.PushBack(tmp);
    }

    flags.Resize(fields.Size);
    for (UPInt i = 0; i < flags.Size; ++i)
        flags[i] = 0;
    if (!options.IsNullOrUndefined()) {
        UInt32 num;
        if (GetVM().GetValueTraits(options).IsArray()) {
            const Array *opts = static_cast<Array *>(options.GetObject());
            if (opts->SA.GetSize() == fields.Size) {
                for (UPInt i = 0; i < opts->SA.GetSize() && i < flags.Size; ++i) {
                    if (!opts->SA.At(i).Convert2UInt32(num))
                        return;
                    flags[i] = num;
                }
            }
        } else {
            if (!options.Convert2UInt32(num))
                return;
            for (UPInt i = 0; i < flags.Size; ++i)
                flags[i] = num;
        }
    }

    {
        Impl::SparseArray newSA(heap);
        Impl::ValuePairs pairs(GetVM().MHeap);
        Impl::ValuePtrCollector vc(pairs);
        SA.ForEach(vc);
        UPInt size;
        UInt32 flag_set;
        {
            Impl::CompareOn functor(GetVM(), fields, flags);
            Impl::FUN_14215fb40(pairs, 0, pairs.Size, functor);
            flag_set = flags[0];
            size = pairs.Size;
            if (flag_set & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.Clear();
                        return;
                    }
                }
            }
        }

        if (flag_set & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i) {
                newSA.Append(pairs[i].Second);
            }
        } else {
            for (UPInt i = 0; i < size; ++i) {
                const auto *data = pairs.Data;
                newSA.Append(*data[i].First);
            }
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());

        if (flag_set & RETURNINDEXEDARRAY) {
            Pickable<Array> newArr = GetVM().MakeArray();
            result = newArr;
            newArr.pObject->SA = newSA;
        } else {
            SA = newSA;
            result = this;
        }
    }
}
}
}
}
}
}
}   // namespace f4m_14217bc90
