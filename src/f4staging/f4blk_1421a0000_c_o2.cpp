// src/f4staging/f4blk_1421a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1421ac1a0
namespace f4m_1421ac1a0 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const DAT_142ec3d38[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* pinfo = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    namespace Memory
    {
        inline void Free(void* p) { DAT_146577eb0->Free(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (DAT_142ec3d38, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ec3d38;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (DAT_142ec3d38) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                enum
                {
                    BuffSize = 16,
                    TextBufferCount = 126
                };

                struct Entry
                {
                    union
                    {
                        Entry* pNextAlloc;
                        char Buff[BuffSize];
                    };
                };

                Entry Entries[TextBufferCount];
                TextPage* pNext;
                void* pMem;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2);

            char* AllocTextBuffer(UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    if (!pFreeTextBuffers)
                        AllocateTextBuffers();
                    char* pbuffer = 0;
                    if (pFreeTextBuffers)
                    {
                        pbuffer = pFreeTextBuffers->Buff;
                        pFreeTextBuffers = pFreeTextBuffers->pNextAlloc;
                    }
                    return pbuffer;
                }
                return (char*)pHeap->Alloc(length + 1);
            }

            void FreeTextBuffer(char* pbuffer, UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    TextPage::Entry* pentry = (TextPage::Entry*)pbuffer;
                    pentry->pNextAlloc = pFreeTextBuffers;
                    pFreeTextBuffers = pentry;
                }
                else
                {
                    Memory::Free(pbuffer);
                }
            }

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void AllocateTextBuffers();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ac1a0
        ASStringNode* ASStringManager::CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2)
        {
            ASStringNode* pnode;
            UPInt length = l1 + l2;
            char* pbuffer = AllocTextBuffer(length);

            if (!pbuffer)
                return &EmptyStringNode;

            if (pstr1 && l1)
                memcpy(pbuffer, pstr1, l1);
            if (pstr2 && l2)
                memcpy(pbuffer + l1, pstr2, l2);
            pbuffer[length] = 0;

            ASStringKey key;
            key.pStr = pbuffer;
            UPInt hashValue = String::BernsteinHashFunctionCIS(pbuffer, length) & ASStringNode::Flag_HashMask;
            key.HashValue = hashValue;
            key.Length = length;

            if (StringSet.GetAlt(key, &pnode))
            {
                FreeTextBuffer(pbuffer, length);
                return pnode;
            }

            if ((pnode = AllocStringNode()) != 0)
            {
                ASStringNode* result = pnode;
                pnode->RefCount = 0;
                pnode->Size = (unsigned)length;
                pnode->pData = pbuffer;
                pnode->HashFlags = (unsigned)hashValue;
                pnode->pLower = 0;
                StringSet.Add(pnode);
                return result;
            }
            FreeTextBuffer(pbuffer, length);
            return &EmptyStringNode;
        }
    }
}
}   // namespace f4m_1421ac1a0

// @f4 0x1421ac390
namespace f4m_1421ac390 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const DAT_142ec3d38[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (DAT_142ec3d38, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ec3d38;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (DAT_142ec3d38) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                struct Entry;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ac390
        ASStringNode* ASStringManager::CreateStringNode(const char* pstr, UPInt length)
        {
            ASStringNode* pnode;

            if (!pstr || length == 0)
                return &EmptyStringNode;

            ASStringKey key;
            key.pStr = pstr;
            UPInt hashValue = String::BernsteinHashFunctionCIS(pstr, length) & ASStringNode::Flag_HashMask;
            key.HashValue = hashValue;
            key.Length = length;

            if (StringSet.GetAlt(key, &pnode))
                return pnode;

            if ((pnode = AllocStringNode()) != 0)
            {
                pnode->pData = AllocTextBuffer(pstr, length);
                if (pnode->pData)
                {
                    ASStringNode* result = pnode;
                    pnode->RefCount = 0;
                    pnode->Size = (unsigned)length;
                    pnode->HashFlags = (unsigned)hashValue;
                    pnode->pLower = 0;
                    StringSet.Add(pnode);
                    return result;
                }
                FreeStringNode(pnode);
            }
            return &EmptyStringNode;
        }
    }
}
}   // namespace f4m_1421ac390

