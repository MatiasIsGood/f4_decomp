// src/f4staging/f4blk_140ae0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140ae57c0
namespace f4m_140ae57c0 {
// Reference-counted base of the renderer's objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class NiTexture : public NiRefObject {};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& arPointer) {
        T* pObject = arPointer.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* m_pObject;
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arTexture, bool abSRGB,
                           bool abCompressed, bool abFlag);
};

namespace Interface3D {
class Renderer {
public:
    static void InitSDM();
};
}

// The thread's current memory context.
enum MEM_CONTEXT { MC_INTERFACE3D = 0x42 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
// The Pip-Boy screen effect texture.
extern NiPointer<NiTexture> DAT_146721bd8;

// Switches the thread's memory context for a scope.
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(const MEM_CONTEXT& aeContext) : ePrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = aeContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

// Loads the Pip-Boy screen effect texture.
// src: PC_PDB_2019 0x140ae57c0
void Interface3D::Renderer::InitSDM() {
    ScopedMemoryContext context(MC_INTERFACE3D);
    NiPointer<NiTexture> sppipboyFXTexture;
    BSShaderManager::GetTexture("Textures\\AnimObjects\\PipBoy\\PipboyFX.dds", true, sppipboyFXTexture, false, false,
                                false);
    DAT_146721bd8 = sppipboyFXTexture;
}
}   // namespace f4m_140ae57c0

// @f4 0x140ae5ca0
namespace f4m_140ae5ca0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class ReadLock {
public:
    explicit ReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~ReadLock() { lock.UnlockRead(); }

private:
    BSReadWriteLock& lock;
};

namespace Interface3D {

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);

private:
    struct FindByName {
        Renderer*& result;
        BSFixedString name;

        void operator()(Renderer* renderer) const {
            if (renderer->name == name)
                result = renderer;
        }
    };
    unsigned char renderState[0x208];
    BSFixedString name;
};
}

struct RendererArray : BSTArrayHeapAllocator, BSTArrayBase {
    Interface3D::Renderer* operator[](unsigned int index) const {
        return static_cast<Interface3D::Renderer**>(data)[index];
    }
};

extern BSReadWriteLock DAT_145a66b50;
extern RendererArray DAT_145a66b58;

// src: PC_PDB_2019 0x140ae5ca0
Interface3D::Renderer* Interface3D::Renderer::GetByName(const BSFixedString& name) {
    MemoryContext context(0x42);
    Renderer* result = nullptr;
    const FindByName find = {result, name};
    {
        const ReadLock guard(DAT_145a66b50);
        for (unsigned int index = 0; index < DAT_145a66b58.size; ++index)
            find(DAT_145a66b58[index]);
    }
    return result;
}
}   // namespace f4m_140ae5ca0
