// src/f4staging/f4blk_142730000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x142732080
namespace f4m_142732080 {
struct Obj {
    char m_pad_0x0[0x82bc];
    unsigned char m_value;
};

void FUN_142732080(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_142732080

// @f4 0x142732090
namespace f4m_142732090 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_142732090 {
    uint8_t unk00[0xbdc4];
    BSSpinLock lock;
    uint8_t unk_bdcc[0x28];
    int32_t state;
};

bool FUN_142732090(Obj_142732090* self) {
    LockGuard guard(&self->lock);
    return self->state == 2;
}
}   // namespace f4m_142732090

// @f4 0x1427323a0
namespace f4m_1427323a0 {
// src: PC_PDB_2019 0x1427323a0

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    uint32_t refCount;
};

struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    void Reset() {
        if (ptr) {
            ObjectTypeInfo* old = ptr;
            ptr = nullptr;
            if (_InterlockedExchangeAdd(reinterpret_cast<long*>(&old->refCount), -1) - 1 == 0) {
                typedef void (*DtorFn)(ObjectTypeInfo*, int);
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<DtorFn>(vtbl[0])(old, 1);
            }
        }
    }
};

struct BSFixedString;

extern "C" {
    void FUN_141b41ca0(BSFixedString* a_str);
    void FUN_141b41ed0(BSFixedString* a_dst, const BSFixedString* a_src);
    void FUN_141b41e60(BSFixedString* a_str);
    void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
    void FUN_142741810(void* a_vm, BSFixedString* a_name, ObjectTypePtr* a_out);
}

struct BSFixedString {
    const char* data;
    BSFixedString() { FUN_141b41ca0(this); }
    ~BSFixedString() { FUN_141b41e60(this); }
    BSFixedString& operator=(const BSFixedString& a_rhs) {
        FUN_141b41ed0(this, &a_rhs);
        return *this;
    }
};

struct TypeMapEntry {
    uint32_t key;
    uint32_t unk04;
    BSFixedString val;
    TypeMapEntry* next;
};

struct TypeMap {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TypeMapEntry* sentinel;
    uint64_t unk18;
    TypeMapEntry* entries;

    bool Find(uint32_t a_key, BSFixedString& a_out) const {
        uint32_t hash;
        FUN_141b107a0(&hash, a_key, 0);
        TypeMapEntry* entries = this->entries;
        TypeMapEntry* found = nullptr;
        if (entries) {
            TypeMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->val;
        }
        return ok;
    }
};

struct VirtualMachine {
    uint64_t unk00[0xC0 / 8];
    BSSpinLock m_lock;
    uint64_t unkC8[(0x1D0 - 0xC8) / 8];
    TypeMap typeMap;

    bool GetScriptObjectType(uint32_t a_id, ObjectTypePtr& a_out);
};

bool VirtualMachine::GetScriptObjectType(uint32_t a_id, ObjectTypePtr& a_out) {
    a_out.Reset();
    LockGuard guard(&m_lock);
    BSFixedString name;
    if (typeMap.Find(a_id, name)) {
        FUN_142741810(this, &name, &a_out);
    }
    return a_out.ptr != nullptr;
}
}   // namespace f4m_1427323a0

// @f4 0x1427328b0
namespace f4m_1427328b0 {
extern "C" unsigned DAT_1467347b4;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local marker at .tls + 0x9c0

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

// BSTScatterTableBase::GetAtImpl  // src: reasoned
extern bool FUN_141325320(void* apTable, void* apKey, unsigned int* outValue);

// src: PDB 1.10.155
struct BSScript_Internal_VirtualMachine
{
    char pad0[0xc0];
    BSSpinLock kTypeInfoLock;         // 0xc0
    char padC8[0x138];
    void* kObjectTypeToTypeID;        // 0x200 (BSTDefaultScatterTable<BSFixedString,unsigned int>)
};

// Saves the thread-local marker on entry; the caller restores it when done.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
};

// Holds the type info spin lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BSScript_Internal_VirtualMachine* apVM) : lock(&apVM->kTypeInfoLock) {}
};

// BSScript::Internal::VirtualMachine::GetTypeIDForScriptObject  // src: PDB 1.10.155
bool FUN_1427328b0(
    BSScript_Internal_VirtualMachine* apVM,
    void* asObjectTypeName,
    unsigned int* auiTypeID)
{
    GuardHolder guard;
    LockHolder holder(apVM);

    FUN_1400244d0(holder.lock, nullptr);

    bool result = FUN_141325320(&apVM->kObjectTypeToTypeID, asObjectTypeName, auiTypeID);

    if (holder.lock != nullptr)
    {
        holder.lock->Unlock();
    }

    DAT_146a8c9c0 = guard.saved;
    return result;
}
}   // namespace f4m_1427328b0

