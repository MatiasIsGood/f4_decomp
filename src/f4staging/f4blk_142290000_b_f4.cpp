// src/f4staging/f4blk_142290000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14229b2d0
namespace f4m_14229b2d0 {
// src: PC_PDB_2019 0x14229b2d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 15)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
        virtual MemoryHeap* GetAllocHeap(const void* p) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetHeapByAddress)
    class Memory
    {
    public:
        static MemoryHeap* GetHeapByAddress(const void* p) { return DAT_146577eb0->GetAllocHeap(p); }
    };

    // src: PDB 1.10.155 (Release)
    class RefCountNTSImpl
    {
    public:
        void Release() const;

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (member, assignment that takes over the object, Release)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        // the new object's reference passes to this pointer; the old one is released
        Ptr& operator=(T& obj)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &obj;
            return *this;
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (members, operator->, conversion)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id = 2, class Sizing = ArrayDefaultPolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, FirstIndex, NextIndex)
    struct Range
    {
        __int64 FirstIndex() const { return Index; }
        __int64 NextIndex() const { return Index + Length; }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, GetData)
    template <class T>
    struct RangeData : public Range
    {
        T& GetData() { return Data; }

        T Data;
    };

    // src: PDB 1.10.155 (member, Count, operator[])
    template <class T, class ArrayType>
    class RangeDataArray
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeData<T>& operator[](unsigned __int64 index) { return Ranges[index]; }

        ArrayType Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, constructor, destructor, assignment, Merge)
            class TextFormat
            {
            public:
                TextFormat(MemoryHeap* heap);
                ~TextFormat();
                TextFormat& operator=(const TextFormat& src);
                TextFormat Merge(const TextFormat& fmt) const;

                void* pAllocator;
                unsigned int RefCount;
                uint8_t unknown010[0x40];
            };

            // src: PDB 1.10.155 (member)
            struct Style
            {
                TextFormat mTextFormat;
            };

            // src: PDB 1.10.155 (KeyType, slot 2)
            class StyleManagerBase
            {
            public:
                enum KeyType
                {
                    CSS_Tag = 0
                };

                virtual ~StyleManagerBase();
                virtual void unknown008();
                virtual const Style* GetStyle(KeyType type, const char* name, unsigned __int64 len = 0xffffffffffffffff) const = 0;
            };

            // src: PDB 1.10.155 (base, CopyStyledText)
            class StyledText : public RefCountNTSImpl
            {
            public:
                StyledText* CopyStyledText(unsigned __int64 startPos, unsigned __int64 endPos) const;
            };

            // src: PDB 1.10.155 (members, SetTextFormat, GetStyledText)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                void SetTextFormat(const TextFormat& fmt, unsigned __int64 startPos, unsigned __int64 endPos);
                StyledText* GetStyledText() const { return pDocument.pObject; }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, UrlZones, UrlZone, slots 0-2)
        class TextField
        {
        public:
            class CSSHolderBase
            {
            public:
                struct UrlZone
                {
                    Ptr<Render::Text::StyledText> SavedFmt;
                    unsigned int HitCount;
                    unsigned int OverCount;
                };

                virtual ~CSSHolderBase();
                virtual bool HasASStyleSheet() const = 0;
                virtual const Render::Text::StyleManagerBase* GetTextStyleManager() const = 0;

                RangeDataArray<UrlZone, Array<RangeData<UrlZone> > > UrlZones;
                uint8_t unknown020[0x8];
            };

            void UpdateUrlStyles();

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
            uint8_t unknown0e8[0x20];
            AutoPtr<CSSHolderBase> pCSSData;
        };

        void TextField::UpdateUrlStyles()
        {
            if (pCSSData)
            {
                const unsigned zoneCount = (unsigned)pCSSData->UrlZones.Count();
                for (unsigned i = 0; i < zoneCount; ++i)
                {
                    if (pCSSData->HasASStyleSheet())
                    {
                        // the sheet's plain link style, then its unvisited-link style, over a default format
                        const Render::Text::Style* linkStyle =
                            pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, "a");
                        const Render::Text::Style* unvisitedStyle =
                            pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, "a:link");

                        Render::Text::TextFormat fmt(Memory::GetHeapByAddress(this));
                        if (linkStyle)
                        {
                            fmt = fmt.Merge(linkStyle->mTextFormat);
                        }
                        if (unvisitedStyle)
                        {
                            fmt = fmt.Merge(unvisitedStyle->mTextFormat);
                        }

                        // apply it to the link's span, then keep a copy of the span's styled text
                        unsigned __int64 spanStart = (unsigned __int64)pCSSData->UrlZones[i].FirstIndex();
                        unsigned __int64 spanEnd = (unsigned __int64)pCSSData->UrlZones[i].NextIndex();
                        pDocument->SetTextFormat(fmt, spanStart, spanEnd);
                        pCSSData->UrlZones[i].GetData().SavedFmt = *pDocument->GetStyledText()->CopyStyledText(spanStart, spanEnd);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14229b2d0

// @f4 0x14229b530
namespace f4m_14229b530 {
namespace Scaleform {
class RefCountVImpl {
    int RefCount;

public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T> class Ptr {
    T* pObject;

public:
    explicit Ptr(T* acquired) : pObject(acquired) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace Render { namespace Text {
class DocView {
public:
    struct LineFormatDesc {
        const wchar_t* pParaText;
        size_t ParaTextLength;
        float* pWidths;
        size_t LineStart;
        size_t NumCharsInLine;
        float VisibleWidth;
        float LineWidth;
        float LineWidthBeforeWrap;
        float DashWidth;
        bool Hyphenate;
        size_t WrapPoint;
        bool UseDash;
    };

    class DocumentListener : public RefCountVImpl {
    public:
        virtual ~DocumentListener();
        virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& line);
    };
};
}}

namespace GFx {
class State : public RefCountVImpl {
public:
    enum StateType { State_Translator = 1 };
};

class Translator : public State {
public:
    struct LineFormatDesc {
        const wchar_t* pParaText;
        size_t ParaTextLength;
        float* pWidths;
        size_t LineStart;
        size_t NumCharsInLine;
        float VisibleWidth;
        float LineWidth;
        float LineWidthBeforeWrap;
        float DashWidth;
        bool Hyphenate;
        size_t WrapPoint;
        bool UseDash;
    };

    class TranslateInfo;
    virtual unsigned GetCaps() const;
    virtual void Translate(TranslateInfo* info);
    virtual bool OnWordWrapping(LineFormatDesc* line);
};

class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType type, State* state);
    virtual State* GetStateAddRef(State::StateType type) const;
};

class MovieImpl : public RefCountVImpl, public StateBag {};

class ASMovieRootBase {
    unsigned char rootState[0x10];

public:
    MovieImpl* pMovieImpl;
};

class TextField {
    unsigned char displayState[0x20];
    ASMovieRootBase* pASRoot;
    unsigned char textState[0x108];

public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener {
        TextField* GetTextField() const
        {
            return reinterpret_cast<TextField*>(reinterpret_cast<char*>(const_cast<TextDocumentListener*>(this)) -
                                                offsetof(TextField, Listener));
        }
    public:
        bool View_OnLineFormat(Render::Text::DocView& view, Render::Text::DocView::LineFormatDesc& line) override;
    };

private:
    TextDocumentListener Listener;
};

// src: PC_PDB_2019 0x14229b530
bool TextField::TextDocumentListener::View_OnLineFormat(Render::Text::DocView&, Render::Text::DocView::LineFormatDesc& line)
{
    MovieImpl* movie = GetTextField()->pASRoot->pMovieImpl;
    Ptr<Translator> translator(static_cast<Translator*>(movie->GetStateAddRef(State::State_Translator)));
    if (translator.GetPtr()) {
        const float twipsToPixels = 0.05f;
        Translator::LineFormatDesc pixelLine;
        pixelLine.LineStart = line.LineStart;
        pixelLine.LineWidth = line.LineWidth * twipsToPixels;
        pixelLine.pWidths = line.pWidths;
        pixelLine.DashWidth = line.DashWidth * twipsToPixels;
        pixelLine.pParaText = line.pParaText;
        pixelLine.NumCharsInLine = line.NumCharsInLine;
        pixelLine.LineWidthBeforeWrap = line.LineWidthBeforeWrap * twipsToPixels;
        pixelLine.ParaTextLength = line.ParaTextLength;
        pixelLine.VisibleWidth = line.VisibleWidth * twipsToPixels;
        pixelLine.WrapPoint = line.WrapPoint;
        pixelLine.UseDash = line.UseDash;
        pixelLine.Hyphenate = line.Hyphenate;
        for (size_t i = 0; i < pixelLine.NumCharsInLine; ++i)
            line.pWidths[i] *= twipsToPixels;
        if (translator->OnWordWrapping(&pixelLine)) {
            line.WrapPoint = pixelLine.WrapPoint;
            line.UseDash = pixelLine.UseDash;
            return true;
        }
    }
    return false;
}
}
}
}   // namespace f4m_14229b530

// @f4 0x14229b720
namespace f4m_14229b720 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v0();
    virtual unsigned int GetCaps(); // +0x08
    virtual void v2();
    virtual void v3();
    virtual bool Load(void* a1, void* a2, void* a3, void* a4, void* a5); // +0x20

    bool CanLoad() {
        return (GetCaps() & 4) != 0;
    }

    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
};

