// src/f4staging/f4blk_141350000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14135b680
namespace f4m_14135b680 {
struct Actor;

struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

extern Actor* DAT_1459d6fd0;
extern Actor* DAT_145aa4388;

bool FUN_140ea55b0(Actor* actor, Form* target, bool& valid);
bool FUN_140daa460(Actor* actor, Actor* target, uint32_t interaction);

bool FUN_14135b680(Actor* actor, Form* target, bool& valid)
{
    valid = false;
    if (actor && target)
    {
        if (actor == DAT_1459d6fd0)
        {
            return FUN_140ea55b0(DAT_145aa4388, target, valid);
        }
        Actor* targetActor = target->AsActor();
        if (targetActor)
        {
            valid = true;
            return FUN_140daa460(actor, targetActor, 3);
        }
    }
    return false;
}
}   // namespace f4m_14135b680

// @f4 0x14135ba10
namespace f4m_14135ba10 {
// src: PDB 1.10.155
struct BSStorage;

// src: PDB 1.10.155
struct BSStorageVtbl
{
    char pad[0x20];
    unsigned int (*Read)(BSStorage* self, unsigned __int64 size, unsigned char* dst);
};

// src: PDB 1.10.155
struct BSStorage
{
    BSStorageVtbl* vtable;
};

// src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;
};

struct TESObjectREFR;
struct TESForm;

// src: PDB 1.10.155
struct TESFormVtbl
{
    char pad[0x198];
    TESObjectREFR* (*IsReference_2)(TESForm* self);
};

// src: PDB 1.10.155
struct TESForm
{
    TESFormVtbl* vtable;
};

// GetNumericID // src: PDB 1.10.155
extern unsigned int FUN_140cff490(BGSNumericIDIndex* index);

extern unsigned __int64 DAT_1458d3308;

// GetSaveRemappedFormID // src: PDB 1.10.155
extern unsigned int FUN_1412e4290(void* handlePolicy, unsigned int numericId);

// GetFormByNumericID // src: PDB 1.10.155
extern TESForm* FUN_140152c90(unsigned int formId);

// GetHandle // src: PDB 1.10.155
extern BSPointerHandle* FUN_140411410(TESObjectREFR* reference, BSPointerHandle* handle);

// GameScript::LoadObjectReferenceHandle // src: PDB 1.10.155
bool FUN_14135ba10(BSStorage* aStorage, BSPointerHandle* arObj, bool* arDataValid)
{
    BSStorageVtbl* vtable = aStorage->vtable;
    BGSNumericIDIndex numericId;
    numericId.cData1 = 0;
    numericId.cData2 = 0;
    numericId.cData3 = 0;
    unsigned int status = vtable->Read(aStorage, 3, (unsigned char*)&numericId);
    bool readOk = status == 0;

    if (readOk)
    {
        unsigned int numericID = FUN_140cff490(&numericId);
        void* handlePolicy = (void*)(DAT_1458d3308 + 0x1e0);
        unsigned int savedFormId = FUN_1412e4290(handlePolicy, numericID);
        if (savedFormId != 0)
        {
            TESForm* form = FUN_140152c90(savedFormId);
            bool valid = form != nullptr;
            if (valid)
            {
                TESObjectREFR* reference = form->vtable->IsReference_2(form);
                if (reference != nullptr)
                    arObj->iBits = FUN_140411410(reference, (BSPointerHandle*)&numericId)->iBits;
                else
                    valid = false;
            }
            *arDataValid = *arDataValid && valid;
        }
    }
    return readOk;
}
}   // namespace f4m_14135ba10

// @f4 0x14135bec0
namespace f4m_14135bec0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    void* m0;
};

int FUN_14135bec0(Object2* apArg1, Object* apArg2, Object4* apArg3)
{
    void* result = apArg1->m0->vf8(apArg2->m0);
    void* hoist0 = apArg3->m0;
    void* result2 = apArg1->m0->vf8(hoist0);
    int result3 = 0;
    if ((unsigned __int64)(void*)result < (unsigned __int64)(void*)result2)
    {
        result3 = -1;
    }
    else if ((unsigned __int64)(void*)result > (unsigned __int64)(void*)result2)
    {
        result3 = 1;
    }
    return result3;
}
}   // namespace f4m_14135bec0

// @f4 0x14135bf30
namespace f4m_14135bf30 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_14135bf30(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_14135bf30

// @f4 0x14135bfb0
namespace f4m_14135bfb0 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_14135bfb0(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_14135bfb0
