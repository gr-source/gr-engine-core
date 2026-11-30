#pragma once

#include "gr-base/render/pipeline/renderGraphBuild.hpp"
#include "gr-base/render/renderContext.hpp"

#include <gr-render/default.hpp>

class IRenderPass
{
public:
    bool clearColor = false;
    bool clearDepth = false;

    virtual ~IRenderPass() = default;

    virtual void Setup(RenderGraphBuild& build) = 0;

    virtual void Execute(RenderContext& ctx) = 0;
};

