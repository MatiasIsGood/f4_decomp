// src/f4staging/f4blk_142110000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142110020
namespace f4m_142110020 {
// Reasoned: the length of a 16-bit string.
uint64_t FUN_142110020(const uint16_t* text)
{
    uint64_t length = (uint64_t)-1;
    do
        ++length;
    while (text[length] != 0);
    return length;
}
}   // namespace f4m_142110020

// @f4 0x142110030
namespace f4m_142110030 {
void FUN_142937a50(void* object);

void* FUN_142110030(void* object)
{
    FUN_142937a50(object);
    return object;
}
}   // namespace f4m_142110030

// @f4 0x142110090
namespace f4m_142110090 {
struct DispatchObject142110090 { const void* dispatch; };
extern const char DAT_142d274e0[];
void FUN_14210ead0(DispatchObject142110090* self);

void FUN_142110090(DispatchObject142110090* self)
{
    self->dispatch = DAT_142d274e0;
    FUN_14210ead0(self);
}
}   // namespace f4m_142110090

// @f4 0x1421100b0
namespace f4m_1421100b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern unsigned char DAT_146577ec8[];
extern unsigned char DAT_146577ed0[];
extern void* DAT_146577ee0;
extern void* DAT_146577ee8;
extern int DAT_146577ef0;
extern void* DAT_146577ef8;
void* FUN_141b41fe0(void*);
unsigned char FUN_1420a8060(void*, void*, void*, void*, unsigned char);
unsigned char FUN_1420afcb0(void*, void*, void*, unsigned char);
void* FUN_1420b1d20(void*, void*, void*, void*, __int64, __int64, unsigned char);
void* FUN_1420b9c80(void*, void*, void*);
void* FUN_142107210(void*);
void* FUN_14210ebf0(void*);

void FUN_1421100b0(Object2* apArg1, void* apArg2, Object* apArg3)
{
    if ((apArg3->m8 & 0x8f) != 0)
    {
        void* result = FUN_141b41fe0(DAT_146577ec8);
        unsigned char isDisplayObject = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
        unsigned char result2 = FUN_1420a8060(apArg3->m0, apArg3->m10, result, &DAT_146577ee8, isDisplayObject);
        if (result2 != 0)
        {
            if ((DAT_146577ef0 & 0x8f) != 1)
            {
                if (apArg2 != 0)
                {
                    FUN_14210ebf0(apArg2);
                }
                if (DAT_146577ee0 != 0)
                {
                    FUN_142107210(DAT_146577ee0);
                }
                DAT_146577ee0 = apArg2;
                apArg1->vf2();
                void* result6 = FUN_141b41fe0(DAT_146577ed0);
                unsigned char isDisplayObject2 = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
                unsigned char result7 = FUN_1420afcb0(apArg3->m0, apArg3->m10, result6, isDisplayObject2);
                if (result7 != 0)
                {
                    void* result8 = FUN_141b41fe0(DAT_146577ed0);
                    unsigned char isDisplayObject3 = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
                    FUN_1420b1d20(apArg3->m0, apArg3->m10, 0, result8, 0, 0, isDisplayObject3);
                }
                if (DAT_146577ee0 != 0)
                {
                    FUN_142107210(DAT_146577ee0);
                }
                DAT_146577ee0 = 0;
                unsigned int flags = DAT_146577ef0;
                if ((((uint8_t)(flags >> 6) & 1)) != 0)
                {
                    FUN_1420b9c80(DAT_146577ee8, &DAT_146577ee8, DAT_146577ef8);
                    DAT_146577ee8 = 0;
                }
                DAT_146577ef0 = 0;
            }
        }
    }
}
}   // namespace f4m_1421100b0

// @f4 0x142110220
namespace f4m_142110220 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

extern unsigned int DAT_146577ef0;
extern unsigned char DAT_146577ec8[];
extern unsigned char DAT_146577ed8[];
extern void* DAT_146577ee8;
extern void* DAT_146577ef8;
void* FUN_141b41fe0(void*);
unsigned char FUN_1420a8060(void*, void*, void*, void*, unsigned char);
unsigned char FUN_1420afcb0(void*, void*, void*, bool);
void* FUN_1420b1d20(void*, void*, int, void*, __int64, __int64, unsigned char);
void* FUN_1420b9c80(void*, void*, void*);
void* FUN_1420d05e0(void*, void*, void*, void*, unsigned char);

