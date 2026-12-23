#include <stddef.h>

struct HINSTANCE_14296d3e0;

struct CRYPT_BLOB_14296d3e0 {
    unsigned long cbData;
    unsigned char* pbData;
};

struct CRYPT_ALGORITHM_IDENTIFIER_14296d3e0 {
    char* pszObjId;
    CRYPT_BLOB_14296d3e0 Parameters;
};

struct CRYPT_BIT_BLOB_14296d3e0 {
    unsigned long cbData;
    unsigned char* pbData;
    unsigned long cUnusedBits;
};

struct CERT_PUBLIC_KEY_INFO_14296d3e0 {
    CRYPT_ALGORITHM_IDENTIFIER_14296d3e0 Algorithm;
    CRYPT_BIT_BLOB_14296d3e0 PublicKey;
};

struct FILETIME_14296d3e0 {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct CERT_INFO_14296d3e0 {
    unsigned long dwVersion;
    CRYPT_BLOB_14296d3e0 SerialNumber;
    CRYPT_ALGORITHM_IDENTIFIER_14296d3e0 SignatureAlgorithm;
    CRYPT_BLOB_14296d3e0 Issuer;
    FILETIME_14296d3e0 NotBefore;
    FILETIME_14296d3e0 NotAfter;
    CRYPT_BLOB_14296d3e0 Subject;
    CERT_PUBLIC_KEY_INFO_14296d3e0 SubjectPublicKeyInfo;
    CRYPT_BIT_BLOB_14296d3e0 IssuerUniqueId;
    CRYPT_BIT_BLOB_14296d3e0 SubjectUniqueId;
    unsigned long cExtension;
    void* rgExtension;
};

// The leading members of CMSG_SIGNER_INFO
struct CMSG_SIGNER_INFO_14296d3e0 {
    unsigned long dwVersion;
    CRYPT_BLOB_14296d3e0 Issuer;
    CRYPT_BLOB_14296d3e0 SerialNumber;
};

struct CERT_CONTEXT_14296d3e0;

typedef int (__stdcall* CryptMsgClose_14296d3e0)(void* hCryptMsg);
typedef int (__stdcall* CertCloseStore_14296d3e0)(void* hCertStore, unsigned long dwFlags);
typedef int (__stdcall* CertFreeCertificateContext_14296d3e0)(const CERT_CONTEXT_14296d3e0* pCertContext);
typedef const CERT_CONTEXT_14296d3e0* (__stdcall* CertFindCertificateInStore_14296d3e0)(void* hCertStore, unsigned long dwCertEncodingType,
    unsigned long dwFindFlags, unsigned long dwFindType, const void* pvFindPara, const CERT_CONTEXT_14296d3e0* pPrevCertContext);
typedef int (__stdcall* CryptMsgGetParam_14296d3e0)(void* hCryptMsg, unsigned long dwParamType, unsigned long dwIndex, void* pvData, unsigned long* pcbData);
typedef int (__stdcall* CryptQueryObject_14296d3e0)(unsigned long dwObjectType, const void* pvObject, unsigned long dwExpectedContentTypeFlags,
    unsigned long dwExpectedFormatTypeFlags, unsigned long dwFlags, unsigned long* pdwMsgAndCertEncodingType, unsigned long* pdwContentType,
    unsigned long* pdwFormatType, void** phCertStore, void** phMsg, const void** ppvContext);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296d3e0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296d3e0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

int FileExists(const wchar_t* pszFileName);
// Checks the signer certificate (uses CertGetNameStringA / CryptDecodeObject)
unsigned long FUN_14296dbc0(const CERT_CONTEXT_14296d3e0* pCertContext);
// Gets the timestamp counter-signer of a signer (LocalAlloc'd)
int FUN_14296de20(CMSG_SIGNER_INFO_14296d3e0* pInfo, CMSG_SIGNER_INFO_14296d3e0** ppCounterSignerInfo);

extern const wchar_t DAT_1438cc358[];   // the crypt32 module name
extern HINSTANCE_14296d3e0* DAT_146736040;
extern CryptMsgClose_14296d3e0 DAT_146736048;
extern CertCloseStore_14296d3e0 DAT_146736050;
extern CertFreeCertificateContext_14296d3e0 DAT_146736058;
extern CertFindCertificateInStore_14296d3e0 DAT_146736060;
extern CryptMsgGetParam_14296d3e0 DAT_146736068;
extern CryptQueryObject_14296d3e0 DAT_146736070;
extern void* DAT_146736078;   // CertGetNameStringA
extern void* DAT_146736080;   // CryptDecodeObject

// src: PC_PDB_2019 0x14296d3e0 (verifies the Authenticode signature of a file and its timestamp signer)
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, unsigned long* pdwSignerResult)
{
    void* hFile = 0;
    void* hStore = 0;
    void* hCryptMsg = 0;
    CMSG_SIGNER_INFO_14296d3e0* pInfo = 0;
    const CERT_CONTEXT_14296d3e0* pCertContext = 0;
    CMSG_SIGNER_INFO_14296d3e0* pCountersignerInfo = 0;
    int bResult = 0;
    unsigned long dwCertEncoding;
    unsigned long dwContentType;
    unsigned long dwFormatType;
    unsigned long dwSignerInfo;
    CERT_INFO_14296d3e0 CertificateInfo;

    SetLastError(0);

    if (!FileExists(pszFileName))
    {
        SetLastError(0x7e);
    }
    else
    {
        if (DAT_146736040 == 0)
        {
            DAT_146736040 = nvLoadSystemLibraryExW(DAT_1438cc358, 0);
            if (DAT_146736040 != 0)
            {
                DAT_146736048 = (CryptMsgClose_14296d3e0)GetProcAddress(DAT_146736040, "CryptMsgClose");
                DAT_146736050 = (CertCloseStore_14296d3e0)GetProcAddress(DAT_146736040, "CertCloseStore");
                DAT_146736058 = (CertFreeCertificateContext_14296d3e0)GetProcAddress(DAT_146736040, "CertFreeCertificateContext");
                DAT_146736060 = (CertFindCertificateInStore_14296d3e0)GetProcAddress(DAT_146736040, "CertFindCertificateInStore");
                DAT_146736068 = (CryptMsgGetParam_14296d3e0)GetProcAddress(DAT_146736040, "CryptMsgGetParam");
                DAT_146736070 = (CryptQueryObject_14296d3e0)GetProcAddress(DAT_146736040, "CryptQueryObject");
                DAT_146736078 = GetProcAddress(DAT_146736040, "CertGetNameStringA");
                DAT_146736080 = GetProcAddress(DAT_146736040, "CryptDecodeObject");
            }
        }

        if (!DAT_146736048 || !DAT_146736050 || !DAT_146736058 || !DAT_146736060 ||
            !DAT_146736068 || !DAT_146736070 || !DAT_146736078 || !DAT_146736080)
        {
            return 0;
        }

        // The signed message embedded in the file
        bResult = DAT_146736070(1, pszFileName, 0x400, 2, 0, &dwCertEncoding, &dwContentType, &dwFormatType, &hStore, &hCryptMsg, 0);
        if (!bResult)
        {
            unsigned long dwLastError = GetLastError();
        }
        else
        {
            bResult = DAT_146736068(hCryptMsg, 6, 0, 0, &dwSignerInfo);
            if (!bResult)
            {
                unsigned long dwLastError = GetLastError();
            }
            else
            {
                pInfo = (CMSG_SIGNER_INFO_14296d3e0*)LocalAlloc(0x40, dwSignerInfo);
                if (!pInfo)
                {
                    unsigned long dwLastError = GetLastError();
                }
                else
                {
                    bResult = DAT_146736068(hCryptMsg, 6, 0, pInfo, &dwSignerInfo);
                    if (!bResult)
                    {
                        unsigned long dwLastError = GetLastError();
                    }
                    else
                    {
                        // The signer's certificate
                        CertificateInfo.Issuer = pInfo->Issuer;
                        CertificateInfo.SerialNumber = pInfo->SerialNumber;
                        pCertContext = DAT_146736060(hStore, 0x10001, 0, 0xb0000, &CertificateInfo, 0);
                        if (!pCertContext)
                        {
                            unsigned long dwLastError = GetLastError();
                        }
                        else
                        {
                            unsigned long dwSignerError;
                            if (pdwSignerResult && (*pdwSignerResult = FUN_14296dbc0(pCertContext), (dwSignerError = GetLastError()) != 0))
                            {
                                // the signer check failed
                            }
                            else if (!FUN_14296de20(pInfo, &pCountersignerInfo))
                            {
                                // no timestamp signer
                            }
                            else
                            {
                                // The timestamp signer's certificate
                                CertificateInfo.Issuer = pCountersignerInfo->Issuer;
                                CertificateInfo.SerialNumber = pCountersignerInfo->SerialNumber;
                                pCertContext = DAT_146736060(hStore, 0x10001, 0, 0xb0000, &CertificateInfo, 0);
                                if (!pCertContext)
                                {
                                    unsigned long dwLastError = GetLastError();
                                }
                                else
                                {
                                    bResult = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    LocalFree(pInfo);
    LocalFree(pCountersignerInfo);

    if (pCertContext)
    {
        DAT_146736058(pCertContext);
    }

    if (hStore)
    {
        DAT_146736050(hStore, 0);
    }

    if (hCryptMsg)
    {
        DAT_146736048(hCryptMsg);
    }

    return bResult;
}
