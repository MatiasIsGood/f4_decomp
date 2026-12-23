#include "f4_common.h"

class AS3Value_14223d290
{
public:
    AS3Value_14223d290() throw() : flags(0), bonus(0) {}
    ~AS3Value_14223d290() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            FUN_1420c6b30();
        else
            FUN_1420c6890();
    }

    void FUN_1420c6890() throw();   // ReleaseInternal
    void FUN_1420c6b30() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char DAT_142f0d050;   // target type info for the conversion

void FUN_1420852c0(void* vm, void* type, AS3Value_14223d290* result, const AS3Value_14223d290* source) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
namespace Instances { namespace fl_filters { class BitmapFilter; } }
typedef ::AS3Value_14223d290 Value;

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d290
template <>
void Convert<Instances::fl_filters::BitmapFilter*, Value>(VM& vm, Instances::fl_filters::BitmapFilter*& to, const Value& from)
{
    Value r;
    FUN_1420852c0(&vm, &DAT_142f0d050, &r, &from);
    to = (Instances::fl_filters::BitmapFilter*)r.object;
}

} } }