// @f4 0x1421ac4c0
namespace f4m_1421ac4c0 {
struct FreeList_1421ac580;

struct StringRef_1421ac4c0 {
    uint64_t data;
};

struct StringData_1421ac4c0 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
    char text[1];
};

extern FreeList_1421ac580* DAT_146577eb0;

void FUN_142122ec0(StringRef_1421ac4c0* output);
void FUN_142124240(StringRef_1421ac4c0* output, void* source, void* extra);
void* FUN_1421ac390(void* target, const char* text, uint64_t length);

void* FUN_1421ac4c0(void* target, void* source, void* extra)
{
    StringRef_1421ac4c0 ref;
    FUN_142122ec0(&ref);
    FUN_142124240(&ref, source, extra);

    StringData_1421ac4c0* data = (StringData_1421ac4c0*)(ref.data & ~(uint64_t)3);
    uint64_t length = *(uint64_t*)data & 0x7fffffffffffffff;
    void* result = FUN_1421ac390(target, data->text, length);

    data = (StringData_1421ac4c0*)(ref.data & ~(uint64_t)3);
    if (_InterlockedDecrement(&data->refCount) == 0)
    {
        void* manager = DAT_146577eb0;
        void** vtable = *(void***)manager;
        ((void(*)(void*, void*))vtable[12])(manager, data);
    }

    return result;
}
}   // namespace f4m_1421ac4c0

// @f4 0x1421ac580
namespace f4m_1421ac580 {
struct Node_1421ac580
{
    Node_1421ac580* unk00;   
    uint64_t unk08;          
    void* unk10;             
    uint32_t unk18;          
    uint32_t flags;          
    uint32_t unk20;          
    uint32_t unk24;          
};

struct Owner_1421ac580
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    void* unk20;             
    uint64_t unk28;          
    Node_1421ac580* unk30;   
};

struct FreeList_1421ac580
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* node);
};

extern FreeList_1421ac580* DAT_146577eb0;

void FUN_1421ac580(Owner_1421ac580* owner, Node_1421ac580* node)
{
    Node_1421ac580* old = node->unk00;
    if (old != 0)
    {
        if ((node->flags & 0x40000000) == 0)
        {
            if (node->unk20 < 0x10)
            {
                old->unk00 = owner->unk30;
                owner->unk30 = old;
            }
            else
            {
                FreeList_1421ac580* freeList = DAT_146577eb0;
                freeList->unk60(old);
            }
        }
        node->unk00 = 0;
    }

    node->unk10 = owner->unk20;
    owner->unk20 = node;
}
}   // namespace f4m_1421ac580

// @f4 0x1421ac610
namespace f4m_1421ac610 {
// unsigned long Scaleform::GFx::ASConstString::GetCharAt(unsigned int index) const
// src: PC_PDB_2019 0x1421ac610
namespace Scaleform {
namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }
namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    char pad[0x14];
    unsigned int HashFlags;
    enum { Flag_IsAsciiString = 0x8000000 };
    bool IsAscii() const { return (HashFlags & Flag_IsAsciiString) != 0; }
};

class ASConstString
{
public:
    ASStringNode* pNode;
    unsigned long GetCharAt(unsigned int index) const;
};

// src: PC_PDB_2019 0x1421ac610
unsigned long ASConstString::GetCharAt(unsigned int index) const
{
    ASStringNode* node = pNode;
    if (node->HashFlags & ASStringNode::Flag_IsAsciiString)
        return node->pData[index];
    const char* buf = node->pData;
    unsigned long c;
    do
    {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
    } while ((int)--index >= 0);
    return c;
}

}}
}   // namespace f4m_1421ac610

// @f4 0x1421ac650
namespace f4m_1421ac650 {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer) throw();
}
namespace GFx {

struct ASStringNode
{
    const char* pData;          // 0x00
    char pad08[0x18];
    uint32_t Size;              // 0x20
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;
};

class ASConstString : public ASStringNodeHolder
{
public:
    // src: PC_PDB_2019 0x1421ac650
    unsigned long GetFirstCharAt(uint64_t index, const char** offset) const;
};

unsigned long ASConstString::GetFirstCharAt(uint64_t index, const char** offset) const
{
    const char* buf = pNode->pData;
    const char* end = buf + pNode->Size;
    unsigned long c = 0;
    int64_t i = (int64_t)index;
    do
    {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
        i--;
        if (buf >= end)
            return c;
    } while (i >= 0);
    *offset = buf;
    return c;
}

}
}
}   // namespace f4m_1421ac650

