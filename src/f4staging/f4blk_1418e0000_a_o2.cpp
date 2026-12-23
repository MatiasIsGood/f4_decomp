// src/f4staging/f4blk_1418e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418ea000
namespace f4m_1418ea000 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*, void*, int, void*, int);
};


void* FUN_1418ea000(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf1(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, 0);
    return apArg2;
}
}   // namespace f4m_1418ea000

// @f4 0x1418ea050
namespace f4m_1418ea050 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, void*, void*, void*, int, void*);
};


void* FUN_1418ea050(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf3(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea050

// @f4 0x1418ea0a0
namespace f4m_1418ea0a0 {
// src: PC_PDB_2019 0x1418ea0a0
// hkDebugDisplayProcess::setGeometryPickable: pass the request on to the display
// handler the process wraps.

class hkBool
{
public:
	char m_bool;
};

struct hkResult
{
	int m_enum;
};

class hkDebugDisplayHandler;

// Stand-in for the bases of hkDebugDisplayProcess that come before the display
// handler interface. The process keeps the wrapped display handler just in
// front of that interface.
class hkReferencedObject
{
public:
	virtual void func00(int unused);
	int m_referenceCount;
	int unk0c;
};

class hkProcess
{
public:
	virtual void func00(int unused);
	int unk08;
	int unk0c;
	int unk10;
	int unk14;
	int unk18;
	int unk1c;
	hkDebugDisplayHandler* m_displayHandler;
	int unk28;
	int unk2c;
};

class hkDebugDisplayHandler
{
public:
	virtual hkResult func00(int unused);
	virtual hkResult func01(int unused);
	virtual hkResult func02(int unused);
	virtual hkResult func03(int unused);
	virtual hkResult setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
};

hkResult hkDebugDisplayHandler::setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag)
{
	// The wrapped display handler sits 0x10 bytes before this interface in the process.
	hkDebugDisplayProcess* process = (hkDebugDisplayProcess*)((char*)this - 0x40);
	return process->m_displayHandler->setGeometryPickable(isPickable, id, tag);
}
}   // namespace f4m_1418ea0a0

// @f4 0x1418ea0d0
namespace f4m_1418ea0d0 {
struct hkResult
{
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag);
};

class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x18];
    hkDebugDisplayHandler* m_displayHandler;    // 0x20 within hkProcess
    char pad28[8];
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    // src: PC_PDB_2019 0x1418ea0d0
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag);
};

hkResult hkDebugDisplayProcess::setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag)
{
    return m_displayHandler->setGeometryVisibility(geometryIndex, isVisible, id, tag);
}
}   // namespace f4m_1418ea0d0

// @f4 0x1418ea110
namespace f4m_1418ea110 {
struct Target
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra) = 0;
};

class hkDebugDisplayProcess
{
public:
    virtual unsigned __int64 setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra);
};

// src: PC_PDB_2019 0x1418ea110
unsigned __int64 hkDebugDisplayProcess::setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra)
{
    Target* target = *(Target**)((char*)this - 0x10);
    target->setGeometryTransparency(alphaBits, id, tag, extra);
    return alphaBits;
}
}   // namespace f4m_1418ea110

// @f4 0x1418ea140
namespace f4m_1418ea140 {
struct Result_1418ea140
{
    int m_enum;
    Result_1418ea140() {}
};

struct Handler_1418ea140
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual Result_1418ea140 unk38(float alpha, uint64_t id, int tag);
};

struct Process_1418ea140
{
    Handler_1418ea140* m0; // +0x0
};

struct Object_1418ea140
{
    virtual Result_1418ea140 FUN_1418ea140(float alpha, uint64_t id, int tag);
};

Result_1418ea140 Object_1418ea140::FUN_1418ea140(float alpha, uint64_t id, int tag)
{
    return ((Process_1418ea140*)((uint8_t*)this - 0x10))->m0->unk38(alpha, id, tag);
}
}   // namespace f4m_1418ea140

// @f4 0x1418ea170
namespace f4m_1418ea170 {
// src: PC_PDB_2019 0x1418ea170
// Forwards a geometry update to the wrapped display handler.

struct hkResult
{
    int m_enum;
};

struct hkMatrix4f;

struct DisplayHandler
{
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void* updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag, int a5) = 0;
};

