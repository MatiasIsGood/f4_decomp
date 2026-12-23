// src/f4staging/f4blk_140720000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>

// @f4 0x140722c00
namespace f4m_140722c00 {
struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06bc0(unsigned*);};
class TESTopic:public TESForm{};TESForm* FUN_140152c90(unsigned);
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Part_FUN_1407264f0{char data[32];Part_FUN_1407264f0();void FUN_140728860(Buffer*);static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}};
struct Object{void* p0;unsigned f8,fc;TESTopic* topic;Part_FUN_1407264f0* part;unsigned char f20,f21,f22,f23;unsigned f24;unsigned char f28;unsigned f2c;void FUN_140722c00(Buffer*);};
void Object::FUN_140722c00(Buffer* b){b->FUN_140d06e20(&f8,4,4);b->FUN_140d06e20(&f20,1,1);b->FUN_140d06e20(&f21,1,1);b->FUN_140d06e20(&f22,1,1);b->FUN_140d06e20(&f24,4,4);b->FUN_140d06e20(&f28,1,1);b->FUN_140d06e20(&f2c,4,4);unsigned id=0;b->FUN_140d06bc0(&id);topic=dynamic_cast<TESTopic*>(FUN_140152c90(id));bool present=false;b->FUN_140d06e20(&present,1,1);if(present){part=new Part_FUN_1407264f0;part->FUN_140728860(b);}}
}   // namespace f4m_140722c00

// @f4 0x140722e10
namespace f4m_140722e10 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESEatPackageData)
class TESEatPackageData : public TESPackageData {
public:
    virtual ~TESEatPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESEatPackageData vtable, then the TESPackageData base's)
TESEatPackageData::~TESEatPackageData()
{
    delete owned;
}
}   // namespace f4m_140722e10