// @f4 0x142732970
namespace f4m_142732970 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

// One slot of the type map: the object type's name, its id, and the chain pointer (null when the slot is empty).
struct TypeMapEntry
{
    BSFixedString key;        // 0x00
    uint32_t uiTypeID;        // 0x08
    uint32_t uiUnused;        // 0x0c
    TypeMapEntry* pNext;      // 0x10
};

// The id-to-name scatter table of the virtual machine.  src: PDB 1.10.155 (uiSize, uiFree, pTable)
struct TypeMap
{
    char pad00[0x0c];
    uint32_t uiSize;          // 0x0c
    uint32_t uiFree;          // 0x10
    char pad14[0x14];
    TypeMapEntry* pTable;     // 0x28
};

// The engine's scrap-heap array of interned strings.  src: PC_PDB_2019 (layout: the allocator, then the element count)
template <class T>
class BSScrapArray
{
public:
    BSScrapArrayAllocator kAllocator;   // 0x00 (heap, data, capacity)
    uint32_t uiSize;                    // 0x18
};

// BSTArray<BSFixedString,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
extern bool FUN_1424e98b0(BSScrapArray<BSFixedString>* apArray, uint32_t auiSize);

// BSFixedString::operator=  // src: PDB 1.10.155
extern void FUN_141b41ed0(BSFixedString* apDest, const BSFixedString* apSource);

// Holds the type-info lock across the enumeration.
struct TypeInfoAccess
{
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        FUN_1400244d0(lock, nullptr);
    }

    void Leave()
    {
        if (lock != nullptr)
            lock->Unlock();
    }
};

// A slot is empty while its chain pointer is null.
static inline bool IsEmpty(const TypeMapEntry* cur, const TypeMapEntry* end)
{
    return cur < end && cur->pNext == 0;
}

namespace BSScript
{
namespace Internal
{
class VirtualMachine
{
public:
    // src: PC_PDB_2019 0x142732970
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& arkObjectTypeList) const;

private:
    char pad00[0xb8];
    mutable BSSpinLock kTypeInfoLock;   // 0x0c0
    char padC8[0x130];
    TypeMap kObjectTypeToTypeID;        // 0x1f8
};
}
}

void BSScript::Internal::VirtualMachine::GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& arkObjectTypeList) const
{
    TypeInfoAccess access;
    access.Enter(kTypeInfoLock);

    const TypeMap& rkMap = kObjectTypeToTypeID;
    FUN_1424e98b0(&arkObjectTypeList, rkMap.uiSize - rkMap.uiFree);

    uint32_t uiIndex = 0;
    const TypeMapEntry* pEntry = 0;
    const TypeMapEntry* pEnd = 0;
    const TypeMapEntry* pStop;
    if (rkMap.pTable != 0)
    {
        pEntry = rkMap.pTable;
        pEnd = rkMap.pTable + rkMap.uiSize;
        while (IsEmpty(pEntry, pEnd))
            ++pEntry;
    }
    if (rkMap.pTable != 0)
        pStop = rkMap.pTable + rkMap.uiSize;
    else
        pStop = 0;

    while (pEntry != pStop)
    {
        FUN_141b41ed0(static_cast<BSFixedString*>(arkObjectTypeList.kAllocator.data) + uiIndex, &pEntry->key);
        ++uiIndex;
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }

    access.Leave();
}
}   // namespace f4m_142732970

// @f4 0x142732a90
namespace f4m_142732a90 {
struct AllocationContextScope_142732a90 {
    int32_t previous;                          

    void Enter(int32_t value) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }
    ~AllocationContextScope_142732a90() { DAT_146a8c9c0 = previous; }
};

struct RefCounted_142732a90 {
    virtual void Dispose(uint32_t flags) = 0;  

    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void ReleaseRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            Dispose(1);
    }
    uint32_t DecRefValue() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;                         
};

struct TypeInfo_142732a90 : RefCounted_142732a90 {
    uint64_t name;                             
    TypeInfo_142732a90* parent;                
};

template <class T>
struct SmartPtr_142732a90 {
    T* ptr;                                    

    SmartPtr_142732a90() : ptr(0) {}
    SmartPtr_142732a90(T* value) : ptr(value) { if (ptr) ptr->AddRef(); }
    ~SmartPtr_142732a90() {
        if (ptr && ptr->DecRefValue() == 0)
            ptr->Dispose(1);
    }
    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = 0;
            old->ReleaseRef();
        }
    }
    const SmartPtr_142732a90& operator=(T* apRhs) {
        if (apRhs != ptr) {
            T* pOldPtr = ptr;
            if (apRhs)
                apRhs->AddRef();
            ptr = apRhs;
            if (pOldPtr)
                pOldPtr->ReleaseRef();
        }
        return *this;
    }
};