struct HandlerHolder
{
    DisplayHandler* m_handler;
    long long unk08;
};

void* FUN_1418ea170(char* self, hkMatrix4f const& transform, unsigned __int64 id, int tag, int a5)
{
    HandlerHolder* holder = (HandlerHolder*)(self - 0x10);
    holder->m_handler->updateGeometry(transform, id, tag, a5);
    return (void*)&transform;
}
}   // namespace f4m_1418ea170

// @f4 0x1418ea1a0
namespace f4m_1418ea1a0 {
struct VObj {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void f4() {}
    virtual void f5() {}
    virtual void f6() {}
    virtual void f7() {}
    virtual void f8(void* a, __int64 b, int c, int d) {}
};

// src: PC_PDB_2019 0x1418ea1a0
void* FUN_1418ea1a0(char* p, void* a2, __int64 a3, int a4, int a5) {
    VObj* obj = *reinterpret_cast<VObj**>(p - 0x10);
    obj->f8(a2, a3, a4, a5);
    return a2;
}
}   // namespace f4m_1418ea1a0

// @f4 0x1418ea1d0
namespace f4m_1418ea1d0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11(void*, void*, void*, void*, int, void*, int);
};


void* FUN_1418ea1d0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7, int apArg8)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf11(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    return apArg2;
}
}   // namespace f4m_1418ea1d0

// @f4 0x1418ea220
namespace f4m_1418ea220 {
// src: PC_PDB_2019 0x1418ea220

extern int DAT_145b07bd0;

struct hkDebugDisplayTarget
{
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, int context, unsigned __int64 shapeIdHint);
};

// The part of hkDebugDisplayProcess that holds the display pointer, just before the handler base.
struct hkDebugDisplayProcessCore
{
	hkDebugDisplayTarget* m_display;
	int m_unk08;
	int m_unk0c;
};

struct hkDebugDisplayHandler
{
	virtual void handler00();
	virtual void handler01();
	virtual void handler02();
	virtual void handler03();
	virtual void handler04();
	virtual void handler05();
	virtual void handler06();
	virtual void handler07();
	virtual void handler08();
	virtual void handler09();
	virtual void handler10();
	virtual void handler11();
	virtual void handler12();
	virtual void handler13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

class hkDebugDisplayProcess : public hkDebugDisplayHandler
{
public:
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

unsigned __int64 hkDebugDisplayProcess::removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData)
{
	hkDebugDisplayProcessCore* owner = (hkDebugDisplayProcessCore*)((char*)this - 0x10);
	owner->m_display->removeGeometry(id, tag, DAT_145b07bd0, shapeData);
	return id;
}
}   // namespace f4m_1418ea220

// @f4 0x1418ea260
namespace f4m_1418ea260 {
struct hkResult
{
    int m_enum;
};

struct hkVector4f
{
    float x, y, z, w;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
};

class hkProcess
{
public:
    virtual void p0();
    char pad08[0x20 - 8];
    hkDebugDisplayHandler* m_displayHandler;    // 0x30 in the object
    void* m_pad28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
};

// src: PC_PDB_2019 0x1418ea260
hkResult hkDebugDisplayProcess::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name)
{
    return m_displayHandler->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
}
}   // namespace f4m_1418ea260

// @f4 0x1418ea2d0
namespace f4m_1418ea2d0 {
// src: PC_PDB_2019 0x1418ea2d0
struct hkVector4f { float x, y, z, w; };
struct hkResult { int m_enum; };
struct Target {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual hkResult* displayPoint(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* FUN_1418ea2d0(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    Target* t = *(Target**)(thiz - 0x10);
    t->displayPoint(ret, position, color, id, tag);
    return ret;
}
}   // namespace f4m_1418ea2d0

// @f4 0x1418ea310
namespace f4m_1418ea310 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkVector4f;

class hkDebugDisplayHandler
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkProcess
{
public:
    virtual ~hkProcess();
    bool m_selectable;
    void* m_inStream;
    void* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_processHandler;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea310
hkResult hkDebugDisplayProcess::displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayLine(start, end, color, id, tag);
}
}   // namespace f4m_1418ea310

// @f4 0x1418ea360
namespace f4m_1418ea360 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18(void*, void*, void*, void*, int, int, int);
};


