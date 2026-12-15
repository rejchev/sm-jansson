#ifndef _INCLUDE_JANSSON_DISPATCH_H_
#define _INCLUDE_JANSSON_DISPATCH_H_

#include "smsdk_ext.h"

#include <src/jansson.h>

class CJsonTypeDispatcher : public SourceMod::IHandleTypeDispatch
{
public:
    void OnHandleDestroy(SourceMod::HandleType_t type, void* object) override;
};

extern CJsonTypeDispatcher g_jsonTypeDispatcher;

#endif // _INCLUDE_SOURCEMOD_EXTENSION_PROPER_H_