struct HashNode_142732a90 {
    uint64_t key;                              
    uint64_t unk08;                            
    HashNode_142732a90* next;                  
};

struct VirtualMachine_142732a90 {
    uint8_t unk00[0xc0];                       
    BSSpinLock lock;                           
    uint8_t unkc8[0x13c];                      
    uint32_t bucketCount;                      
    uint8_t unk208[8];                         
    HashNode_142732a90* sentinel;              
    uint8_t unk218[8];                         
    HashNode_142732a90* table;                 
};

bool FUN_142741810(VirtualMachine_142732a90* machine, const BSFixedString& name,
                   SmartPtr_142732a90<TypeInfo_142732a90>& result);
extern "C" {
void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t initial);

bool FUN_142732a90(VirtualMachine_142732a90* machine, const BSFixedString& name,
                   SmartPtr_142732a90<TypeInfo_142732a90>& out)
{
    AllocationContextScope_142732a90 scope;
    scope.Enter(0x12);
    out = static_cast<TypeInfo_142732a90*>(0);

    SmartPtr_142732a90<TypeInfo_142732a90> foundType;
    bool found = false;
    BSAutoLock<BSSpinLock> guard(machine->lock);

    if (FUN_142741810(machine, name, foundType))
    {
        SmartPtr_142732a90<TypeInfo_142732a90> parent(foundType.ptr->parent);
        if (parent.ptr)
        {
            while (parent.ptr)
            {
                if (found)
                    break;

                uint32_t crc;
                FUN_141b10830(crc, parent.ptr->name, 0);

                HashNode_142732a90* node = 0;
                HashNode_142732a90* table = machine->table;
                if (table)
                {
                    uint64_t index = (uint64_t)(machine->bucketCount - 1) & (uint64_t)crc;
                    HashNode_142732a90* bucket = &table[index];
                    if (bucket && bucket->next)
                    {
                        uint64_t wanted = parent.ptr->name;
                        while (true)
                        {
                            if (bucket->key == wanted)
                            {
                                node = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != machine->sentinel)
                                continue;
                            break;
                        }
                    }
                }
                found = (node != 0);

                if (found)
                {
                    TypeInfo_142732a90* oldResult = out.ptr;
                    if (parent.ptr != oldResult)
                    {
                        parent.ptr->AddRef();
                        out.ptr = parent.ptr;
                        if (oldResult)
                            oldResult->ReleaseRef();
                    }
                }
                else
                {
                    TypeInfo_142732a90* next = parent.ptr->parent;
                    if (next != parent.ptr)
                    {
                        TypeInfo_142732a90* old = parent.ptr;
                        parent.ptr = next;
                        if (next)
                            next->AddRef();
                        if (old)
                            old->ReleaseRef();
                    }
                }
            }
        }
    }
    return found;
}

}
}   // namespace f4m_142732a90

// @f4 0x142732c90
namespace f4m_142732c90 {
struct BSFixedString;

struct BSScriptObjectTypeInfo
{
    virtual ~BSScriptObjectTypeInfo();
    volatile long refCount;
    uint8_t pad0C[0x40 - 0x0C];
    uint32_t flags;
};

namespace BSScript
{
namespace Internal
{
class VirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual bool FindObjectType(BSFixedString const& name, BSScriptObjectTypeInfo** out);
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool TypeIsValid(BSFixedString const& asObjectTypeName);
};
}
}

// src: PC_PDB_2019 0x142732c90
bool BSScript::Internal::VirtualMachine::TypeIsValid(BSFixedString const& asObjectTypeName)
{
    BSScriptObjectTypeInfo* pobjType = nullptr;
    bool result;
    if (FindObjectType(asObjectTypeName, &pobjType) && pobjType != nullptr &&
        (pobjType->flags & 3u) == 3u) {
        result = true;
    } else {
        result = false;
    }
    BSScriptObjectTypeInfo* released = pobjType;
    if (released != nullptr && _InterlockedDecrement(&released->refCount) == 0) {
        void** vtable = *(void***)released;
        void (*destroy)(BSScriptObjectTypeInfo*, int) = (void (*)(BSScriptObjectTypeInfo*, int))vtable[0];
        destroy(released, 1);
    }
    return result;
}
}   // namespace f4m_142732c90