void FUN_142110220(void* apArg1, Object* apArg2)
{
    if ((apArg2->m8 & 0x8f) != 0)
    {
        void* result = FUN_141b41fe0(DAT_146577ec8);
        unsigned char result2 = FUN_1420a8060(apArg2->m0, apArg2->m10, result, &DAT_146577ee8, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
        if (result2 != 0)
        {
            if ((DAT_146577ef0 & 0x8f) != 1)
            {
                void* result3 = FUN_141b41fe0(DAT_146577ed8);
                unsigned char result4 = FUN_1420afcb0(apArg2->m0, apArg2->m10, result3, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
                if (result4 != 0)
                {
                    void* result5 = FUN_141b41fe0(DAT_146577ed8);
                    FUN_1420b1d20(apArg2->m0, apArg2->m10, 0, result5, 0, 0, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
                }
                if ((((uint8_t)(DAT_146577ef0 >> 6) & 1)) != 0)
                {
                    FUN_1420b9c80(DAT_146577ee8, &DAT_146577ee8, DAT_146577ef8);
                    DAT_146577ee8 = 0;
                }
                DAT_146577ef0 = 0;
                void* result8 = FUN_141b41fe0(DAT_146577ec8);
                FUN_1420d05e0(apArg2->m0, apArg2->m10, result8, &DAT_146577ee8, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
            }
        }
    }
}
}   // namespace f4m_142110220

// @f4 0x142110370
namespace f4m_142110370 {
class ButtonBarMenu;

// src: RTTI (slot 2 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_142110370(ButtonBarMenu* object)
{
}
}   // namespace f4m_142110370

// @f4 0x142110380
namespace f4m_142110380 {
class ButtonBarMenu;

// src: RTTI (slot 1 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_142110380(ButtonBarMenu* object)
{
}
}   // namespace f4m_142110380

// @f4 0x142110390
namespace f4m_142110390 {
struct ScratchBuffer {
    void* data;
    uint32_t flags;
    void* owner;

    bool IsHeapAllocated() const
    {
        return (flags >> 6) & 1;
    }

    ScratchBuffer()
        : data(0)
    {
        flags = 0;
    }
};

extern void* DAT_146577ee0;
extern void* DAT_146577ee8;
extern uint32_t DAT_146577ef0;
extern void* DAT_146577ef8;

void FUN_1420ff120(void* context, ScratchBuffer* buffer, void* source, int64_t length);
void FUN_1420d05e0(void* target, void* extra, void* destination, ScratchBuffer* buffer, bool flag);
void FUN_1420b9c80(void* data, ScratchBuffer* buffer, void* owner);

void FUN_142110390(void* source, void* destination, int length)
{
    if (DAT_146577ee0 && (DAT_146577ef0 & 0x8f) != 1) {
        ScratchBuffer buffer;
        FUN_1420ff120(DAT_146577ee0, &buffer, source, length);
        FUN_1420d05e0(DAT_146577ee8, DAT_146577ef8, destination, &buffer, (DAT_146577ef0 & 0x8f) == 10);
        if (buffer.IsHeapAllocated())
            FUN_1420b9c80(buffer.data, &buffer, buffer.owner);
    }
}
}   // namespace f4m_142110390

// @f4 0x142110970
namespace f4m_142110970 {
extern "C" const unsigned char DAT_142eb9078[];
extern "C" const unsigned char DAT_142eb9090[];
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;
extern "C" unsigned __int64 DAT_1458de410;
extern "C" unsigned char DAT_1461e0900[];
extern "C" unsigned __int64 DAT_146577f10;

extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool isStack);
extern "C" void FUN_141b0f450(void* cbuffer, void* pFence);
extern "C" void FUN_141d0b390(void* renderer);
extern "C" void FUN_141d0b3b0(void* renderer);
extern "C" void FUN_142041220();
extern "C" void FUN_14204d5b0(void* pRenderer);
extern "C" void FUN_14210ec90(void* pObject);
extern "C" void FUN_14210ecb0(void* pObject);
extern "C" void FUN_142113950(void* pRenderer, void* pThis);

// BSScaleformManager layout from the PDB, offsets taken from the disassembly.
struct BSScaleformManager {
    void* vftable;             // 0x00
    char pad08[0x8];           // 0x08
    void* pLoader;             // 0x10
    void* pRenderer;           // 0x18
    void* spTextManager;       // 0x20
    void* spImageLoader;       // 0x28
    char* pValidNameChars;     // 0x30
};

// BSScaleformManager::~BSScaleformManager  // src: PDB 1.10.155
void FUN_142110970(BSScaleformManager* self)
{
    self->vftable = (void*)DAT_142eb9090;
    FUN_141d0b390(DAT_1461e0900);
    FUN_142113950(self->pRenderer, self);

    void** pSlot = &self->spImageLoader;
    void* pObject = *pSlot;
    if (pObject != nullptr)
        FUN_14210ec90(pObject);
    *pSlot = nullptr;

    pSlot = &self->spTextManager;
    pObject = *pSlot;
    if (pObject != nullptr)
        FUN_14210ecb0(pObject);
    *pSlot = nullptr;

    pSlot = &self->pLoader;
    pObject = *pSlot;
    if (pObject != nullptr) {
        void** vtable = *(void***)pObject;
        ((void (*)(void*, int))vtable[1])(pObject, 1);
    }

    void* pRenderer = self->pRenderer;
    self->pLoader = nullptr;
    if (pRenderer != nullptr) {
        FUN_14204d5b0(pRenderer);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pRenderer, false);
    }
    self->pRenderer = nullptr;
    FUN_141d0b3b0(DAT_1461e0900);
    FUN_142041220();

    void* pAllocator = (void*)DAT_146577f10;
    if (pAllocator != nullptr) {
        void** vtable = *(void***)pAllocator;
        ((void (*)(void*, int))vtable[0])(pAllocator, 0);
        DAT_146577f10 = 0;
    }

    char* pString = self->pValidNameChars;
    if (pString != nullptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pString, false);
        self->pValidNameChars = nullptr;
    }

    void* pImageLoader2 = self->spImageLoader;
    if (pImageLoader2 != nullptr)
        FUN_14210ec90(pImageLoader2);
    void* pTextManager2 = self->spTextManager;
    if (pTextManager2 != nullptr)
        FUN_14210ecb0(pTextManager2);
    self->vftable = (void*)DAT_142eb9078;
    DAT_1458de410 = 0;
}
}   // namespace f4m_142110970

