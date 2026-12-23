// src/f4staging/f4blk_1413e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1413e1820
namespace f4m_1413e1820 {
// Calls a native function that returns an object, and packs the object into the script result.

class ObjectTypeInfoPtr;

namespace BSScript
{
    // Reference-counted type information for a script object class.
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kObject = 1
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
    };
}

// Holds a reference to a BSScript::ObjectTypeInfo.
class ObjectTypeInfoPtr
{
public:
    ObjectTypeInfoPtr() : object(0) {}
    ~ObjectTypeInfoPtr()
    {
        BSScript::ObjectTypeInfo* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    BSScript::ObjectTypeInfo* object;
};

// The type of a script object of the given class (or an array of them).
BSScript::TypeInfo FUN_1426fcb40(const ObjectTypeInfoPtr& objectType, bool isArray);



namespace BSScript
{
    class Variable;
}

void FUN_1426f0960(BSScript::Variable* var);

// A reference-counted object; the class is not identified yet.
class Unknown1413e1820Object;

void FUN_1426ed160(Unknown1413e1820Object* object);
int FUN_1426ed210(Unknown1413e1820Object* object);
void FUN_1426ebfa0(Unknown1413e1820Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413e1820Object.
class Unknown1413e1820Ref {
public:
    ~Unknown1413e1820Ref()
    {
        Unknown1413e1820Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413e1820Object* object;
};

void FUN_1426ef120(BSScript::Variable* var, const Unknown1413e1820Ref& value);

namespace BSScript
{
    class Variable
    {
    public:
        explicit Variable(const TypeInfo& valueType) : type(valueType), value(0) {}
        ~Variable() { FUN_1426f0960(this); }

        void Swap(Variable& other)
        {
            TypeInfo oldType = type;
            type = other.type;
            other.type = oldType;
            uint64_t oldValue = value;
            value = other.value;
            other.value = oldValue;
        }

        TypeInfo type;
        uint64_t value;
    };
}

class VirtualMachine_1413e1820
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name, ObjectTypeInfoPtr& objectType) = 0;
};

extern BSFixedString DAT_145ade770;

class Unknown1413e1820Self;
class Unknown1413e1820Arg;
Unknown1413e1820Object** FUN_1426ef0f0(Unknown1413e1820Self* self);

typedef Unknown1413e1820Ref (*Unknown1413e1820Function)(VirtualMachine_1413e1820* vm, uint32_t stackID, Unknown1413e1820Object* object, Unknown1413e1820Arg* argument);

// The script type of the objects this function returns.
inline BSScript::TypeInfo GetReturnType(VirtualMachine_1413e1820* vm)
{
    ObjectTypeInfoPtr objectType;
    return vm->GetScriptObjectType(DAT_145ade770, objectType) ? FUN_1426fcb40(objectType, false) : BSScript::TypeInfo(BSScript::TypeInfo::kObject);
}

// A script variable holding an object, typed with the object's script class.
inline BSScript::Variable MakeObjectVariable(const Unknown1413e1820Ref& value, VirtualMachine_1413e1820* vm)
{
    BSScript::Variable packed(GetReturnType(vm));
    FUN_1426ef120(&packed, value);
    return packed;
}

bool FUN_1413e1820(Unknown1413e1820Self* self, Unknown1413e1820Function function, Unknown1413e1820Arg* argument, VirtualMachine_1413e1820* vm, uint32_t stackID, BSScript::Variable* result)
{
    Unknown1413e1820Object* object = *FUN_1426ef0f0(self);
    if (object) {
        MakeObjectVariable(function(vm, stackID, object, argument), vm).Swap(*result);
        return true;
    }
    return false;
}
}   // namespace f4m_1413e1820
