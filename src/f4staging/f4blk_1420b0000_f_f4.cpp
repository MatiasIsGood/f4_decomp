// src/f4staging/f4blk_1420b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420bf030
namespace f4m_1420bf030 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmTextField.cpp, AvmTextField::ProceedImageSubstitution (line 305)
// src: Scaleform GFx 4.3.28, AS3_Value.h/.cpp (Value, CheckResult), AS3_Object.h/.cpp (Multiname),
//      Abc/AS3_Abc_Type.h (SPtr), AS3_GC.h (RefCountBaseGC), GFx_ASString.h, Kernel/SF_RefCount.h,
//      Render/Text/Text_Core.h (ImageDesc), Text_DocView.h (ImageSubstitutor), GFx_ImageCreator.h
// src: PC_PDB_2019 0x1420bf030

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void vf11();
    virtual void Free(void* p);
    virtual void vf13();
    virtual void vf14();
    virtual MemoryHeap* GetAllocHeap(const void* p);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct MemAddressStub;
typedef MemAddressStub* MemAddressPtr;

class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    static void* Alloc(UPInt size) { return DAT_146577eb0->Alloc(size); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static MemoryHeap* GetHeapByAddress(const void* p) { return DAT_146577eb0->GetAllocHeap(p); }
};

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static void Prefetch(const void * p, int offset)
    {
        return _mm_prefetch( (const char*)p + offset, _MM_HINT_T1 );
    }

    template<class T>
    static void PrefetchObj( const T * obj )
    {
        static const int cacheLineSize = 32;
        switch((sizeof(T)-1)/cacheLineSize)
        {
            default:
            case 7: Prefetch(obj, 7*cacheLineSize);
            case 6: Prefetch(obj, 6*cacheLineSize);
            case 5: Prefetch(obj, 5*cacheLineSize);
            case 4: Prefetch(obj, 4*cacheLineSize);
            case 3: Prefetch(obj, 3*cacheLineSize);
            case 2: Prefetch(obj, 2*cacheLineSize);
            case 1: Prefetch(obj, 1*cacheLineSize);
            case 0: Prefetch(obj, 0*cacheLineSize);
        }
    }
};

} // SSE

typedef SSE::InstructionSet IS;

} // SIMD

template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz) { void* p = Memory::Alloc(sz); return p; }
    void operator delete(void* p) { Memory::Free(p); }
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }

    void* operator new(UPInt sz, MemAddressPtr adr);
    void operator delete(void* p);
    void operator delete(void* p, MemAddressPtr);
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    enum { StatType = Stat };
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt Capacity;
};

template<class T, int SID> struct AllocatorLH {};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    ArrayData()
        : BaseType() { }
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

protected:
    ArrayData   Data;
};

template<class T, int SID=2, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >       BaseType;

    ArrayLH() : BaseType() {}
};

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};
void LogDebugMessage(LogMessageId id, const char* fmt, ...);
enum { Log_Warning = 0x21000 };

class StringBuffer
{
    char* pData;
    UPInt Size;
    UPInt BufferSize;
    UPInt GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap* pHeap;

public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();
    const char* ToCStr() const { return (pData) ? pData : ""; }
};

namespace UTF8Util {
    UPInt DecodeString(wchar_t* pbuff, const char* putf8str, SPInt bytesLen = -1);
}

namespace Render {

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

struct ImageRect
{
    int x1, y1, x2, y2;
    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }
};

template<typename T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    inline Matrix2x4();
    void SetIdentity();
    Matrix2x4& AppendScaling(T sx, T sy);
    inline Matrix2x4& AppendTranslation(T sx, T sy);
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
inline Matrix2x4<T>& Matrix2x4<T>::AppendTranslation(T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}

template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

typedef Matrix2x4<float> Matrix2F;

class ImageBase
{
public:
    enum ImageType { Type_ImageBase, Type_Image };
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual void Reserved4();
    virtual void Reserved5();
    virtual ImageRect GetRect() const;
};

class Image : public ImageBase {};
class ImageSource : public Image {};

namespace Text {

struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
    typedef Matrix2F MatrixType;

    Ptr<Image> pImage;
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    MatrixType Matrix;

    ImageDesc() : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0) {}
};

class DocView
{
public:
    struct ImageSubstitutor : public NewOverrideBase<74>
    {
        struct Element
        {
            wchar_t SubString[20];
            Ptr<ImageDesc> pImageDesc;
            UByte SubStringLen;
        };
        ArrayLH<Element> Elements;

        void AddImageDesc(const Element& elem);
    };

