// src/f4staging/f4blk_141c20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include <string.h>
#include <stdint.h>

// @f4 0x141c2a070
namespace f4m_141c2a070 {
// Refcounted interpolator stored in each blend array item.
// src: PDB 1.10.155
struct NiRefObject {
    virtual void GetRTTI() = 0;
    virtual void Release() = 0;
    volatile long m_refCount;
};

// One 32-byte element of the interpolator array. src: PDB 1.10.155
struct InterpArrayItem {
    NiRefObject* m_spInterpolator;
    unsigned char reserved[24];
};

// Block header occupying the 8 bytes just before the first array element.
// src: reasoned
struct BlendBlockHeader {
    int m_count;
    int m_capacity;
};

extern "C" long _InterlockedDecrement(volatile long*);
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;
extern "C" void FUN_141b0f450(void*, void*);                 // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void*, void*, bool);           // src: PDB 1.10.155
extern "C" void FUN_141c2bd20(void*);                        // src: PDB 1.10.155

// src: PDB 1.10.155
class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();  // src: PC_PDB_2019 0x141c2a070
    unsigned char baseTail[16];
    unsigned char m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    unsigned char reserved1e[2];
    InterpArrayItem* m_pkInterpArray;
};

NiBlendInterpolator::~NiBlendInterpolator()
{
    if (m_pkInterpArray != nullptr) {
        InterpArrayItem* const data = m_pkInterpArray;
        BlendBlockHeader* const header = (BlendBlockHeader*)data - 1;
        int i = header->m_count;
        InterpArrayItem* item = data + i;
        while (--i >= 0) {
            NiRefObject* const object = (--item)->m_spInterpolator;
            if (object != nullptr) {
                unsigned int remaining = _InterlockedDecrement(&object->m_refCount);
                if (remaining == 0)
                    object->Release();
            }
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, header, false);
    }
    FUN_141c2bd20(this);
}
}   // namespace f4m_141c2a070

// @f4 0x141c2a1c0
namespace f4m_141c2a1c0 {
// src: PC_PDB_2019 0x141c2a1c0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the assignment and its parameter); the assignment takes the new object, stores it, then
// releases the old one, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base); the slots of this class and its bases that this function does not call are named by their
// vtable offsets
class NiInterpolator : public NiObject
{
public:
    virtual void unknownVirtual010();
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
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();

protected:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (member, SetBit and its parameters)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

// src: PDB 1.10.155 (base, members, INVALID_INDEX, the nested InterpArrayItem, virtual slots 60 to 63, SetBit,
// SetComputeNormalizedWeights, ClearWeightSums and their parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    static const unsigned char INVALID_INDEX = 0xff;

    class InterpArrayItem
    {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority,
                                        float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const = 0;
    virtual bool ReallocateArrays();

    void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }

    // the compute-normalized-weights flag, bit 2 (the PDB names no masks)
    void SetComputeNormalizedWeights(bool bComputeNormalizedWeights) { SetBit(bComputeNormalizedWeights, 0x04); }

    // no sums yet (-FLT_MAX is INVALID_TIME)
    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }

private:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// Puts pkInterpolator into the first free item of the blend (the array grown when none is free), with its weight,
// priority and ease spinner, and returns the item's index (INVALID_INDEX when the array cannot grow). The two highest
// priorities, the single-interpolator shortcut and the weight sums are brought up to date.
unsigned char NiBlendInterpolator::AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority,
                                                 float fEaseSpinner)
{
    unsigned char index;
    for (index = 0; index < m_ucArraySize; index++)
    {
        if (!m_pkInterpArray[index].m_spInterpolator)
            break;
    }
    if (index == m_ucArraySize && !ReallocateArrays())
        return INVALID_INDEX;

    InterpArrayItem& item = m_pkInterpArray[index];
    item.m_spInterpolator = pkInterpolator;
    item.m_fWeight = fWeight;
    item.m_fNormalizedWeight = 0.0f;
    item.m_cPriority = cPriority;
    item.m_fEaseSpinner = fEaseSpinner;
    item.m_fUpdateTime = -FLT_MAX;

    if (cPriority > m_cNextHighPriority)
    {
        if (cPriority > m_cHighPriority)
        {
            m_cNextHighPriority = m_cHighPriority;
            m_cHighPriority = cPriority;
        }
        else if (cPriority != m_cHighPriority)
        {
            m_cNextHighPriority = cPriority;
        }
    }

    if (++m_ucInterpCount == 1)
    {
        m_ucSingleIdx = index;
        m_pkSingleInterpolator = pkInterpolator;
    }
    else
    {
        m_ucSingleIdx = INVALID_INDEX;
        m_pkSingleInterpolator = 0;
        m_fSingleTime = -FLT_MAX;
    }

    ClearWeightSums();
    SetComputeNormalizedWeights(true);

    return index;
}
}   // namespace f4m_141c2a1c0