void* FUN_1418ea360(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf18(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    return apArg2;
}
}   // namespace f4m_1418ea360

// @f4 0x1418ea3b0
namespace f4m_1418ea3b0 {
// src: PC_PDB_2019 0x1418ea3b0
struct hkVector4f { float x, y, z, w; };
struct hkResult { int m_enum; };
struct Target {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); 
    virtual hkResult* displayPoint2d(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* FUN_1418ea3b0(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    Target* t = *(Target**)(thiz - 0x10);
    t->displayPoint2d(ret, position, color, id, tag);
    return ret;
}
}   // namespace f4m_1418ea3b0

// @f4 0x1418ea3f0
namespace f4m_1418ea3f0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22(void*, void*, void*, int, int, int);
};


void* FUN_1418ea3f0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf22(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea3f0

// @f4 0x1418ea440
namespace f4m_1418ea440 {
struct hkResult
{
    int m_enum;
};

struct hkVector4f
{
    float x, y, z, w;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual hkResult displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag);
};

class hkProcess
{
public:
    virtual void p0();
    char pad08[0x20 - 8];
    hkDebugDisplayHandler* m_displayHandler;    // 0x30 in the object
    void* m_pad28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea440
hkResult hkDebugDisplayProcess::displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayTriangle2d(a, b, c, color, id, tag);
}
}   // namespace f4m_1418ea440

// @f4 0x1418ea490
namespace f4m_1418ea490 {
struct hkResult {
    hkResult() {}
    int m_enum;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkDebugDisplayHandler {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual hkResult displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag);
};

class hkProcess {
public:
    virtual ~hkProcess();
    void* m_inStream;
    void* m_outStream;
    void* m_processContext;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_objectSerializer;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    virtual hkResult displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea490
hkResult hkDebugDisplayProcess::displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag) {
    return m_displayHandler->displayText2d(text, pos, sizeScale, color, id, tag);
}
}   // namespace f4m_1418ea490

// @f4 0x1418ea4e0
namespace f4m_1418ea4e0 {
// hkDebugDisplayProcess::displayText: forwards the text to the process's display handler.
// src: symbol map (?displayText@hkDebugDisplayProcess@@UEAA?AUhkResult@@PEBDIHH@Z)

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}

    hkResultEnum m_enum;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint32_t m_memSizeAndRefCount;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual hkResult displayText(const char* text, unsigned int color, int id, int tag);
};

class hkProcess
{
public:
    virtual ~hkProcess();

    void* m_inStream;
    void* m_outStream;
    void* m_processHandler;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_unk28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayText(const char* text, unsigned int color, int id, int tag);
};

hkResult hkDebugDisplayProcess::displayText(const char* text, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayText(text, color, id, tag);
}
}   // namespace f4m_1418ea4e0

// @f4 0x1418ea520
namespace f4m_1418ea520 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(void*, void*, void*, int, int, int);
};


