#ifndef SM_JANSSON_HANDLE_TYPE_H
#define SM_JANSSON_HANDLE_TYPE_H

#include <smsdk_ext.h>

#include <public/IJansson.h>
#include <shared/HandleSys.h>

namespace nJansson {

    namespace HandleType {
        SourceMod::HandleType_t Register(
            const char *name,
            SourceMod::IHandleTypeDispatch *dispatch,
            const SourceMod::HandleType_t &parent,
            SourceMod::TypeAccess *access,
            SourceMod::HandleAccess *handleAccess,
            SourceMod::IdentityToken_t *identityToken);

        SourceMod::HandleType_t Find(const char*);

        const QHandleType* Info(const char*);
    }

}

extern SourceMod::HandleType_t g_jsonType;
extern SourceMod::IHandleTypeDispatch* g_pJsonTypeDispatcher;
extern SourceMod::TypeAccess* g_pJsonTypeAccess;
extern SourceMod::HandleAccess* g_pJsonHandleAccess;
extern SourceMod::IdentityToken_t* g_pJsonIdentityToken;
extern const char* g_pJsonTypeName;
extern bool g_bJsonTypeOwner;

#endif //SM_JANSSON_HANDLES_H
