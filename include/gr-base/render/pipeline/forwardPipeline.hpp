#pragma once

#include "gr-base/render/pipeline/ipipeline.hpp"
#include "gr-base/render/pipeline/renderGraph.hpp"

#include "gr-base/core/assetPtr.hpp"

#include <gr-render/default.hpp>

class ForwardPipeline : public IPipeline
{
public:
    TextureRef GetTextureOutput() const;

private:
    TextureRef m_hdr;

    TextureRef m_ldr;

    TextureRef m_depth;

    RenderGraph m_graph;

    uint32_t viewResourceX = 0;
    uint32_t viewResourceY = 0;

    void Initialize() override;

    void Render(RenderContext& ctx) override;

    void resize(uint32_t width, uint32_t height);
};


