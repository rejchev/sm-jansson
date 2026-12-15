#ifndef _INCLUDE_SOURCEMOD_JANSSON_H_
#define _INCLUDE_SOURCEMOD_JANSSON_H_

#include <public/IJansson.h>
#include <jansson.h>

#include "handle_type.h"
#include "json.h"

namespace nJansson
{
    class Jansson : public IJansson
    {
    public:
        IJson *create(const char *, const size_t &flags, JsonError_t* pError) override;
        IJson *create(FILE *input, const size_t &flags, JsonError_t* pError) override;
        IJson *create(const SourceMod::PathType& type, const char*, const size_t& flags, JsonError_t* pError) override;

    public:
        void close(IJson* json) override;

    public:
        const SourceMod::HandleType_t& type() const override;

    public:
        static JsonError_t ToKnownError(const json_error_t*);
    };
}

extern nJansson::Jansson g_Jansson;

#endif