// src/f4staging/f4blk_1420c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420c45c0
namespace f4m_1420c45c0 {
namespace Scaleform {

// Field names outside the recorded layouts are inferred from their uses.

template<class T> class ListNode {
public:
    T* pPrev;
    T* pNext;
};

template<class C> class Ptr {
public:
    Ptr(C* object) : pObject(object) { if (object) object->AddRef(); }
    Ptr(const Ptr<C>& source)
    {
        if (source.pObject)
            source.pObject->AddRef();
        pObject = source.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }
    Ptr<C>& operator=(const Ptr<C>& source)
    {
        if (source.pObject)
            source.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = source.pObject;
        return *this;
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render {

class TreeCacheNode;
class Context { void* pImpl; };

template<class T> class Matrix3x4 {
    T elements[3][4]; // Three rows of four transform coefficients.
};
class Cxform {
    float M[2][4]; // Multiply and add rows.
};
class RectF {
    float x1, y1, x2, y2;
};
class StateBag {
    size_t tag;
    void* data;
};

namespace ContextImpl {
class EntryChange;
class EntryData {
public:
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
};
class Entry {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            destroyHelper();
    }

    EntryChange* pChange;
    size_t RefCount;
    EntryData* pNative;
    TreeCacheNode* pRenderData;
    Entry* pParent;
    struct PropagateNode : ListNode<PropagateNode> {} Propagate;

protected:
    void destroyHelper();
};
struct EntryPage;
struct SnapshotPage : ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlder;
    SnapshotPage* pNewer;
    EntryData* pData[72]; // One data pointer for each entry in the page.
};
struct EntryPage : ListNode<EntryPage> {
    unsigned UseCount;
    class Snapshot* pSnapshot;
    SnapshotPage* pActive;
};
} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    enum NodeFlags { NF_MaskNode = 0x20 }; // src: reasoned
    class NodeData : public ContextImpl::EntryData {
    public:
        bool IsMaskNode() const { return (Flags & NF_MaskNode) != 0; }

        Matrix3x4<float> M34;
        StateBag States;
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;
    };

    const NodeData* GetReadOnlyData() const
    {
        size_t page = reinterpret_cast<size_t>(this) & ~size_t(4095);
        // The page header occupies the first entry-sized slot.
        ptrdiff_t offset = static_cast<ptrdiff_t>(reinterpret_cast<size_t>(this) - page) - static_cast<ptrdiff_t>(sizeof(ContextImpl::Entry));
        unsigned index = static_cast<unsigned>(offset / static_cast<ptrdiff_t>(sizeof(ContextImpl::Entry)));
        return static_cast<const NodeData*>(reinterpret_cast<const ContextImpl::EntryPage*>(page)->pActive->pData[index]);
    }

    void CopyGeomData(const TreeNode& source);
    void SetVisible(bool visible);
};

class TreeContainer : public TreeNode {
public:
    class NodeArray {
    public:
        struct ArrayData {
            size_t Size;
            size_t Reserve;
            TreeNode* Elements[1];
        };
        bool HasArray() const { return (Data & 1) != 0; }
        TreeNode* const* GetData() const
        {
            TreeNode* const* elements = &pSingle;
            if (HasArray())
                elements = reinterpret_cast<const ArrayData*>(Data & ~size_t(1))->Elements;
            return elements;
        }
        TreeNode* operator[](size_t index) const { return GetData()[index]; }
        union {
            TreeNode* pSingle;
            size_t Data;
        };
    };
    class NodeData : public TreeNode::NodeData {
    public:
        NodeArray Children;
    };

    const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(TreeNode::GetReadOnlyData()); }
    TreeNode* GetAt(size_t index) const { return GetReadOnlyData()->Children[index]; }
    size_t GetSize() const;
    bool Insert(size_t index, TreeNode* node);
    void Remove(size_t index, size_t count);
};

} // namespace Render

namespace GFx {

class Resource {
public:
    void AddRef();
    void Release();
};
class ImageResource : public Resource {};
class MovieDefImpl;

class MovieImpl {
public:
    unsigned char MovieState[0x2fe0]; // members before the render context are not used here
    Render::Context RenderContext;
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();
    size_t RefCount;
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context& context) const;

    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    bool IsVisibleFlagSet() const { return (Flags & Mask_Visible) != 0; }

    enum { Mask_Visible = 0x4000 };
    size_t RefCount;
    void* pRefCountListener;
    void* pParent;
    ASMovieRootBase* pASRoot;
    void* pRefCountGroup;
    void* pIndXFormData;
    void* pGeomData;
    void* pDepthAndClip;
    mutable Ptr<Render::TreeNode> pRenNode;
    float RatioPart;
    float DepthPart;
    float MorphRatio;
    unsigned Id;
    unsigned CreateFrame;
    int Depth;
    unsigned short ClipDepth;
    unsigned short Flags;
};

