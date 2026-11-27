#pragma once

#include "gr-base/render/pipeline/renderGraphBuild.hpp"

#include <gr-render/default.hpp>

class IRenderPass
{
public:
    uint32_t fbo = 0;

    bool clearColor = false;
    bool clearDepth = false;

    virtual ~IRenderPass() = default;

    virtual void Setup(RenderGraphBuild& build) = 0;

    virtual void Execute() = 0;
};