// @f4 0x141c2a300
namespace f4m_141c2a300 {
// src: PC_PDB_2019 0x141c2a300 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the assignment and its parameter); the assignment takes the new object, stores it, then
// releases the old one, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base); the slots of this class and its bases that this function does not call are named by their
// vtable offsets
class NiInterpolator : public NiObject
{
public:
    virtual void unknownVirtual010();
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
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();

protected:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (member, SetBit and its parameters)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

// src: PDB 1.10.155 (base, members, INVALID_INDEX, the nested InterpArrayItem, virtual slots 60 to 63, SetBit,
// SetComputeNormalizedWeights, ClearWeightSums and their parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    static const unsigned char INVALID_INDEX = 0xff;

    class InterpArrayItem
    {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority,
                                        float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const = 0;
    virtual bool ReallocateArrays();

    void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }

    // the compute-normalized-weights flag, bit 2 (the PDB names no masks)
    void SetComputeNormalizedWeights(bool bComputeNormalizedWeights) { SetBit(bComputeNormalizedWeights, 0x04); }

    // no sums yet (-FLT_MAX is INVALID_TIME)
    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }

private:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// Takes the interpolator out of the item at ucIndex. When it held one of the two highest priorities, both are found
// again among the items still in use; the single-interpolator shortcut and the weight sums are brought up to date.
void NiBlendInterpolator::RemoveInterpInfo(unsigned char ucIndex)
{
    InterpArrayItem& item = m_pkInterpArray[ucIndex];
    char priority = item.m_cPriority;
    item.m_spInterpolator = 0;

    if (priority == m_cHighPriority || priority == m_cNextHighPriority)
    {
        m_cHighPriority = m_cNextHighPriority = SCHAR_MIN;
        for (unsigned char other = 0; other < m_ucArraySize; other++)
        {
            InterpArrayItem& candidate = m_pkInterpArray[other];
            if (candidate.m_spInterpolator)
            {
                if (candidate.m_cPriority > m_cNextHighPriority)
                {
                    if (candidate.m_cPriority > m_cHighPriority)
                    {
                        m_cNextHighPriority = m_cHighPriority;
                        m_cHighPriority = candidate.m_cPriority;
                    }
                    else if (candidate.m_cPriority < m_cHighPriority)
                    {
                        m_cNextHighPriority = candidate.m_cPriority;
                    }
                }
            }
        }
    }

    if (--m_ucInterpCount == 1)
    {
        if (m_ucArraySize == 2)
        {
            if (ucIndex == 0)
                m_ucSingleIdx = 1;
            else
                m_ucSingleIdx = 0;
        }
        else
        {
            for (unsigned char other = 0; other < m_ucArraySize; other++)
            {
                if (m_pkInterpArray[other].m_spInterpolator)
                {
                    m_ucSingleIdx = other;
                    break;
                }
            }
        }
        m_pkSingleInterpolator = m_pkInterpArray[m_ucSingleIdx].m_spInterpolator;
        m_fSingleTime = m_pkInterpArray[m_ucSingleIdx].m_fUpdateTime;
    }
    else if (m_ucInterpCount == 0)
    {
        m_cHighPriority = m_cNextHighPriority = SCHAR_MIN;
        m_ucSingleIdx = INVALID_INDEX;
        m_pkSingleInterpolator = 0;
        m_fSingleTime = -FLT_MAX;
    }

    ClearWeightSums();
    SetComputeNormalizedWeights(true);
}
}   // namespace f4m_141c2a300

