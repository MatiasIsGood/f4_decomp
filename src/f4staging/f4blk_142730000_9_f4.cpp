// src/f4staging/f4blk_142730000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142739080
namespace f4m_142739080 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

// src: PC_PDB_2019 0x142739080 BSScript::Internal::VirtualMachine::CreateObject

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
            delete p;
    }
    const BSTSmartPointer& operator=(T* p) throw();
    T* pPtr;
};

namespace BSScript {
struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual unsigned __int64 EmptyHandle() const throw();
};
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo() throw();
    unsigned int GetVariableCount() const throw();
    volatile long refCount;
};
class Object;
class ObjectBindPolicy {
public:
    void BindObject(const BSTSmartPointer<Object>& arObj, unsigned __int64 aHandle) throw();
};
namespace Internal { class VirtualMachine; }
class Object {
    friend class Internal::VirtualMachine;
    Object(const BSTSmartPointer<ObjectTypeInfo>& arType, IObjectHandlePolicy& arPolicy, unsigned int auiProps) throw();
    void Construct() throw();
public:
    ~Object() throw();
    unsigned int DecRef() throw();
    static void* operator new(size_t, unsigned int auiVars) throw() {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(((unsigned __int64)auiVars + 3) << 4, 0, false);
    }
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};
class IVirtualMachine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& arType) throw();
    volatile unsigned int uiRefCount;
};
class IVMObjectBindInterface {
public:
    virtual bool CreateObject(const BSFixedString& asObjectTypeName, unsigned int auiPropertiesLeftToInit, BSTSmartPointer<Object>& arNewObj) = 0;
};
namespace Internal {
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
public:
    virtual bool CreateObject(const BSFixedString& asObjectTypeName, unsigned int auiPropertiesLeftToInit, BSTSmartPointer<Object>& arNewObj);
    char pad[0x90 - 0x18];
    IObjectHandlePolicy* rkHandlePolicy;   // 0x90
    ObjectBindPolicy* rkObjectBindPolicy;  // 0x98
};

bool VirtualMachine::CreateObject(const BSFixedString& asObjectTypeName, unsigned int auiPropertiesLeftToInit, BSTSmartPointer<Object>& arNewObj)
{
    MemoryContextScope scope(0x14);
    if (Object* pOld = arNewObj.pPtr) {
        arNewObj.pPtr = 0;
        if (pOld->DecRef() == 0)
            delete pOld;
    }
    bool result;
    {
        BSTSmartPointer<ObjectTypeInfo> spType;
        result = GetScriptObjectType(asObjectTypeName, spType);
        if (result) {
            arNewObj = new (spType.pPtr->GetVariableCount()) Object(spType, *rkHandlePolicy, auiPropertiesLeftToInit);
            if (arNewObj.pPtr) {
                rkObjectBindPolicy->BindObject(arNewObj, rkHandlePolicy->EmptyHandle());
                arNewObj.pPtr->Construct();
            } else {
                result = false;
            }
        }
    }
    scope.Restore();
    return result;
}
}
}
}   // namespace f4m_142739080
