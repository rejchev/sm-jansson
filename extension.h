#ifndef _INCLUDE_SOURCEMOD_EXTENSION_PROPER_H_
#define _INCLUDE_SOURCEMOD_EXTENSION_PROPER_H_

#include <src/handle_type.h>
#include <src/janson.h>

#include "smsdk_ext.h"
#include "dispatcher.h"
#include "jsona.h"
#include "jsono.h"
#include "json.h"


class CJanssonExtension : public SDKExtension
{
public:
    static void OnHandleTypeDispatchDestroy(const char*, SourceMod::IHandleTypeDispatch*);

public:
	bool SDK_OnLoad(char *error, size_t maxlength, bool late) override;
	void SDK_OnUnload() override;
    void SDK_OnAllLoaded() override;
};

extern CJanssonExtension g_JanssonExtension;

#endif // _INCLUDE_SOURCEMOD_EXTENSION_PROPER_H_