    ImageSubstitutor* CreateImageSubstitutor()
    {
        if (!pImageSubstitutor)
            pImageSubstitutor = new ImageSubstitutor;
        return pImageSubstitutor;
    }
    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }

    enum
    {
        RTFlags_ReformatReq = 0x1,
        RTFlags_CompleteReformatReq = 0x2
    };

    char pad0[0x30];
    ImageSubstitutor* pImageSubstitutor;
    char pad1[0x14b - 0x38];
    UInt8 RTFlags;
};

} // namespace Text
} // namespace Render

namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    ASStringManager* GetManager() const { return pManager; }

    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
    bool    IsNull() const;
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other): pNode(other.pNode) {}

    ASStringNode*  pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }

public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    bool        IsEmpty() const         { return pNode->Size == 0; }
    bool        IsNull() const;
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    unsigned        GetLength() const;
    ASStringNode*   SubstringNode(int start, int end) const;
    char operator [] (unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }

    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    ASString    Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASString   CreateConstString(const char *pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode*  CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
};

inline
bool ASStringNode::IsNull() const
{
    return this == pManager->GetNullStringNode();
}

inline
bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

class ASStringBuiltinManager
{
    ASStringNodeHolder  Builtins[65];
    ASStringManager*    pStringManager;
public:
    ASString        CreateConstString(const char *pstr) const       { return pStringManager->CreateConstString(pstr); }
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};

class Resource
{
public:
    virtual ~Resource();
    virtual void Reserved1();
    virtual unsigned GetResourceType() const;
    void AddRef();
    void Release();
    int RefCount;
    void* pLib;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* pImage;
    Render::ImageBase* GetImage() const { return pImage; }
};

class Log;
class FileOpener;
class ImageFileHandlerRegistry;
class Movie;

class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };
    CreateType      Type;
    MemoryHeap*     pHeap;
    unsigned        Use;
    unsigned        RUse;
    Log*            pLog;
    FileOpener*     pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie*          pMovie;

    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = 1,
                    unsigned resourceUse = 1)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};

class String;

class ImageCreator : public RefCountVImpl
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, RefCountVImpl* pstate);
    virtual RefCountVImpl* GetStateAddRef(int state) const;

    inline Ptr<ImageCreator> GetImageCreator() const;
};

inline Ptr<ImageCreator> StateBag::GetImageCreator() const
{
    return *(ImageCreator*)GetStateAddRef(14);
}

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    void LogScriptWarning(const char* pfmt, ...) const;
};

class DisplayObjectBaseRoot
{
public:
    virtual ~DisplayObjectBaseRoot();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45();
    virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50();
    virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60();
    virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64(); virtual void vf65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    int RefCount;
    void* pWeakProxy;
};

class DisplayObjectBase : public DisplayObjectBaseRoot, public LogBase<DisplayObjectBase>
{
};

class DisplayObject : public DisplayObjectBase
{
public:
    ASString GetName() const;
};

class TextField : public DisplayObject
{
public:
    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor() { return pDocument->CreateImageSubstitutor(); }
    void ForceCompleteReformat() { pDocument->SetCompleteReformatReq(); }
    void AddIdImageDescAssoc(const char* idStr, Render::Text::ImageDesc* pdesc);
    void SetDirtyFlag();

    char pad[0xe0 - 0x20];
    Render::Text::DocView* pDocument;
};

namespace AS3 {

typedef ASStringBuiltinManager StringManager;

class WeakProxy
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            Memory::Free(this);
    }
    int RefCount;
};

class Object;
class Class;
class ThunkInfo;
class Traits;
class VM;
class VMAppDomain;
class Multiname;
namespace Instances { class Function; class ThunkFunction; namespace fl { class Namespace; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    void DoNotCheck() const
    {
    }

    CheckResult& operator =(bool v)
    {
        Result = v;
        return *this;
    }

private:
    CheckResult& operator =(const CheckResult& other);

private:
    bool Result;
};

template <int Stat>
class RefCountBaseGC
{
    enum
    {
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0
    };

    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;

private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pRCC;
    void*    pNext;
    void*    pPrev;

    mutable UInt32 RefCount;
};

template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr();

public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& SetPtr(ObjType* p);

    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType& operator*() const
    {
        return *pObject;
    }
    ObjType*  GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    mutable ObjType* pObject;
};

enum BuiltinTraitsType
{
    Traits_QName = 12
};

class Traits
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (~IsClass & 1) != 0; }

    char pad0[0x70];
    UInt8 b0 : 1;
    UInt8 b1 : 1;
    UInt8 b2 : 1;
    UInt8 b3 : 1;
    UInt8 b4 : 1;
    UInt8 IsClass : 1;
    char pad1[4];
    BuiltinTraitsType TraitsType;
};

class Object : public GASRefCountBase
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual CheckResult GetProperty(const Multiname& prop_name, class Value& value);

    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
};

