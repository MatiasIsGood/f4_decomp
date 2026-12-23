// src/f4staging/f4blk_1403b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1403bf7f0
namespace f4m_1403bf7f0 {
extern const char DAT_142c87458[];
class BSFile {
public:
  struct Methods {
    void *beforeRead[5];
    unsigned __int64 (*read)(BSFile *, void *, unsigned __int64);
    void *beforeSeek[3];
    bool (*seek)(BSFile *, int, int);
    void *tell;
    unsigned __int64 (*size)(BSFile *);
  } *methods;
  unsigned __int64 position;
};
class NiMatrix3 {
public:
  __declspec(align(16)) float entry[3][4];
};
class TESObjectCELL : public TESForm {
public:
  struct RENDER_FAILURE_DATA {
    unsigned draws, triangles, lights, shadows;
    unsigned __int64 resourceSize;
    unsigned type;
    TESObjectCELL *cell;
    float x, y, z;
    NiMatrix3 rotationStorage;
    RENDER_FAILURE_DATA()
        : draws(1200), triangles(800000), lights(100), shadows(15),
          resourceSize(~0ULL), type(8) {}
  };
  static void LoadRenderFailureData(BSFile *,
                                    BSSimpleList<RENDER_FAILURE_DATA *> *);
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, unsigned __int64, unsigned, bool);
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_141b90da0(NiMatrix3 *, float, float, float);
extern const float DAT_1436e9b00;
extern void *FUN_140042ee0(unsigned __int64);
extern void FUN_140021bd0(void *);
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 103; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
inline void *AllocateRecord(size_t size) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

// src: PC_PDB_2019 0x1403bf7f0
void TESObjectCELL::LoadRenderFailureData(
    BSFile *apFile, BSSimpleList<RENDER_FAILURE_DATA *> *apOutList) {
  MemoryContext context;
  if (!apFile || !apOutList || !apFile->methods->seek(apFile, 0, 0))
    return;
  unsigned size = static_cast<unsigned>(apFile->methods->size(apFile));
  char *buffer = static_cast<char *>(FUN_140042ee0(size));
  apFile->position += apFile->methods->read(apFile, buffer, size);
  unsigned lineNumber = 0;
  unsigned used = 0;
  char *line = buffer;
  char *end = strchr(line, '\n');
  while (end) {
    *end = 0;
    unsigned length = static_cast<unsigned>(strlen(line));
    if (lineNumber) {
      RENDER_FAILURE_DATA *record =
          new (AllocateRecord(sizeof(RENDER_FAILURE_DATA))) RENDER_FAILURE_DATA;
      unsigned icellID = 0;
      float fz = 0, fy = 0, fx = 0;
      sscanf_s(line, DAT_142c87458, &icellID, &record->x, &record->y,
               &record->z, &fx, &fy, &fz, &record->resourceSize, &record->draws,
               &record->triangles, &record->lights, &record->shadows);
      TESObjectCELL *cell =
          dynamic_cast<TESObjectCELL *>(FUN_140152c90(icellID));
      const float scale = DAT_1436e9b00;
      record->cell = cell;
      fx *= scale;
      fy *= scale;
      fz *= scale;
      FUN_141b90da0(&record->rotationStorage, fx, fy, fz);
      typedef BSSimpleList<RENDER_FAILURE_DATA *> Node;
      Node *tail = apOutList;
      while (tail->m_pkNext)
        tail = tail->m_pkNext;
      if (tail->m_item) {
        const Node entry = {record, 0};
        tail->m_pkNext = new (AllocateRecord(sizeof(Node))) Node(entry);
      } else
        tail->m_item = record;
    }
    used += length;
    ++lineNumber;
    if (used >= size)
      break;
    line = end + 1;
    end = strchr(line, '\n');
  }
  FUN_140021bd0(buffer);
}
}   // namespace f4m_1403bf7f0

// @f4 0x1403bfbc0
namespace f4m_1403bfbc0 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class Ref_1403bfbc0
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};

class Handle_1403bfbc0
{
public:
    Ref_1403bfbc0* ptr;
    Handle_1403bfbc0() throw() : ptr(0) {}
    Handle_1403bfbc0(Ref_1403bfbc0* p) throw()
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        ptr = p;
    }
    ~Handle_1403bfbc0() throw()
    {
        Ref_1403bfbc0* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    operator Ref_1403bfbc0*() const { return ptr; }
};