// @f4 0x142110df0
namespace f4m_142110df0 {
// src: reasoned (a counted object: count at 0x08, not atomic)
struct Counted_142110df0
{
    uint64_t unk00;
    int32_t  refCount; // 0x08
};

void FUN_14210ecb0(Counted_142110df0* object); // releases a reference

// src: reasoned
struct Owner_142110df0
{
    void FUN_142110df0(Counted_142110df0** out) const;

    uint8_t            unk00[0x20];
    Counted_142110df0* object; // 0x20
};

// Hands out a counted reference to the object, releasing what out held.
void Owner_142110df0::FUN_142110df0(Counted_142110df0** out) const
{
    if (object)
        ++object->refCount;
    if (*out)
        FUN_14210ecb0(*out);
    *out = object;
}
}   // namespace f4m_142110df0

// @f4 0x142110f30
namespace f4m_142110f30 {
namespace Scaleform {
namespace UTF8Util {
    unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}
}

static inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}

class BSScaleformManager
{
public:
    bool IsNameValid(const char* apName);

protected:
    bool IsNameValidANSI(const char* apName);
    bool IsNameValidUTF8(const char* apName);
};

// src: PC_PDB_2019 0x142110f30
bool BSScaleformManager::IsNameValid(const char* apName)
{
    bool bInvalid = false;
    bool bAnsi = false;
    const char* ptext = apName;
    if (ptext)
    {
        int ch = *ptext;
        unsigned long c = DecodeNextChar(&ptext);
        bool done = false;
        if (c == 0 && ch != 0)
            bAnsi = true;
        else
        {
            while (!done)
            {
                if (c == 0)
                    done = true;
                else
                {
                    if (c == 0xfffd)
                        bInvalid = true;
                    ch = ptext ? *ptext : 0;
                    c = DecodeNextChar(&ptext);
                    if ((c == 0 && ch != 0) || bInvalid)
                    {
                        bAnsi = true;
                        done = true;
                    }
                }
            }
        }
    }
    if (bAnsi)
        return IsNameValidANSI(apName);
    return IsNameValidUTF8(apName);
}
}   // namespace f4m_142110f30
