// src/f4staging/f4blk_1420c0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420c0270
namespace f4m_1420c0270 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };

template <class T, int N, class P>
class ArrayPOD;

size_t SFsprintf(char* dest, size_t destSize, const char* format, ...);

namespace GFx {

struct ASStringNode
{
    const char* pData;      // 0x00
};

class ASString
{
public:
    ASStringNode* pNode;
};

class LoadQueueEntry
{
public:
    virtual ~LoadQueueEntry();
    char pad08[0x28 - 8];
};

class LoadStates;

namespace AS3 {

namespace Instances { namespace fl_net {

class URLRequest
{
public:
    const ASString& GetUrl() const;
};

class URLLoader
{
public:
    void SetBinaryData(const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data);
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long loaded, unsigned long total);
    void ExecuteCompleteEvent();
    void ExecuteErrorEvent(const char* msg);
};

}}

class LoadQueueEntryMT : public LoadQueueEntry
{
public:
    char pad28[8];
    Instances::fl_net::URLLoader* pLoader;      // 0x30
    Instances::fl_net::URLRequest* pRequest;    // 0x38
};

class MovieRoot
{
public:
    virtual void ProcessLoadBinaryMT(LoadQueueEntry* pentry, LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data, unsigned __int64 fileLen, bool succeeded);
};

// src: PC_PDB_2019 0x1420c0270
void MovieRoot::ProcessLoadBinaryMT(LoadQueueEntry* pentry, LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data, unsigned __int64 fileLen, bool succeeded)
{
    LoadQueueEntryMT* entry = (LoadQueueEntryMT*)pentry;
    if (!succeeded)
    {
        char buf[1024];
        SFsprintf(buf, sizeof(buf), "Can't open %s", entry->pRequest->GetUrl().pNode->pData);
        entry->pLoader->ExecuteErrorEvent(buf);
    }
    else
    {
        entry->pLoader->SetBinaryData(data);
        entry->pLoader->ExecuteOpenEvent();
        entry->pLoader->ExecuteProgressEvent((unsigned long)fileLen, (unsigned long)fileLen);
        entry->pLoader->ExecuteCompleteEvent();
    }
}

}}}
}   // namespace f4m_1420c0270

// @f4 0x1420c0f80
namespace f4m_1420c0f80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    unsigned __int64 m0;
    uint8_t pad8[0x4];
    unsigned char mc;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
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
    virtual void vf12(Object6*);
};

extern Object7* DAT_146577eb0;
extern char DAT_142eb3ee0[];
void FUN_1420cd730(void*, int, const char*, void*);
void FUN_142122ec0(void*);
void FUN_1421af440(void*, unsigned __int64, void*);
void FUN_1421c6cd0(void*);
void FUN_1421c6e50(void*, void*);
void FUN_1421c6f10(void*);
void FUN_1421c6fc0(void*, unsigned int, unsigned int);
Object2* FUN_1421c7600(void*);
void FUN_1421c7660(void*);
unsigned char FUN_1421c76a0(void*);
unsigned char FUN_1421c76e0(void*);
void FUN_1421c8a20(void*, unsigned __int64);
void FUN_1421c8ab0(void*, unsigned __int64);

void FUN_1420c0f80(void* apArg1, Object* apArg2, void* apArg3, Object4* apArg4, unsigned __int64 apArg5, unsigned char apArg6)
{

    void* tmp2;
    unsigned char tmp[1024];
    if (apArg6 == 0)
    {
        Object2* value2 = FUN_1421c7600(apArg2->m38);
        FUN_1420cd730(tmp, 0x400, DAT_142eb3ee0, value2->m0->m0);
        FUN_1421c6e50(apArg2->m30, tmp);
        goto end;
    }
    if ((FUN_1421c76e0(apArg2->m30)) != 0)
    {
        FUN_142122ec0(&tmp2);
        Object5* sub = (Object5*)(((unsigned __int64)apArg4->m0) & 0xfffffffffffffffc);
        FUN_1421af440(&sub->mc, sub->m0 & 0x7fffffffffffffff, &tmp2);
        FUN_1421c8ab0(apArg2->m30, (((unsigned __int64)tmp2) & 0xfffffffffffffffc) + 0xc);
        Object6* sub2 = (Object6*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub2->m8) != 0)
        {
            goto L_a8;
        }
        DAT_146577eb0->vf12(sub2);
        L_a8: ;
    }
    else
    {
        if (FUN_1421c76a0(apArg2->m30) != 0)
        {
            FUN_1421c8a20(apArg2->m30, (((unsigned __int64)apArg4->m0) & 0xfffffffffffffffc) + 0xc);
        }
        else
        {
            FUN_1421c7660(apArg2->m30);
        }
    }
    FUN_1421c6f10(apArg2->m30);
    unsigned int value15 = (unsigned int)apArg5;
    FUN_1421c6fc0(apArg2->m30, value15, value15);
    FUN_1421c6cd0(apArg2->m30);
    end: ;
}
}   // namespace f4m_1420c0f80
