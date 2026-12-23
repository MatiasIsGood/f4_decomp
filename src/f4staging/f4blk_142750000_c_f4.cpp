// src/f4staging/f4blk_142750000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14275c900
namespace f4m_14275c900 {
// BSTArrayBase::~BSTArrayBase (not declared in BSTArray.h yet; called by placeholder).
void FUN_141b10fc0(BSTArrayBase* array);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            T* items = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace BSScript {

class IVirtualMachine;
class ErrorLogger;
class ILoader;
class ITypeLinkedCallback;

class IObjectProcessor {
public:
    virtual ~IObjectProcessor() {}
};

// Its destructor is the compiler-generated one: it destroys the three scrap arrays and resets the base vtable, without
// storing the class's own vtable first.
// src: PC_PDB_2019 0x14275c900
class LinkerProcessor : public IObjectProcessor {
public:
    IVirtualMachine* pVM;
    ErrorLogger* rErrorHandler;
    ILoader* pLoader;
    ITypeLinkedCallback* pTypeLinkedCallback;
    bool bForceReload;
    BSScrapArray<BSFixedString> LoadedParentsA;
    BSScrapArray<BSFixedString> ObjectsToTypecheckA;
    BSScrapArray<BSFixedString> ProcessQueueA;
    void* rClassMap;
    void* rStructMap;
};

// The virtual machine owns one linker; destroying its owner is what emits the linker's destructor in this unit.
template <class T>
struct LinkerOwner {
    ~LinkerOwner() {}
    T linker;
};
template struct LinkerOwner<LinkerProcessor>;

}  // namespace BSScript
}   // namespace f4m_14275c900

// @f4 0x14275cef0
namespace f4m_14275cef0 {
// MemoryManager::UpdateInitState (protected static).
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

namespace BSScript {

class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }
};

}

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : pObject(object)
    {
        if (pObject) {
            pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    const BSTSmartPointer& operator=(T* object);

    T* pObject;
};

namespace BSScript {
namespace Internal {

// A script attached to an object: the object pointer with a flag in bit 0.
class AttachedScript : public BSTSmartPointer<Object> {
public:
    AttachedScript(const AttachedScript& other) : BSTSmartPointer<Object>(other.GetScript())
    {
        pObject = other.pObject;
    }

    AttachedScript& operator=(const AttachedScript& other)
    {
        Object* value = other.pObject;
        pObject = GetScript();
        BSTSmartPointer<Object>::operator=(StripFlag(value));
        pObject = value;
        return *this;
    }

    ~AttachedScript()
    {
        pObject = GetScript();
    }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

    Object* GetScript() const { return StripFlag(pObject); }

    static Object* StripFlag(Object* value)
    {
        return reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(value) & ~static_cast<uintptr_t>(1));
    }
};

}
}

template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther);

    T* GetLocal() { return reinterpret_cast<T*>(InternalStorage); }
    const T* GetLocal() const { return reinterpret_cast<const T*>(InternalStorage); }

    unsigned int uiSize;  // 00
    union {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };                    // 08
};

// src: PC_PDB_2019 0x14275cef0
template <>
BSTSmallSharedArray<BSScript::Internal::AttachedScript>& BSTSmallSharedArray<BSScript::Internal::AttachedScript>::operator=(const BSTSmallSharedArray<BSScript::Internal::AttachedScript>& arOther)
{
    if (arOther.uiSize == 1) {
        if (uiSize == 1) {
            *GetLocal() = *arOther.GetLocal();
        } else {
            ::new (InternalStorage) BSScript::Internal::AttachedScript(*arOther.GetLocal());
        }
    } else {
        if (uiSize == 1) {
            GetLocal()->~AttachedScript();
        }
        pExternalStorage = arOther.pExternalStorage;
    }
    uiSize = arOther.uiSize;
    return *this;
}
}   // namespace f4m_14275cef0
