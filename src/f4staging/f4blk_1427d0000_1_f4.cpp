// src/f4staging/f4blk_1427d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1427d1f80
namespace f4m_1427d1f80 {
// src: PC_PDB_2019 0x1427d1f80

extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        const long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) DeleteThis();
    }

    volatile long m_uiRefCount;  // +0x08
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();

    void* m_kName;          // +0x10
    void* m_spControllers;  // +0x18
    void* m_ppkExtra;       // +0x20
};

class NiAlphaProperty : public NiObjectNET {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { GetMemoryManager().Deallocate(apMem, false); }

    NiAlphaProperty() : m_uFlags(0xEC) {
        m_ucAlphaTestRef = 0;
    }
    virtual ~NiAlphaProperty();

    void SetAlphaBlending(bool abAlpha) {
        if (abAlpha) m_uFlags.v |= 1;
        else m_uFlags.v &= ~1;
    }

    struct Flags { Flags(uint16_t auiFlags) : v(auiFlags) {} uint16_t v; };
    Flags m_uFlags;         // +0x28
    uint8_t m_ucAlphaTestRef;  // +0x2a
};

class BSFixedString {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { GetMemoryManager().Deallocate(apMem, false); }

    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

class BSFadeNode : public NiRefObject {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    static void operator delete(void* apMem) { GetMemoryManager().Deallocate(apMem, true); }

    BSFadeNode();
    static void InitSDM();

    char pad10[0x108 - 0x10];
    uint64_t uiFlags;  // +0x108 (NiAVObject flags)
    char pad110[0x1a0 - 0x110];
    float fCurrentFade;       // +0x1a0
    float fCurrentDecalFade;  // +0x1a4
    char pad1a8[0x1c0 - 0x1a8];
};

extern NiPointer<NiAlphaProperty> DAT_146721a20;
extern BSFixedString* DAT_146721a08;
extern NiPointer<BSFadeNode> DAT_146721a28;

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) {
        uiOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiOldContext; }
    uint32_t uiOldContext;
};

void BSFadeNode::InitSDM() {
    MemoryContextScope kContext(0x18);

    DAT_146721a20 = new NiAlphaProperty;
    DAT_146721a20->SetAlphaBlending(true);

    DAT_146721a08 = new BSFixedString("FadeNode Anim");

    DAT_146721a28 = new BSFadeNode;
    BSFadeNode* pFadeNode = DAT_146721a28.m_pObject;
    pFadeNode->uiFlags |= 0x8000;
    pFadeNode->fCurrentFade = 1.0f;
    DAT_146721a28->fCurrentFade = 1.0f;
    DAT_146721a28->fCurrentDecalFade = 1.0f;
}
}   // namespace f4m_1427d1f80
