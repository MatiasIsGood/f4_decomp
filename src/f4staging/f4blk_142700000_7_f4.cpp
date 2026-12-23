// src/f4staging/f4blk_142700000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427074b0
namespace f4m_1427074b0 {
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    const char* data;
};

void FUN_141b10d00(BSTArrayBase* base);   // BSTArrayBase constructor
void FUN_141b10fc0(BSTArrayBase* base);   // BSTArrayBase destructor

// BSScrapArray<BSFixedString>.
struct NameArray_1427074b0
{
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    NameArray_1427074b0()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~NameArray_1427074b0()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                uint64_t n = count;
                do
                {
                    items->~BSFixedString();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

// A reference-counted list node with a name.
class Node_1427074b0
{
public:
    virtual ~Node_1427074b0();
    volatile long refCount;            // 0x08
    BSFixedString name;                // 0x10
    Node_1427074b0* next;              // 0x18
};

// Strong pointer to a node.
struct NodePtr_1427074b0
{
    Node_1427074b0* object;

    explicit NodePtr_1427074b0(Node_1427074b0* p) : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NodePtr_1427074b0()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    NodePtr_1427074b0& operator=(Node_1427074b0* p)
    {
        if (p != object)
        {
            Node_1427074b0* old = object;
            object = p;
            if (p)
                _InterlockedIncrement(&p->refCount);
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

void FUN_1426f43a0(Node_1427074b0* node, NameArray_1427074b0* names);

class Source_1427074b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual const BSFixedString& GetName();     // 0x10
    virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08();
    virtual bool IsDefault();                   // 0x48
};

class Target_1427074b0
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void* GetHandle();                  // 0x190
};

struct Binder_1427074b0;
struct Result_1427074b0;
void FUN_14278d630(Result_1427074b0* result, Binder_1427074b0* binder, NameArray_1427074b0* names, void* handle);

struct Binder_1427074b0
{
    Source_1427074b0* source;          // 0x00

    bool FUN_1427074b0(Node_1427074b0** list, Target_1427074b0* target, Result_1427074b0* result_);
};

// Binds target: directly when the source is the default one, otherwise through the list node named like the source.
bool Binder_1427074b0::FUN_1427074b0(Node_1427074b0** list, Target_1427074b0* target, Result_1427074b0* result_)
{
    bool result = true;
    if (source->IsDefault())
    {
        FUN_14278d630(result_, this, 0, target->GetHandle());
    }
    else
    {
        NodePtr_1427074b0 node(*list);
        BSFixedString name(source->GetName());
        for (;;)
        {
            if (!node.object)
            {
                result = false;
                break;
            }
            if (node.object->name.data == name.data)
            {
                NameArray_1427074b0 names;
                FUN_1426f43a0(node.object, &names);
                FUN_14278d630(result_, this, &names, target->GetHandle());
                break;
            }
            node = node.object->next;
        }
    }
    return result;
}
}   // namespace f4m_1427074b0

// @f4 0x1427076c0
namespace f4m_1427076c0 {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60, 0x141b41e70, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSFixedString& operator<<(const char* apString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (class, the reference count, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor and the members)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs);

    void SetPtr(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = apPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
    }

    T* GetPtr() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (FixedLengthMemoryManagementPol: the member, the constructor, the destructor and Deallocate)
template <class T, int CAPACITY>
class FixedLengthMemoryManagementPol
{
protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}
    void Deallocate(T*& arpString) { arpString = 0; }

public:
    T pMemberString[CAPACITY];
};

// src: PDB 1.10.155 (BSStringT over its memory policy: the members, the constructor, the destructor and QString);
// src: PC_PDB_2019 0x140550b00 (SPrintF)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            TMemoryPolicy<T, CAPACITY>::Deallocate(pString);
    }

    const T* QString() const { return pString ? pString : ""; }
    int SPrintF(const char* apFormat, ...);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (BSStaticStringT and its constructor)
template <unsigned int CAPACITY>
class BSStaticStringT : public BSStringT<char, CAPACITY, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

namespace BSScript
{
    class ErrorLogger;
    class Stack;
    class StackFrame;
    class TypeInfo;

    namespace Internal
    {
        class VirtualMachine;
    }

    // src: PDB 1.10.155 (class, base, the destructor, virtual slots 0 to 20 and the size, 0x10)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        enum CallResult;
        enum FunctionType;

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual TypeInfo GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam(unsigned int, BSFixedString&, TypeInfo&) const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual FunctionType GetFunctionType() const = 0;
        virtual unsigned int GetUserFlags() const = 0;
        virtual const BSFixedString& GetDocString() const = 0;
        virtual void InsertLocals(StackFrame&) const = 0;
        virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>&, ErrorLogger&, Internal::VirtualMachine&,
                                bool) const = 0;
        virtual const BSFixedString& GetSourceFilename() const = 0;
        virtual bool TranslateIPToLineNumber(unsigned int, unsigned int&) const = 0;
        virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString&) const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool) = 0;
    };

    // src: PDB 1.10.155 (class, base and the size, 0xa8; untouched ranges are gaps named by their offset)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        uint8_t unknown004[0x4];
        uint8_t unknown008[0x78];
        unsigned int uiStackID;  // 80
        uint8_t unknown084[0x24];
    };

    // src: PDB 1.10.155 (class, members and the size, 0x40; untouched ranges are gaps named by their offset)
    class StackFrame
    {
    public:
        Stack& rkParent;       // 00
        StackFrame* pPreviousFrame;  // 08
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;  // 10
        uint8_t unknown018[0x28];
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSScript::Stack::DumpVarsPointingAtObjToLog.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_299489c7fc39f925edd3aa5540d66d13
{
public:
    const char* apLinePrefix;
    unsigned int& curFrameIndex;
    int& curVarIndex;
    const BSScript::StackFrame*& pcurFrame;
    const BSScript::Stack* __this;

    void operator()(BSFixedString& arPrefix) const;
};

// src: PDB 1.10.155 0x1427076c0
void lambda_299489c7fc39f925edd3aa5540d66d13::operator()(BSFixedString& arPrefix) const
{
    // Q14: the counted copy of the frame's function, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> spFunction;
    spFunction.SetPtr(pcurFrame->pOwningFunction.GetPtr());
    BSFixedString varName;
    if (curVarIndex == -1)
    {
        varName << "self";
    }
    else if (!spFunction->GetVarNameForStackIndex(curVarIndex, varName))
    {
        varName << "<unknown>";
    }

    BSStaticStringT<1024> buffer;
    buffer.SPrintF("%s[Stack %u frame %u] %s.%s.%s().%s", apLinePrefix, __this->uiStackID, curFrameIndex,
                   spFunction->GetObjectTypeName().QString(), spFunction->GetStateName().QString(),
                   spFunction->GetName().QString(), varName.QString());
    arPrefix << buffer.QString();
}
}   // namespace f4m_1427076c0
