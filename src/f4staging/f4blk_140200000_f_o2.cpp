// src/f4staging/f4blk_140200000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14020f640
namespace f4m_14020f640 {
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &rhs) { handle = rhs.handle; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void SetLocationOnReference(const NiPoint3 &);
  void SetAngleOnReferenceZ(float);
  BSPointerHandle<TESObjectREFR> GetHandle();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}
struct RotationMatrix {
  __m128 m_pEntry[4];
  static RotationMatrix MakeZRotation(float angle) {
    RotationMatrix matrix;
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, -angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    matrix.m_pEntry[0] = cs;
    matrix.m_pEntry[1] =
        _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DAT_142c5af30);
    matrix.m_pEntry[2] = DAT_142c5aed0;
    matrix.m_pEntry[3] = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};
class NiMatrix3 {
public:
  struct Row {
    __m128 v;
    Row &operator=(__m128 rhs) {
      v = rhs;
      return *this;
    }
    Row &operator=(const Row &rhs) {
      v = rhs.v;
      return *this;
    }
  };
  Row m_pEntry[3];
  bool ToEulerAnglesZYX(float &, float &, float &) const;
  void Set(const RotationMatrix &r) {
    m_pEntry[0] = r.m_pEntry[0];
    m_pEntry[1] = r.m_pEntry[1];
    m_pEntry[2] = r.m_pEntry[2];
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform operator*(const NiTransform &) const;
};
struct MovingStackedItem {
  NiPoint3 originalLocation, originalRotation;
  NiTransform childTransform;
  BSPointerHandle<TESObjectREFR> handle;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : static_cast<T *>(data); }
  T *end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
extern BSTArray<MovingStackedItem> DAT_1458e07b0;
extern BSTArray<BSPointerHandle<TESObjectREFR>> DAT_1458df740;
extern bool DAT_1436dba80;
extern unsigned FUN_14021f080(BSTArray<BSPointerHandle<TESObjectREFR>> &,
                              const BSPointerHandle<TESObjectREFR> &);
namespace Workshop {
bool IsLocationWithinBuildableArea(const TESObjectREFR &, const NiPoint3 &);
// src: PC_PDB_2019 0x14020f640
void UpdateMovingStackedItems(const TESObjectREFR &arWorkshop,
                              const NiPoint3 &arTransl,
                              float aZRotation) throw() {
  auto first = DAT_1458e07b0.begin();
  DAT_1436dba80 = true;
  auto last = DAT_1458e07b0.end();
  for (; first != last; ++first) {
    auto &item = *first;
    NiPointer<TESObjectREFR> sprefr;
    ReferenceHandles::GetSmartPointer(item.handle, sprefr);
    if (sprefr.ptr) {
      NiTransform parentTransformWS;
      parentTransformWS.m_Translate.x = arTransl.x;
      parentTransformWS.m_Translate.y = arTransl.y;
      parentTransformWS.m_Translate.z = arTransl.z;
      parentTransformWS.m_fScale = 1.0f;
      parentTransformWS.m_Rotate.Set(RotationMatrix::MakeZRotation(aZRotation));
      NiTransform childTransformWS = parentTransformWS * item.childTransform;
      NiPoint3 itemLoc = {childTransformWS.m_Translate.x,
                          childTransformWS.m_Translate.y,
                          childTransformWS.m_Translate.z};
      float itemRot = 0, y = 0, x = 0;
      childTransformWS.m_Rotate.ToEulerAnglesZYX(itemRot, y, x);
      float angle = itemRot;
      sprefr.ptr->SetLocationOnReference(itemLoc);
      sprefr.ptr->SetAngleOnReferenceZ(angle);
      FUN_14021f080(DAT_1458df740, sprefr.ptr->GetHandle());
      if (!IsLocationWithinBuildableArea(arWorkshop, itemLoc))
        DAT_1436dba80 = false;
    }
  }
}
} // namespace Workshop
}   // namespace f4m_14020f640

