// src/f4staging/f4blk_142790000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x14279c460
namespace f4m_14279c460 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        // The declared order of one struct's members (as written in the compiled script's debug info).
        struct StructOrderInfo
        {
            BSFixedString sObjectName;   // 0x00
            BSFixedString sStructName;   // 0x08
        };

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::DebugInfo, 0x68 bytes)
        struct DebugInfo
        {
            char cDebugInfo[0x50];
            BSTArray<StructOrderInfo*> StructOrder;   // 0x50
        };

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::Object, 0x240 bytes)
        struct Object
        {
            BSFixedString sSourceFilename;   // 0x00
            __int64 CompilationTime;         // 0x08
            BSFixedString sUsername;         // 0x10
            BSFixedString sComputerName;     // 0x18
            bool bHasDebugInfo;              // 0x20
            DebugInfo ObjDebugInfo;          // 0x28
            char cObjectData[0xc0 - 0x28 - sizeof(DebugInfo)];
            BSFixedString sName;             // 0xc0
        };
    }

    namespace
    {
        // Finds the order info of a struct declared in an object.
        struct FindStructOrderFunctor
        {
            BSContainer::ForEachResult operator()(UnlinkedTypes::StructOrderInfo* apInfo)
            {
                if (apInfo->sObjectName.pData == rsObjectName.pData && apInfo->sStructName.pData == rsStructName.pData)
                {
                    rpFound = apInfo;
                    return BSContainer::Stop;
                }
                return BSContainer::Continue;
            }

            const BSFixedString& rsObjectName;
            const BSFixedString& rsStructName;
            UnlinkedTypes::StructOrderInfo*& rpFound;
        };

        // Returns the member order of a struct of the class, if the class was compiled with debug info.
        // src: PC_PDB_2019 0x14279c460
        const UnlinkedTypes::StructOrderInfo* GetStructOrderInfo(const UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& arsName)
        {
            UnlinkedTypes::StructOrderInfo* pFound = 0;
            if (aUnlinkedClass.bHasDebugInfo)
            {
                FindStructOrderFunctor kFind = { aUnlinkedClass.sName, arsName, pFound };
                aUnlinkedClass.ObjDebugInfo.StructOrder.ForEach(kFind);
            }
            return pFound;
        }
    }
}
}   // namespace f4m_14279c460

// @f4 0x14279c4d0
namespace f4m_14279c4d0 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_14279c4d0(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_14279c4d0

// @f4 0x14279c4f0
namespace f4m_14279c4f0 {
struct Key_14279c4f0 {
    uint64_t a;  // 00
    uint64_t b;  // 08
};
struct Owner_14279c4f0 {
    char pad00[0xc0];
    uint64_t a;  // C0
};
struct Context_14279c4f0 {
    Owner_14279c4f0* owner;    // 00
    uint64_t* b;               // 08
    Key_14279c4f0** found;     // 10
};

// Records the key when both parts match; true while nothing has been found.
bool FUN_14279c4f0(Context_14279c4f0* context, Key_14279c4f0* key)
{
    if (key->a == context->owner->a && key->b == *context->b) {
        *context->found = key;
    }
    return *context->found == 0;
}
}   // namespace f4m_14279c4f0

// @f4 0x14279c530
namespace f4m_14279c530 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14279c530(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14279c530

// @f4 0x14279c550
namespace f4m_14279c550 {
extern "C" void* FUN_141b41fe0(void* value);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The message fragments and the format string.
// src: string literals in the executable
extern "C" char DAT_142dc9d20[];  // "struct"
extern "C" char DAT_142dc6658[];  // "object"
extern "C" char DAT_143082910[];  // the format

// The engine's interned string; its text assignment lives in the shared map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    BSFixedString& operator=(const char* text);
};

// The object being linked.
// src: reasoned name
struct LinkTarget {
    char* text;    // +0x00
    void* value;   // +0x08
};

// Formats the missing-loader error into the output string.
// src: reasoned name
void ReportLinkError(LinkTarget* self, BSFixedString* output)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, DAT_143082910,
                     *self->text != 0 ? DAT_142dc9d20 : DAT_142dc6658,
                     FUN_141b41fe0(self->value));
    *output = buffer;
}
}   // namespace f4m_14279c550

// @f4 0x14279c5f0
namespace f4m_14279c5f0 {
struct Target_14279c5f0 {
    char pad00[0x224];
    bool flag;  // 224
};
struct Context_14279c5f0 {
    void* a;                   // 00
    void* b;                   // 08
    Target_14279c5f0* target;  // 10
};
bool FUN_14279adf0(void* a, void* b, void* item, Target_14279c5f0* target);

// Clears the target's flag when FUN_14279adf0 fails for the item; always continues (1).
uint32_t FUN_14279c5f0(Context_14279c5f0* context, void* item)
{
    if (!FUN_14279adf0(context->a, context->b, item, context->target)) {
        context->target->flag = false;
    }
    return 1;
}
}   // namespace f4m_14279c5f0

// @f4 0x14279c650
namespace f4m_14279c650 {
extern char DAT_143082940[];
struct Context_14279c650 {
    void* name;   // 00
    void* other;  // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void FUN_14279c650(Context_14279c650* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082940, FUN_141b41fe0(context->name), FUN_141b41fe0(context->other));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279c650

// @f4 0x14279c6f0
namespace f4m_14279c6f0 {
extern char DAT_1430829b0[];
struct Context_14279c6f0 {
    void* name;   // 00
    void* other;  // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x1430829b0) for the context's two names.
void FUN_14279c6f0(Context_14279c6f0* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_1430829b0, FUN_141b41fe0(context->name), FUN_141b41fe0(context->other));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279c6f0

// @f4 0x14279cb20
namespace f4m_14279cb20 {
const char* FUN_141b41fe0(void*);

int FUN_14279cb20(void*, void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_14279cb20

// @f4 0x14279cb60
namespace f4m_14279cb60 {
const char* FUN_141b41fe0(void*);

int FUN_14279cb60(void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_14279cb60

// @f4 0x14279cbd0
namespace f4m_14279cbd0 {
extern uint8_t DAT_1430829e8[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41d40(uint64_t, uint64_t);

uint64_t FUN_14279cbd0(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[1] + 0xc0));
  value2 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value3),(uint64_t)(0x400),(uint64_t)(DAT_1430829e8),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41d40((uint64_t)(argument2),(uint64_t)(value3));
  return argument2;
}
}   // namespace f4m_14279cbd0

// @f4 0x14279cc70
namespace f4m_14279cc70 {
extern char DAT_143082a00[];
struct Owner_14279cc70 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279cc70 {
    void* name;            // 00
    Owner_14279cc70* owner;       // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void FUN_14279cc70(Context_14279cc70* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082a00, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279cc70