class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }

    char pad[0x10];
    ASString LocalName;
    SPtr<Namespace> Ns;
};

} // namespace fl

namespace fl_display {

class BitmapData : public Object
{
public:
    ImageResource* GetImageResource();
};

} // namespace fl_display
} // namespace Instances

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    typedef double Number;

    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }

    Value() : Flags(kUndefined)
    {
    }

    inline Value(const ASString& v);

    ~Value()
    {
        Release();
    }

    inline void AssignUnsafe(const Value& other);
    inline void Assign(const ASString& v);
    Value& operator =(const ASString& v) { Assign(v); return *this; }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    ASString AsString() const
    {
        return ASString(value);
    }
    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }
    ASStringNode* GetStringNode() const
    {
        return value;
    }

    CheckResult Convert2NumberInline(Number& result) const;
    CheckResult Convert2Number(Number& result) const
    {
        return Convert2NumberInline(result);
    }
    CheckResult Convert2String(ASString& result) const;
    CheckResult Convert2String(StringBuffer& result) const;
    inline CheckResult ToStringValue(StringManager& sm);

private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    void AddRefString() const
    {
        value.VS._1.VStr->AddRef();
    }
    inline void AddRefObject() const;
    inline void AddRefClosure() const;
    inline void AddRefInternal() const;
    inline void ReleaseInternal();

    inline void AddRefWeakRef() const;
    inline void ReleaseWeakRef();

    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }

    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }

    public:
        double  VNumber;
        VStruct VS;
    };

private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};

inline
void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

inline
void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

inline void Value::AddRefInternal() const
{
    KindType k = GetKind();
    switch(k)
    {
    case kString:
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
        AddRefObject();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        AddRefClosure();
        break;
    default:
        break;
    }
}

inline void Value::ReleaseInternal()
{
    const Value::KindType kind = GetKind();
    switch(kind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* ns = value.VS._1.VNs;

            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }

        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;

            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }

        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;

            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }

        break;
    default:
        break;
    }
}

inline void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

inline void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