class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual RefCountVImpl* GetStateAddRef(int state) const; // +0x18
};

struct BagHolder {
    char pad00[0x10];
    StateBag Bag;
};

struct Outer {
    char pad00[0x10];
    BagHolder* pHolder;
};

struct Base1 {
    Outer* pOuter;
    char pad08[0x108];
};

struct Derived : public Base1 {
    bool DoLoad(void* unused, void* a3, void* a4, void* a5, void* a6, void* a7);
};

bool Derived::DoLoad(void* unused, void* a3, void* a4, void* a5, void* a6, void* a7) {
    Outer* outer = *reinterpret_cast<Outer**>(reinterpret_cast<char*>(this) - 0x110);
    Ptr<RefCountVImpl> h;
    h.pObject = outer->pHolder->Bag.GetStateAddRef(1);
    if (h.pObject && h.pObject->CanLoad()) {
        return h.pObject->Load(a3, a4, a5, a6, a7);
    }
    return false;
}

}
}   // namespace f4m_14229b720

// @f4 0x14229b7d0
namespace f4m_14229b7d0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace Render { namespace Text {
struct ImageDesc : public RefCountNTSImpl {};
}}

typedef Ptr<Render::Text::ImageDesc> ValPtr;
typedef StringLH_HashNode<ValPtr, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<ValPtr, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14229b7d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_14229b7d0