// @f4 0x1421ac6b0
namespace f4m_1421ac6b0 {
extern uint64_t FUN_14211e120(uint64_t, uint64_t);

uint64_t FUN_1421ac6b0(int64_t *argument1)
{
  uint32_t value1;
  uint64_t *value2;
  uint64_t value3;

  value2 = (uint64_t *)*argument1;
  value1 = *(uint32_t *)(value2 + 4);
  if ((*(uint32_t *)((int64_t)value2 + 0x1c) & 0x8000000) != 0) {
    return (uint64_t)value1;
  }
  value3 = FUN_14211e120((uint64_t)(*value2), (uint64_t)((uint64_t)value1));
  if ((uint32_t)value3 == value1) {
    *(uint32_t *)(*argument1 + 0x1c) = *(uint32_t *)(*argument1 + 0x1c) | 0x8000000;
  }
  return value3;
}
}   // namespace f4m_1421ac6b0

// @f4 0x1421ac700
namespace f4m_1421ac700 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(char const ** chars);
}
namespace GFx {

class ASConstString
{
public:
    unsigned long FUN_1421ac700(char const ** chars) const;

    unsigned char unknown000[0x8];
};

struct FlagHolder
{
    unsigned char unknown000[0x1c];
    uint32_t flags;
};

}

unsigned long GFx::ASConstString::FUN_1421ac700(char const ** chars) const
{
    FlagHolder* holder = (FlagHolder*)*(void**)this;
    if (holder->flags & 0x8000000)
    {
        char const* current = *chars;
        unsigned long result = (signed char)*current;
        *chars = current + 1;
        return result;
    }
    unsigned long result = UTF8Util::DecodeNextChar_Advance0(chars);
    if (result == 0)
        --*chars;
    return result;
}

}
}   // namespace f4m_1421ac700

// @f4 0x1421ac750
namespace f4m_1421ac750 {
// addr: 0x1421ac750
// src: public symbol map name at this address

extern "C" unsigned __int64 FUN_142124630(void const* data, unsigned __int64 length, unsigned __int64 init);

unsigned __int64 FUN_1421ac750(char const* data, unsigned __int64 length)
{
    return FUN_142124630(data, length, 0x1505u) & 0xFFFFFFu;
}
}   // namespace f4m_1421ac750

// @f4 0x1421ac770
namespace f4m_1421ac770 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t RefCount;                   // 0x18
    void ReleaseNode() throw();
    void ResolveLowercase_Impl() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        if (--pNode->RefCount == 0)
            pNode->ReleaseNode();
    }

    ASStringNode* pNode;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;                // 0x00

    void Assign(const ASString& str) throw()
    {
        pNode = str.pNode;
        ++pNode->RefCount;
    }
};

class ASStringManager
{
public:
    void InitBuiltinArray(ASStringNodeHolder* nodes, const char** strings, unsigned int count);
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long flags) throw();
};

// src: PC_PDB_2019 0x1421ac770
void ASStringManager::InitBuiltinArray(ASStringNodeHolder* nodes, const char** strings, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        ASString str(CreateConstStringNode(strings[i], strlen(strings[i]), 0x80000000));
        nodes[i].Assign(str);
        nodes[i].pNode->ResolveLowercase_Impl();
    }
}

}}
}   // namespace f4m_1421ac770

