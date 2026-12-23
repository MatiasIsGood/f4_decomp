// src/f4staging/f4blk_141c60000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141c66080
namespace f4m_141c66080 {
// The scene graph object (only its reference count, from NiRefObject, is used here).
class NiAVObject : public NiRefObject
{
};

// The engine's intrusive smart pointer (Gamebryo's NiPointer; only what this function uses).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arOther.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class TAlloc>
class NiTArray
{
public:
    T RemoveEnd();
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// Gamebryo's array of plain values (layout from the 2019 PC symbols; only what this function uses).
template <class T>
class NiTPrimitiveArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }

    void*          m_pVtable;    // 0x00 (the array's vtable; not modelled)
    T*             m_pBase;      // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

class NiMeshPSysData
{
public:
    void RemoveFromPool(unsigned int uiGeneration, NiPointer<NiAVObject>& aspAVObject);

    char                                                         unk00[0xC0];
    NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> >*>  m_kPools;   // 0xC0
};

// src: PC_PDB_2019 0x141c66080
void NiMeshPSysData::RemoveFromPool(unsigned int uiGeneration, NiPointer<NiAVObject>& aspAVObject)
{
    if (uiGeneration >= m_kPools.GetSize())
        aspAVObject = 0;
    else if (!m_kPools.GetAt(uiGeneration))
        aspAVObject = 0;
    else
        aspAVObject = m_kPools.GetAt(uiGeneration)->RemoveEnd();
}
}   // namespace f4m_141c66080

// @f4 0x141c66800
namespace f4m_141c66800 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned int, bool);

inline MemoryManager *getMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return &DAT_1438cc980;
}
class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 0, false);
  }
  static void *operator new[](size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 0, false);
  }
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  void operator=(T *next) {
    T *old = m_pObject;
    if (old != next) {
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiPoint3 : public NiMemObject {
public:
  float x, y, z;
};
class NiAVObject : public NiRefObject {};
class NiNode : public NiRefObject {
public:
  NiNode(unsigned int uiNumChildren);
  char pad[0x140 - 16];
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 16, true);
  }
};
template <class T> class NiTMallocInterface {
public:
  static T *Allocate(unsigned int);
};
template <class T> class NiTNewInterface {
public:
  static T *Allocate(unsigned int);
};
template <class T, class Alloc> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usESize, m_usCount, m_usGrowBy;
  NiTArray(unsigned int usMaxSize, unsigned int usGrowBy)
      {
    m_usMaxSize = usMaxSize;
    m_usGrowBy = usGrowBy;
    m_usESize = 0;
    m_usCount = 0;
    m_pBase = usMaxSize ? Alloc::Allocate(usMaxSize) : 0;
  }
  void SetSize(unsigned int uiMaxSize);
  void SetAt(unsigned int uiIndex, T element) {
    if (uiIndex >= m_usESize) {
      m_usESize = uiIndex + 1;
      if (element != 0)
        m_usCount++;
    } else if (element != 0) {
      if (m_pBase[uiIndex] == 0)
        m_usCount++;
    } else if (m_pBase[uiIndex] != 0) {
      m_usCount--;
    }
    m_pBase[uiIndex] = element;
  }
};
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {
public:
  NiTObjectArray(unsigned int usMaxSize = 0, unsigned int usGrowBy = 1)
      : NiTArray<T, NiTNewInterface<T>>(usMaxSize, usGrowBy) {}
  virtual ~NiTObjectArray();
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 0, false);
  }
};
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T>> {
public:
  NiTPrimitiveArray(unsigned int usMaxSize = 0, unsigned int usGrowBy = 1)
      : NiTArray<T, NiTMallocInterface<T>>(usMaxSize, usGrowBy) {}
  virtual ~NiTPrimitiveArray();
};
class NiPSysData : public NiRefObject {
public:
  NiPSysData(unsigned short usMaxNumParticles, bool bHasColors,
             bool bHasRotations);
  char pad[0x60 - 16];
  NiPoint3 *m_pkRotationAxes;
  char pad2[0xb0 - 0x68];
};
class NiMeshPSysData : public NiPSysData {
public:
  NiMeshPSysData(unsigned short usMaxNumParticles, bool bHasColors,
                 bool bHasRotations, unsigned int uiPoolSize,
                 unsigned int uiNumGenerations, bool bFillPoolsOnLoad);
  NiPointer<NiNode> m_spParticleMeshes;
  bool m_bFillPoolsOnLoad;
  unsigned int m_uiDefaultPoolSize;
  NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> > *> m_kPools;
};