// @f4 0x14229b970
namespace f4m_14229b970 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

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

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580bc0)(ASString& result);

// src: PC_PDB_2019 0x14229b970
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580bc0)(args.r);
}
}   // namespace f4m_14229b970

// @f4 0x14229b9e0
namespace f4m_14229b9e0 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14229b9e0)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager_14229b9e0 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14229b9e0 {
    uint64_t f0[65];
    StringManager_14229b9e0* StringMgr;
};
struct VM_14229b9e0 {
    uint64_t f0[2];
    VMInner_14229b9e0* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14229b9e0 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14229b9e0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14229b9e0 DAT_146580bd0;

struct UnboxArg_14229b9e0 {
    VM_14229b9e0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14229b9e0(VM_14229b9e0& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty_14229b9e0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14229b9e0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14229b9e0() { pNode->Release(); }
};

void FUN_14229b9e0(
    const void*,
    VM_14229b9e0& vm,
    const ThunkInfo_14229b9e0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14229b9e0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14229b9e0 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580bd0.adj;
        DAT_146580bd0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14229b9e0

// @f4 0x14229bae0
namespace f4m_14229bae0 {
struct VU_14229bae0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bae0(uint32_t u) : VUInt(u) {}
};

struct Value_14229bae0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bae0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229bae0(u);
    }
};

struct VM_14229bae0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bae0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bae0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bae0 DAT_146580be0;

struct UnboxResult_14229bae0 {
    VM_14229bae0* vm;
    Value_14229bae0* result;
    uint32_t val;
    UnboxResult_14229bae0(VM_14229bae0& v, Value_14229bae0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bae0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bae0
void FUN_14229bae0(
    const void*,
    VM_14229bae0& vm,
    const ThunkInfo_14229bae0& ti,
    Value_14229bae0& result
) {
    UnboxResult_14229bae0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580be0.adj;
    DAT_146580be0.fn(self, ur.val);
}
}   // namespace f4m_14229bae0

// @f4 0x14229bbc0
namespace f4m_14229bbc0 {
struct VU_14229bbc0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bbc0(uint32_t u) : VUInt(u) {}
};

struct Value_14229bbc0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bbc0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229bbc0(u);
    }
};