inline Value::Value(const ASString& v)
: Flags(kString)
, value(v.GetNode())
{
    if (v.IsNull())
    {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
        AddRefString();
}

inline void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

inline void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

inline CheckResult Value::ToStringValue(StringManager& sm)
{
    CheckResult rc = true;
    ASString r = sm.CreateEmptyString();

    if (Convert2String(r))
        *this = r;
    else
        rc = false;

    return rc;
}

inline bool IsQNameObject(const Value& v)
{
    bool result = false;

    if (v.IsObject() && v.GetObject())
    {
        Traits& tr = v.GetObject()->GetTraits();

        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }

    return result;
}

namespace Abc
{
    enum MultinameKindBits { MN_NS_Qualified = 0x00, MN_NS_Runtime = 0x01, MN_NS_Multi = 0x02, MN_NS_Mask = 0x03, MN_NameLate = 0x04, MN_Attr = 0x08 };
    enum MultinameKind
    {
        MN_QName = MN_NS_Qualified
    };
}

class Multiname
{
public:
    inline Multiname(Instances::fl::Namespace& ns, const Value& name);
    ~Multiname();

    Abc::MultinameKind GetKind() const
    {
        return Kind;
    }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }

protected:
    inline void SetRTNameUnsafe(const Value& nameVal);

private:
    inline void SetFromQName(const Value& nameVal);
    inline void PostProcessName(const bool fromQName);

    void setKind(Abc::MultinameKind kind)
    {
        Kind = kind;
    }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

inline Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
: Kind(Abc::MN_QName)
, Obj(&ns)
{
    SetRTNameUnsafe(name);
}

inline void Multiname::PostProcessName(const bool fromQName)
{
    if (Name.IsString() && !fromQName)
    {
        const ASString name = Name.AsString();

        if (!name.IsEmpty() && name[0] == '@')
        {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}

inline void Multiname::SetFromQName(const Value& nameVal)
{
    Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

    Name = qn->GetLocalName();
    PostProcessName(true);

    Obj = qn->Ns;

    setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}

inline void Multiname::SetRTNameUnsafe(const Value& nameVal)
{
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else
    {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}

class VM
{
public:
    char pad0[0x10];
    StringManager& StringManagerRef;
    char pad1[0x1a0 - 0x18];
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;

    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
};

class AvmTextField
{
public:
    char pad[0x18];
    DisplayObject* pDispObj;

    TextField* GetTextField() const
    {
        return static_cast<TextField*>(pDispObj);
    }
    ASString GetName() const { return pDispObj->GetName(); }
    void SetDirtyFlag() { GetTextField()->SetDirtyFlag(); }

    void ProceedImageSubstitution(VM& vm, int idx, const Value& ve);
};

void AvmTextField::ProceedImageSubstitution(VM& vm, int idx, const Value& ve)
{
    using namespace Render;

    if (ve.IsObject())
    {
        TextField* ptextField = GetTextField();
        Object* peobj = static_cast<Object*>(ve.GetObject());
        Value val;
        Text::DocView::ImageSubstitutor* pimgSubst = ptextField->CreateImageSubstitutor();
        if (!pimgSubst)
            return;
        Text::DocView::ImageSubstitutor::Element isElem;

        AS3::Multiname mn(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("subString"));
        if (peobj->GetProperty(mn, val))
        {
            val.ToStringValue(vm.GetStringManager()).DoNotCheck();
            ASString str = ASString(val.GetStringNode());
            UPInt wstrLen = str.GetLength();

            if (wstrLen > 15)
            {
                ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - length of subString should not exceed 15 characters",
                    GetName().ToCStr(), idx);
                return;
            }
            UTF8Util::DecodeString(isElem.SubString, str.ToCStr(), str.GetSize() + 1);
            isElem.SubStringLen = (UByte)wstrLen;
        }
        else
        {
            ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - subString should be specified",
                GetName().ToCStr(), idx);
            return;
        }
        float screenWidth = 0, screenHeight = 0;
        float origWidth = 0, origHeight = 0;
        float baseLineX = 0, baseLineY = 0;
        const char* idStr = 0;
        Ptr<Render::Image> img;

        AS3::Multiname mn1(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("image"));
        if (peobj->GetProperty(mn1, val))
        {
            if (vm.IsOfType(val, "flash.display.BitmapData", vm.GetCurrentAppDomain()))
            {
                Instances::fl_display::BitmapData* pbmpData = static_cast<Instances::fl_display::BitmapData*>(val.GetObject());
                ImageResource* pimgRes = pbmpData->GetImageResource();
                Ptr<MovieDefImpl> md = pDispObj->GetResourceMovieDef();
                if (pimgRes->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
                    img = static_cast<Render::Image*>(pimgRes->GetImage());
                else
                {
                    if (!md->GetImageCreator())
                        LogDebugMessage(Log_Warning, "ImageCreator is null in ProceedImageSubstitution");
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(this));
                        img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<Render::ImageSource*>(pimgRes->GetImage()));
                    }
                }
                if (img)
                {
                    Render::ImageRect dimr = img->GetRect();
                    origWidth  = (float)dimr.Width();
                    origHeight = (float)dimr.Height();
                    screenWidth  = PixelsToTwips(origWidth);
                    screenHeight = PixelsToTwips(origHeight);
                    if (origWidth == 0 || origHeight == 0)
                    {
                        ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - image has one zero dimension",
                            GetName().ToCStr(), idx);
                        return;
                    }
                }
            }
        }
        if (!img)
        {
            ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - 'image' is not specified or not a BitmapData",
                GetName().ToCStr(), idx);
            return;
        }
        AS3::Multiname mn2(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("width"));
        if (peobj->GetProperty(mn2, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            screenWidth = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn3(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("height"));
        if (peobj->GetProperty(mn3, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            screenHeight = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn4(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("baseLineX"));
        if (peobj->GetProperty(mn4, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            baseLineX = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn5(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("baseLineY"));
        if (peobj->GetProperty(mn5, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            baseLineY = (float)PixelsToTwips(v);
        }
        else
        {
            baseLineY = origHeight - PixelsToTwips(1.0f);
        }
        AS3::Multiname mn6(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("id"));
        StringBuffer sb;
        if (peobj->GetProperty(mn6, val))
        {
            val.Convert2String(sb).DoNotCheck();
            idStr = sb.ToCStr();
        }

        isElem.pImageDesc = *new((MemAddressPtr)ptextField) Text::ImageDesc;
        isElem.pImageDesc->pImage       = img;
        isElem.pImageDesc->BaseLineX    = TwipsToPixels(baseLineX);
        isElem.pImageDesc->BaseLineY    = TwipsToPixels(baseLineY);
        isElem.pImageDesc->ScreenWidth  = screenWidth;
        isElem.pImageDesc->ScreenHeight = screenHeight;
        if (idStr)
            ptextField->AddIdImageDescAssoc(idStr, isElem.pImageDesc);
        isElem.pImageDesc->Matrix.AppendTranslation(-isElem.pImageDesc->BaseLineX, -isElem.pImageDesc->BaseLineY);
        isElem.pImageDesc->Matrix.AppendScaling(isElem.pImageDesc->ScreenWidth/origWidth,
            isElem.pImageDesc->ScreenHeight/origHeight);

        pimgSubst->AddImageDesc(isElem);
        ptextField->ForceCompleteReformat();
        SetDirtyFlag();
    }
}

}}} // Scaleform::GFx::AS3
}   // namespace f4m_1420bf030
