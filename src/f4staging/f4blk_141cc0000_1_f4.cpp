// src/f4staging/f4blk_141cc0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cc1920
namespace f4m_141cc1920 {
class NiColorA {
public:
    float red;
    float green;
    float blue;
    float alpha;
};

class NiAVObject;

template <class T>
class NiPointer {
    T* object;
};

template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

protected:
    NiTArray(unsigned short initialCapacity, unsigned short growth) {
        capacity = initialCapacity;
        size = 0;
        filled = 0;
        growBy = growth;
        elements = initialCapacity ? Allocate(initialCapacity) : 0;
    }

private:
    static T* Allocate(unsigned short count);
    T* elements;
    unsigned short capacity;
    unsigned short size;
    unsigned short filled;
    unsigned short growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned short initialCapacity, unsigned short growth)
        : NiTArray<T, NiTMallocInterface<T> >(initialCapacity, growth) {}
    virtual ~NiTPrimitiveArray();
};

class NiPSysVolumeEmitter {
public:
    virtual ~NiPSysVolumeEmitter();

protected:
    NiPSysVolumeEmitter(const char* name, NiAVObject* emitterObject, float speed, float speedVariation,
                        float declination, float declinationVariation, float planarAngle,
                        float planarAngleVariation, NiColorA initialColor, float radius,
                        float radiusVariation, float lifespan, float lifespanVariation);

private:
    unsigned char inheritedState[0x70 - sizeof(void*)];
    NiAVObject* emitterObject;
};

class BSPSysArrayEmitter : public NiPSysVolumeEmitter {
public:
    enum PARTICLEARRAYTYPE { kGeometry, kTagged };

    BSPSysArrayEmitter(const char* name, NiAVObject* emitterObject, PARTICLEARRAYTYPE type, float speed,
                       float speedVariation, float declination, float declinationVariation,
                       float planarAngle, float planarAngleVariation, NiColorA initialColor, float radius,
                       float radiusVariation, float lifespan, float lifespanVariation);
    virtual ~BSPSysArrayEmitter();
    void SetupArray();

private:
    PARTICLEARRAYTYPE eType;
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;
};

// src: PC_PDB_2019 0x141cc1920
BSPSysArrayEmitter::BSPSysArrayEmitter(const char* name, NiAVObject* emitterObject, PARTICLEARRAYTYPE type,
                                       float speed, float speedVariation, float declination,
                                       float declinationVariation, float planarAngle,
                                       float planarAngleVariation, NiColorA initialColor, float radius,
                                       float radiusVariation, float lifespan, float lifespanVariation)
    : NiPSysVolumeEmitter(name, emitterObject, speed, speedVariation, declination, declinationVariation,
                          planarAngle, planarAngleVariation, initialColor, radius, radiusVariation,
                          lifespan, lifespanVariation),
      eType(type), aObjects(0, 1) {
    SetupArray();
}
}   // namespace f4m_141cc1920

// @f4 0x141cc1a50
namespace f4m_141cc1a50 {
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aruiCRC, uint64_t auiData, unsigned int auiSize);
}

class NiObject : public NiRefObject {
public:
    virtual ~NiObject();
};

class NiAVObject : public NiObject {
public:
    virtual ~NiAVObject();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    __forceinline NiPointer(T* pObject = 0) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    __forceinline NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    __forceinline ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    __forceinline NiPointer& operator=(const NiPointer& ptr) {
        if (m_pObject != ptr.m_pObject) {
            if (ptr.m_pObject) {
                ptr.m_pObject->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = ptr.m_pObject;
        }
        return *this;
    }

    __forceinline operator T*() const {
        return m_pObject;
    }
};

template <class T>
class NiTMallocInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    __forceinline unsigned int GetSize() const {
        return m_usSize;
    }

    __forceinline const T& GetAt(unsigned int uiIndex) const {
        return m_pBase[uiIndex];
    }

    // src: PC_PDB_2019 0x141cc2930
    void SetAt(unsigned int uiIndex, const T& element);
    // src: PC_PDB_2019 0x141cc2860
    T RemoveAt(unsigned int uiIndex);
    // src: PC_PDB_2019 0x141cc2650
    void Compact();
    void SetSize(unsigned int uiNewSize);
};