// @f4 0x1421ac9b0
namespace f4m_1421ac9b0 {
struct RefCounted_1421a64f0;

struct RefCounted_1421ac9b0
{
    uint8_t unk00[0x18];
    int refCount;                
};
void FUN_1421aca00(RefCounted_1421a64f0*);

void FUN_1421ac9b0(void* unused, RefCounted_1421ac9b0** slots, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    RefCounted_1421ac9b0** current = slots;
    do
    {
        RefCounted_1421ac9b0* object = *current;
        if (--object->refCount == 0)
            FUN_1421aca00((RefCounted_1421a64f0*)object);
        *current = 0;
        ++current;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_1421ac9b0

// @f4 0x1421aca00
namespace f4m_1421aca00 {
// src: PC_PDB_2019 0x1421aca00

namespace Scaleform {
namespace GFx {

struct ASStringNode;

struct ASStringManager
{
    char pad0[0x10];           // +0x00
    char hashset[0x10];        // +0x10
    ASStringNode* pAllocList;  // +0x20
    char pad1[0x08];           // +0x28
    void* pFreeList;           // +0x30
};

struct ASStringNode
{
    const char* pData;             // +0x00
    ASStringManager* pManager;     // +0x08
    ASStringNode* pNextAlloc;      // +0x10 (union with pLower)
    unsigned long RefCount;        // +0x18
    unsigned long HashFlags;       // +0x1c
    unsigned int Size;             // +0x20

    void ReleaseNode();
};

} // namespace GFx
} // namespace Scaleform

// The hashset's RemoveAlt member. Its exact decorated name binds to 0x1421aae20.
extern "C" void FUN_1421aae20(void* hashset, void* const* node);

// Global allocator pointer at 0x146577eb0.
extern "C" void* const DAT_146577eb0;

void Scaleform::GFx::ASStringNode::ReleaseNode()
{
    // Recursive decrement of the lower-case twin, if distinct and non-null.
    ASStringNode* pLower = pNextAlloc;
    if (pLower != this && pLower != 0)
    {
        if (--pLower->RefCount == 0)
            pLower->ReleaseNode();
    }

    // Remove this node from the manager's hashset at +0x10.
    ASStringManager* mgr = pManager;
    ASStringNode* node = this;
    FUN_1421aae20(&mgr->hashset, (void* const*)&node);

    char* buf = (char*)pData;
    ASStringManager* mgr2 = pManager;
    if (buf != 0)
    {
        if ((HashFlags & 0x40000000) == 0)
        {
            if (Size < 0x10)
            {
                // Push the small buffer onto the manager's free list at +0x30.
                *(void**)buf = mgr2->pFreeList;
                mgr2->pFreeList = buf;
            }
            else
            {
                // Free the buffer through the global allocator's virtual method at +0x60.
                void* alloc = DAT_146577eb0;
                void** vtable = *(void***)alloc;
                ((void (*)(void*, void*))vtable[0x60 / 8])(alloc, buf);
            }
        }
        pData = 0;
    }

    // Unlink from the manager's allocation list at +0x20.
    pNextAlloc = mgr2->pAllocList;
    mgr2->pAllocList = this;
}
}   // namespace f4m_1421aca00

// @f4 0x1421acab0
namespace f4m_1421acab0 {
struct FreeList_1421ac580;

// The shared, reference-counted buffer behind a Scaleform string; its text starts at +0xc.
struct StringData_1421acab0
{
    uint64_t Size;
    long RefCount;
    char Data[4];
};

// A Scaleform string: a pointer to its buffer with two flag bits in the low bits.
struct String_1421acab0
{
    uintptr_t HeapTypeBits;

    StringData_1421acab0* GetData() const { return (StringData_1421acab0*)(HeapTypeBits & ~(uintptr_t)3); }
};

struct FreeListVtbl_1421acab0
{
    void* slots0[12];
    void (*unk60)(struct FreeList_1421acab0* self, void* memory);
};

struct FreeList_1421acab0
{
    FreeListVtbl_1421acab0* vtbl;
};

extern FreeList_1421ac580* DAT_146577eb0;

String_1421acab0* FUN_142122d60(String_1421acab0* self, const char* data, uint64_t size);
String_1421acab0* FUN_142125920(const String_1421acab0* self, String_1421acab0* result);
void* FUN_1421ac390(void*, const char*, uint64_t);

static inline void ReleaseStringData_1421acab0(StringData_1421acab0* data)
{
    if (_InterlockedDecrement(&data->RefCount) == 0)
    {
        (*reinterpret_cast<FreeList_1421acab0**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<FreeList_1421acab0**>(&DAT_146577eb0)), data);
    }
}

namespace Scaleform
{
namespace GFx
{
class ASStringManager_1421acab0;

struct Object_1421acab0
{
    const char* pData;
    ASStringManager_1421acab0* pManager;
    Object_1421acab0* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ResolveLowercase_Impl();
};

class ASStringManager_1421acab0
{
public:
    uint8_t pad00[0x40];
    Object_1421acab0 EmptyStringNode;
};

// src: PC_PDB_2019 0x1421acab0
void Object_1421acab0::ResolveLowercase_Impl()
{
    String_1421acab0 str;
    {
        String_1421acab0 source;
        FUN_142125920(FUN_142122d60(&source, pData, Size), &str);
        ReleaseStringData_1421acab0(source.GetData());
    }
    StringData_1421acab0* data = str.GetData();
    Object_1421acab0* lower = (Object_1421acab0*)FUN_1421ac390(pManager, data->Data, data->Size & 0x7fffffffffffffffULL);
    if (lower != &pManager->EmptyStringNode)
    {
        pLower = lower;
        if (lower != this)
        {
            lower->RefCount++;
        }
    }
    ReleaseStringData_1421acab0(str.GetData());
}
}
}
}   // namespace f4m_1421acab0

// @f4 0x1421acb90
namespace f4m_1421acb90 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);
void FUN_142123970(void* string, const char* text);

extern const char DAT_142c4bb83;

struct Holder_1421acb90
{
    char unk00[0x90];
    void* object;              
    char text[0x08];           
};

void FUN_1421acb90(Holder_1421acb90* holder, void* object, const char* text)
{
    if (object != 0)
        FUN_14210ebf0(object);

    if (holder->object != 0)
        FUN_14210ec90(holder->object);

    const char* source = text != 0 ? text : &DAT_142c4bb83;
    holder->object = object;
    FUN_142123970(holder->text, source);
}
}   // namespace f4m_1421acb90