// @f4 0x141c2a450
namespace f4m_141c2a450 {
class NiControllerTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void Update();
};

struct ChildEntry {
    NiControllerTarget* target;
    uint8_t unk08[0x18];
};

__forceinline void UpdateEntry(const ChildEntry& entry) {
    if (entry.target) {
        entry.target->Update();
    }
}

struct ChildGroup {
    void FUN_141c2a450();

    uint8_t unk00[0x19];
    uint8_t childCount;
    uint8_t mode;
    uint8_t unk1b[5];
    ChildEntry* children;
    NiControllerTarget* single;
};

// Updates the single target or every child target.
void ChildGroup::FUN_141c2a450() {
    if (mode == 1) {
        single->Update();
        return;
    }
    for (uint8_t i = 0; i < childCount; ++i) {
        UpdateEntry(children[i]);
    }
}
}   // namespace f4m_141c2a450

// @f4 0x141c2a710
namespace f4m_141c2a710 {
struct WeightedEntry
{
	void*   object;  // 00
	uint8_t unk08[4];
	float   weight;  // 0C
	uint8_t unk10[0x10];
};

class WeightedSelector
{
public:
	uint8_t FUN_141c2a710() const;

	uint8_t        unk00[0x19];
	uint8_t        count;     // 19
	uint8_t        mode;      // 1A
	uint8_t        selected;  // 1B
	uint32_t       pad1C;     // 1C
	WeightedEntry* entries;   // 20
};

uint8_t WeightedSelector::FUN_141c2a710() const
{
	if (mode == 1)
		return selected;
	float bestWeight = 0.0f;
	uint8_t best = 0xFF;
	for (uint8_t i = 0; i < count; ++i) {
		if (entries[i].object && entries[i].weight > bestWeight) {
			best = i;
			bestWeight = entries[i].weight;
		}
	}
	if (best == 0xFF)
		return 0xFF;
	return best;
}
}   // namespace f4m_141c2a710

// @f4 0x141c2a770
namespace f4m_141c2a770 {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody();
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void FUN_141b94ce0(NiObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiInterpolator : public NiObject {
public:
  float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiInterpolator *m_spInterpolator;
    float m_fWeight, m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner, m_fUpdateTime;
  };
  unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
  char m_cHighPriority, m_cNextHighPriority;
  InterpArrayItem *m_pkInterpArray;
  NiInterpolator *m_pkSingleInterpolator;
  float m_fWeightThreshold, m_fSingleTime, m_fHighSumOfWeights,
      m_fNextHighSumOfWeights, m_fHighEaseSpinner;
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c2a770
void NiBlendInterpolator::ProcessClone(NiCloningProcess &kCloning) {
  FUN_141b94ce0(this, kCloning);
  NiObject *pkClone = 0;
  kCloning.Lookup(this, pkClone);
  NiBlendInterpolator *pkDest = static_cast<NiBlendInterpolator *>(pkClone);
  for (unsigned char uc = 0; uc < m_ucArraySize; ++uc) {
    NiInterpolator *pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
    if (pkInterpolator)
      pkInterpolator->ProcessClone(kCloning);
  }
  if (m_pkSingleInterpolator) {
    if (kCloning.Lookup(m_pkSingleInterpolator, pkClone))
      pkDest->m_pkSingleInterpolator = static_cast<NiInterpolator *>(pkClone);
    else
      pkDest->m_pkSingleInterpolator = m_pkSingleInterpolator;
  }
}
}   // namespace f4m_141c2a770

// @f4 0x141c2a8c0
namespace f4m_141c2a8c0 {
// src: PC_PDB_2019 0x141c2a8c0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the destructor and slot 53, GuaranteeTimeRange, members); the slots this function does not call
// are named by their vtable offsets
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual void unknownVirtual008();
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
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

protected:
    uint8_t unknown008[0x8];
    float m_fLastTime;
};

// src: PDB 1.10.155 (nested struct, members, GuaranteeTimeRange and its parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

private:
    uint8_t unknown018[0x1];
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    uint8_t unknown01B[0x5];
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
};