// @f4 0x14020f8a0
namespace f4m_14020f8a0 {
extern "C" uint8_t DAT_1436dba80;
extern "C" void* DAT_1436dbdd0;
extern "C" uint32_t DAT_1436dbdb4;
extern "C" void* DAT_1436dbdc0;

struct FileData_14020f8a0
{
    uint8_t unk00[0x14];              
    uint32_t index;                   
};

struct TableEntry_14020f8a0
{
    uint32_t key;                     
    uint32_t unk04;                   
    TableEntry_14020f8a0* next;       
};

struct Entity_14020f8a0
{
    void** vtable;                    
    uint8_t unk08[0x12];              
    uint8_t tag;                      
    uint8_t unk1b[0xc5];              
    FileData_14020f8a0* unkE0;        
};

FileData_14020f8a0* FUN_14040bc80(Entity_14020f8a0* object);
void FUN_141b107a0(uint32_t* out, uint32_t index, int zero);
bool FUN_14020e260(Entity_14020f8a0* object);
bool FUN_14014f2a0(FileData_14020f8a0* data);
void FUN_14020efd0(Entity_14020f8a0* object, void* arg, float value);

void FUN_14020f8a0(Entity_14020f8a0* object, void* arg, float value)
{
    DAT_1436dba80 = 1;

    Entity_14020f8a0* found = object->tag == 0x41 ? object : 0;
    FileData_14020f8a0* data;
    if (found != 0)
        data = FUN_14040bc80(object);
    else
        data = object->unkE0;
    uint32_t index = data->index;

    uint32_t local;
    FUN_141b107a0(&local, index, 0);

    void* table = DAT_1436dbdd0;
    if (table != 0)
    {
        uint64_t bucket = (uint64_t)(DAT_1436dbdb4 - 1) & (uint64_t)local;
        TableEntry_14020f8a0* entry = (TableEntry_14020f8a0*)((char*)table + (bucket << 4));
        if (entry != 0 && entry->next != 0)
        {
            void* sentinel = DAT_1436dbdc0;
            TableEntry_14020f8a0* node = entry;
            do
            {
                if (node->key == index)
                    goto foundPath;
                node = node->next;
            } while (node != 0 && node != sentinel);
        }
    }

    if (FUN_14020e260(object))
        goto foundPath;

    bool isNull = ((void* (*)(Entity_14020f8a0*))object->vtable[0x5a8 / 8])(object) == 0;
    if (FUN_14014f2a0(object->unkE0) && isNull)
        goto foundPath;

    ((void (*)(Entity_14020f8a0*))object->vtable[0x580 / 8])(object);
    return;

foundPath:
    FUN_14020efd0(object, arg, value);
}
}   // namespace f4m_14020f8a0

// @f4 0x14020f9b0
namespace f4m_14020f9b0 {
// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155
template <int Bits, int Shift>
struct BSUntypedPointerHandle
{
    unsigned int m_handle;
};

// src: PDB 1.10.155
template <class T, class Handle>
struct BSPointerHandle : Handle
{
};

// src: PDB 1.10.155
struct BSHandleRefObject : NiRefObject
{
    using NiRefObject::DeleteThis;
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

namespace Workshop
{
    // src: PDB 1.10.155
    struct MovingStackedItem
    {
        NiPoint3 EditItemLoc;
        NiPoint3 EditItemRot;
        __declspec(align(16)) NiTransform ParentOffset;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    };
}

// src: PDB 1.10.155
template <class T>
struct BSTArrayConstIterator
{
    const T* pCurrent;
};

// src: PDB 1.10.155
template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
};

// src: PDB 1.10.155
struct HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
};

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155
template <class Interface>
struct BSPointerHandleSmartPointer : NiPointer<TESObjectREFR>
{
};

// src: PDB 1.10.155
struct EmptySplineFunctor
{
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern "C"
{
    extern BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator> DAT_1458e07b0;
    extern BSTArray<unsigned __int64, BSTArrayHeapAllocator> DAT_1458e07c8;

    // Q14: The lookup writes only its out pointer; its boolean result is independent.
    __declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* handle,
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& object);
    void FUN_140223ce0(TESObjectREFR* object, const EmptySplineFunctor& functor);
}

namespace Workshop
{
    void PrepareMovingStackedWires();
}