// @f4 0x1421acc00
namespace f4m_1421acc00 {
namespace Scaleform
{
	namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }

	namespace GFx
	{
		struct ASStringNode;

		class ASStringManager
		{
		public:
			ASStringNode* CreateStringNode(const char* pstr, size_t length);
			ASStringNode* GetEmptyStringNode() { return reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(this) + 0x40); }
		};

		struct ASStringNode
		{
			const char* pData;          // 00
			ASStringManager* pManager;  // 08
		};

		class ASConstString
		{
		public:
			ASStringNode* SubstringNode(int start, int end) const;
			ASStringNode* pNode;
		};

		// src: PC_PDB_2019 0x1421acc00
		ASStringNode* ASConstString::SubstringNode(int start, int end) const
		{
			if (start == end)
				return pNode->pManager->GetEmptyStringNode();

			const char* p = pNode->pData;
			const char* pstart = p;
			const char* pend = p;
			int i = 0;
			unsigned long c;
			for (;;) {
				if (i == start)
					pstart = p;
				c = UTF8Util::DecodeNextChar_Advance0(&p);
				if (c == 0)
					p--;
				i++;
				if (i == end) {
					pend = p;
					break;
				}
				if (c == 0) {
					if (i < end)
						pend = p;
					break;
				}
			}
			if (pend < pstart)
				pend = pstart;
			ASStringManager* pmgr = pNode->pManager;
			return pmgr->CreateStringNode(pstart, static_cast<int>(pend - pstart));
		}
	}
}
}   // namespace f4m_1421acc00

// @f4 0x1421accc0
namespace f4m_1421accc0 {
// addr: 0x1421accc0
// src: reasoned from game routine layout

struct DataHolder_1421accc0
{
    void* unk00;
    void* unk08;
    void* unk10;

    void FUN_1421acab0();
};

struct Wrapper_1421accc0
{
    DataHolder_1421accc0* data;
};

void* FUN_1421accc0(Wrapper_1421accc0* wrapper)
{
    DataHolder_1421accc0* data = wrapper->data;
    if (data->unk10 == 0)
        data->FUN_1421acab0();

    data = wrapper->data;
    if (data->unk10 != 0)
        return data->unk10;

    return (uint8_t*)data->unk08 + 0x40;
}
}   // namespace f4m_1421accc0