// Passes the time range on to every interpolator this one blends (the one alone directly).
void NiBlendInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_ucInterpCount == 1)
    {
        m_pkSingleInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
        return;
    }

    for (unsigned char index = 0; index < m_ucArraySize; index++)
    {
        InterpArrayItem& item = m_pkInterpArray[index];
        if (item.m_spInterpolator != 0)
        {
            item.m_spInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
        }
    }
}
}   // namespace f4m_141c2a8c0

// @f4 0x141c2aaa0
namespace f4m_141c2aaa0 {
// The base interpolator constructor and the blend interpolator's vtable.
extern "C" void FUN_141c2bee0(void* self);
extern "C" char DAT_142e1eea8;

// Fields of a blend interpolator that this constructor initializes.
struct BlendLayout {
    const void* vtable;            // 0x00
    unsigned char reserved08[0x10];
    unsigned char flags;           // 0x18
    unsigned char arraySize;       // 0x19
    unsigned char interpCount;     // 0x1a
    unsigned char singleIdx;       // 0x1b
    signed char highPriority;      // 0x1c
    signed char nextHighPriority;  // 0x1d
    unsigned char reserved1e[2];
    void* interpArray;             // 0x20
    void* singleInterpolator;      // 0x28
    float weightThreshold;         // 0x30
    float singleTime;              // 0x34
    float highSumOfWeights;        // 0x38
    float nextHighSumOfWeights;    // 0x3c
    float highEaseSpinner;         // 0x40
};

BlendLayout* FUN_141c2aaa0(BlendLayout* self)
{
    FUN_141c2bee0(self);
    self->vtable = &DAT_142e1eea8;
    memset(&self->flags, 0, 3);
    self->singleIdx = 0xff;
    self->interpArray = 0;
    self->singleInterpolator = 0;
    self->weightThreshold = 0.0f;
    self->highPriority = -128;
    self->nextHighPriority = -128;
    self->singleTime = -FLT_MAX;
    self->highSumOfWeights = -FLT_MAX;
    self->nextHighSumOfWeights = -FLT_MAX;
    self->highEaseSpinner = -FLT_MAX;
    return self;
}
}   // namespace f4m_141c2aaa0

// @f4 0x141c2aef0
namespace f4m_141c2aef0 {
uint64_t FUN_141bba130(uint64_t);
class DispatchInterface141c2aef0_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c2aef0_77 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c2aef0_95 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c2aef0_b3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c2aef0_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c2aef0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult241 = FUN_141bba130(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface141c2aef0_3f*>(value291)->Invoke();
            }
        }
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult891 = reinterpret_cast<DispatchInterface141c2aef0_59*>(value661)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value661 + 0x8) = (*reinterpret_cast<const uint64_t*>(value661 + 0x8) + callResult891);
    const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1191 = reinterpret_cast<DispatchInterface141c2aef0_77*>(value1061)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value1061 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1061 + 0x8) + callResult1191);
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1491 = reinterpret_cast<DispatchInterface141c2aef0_95*>(value1361)->Invoke(arg1 + 0x10, 1);
    *reinterpret_cast<uint64_t*>(value1361 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1361 + 0x8) + callResult1491);
    const uint64_t value1661 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1791 = reinterpret_cast<DispatchInterface141c2aef0_b3*>(value1661)->Invoke(arg1 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value1661 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1661 + 0x8) + callResult1791);
    return callResult1791;
}
}   // namespace f4m_141c2aef0

// @f4 0x141c2afc0
namespace f4m_141c2afc0 {
class DispatchInterface141c2afc0_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c2afc0_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c2afc0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c2afc0_74 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c2afc0_92 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c2afc0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface141c2afc0_1e*>(arg2)->Invoke(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c2afc0_38*>(value4)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c2afc0_56*>(value8)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult3);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c2afc0_74*>(value12)->Invoke(arg1 + 0x10, 1);
    *reinterpret_cast<uint64_t*>(value12 + 0x8) = (*reinterpret_cast<const uint64_t*>(value12 + 0x8) + callResult4);
    const uint64_t value16 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c2afc0_92*>(value16)->Invoke(arg1 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value16 + 0x8) = (*reinterpret_cast<const uint64_t*>(value16 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace f4m_141c2afc0
