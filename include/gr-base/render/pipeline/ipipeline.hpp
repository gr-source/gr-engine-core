#pragma once

#include "gr-base/render/renderContext.hpp"

class IPipeline
{
public:
    virtual ~IPipeline() = default;

    virtual void Initialize() {}

    virtual void Render(RenderContext& context) = 0;
};