// src: PC_PDB_2019 0x14020f9b0
void Workshop::PrepareMovingStackedWires()
{
    // src: PDB 1.10.155
    const Workshop::MovingStackedItem* v2;
    TESObjectREFR* m_pObject;
    EmptySplineFunctor arFunc;
    BSTArrayIterator<Workshop::MovingStackedItem> _S106;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
    // Q14: Use the iterator's current pointer as the live range cursor.
    const Workshop::MovingStackedItem*& pBuffer = _S106.pCurrent;

    if (DAT_1458e07c8.data != nullptr)
    {
        DAT_1458e07c8.Deallocate();
        DAT_1458e07c8.size = 0;
    }
    pBuffer = DAT_1458e07b0.size == 0 ? nullptr : static_cast<const Workshop::MovingStackedItem*>(DAT_1458e07b0.data);
    if (DAT_1458e07b0.size == 0)
        v2 = nullptr;
    else
        v2 = static_cast<const Workshop::MovingStackedItem*>(DAT_1458e07b0.data) + DAT_1458e07b0.size;
    for (; pBuffer != v2; ++pBuffer)
    {
        spref.m_pObject = nullptr;
        FUN_14000ac90(&pBuffer->hRef, spref);
        m_pObject = spref.m_pObject;
        FUN_140223ce0(spref.m_pObject, arFunc);
        if (m_pObject != nullptr)
        {
            BSHandleRefObject* handleRef = static_cast<BSHandleRefObject*>(m_pObject);
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&handleRef->m_uiRefCount)) & 0x3FF) == 0)
                handleRef->DeleteThis();
        }
    }
}
}   // namespace f4m_14020f9b0

// @f4 0x14020fa80
namespace f4m_14020fa80 {
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_14021f080(void* a, void* b);
extern "C" char DAT_1458e07c8;

struct Cls_14020fa80 {
    void* vtable;
};

extern "C" uint32_t FUN_14020fa80(Cls_14020fa80* self, void* arg)
{
    void* local;
    void* result = FUN_140411410(arg, &local);
    FUN_14021f080(&DAT_1458e07c8, result);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[0x580 / 8]);
    fn(arg);
    return 1;
}
}   // namespace f4m_14020fa80

// @f4 0x14020fad0
namespace f4m_14020fad0 {
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_14021f080(void* a, void* b);
extern "C" char DAT_1458e07c8;

struct Cls_14020fad0 {
    void* vtable;
};

extern "C" uint32_t FUN_14020fad0(Cls_14020fad0* self)
{
    void* local;
    void* result = FUN_140411410(self, &local);
    FUN_14021f080(&DAT_1458e07c8, result);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0xB0]);
    fn(self);
    return 1;
}
}   // namespace f4m_14020fad0

// @f4 0x14020fb20
namespace f4m_14020fb20 {
struct RefBase_14020fb20
{
    virtual void Reserved();
    virtual void Destroy();
    uint32_t refCount;          // 0x08
};

struct Object_14020fb20
{
    char pad00[0x20];
    RefBase_14020fb20 ref;      // 0x20 (embedded, own vptr)
    char pad30[0xe0 - 0x30];
    void* component;            // 0xe0
};

struct Handle_14020fb20;
struct Manager_14020fb20;

void FUN_14000ab60(Handle_14020fb20* handle, Object_14020fb20** out);
bool FUN_14014f2a0(void* component);
bool FUN_14020e4d0(Object_14020fb20* object);
bool FUN_1401ff400(Manager_14020fb20* self);
bool FUN_1403f4070(Manager_14020fb20* self);
void FUN_140481020(Manager_14020fb20* self, Object_14020fb20* object, void* data);

extern void* DAT_1458df790;

static inline void* QueryTarget_14020fb20(Object_14020fb20* object)
{
    // virtual slot 0x5a8 / 8 on the object's primary vtable
    return (*(void* (***)(Object_14020fb20*))object)[0x5a8 / 8](object);
}

struct Manager_14020fb20
{
    void FUN_14020fb20(Handle_14020fb20* handle, bool force);
};

void Manager_14020fb20::FUN_14020fb20(Handle_14020fb20* handle, bool force)
{
    Object_14020fb20* found = 0;
    FUN_14000ab60(handle, &found);
    Object_14020fb20* object = found;
    if (object)
    {
        bool noTarget = QueryTarget_14020fb20(object) == 0;
        if ((!FUN_14014f2a0(object->component) || !noTarget) && FUN_14020e4d0(object)
            && (force || !FUN_1401ff400(this)) && !FUN_1403f4070(this) && DAT_1458df790)
        {
            FUN_140481020(this, object, DAT_1458df790);
        }
        RefBase_14020fb20* ref = &object->ref;
        if ((_InterlockedExchangeAdd((long*)&ref->refCount, -1) - 1 & 0x3ff) == 0)
            ref->Destroy();
    }
}
}   // namespace f4m_14020fb20