class DisplayObject : public DisplayObjectBase {
public:
    void* pNameHandle;
    void* pScale9Grid;
    void* pFilters;
    void* pIndirectTransData;
};

namespace AS3 {

namespace Instances { namespace fl_display {
class DisplayObject {};
class Bitmap : public DisplayObject {
public:
    ImageResource* GetImageResource() const;
};
} }

template<class T> class SPtr {
public:
    T* GetPtr() const
    {
        if (reinterpret_cast<size_t>(pObject) & 1)
            return reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
        return pObject;
    }
    T* pObject;
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};

class AvmDisplayObj : public AvmDisplayObjBase {
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const { return pAS3RawPtr.pObject ? pAS3RawPtr.GetPtr() : pAS3Obj.GetPtr(); }

    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
    SPtr<Instances::fl_display::DisplayObject> pAS3RawPtr;
    DisplayObject* pDispObj;
    void* pClass;
    void* pLoaderInfo;
    void* pAvmObjImpl;
};

class AvmBitmap : public DisplayObject, public AvmDisplayObj {
public:
    Instances::fl_display::Bitmap* GetAS3Bitmap() const { return static_cast<Instances::fl_display::Bitmap*>(GetAS3Obj()); }
    Render::TreeNode* RecreateRenderNode() const;

