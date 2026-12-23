#include "f4_common.h"

class BSFixedString {
    void* m_data;
public:
    BSFixedString(char const* aText) throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
};

class Inventory3DManager {
public:
    void End3D();
};

class TESObjectREFR;
class TESBoundObject;

extern "C" {
    void FUN_1401e8650(void*);
    void FUN_1401e82a0(bool);
    void FUN_14128a6a0(void*);
    void* FUN_140ae5ca0(BSFixedString const&);
    void FUN_140ae5c10(void*);
    void FUN_140ae5ad0(void*);
    bool FUN_141ac81f0(void*);
    void FUN_141ac8110(void*);
    void FUN_140315610(void*, void*, void*, int, int);
    int atexit(void (*)());
    extern BSFixedString DAT_145a690f8;
    extern BSFixedString DAT_1458d4170;
    extern unsigned int DAT_1458d4178;
    extern char DAT_142c4bb83[];
    extern void DAT_142b57d10();
    extern char DAT_143783460[];
    extern void* DAT_145aa4388;
}

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct InitHelper {
    unsigned int flags;
    InitHelper() throw() : flags(DAT_1458d4178) {}
    bool need() const throw() { return !(flags & 1); }
    void run() throw() {
        flags |= 1;
        DAT_1458d4178 = flags;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&DAT_142b57d10);
    }
};

struct WorkbenchMenuBase {
    char m_pad0[0x110];
    Inventory3DManager m_3DManager;
    char m_pad1[0xbf];
    BSFixedString m_str;
    char m_pad2[0x120];
    void* m_ref;
public:
    void ShutdownMenu();
};

void WorkbenchMenuBase::ShutdownMenu() // src: PC_PDB_2019 0x140bea810
{
    FUN_1401e8650(this);
    FUN_1401e82a0(true);
    FUN_14128a6a0(&m_3DManager);

    void* pRenderer = FUN_140ae5ca0(DAT_145a690f8);
    if (pRenderer)
    {
        InitHelper init;
        if (!(init.flags & 1)) { init.run(); }
        m_str = DAT_1458d4170;
        FUN_140ae5c10(pRenderer);
        FUN_140ae5ad0(pRenderer);
    }

    if (FUN_141ac81f0(&DAT_143783460))
        FUN_141ac8110(&DAT_143783460);

    if (m_ref)
    {
        char* pHolder = (char*)DAT_145aa4388 + 0x128;
        void** vtbl = *(void***)pHolder;
        int state = ((int(*)(void*))vtbl[0x120 / 8])(pHolder);
        if (state == 3)
        {
            void* pRef = m_ref;
            FUN_140315610(*(void**)((char*)pRef + 0xe0), pRef, DAT_145aa4388, 0, 0);
        }
    }
}