// src: PC_PDB_2019 0x141c66800
NiMeshPSysData::NiMeshPSysData(unsigned short usMaxNumParticles,
                               bool bHasColors, bool bHasRotations,
                               unsigned int uiPoolSize,
                               unsigned int uiNumGenerations,
                               bool bFillPoolsOnLoad)
    : NiPSysData(usMaxNumParticles, bHasColors, bHasRotations) {
  if (bHasRotations)
    m_pkRotationAxes = new NiPoint3[usMaxNumParticles];
  m_spParticleMeshes = new NiNode(usMaxNumParticles);
  m_bFillPoolsOnLoad = bFillPoolsOnLoad;
  m_uiDefaultPoolSize = uiPoolSize;
  if (m_uiDefaultPoolSize == 0xFFFFFFFF)
    m_uiDefaultPoolSize = usMaxNumParticles;
  m_kPools.SetSize(uiNumGenerations);
  for (unsigned int i = 0; i < uiNumGenerations; i++) {
    NiTObjectArray<NiPointer<NiAVObject> > *pool =
        new NiTObjectArray<NiPointer<NiAVObject> >;
    pool->SetSize(m_uiDefaultPoolSize);
    m_kPools.SetAt(i, pool);
  }
}
}   // namespace f4m_141c66800

// @f4 0x141c66a60
namespace f4m_141c66a60 {
void NiFree(void*);
class NiRefObject {public:virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;void DecRefCount(){unsigned int newRefCount=_InterlockedDecrement(&m_uiRefCount);if(newRefCount==0)DeleteThis();}};
class NiAVObject:public NiRefObject {};
class NiNode:public NiAVObject {};
template<class T> class NiPointer {T* pObject;public:~NiPointer(){if(pObject)pObject->DecRefCount();}};
template<class T> class NiTObjectArray {public:virtual ~NiTObjectArray();};
template<class T> class NiTMallocInterface {};
template<class T,class Alloc> class NiTArray {
public:
 virtual ~NiTArray(){NiFree(m_pBase);}
 T* m_pBase;unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;
 unsigned short GetSize()const{return m_usSize;}
 T RemoveEnd(){if(m_usSize){T value=m_pBase[--m_usSize];m_pBase[m_usSize]=T();if(value)--m_usESize;return value;}return T();}
};
template<class T> class NiTPrimitiveArray:public NiTArray<T,NiTMallocInterface<T>> {};
class NiPSysData {unsigned char storage[168];public:virtual ~NiPSysData();};
class NiMeshPSysData:public NiPSysData {
 NiPointer<NiNode> m_spParticleMeshes;
 bool m_bFillPoolsOnLoad;unsigned int m_uiDefaultPoolSize;
 NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> m_kPools;
public:virtual ~NiMeshPSysData();
};
// src: PC_PDB_2019 0x141c66a60
NiMeshPSysData::~NiMeshPSysData(){while(m_kPools.GetSize()>0)delete m_kPools.RemoveEnd();}
}   // namespace f4m_141c66a60