struct Inner_1403bfbc0
{
    char pad[0x1c8];
    Ref_1403bfbc0* ref;
};

struct Owner_1403bfbc0
{
    char pad[0xd0];
    Inner_1403bfbc0* inner;
};

Ref_1403bfbc0* FUN_1403bfbc0(Owner_1403bfbc0* self)
{
    Inner_1403bfbc0* inner = self->inner;
    return inner ? Handle_1403bfbc0(inner->ref) : Handle_1403bfbc0();
}
}   // namespace f4m_1403bfbc0

// @f4 0x1403bfc70
namespace f4m_1403bfc70 {
// src: RTTI. Only the reference-counting interface is needed here.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount()
    {
        return _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRefCount()
    {
        const long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

private:
    long m_uiRefCount; // src: modding community
};

// src: PC_PDB_2019. The intermediate bases are omitted from this view.
class NiNode : public NiRefObject {};

// src: PC_PDB_2019. Intrusive pointer to a reference-counted scene object.
template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& other)
    {
        T* object = other;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }

    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject; // src: modding community
};

struct LOADED_CELL_DATA {
    // The preceding loaded state is outside this view.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    NiPointer<NiNode> spSoundMarkerNode; // src: reasoned from SoundMarkerNode
};

// src: PC_PDB_2019 0x1403bfc70
class TESObjectCELL {
public:
    NiNode* SoundMarkerNode() const;

private:
    // The TESForm and TESFullName base subobjects precede the cell members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    // Cell resources, references, and water state precede the cell lock.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSSpinLock kSpinLock;
    union {
        class TESWorldSpace* pWorldSpace;
        unsigned int iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
};

// src: PC_PDB_2019 0x1403bfc70
NiNode* TESObjectCELL::SoundMarkerNode() const
{
    return pLoadedData ? pLoadedData->spSoundMarkerNode : nullptr;
}
}   // namespace f4m_1403bfc70

// @f4 0x1403bfd20
namespace f4m_1403bfd20 {
// addr: 0x1403bfd20
// src: reasoned; PC_PDB_2019 0x1403bfd20 (TESObjectCELL::CombinedObjectNode)

class NiRefObject_1403bfd20 {
public:
    virtual ~NiRefObject_1403bfd20() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRefCount() throw() {
        unsigned int c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0) DeleteThis();
        return c;
    }
    long m_uiRefCount;
};

template <class T>
class NiPointer_1403bfd20 {
public:
    NiPointer_1403bfd20(T* pObject = nullptr) throw() : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer_1403bfd20(const NiPointer_1403bfd20& kPointer) throw() {
        T* pObject = kPointer.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer_1403bfd20() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiNode_1403bfd20 : public NiRefObject_1403bfd20 {};

struct LOADED_CELL_DATA_1403bfd20 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    NiPointer_1403bfd20<NiNode_1403bfd20> spFUN_1403bfd20;
};

class TESObjectCELL_1403bfd20 {
public:
    NiNode_1403bfd20* FUN_1403bfd20() const;

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA_1403bfd20* pLoadedData;
};

NiNode_1403bfd20* TESObjectCELL_1403bfd20::FUN_1403bfd20() const {
    return pLoadedData ? pLoadedData->spFUN_1403bfd20 : nullptr;
}
}   // namespace f4m_1403bfd20

// @f4 0x1403bfdd0
namespace f4m_1403bfdd0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void CullChildMarkers(bool cull);
};

template <class T> class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRefCount(); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](ptrdiff_t index) const { return static_cast<const T*>(data)[index]; }
};

class TESObjectCELL : public TESForm {
public:
    void CullNonMarkerNodeMarkers(bool cull);

private:
    char beforeReferences[0x70 - sizeof(TESForm)];
    BSTArray<NiPointer<TESObjectREFR> > references;
};

// src: PC_PDB_2019 0x1403bfdd0
void TESObjectCELL::CullNonMarkerNodeMarkers(bool cull)
{
    for (ptrdiff_t index = static_cast<int32_t>(references.size - 1); index >= 0; --index) {
        NiPointer<TESObjectREFR> ref(references[index]);
        if (ref.get())
            ref->CullChildMarkers(cull);
    }
}
}   // namespace f4m_1403bfdd0
