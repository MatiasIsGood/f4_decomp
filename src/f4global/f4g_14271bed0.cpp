#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include <string.h>

extern __declspec(thread) unsigned DAT_146a8c9c0;

template<> class BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> {
public:
    BSScript::StructTypeInfo* pPtr;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual int Seek(size_t, int) const = 0;
    virtual int Read(size_t size, void* dest) const = 0;
};

struct BSTObjectArenaScrapAllocBase {
    class ScrapHeap* pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template<class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T entries[N];
        Page* next;
    };

    struct Iterator {
        T* pos;
        Page* page;
        Iterator(T* p, Page* block) : pos(p), page(block) {}
        T operator*() const { return *pos; }
        bool operator!=(const Iterator& other) const { return pos != other.pos; }
        void operator++() {
            if (++pos >= page->entries + N) {
                page = page->next;
                if (page)
                    pos = page->entries;
            }
        }
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();
    Iterator end() const {
        T* pos = pCurrAddPos;
        if (pCurr && pos >= pCurr->entries + N && pCurr->next)
            pos = pCurr->next->entries;
        return Iterator(pos, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned Size;
};

extern int BSsprintf(char*, size_t, const char*, ...);
extern const char DAT_143079950[], DAT_14307bfa0[], DAT_14307c010[], DAT_14307c058[];
extern const unsigned DAT_14307bac0;
extern const BSFixedString DAT_14671e908;

namespace BSScript {
namespace Internal {
template<> class CachedErrorMessageImpl<char*> : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(char* text) : Message(text) {}
    virtual void GetErrorMsg(BSFixedString&) const;
    char* Message;
    BSFixedString sCachedValue;
};

class ReadableTypeTable {
public:
    bool GetTypeIndexArray(const BSFixedString& asType, BSTObjectArena<unsigned, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;
};
}

class IVMSaveLoadInterface {
public:
    // The table accessor dispatches through slot 24.
    struct Methods {
        void* saveAndLoad[24];
        const Internal::ReadableTypeTable* (*GetReadableTypeTable)(const IVMSaveLoadInterface*);
    }* methods;
    const Internal::ReadableTypeTable* GetReadableTypeTable() const {
        return methods->GetReadableTypeTable(this);
    }
};

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    BSFixedString sName;
};
class StructTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~StructTypeInfo();
    BSFixedString sName;
    ObjectTypeInfo* pContainingObjTypeInfo;
    BSTArray<struct StructVar, BSTArrayHeapAllocator> VariablesA;
    bool GetVariableIsConst(unsigned auiVarIndex, bool abCheckValid) const;
};

// Both queries pass the address of the type word as their only argument.
extern TypeInfo::RawType FUN_1404de1a0(const TypeInfo* self);
extern ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* self);

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;
    Variable() {
        VarType.uData = 0;
        // The raw tag occupies the low word of the initialized type.
        const TypeInfo::RawType rawType = TypeInfo::RawType(0);
        memcpy(&VarType.uData, &rawType, sizeof(rawType));
        uiValue = 0;
    }
    ~Variable() { Cleanup(); }
    bool ReadVariable(const BSStorage& aStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apValue);
    Variable& operator=(const Variable& other) { Assign(other); return *this; }
private:
    void Cleanup();
    void Assign(const Variable&);
};

class Struct : public BSIntrusiveRefCounted {
public:
    BSSpinLock StructLock;
    BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    bool bConstructed;
    bool bValid;

    // The variable array starts directly after the struct header.
    Variable* Variables() { return reinterpret_cast<Variable*>(this + 1); }
    static bool LoadStruct(Struct*, const BSStorage&, const IVMSaveLoadInterface&, IVirtualMachine&, bool&);
};

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template<class T>
static inline bool ReadValue(const BSStorage& aStorage, T& value) {
    struct ReadBuffer { T value; } input;
    int result = aStorage.Read(sizeof(T), &input.value);
    if (result == 0)
        value = input.value;
    return result == 0;
}

// src: PC_PDB_2019 0x14271bed0
bool Struct::LoadStruct(Struct* apStructToLoad, const BSStorage& aStorage, const IVMSaveLoadInterface& aSaveLoadInterface,
                        IVirtualMachine& arVM, bool& arbDataValid) {
    MemoryContext context(0x14);
    unsigned char flags = 0;
    bool headerValid = ReadValue(aStorage, flags);
    if (apStructToLoad) {
        apStructToLoad->bConstructed = (flags & 1) != 0;
        apStructToLoad->bValid = ((flags >> 1) & 1) != 0;
    }
    const unsigned varCount = apStructToLoad ? apStructToLoad->pType.pPtr->VariablesA.size : 0;

    unsigned savedCount = 0;
    bool success;
    if (headerValid && ReadValue(aStorage, savedCount)) {
        success = true;
        BSTObjectArena<unsigned, BSTObjectArenaScrapAlloc, 32> kvarIndexArray;
        bool indexValid = false;
        if (apStructToLoad) {
            const BSFixedString& name = apStructToLoad->pType.pPtr->sName;
            indexValid = aSaveLoadInterface.GetReadableTypeTable()->GetTypeIndexArray(name, kvarIndexArray);
            if (!indexValid) {
                char serrorText[1024];
                BSsprintf(serrorText, sizeof(serrorText), DAT_143079950, apStructToLoad->pType.pPtr->sName.QString());
                arVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_WARNING);
            }
        }
        auto it = kvarIndexArray.begin();
        for (unsigned i = 0; success && i < savedCount; ++i) {
            Variable kvariableRead;
            success = kvariableRead.ReadVariable(aStorage, aSaveLoadInterface, arVM, arbDataValid);
            if (apStructToLoad && indexValid) {
                if (success) {
                    if (it != kvarIndexArray.end()) {
                        unsigned index = *it;
                        if (index != DAT_14307bac0 && !apStructToLoad->pType.pPtr->GetVariableIsConst(index, true)) {
                            if (index < varCount) {
                                Variable& dest = apStructToLoad->Variables()[index];
                                if (FUN_1404de1a0(&kvariableRead.VarType) == 1 &&
                                    FUN_1426fcc40(&kvariableRead.VarType)->sName.pData == DAT_14671e908.pData)
                                    dest.FromObject(kvariableRead.AsObjectReference());
                                else
                                    dest = kvariableRead;
                            } else {
                                char serrorText[1024];
                                BSsprintf(serrorText, sizeof(serrorText), DAT_14307bfa0, index, apStructToLoad->pType.pPtr->sName.QString());
                                arVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_WARNING);
                            }
                        }
                    }
                } else {
                    char serrorText[1024];
                    BSsprintf(serrorText, sizeof(serrorText), DAT_14307c010, i, apStructToLoad->pType.pPtr->sName.QString());
                    arVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
                }
            }
            if (it != kvarIndexArray.end())
                ++it;
        }
    } else {
        success = false;
        if (apStructToLoad) {
            char serrorText[1024];
            BSsprintf(serrorText, sizeof(serrorText), DAT_14307c058, apStructToLoad->pType.pPtr->sName.QString());
            arVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
        }
    }
    return success;
}
}