// @f4 0x141c66b30
namespace f4m_141c66b30 {
// src: PC_PDB_2019 0x141c66b30

template<class T> class NiPointer
{
public:
    NiPointer(T* pObject = (T*)0)
    {
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    template<class U> NiPointer(const NiPointer<U>& ptr)
    {
        T* pObject = ptr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = ptr.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
public:
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void DetachChildAt(unsigned int uiIndex, NiPointer<NiAVObject>& spChild);   // slot 62 (+0x1f0)
    virtual void Slot63();
    virtual void Slot64();
    virtual void SetAt(unsigned int uiIndex, NiAVObject* pChild);   // slot 65 (+0x208)
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& spObject);
};

template<class T> class NiTNewInterface;

template<class T, class A> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiNewSize);
    void SetAt(unsigned int uiIndex, const T& element);
    unsigned int Add(const T& element);
    T* m_pBase;                    // 0x8
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usFilledSize; // 0x14
    unsigned short m_usGrowBy;     // 0x16
};

template<class T, class A>
void NiTArray<T, A>::SetAt(unsigned int uiIndex, const T& element)
{
    static const T empty = T(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element.m_pObject != empty.m_pObject)
            m_usFilledSize++;
    }
    else
    {
        if (element.m_pObject != empty.m_pObject)
        {
            if (m_pBase[uiIndex].m_pObject == empty.m_pObject)
                m_usFilledSize++;
        }
        else
        {
            if (m_pBase[uiIndex].m_pObject != empty.m_pObject)
                m_usFilledSize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template<class T, class A>
unsigned int NiTArray<T, A>::Add(const T& element)
{
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(uiIndex + m_usGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}

template<class T> class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;                 // 0x8
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
};

struct NiParticleInfo
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned short m_usGeneration; // 0x18
    unsigned short m_usCode;       // 0x1a
    unsigned int unk1c;
};

class NiPSysData
{
public:
    virtual void RemoveParticle(unsigned short usParticle);
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned short m_usActiveVertices; // 0x14
    unsigned short unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* m_pkParticleInfo; // 0x90
    void* unk98;
    void* unka0;
    void* unka8;
};

class NiMeshPSysData : public NiPSysData
{
public:
    virtual void RemoveParticle(unsigned short usParticle);
    inline void AddToPool(unsigned int uiIndex, NiPointer<NiAVObject> spMesh)
    {
        if (uiIndex >= m_kPools.m_usSize)
            return;
        NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >* pkPool = m_kPools.m_pBase[uiIndex];
        if (!pkPool)
            return;
        if (pkPool->m_usSize < pkPool->m_usMaxSize)
            pkPool->Add(spMesh);
    }
    NiPointer<NiNode> m_spParticleMeshes;   // 0xb0
    bool m_bFillPoolsOnLoad;                // 0xb8
    unsigned int m_uiDefaultPoolSize;       // 0xbc
    NiTPrimitiveArray<NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >*> m_kPools; // 0xc0
};

// src: PC_PDB_2019 0x141c66b30
void NiMeshPSysData::RemoveParticle(unsigned short usParticle)
{
    unsigned short usLast = m_usActiveVertices - 1;
    unsigned short usGen = m_pkParticleInfo[usParticle].m_usGeneration;
    NiPSysData::RemoveParticle(usParticle);

    NiPointer<NiAVObject> spRemovedParticle;
    if (usParticle == usLast)
    {
        m_spParticleMeshes->DetachChildAt(usLast, spRemovedParticle);
    }
    else
    {
        NiPointer<NiAVObject> spLastMesh;
        m_spParticleMeshes->DetachChildAt(usLast, spLastMesh);
        m_spParticleMeshes->DetachChildAt(usParticle, spRemovedParticle);
        m_spParticleMeshes->SetAt(usParticle, spLastMesh);
        spLastMesh = 0;
    }

    NiObjectGarbage::Add(spRemovedParticle);
    AddToPool(usGen, spRemovedParticle);
}
}   // namespace f4m_141c66b30

