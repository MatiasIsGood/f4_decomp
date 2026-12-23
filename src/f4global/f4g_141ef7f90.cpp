#include "hkPlanarPrelude.h"

extern "C" void FUN_1416ddfb0(int id, const char* description, const char* file, int line);
extern "C" const char* FUN_141654bf0(const char* s, int c);
extern "C" void FUN_1416550a0(void* dst, const void* src, int n);

class hkClass {
public:
    const hkClassMember* getMemberByName(const char* name) const;
};

class hkClassMemberAccessor {
public:
    void* m_address;
    const hkClassMember* m_member;

    hkClassMemberAccessor() {}
    hkClassMemberAccessor(void* object, const hkClassMember* member);
};

class hkResourceHandle {
public:
    struct DefaultValue {
        hkStringPtr m_memberName;
        hkStringPtr m_defaultValue;
    };

    struct DefaultValueAccessor {
        const char* m_name;
        const char* m_value;
        hkClassMemberAccessor m_accessor;
    };

    hkUint8 m_pad0[0x10];
    hkRefVariant m_variant;                 // +0x10
    void* m_padVariant;                     // +0x18
    hkArray<DefaultValue> m_defaultValues;  // +0x20

    void getDefaultValues(hkArray<DefaultValueAccessor>& out) const;
};

void hkResourceHandle::getDefaultValues(hkArray<DefaultValueAccessor>& out) const {
    out.clear();
    out.reserve(m_defaultValues.getSize());

    for (int i = 0; i < m_defaultValues.getSize(); ++i) {
        DefaultValueAccessor& acc = *out.expandByUnchecked(1);
        const char* memberName = m_defaultValues[i].m_memberName.cString();
        void* obj = m_variant.val();
        const hkClass* klass = m_variant.getClass();

        const char* dot = FUN_141654bf0(memberName, '.');
        while (dot) {
            char nameBuf[512];
            int len = (int)(dot - memberName);
            FUN_1416550a0(nameBuf, memberName, len);
            nameBuf[len] = 0;
            memberName += len + 1;

            const hkClassMember* m = klass->getMemberByName(nameBuf);
            if (!m) {
                goto not_found;
            }
            if (m->getType() != hkClassMember::TYPE_STRUCT) {
                char errBuf[512];
                hkErrStream err(errBuf, 512);
                err << "Member is not of type struct : " << nameBuf;
                FUN_1416ddfb0(0xf032edfe, errBuf, "ResourceDatabase\\hkResourceHandle.cpp", 0x80);
                goto not_found;
            }
            klass = m->getClass();
            obj = (char*)obj + m->getOffset();
            dot = FUN_141654bf0(memberName, '.');
        }

        const hkClassMember* m = klass->getMemberByName(memberName);
        if (m) {
            acc.m_name = memberName;
            acc.m_accessor = hkClassMemberAccessor(obj, m);
            acc.m_value = m_defaultValues[i].m_defaultValue.cString();
            continue;
        }
not_found:
        out.popBack();
        {
            char errBuf[512];
            hkErrStream err(errBuf, 512);
            err << "Cannot find member : " << memberName;
            FUN_1416ddfb0(0xf032edf1, errBuf, "ResourceDatabase\\hkResourceHandle.cpp", 0x92);
        }
    }
}
