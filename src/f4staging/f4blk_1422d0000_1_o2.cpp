// src/f4staging/f4blk_1422d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422d1030
namespace f4m_1422d1030 {
struct DICommandQueue;
struct DICommand;
struct DICommand_SourceRect;
struct Lock;

struct DICommandQueue
{
    uint8_t pad0[0x70];
    void* m70;
};

struct DICommand
{
    unsigned char* m0;
    uint8_t pad8[0x28];
    int m30;
    int m34;
    int m38;
    int m3c;
};

struct DICommand_SourceRect
{
    uint8_t pad0[0x30];
    int m30;
    int m34;
    int m38;
    int m3c;
};

extern unsigned char DAT_142ee75e0[];

void* FUN_1423f5ec0(void*, int, void*);
void FUN_1422d56e0(void*, void*);

bool FUN_1422d1030(DICommandQueue* apArg1, DICommand_SourceRect* apArg2)
{
    void* result = FUN_1423f5ec0(apArg1, 0x40, &apArg1->m70);
    if (result != 0)
    {
        FUN_1422d56e0(result, apArg2);
        ((DICommand*)result)->m0 = DAT_142ee75e0;
        ((DICommand*)result)->m30 = apArg2->m30;
        ((DICommand*)result)->m34 = apArg2->m34;
        ((DICommand*)result)->m38 = apArg2->m38;
        ((DICommand*)result)->m3c = apArg2->m3c;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1030

// @f4 0x1422d10a0
namespace f4m_1422d10a0 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d4c70(void* entry, void* value);

struct Object_1422d10a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool FUN_1422d10a0(Object_1422d10a0* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d4c70(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d10a0

// @f4 0x1422d10e0
namespace f4m_1422d10e0 {
struct Object_1422d10e0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint8_t unk70;                       
};
void* FUN_1423f5ec0(void*,uint32_t,void*);
void FUN_1422d4d60(void* result, void* arg);

bool FUN_1422d10e0(Object_1422d10e0* obj, void* arg)
{
    void* result = FUN_1423f5ec0((void*)obj, 0x40, &obj->unk70);
    if (result != 0)
    {
        FUN_1422d4d60(result, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d10e0

// @f4 0x1422d1120
namespace f4m_1422d1120 {
struct AllocSite_1422d1120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void* FUN_1423f5ec0(void* site, uint32_t size, void* storage);
void FUN_1422d50f0(void* item, void* value);

bool FUN_1422d1120(AllocSite_1422d1120* site, void* value)
{
    void* item = FUN_1423f5ec0(site, 0xb0, &site->unk70);
    if (item != 0)
    {
        FUN_1422d50f0(item, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1120

// @f4 0x1422d1160
namespace f4m_1422d1160 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70;
};

void FUN_1422d5290(void*, void*);
void* FUN_1423f5ec0(Object*, int, void*);

bool FUN_1422d1160(Object* apArg1, void* apArg2)
{
    void* result = FUN_1423f5ec0(apArg1, 0x48, &apArg1->m70);
    if (result != 0)
    {
        FUN_1422d5290(result, apArg2);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1160

// @f4 0x1422d11a0
namespace f4m_1422d11a0 {
struct Result_1422d0db0;
struct Source_1422d0db0;

struct AllocContext_1422d11a0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d11a0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d11a0
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee7a80;
void* FUN_1423f5ec0(void*, uint32_t, void*);
void FUN_1422d56e0(Result_1422d0db0*, Source_1422d0db0*);

bool FUN_1422d11a0(AllocContext_1422d11a0* context, Source_1422d11a0* source)
{
    Result_1422d11a0* result = reinterpret_cast<Result_1422d11a0*>(FUN_1423f5ec0(context, 0x38, &context->unk70));
    if (result != 0)
    {
        FUN_1422d56e0(reinterpret_cast<Result_1422d0db0*>(result), reinterpret_cast<Source_1422d0db0*>(source));
        result->vtable = &DAT_142ee7a80;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d11a0

// @f4 0x1422d1200
namespace f4m_1422d1200 {
struct LookupContext_1422d1200
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    void* unk70;    
};
void* FUN_1423f5ec0(void*,uint32_t,void*);
void FUN_1422d54e0(void* entry, void* value);

bool FUN_1422d1200(LookupContext_1422d1200* context, void* value)
{
    void* entry = FUN_1423f5ec0(context, 0x20, (void*)&context->unk70);
    if (entry != 0) {
        FUN_1422d54e0(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1200

// @f4 0x1422d1240
namespace f4m_1422d1240 {
void* FUN_1423f5ec0(void* parent, uint32_t size, void* field);
void FUN_1422d55d0(void* object, void* arg);

struct Creator_1422d1240
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool FUN_1422d1240(Creator_1422d1240* creator, void* arg)
{
    void* created = FUN_1423f5ec0(creator, 0x30, &creator->unk70);
    if (created != 0) {
        FUN_1422d55d0(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1240

// @f4 0x1422d1290
namespace f4m_1422d1290 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char DAT_142ee6d10[];
void FUN_14210ebf0(void*);
void FUN_1422d56e0(void*, void*);
void* FUN_1423f5ec0(void*, int, void*);

bool FUN_1422d1290(Object* apArg1, Object3* apArg2)
{
    Object2* result = (Object2*)(FUN_1423f5ec0(apArg1, 0x38, &apArg1->m70));
    if (result != 0)
    {
        FUN_1422d56e0(result, apArg2);
        result->m0 = DAT_142ee6d10;
        if (apArg2->m30 != 0)
        {
            FUN_14210ebf0(apArg2->m30);
        }
        result->m30 = apArg2->m30;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1290

// @f4 0x1422d1300
namespace f4m_1422d1300 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6c10[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6c10;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1300
bool FUN_1422d1300(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1300

// @f4 0x1422d1370
namespace f4m_1422d1370 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char DAT_142ee7000[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_ColorTransform : DICommand_SourceRect {
    struct CxT { unsigned long long a[4]; } Cx;
    DICommand_ColorTransform(const DICommand_ColorTransform& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = DAT_142ee7000;
        Cx = src.Cx;
    }
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1370
bool FUN_1422d1370(Render::DICommandQueue* queue, const Render::DICommand_ColorTransform& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_ColorTransform), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_ColorTransform(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1370

// @f4 0x1422d1450
namespace f4m_1422d1450 {
struct Result_1422d0db0;
struct Source_1422d0db0;

struct AllocContext_1422d1450
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d1450
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d1450
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee6e70;
void* FUN_1423f5ec0(void*, uint32_t, void*);
void FUN_1422d56e0(Result_1422d0db0*, Source_1422d0db0*);

bool FUN_1422d1450(AllocContext_1422d1450* context, Source_1422d1450* source)
{
    Result_1422d1450* result = reinterpret_cast<Result_1422d1450*>(FUN_1423f5ec0(context, 0x38, &context->unk70));
    if (result != 0)
    {
        FUN_1422d56e0(reinterpret_cast<Result_1422d0db0*>(result), reinterpret_cast<Source_1422d0db0*>(source));
        result->vtable = &DAT_142ee6e70;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1450

// @f4 0x1422d1530
namespace f4m_1422d1530 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6b70[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6b70;
    }
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1530
bool FUN_1422d1530(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1530

// @f4 0x1422d15a0
namespace f4m_1422d15a0 {
void* FUN_1423f5ec0(void* parent, uint32_t size, void* field);
void FUN_1422d4310(void* object, void* arg);

struct Creator_1422d15a0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool FUN_1422d15a0(Creator_1422d15a0* creator, void* arg)
{
    void* created = FUN_1423f5ec0(creator, 0x30, &creator->unk70);
    if (created != 0) {
        FUN_1422d4310(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d15a0

// @f4 0x1422d1620
namespace f4m_1422d1620 {
struct Source_1422d1620
{
    uint64_t unk00;
    void* object;      
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Result_1422d1620
{
    void* vtable;      
    void* object;      
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern uint8_t DAT_142ee6ad0;
extern "C" uint8_t DAT_142ee7210;

void* FUN_1423f5ec0(void* owner, uint32_t size, void* allocator);

bool FUN_1422d1620(char* owner, Source_1422d1620* source)
{
    Result_1422d1620* result = (Result_1422d1620*)FUN_1423f5ec0(owner, 0x20, owner + 0x70);
    if (result)
    {
        result->vtable = &DAT_142ee6ad0;

        void* object = source->object;
        if (object)
        {
            void** vtbl = *(void***)object;
            ((void (*)(void*))vtbl[1])(object);
        }

        result->object = source->object;
        result->vtable = &DAT_142ee7210;

        uint32_t field10 = source->unk10;
        uint32_t field14 = source->unk14;
        result->unk10 = field10;
        result->unk14 = field14;
        result->unk18 = source->unk18;

        return true;
    }
    return false;
}
}   // namespace f4m_1422d1620

// @f4 0x1422d16a0
namespace f4m_1422d16a0 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d4600(void* entry, void* value);

struct Object_1422d16a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool FUN_1422d16a0(Object_1422d16a0* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d4600(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d16a0

// @f4 0x1422d16e0
namespace f4m_1422d16e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class Lock
{
public:
    virtual void unknown000();
    virtual void unknown008();
};

namespace Render {

struct DICommand_GetPixel32
{
    void* unknown000;
    Lock* lock;
    uint32_t unknown010;
    uint32_t unknown014;
    uint64_t unknown018;
};

class DICommandQueue
{
    uint8_t unknown000[0x70];
    Lock queueLock;
protected:
    void* allocCommandFromPage(uint32_t size, Lock* lock);
public:
    bool FUN_1422d16e0(const DICommand_GetPixel32& command);
};

}
}

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7350[];

bool Scaleform::Render::DICommandQueue::FUN_1422d16e0(const DICommand_GetPixel32& command)
{
    void* memory = allocCommandFromPage(0x20, &queueLock);
    if (memory != NULL)
    {
        DICommand_GetPixel32* target = (DICommand_GetPixel32*)memory;
        target->unknown000 = DAT_142ee6ad0;
        if (command.lock != NULL)
            command.lock->unknown008();
        target->lock = command.lock;
        target->unknown000 = DAT_142ee7350;
        target->unknown010 = command.unknown010;
        target->unknown014 = command.unknown014;
        target->unknown018 = command.unknown018;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d16e0

// @f4 0x1422d1760
namespace f4m_1422d1760 {
void* FUN_1423f5ec0(void* parent, uint32_t size, void* field);
void FUN_1422d47c0(void* object, void* arg);

struct Creator_1422d1760
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool FUN_1422d1760(Creator_1422d1760* creator, void* arg)
{
    void* created = FUN_1423f5ec0(creator, 0x30, &creator->unk70);
    if (created != 0) {
        FUN_1422d47c0(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1760

// @f4 0x1422d17a0
namespace f4m_1422d17a0 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d48d0(void* entry, void* value);

struct Object_1422d17a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool FUN_1422d17a0(Object_1422d17a0* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d48d0(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d17a0

// @f4 0x1422d17e0
namespace f4m_1422d17e0 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool FUN_1422d17e0(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d17e0

// @f4 0x1422d1820
namespace f4m_1422d1820 {
// src: PC_PDB_2019 0x1422d1820 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee75e0[];
uint8_t* FUN_1423f5ec0(uint8_t*, uint32_t, uint8_t*);
void FUN_1422d56e0(uint8_t*, uint8_t*);

bool FUN_1422d1820(uint8_t* self, uint8_t* a1)
{
    uint8_t* r0 = FUN_1423f5ec0(self, 0x40, (self + 0x70));
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_1422d56e0(r0, a1);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ee75e0;
        *(uint32_t*)(r0 + 0x30) = *(uint32_t*)(a1 + 0x30);
        *(uint32_t*)(r0 + 0x34) = *(uint32_t*)(a1 + 0x34);
        *(uint32_t*)(r0 + 0x38) = *(uint32_t*)(a1 + 0x38);
        *(uint32_t*)(r0 + 0x3c) = *(uint32_t*)(a1 + 0x3c);
        return (uint8_t)0x1 != 0;
    } else {
        return r0 != 0;
    }
}
}   // namespace f4m_1422d1820

// @f4 0x1422d1890
namespace f4m_1422d1890 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d4c70(void* entry, void* value);

struct Object_1422d1890
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* storage;
};

bool FUN_1422d1890(Object_1422d1890* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d4c70(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1890

// @f4 0x1422d18d0
namespace f4m_1422d18d0 {
struct Object_1422d18d0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint8_t unk70;                       
};
void* FUN_1423f5ec0(void*,uint32_t,void*);
void FUN_1422d4d60(void* result, void* arg);

bool FUN_1422d18d0(Object_1422d18d0* obj, void* arg)
{
    void* result = FUN_1423f5ec0((void*)obj, 0x40, &obj->unk70);
    if (result != 0)
    {
        FUN_1422d4d60(result, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d18d0

// @f4 0x1422d1910
namespace f4m_1422d1910 {
struct AllocSite_1422d1910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void* FUN_1423f5ec0(void* site, uint32_t size, void* storage);
void FUN_1422d50f0(void* item, void* value);

bool FUN_1422d1910(AllocSite_1422d1910* site, void* value)
{
    void* item = FUN_1423f5ec0(site, 0xb0, &site->unk70);
    if (item != 0)
    {
        FUN_1422d50f0(item, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1910

// @f4 0x1422d1950
namespace f4m_1422d1950 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_PixelDissolve {
    DICommand_PixelDissolve(const DICommand_PixelDissolve& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool FUN_1422d1950(Render::DICommandQueue* queue, const Render::DICommand_PixelDissolve& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_PixelDissolve), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_PixelDissolve(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1950

// @f4 0x1422d1990
namespace f4m_1422d1990 {
struct Result_1422d0db0;
struct Source_1422d0db0;

struct AllocContext_1422d1990
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
};

struct Source_1422d1990
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d1990
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee7a80;
void* FUN_1423f5ec0(void*, uint32_t, void*);
void FUN_1422d56e0(Result_1422d0db0*, Source_1422d0db0*);

bool FUN_1422d1990(AllocContext_1422d1990* context, Source_1422d1990* source)
{
    Result_1422d1990* result = reinterpret_cast<Result_1422d1990*>(FUN_1423f5ec0(context, 0x38, &context->unk70));
    if (result != 0)
    {
        FUN_1422d56e0(reinterpret_cast<Result_1422d0db0*>(result), reinterpret_cast<Source_1422d0db0*>(source));
        result->vtable = &DAT_142ee7a80;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1990

// @f4 0x1422d19f0
namespace f4m_1422d19f0 {
struct LookupContext_1422d19f0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    void* unk70;    
};
void* FUN_1423f5ec0(void*,uint32_t,void*);
void FUN_1422d54e0(void* entry, void* value);

bool FUN_1422d19f0(LookupContext_1422d19f0* context, void* value)
{
    void* entry = FUN_1423f5ec0(context, 0x20, (void*)&context->unk70);
    if (entry != 0) {
        FUN_1422d54e0(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d19f0

// @f4 0x1422d1a30
namespace f4m_1422d1a30 {
void* FUN_1423f5ec0(void* parent, uint32_t size, void* field);
void FUN_1422d55d0(void* object, void* arg);

struct Creator_1422d1a30
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    void* unk70;     
};

bool FUN_1422d1a30(Creator_1422d1a30* creator, void* arg)
{
    void* created = FUN_1423f5ec0(creator, 0x30, &creator->unk70);
    if (created != 0) {
        FUN_1422d55d0(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d1a30

// @f4 0x1422d1a70
namespace f4m_1422d1a70 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char DAT_142ee7b40[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_Fill : DICommand_SourceRect {
    unsigned a, b, c, d;
    unsigned char e;
    DICommand_Fill(const DICommand_Fill& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = DAT_142ee7b40;
        a = src.a;
        b = src.b;
        c = src.c;
        d = src.d;
        e = src.e;
    }
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1a70
bool FUN_1422d1a70(Render::DICommandQueue* queue, const Render::DICommand_Fill& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_Fill), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Fill(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d1a70

// @f4 0x1422d1ae0
namespace f4m_1422d1ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee6d10[];
void FUN_14210ebf0(void*);
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1ae0(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee6d10;
        if (apArg2->m30 != 0)
        {
            FUN_14210ebf0(apArg2->m30);
        }
        apArg1->m30 = apArg2->m30;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1ae0

// @f4 0x1422d1b40
namespace f4m_1422d1b40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c10[];

void* FUN_1422d1b40(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee6c10;
        apArg1->m10 = apArg2->m10;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1b40

// @f4 0x1422d1bb0
namespace f4m_1422d1bb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142ee7000[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1bb0(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee7000;
        apArg1->m30 = apArg2->m30;
        apArg1->m38 = apArg2->m38;
        apArg1->m40 = apArg2->m40;
        apArg1->m48 = apArg2->m48;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1bb0

// @f4 0x1422d1c10
namespace f4m_1422d1c10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee70c0[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1c10(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee70c0;
        if (apArg2->m30 != 0)
        {
            apArg2->m30->vf1();
        }
        apArg1->m30 = apArg2->m30;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1c10

// @f4 0x1422d1c70
namespace f4m_1422d1c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee6e70[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1c70(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee6e70;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1c70

// @f4 0x1422d1cc0
namespace f4m_1422d1cc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee6f30[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1cc0(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee6f30;
        if (apArg2->m30 != 0)
        {
            apArg2->m30->vf1();
        }
        apArg1->m30 = apArg2->m30;
        int value = apArg2->m3c;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = value;
        apArg1->m40 = apArg2->m40;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1cc0

// @f4 0x1422d1d30
namespace f4m_1422d1d30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6b70[];

void* FUN_1422d1d30(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee6b70;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1d30

// @f4 0x1422d1db0
namespace f4m_1422d1db0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7210[];

void* FUN_1422d1db0(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee7210;
        int value = apArg2->m14;
        apArg1->m10 = apArg2->m10;
        apArg1->m14 = value;
        apArg1->m18 = apArg2->m18;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1db0

// @f4 0x1422d1e30
namespace f4m_1422d1e30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7350[];

void* FUN_1422d1e30(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142ee6ad0;
        if (apArg2->m8 != 0)
        {
            apArg2->m8->vf1(apArg2);
        }
        apArg1->m8 = apArg2->m8;
        apArg1->m0 = DAT_142ee7350;
        apArg1->m10 = apArg2->m10;
        apArg1->m14 = apArg2->m14;
        apArg1->m18 = apArg2->m18;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1e30

// @f4 0x1422d1ed0
namespace f4m_1422d1ed0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char DAT_142ee75e0[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1ed0(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee75e0;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = apArg2->m3c;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1ed0

// @f4 0x1422d1f70
namespace f4m_1422d1f70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee7a80[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1f70(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee7a80;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1f70

// @f4 0x1422d1fe0
namespace f4m_1422d1fe0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ee7b40[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d1fe0(Object* apArg1, Object2* apArg2)
{
    if (apArg1 != 0)
    {
        FUN_1422d56e0(apArg1, apArg2);
        apArg1->m0 = DAT_142ee7b40;
        apArg1->m30 = apArg2->m30;
        apArg1->m34 = apArg2->m34;
        apArg1->m38 = apArg2->m38;
        apArg1->m3c = apArg2->m3c;
        apArg1->m40 = apArg2->m40;
        return apArg1;
    }
    return 0;
}
}   // namespace f4m_1422d1fe0