struct VM_14229bbc0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bbc0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bbc0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bbc0 DAT_146580c00;

struct UnboxResult_14229bbc0 {
    VM_14229bbc0* vm;
    Value_14229bbc0* result;
    uint32_t val;
    UnboxResult_14229bbc0(VM_14229bbc0& v, Value_14229bbc0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bbc0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bbc0
void FUN_14229bbc0(
    const void*,
    VM_14229bbc0& vm,
    const ThunkInfo_14229bbc0& ti,
    Value_14229bbc0& result
) {
    UnboxResult_14229bbc0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580c00.adj;
    DAT_146580c00.fn(self, ur.val);
}
}   // namespace f4m_14229bbc0

// @f4 0x14229bca0
namespace f4m_14229bca0 {
struct VU_14229bca0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bca0(uint32_t u) : VUInt(u) {}
};

struct Value_14229bca0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bca0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229bca0(u);
    }
};

struct VM_14229bca0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bca0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bca0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bca0 DAT_146580c20;

struct UnboxResult_14229bca0 {
    VM_14229bca0* vm;
    Value_14229bca0* result;
    uint32_t val;
    UnboxResult_14229bca0(VM_14229bca0& v, Value_14229bca0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bca0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bca0
void FUN_14229bca0(
    const void*,
    VM_14229bca0& vm,
    const ThunkInfo_14229bca0& ti,
    Value_14229bca0& result
) {
    UnboxResult_14229bca0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580c20.adj;
    DAT_146580c20.fn(self, ur.val);
}
}   // namespace f4m_14229bca0

// @f4 0x14229bec0
namespace f4m_14229bec0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580c80)(bool& result);

// src: PC_PDB_2019 0x14229bec0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 13, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject())->*DAT_146580c80)(args.r);
}
}   // namespace f4m_14229bec0

// @f4 0x14229bf50
namespace f4m_14229bf50 {
struct VU_14229bf50 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bf50(uint32_t u) : VUInt(u) {}
};

struct Value_14229bf50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bf50 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14229bf50(u);
    }
};

struct VM_14229bf50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bf50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bf50 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bf50 DAT_146580c90;

struct UnboxResult_14229bf50 {
    VM_14229bf50* vm;
    Value_14229bf50* result;
    uint32_t val;
    UnboxResult_14229bf50(VM_14229bf50& v, Value_14229bf50& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bf50() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bf50
void FUN_14229bf50(
    const void*,
    VM_14229bf50& vm,
    const ThunkInfo_14229bf50& ti,
    Value_14229bf50& result
) {
    UnboxResult_14229bf50 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580c90.adj;
    DAT_146580c90.fn(self, ur.val);
}
}   // namespace f4m_14229bf50

// @f4 0x14229bfc0
namespace f4m_14229bfc0 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890();

    unsigned Flags;
    void* Bonus;
    VU value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double FUN_1421ae900();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return FUN_1421ae900(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee1c10;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_utils::ByteArray>
{
    static const TypeInfo& Get() { return DAT_142ee1c10; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580ca0)(Value& result, Instances::fl_utils::ByteArray* a0, unsigned long a1, unsigned long a2);

// src: PC_PDB_2019 0x14229bfc0
template <>
void ThunkFunc3<Instances::fl_utils::ByteArray, 15, const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV3<Instances::fl_utils::ByteArray*, unsigned long, unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580ca0)(args.Result, args.a0, args.a1, args.a2);
}
}   // namespace f4m_14229bfc0