void* FUN_1418ea520(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf20(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea520

// @f4 0x1418ea570
namespace f4m_1418ea570 {
// Virtual handler reached through a back-pointer stored 0x10 before this
// sub-object; the forwarded method lives at vtable byte offset 0xc8 (slot 25).
class Handler {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25(void* arg2, int arg3, int arg4, int arg5);
};

struct Holder {
    Handler* handler;   // +0x00
};

struct SubObject {
    unsigned long long opaque;
};

// src: PC_PDB_2019 0x1418ea570
void* FUN_1418ea570(SubObject* self, void* arg2, int arg3, int arg4, int arg5)
{
    Holder* holder = (Holder*)((char*)self - 0x10);
    holder->handler->v25(arg2, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_1418ea570

// @f4 0x1418ea5a0
namespace f4m_1418ea5a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28(void*, void*, void*, int, int, int);
};


// src: PC_PDB_2019 names this hkDebugDisplayProcess::displayGeometry (the overload with a transform); that member
// name is already bound to another address in the shared map, so the placeholder stays
void* FUN_1418ea5a0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf28(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea5a0

// @f4 0x1418ea5f0
namespace f4m_1418ea5f0 {
// src: PC_PDB_2019 0x1418ea5f0
struct hkVector4f { float x, y, z, w; };
struct hkResult { int m_enum; };
struct Target {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); 
    virtual hkResult* displayGeometry(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* FUN_1418ea5f0(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    Target* t = *(Target**)(thiz - 0x10);
    t->displayGeometry(ret, position, color, id, tag);
    return ret;
}
}   // namespace f4m_1418ea5f0

// @f4 0x1418ea630
namespace f4m_1418ea630 {
struct hkResult
{
    int m_enum;
};

class hkDebugDisplayHandler
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual hkResult holdImmediate();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkProcess
{
public:
    virtual ~hkProcess();

    void* unk08;
    void* m_inStream;
    void* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_processHandler;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult holdImmediate();
};

// src: PC_PDB_2019 0x1418ea630
hkResult hkDebugDisplayProcess::holdImmediate()
{
    return m_displayHandler->holdImmediate();
}
}   // namespace f4m_1418ea630

// @f4 0x1418ea660
namespace f4m_1418ea660 {
struct Object_1418ea660 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
};

struct Holder_1418ea660 {
    uint64_t unk00;
    uint64_t unk08;
    Object_1418ea660* object;
};

void* FUN_1418ea660(Holder_1418ea660* holder, void* arg)
{
    Object_1418ea660* object = *(Object_1418ea660**)((unsigned char*)holder - 0x10);
    object->unkf0();
    return arg;
}
}   // namespace f4m_1418ea660

// @f4 0x1418ea6d0
namespace f4m_1418ea6d0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418ea6d0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418ea6d0

// @f4 0x1418ea700
namespace f4m_1418ea700 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418ea700(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ea700

// @f4 0x1418ea750
namespace f4m_1418ea750 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418ea750(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_1418ea750

// @f4 0x1418ea784
namespace f4m_1418ea784 {
struct hkDebugDisplayProcessPrimaryBase_1418ea784 {
    virtual ~hkDebugDisplayProcessPrimaryBase_1418ea784();
    char pad[0x8];
};

struct hkDebugDisplayProcessSecondaryBase_1418ea784 {
    virtual ~hkDebugDisplayProcessSecondaryBase_1418ea784();
};

class hkDebugDisplayProcess : public hkDebugDisplayProcessPrimaryBase_1418ea784, public hkDebugDisplayProcessSecondaryBase_1418ea784 {
public:
    // src: RTTI 0x1418ea784
    virtual ~hkDebugDisplayProcess();
};


template <class T>
void InstantiateVtable_1418ea784() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1418ea784<hkDebugDisplayProcess>();
}   // namespace f4m_1418ea784

// @f4 0x1418ea790
namespace f4m_1418ea790 {
// src: PC_PDB_2019 0x1418ea790
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
    virtual void getConsumableCommands(unsigned char*& commands, int& numCommands);

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// src: RTTI hkDebugDisplayProcess
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayProcess();
    void operator delete(void* object, size_t size);
};

// src: RTTI hkDebugDisplayProcess, deleting destructor for the display handler base
hkDebugDisplayProcess::~hkDebugDisplayProcess()
{
}
}   // namespace f4m_1418ea790

// @f4 0x1418ea7a0
namespace f4m_1418ea7a0 {
void FUN_140003110(void *object);

extern void *DAT_142dd3f18;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1418ea7a0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dd3f18;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1418ea7a0

// @f4 0x1418ea7d0
namespace f4m_1418ea7d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418e9f10(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418ea7d0(hkObj* self, uint32_t flags) {
    FUN_1418e9f10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ea7d0

// @f4 0x1418ea830
namespace f4m_1418ea830 {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;
extern void* DAT_142dd4048[];

struct MemoryAllocator_1400663b0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter_1400663b0
{
    uint8_t unk00[0x58];
    MemoryAllocator_1400663b0* heap;
};

struct BaseObject_1400663b0
{
    void* vftable;
};

BaseObject_1400663b0* FUN_1418ea830(BaseObject_1400663b0* object, uint32_t flags)
{
    object->vftable = DAT_142dd4048;

    if (flags & 1)
    {
        MemoryRouter_1400663b0* router = (MemoryRouter_1400663b0*)TlsGetValue(DAT_145b02960);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace f4m_1418ea830

// @f4 0x1418ea870
namespace f4m_1418ea870 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1418ea870(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1418ea870

// @f4 0x1418ea880
namespace f4m_1418ea880 {
struct Obj_1418ea880
{
    void FUN_1418ea880();
};

void Obj_1418ea880::FUN_1418ea880()
{
}
}   // namespace f4m_1418ea880

// @f4 0x1418ea890
namespace f4m_1418ea890 {
struct Obj_1418ea890
{
    void FUN_1418ea890();
};

void Obj_1418ea890::FUN_1418ea890()
{
}
}   // namespace f4m_1418ea890

// @f4 0x1418ea8a0
namespace f4m_1418ea8a0 {
struct Obj_1418ea8a0
{
    void FUN_1418ea8a0();
};

void Obj_1418ea8a0::FUN_1418ea8a0()
{
}
}   // namespace f4m_1418ea8a0

// @f4 0x1418ea8b0
namespace f4m_1418ea8b0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1418ea8b0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1418ea8b0

// @f4 0x1418ea8c0
namespace f4m_1418ea8c0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1418ea8c0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1418ea8c0

// @f4 0x1418ea8d0
namespace f4m_1418ea8d0 {
unsigned char* FUN_1418ea8d0(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_1418ea8d0

// @f4 0x1418ea8e0
namespace f4m_1418ea8e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


int FUN_1418ea8e0(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = 0;
    apArg3->m0 = 0;
    return 0;
}
}   // namespace f4m_1418ea8e0

// @f4 0x1418ea8f0
namespace f4m_1418ea8f0 {
extern void* DAT_145b0a1a0;

void* FUN_1418ea8f0()
{
    return DAT_145b0a1a0;
}
}   // namespace f4m_1418ea8f0

// @f4 0x1418ea900
namespace f4m_1418ea900 {
const char* FUN_1418ea900()
{
    return "Debug Display";
}
}   // namespace f4m_1418ea900

// @f4 0x1418ea910
namespace f4m_1418ea910 {
// src: PC_PDB_2019 0x1418ea910
// hkDebugDisplayProcess::getProcessTag() — virtual slot 1.
// Returns the process tag held in a global.

extern int DAT_145b07bd0;

class hkDebugDisplayProcess {
public:
    virtual int getProcessTag();
};

int hkDebugDisplayProcess::getProcessTag()
{
    return DAT_145b07bd0;
}
}   // namespace f4m_1418ea910

// @f4 0x1418ea920
namespace f4m_1418ea920 {
// src: PC_PDB_2019 0x1418ea920  virtual hkProcess::ProcessType hkProcess::getType() const
int FUN_1418ea920()
{
    return -1;
}
}   // namespace f4m_1418ea920

// @f4 0x1418ea930
namespace f4m_1418ea930 {
// src: PC_PDB_2019 (hkDebugDisplayHandler), 8 bytes
class hkDebugDisplayHandler {
public:
    virtual void lockForUpdate();
};

// The base handler needs no update lock.
// src: PC_PDB_2019 0x1418ea930
void hkDebugDisplayHandler::lockForUpdate()
{
}
}   // namespace f4m_1418ea930

// @f4 0x1418ea940
namespace f4m_1418ea940 {
class hkBool {
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeIStream;

class hkDisplaySerializeOStream : public hkOArchive {
};

class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess {
public:
    virtual ~hkProcess();
    virtual bool isOk();

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// The process is usable while it has an output stream that is still good.
// src: PC_PDB_2019 0x1418ea940
bool hkProcess::isOk()
{
    return m_outStream && m_outStream->isOk();
}
}   // namespace f4m_1418ea940

// @f4 0x1418ea970
namespace f4m_1418ea970 {
struct Obj_1418ea970
{
    void FUN_1418ea970();
};

void Obj_1418ea970::FUN_1418ea970()
{
}
}   // namespace f4m_1418ea970

// @f4 0x1418ea980
namespace f4m_1418ea980 {
struct Obj_1418ea980
{
    void FUN_1418ea980();
};

void Obj_1418ea980::FUN_1418ea980()
{
}
}   // namespace f4m_1418ea980

// @f4 0x1418ea990
namespace f4m_1418ea990 {
struct Obj_1418ea990
{
    void FUN_1418ea990();
};

void Obj_1418ea990::FUN_1418ea990()
{
}
}   // namespace f4m_1418ea990

// @f4 0x1418ea9a0
namespace f4m_1418ea9a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1418ea9a0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1418ea9a0

// @f4 0x1418ea9b0
namespace f4m_1418ea9b0 {
struct TableEntry_1418ea9b0 {
    int32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryFields_1418ea9b0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[0xb];
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x20];
};

struct EntryWords_1418ea9b0 {
    uint8_t unk00[0xe];
    uint16_t unk0e;
    uint8_t unk10[0x42];
};

struct EntryBlocks_1418ea9b0 {
    __m128 block0;
    __m128 block1;
    __m128 block2;
    __m128 block3;
    __m128 block4;
};

union Entry_1418ea9b0 {
    EntryBlocks_1418ea9b0 blocks;
    EntryFields_1418ea9b0 fields;
    EntryWords_1418ea9b0 words;
};

struct Subject_1418ea9b0 {
    uint8_t unk000[0x60];
    uint32_t unk60;
    uint8_t unk64[0xe];
    uint8_t unk72;
};

struct BufferManager_1418ea9b0 {
    uint64_t unk00;
    uint8_t* buffer;
    int32_t offset;
    uint32_t count;
};

struct Owner_1418ea9b0 {
    uint8_t unk000[0x5d8];
    TableEntry_1418ea9b0* table;
    uint8_t unk5e0[0xb0];
    uint8_t unk690[1];
};

extern __m128 DAT_143828470;

void* FUN_14175e7b0(BufferManager_1418ea9b0* manager);
void FUN_1417c4670(void* data);
void FUN_1414b2500(void* subObject);
void FUN_1414b2640(void* subObject);

void FUN_1418ea9b0(Owner_1418ea9b0* owner, Subject_1418ea9b0* first, Subject_1418ea9b0* second, BufferManager_1418ea9b0* manager)
{
    int32_t offset = manager->offset;
    Entry_1418ea9b0* entry;
    if (offset + 0x50 <= 0xfe0)
        entry = (Entry_1418ea9b0*)(manager->buffer + 0x20 + offset);
    else
        entry = (Entry_1418ea9b0*)FUN_14175e7b0(manager);

    __m128 value = DAT_143828470;
    entry->blocks.block0 = value;
    (&entry->blocks.block1)[0] = value;
    entry->blocks.block2 = value;
    (&entry->blocks.block3)[0] = value;
    entry->blocks.block4 = value;

    entry->fields.unk08 = 0x503;
    entry->fields.unk20 = 0;
    entry->fields.unk2c = 0;
    FUN_1417c4670(entry->fields.unk30);

    uint32_t firstValue = first->unk60;
    entry->fields.unk14 = 0;
    entry->fields.unk00 = firstValue;
    uint32_t secondValue = second->unk60;
    entry->fields.unk10 = 0;
    entry->fields.unk04 = secondValue;

    FUN_1414b2500(owner->unk690);
    TableEntry_1418ea9b0* table = owner->table;
    FUN_1414b2640(owner->unk690);

    uint64_t firstIndex = (uint64_t)first->unk72 + 2;
    uint64_t secondIndex = (uint64_t)second->unk72 + 2;
    uint32_t combined;
    int32_t* w1 = (int32_t*)&table[firstIndex];
    int32_t* w2 = (int32_t*)&table[secondIndex];
    if (w1[0] >= w2[0])
        combined = (uint32_t)w2[1] & (uint32_t)w1[2];
    else
        combined = (uint32_t)w2[2] & (uint32_t)w1[1];

    manager->offset += 0x50;
    ++manager->count;
    entry->words.unk0e = (uint16_t)combined;
}
}   // namespace f4m_1418ea9b0

// @f4 0x1418eaac0
namespace f4m_1418eaac0 {
class hkAabb;
struct Object;

class hknpQueryAabbNmpUtil {
    friend void FUN_1418eaac0(Object* object);
protected:
    static void clearNmp(hkAabb* aabb);
};

struct Object {
    uint8_t pad0[0x8];
    uint64_t m08;
    uint32_t m10;
    uint8_t m14;
    uint8_t pad15[0xB];
    uint64_t m20;
    uint8_t pad28[0x4];
    uint32_t m2c;
    uint8_t aabb[0x20];
};

void FUN_1418eaac0(Object* object) {
    uint64_t* typePtr = &object->m08;
    *typePtr = 0x503;
    uint64_t zero;
    memset(&zero, 0, sizeof(zero));
    object->m20 = zero;
    object->m2c = (uint32_t)zero;
    hknpQueryAabbNmpUtil::clearNmp((hkAabb*)object->aabb);
    object->m14 = (uint8_t)zero;
    object->m10 = (uint32_t)zero;
}
}   // namespace f4m_1418eaac0

// @f4 0x1418eab00
namespace f4m_1418eab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x1b];
    unsigned char m30; // +0x30
};

void FUN_1417c4670(void*);

void FUN_1418eab00(Object* apArg1)
{
    FUN_1417c4670(&apArg1->m30);
    apArg1->m14 = 0;
    apArg1->m10 = 0;
}
}   // namespace f4m_1418eab00

// @f4 0x1418eab50
namespace f4m_1418eab50 {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual int getType() const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompositeShape : public hknpShape {
public:
  __declspec(align(16)) char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
  __forceinline unsigned char maxKeyBits() const {
    unsigned char bits = m_numShapeKeyBits;
    for (Iterator iter(m_instances); iter.valid(); iter.next()) {
      unsigned char child = iter.element().m_shape->m_numShapeKeyBits;
      bits = bits > child ? bits : child;
    }
    return bits;
  }
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned int m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  char m_aabb[16];
  unsigned m_id;
  char m_motionInfo[14];
  unsigned char m_qualityId;
};
static __forceinline bool
checkForBodySwap(const hknpBody &bodyA, const hknpBody &bodyB, unsigned flags) {
  hkBool swap = false;
  if ((flags & 1) && (bodyB.m_flags & 2))
    swap = true;
  else if ((flags & 2) && (bodyB.m_flags & 2)) {
    const hknpCompoundShape *a =
        static_cast<const hknpCompoundShape *>(bodyA.m_shape);
    const hknpCompoundShape *b =
        static_cast<const hknpCompoundShape *>(bodyB.m_shape);
    int ta = a->getType(), tb = b->getType();
    bool ca = ta == 7 || ta == 8, cb = tb == 7 || tb == 8;
    if (ca && cb) {
      unsigned char na = a->maxKeyBits(), nb = b->maxKeyBits();
      swap = nb <= na;
    } else
      swap = !ca;
  }
  return swap;
}

struct hknpBodyQuality {
  int m_priority;
  unsigned m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
struct hknpBodyQualityLibrary {
  char m_header[32];
  hknpBodyQuality m_qualities[32];
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
class hknpWorld {
public:
  char m_managers[0x5d8];
  hknpBodyQualityLibrary *m_qualityLibrary;
  char m_systems[0xb0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
extern void *FUN_14175e7b0(void *);
extern void FUN_1417c4670(hkAabb *);
extern const __m128 DAT_143828470;
class hknpCollisionCacheWriter {
public:
  void *m_stream;
  char *m_currentBlock;
  int m_currentByteOffset, m_currentBlockNumElems;
  void *reserve(int size) {
    if (m_currentByteOffset + size <= 4064)
      return m_currentBlock + 32 + m_currentByteOffset;
    return FUN_14175e7b0(this);
  }
};
struct hknpCompositeCompositeCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch[2];
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  unsigned m_numHits;
  unsigned char m_nmpTimeToLive, m_contactCacheAngularTim;
  unsigned short m_contactCacheLinearTim;
  unsigned char m_levelOfDetail, m_padding6[7];
  void *m_childBlock;
  unsigned m_childStart, m_numChildren;
  hkAabb m_nmpBuffer;
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};
// src: PC_PDB_2019 0x1418eab50
void hknpCompositeCompositeCollisionCache::construct(
    const hknpWorld &world, const hknpBody &bodyA, const hknpBody &bodyB,
    hknpCollisionCacheWriter *cacheWriterInOut) {
  hknpCompositeCompositeCollisionCache *cache =
      static_cast<hknpCompositeCompositeCollisionCache *>(
          cacheWriterInOut->reserve(sizeof(*cache)));
  hkString::memSet16(cache, &DAT_143828470, sizeof(*cache) / 16);
  cache->m_qualityFlagsOrTriggerFlags = 0;
  cache->m_linearTim = 0;
  cache->m_scratch[1] = 0;
  cache->m_scratch[0] = 0;
  cache->m_sizeDiv16 = 5;
  cache->m_type = 4;
  FUN_1417c4670(&cache->m_nmpBuffer);
  unsigned flags = bodyA.m_flags;
  cache->m_nmpTimeToLive = 0;
  cache->m_numHits = 0;
  cache->m_childBlock = 0;
  cache->m_numChildren = 0;
  cache->m_levelOfDetail = 0;
  if (checkForBodySwap(bodyA, bodyB, flags)) {
    cache->m_bodyA = bodyB.m_id;
    cache->m_bodyB = bodyA.m_id;
  } else {
    cache->m_bodyA = bodyA.m_id;
    cache->m_bodyB = bodyB.m_id;
  }
  world.m_threadSafetyCheck.acquireReadAccess();
  const hknpBodyQualityLibrary *library = world.m_qualityLibrary;
  world.m_threadSafetyCheck.releaseReadAccess();
  const hknpBodyQuality &a = library->m_qualities[bodyA.m_qualityId];
  const hknpBodyQuality &b = library->m_qualities[bodyB.m_qualityId];
  unsigned quality = a.m_priority >= b.m_priority
                         ? b.m_supportedFlags & a.m_requestedFlags
                         : b.m_requestedFlags & a.m_supportedFlags;
  cacheWriterInOut->m_currentByteOffset += sizeof(*cache);
  ++cacheWriterInOut->m_currentBlockNumElems;
  cache->m_qualityFlagsOrTriggerFlags = static_cast<unsigned short>(quality);
}
}   // namespace f4m_1418eab50

// @f4 0x1418eae80
namespace f4m_1418eae80 {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual int getType() const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompositeShape : public hknpShape {
public:
  __declspec(align(16)) char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
  __forceinline unsigned char maxKeyBits() const {
    unsigned char bits = m_numShapeKeyBits;
    for (Iterator iter(m_instances); iter.valid(); iter.next()) {
      unsigned char child = iter.element().m_shape->m_numShapeKeyBits;
      bits = bits > child ? bits : child;
    }
    return bits;
  }
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned int m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
};
// src: PC_PDB_2019 0x1418eae80
bool hknpCompositeCompositeCollisionCache_checkForBodySwap(
    const hknpBody &bodyA, const hknpBody &bodyB) {
  hkBool swap = false;
  if ((bodyA.m_flags & 1) && (bodyB.m_flags & 2))
    swap = true;
  else if ((bodyA.m_flags & 2) && (bodyB.m_flags & 2)) {
    const hknpCompoundShape *a =
        static_cast<const hknpCompoundShape *>(bodyA.m_shape);
    const hknpCompoundShape *b =
        static_cast<const hknpCompoundShape *>(bodyB.m_shape);
    int ta = a->getType(), tb = b->getType();
    bool ca = ta == 7 || ta == 8, cb = tb == 7 || tb == 8;
    if (ca && cb) {
      unsigned char na = a->maxKeyBits(), nb = b->maxKeyBits();
      swap = nb <= na;
    } else
      swap = !ca;
  }
  return swap;
}
}   // namespace f4m_1418eae80