template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element) {
    if (uiIndex < m_usMaxSize) {
        if (element != 0) {
            if (m_pBase[uiIndex] == 0) {
                m_usESize++;
            }
        } else {
            if (m_pBase[uiIndex] != 0) {
                m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
        if (uiIndex >= m_usSize) {
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
        }
    } else if (m_usGrowBy > 0) {
        SetSize(uiIndex + m_usGrowBy);
        m_pBase[uiIndex] = element;
        if (element != 0) {
            m_usESize++;
        }
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
    }
}

template <class T, class TAlloc>
T NiTArray<T, TAlloc>::RemoveAt(unsigned int uiIndex) {
    if (uiIndex >= m_usSize) {
        return T(0);
    }
    T kElement = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);
    if (kElement != 0) {
        m_usESize--;
    }
    if (uiIndex == static_cast<unsigned int>(m_usSize - 1)) {
        m_usSize--;
    }
    return kElement;
}

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};

template <class K, class V>
struct BSTHashMapEntry {
    K key;
    V val;
    BSTHashMapEntry* next;
};

template <class K, class V>
class BSTHashMapSimple {
public:
    uint8_t pad00[0x0c];
    uint32_t m_uiSize;
    uint32_t m_uiFreeCount;
    uint32_t m_uiFreeOffset;
    BSTHashMapEntry<K, V>* m_pSentinel;
    uint64_t pad20;
    BSTHashMapEntry<K, V>* m_pEntries;

    __forceinline bool GetAt(const K& key, V& out) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(key), 0);
        const BSTHashMapEntry<K, V>* pBuckets = m_pEntries;
        const BSTHashMapEntry<K, V>* pFound = 0;
        if (pBuckets) {
            const BSTHashMapEntry<K, V>* pCur = pBuckets + static_cast<size_t>(uiHash & (m_uiSize - 1));
            if (pCur && pCur->next) {
                do {
                    if (pCur->key == key) {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur && pCur != m_pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound) {
            out = pFound->val;
        }
        return bFound;
    }
};

class NiCloningProcess {
public:
    BSTHashMapSimple<NiObject*, NiObject*> m_kCloneMap;
    BSTHashMapSimple<NiObject*, bool> m_kProcessMap;
    uint32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

class NiPSysVolumeEmitter : public NiObject {
public:
    uint8_t pad10[0x68];

    // src: PC_PDB_2019 0x141c7f730
    virtual void ProcessClone(NiCloningProcess& arCloneData);
};

class BSPSysArrayEmitter : public NiPSysVolumeEmitter {
public:
    uint32_t eType;
    uint32_t pad7c;
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;

    // src: PC_PDB_2019 0x141cc1a50
    virtual void ProcessClone(NiCloningProcess& arCloneData);
};

// Rebinds or removes cloned emitter target objects in the cloned array emitter.
// src: PC_PDB_2019 0x141cc1a50
void BSPSysArrayEmitter::ProcessClone(NiCloningProcess& arCloneData) {
    NiPSysVolumeEmitter::ProcessClone(arCloneData);

    NiObject* pCloneObj = 0;
    if (arCloneData.m_kCloneMap.GetAt(this, pCloneObj)) {
        BSPSysArrayEmitter* pClone = static_cast<BSPSysArrayEmitter*>(pCloneObj);
        unsigned int uiValidCount = 0;
        for (unsigned int uiIndex = pClone->aObjects.GetSize(); uiIndex > 0; --uiIndex) {
            NiAVObject* pObj = pClone->aObjects.GetAt(uiIndex - 1);
            NiObject* pClonedObj = 0;
            if (arCloneData.m_kCloneMap.GetAt(pObj, pClonedObj)) {
                ++uiValidCount;
                pClone->aObjects.SetAt(uiIndex - 1, static_cast<NiAVObject*>(pClonedObj));
            } else {
                pClone->aObjects.RemoveAt(uiIndex - 1);
            }
        }
        if (uiValidCount != pClone->aObjects.GetSize()) {
            pClone->aObjects.Compact();
        }
    }
}
}   // namespace f4m_141cc1a50