// @f4 0x141c66d80
namespace f4m_141c66d80 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* pObject) throw() : m_pObject(pObject)
    {
        if (m_pObject) _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    template <class U>
    NiPointer(const NiPointer<U>& spOther) throw() : m_pObject(spOther.m_pObject)
    {
        if (m_pObject) _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0) pObject->DeleteThis();
    }
    T* m_pObject;
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& spObject);
};

class NiNode : public NiAVObject
{
public:
    virtual void Dummy03(); virtual void Dummy04(); virtual void Dummy05(); virtual void Dummy06(); virtual void Dummy07();
    virtual void Dummy08(); virtual void Dummy09(); virtual void Dummy10(); virtual void Dummy11(); virtual void Dummy12();
    virtual void Dummy13(); virtual void Dummy14(); virtual void Dummy15(); virtual void Dummy16(); virtual void Dummy17();
    virtual void Dummy18(); virtual void Dummy19(); virtual void Dummy20(); virtual void Dummy21(); virtual void Dummy22();
    virtual void Dummy23(); virtual void Dummy24(); virtual void Dummy25(); virtual void Dummy26(); virtual void Dummy27();
    virtual void Dummy28(); virtual void Dummy29(); virtual void Dummy30(); virtual void Dummy31(); virtual void Dummy32();
    virtual void Dummy33(); virtual void Dummy34(); virtual void Dummy35(); virtual void Dummy36(); virtual void Dummy37();
    virtual void Dummy38(); virtual void Dummy39(); virtual void Dummy40(); virtual void Dummy41(); virtual void Dummy42();
    virtual void Dummy43(); virtual void Dummy44(); virtual void Dummy45(); virtual void Dummy46(); virtual void Dummy47();
    virtual void Dummy48(); virtual void Dummy49(); virtual void Dummy50(); virtual void Dummy51(); virtual void Dummy52();
    virtual void Dummy53(); virtual void Dummy54(); virtual void Dummy55(); virtual void Dummy56(); virtual void Dummy57();
    virtual void Dummy58(); virtual void Dummy59(); virtual void Dummy60(); virtual void Dummy61(); virtual void Dummy62();
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& spChild);   // slot 63
};

class NiPSysData
{
public:
    virtual ~NiPSysData();
    virtual void D1(); virtual void D2(); virtual void D3(); virtual void D4(); virtual void D5();
    virtual void D6(); virtual void D7(); virtual void D8(); virtual void D9(); virtual void D10();
    virtual void D11(); virtual void D12(); virtual void D13(); virtual void D14(); virtual void D15();
    virtual void D16(); virtual void D17(); virtual void D18(); virtual void D19(); virtual void D20();
    virtual void D21(); virtual void D22(); virtual void D23(); virtual void D24(); virtual void D25();
    virtual void D26(); virtual void D27(); virtual void D28(); virtual void D29(); virtual void D30();
    virtual void D31(); virtual void D32(); virtual void D33(); virtual void D34(); virtual void D35();
    virtual void D36(); virtual void D37(); virtual void D38(); virtual void D39();
    char pad08[0x0a];
    unsigned short m_usVertices;        // 12
    unsigned short m_usActiveVertices;  // 14 (named by use)
    char pad16[0xb0 - 0x16];
};

// src: PC_PDB_2019 0x141c66d80
class NiMeshPSysData : public NiPSysData
{
public:
    virtual void SetActiveVertexCount(unsigned short usActive);   // slot 40
    NiPointer<NiNode> m_spParticleMeshes;   // 0xb0
};

void NiMeshPSysData::SetActiveVertexCount(unsigned short usActive)
{
    NiPointer<NiAVObject> spremoved;
    for (unsigned short i = usActive; i < m_usActiveVertices; i++)
    {
        m_spParticleMeshes.m_pObject->DetachChildAt(i, spremoved);
        NiObjectGarbage::Add(spremoved);
    }
    m_usActiveVertices = usActive <= m_usVertices ? usActive : m_usVertices;
}
}   // namespace f4m_141c66d80
