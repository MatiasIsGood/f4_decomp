#include "f4_common.h"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

inline void* operator new(size_t, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

template <class T>
struct hkArrayLite
{
    hkArrayLite() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndFlags(1), m_referenceCount(0xffff) {}
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;   // 0x08
    unsigned short m_referenceCount;          // 0x0a
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkbVariableValueSet() {}
    void operator=(const hkbVariableValueSet& other);

    hkArrayLite<int> m_wordVariableValues;          // 0x10
    hkArrayLite<char> m_quadVariableValues;         // 0x20
    hkArrayLite<void*> m_variantVariableValues;     // 0x30
};

struct hkbBehaviorGraphData
{
    char pad00[0x28];
    int m_numVariables;                             // 0x28
    char pad2c[0x60 - 0x2c];
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
};

class hkbBehaviorGraph
{
public:
    void initVariablesBeforeActivate();

    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;                   // 0xc8
    char padd0[0x110 - 0xd0];
    hkbVariableValueSet* m_variableValueSet;        // 0x110
};

// src: PC_PDB_2019 0x14173cc00
void hkbBehaviorGraph::initVariablesBeforeActivate()
{
    if (m_data && m_data->m_numVariables > 0 && !m_variableValueSet)
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbVariableValueSet));
        hkbVariableValueSet* set = mem ? new (mem) hkbVariableValueSet() : 0;
        m_variableValueSet = set;
        *set = *m_data->m_variableInitialValues;
    }
}