// @f4 0x1421acdb0
namespace f4m_1421acdb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421acdb0
extern "C" int strncmp(const char* a, const char* b, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrncmp(const char* ws1, const char* ws2, UPInt size)
{
    return strncmp(ws1, ws2, size);
}
}
namespace Scaleform {
class String
{
};
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    StringDataPtr GetTruncateWhitespace() const;
    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
            (other.pStr == pStr ||
            (pStr && other.pStr && SFstrncmp(pStr, other.pStr, Size) == 0)));
    }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    ASStringManager*   GetManager() const
    {
        return pManager;
    }
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    ASStringNode*   TruncateWhitespaceNode() const;
};
template<class C>
class ASStringNodeHashFunc
{
};
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
public:
    ASStringNode*  CreateStringNode(const char* pstr, UPInt length);
};
}}
namespace Scaleform { namespace GFx {
ASStringNode* ASConstString::TruncateWhitespaceNode() const
{
    const StringDataPtr s(ToCStr(), GetSize());
    StringDataPtr ts = s.GetTruncateWhitespace();
    if (ts == s)
        return GetNode();
    return GetManager()->CreateStringNode(ts.ToCStr(), ts.GetSize());
}
}}
}   // namespace f4m_1421acdb0

// @f4 0x1421ace40
namespace f4m_1421ace40 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x1c];
    uint32_t HashFlags;
};
template <class C>
class ASStringNodeHashFunc {
public:
    __forceinline uint64_t operator()(const C& data) const {
        return data->HashFlags;
    }
};
}

typedef GFx::ASStringNode* ValT;
typedef GFx::ASStringNodeHashFunc<ValT> HashT;
typedef HashsetEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 0x144>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ace40
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 0x144;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ace40

// @f4 0x1421acf90
namespace f4m_1421acf90 {
// src: PC_PDB_2019 0x1421acf90
namespace Scaleform { namespace GFx {

class KeyboardState
{
public:
    class KeyQueue
    {
    public:
        struct KeyRecord
        {
            unsigned int  KeyCode;
            unsigned int  CharCode;
            unsigned int  Modifiers;
            unsigned char Flags;
            bool          Down;
            unsigned short Sequence;
        };

        enum { QueueSize = 100 };

        KeyRecord    Buffer[QueueSize];
        unsigned int PutIdx;
        unsigned int GetIdx;
        unsigned int Count;

        KeyQueue();
    };
};

KeyboardState::KeyQueue::KeyQueue()
{
    KeyRecord *p = Buffer;
    for (int i = QueueSize - 1; i >= 0; i--)
        (p++)->Down = false;

    PutIdx = GetIdx = 0;
    Count = 0;

    memset(Buffer, 0, sizeof(Buffer));
}

}}
}   // namespace f4m_1421acf90

// @f4 0x1421acff0
namespace f4m_1421acff0 {
extern void* DAT_142ec3dc0;

namespace Scaleform {

class RefCountImplCore {
public:
	RefCountImplCore() : RefCount(1) {}
	virtual ~RefCountImplCore();
	volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
	RefCountImpl() { *reinterpret_cast<void**>(this) = &DAT_142ec3dc0; }
};

template <class C, int Stat>
class __declspec(novtable) RefCountBase : public RefCountImpl {
public:
	RefCountBase() {}
};

namespace GFx {

class KeyModifiers {
public:
	unsigned char States;
	KeyModifiers() : States(0) {}
};

class __declspec(novtable) KeyboardState : public RefCountBase<KeyboardState, 2> {
public:
	class IListener;
	struct KeyRecord {
		unsigned int wcharCode;
		unsigned int code;
		unsigned int event;
		unsigned char ascii;
		KeyModifiers specialKeysState;
		unsigned char keyboardIndex;
	};
	class KeyQueue {
	public:
		enum { KeyQueueSize = 100 };
		KeyRecord Buffer[KeyQueueSize];
		unsigned PutIdx;
		unsigned GetIdx;
		unsigned Count;
		KeyQueue() { ResetState(); }
		void ResetState() { PutIdx = 0; GetIdx = 0; Count = 0; memset(Buffer, 0, sizeof(Buffer)); }
	};

	KeyboardState();
	void ResetState() { memset(Keymap, 0, sizeof(Keymap)); memset(Toggled, 0, sizeof(Toggled)); }

	IListener* pListener;
	KeyQueue KeyQueue;
	unsigned char KeyboardIndex;
	unsigned char Keymap[29];
	bool Toggled[3];
};

// src: PC_PDB_2019 0x1421acff0
KeyboardState::KeyboardState()
{
	pListener = 0;
	KeyboardIndex = 0;
	ResetState();
}

}
}
}   // namespace f4m_1421acff0