    Ptr<MovieDefImpl> pDefImpl;
    Ptr<ImageResource> pImage;
};

// src: PC_PDB_2019 0x1420c45c0
Render::TreeNode* AvmBitmap::RecreateRenderNode() const
{
    Instances::fl_display::Bitmap* bmp = GetAS3Bitmap();
    Render::TreeNode* renNode = pRenNode;
    Render::TreeContainer* parent = 0;
    size_t index = ~0u;
    bool hadRenNode = renNode != 0;
    if (bmp)
    {
        if (renNode && renNode->pParent)
        {
            // a mask node is not in its parent's child list
            if (!renNode->GetReadOnlyData()->IsMaskNode())
                parent = static_cast<Render::TreeContainer*>(renNode->pParent);
            index = 0;
            for (size_t n = parent->GetSize(); index < n; ++index)
            {
                if (parent->GetAt(index) == renNode)
                    break;
            }
            parent->Remove(index, 1);
        }
        ImageResource* image = bmp->GetImageResource();
        if (image)
            const_cast<AvmBitmap*>(this)->pImage = image;
    }
    if (hadRenNode)
    {
        Ptr<Render::TreeNode> oldRenNode = pRenNode;
        pRenNode = CreateRenderNode(GetMovieImpl()->RenderContext);
        if (pRenNode)
        {
            if (oldRenNode)
                pRenNode->CopyGeomData(*oldRenNode);
            else
                pRenNode->SetVisible(IsVisibleFlagSet());
            if (parent)
                parent->Insert(index, pRenNode);
        }
    }
    return pRenNode;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c45c0

// @f4 0x1420c49d0
namespace f4m_1420c49d0 {
namespace Scaleform {
struct MemoryHeap {
  struct Interface {
    void (*heapOperations[12])();
    void (*Free)(MemoryHeap *, void *);
  } *methods;
};
extern MemoryHeap *DAT_146577eb0;
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount;
  void ReleaseNode();
};
namespace AS3 {
class Traits;
class Class;
class VM;
struct RefCountObj {
  char GCState[32];
  unsigned RefCount;
};
struct StrNode {
  int RefCount;
};

class Object : public RefCountObj {
public:
  Traits *pTraits;
};
class Class : public Object {};
namespace Instances {
namespace fl {
class Namespace : public RefCountObj {};
} // namespace fl
class Function : public Object {};
class ThunkFunction : public Function {};
} // namespace Instances
namespace ClassTraits {
class Traits;
}
namespace InstanceTraits {
class Traits;
}
struct ValueData {
  unsigned long Flags;
  StrNode *Bonus;
  struct Payload {
    union {
      void *V1;
      const void *TraitsPointer;
      InstanceTraits::Traits *ITr;
      ClassTraits::Traits *CTr;
      Instances::fl::Namespace *NamespaceValue;
      Object *ObjectValue;
      Class *ClassValue;
      Instances::Function *FunctionValue;
      Instances::ThunkFunction *ThunkFunctionValue;
    };
    union {
      void *V2;
      Object *ClosureObject;
    };
  } value;
  explicit ValueData(unsigned long flags) : Flags(flags), Bonus(0) {}
  ValueData(const ValueData &other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
};
class Value : public ValueData {
public:
  enum Kind {
    Undefined,
    InstanceTraitsKind = 8,
    ClassTraitsKind,
    String,
    Namespace,
    Object,
    Class,
    Function,
    ThunkFunction,
    ThunkClosure,
    VTableClosure
  };
  enum TraceNullType { NotNull, MaybeNull = 2 };
  Kind GetKind() const { return Kind(Flags & 31); }
  bool IsNull() const {
    const Kind kind = GetKind();
    return ((kind >= Object && kind <= ThunkFunction) || kind == String) && !value.V1;
  }
  static void *operator new(unsigned long long, void *p) throw() { return p; }
  static void operator delete(void *, void *) throw() {}
  Value() : ValueData(0) {}
  __forceinline Value(const Value &v) : ValueData(v) { v.AddRef(); }
  static __forceinline void retain(RefCountObj *object) {
    if (object)
      object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
  }
  inline void AddRef() const {
    const Kind kind = Kind(Flags & 31);
    if (kind > ClassTraitsKind) {
      if ((unsigned char)(Flags >> 9) & 1) {
        ++Bonus->RefCount;
      } else {
        switch (kind) {
        case String:
          ++static_cast<ASStringNode *>(value.V1)->RefCount;
          break;
        case Namespace:
        case Object:
        case Class:
        case Function:
        case ThunkFunction:
          retain(static_cast<RefCountObj *>(value.V1));
          break;
        case ThunkClosure:
        case VTableClosure:
          retain(static_cast<RefCountObj *>(value.V2));
          break;
        }
      }
    }
  }

private:
  // Strong values pass their own address to the release routine.
  void FUN_1420c6890();

public:
  __forceinline ~Value() {
    const unsigned flags = Flags;
    if ((int)(flags & 0x1f) > 9) {
      if ((unsigned char)(flags >> 9) & 1) {
        StrNode *proxy = static_cast<StrNode *>(Bonus);
        if (--proxy->RefCount == 0)
          DAT_146577eb0->methods->Free(DAT_146577eb0, proxy);
        Flags = flags & 0xfffffde0;
        Bonus = 0;
        value.V1 = 0;
        value.V2 = 0;
      } else {
        FUN_1420c6890();
      }
    }
  }
};

extern void FUN_1420c6790(RefCountObj *object);
template <class T> __forceinline void releaseObject(T *&reference) {
  const size_t address = reinterpret_cast<size_t>(reference);
  if (address & 1) {
    reference = reinterpret_cast<T *>(address - 1);
    return;
  }
  RefCountObj *object = static_cast<RefCountObj *>(reference);
  if (object && (object->RefCount & 0x3fffff)) {
    --object->RefCount;
    FUN_1420c6790(object);
  }
}
// @f4-second-body 0x1420c6890
void Value::FUN_1420c6890() {
  switch (Kind(Flags & 31)) {
  case String: {
    ASStringNode *node = static_cast<ASStringNode *>(value.V1);
    if (!--node->RefCount)
      node->ReleaseNode();
    break;
  }
  case Namespace:
    releaseObject(value.NamespaceValue);
    break;
  case Object:
    releaseObject(value.ObjectValue);
    break;
  case Class:
    releaseObject(value.ClassValue);
    break;
  case Function:
    releaseObject(value.FunctionValue);
    break;
  case ThunkFunction:
    releaseObject(value.ThunkFunctionValue);
    break;
  case ThunkClosure:
  case VTableClosure:
    releaseObject(value.ClosureObject);
    break;
  }
}

namespace TR {
class State;
}
class Traits {
public:
  char traitState[0x88];
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits
namespace ClassTraits {
class Traits : public AS3::Traits {
public:
  char ClassState[64];
  InstanceTraits::Traits *ITraits;
  InstanceTraits::Traits *ThunkTraits;
  char functionState[16];
  InstanceTraits::Traits *VTableFunctionTraits;
};
} // namespace ClassTraits
class VM {
public:
  char RuntimeState[464];
  ClassTraits::Traits *TraitsClassClass, *TraitsObject;
  ClassTraits::Traits *TraitsNamespace, *TraitsFunction, *TraitsBoolean, *TraitsNumber, *TraitsInt,
      *TraitsUint, *TraitsString;
  char BuiltinTraits[88];
  ClassTraits::Traits *TraitsVoid;
};

// Trait lookup receives the VM first and the inspected value by reference.
// @f4-second-body 0x1420ae7f0
Traits &FUN_1420ae7f0(const VM *vm, const Value &value) {
  enum Kind {
    Boolean = 1,
    Int,
    UInt,
    Number,
    Thunk,
    MethodIndex,
    VTableIndex,
    InstanceTraitsValue,
    ClassTraitsValue,
    String,
    Namespace,
    Object,
    Class,
    Function,
    ThunkFunction,
    ThunkClosure,
    VTableClosure
  };
  const Kind kind = static_cast<Kind>(value.Flags & 31);
  switch (kind) {
  case Boolean:
    return *vm->TraitsBoolean->ITraits;
  case Int:
    return *vm->TraitsInt->ITraits;
  case UInt:
    return *vm->TraitsUint->ITraits;
  case Number:
    return *vm->TraitsNumber->ITraits;
  case String:
    return value.value.V1 ? *vm->TraitsString->ITraits : *vm->TraitsObject->ITraits;
  case Namespace:
    return *vm->TraitsNamespace->ITraits;
  case Object:
  case Class:
  case Function:
  case ThunkFunction:
    if (value.IsNull())
      return *vm->TraitsObject->ITraits;
    return *value.value.ObjectValue->pTraits;
  case Thunk:
  case ThunkClosure:
    return *vm->TraitsFunction->ThunkTraits;
  case VTableIndex:
  case VTableClosure:
    return *vm->TraitsFunction->VTableFunctionTraits;
  case InstanceTraitsValue:
  case ClassTraitsValue:
    return *static_cast<Traits *>(value.value.V1);
  default:
    return *vm->TraitsVoid;
  }
}

struct VMFile {
  char fileState[40];
  VM *pVM;
  void *domain;
};
struct CallFrame {
  char frameState[40];
  VMFile *pFile;
};
struct ValueArray;
// Resize receives the operand array, its heap and the new element count.
extern void FUN_1420cbf50(ValueArray *array, const void *heap, size_t newSize);
// This array stores 32-byte stack values. Size and heap follow the data pointer.
struct ValueArray {
  Value *Data;
  size_t Size, Capacity;
  void *pHeap;
  const Value &Back() const { return Data[Size - 1]; }
  // The stack array returns its last Value through the member return slot.
  Value FUN_1420be580();
};
// @f4-second-body 0x1420be580
Value ValueArray::FUN_1420be580() {
  Value result(Data[Size - 1]);
  size_t next = Size - 1;
  size_t previous = Size;
  FUN_1420cbf50(this, pHeap, next);
  if (next > previous) {
    Value *slot = Data + previous;
    for (size_t n = next - previous; n; --n, ++slot)
      new (slot) Value();
  }
  return result;
}

namespace Abc {
struct Code {
  enum OpCode { OpGetSlot = 0x6c };
};
} // namespace Abc
class Tracer {
public:
  char flashState[32];
  CallFrame *CF;
  VM &GetVM() const { return *CF->pFile->pVM; }
  __forceinline Traits *GetTraits(const Value &v) const {
    Traits *result;
    switch (v.GetKind()) {
    case Value::Undefined:
      result = GetVM().TraitsVoid;
      break;
    case Value::InstanceTraitsKind:
      result = static_cast<InstanceTraits::Traits *>(v.value.V1);
      break;
    case Value::ClassTraitsKind:
      result = static_cast<ClassTraits::Traits *>(v.value.V1);
      break;
    default:
      result = &FUN_1420ae7f0(&GetVM(), v);
      break;
    }
    if (result && result == GetVM().TraitsClassClass)
      result = GetVM().TraitsObject;
    return result;
  }
  bool IsNotNullableType(const InstanceTraits::Traits *tr) const {
    const VM &vm = GetVM();
    return tr == vm.TraitsInt->ITraits || tr == vm.TraitsUint->ITraits ||
           tr == vm.TraitsNumber->ITraits || tr == vm.TraitsBoolean->ITraits;
  }
  Value::TraceNullType CanBeNull(const InstanceTraits::Traits &type) const {
    return IsNotNullableType(&type) ? Value::NotNull : Value::MaybeNull;
  }

private:
  friend class TR::State;
  void PushNewOpCode(Abc::Code::OpCode);
};
namespace TR {
class State {
  Tracer *pTracer;
  size_t BCP, OpcodeCP;
  ValueArray Registers, OpStack;
  const Traits *GetValueTraits(const Value &) const;

public:
  void ConvertOpTo(InstanceTraits::Traits &, Value::TraceNullType);

private:
  void RefineOpCodeStack2(Abc::Code::OpCode, InstanceTraits::Traits &, Abc::Code::OpCode);
};

// src: PC_PDB_2019 0x1420c49d0
void State::RefineOpCodeStack2(Abc::Code::OpCode opcode, InstanceTraits::Traits &type,
                               Abc::Code::OpCode op) {
  Value rhs = OpStack.FUN_1420be580();
  if (GetValueTraits(OpStack.Back()) == &type && pTracer->GetTraits(rhs) == &type) {
    pTracer->PushNewOpCode(op);
  } else {
    pTracer->PushNewOpCode(opcode);
    ConvertOpTo(type, pTracer->CanBeNull(type));
  }
}
} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c49d0
